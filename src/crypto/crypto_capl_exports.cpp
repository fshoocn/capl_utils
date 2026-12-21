//
// Created by fanshuhua on 2026/6/4.
//

#include "crypto_capl_exports.h"
#include "crypto_utils.h"

const std::vector<CAPL_DLL_INFO5> Crypto_Export_List = {
    {"CryptoSha256",      reinterpret_cast<CAPL_FARCALL>(CryptoSha256),      CAPL_CONTEXT_ALL, "Crypto", "SHA-256, bytes in/out",          'L', 4, "BDBD", "\001\000\001\000", {"input","inputSize","outBytes","outSize"},       CAPL_FUNCTION_FLAG_DEFAULT},
    {"CryptoMd5",         reinterpret_cast<CAPL_FARCALL>(CryptoMd5),         CAPL_CONTEXT_ALL, "Crypto", "MD5, bytes in/out",              'L', 4, "BDBD", "\001\000\001\000", {"input","inputSize","outBytes","outSize"},       CAPL_FUNCTION_FLAG_DEFAULT},
    {"CryptoAesCbcPkcs7Encrypt",reinterpret_cast<CAPL_FARCALL>(CryptoAesCbcPkcs7Encrypt),CAPL_CONTEXT_ALL,"Crypto","AES-CBC PKCS#7 encrypt",        'L', 8, "BDBDBDBD","\001\000\001\000\001\000\001\000",{"plaintext","plaintextSize","key","keySize","iv","ivSize","outBytes","outSize"},CAPL_FUNCTION_FLAG_DEFAULT},
    {"CryptoAesCbcPkcs7Decrypt",reinterpret_cast<CAPL_FARCALL>(CryptoAesCbcPkcs7Decrypt),CAPL_CONTEXT_ALL,"Crypto","AES-CBC PKCS#7 decrypt",        'L', 8, "BDBDBDBD","\001\000\001\000\001\000\001\000",{"ciphertext","ciphertextSize","key","keySize","iv","ivSize","outBytes","outSize"},CAPL_FUNCTION_FLAG_DEFAULT},
    {"CryptoAes128CbcIso9797M2Encrypt",reinterpret_cast<CAPL_FARCALL>(CryptoAes128CbcIso9797M2Encrypt),CAPL_CONTEXT_ALL,"Crypto","AES-128-CBC ISO9797-1 M2 encrypt",'L',8,"BDBDBDBD","\001\000\001\000\001\000\001\000",{"plaintext","plaintextSize","key","keySize","iv","ivSize","outBytes","outSize"},CAPL_FUNCTION_FLAG_DEFAULT},
    {"CryptoAes128CbcIso9797M2Decrypt",reinterpret_cast<CAPL_FARCALL>(CryptoAes128CbcIso9797M2Decrypt),CAPL_CONTEXT_ALL,"Crypto","AES-128-CBC ISO9797-1 M2 decrypt",'L',8,"BDBDBDBD","\001\000\001\000\001\000\001\000",{"ciphertext","ciphertextSize","key","keySize","iv","ivSize","outBytes","outSize"},CAPL_FUNCTION_FLAG_DEFAULT},
    {"CryptoHmacSha256",   reinterpret_cast<CAPL_FARCALL>(CryptoHmacSha256),  CAPL_CONTEXT_ALL, "Crypto", "HMAC-SHA256, bytes in/out",      'L', 6, "BDBDBD", "\001\000\001\000\001\000", {"input","inputSize","key","keySize","outBytes","outSize"},CAPL_FUNCTION_FLAG_DEFAULT},
    {"CryptoCmacAes",      reinterpret_cast<CAPL_FARCALL>(CryptoCmacAes),     CAPL_CONTEXT_ALL, "Crypto", "CMAC-AES, bytes in/out",         'L', 6, "BDBDBD", "\001\000\001\000\001\000", {"input","inputSize","key","keySize","outBytes","outSize"},CAPL_FUNCTION_FLAG_DEFAULT},
    {"CryptoBase64Encode", reinterpret_cast<CAPL_FARCALL>(CryptoBase64Encode), CAPL_CONTEXT_ALL, "Crypto", "Base64 encode, bytes in/out",   'L', 4, "BDBD", "\001\000\001\000", {"input","inputSize","outBytes","outSize"},       CAPL_FUNCTION_FLAG_DEFAULT},
    {"CryptoBase64Decode", reinterpret_cast<CAPL_FARCALL>(CryptoBase64Decode), CAPL_CONTEXT_ALL, "Crypto", "Base64 decode, bytes in/out",   'L', 4, "BDBD", "\001\000\001\000", {"input","inputSize","outBytes","outSize"},       CAPL_FUNCTION_FLAG_DEFAULT},
};

// 辅助宏: 执行 crypto_utils 调用并将结果写入输出缓冲区
// 若成功返回实际写入字节数, 否则返回对应错误码
static int copy_result(const ByteArray& result, uint8_t* outBytes, unsigned long outSize)
{
    if (outBytes == nullptr || outSize < static_cast<unsigned long>(result.size()))
        return CRYPTO_BUFFER_TOO_SMALL;
    std::memcpy(outBytes, result.data(), result.size());
    return static_cast<int>(result.size());
}

CryptoErrorCode CAPLEXPORT CAPLPASCAL CryptoSha256(const uint8_t* input, unsigned long inputSize,
                                                    uint8_t* outBytes, unsigned long outSize)
{
    if (input == nullptr && inputSize != 0) return CRYPTO_INVALID_ARG;
    try {
        const ByteArray result = sha256(input, inputSize);
        return static_cast<CryptoErrorCode>(copy_result(result, outBytes, outSize));
    } catch (...) {
        return CRYPTO_EXCEPTION;
    }
}

CryptoErrorCode CAPLEXPORT CAPLPASCAL CryptoMd5(const uint8_t* input, unsigned long inputSize,
                                                  uint8_t* outBytes, unsigned long outSize)
{
    if (input == nullptr && inputSize != 0) return CRYPTO_INVALID_ARG;
    try {
        const ByteArray result = md5(input, inputSize);
        return static_cast<CryptoErrorCode>(copy_result(result, outBytes, outSize));
    } catch (...) {
        return CRYPTO_EXCEPTION;
    }
}

CryptoErrorCode CAPLEXPORT CAPLPASCAL CryptoAesCbcPkcs7Encrypt(const uint8_t* plaintext, unsigned long plaintextSize,
                                                                 const uint8_t* key, unsigned long keySize,
                                                                 const uint8_t* iv, unsigned long ivSize,
                                                                 uint8_t* outBytes, unsigned long outSize)
{
    if (plaintext == nullptr || key == nullptr || iv == nullptr ||
        (keySize != 16 && keySize != 24 && keySize != 32) || ivSize != 16) return CRYPTO_INVALID_ARG;
    try {
        const ByteArray result = aes_cbc_pkcs7_encrypt(plaintext, plaintextSize, key, keySize, iv, ivSize);
        return static_cast<CryptoErrorCode>(copy_result(result, outBytes, outSize));
    } catch (...) {
        return CRYPTO_EXCEPTION;
    }
}

CryptoErrorCode CAPLEXPORT CAPLPASCAL CryptoAesCbcPkcs7Decrypt(const uint8_t* ciphertext, unsigned long ciphertextSize,
                                                                 const uint8_t* key, unsigned long keySize,
                                                                 const uint8_t* iv, unsigned long ivSize,
                                                                 uint8_t* outBytes, unsigned long outSize)
{
    if (ciphertext == nullptr || key == nullptr || iv == nullptr ||
        (keySize != 16 && keySize != 24 && keySize != 32) || ivSize != 16 ||
        ciphertextSize == 0 || ciphertextSize % 16 != 0) return CRYPTO_INVALID_ARG;
    try {
        const ByteArray result = aes_cbc_pkcs7_decrypt(ciphertext, ciphertextSize, key, keySize, iv, ivSize);
        return static_cast<CryptoErrorCode>(copy_result(result, outBytes, outSize));
    } catch (...) {
        return CRYPTO_EXCEPTION;
    }
}

CryptoErrorCode CAPLEXPORT CAPLPASCAL CryptoAes128CbcIso9797M2Encrypt(const uint8_t* plaintext, unsigned long plaintextSize,
                                                                       const uint8_t* key, unsigned long keySize,
                                                                       const uint8_t* iv, unsigned long ivSize,
                                                                       uint8_t* outBytes, unsigned long outSize)
{
    if ((plaintext == nullptr && plaintextSize != 0) || key == nullptr || iv == nullptr ||
        keySize != 16 || ivSize != 16) return CRYPTO_INVALID_ARG;
    try {
        const ByteArray result = aes128_cbc_iso9797_m2_encrypt(plaintext, plaintextSize, key, keySize, iv, ivSize);
        return static_cast<CryptoErrorCode>(copy_result(result, outBytes, outSize));
    } catch (...) {
        return CRYPTO_EXCEPTION;
    }
}

CryptoErrorCode CAPLEXPORT CAPLPASCAL CryptoAes128CbcIso9797M2Decrypt(const uint8_t* ciphertext, unsigned long ciphertextSize,
                                                                       const uint8_t* key, unsigned long keySize,
                                                                       const uint8_t* iv, unsigned long ivSize,
                                                                       uint8_t* outBytes, unsigned long outSize)
{
    if (ciphertext == nullptr || key == nullptr || iv == nullptr || keySize != 16 || ivSize != 16 ||
        ciphertextSize == 0 || ciphertextSize % 16 != 0) return CRYPTO_INVALID_ARG;
    try {
        const ByteArray result = aes128_cbc_iso9797_m2_decrypt(ciphertext, ciphertextSize, key, keySize, iv, ivSize);
        return static_cast<CryptoErrorCode>(copy_result(result, outBytes, outSize));
    } catch (...) {
        return CRYPTO_EXCEPTION;
    }
}

CryptoErrorCode CAPLEXPORT CAPLPASCAL CryptoHmacSha256(const uint8_t* input, unsigned long inputSize,
                                                        const uint8_t* key, unsigned long keySize,
                                                        uint8_t* outBytes, unsigned long outSize)
{
    if (input == nullptr && inputSize != 0) return CRYPTO_INVALID_ARG;
    if (key == nullptr || keySize == 0) return CRYPTO_INVALID_ARG;
    try {
        const ByteArray result = hmac_sha256(input, inputSize, key, keySize);
        return static_cast<CryptoErrorCode>(copy_result(result, outBytes, outSize));
    } catch (...) {
        return CRYPTO_EXCEPTION;
    }
}

CryptoErrorCode CAPLEXPORT CAPLPASCAL CryptoCmacAes(const uint8_t* input, unsigned long inputSize,
                                                     const uint8_t* key, unsigned long keySize,
                                                     uint8_t* outBytes, unsigned long outSize)
{
    if (input == nullptr && inputSize != 0) return CRYPTO_INVALID_ARG;
    if (key == nullptr || keySize == 0) return CRYPTO_INVALID_ARG;
    try {
        const ByteArray result = cmac_aes(input, inputSize, key, keySize);
        return static_cast<CryptoErrorCode>(copy_result(result, outBytes, outSize));
    } catch (...) {
        return CRYPTO_EXCEPTION;
    }
}

CryptoErrorCode CAPLEXPORT CAPLPASCAL CryptoBase64Encode(const uint8_t* input, unsigned long inputSize,
                                                          uint8_t* outBytes, unsigned long outSize)
{
    if (input == nullptr && inputSize != 0) return CRYPTO_INVALID_ARG;
    try {
        const ByteArray result = base64_encode(input, inputSize);
        return static_cast<CryptoErrorCode>(copy_result(result, outBytes, outSize));
    } catch (...) {
        return CRYPTO_EXCEPTION;
    }
}

CryptoErrorCode CAPLEXPORT CAPLPASCAL CryptoBase64Decode(const uint8_t* input, unsigned long inputSize,
                                                          uint8_t* outBytes, unsigned long outSize)
{
    if (input == nullptr && inputSize != 0) return CRYPTO_INVALID_ARG;
    try {
        const ByteArray result = base64_decode(input, inputSize);
        return static_cast<CryptoErrorCode>(copy_result(result, outBytes, outSize));
    } catch (...) {
        return CRYPTO_EXCEPTION;
    }
}
