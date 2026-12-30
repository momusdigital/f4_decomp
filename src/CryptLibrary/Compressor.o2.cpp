// Functions of CryptLibrary/Compressor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include <stdexcept>
#include <bitset>
#include <memory>

// @f4 0x14264b560
extern "C" int CryptLibrary_CompressorStream_SetInflateMode();
extern "C" int inflate(void* self, int mode);
extern "C" void CryptLibrary_CryptLogger_Log(const char* fmt, unsigned int code);
extern "C" const char str_Error_Decompress_Error_u[];

struct Cls {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x18];
    void* unk30;
};

struct Inner {
    uint8_t unk00[0x10];
    void* unk10;
    uint32_t unk18;
};

extern "C" int CryptLibrary_Compressor_Decompress(Cls* self, char flag, void* buf, uint32_t size)
{
    Inner* inner = static_cast<Inner*>(self->unk30);
    uint32_t esi = size;
    void* rbp = buf;
    if (flag) {
        *reinterpret_cast<void**>(inner) = *reinterpret_cast<void**>(self);
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(inner) + 8) = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 8);
    }
    int r = CryptLibrary_CompressorStream_SetInflateMode();
    if (r != 0) {
        return r;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x18) = 0;
    inner->unk18 = esi;
    inner->unk10 = rbp;
    int e = inflate(inner, 2);
    if (static_cast<unsigned int>(e) > 1U && e != -5) {
        CryptLibrary_CryptLogger_Log(str_Error_Decompress_Error_u, static_cast<unsigned int>(e));
        return 4;
    }
    esi -= inner->unk18;
    self->unk10 = rbp;
    *(reinterpret_cast<uint8_t*>(self) + 0x20) = 0;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x18) = esi;
    return 0;
}
