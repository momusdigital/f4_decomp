// Functions of CryptLibrary/Hasher in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1425e6e10
namespace ns_CryptLibrary_Hasher_256_Calculate {
// CryptLibrary_Hasher_256_Calculate: SHA-256 helper. The caller must provide at least 32 bytes
// of space for the digest; otherwise no hashing is performed.
extern "C" void sha256_init(void* state);
extern "C" void sha256_process(void* state, const void* data, unsigned int length);
extern "C" int  sha256_done_2(void* state, unsigned char* out);

struct Sha256State {
    unsigned char bytes[264];
};

bool CryptLibrary_Hasher_256_Calculate(const void* data, unsigned int length, unsigned char* out, size_t outSize)
{
    if (outSize < 0x20)
        return false;
    Sha256State state;
    sha256_init(&state);
    sha256_process(&state, data, length);
    sha256_done_2(&state, out);
    return true;
}
}   // namespace ns_CryptLibrary_Hasher_256_Calculate

// @f4 0x1425e6e90
namespace ns_CryptLibrary_Hasher_160_Calculate {
// Callees: the local object is constructed, then told about the two inputs.
void sha1_init(void* obj);
void sha1_process(void* obj, void* source, uint32_t count);
void sha1_done(void* obj, void* text);

struct LocalBuffer {
    char bytes[0x110];
};

bool CryptLibrary_Hasher_160_Calculate(void* source, uint32_t count, void* text, uint64_t size)
{
    if (size < 0x14)
        return false;

    LocalBuffer local;
    sha1_init(&local);
    sha1_process(&local, source, count);
    sha1_done(&local, text);
    return true;
}
}   // namespace ns_CryptLibrary_Hasher_160_Calculate

// @f4 0x1425e6f10
namespace ns_CryptLibrary_Hasher_224_Calculate {
struct sha256_state {
    uint64_t length;
    uint32_t state[8];
    uint32_t curlen;
    uint8_t buf[64];
};

struct sha512_state {
    uint64_t length;
    uint64_t state[8];
    uint64_t curlen;
    uint8_t buf[128];
};

// Working state shared by the hash implementations.
union hash_state {
    sha256_state sha256;
    sha512_state sha512;
    uint8_t whirlpool[0x110];
};

void LocalFn(sha256_state* md);
void sha256_process(hash_state* md, const unsigned char* in, unsigned int inlen);
void sha224_done(hash_state* md, unsigned char* out);

// Hashes the input with SHA-224; the output buffer must hold the 28-byte digest.
bool CryptLibrary_Hasher_224_Calculate(const unsigned char* in, unsigned int inlen, unsigned char* out, size_t outlen) {
    if (outlen < 28) {
        return false;
    }
    hash_state md;
    LocalFn(&md.sha256);
    sha256_process(&md, in, inlen);
    sha224_done(&md, out);
    return true;
}
}   // namespace ns_CryptLibrary_Hasher_224_Calculate

// @f4 0x1425e6f90
namespace ns_CryptLibrary_Hasher_256_CalculateString {

struct sha256_state
{
    unsigned __int64 length;     // 0x00
    unsigned int state[8];       // 0x08
    unsigned int curlen;         // 0x28
    unsigned char buf[64];       // 0x2C
};

union hash_state
{
    sha256_state sha256;
    unsigned char storage[0x110];  // Space for the largest supported hash state.
};

void LocalFn(sha256_state* md);
int sha256_process(hash_state* md, const unsigned char* in, unsigned int inlen);
int sha256_done(hash_state* md, unsigned char* out);
void CryptLibrary_CryptLogger_Log(const char* apFormat, ...);

extern const char str_Supplied_hash_string_needs_to_be_twice_a[];

inline bool FormatDigestHex(const unsigned char* digest, char* text, size_t capacity)
{
    const size_t digestSize = 32;
    if (capacity < 2 * digestSize + 1) {
        CryptLibrary_CryptLogger_Log(str_Supplied_hash_string_needs_to_be_twice_a);
        return false;
    }

    // Q14: initialize the input index before the number of characters written.
    size_t i = 0;
    size_t written = 0;
    // Q14: address each output pair from the second digit.
    char* secondDigitBase = text + 1;
    for (; i < digestSize; ++i) {
        unsigned char low = digest[i];
        unsigned char high = low;
        low &= 0x0F;
        high >>= 4;
        if (high < 10)
            high += '0';
        else
            high += 'A' - 10;
        secondDigitBase[written - 1] = static_cast<char>(high);

        // Q14: advance the output index within each low-digit branch.
        if (low < 10) {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + '0');
            ++written;
        } else {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + 'A' - 10);
            ++written;
        }
    }
    text[written] = '\0';
    return true;
}

// src: inferred from SHA-256 initialization, finalization and hex formatting.
bool ComputeSha256Hex(const unsigned char* apData, unsigned int auiSize, char* apOut, unsigned __int64 auiOutSize)
{
    if (65 > auiOutSize)
        return false;
    hash_state kState;
    unsigned char aucDigest[32];
    LocalFn(&kState.sha256);
    sha256_process(&kState, apData, auiSize);
    sha256_done(&kState, aucDigest);
    return FormatDigestHex(aucDigest, apOut, auiOutSize);
}
}   // namespace ns_CryptLibrary_Hasher_256_CalculateString

// @f4 0x1425e7080
namespace ns_CryptLibrary_Hasher_160_CalculateString {
struct sha1_state
{
    unsigned __int64 length;     // 0x00
    unsigned int state[5];       // 0x08
    unsigned int curlen;         // 0x28
    unsigned char buf[64];       // 0x2C
};

union hash_state
{
    sha1_state sha1;
    unsigned char storage[0x110];  // Space for the largest supported hash state.
};

void sha1_init(sha1_state* md);
int sha1_process(hash_state* md, const unsigned char* in, unsigned int inlen);
int sha1_done(hash_state* md, unsigned char* out);
void CryptLibrary_CryptLogger_Log(const char* apFormat, ...);

extern const char str_Supplied_hash_string_needs_to_be_twice_a[];

static inline bool FormatDigestHex(const unsigned char* digest, char* text, size_t capacity)
{
    const size_t digestSize = 20;
    if (capacity < 2 * digestSize + 1) {
        CryptLibrary_CryptLogger_Log(str_Supplied_hash_string_needs_to_be_twice_a);
        return false;
    }

    // Q14: initialize the input index before the number of characters written.
    size_t i = 0;
    size_t written = 0;
    // Q14: address each output pair from the second digit.
    char* secondDigitBase = text + 1;
    for (; i < digestSize; ++i) {
        unsigned char low = digest[i];
        unsigned char high = low;
        low &= 0x0F;
        high >>= 4;
        if (high < 10)
            high += '0';
        else
            high += 'A' - 10;
        secondDigitBase[written - 1] = static_cast<char>(high);

        // Q14: advance the output index within each low-digit branch.
        if (low < 10) {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + '0');
            ++written;
        } else {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + 'A' - 10);
            ++written;
        }
    }
    text[written] = '\0';
    return true;
}

// src: inferred from SHA-1 initialization, finalization and hex formatting.
bool ComputeSha1Hex(const unsigned char* apData, unsigned int auiSize, char* apOut, unsigned __int64 auiOutSize)
{
    if (41 > auiOutSize)
        return false;
    hash_state kState;
    unsigned char aucDigest[20];
    sha1_init(&kState.sha1);
    sha1_process(&kState, apData, auiSize);
    sha1_done(&kState, aucDigest);
    return FormatDigestHex(aucDigest, apOut, auiOutSize);
}
}   // namespace ns_CryptLibrary_Hasher_160_CalculateString

// @f4 0x1425e7170
namespace ns_CryptLibrary_Hasher_224_CalculateString {

struct sha256_state
{
    unsigned __int64 length;     // 0x00
    unsigned int state[8];       // 0x08
    unsigned int curlen;         // 0x28
    unsigned char buf[64];       // 0x2C
};

union hash_state
{
    sha256_state sha256;
    unsigned char storage[0x110];  // Space for the largest supported hash state.
};

void LocalFn(sha256_state* md);
int sha256_process(hash_state* md, const unsigned char* in, unsigned int inlen);
int sha224_done(hash_state* md, unsigned char* out);
void CryptLibrary_CryptLogger_Log(const char* apFormat, ...);

extern const char str_Supplied_hash_string_needs_to_be_twice_a[];

static inline bool FormatDigestHex(const unsigned char* digest, char* text, size_t capacity)
{
    const size_t digestSize = 28;
    if (capacity < 2 * digestSize + 1) {
        CryptLibrary_CryptLogger_Log(str_Supplied_hash_string_needs_to_be_twice_a);
        return false;
    }

    // Q14: initialize the input index before the number of characters written.
    size_t i = 0;
    size_t written = 0;
    // Q14: address each output pair from the second digit.
    char* secondDigitBase = text + 1;
    for (; i < digestSize; ++i) {
        unsigned char low = digest[i];
        unsigned char high = low;
        low &= 0x0F;
        high >>= 4;
        if (high < 10)
            high += '0';
        else
            high += 'A' - 10;
        secondDigitBase[written - 1] = static_cast<char>(high);

        // Q14: advance the output index within each low-digit branch.
        if (low < 10) {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + '0');
            ++written;
        } else {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + 'A' - 10);
            ++written;
        }
    }
    text[written] = '\0';
    return true;
}

// src: inferred from SHA-224 initialization, finalization and hex formatting.
bool ComputeSha224Hex(const unsigned char* apData, unsigned int auiSize, char* apOut, unsigned __int64 auiOutSize)
{
    if (57 > auiOutSize)
        return false;
    hash_state kState;
    unsigned char aucDigest[28];
    LocalFn(&kState.sha256);
    sha256_process(&kState, apData, auiSize);
    sha224_done(&kState, aucDigest);
    return FormatDigestHex(aucDigest, apOut, auiOutSize);
}
}   // namespace ns_CryptLibrary_Hasher_224_CalculateString
