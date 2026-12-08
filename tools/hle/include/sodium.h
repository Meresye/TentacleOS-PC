#pragma once

#include <stddef.h>

#define crypto_sign_BYTES 64
#define crypto_sign_PUBLICKEYBYTES 32

static inline int sodium_init(void) { return 0; }
/* The PC preview never trusts or launches firmware app bundles. */
static inline int crypto_sign_verify_detached(const unsigned char *signature,
                                              const unsigned char *message,
                                              unsigned long long message_length,
                                              const unsigned char *public_key) {
    (void)signature; (void)message; (void)message_length; (void)public_key;
    return -1;
}