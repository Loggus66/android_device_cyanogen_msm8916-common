#include <dlfcn.h>
#include <pthread.h>

#include <log/log.h>

#include "qmi_client.h"
#include "qmi_qmux_if.h"

#define QMUX_COMPAT_API __attribute__((visibility("hidden")))

static pthread_once_t qmux_once = PTHREAD_ONCE_INIT;
static void *qmux_handle;

static void qmux_open(void)
{
    qmux_handle = dlopen("libqmi_client_qmux.so", RTLD_NOW | RTLD_LOCAL);
    if (!qmux_handle)
        ALOGE("Unable to load libqmi_client_qmux.so: %s", dlerror());
}

static void *qmux_symbol(const char *name)
{
    void *symbol;

    pthread_once(&qmux_once, qmux_open);
    if (!qmux_handle)
        return NULL;
    symbol = dlsym(qmux_handle, name);
    if (!symbol)
        ALOGE("Unable to resolve %s: %s", name, dlerror());
    return symbol;
}

QMUX_COMPAT_API int qmi_qmux_if_pwr_up_init(qmi_qmux_if_rx_msg_hdlr_type rx_msg_hdlr,
        qmi_sys_event_rx_hdlr sys_event_rx_hdlr, void *sys_event_user_data,
        qmi_qmux_if_hndl_t *qmi_qmux_handle)
{
    typedef int (*fn_type)(qmi_qmux_if_rx_msg_hdlr_type, qmi_sys_event_rx_hdlr,
            void *, qmi_qmux_if_hndl_t *);
    fn_type fn = (fn_type)qmux_symbol(__func__);
    return fn ? fn(rx_msg_hdlr, sys_event_rx_hdlr, sys_event_user_data,
            qmi_qmux_handle) : QMI_INTERNAL_ERR;
}

QMUX_COMPAT_API int qmi_qmux_if_pwr_down_release(qmi_qmux_if_hndl_t qmux_if_client_handle)
{
    typedef int (*fn_type)(qmi_qmux_if_hndl_t);
    fn_type fn = (fn_type)qmux_symbol(__func__);
    return fn ? fn(qmux_if_client_handle) : QMI_INTERNAL_ERR;
}

QMUX_COMPAT_API int qmi_qmux_if_alloc_service_client(qmi_qmux_if_hndl_t qmux_if_client_handle,
        qmi_connection_id_type conn_id, qmi_service_id_type service_id,
        qmi_client_id_type *client_id, int *qmi_err_code)
{
    typedef int (*fn_type)(qmi_qmux_if_hndl_t, qmi_connection_id_type,
            qmi_service_id_type, qmi_client_id_type *, int *);
    fn_type fn = (fn_type)qmux_symbol(__func__);
    return fn ? fn(qmux_if_client_handle, conn_id, service_id, client_id,
            qmi_err_code) : QMI_INTERNAL_ERR;
}

QMUX_COMPAT_API int qmi_qmux_if_release_service_client(qmi_qmux_if_hndl_t qmux_if_client_handle,
        qmi_connection_id_type conn_id, qmi_service_id_type service_id,
        qmi_client_id_type client_id, int *qmi_err_code)
{
    typedef int (*fn_type)(qmi_qmux_if_hndl_t, qmi_connection_id_type,
            qmi_service_id_type, qmi_client_id_type, int *);
    fn_type fn = (fn_type)qmux_symbol(__func__);
    return fn ? fn(qmux_if_client_handle, conn_id, service_id, client_id,
            qmi_err_code) : QMI_INTERNAL_ERR;
}

QMUX_COMPAT_API int qmi_qmux_if_send_qmi_msg(qmi_qmux_if_hndl_t qmux_if_client_handle,
        qmi_connection_id_type conn_id, qmi_service_id_type service_id,
        qmi_client_id_type client_id, unsigned char *msg_buf, int msg_buf_size)
{
    typedef int (*fn_type)(qmi_qmux_if_hndl_t, qmi_connection_id_type,
            qmi_service_id_type, qmi_client_id_type, unsigned char *, int);
    fn_type fn = (fn_type)qmux_symbol(__func__);
    return fn ? fn(qmux_if_client_handle, conn_id, service_id, client_id,
            msg_buf, msg_buf_size) : QMI_INTERNAL_ERR;
}

QMUX_COMPAT_API int qmi_qmux_if_get_version_list(qmi_qmux_if_hndl_t qmux_if_client_handle,
        qmi_connection_id_type conn_id, qmi_service_id_type service_id,
        unsigned short *major_ver, unsigned short *minor_ver, int *qmi_err_code)
{
    typedef int (*fn_type)(qmi_qmux_if_hndl_t, qmi_connection_id_type,
            qmi_service_id_type, unsigned short *, unsigned short *, int *);
    fn_type fn = (fn_type)qmux_symbol(__func__);
    return fn ? fn(qmux_if_client_handle, conn_id, service_id, major_ver,
            minor_ver, qmi_err_code) : QMI_INTERNAL_ERR;
}

QMUX_COMPAT_API int qmi_qmux_if_reg_srvc_avail(qmi_qmux_if_hndl_t qmux_if_client_handle,
        qmi_connection_id_type conn_id, qmi_service_id_type service_id,
        int *qmi_err_code)
{
    typedef int (*fn_type)(qmi_qmux_if_hndl_t, qmi_connection_id_type,
            qmi_service_id_type, int *);
    fn_type fn = (fn_type)qmux_symbol(__func__);
    return fn ? fn(qmux_if_client_handle, conn_id, service_id,
            qmi_err_code) : QMI_INTERNAL_ERR;
}
