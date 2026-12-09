/*
 * This file implements position-independent base64 encoding and decoding.
 */

#include "pi_base64.hpp"
#include "util.hpp"

/*
 * PI_Base64Encode:
 *      About:
 *          Performs position-independent base64 encoding.
 * 			On input, dst_buf_len contains the size of dst_buf, in bytes.
 * 			On output, dst_buf_len will contain the actual size of the encoded input.
 * 			Does not add a null byte at the end.
 * 			Failure occurs if destination buf is not big enough to hold encoded src.
 * 			This function is used in the logging framework.
 *      Result:
 *          Returns 0 on failure, non-0 value on success. 
 */ 
int PI_Base64Encode(const unsigned char* src, size_t src_len, unsigned char* dst_buf, size_t* dst_buf_len) {
    // ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/
	unsigned char base64_table[64];
	for (int i = 0; i < 26; i++) {
		base64_table[i] = 'A' + i;
		base64_table[26 + i] = 'a' + i;
	}
	for (int i = 0; i < 10; i++) {
		base64_table[52 + i] = '0' + i;
	}
	base64_table[62] = '+';
	base64_table[63] = '/';
    
    unsigned char *pos;
	const unsigned char *end, *in;
    size_t encoded_len;
	if (dst_buf == nullptr) {
		return 0;
	}
    if (dst_buf_len == nullptr || *dst_buf_len == 0) {
        return 0;
    }
    if (src_len == 0) {
        *dst_buf_len = 0;
        return 1;
    }
    encoded_len = (src_len / 3) * 4;
    if (src_len % 3 != 0) {
        encoded_len += 4; // include padding at end if needed
    }
    if (encoded_len > *dst_buf_len) {
        return 0;
    }
    
	end = src + src_len;
	in = src;
	pos = dst_buf;
	while (end - in >= 3) {
		*pos++ = base64_table[in[0] >> 2];
		*pos++ = base64_table[((in[0] & 0x03) << 4) | (in[1] >> 4)];
		*pos++ = base64_table[((in[1] & 0x0f) << 2) | (in[2] >> 6)];
		*pos++ = base64_table[in[2] & 0x3f];
		in += 3;
	}

	if (end - in) {
		*pos++ = base64_table[in[0] >> 2];
		if (end - in == 1) {
			*pos++ = base64_table[(in[0] & 0x03) << 4];
			*pos++ = '=';
		} else {
			*pos++ = base64_table[((in[0] & 0x03) << 4) |
					      (in[1] >> 4)];
			*pos++ = base64_table[(in[1] & 0x0f) << 2];
		}
		*pos++ = '=';
	}
	*dst_buf_len = pos - dst_buf;

	return 1;
}

/*
 * PI_Base64DecodeInPlace:
 *      About:
 *          Performs position-independent base64 decoding in place.
 * 			On output, out_len will contain the actual size of the decoded input.
 * 			Failure occurs if the base64 string is incorrectly formatted or padded.
 *      Result:
 *          Returns 0 on failure, non-0 value on success. 
 * 		MITRE ATT&CK Techniques:
 *          T1140: Deobfuscate/Decode Files or Information
 *      CTI:
 *          https://outpost24.com/blog/lummac2-anti-sandbox-technique-trigonometry-human-detection/
 * 			https://www.welivesecurity.com/en/eset-research/eset-takes-part-global-operation-disrupt-lumma-stealer/
 */
int PI_Base64DecodeInPlace(unsigned char* src, size_t src_len, size_t* out_len) {
	// ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/
	unsigned char base64_table[64];
	for (int i = 0; i < 26; i++) {
		base64_table[i] = 'A' + i;
		base64_table[26 + i] = 'a' + i;
	}
	for (int i = 0; i < 10; i++) {
		base64_table[52 + i] = '0' + i;
	}
	base64_table[62] = '+';
	base64_table[63] = '/';

	unsigned char decode_table[256];
	pi_memset(decode_table, 0x80, 256);

	for (int i = 0; i < sizeof(base64_table); i++) {
		decode_table[base64_table[i]] = (unsigned char) i;
	}
	decode_table['='] = 0;

	size_t count = 0;
	for (size_t i = 0; i < src_len; i++) {
		if (decode_table[src[i]] != 0x80)
			count++;
	}

	if (count == 0 || count % 4) {
		return 0;
	}

	unsigned char* pos = src;
	count = 0;
	int pad = 0;
	unsigned char block[4];
	for (size_t i = 0; i < src_len; i++) {
		unsigned char curr = decode_table[src[i]];
		if (curr == 0x80)
			continue;
		
		if (src[i] == '=') {
			pad++;
		}

		block[count] = curr;
		count++;
		if (count == 4) {
			*pos++ = (block[0] << 2) | (block[1] >> 4);
			*pos++ = (block[1] << 4) | (block[2] >> 2);
			*pos++ = (block[2] << 6) | block[3];
			count = 0;
			if (pad) {
				if (pad == 1)
					pos--;
				else if (pad == 2)
					pos -= 2;
				else {
					// Invalid padding
					return 0;
				}
				break;
			}
		}
	}
	*out_len = pos - src;
	pi_memset(pos, 0, src_len - *out_len);
	return 1;
}