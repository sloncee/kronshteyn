#pragma once
#include <uf_ui.h>
#include <cstdio>
#include <cstring>

inline void logMsg(const char* msg) {
    UF_UI_open_listing_window();
    UF_UI_write_listing_window(msg);
    UF_UI_write_listing_window("\n");
}

inline void d2s(char* buf, int sz, double v) {
    sprintf_s(buf, sz, "%.4f", v);
}

#define NX_CHECK(call, retval)  {                              \
    int _err = (call);                                          \
    if (_err != 0) {                                            \
        char _buf[256];                                         \
        sprintf_s(_buf, "[NX ERROR %d]: " #call, _err);      \
        logMsg(_buf);                                           \
        return (retval);                                        \
    }                                                           \
}
