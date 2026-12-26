#pragma once
#include <stdbool.h>
#include <string.h>
#include <strings.h>

#include "../common/ApplicationPath.h"
#include "../common/SystemVersion.h"

static bool encore_app_identifier(const char *identifier, const char *type) {
    if (!identifier || !*identifier || *identifier == '.' || strstr(identifier, "..")) return false;
    for (const char *p = identifier; *p; ++p) {
        if (*p == '.' && !p[1]) return false;
        if (!strchr("0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ.-", *p)) return false;
    }
    return type && !strcmp(type, "APPL");
}

// Call only after encore_application_path has identified a user app.
// This includes Apple apps distributed through the App Store.
static inline bool encore_eligible(uint32_t host, const char *identifier, const char *type, const char *minimum) {
    return (host >> 16) == 16 && encore_app_identifier(identifier, type) && encore_target_version(minimum) > host;
}

// iOS 17 and later. Apps built with a newer SDK can call newer selectors even when they deploy to this OS.
static inline bool encore_modern_eligible(int os, const char *identifier, const char *type,
                                          const char *minimum, const char *sdk) {
    if (os < 17 || !encore_app_identifier(identifier, type) || !strncasecmp(identifier, "com.apple.", 10)) return false;
    const unsigned target = encore_target_version(minimum) >> 16;
    if (!target) return false;
    return target > (unsigned)os ||
           (sdk && !strncmp(sdk, "iphoneos", 8) && (encore_target_version(sdk + 8) >> 16) > (unsigned)os);
}
