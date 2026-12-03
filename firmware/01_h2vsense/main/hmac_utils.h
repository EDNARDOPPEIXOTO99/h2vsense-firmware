#pragma once
#include <stddef.h>
#include <stdint.h>
int hmac_sha256(const uint8_t *key, size_t key_len, const uint8_t *msg, size_t msg_len, uint8_t out[32]);
void bytes_to_hex(const uint8_t *in, size_t in_len, char *out_hex, size_t out_hex_len);
