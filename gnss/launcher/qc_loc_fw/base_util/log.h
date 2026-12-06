#ifndef GNSS_IDO_QC_LOC_FW_LOG_H
#define GNSS_IDO_QC_LOC_FW_LOG_H

#include <log/log.h>
#include <stdarg.h>

namespace qc_loc_fw {

inline void log_error(const char* tag, const char* format, ...)
    __attribute__((format(printf, 2, 3)));

inline void log_error(const char* tag, const char* format, ...) {
    va_list args;
    va_start(args, format);
    __android_log_vprint(ANDROID_LOG_ERROR, tag, format, args);
    va_end(args);
}

}  // namespace qc_loc_fw

#endif
