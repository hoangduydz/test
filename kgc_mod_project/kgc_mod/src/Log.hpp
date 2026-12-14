#pragma once
#include <android/log.h>
#include <cstdarg>

namespace kgc {
inline void Logf(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
inline void Logf(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    __android_log_vprint(ANDROID_LOG_INFO, "KgcMod", fmt, ap);
    va_end(ap);
}
}  // namespace kgc
