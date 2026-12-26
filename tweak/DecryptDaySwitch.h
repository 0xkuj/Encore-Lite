// decrypt.day downloads: on while this file exists. The control app makes it; EncoreStore (the buttons), EncoreInstaller (the version that is
// reported) and Install.m look for it.
#pragma once
#include <stdlib.h>
#include <unistd.h>

#define EL_DECRYPT_DAY_FILE "/private/var/tmp/encore-decryptday.on"
static inline int ELDecryptDayOn(void) { return access(EL_DECRYPT_DAY_FILE, F_OK) == 0; }

// iOS 16 cannot open the encryption of apps for iOS 26 and 27, so they have to come decrypted.
static inline int ELNeedsDecryptDay(const char *minimum) { return minimum && atoi(minimum) >= 26; }
