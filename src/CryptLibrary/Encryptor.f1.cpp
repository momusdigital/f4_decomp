// Functions of CryptLibrary/Encryptor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142699360
extern uint8_t aes_desc;
extern uint8_t str_aes;

extern "C" void register_cipher(void* data);
extern "C" int find_cipher(void* data);
extern "C" int ctr_start_2(int handle, void* source, void* context, int option, uint32_t flags, uint32_t length, uint8_t* output);
int ctr_decrypt(void* target, void* target2, uint32_t value, uint8_t* output);
extern "C" void ctr_done(uint8_t* output);

int CryptLibrary_Encryptor_Decrypt(void* arg1, uint64_t arg2, void* arg3, uint64_t arg4, void* arg5)
{
    uint8_t buffer[0x11c0];
    if (arg1 == 0 || arg2 == 0)
        return 1;

    register_cipher(&aes_desc);

    if (ctr_start_2(find_cipher(&str_aes), arg5, arg3, (int)arg4, 0, 0x1000, buffer) != 0)
        return 2;

    if (ctr_decrypt(arg1, arg1, (uint32_t)arg2, buffer) != 0)
        return 2;

    ctr_done(buffer);
    return 0;
}

// @f4 0x142699440
namespace ns_CryptLibrary_Encryptor_Encrypt {
struct ltc_cipher_descriptor;
extern const ltc_cipher_descriptor aes_desc;

// src: LibTomCrypt 1.17, tomcrypt_cipher.h (CTR layout and the largest built-in key schedule)
struct TwofishKeySchedule
{
    uint32_t sBoxes[4][256];
    uint32_t roundKeys[40];
};

union CtrKeySchedule
{
    TwofishKeySchedule twofish;
    void* opaqueKey;
};

struct symmetric_CTR
{
    int cipher;
    int blockLength;
    int padOffset;
    int counterMode;
    int counterLength;
    unsigned char counter[128];
    unsigned char pad[128];
    CtrKeySchedule key;
};

int register_cipher(const ltc_cipher_descriptor* descriptor);
int find_cipher(const char* cipherName);
extern "C" int ctr_start(int cipher, const unsigned char* iv, const unsigned char* key,
                         int keyLength, int rounds, int mode, symmetric_CTR* state);
int ctr_encrypt(const unsigned char* input, unsigned char* output, unsigned long length,
                  symmetric_CTR* state);
int ctr_done(symmetric_CTR* state);

// src: reasoned from the AES descriptor and the in-place CTR call
int TransformBufferWithAesCtr(unsigned char* buffer, size_t length, const unsigned char* key,
                              size_t keyLength, const unsigned char* iv)
{
    if (!buffer || !length)
        return 1;

    symmetric_CTR state;
    const int bigEndianCounter = 0x1000;
    register_cipher(&aes_desc);
    if (ctr_start(find_cipher("aes"), iv, key, static_cast<int>(keyLength), 0,
                  bigEndianCounter, &state) != 0)
        return 2;

    if (ctr_encrypt(buffer, buffer, static_cast<unsigned long>(length), &state) != 0)
        return 2;

    ctr_done(&state);
    return 0;
}
}   // namespace ns_CryptLibrary_Encryptor_Encrypt
