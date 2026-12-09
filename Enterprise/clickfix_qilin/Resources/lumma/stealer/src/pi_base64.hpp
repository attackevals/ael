/**
 * Standalone C++ implementation of base64 encoding and decoding, based on code from 
 * https://web.mit.edu/freebsd/head/contrib/wpa/src/utils/base64.c
 * Modified to be position-independent
 * 
 * Reference:
 *      https://web.mit.edu/freebsd/head/contrib/wpa/src/utils/base64.c
 *      License and copyright info: https://web.mit.edu/freebsd/head/contrib/wpa/
*/

#pragma once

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
int PI_Base64Encode(const unsigned char* src, size_t src_len, unsigned char* dst_buf, size_t* dst_buf_len);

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
int PI_Base64DecodeInPlace(unsigned char* src, size_t src_len, size_t* out_len);