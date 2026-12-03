#include "hmac_utils.h"
#include "mbedtls/md.h"

int hmac_sha256(const uint8_t *key, size_t key_len, const uint8_t *msg, size_t msg_len, uint8_t out[32])
{
    const mbedtls_md_info_t *md = mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);
    if (!md) return -1;
    return mbedtls_md_hmac(md, key, key_len, msg, msg_len, out);
}

void bytes_to_hex(const uint8_t *in, size_t in_len, char *out_hex, size_t out_hex_len)
{
    static const char hex[] = "0123456789abcdef";
    if (out_hex_len < in_len * 2 + 1) return;
    for (size_t i = 0; i < in_len; i++) {
        out_hex[i * 2] = hex[(in[i] >> 4) & 0xF];
        out_hex[i * 2 + 1] = hex[in[i] & 0xF];
    }
    out_hex[in_len * 2] = '\0';
}
