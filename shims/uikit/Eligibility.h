#pragma once
#include <stdbool.h>
#include <string.h>
#include <strings.h>

#include "../common/ApplicationPath.h"

static unsigned encore_major(const char *version) {
    if (!version || !*version) return 0;
    unsigned major = 0;
    for (int part = 0; ; ++part) {
        if (part >= 3 || *version < '0' || *version > '9') return 0;
        unsigned n = 0;
        const char *start = version;
        do {
            if (version - start >= (part ? 3 : 5)) return 0;
            n = n * 10 + (*version++ - '0');
            if (n > (part ? 255 : 65535)) return 0;
        } while (*version >= '0' && *version <= '9');
        if (!part) major = n;
        if (!*version) return major;
        if (*version++ != '.') return 0;
    }
}

static bool encore_third_party(const char *identifier, const char *type) {
    if (!identifier || !*identifier || *identifier == '.' || strstr(identifier, "..")) return false;
    for (const char *p = identifier; *p; ++p) {
        if (*p == '.' && !p[1]) return false;
        if (!strchr("0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ.-", *p)) return false;
    }
    return type && !strcmp(type, "APPL") && strncasecmp(identifier, "com.apple.", 10);
}

static inline bool encore_eligible(int os, const char *identifier, const char *type, const char *minimum) {
    return os == 16 && encore_third_party(identifier, type) && encore_major(minimum) >= 17;
}

// Apps built with a newer SDK can call newer selectors even when they deploy to this OS.
static inline bool encore_modern_eligible(int os, const char *identifier, const char *type,
                                          const char *minimum, const char *sdk) {
    if (os < 17 || !encore_third_party(identifier, type)) return false;
    unsigned target = encore_major(minimum);
    if (!target) return false;
    return target > (unsigned)os ||
           (sdk && !strncmp(sdk, "iphoneos", 8) && encore_major(sdk + 8) > (unsigned)os);
}
