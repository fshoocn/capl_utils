#pragma once

#include <cstdint>
#include <string>
#include <vector>

using ByteArray = std::vector<uint8_t>;

// 将原始字节数据转换为小写十六进制字符串
std::string to_hex(const ByteArray& bytes);

// AES-CBC (PKCS#7 padding), key 16/24/32 bytes (AES-128/192/256)
ByteArray aes_cbc_pkcs7_encrypt(const uint8_t* plaintext, std::size_t plaintext_len,
					  const uint8_t* key, std::size_t key_len,
					  const uint8_t* iv, std::size_t iv_len);
ByteArray aes_cbc_pkcs7_decrypt(const uint8_t* ciphertext, std::size_t ciphertext_len,
					  const uint8_t* key, std::size_t key_len,
					  const uint8_t* iv, std::size_t iv_len);

// AES-128-CBC (ISO/IEC 9797-1 Method 2 padding), key/iv 16 bytes
ByteArray aes128_cbc_iso9797_m2_encrypt(const uint8_t* plaintext, std::size_t plaintext_len,
									   const uint8_t* key, std::size_t key_len,
									   const uint8_t* iv, std::size_t iv_len);
ByteArray aes128_cbc_iso9797_m2_decrypt(const uint8_t* ciphertext, std::size_t ciphertext_len,
									   const uint8_t* key, std::size_t key_len,
									   const uint8_t* iv, std::size_t iv_len);

// AES-ECB
ByteArray aes_ecb_encrypt(const uint8_t* plaintext, std::size_t plaintext_len,
						  const uint8_t* key, std::size_t key_len);
ByteArray aes_ecb_decrypt(const uint8_t* ciphertext, std::size_t ciphertext_len,
						  const uint8_t* key, std::size_t key_len);

// AES-GCM
ByteArray aes_gcm_encrypt(const uint8_t* plaintext, std::size_t plaintext_len,
						  const uint8_t* key, std::size_t key_len,
						  const uint8_t* iv, std::size_t iv_len);
ByteArray aes_gcm_decrypt(const uint8_t* ciphertext_w_tag, std::size_t ciphertext_w_tag_len,
						  const uint8_t* key, std::size_t key_len,
						  const uint8_t* iv, std::size_t iv_len);

// 摘要算法
ByteArray sha1(const uint8_t* data, std::size_t data_len);
ByteArray sha256(const uint8_t* data, std::size_t data_len);
ByteArray sha512(const uint8_t* data, std::size_t data_len);
ByteArray md5(const uint8_t* data, std::size_t data_len);

// 消息认证码
ByteArray hmac_sha256(const uint8_t* data, std::size_t data_len,
					  const uint8_t* key, std::size_t key_len);
ByteArray cmac_aes(const uint8_t* data, std::size_t data_len,
				   const uint8_t* key, std::size_t key_len);

// 密钥派生
ByteArray pbkdf2_hmac_sha256(const uint8_t* password, std::size_t password_len,
							 const uint8_t* salt, std::size_t salt_len,
							 unsigned int iterations, std::size_t key_len);

// 编解码
ByteArray base64_encode(const uint8_t* data, std::size_t data_len);
ByteArray base64_decode(const uint8_t* data, std::size_t data_len);

// 随机字节
ByteArray random_bytes(std::size_t length);
