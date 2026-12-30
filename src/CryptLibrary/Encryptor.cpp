// Functions of CryptLibrary/Encryptor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <new>
#include <utility>
#include <vector>

// @f4 0x142699350
void ctr_done();

int CryptLibrary_Encryptor_CloseDecrypt()
{
    ctr_done();
    return 0;
}

// @f4 0x142699520
extern void* aes_desc;
extern void* str_aes;
void register_cipher(void*);
int find_cipher(void*);
int ctr_start_2(int, void*, void*, int, int, int, void*);
int CryptLibrary_Encryptor_StartDecrypt(void* a, size_t b, void* c, void* d)
{
    int b32 = static_cast<int>(b);
    register_cipher(&aes_desc);
    int type = find_cipher(&str_aes);
    return ctr_start_2(type, c, a, b32, 0, 0x1000, d) ? 2 : 0;
}

// @f4 0x1426995a0
int ctr_decrypt(void* a, void* b, int c, void* d);

int CryptLibrary_Encryptor_UpdateDecrypt(void* a, int c, void* d)
{
    return ctr_decrypt(a, a, c, d) != 0 ? 2 : 0;
}
