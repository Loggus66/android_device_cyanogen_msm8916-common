#define LOG_TAG "LocSvc_launcher"

#include "message_queue_server.h"

#include <base_util/memorystream.h>
#include <base_util/postcard.h>

#include <errno.h>
#include <fcntl.h>
#include <log/log.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/un.h>
#include <unistd.h>

#include <algorithm>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#define MQ_LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)
#define MQ_LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

namespace {

constexpr char kSocketPath[] = "/data/vendor/location/mq/location-mq-s";
constexpr size_t kReadChunk = 64 * 1024;
constexpr size_t kMaxPacketSize = 16 * 1024 * 1024;

struct Client {
    explicit Client(int socketFd) : fd(socketFd) {}

    int fd;
    std::string name;
    std::vector<std::string> aliases;
    std::vector<uint8_t> input;
};

class MessageQueueServer {
public:
    MessageQueueServer() : mListener(-1), mNextTxId(0), mStopping(false) {}
    ~MessageQueueServer();

    int run();
    void processMessage(Client& client, const uint8_t* data, size_t size);

private:
    int openListenerSocket();
    void acceptClient();
    bool readClient(Client& client);
    void removeClosedClients();
    bool matches(const Client& client, const char* name) const;
    void deliver(const char* target, const uint8_t* data, size_t size);
    void broadcastRegistration(const char* name);
    static bool sendPacket(int fd, const uint8_t* data, size_t size);

    int mListener;
    uint32_t mNextTxId;
    bool mStopping;
    std::vector<std::unique_ptr<Client>> mClients;
};

MessageQueueServer::~MessageQueueServer() {
    for (const auto& client : mClients) {
        if (client->fd >= 0) {
            close(client->fd);
        }
    }
    if (mListener >= 0) {
        close(mListener);
    }
    unlink(kSocketPath);
}

int MessageQueueServer::openListenerSocket() {
    mListener = socket(AF_UNIX, SOCK_STREAM, 0);
    if (mListener < 0) {
        MQ_LOGE("socket error: %d, [%s]", errno, strerror(errno));
        return errno;
    }

    sockaddr_un address = {};
    address.sun_family = AF_UNIX;
    strlcpy(address.sun_path, kSocketPath, sizeof(address.sun_path));
    unlink(kSocketPath);
    if (bind(mListener, reinterpret_cast<sockaddr*>(&address), sizeof(address)) < 0) {
        MQ_LOGE("bind error: %d, [%s]", errno, strerror(errno));
        return errno;
    }
    if (chmod(kSocketPath, 0770) < 0) {
        MQ_LOGE("error setting permission for socket file: %d, [%s]", errno,
                strerror(errno));
        return errno;
    }
    if (listen(mListener, 16) < 0) {
        MQ_LOGE("listen error: %d, [%s]", errno, strerror(errno));
        return errno;
    }
    return 0;
}

void MessageQueueServer::acceptClient() {
    sockaddr_un address = {};
    socklen_t length = sizeof(address);
    int fd = accept(mListener, reinterpret_cast<sockaddr*>(&address), &length);
    if (fd < 0) {
        MQ_LOGE("accept socket error: %d, [%s]", errno, strerror(errno));
        return;
    }
    if (fd >= FD_SETSIZE) {
        MQ_LOGE("client descriptor %d exceeds select capacity", fd);
        close(fd);
        return;
    }

    ucred credentials = {};
    length = sizeof(credentials);
    if (getsockopt(fd, SOL_SOCKET, SO_PEERCRED, &credentials, &length) == 0) {
        MQ_LOGI("new client pid %u, uid %d, gid %d", credentials.pid,
                credentials.uid, credentials.gid);
    }
    mClients.emplace_back(new Client(fd));
}

bool MessageQueueServer::readClient(Client& client) {
    uint8_t buffer[kReadChunk];
    ssize_t count = recvfrom(client.fd, buffer, sizeof(buffer), 0, nullptr, nullptr);
    if (count == 0) {
        MQ_LOGI("client [%s] shutdown", client.name.c_str());
        return false;
    }
    if (count < 0) {
        if (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK) {
            return true;
        }
        MQ_LOGE("read error: %d, [%s]", errno, strerror(errno));
        return false;
    }

    client.input.insert(client.input.end(), buffer, buffer + count);
    while (client.input.size() >= sizeof(uint32_t)) {
        uint32_t payloadSize;
        memcpy(&payloadSize, client.input.data(), sizeof(payloadSize));
        if (payloadSize == 0 || payloadSize > kMaxPacketSize) {
            MQ_LOGE("invalid card length %u", payloadSize);
            return false;
        }
        if (client.input.size() < payloadSize + sizeof(payloadSize)) {
            break;
        }

        const uint8_t* payload = client.input.data() + sizeof(payloadSize);
        processMessage(client, payload, payloadSize);
        client.input.erase(client.input.begin(),
                           client.input.begin() + payloadSize + sizeof(payloadSize));
        if (mStopping) {
            break;
        }
    }
    return true;
}

bool MessageQueueServer::matches(const Client& client, const char* name) const {
    if (name == nullptr) {
        return false;
    }
    if (client.name == name) {
        return true;
    }
    return std::find(client.aliases.begin(), client.aliases.end(), name) !=
            client.aliases.end();
}

bool MessageQueueServer::sendPacket(int fd, const uint8_t* data, size_t size) {
    if (size > UINT32_MAX) {
        return false;
    }
    uint32_t payloadSize = size;
    if (sendto(fd, &payloadSize, sizeof(payloadSize), MSG_NOSIGNAL, nullptr, 0) !=
            sizeof(payloadSize)) {
        return false;
    }

    size_t sent = 0;
    while (sent < size) {
        ssize_t count = sendto(fd, data + sent, size - sent, MSG_NOSIGNAL, nullptr, 0);
        if (count < 0 && errno == EINTR) {
            continue;
        }
        if (count <= 0) {
            return false;
        }
        sent += count;
    }
    return true;
}

void MessageQueueServer::deliver(const char* target, const uint8_t* data, size_t size) {
    for (const auto& client : mClients) {
        if (matches(*client, target)) {
            if (!sendPacket(client->fd, data, size)) {
                MQ_LOGE("delivering message to client %s failed: %s", target,
                        strerror(errno));
            }
            return;
        }
    }
    MQ_LOGE("NOT_REGISTERED:%s", target == nullptr ? "" : target);
}

void MessageQueueServer::broadcastRegistration(const char* name) {
    std::unique_ptr<qc_loc_fw::OutPostcard> card(qc_loc_fw::OutPostcard::createInstance());
    if (card == nullptr || card->init() != 0) {
        MQ_LOGE("BroadcastClientRegistration: Memory allocation failed");
        return;
    }
    uint32_t txId = mNextTxId++;
    if (card->addUInt32("TX-ID", txId) != 0 ||
        card->addString("INFO", "REGISTER-EVENT") != 0 ||
        card->addString("CLIENT", name) != 0 || card->finalize() != 0) {
        MQ_LOGE("BroadcastClientRegistration failed");
        return;
    }

    const qc_loc_fw::MemoryStreamBase* stream = card->getEncodedBuffer();
    for (const auto& client : mClients) {
        if (!client->name.empty()) {
            sendPacket(client->fd, stream->getBuffer(), stream->getSize());
        }
    }
}

void MessageQueueServer::processMessage(Client& client, const uint8_t* data, size_t size) {
    std::unique_ptr<qc_loc_fw::InPostcard> message(qc_loc_fw::InPostcard::createInstance());
    if (message == nullptr || message->init(data, size) != 0) {
        MQ_LOGE("invalid postcard from client %s", client.name.c_str());
        return;
    }

    const char* target = nullptr;
    if (message->getStringOptional("TO", &target) == 0 && target != nullptr &&
        strcmp(target, "SERVER") != 0) {
        deliver(target, data, size);
        return;
    }

    qc_loc_fw::InPostcard* server = nullptr;
    if (message->getCard("SERVER", &server) != 0 || server == nullptr) {
        MQ_LOGE("message without destination from client %s", client.name.c_str());
        return;
    }
    std::unique_ptr<qc_loc_fw::InPostcard> serverCard(server);

    const char* request = nullptr;
    if (serverCard->getStringOptional("REQ", &request) != 0 || request == nullptr) {
        MQ_LOGE("server request without REQ");
        return;
    }

    if (strcmp(request, "REGISTER") == 0) {
        const char* name = nullptr;
        if (serverCard->getString("FROM", &name) != 0 || name == nullptr ||
            name[0] == '\0') {
            MQ_LOGE("registration without client name");
            return;
        }
        client.name = name;
        client.aliases.clear();
        MQ_LOGI("ProcessNewMessage: new client name [%s]", name);
        broadcastRegistration(name);
    } else if (strcmp(request, "ADD-ALIAS") == 0) {
        const char* alias = nullptr;
        if (serverCard->getString("ALIAS", &alias) != 0 || alias == nullptr ||
            alias[0] == '\0') {
            MQ_LOGE("alias request without ALIAS");
            return;
        }
        if (client.name.empty()) {
            MQ_LOGE("alias request from unregistered connection");
            return;
        }
        if (std::find(client.aliases.begin(), client.aliases.end(), alias) ==
            client.aliases.end()) {
            client.aliases.emplace_back(alias);
        }
        MQ_LOGI("ProcessNewMessage: add alias [%s] to connection [%s]", alias,
                client.name.c_str());
    } else if (strcmp(request, "KILL") == 0) {
        MQ_LOGI("ProcessNewMessage: [%s] killing server", client.name.c_str());
        mStopping = true;
    } else {
        MQ_LOGE("ProcessNewMessage: [%s] unknown server request [%s]",
                client.name.c_str(), request);
    }
}

void MessageQueueServer::removeClosedClients() {
    mClients.erase(std::remove_if(mClients.begin(), mClients.end(),
            [](const std::unique_ptr<Client>& client) {
                if (client->fd >= 0) {
                    return false;
                }
                MQ_LOGI("deleting client [%s]", client->name.c_str());
                return true;
            }), mClients.end());
}

int MessageQueueServer::run() {
    int result = openListenerSocket();
    if (result != 0) {
        return result;
    }

    while (!mStopping) {
        fd_set readFds;
        FD_ZERO(&readFds);
        FD_SET(mListener, &readFds);
        int maxFd = mListener;
        for (const auto& client : mClients) {
            FD_SET(client->fd, &readFds);
            maxFd = std::max(maxFd, client->fd);
        }

        if (select(maxFd + 1, &readFds, nullptr, nullptr, nullptr) < 0) {
            if (errno == EINTR) {
                continue;
            }
            MQ_LOGE("select error: %d, [%s]", errno, strerror(errno));
            result = errno;
            break;
        }
        if (FD_ISSET(mListener, &readFds)) {
            acceptClient();
        }
        for (const auto& client : mClients) {
            if (FD_ISSET(client->fd, &readFds) && !readClient(*client)) {
                close(client->fd);
                client->fd = -1;
            }
        }
        removeClosedClients();
    }
    return result;
}

void* location_mq_run(void*) {
    MessageQueueServer server;
    int result = server.run();
    if (result != 0) {
        MQ_LOGE("server queue main loop failed %d", result);
    }
    return nullptr;
}

}  // namespace

int mq_server_launch() {
    pthread_t thread;
    pthread_attr_t attributes;
    if (pthread_attr_init(&attributes) != 0) {
        return -1;
    }
    pthread_attr_setdetachstate(&attributes, PTHREAD_CREATE_DETACHED);
    int result = pthread_create(&thread, &attributes, location_mq_run, nullptr);
    pthread_attr_destroy(&attributes);
    if (result != 0) {
        MQ_LOGE("queue server creation failed %d", result);
        return -1;
    }
    return 0;
}
