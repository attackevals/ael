/*
 * This file implements XOR encryption in place
 */

#include "xor.hpp"

/*
 * XorInPlace:
 *      About:
 *          XOR encrypts/decrypts the provided input using the provided key.
 *      Result:
 *          XOR encrypted/decrypted buffer.
 *      MITRE ATT&CK Techniques:
 *          T1027: Obfuscated Files or Information
 *          T1140: Deobfuscate/Decode Files or Information
 *      CTI:
 *          https://outpost24.com/blog/lummac2-anti-sandbox-technique-trigonometry-human-detection/
 */
void XorInPlace(unsigned char* input, size_t input_len, unsigned char* key, size_t key_len) {
    if (key_len == 0) {
        return;
    }
    for (size_t i = 0; i < input_len; i++) {
        input[i] = input[i] ^ key[i % key_len];
    }
}