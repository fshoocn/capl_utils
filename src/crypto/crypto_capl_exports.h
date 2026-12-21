//
// Created by fanshuhua on 2026/6/4.
//

#ifndef CAPLUTILS_CRYPTO_CAPL_EXPORTS_H
#define CAPLUTILS_CRYPTO_CAPL_EXPORTS_H
#include <cstddef>
#include <cstdint>
#include <vector>
#include "CCL/cdll.h"

// 返回值: >=0 表示输出字节数, <0 表示错误码
enum CryptoErrorCode {
    // 参数错误
    CRYPTO_INVALID_ARG = -1,
    // 内部异常
    CRYPTO_EXCEPTION = -2,
    // 缓冲区不足
    CRYPTO_BUFFER_TOO_SMALL = -3
};

extern const std::vector<CAPL_DLL_INFO5> Crypto_Export_List;

CryptoErrorCode CAPLEXPORT CAPLPASCAL CryptoSha256(const uint8_t* input, unsigned long inputSize,
                                        uint8_t* outBytes, unsigned long outSize);

CryptoErrorCode CAPLEXPORT CAPLPASCAL CryptoMd5(const uint8_t* input, unsigned long inputSize,
                          uint8_t* outBytes, unsigned long outSize);

CryptoErrorCode CAPLEXPORT CAPLPASCAL CryptoAesCbcPkcs7Encrypt(const uint8_t* plaintext, unsigned long plaintextSize,
                                    const uint8_t* key, unsigned long keySize,
                                    const uint8_t* iv, unsigned long ivSize,
                                    uint8_t* outBytes,
                                    unsigned long outSize);

CryptoErrorCode CAPLEXPORT CAPLPASCAL CryptoAesCbcPkcs7Decrypt(const uint8_t* ciphertext, unsigned long ciphertextSize,
                                    const uint8_t* key, unsigned long keySize,
                                    const uint8_t* iv, unsigned long ivSize,
                                    uint8_t* outBytes,
                                    unsigned long outSize);

CryptoErrorCode CAPLEXPORT CAPLPASCAL CryptoAes128CbcIso9797M2Encrypt(const uint8_t* plaintext, unsigned long plaintextSize,
                                    const uint8_t* key, unsigned long keySize,
                                    const uint8_t* iv, unsigned long ivSize,
                                    uint8_t* outBytes,
                                    unsigned long outSize);

CryptoErrorCode CAPLEXPORT CAPLPASCAL CryptoAes128CbcIso9797M2Decrypt(const uint8_t* ciphertext, unsigned long ciphertextSize,
                                    const uint8_t* key, unsigned long keySize,
                                    const uint8_t* iv, unsigned long ivSize,
                                    uint8_t* outBytes,
                                    unsigned long outSize);

CryptoErrorCode CAPLEXPORT CAPLPASCAL CryptoHmacSha256(const uint8_t* input, unsigned long inputSize,
                                 const uint8_t* key, unsigned long keySize,
                                 uint8_t* outBytes,
                                 unsigned long outSize);

CryptoErrorCode CAPLEXPORT CAPLPASCAL CryptoCmacAes(const uint8_t* input, unsigned long inputSize,
                              const uint8_t* key, unsigned long keySize,
                              uint8_t* outBytes,
                              unsigned long outSize);

CryptoErrorCode CAPLEXPORT CAPLPASCAL CryptoBase64Encode(const uint8_t* input, unsigned long inputSize,
                                   uint8_t* outBytes, unsigned long outSize);

CryptoErrorCode CAPLEXPORT CAPLPASCAL CryptoBase64Decode(const uint8_t* input, unsigned long inputSize,
                                   uint8_t* outBytes, unsigned long outSize);

#endif //CAPLUTILS_CRYPTO_CAPL_EXPORTS_H
