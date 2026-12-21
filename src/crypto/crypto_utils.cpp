#include "crypto_utils.h"

// Crypto++ 头文件
#include "cryptopp/aes.h"
#include "cryptopp/modes.h"
#include "cryptopp/gcm.h"
#include "cryptopp/filters.h"
#include "cryptopp/sha.h"
#define CRYPTOPP_ENABLE_NAMESPACE_WEAK 1
#include "cryptopp/md5.h"
#include "cryptopp/hmac.h"
#include "cryptopp/cmac.h"
#include "cryptopp/base64.h"
#include "cryptopp/hex.h"
#include "cryptopp/secblock.h"
#include "cryptopp/pwdbased.h"
#include "cryptopp/osrng.h"

#include <stdexcept>
#include <string>

using namespace CryptoPP;

namespace {

std::string BytesToString(const uint8_t* data, std::size_t len)
{
    if (len == 0) {
        return {};
    }
    if (data == nullptr) {
        throw std::invalid_argument("null data with non-zero length");
    }
    return std::string(reinterpret_cast<const char*>(data), len);
}

ByteArray StringToBytes(const std::string& s)
{
    return ByteArray(reinterpret_cast<const uint8_t*>(s.data()),
                     reinterpret_cast<const uint8_t*>(s.data()) + s.size());
}

} // namespace

// ---------------------------------------------------------------------------
// 辅助函数: 原始字节 -> 小写十六进制字符串
// ---------------------------------------------------------------------------
std::string to_hex(const ByteArray& bytes)
{
    std::string result;
    HexEncoder encoder(new StringSink(result), false /*uppercase=false*/);
    encoder.Put(reinterpret_cast<const byte*>(bytes.data()), bytes.size());
    encoder.MessageEnd();
    return result;
}

// ---------------------------------------------------------------------------
// AES-CBC with PKCS#7 padding
// ---------------------------------------------------------------------------
ByteArray aes_cbc_pkcs7_encrypt(const uint8_t* plaintext, std::size_t plaintext_len,
                                const uint8_t* key, std::size_t key_len,
                                const uint8_t* iv, std::size_t iv_len)
{
    // AES-128/192/256
    if ((key_len != 16 && key_len != 24 && key_len != 32) || iv_len != AES::BLOCKSIZE)
        throw std::invalid_argument("AES-CBC requires a 16/24/32-byte key and a 16-byte IV");

    const std::string plaintext_s = BytesToString(plaintext, plaintext_len);
    const std::string key_s = BytesToString(key, key_len);
    const std::string iv_s = BytesToString(iv, iv_len);

    std::string ciphertext;
    CBC_Mode<AES>::Encryption enc;
    enc.SetKeyWithIV(
        reinterpret_cast<const byte*>(key_s.data()), key_s.size(),
        reinterpret_cast<const byte*>(iv_s.data()));
    StringSource ss(plaintext_s, true,
        new StreamTransformationFilter(enc,
            new StringSink(ciphertext)));
    return StringToBytes(ciphertext);
}

ByteArray aes_cbc_pkcs7_decrypt(const uint8_t* ciphertext, std::size_t ciphertext_len,
                                const uint8_t* key, std::size_t key_len,
                                const uint8_t* iv, std::size_t iv_len)
{
    // AES-128/192/256
    if ((key_len != 16 && key_len != 24 && key_len != 32) || iv_len != AES::BLOCKSIZE)
        throw std::invalid_argument("AES-CBC requires a 16/24/32-byte key and a 16-byte IV");
    if (ciphertext_len == 0 || ciphertext_len % AES::BLOCKSIZE != 0)
        throw std::invalid_argument("AES-CBC ciphertext must contain complete blocks");

    const std::string ciphertext_s = BytesToString(ciphertext, ciphertext_len);
    const std::string key_s = BytesToString(key, key_len);
    const std::string iv_s = BytesToString(iv, iv_len);

    std::string recovered;
    CBC_Mode<AES>::Decryption dec;
    dec.SetKeyWithIV(
        reinterpret_cast<const byte*>(key_s.data()), key_s.size(),
        reinterpret_cast<const byte*>(iv_s.data()));
    StringSource ss(ciphertext_s, true,
        new StreamTransformationFilter(dec,
            new StringSink(recovered)));
    return StringToBytes(recovered);
}

// ---------------------------------------------------------------------------
// AES-128-CBC with ISO/IEC 9797-1 Method 2 padding
// ---------------------------------------------------------------------------
ByteArray aes128_cbc_iso9797_m2_encrypt(const uint8_t* plaintext, std::size_t plaintext_len,
                                       const uint8_t* key, std::size_t key_len,
                                       const uint8_t* iv, std::size_t iv_len)
{
    if (key_len != AES::DEFAULT_KEYLENGTH || iv_len != AES::BLOCKSIZE)
        throw std::invalid_argument("AES-128-CBC requires a 16-byte key and IV");

    const std::string plaintext_s = BytesToString(plaintext, plaintext_len);
    const std::string key_s = BytesToString(key, key_len);
    const std::string iv_s = BytesToString(iv, iv_len);

    std::string ciphertext;
    CBC_Mode<AES>::Encryption enc;
    enc.SetKeyWithIV(
        reinterpret_cast<const byte*>(key_s.data()), key_s.size(),
        reinterpret_cast<const byte*>(iv_s.data()));
    StringSource ss(plaintext_s, true,
        new StreamTransformationFilter(enc, new StringSink(ciphertext),
            BlockPaddingSchemeDef::ONE_AND_ZEROS_PADDING));
    return StringToBytes(ciphertext);
}

ByteArray aes128_cbc_iso9797_m2_decrypt(const uint8_t* ciphertext, std::size_t ciphertext_len,
                                       const uint8_t* key, std::size_t key_len,
                                       const uint8_t* iv, std::size_t iv_len)
{
    if (key_len != AES::DEFAULT_KEYLENGTH || iv_len != AES::BLOCKSIZE)
        throw std::invalid_argument("AES-128-CBC requires a 16-byte key and IV");
    if (ciphertext_len == 0 || ciphertext_len % AES::BLOCKSIZE != 0)
        throw std::invalid_argument("AES-CBC ciphertext must contain complete blocks");

    const std::string ciphertext_s = BytesToString(ciphertext, ciphertext_len);
    const std::string key_s = BytesToString(key, key_len);
    const std::string iv_s = BytesToString(iv, iv_len);

    std::string recovered;
    CBC_Mode<AES>::Decryption dec;
    dec.SetKeyWithIV(
        reinterpret_cast<const byte*>(key_s.data()), key_s.size(),
        reinterpret_cast<const byte*>(iv_s.data()));
    StringSource ss(ciphertext_s, true,
        new StreamTransformationFilter(dec, new StringSink(recovered),
            BlockPaddingSchemeDef::ONE_AND_ZEROS_PADDING));
    return StringToBytes(recovered);
}

// ---------------------------------------------------------------------------
// AES-ECB
// ---------------------------------------------------------------------------
ByteArray aes_ecb_encrypt(const uint8_t* plaintext, std::size_t plaintext_len,
                          const uint8_t* key, std::size_t key_len)
{
    const std::string plaintext_s = BytesToString(plaintext, plaintext_len);
    const std::string key_s = BytesToString(key, key_len);

    std::string ciphertext;
    ECB_Mode<AES>::Encryption enc;
    enc.SetKey(reinterpret_cast<const byte*>(key_s.data()), key_s.size());
    StringSource ss(plaintext_s, true,
        new StreamTransformationFilter(enc,
            new StringSink(ciphertext)));
    return StringToBytes(ciphertext);
}

ByteArray aes_ecb_decrypt(const uint8_t* ciphertext, std::size_t ciphertext_len,
                          const uint8_t* key, std::size_t key_len)
{
    const std::string ciphertext_s = BytesToString(ciphertext, ciphertext_len);
    const std::string key_s = BytesToString(key, key_len);

    std::string recovered;
    ECB_Mode<AES>::Decryption dec;
    dec.SetKey(reinterpret_cast<const byte*>(key_s.data()), key_s.size());
    StringSource ss(ciphertext_s, true,
        new StreamTransformationFilter(dec,
            new StringSink(recovered)));
    return StringToBytes(recovered);
}

// ---------------------------------------------------------------------------
// AES-GCM
// 加密: 返回 ciphertext || auth_tag (最后 16 字节是 tag)
// 解密: 认证失败时抛出 std::runtime_error
// ---------------------------------------------------------------------------
static constexpr int GCM_TAG_SIZE = 16;

ByteArray aes_gcm_encrypt(const uint8_t* plaintext, std::size_t plaintext_len,
                          const uint8_t* key, std::size_t key_len,
                          const uint8_t* iv, std::size_t iv_len)
{
    const std::string plaintext_s = BytesToString(plaintext, plaintext_len);
    const std::string key_s = BytesToString(key, key_len);
    const std::string iv_s = BytesToString(iv, iv_len);

    std::string ciphertext;
    GCM<AES>::Encryption enc;
    enc.SetKeyWithIV(
        reinterpret_cast<const byte*>(key_s.data()), key_s.size(),
        reinterpret_cast<const byte*>(iv_s.data()), iv_s.size());
    StringSource ss(plaintext_s, true,
        new AuthenticatedEncryptionFilter(enc,
            new StringSink(ciphertext), false, GCM_TAG_SIZE));
    return StringToBytes(ciphertext); // ciphertext || 16 字节 tag
}

ByteArray aes_gcm_decrypt(const uint8_t* ciphertext_w_tag, std::size_t ciphertext_w_tag_len,
                          const uint8_t* key, std::size_t key_len,
                          const uint8_t* iv, std::size_t iv_len)
{
    const std::string ciphertext_s = BytesToString(ciphertext_w_tag, ciphertext_w_tag_len);
    const std::string key_s = BytesToString(key, key_len);
    const std::string iv_s = BytesToString(iv, iv_len);

    std::string recovered;
    GCM<AES>::Decryption dec;
    dec.SetKeyWithIV(
        reinterpret_cast<const byte*>(key_s.data()), key_s.size(),
        reinterpret_cast<const byte*>(iv_s.data()), iv_s.size());
    AuthenticatedDecryptionFilter df(dec,
        new StringSink(recovered),
        AuthenticatedDecryptionFilter::DEFAULT_FLAGS, GCM_TAG_SIZE);
    StringSource ss(ciphertext_s, true, new Redirector(df));
    if (!df.GetLastResult())
        throw std::runtime_error("AES-GCM: authentication failed");
    return StringToBytes(recovered);
}

// ---------------------------------------------------------------------------
// SHA-1 (遗留算法)
// ---------------------------------------------------------------------------
ByteArray sha1(const uint8_t* data, std::size_t data_len)
{
    const std::string data_s = BytesToString(data, data_len);

    std::string digest;
    SHA1 hash;
    StringSource ss(data_s, true,
        new HashFilter(hash, new StringSink(digest)));
    return StringToBytes(digest);
}

// ---------------------------------------------------------------------------
// SHA-256
// ---------------------------------------------------------------------------
ByteArray sha256(const uint8_t* data, std::size_t data_len)
{
    const std::string data_s = BytesToString(data, data_len);

    std::string digest;
    SHA256 hash;
    StringSource ss(data_s, true,
        new HashFilter(hash, new StringSink(digest)));
    return StringToBytes(digest);
}

// ---------------------------------------------------------------------------
// SHA-512
// ---------------------------------------------------------------------------
ByteArray sha512(const uint8_t* data, std::size_t data_len)
{
    const std::string data_s = BytesToString(data, data_len);

    std::string digest;
    SHA512 hash;
    StringSource ss(data_s, true,
        new HashFilter(hash, new StringSink(digest)));
    return StringToBytes(digest);
}

// ---------------------------------------------------------------------------
// MD5 (弱算法)
// ---------------------------------------------------------------------------
ByteArray md5(const uint8_t* data, std::size_t data_len)
{
    const std::string data_s = BytesToString(data, data_len);

    std::string digest;
    Weak::MD5 hash;
    StringSource ss(data_s, true,
        new HashFilter(hash, new StringSink(digest)));
    return StringToBytes(digest);
}

// ---------------------------------------------------------------------------
// HMAC-SHA256
// ---------------------------------------------------------------------------
ByteArray hmac_sha256(const uint8_t* data, std::size_t data_len,
                      const uint8_t* key, std::size_t key_len)
{
    const std::string data_s = BytesToString(data, data_len);
    const std::string key_s = BytesToString(key, key_len);

    std::string mac;
    HMAC<SHA256> hmac(
        reinterpret_cast<const byte*>(key_s.data()), key_s.size());
    StringSource ss(data_s, true,
        new HashFilter(hmac, new StringSink(mac)));
    return StringToBytes(mac);
}

// ---------------------------------------------------------------------------
// CMAC-AES: key=16/24/32 字节, 返回原始 16 字节 MAC
// ---------------------------------------------------------------------------
ByteArray cmac_aes(const uint8_t* data, std::size_t data_len,
                   const uint8_t* key, std::size_t key_len)
{
    const std::string data_s = BytesToString(data, data_len);
    const std::string key_s = BytesToString(key, key_len);

    std::string mac;
    CMAC<AES> cmac(
        reinterpret_cast<const byte*>(key_s.data()), key_s.size());
    StringSource ss(data_s, true,
        new HashFilter(cmac, new StringSink(mac)));
    return StringToBytes(mac);
}

// ---------------------------------------------------------------------------
// PBKDF2-HMAC-SHA256
// ---------------------------------------------------------------------------
ByteArray pbkdf2_hmac_sha256(const uint8_t* password, std::size_t password_len,
                             const uint8_t* salt, std::size_t salt_len,
                             unsigned int iterations, std::size_t key_len)
{
    const std::string password_s = BytesToString(password, password_len);
    const std::string salt_s = BytesToString(salt, salt_len);

    SecByteBlock derived(key_len);
    PKCS5_PBKDF2_HMAC<SHA256> pbkdf;
    pbkdf.DeriveKey(
        derived, derived.size(), 0,
        reinterpret_cast<const byte*>(password_s.data()), password_s.size(),
        reinterpret_cast<const byte*>(salt_s.data()),     salt_s.size(),
        iterations);
    return ByteArray(derived.begin(), derived.end());
}

// ---------------------------------------------------------------------------
// Base64
// ---------------------------------------------------------------------------
ByteArray base64_encode(const uint8_t* data, std::size_t data_len)
{
    const std::string data_s = BytesToString(data, data_len);

    std::string encoded;
    StringSource ss(data_s, true,
        new Base64Encoder(new StringSink(encoded), false /*insertLineBreaks=false*/));
    return StringToBytes(encoded);
}

ByteArray base64_decode(const uint8_t* data, std::size_t data_len)
{
    const std::string data_s = BytesToString(data, data_len);

    std::string decoded;
    StringSource ss(data_s, true,
        new Base64Decoder(new StringSink(decoded)));
    return StringToBytes(decoded);
}

// ---------------------------------------------------------------------------
// 安全随机字节
// ---------------------------------------------------------------------------
ByteArray random_bytes(std::size_t length)
{
    AutoSeededRandomPool rng;
    SecByteBlock buf(length);
    rng.GenerateBlock(buf, length);
    return ByteArray(buf.begin(), buf.end());
}
