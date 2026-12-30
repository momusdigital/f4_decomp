// Functions of gamebryo/corelibs/nianimation/NiFloatKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "types/NiStream.h"

// @f4 0x141c2cf70  gamebryo/corelibs/nianimation/NiFloatKey.cpp:22
namespace ns_NiFloatKey_RegisterLoader {
extern uint8_t bRegistered_NiFloatKey;
extern unsigned char NiFloatKey_CreateFromStream[];
extern uint64_t NiAnimationKey_ms_loaders;
extern unsigned char NiFloatKey_SaveToStream[];
extern uint8_t NiAnimationKey_ms_keysizes;
extern uint64_t NiAnimationKey_ms_saves;
extern unsigned char NiFloatKey_Copy[];
extern uint64_t NiAnimationKey_ms_curves;
extern uint64_t NiAnimationKey_ms_copies;
extern unsigned char NiFloatKey_CreateArray[];
extern uint64_t NiAnimationKey_ms_interpd1s;
extern uint64_t NiAnimationKey_ms_arrays;
extern unsigned char NiFloatKey_DeleteArray[];
extern uint64_t NiAnimationKey_ms_interpd2s;
extern uint64_t NiAnimationKey_ms_deletes;
extern unsigned char NiFloatKey_Interpolate[];
extern uint64_t NiAnimationKey_ms_inserts;
extern uint64_t NiAnimationKey_ms_interps;
extern unsigned char NiFloatKey_Equal[];
extern uint64_t NiAnimationKey_ms_equals;
extern unsigned char NiFloatKey_FillDerivedVals[];
extern uint64_t NiAnimationKey_ms_fillderived;

uint32_t NiFloatKey_RegisterLoader()
{
    const uint8_t value1 = bRegistered_NiFloatKey;
    if (!(value1 == 0)) {
        return 0;
    }
    bRegistered_NiFloatKey = 1;
    NiAnimationKey_ms_loaders = reinterpret_cast<uintptr_t>(NiFloatKey_CreateFromStream);
    NiAnimationKey_ms_keysizes = 8;
    NiAnimationKey_ms_saves = reinterpret_cast<uintptr_t>(NiFloatKey_SaveToStream);
    NiAnimationKey_ms_curves = static_cast<uint64_t>(0);
    NiAnimationKey_ms_copies = reinterpret_cast<uintptr_t>(NiFloatKey_Copy);
    NiAnimationKey_ms_interpd1s = static_cast<uint64_t>(0);
    NiAnimationKey_ms_arrays = reinterpret_cast<uintptr_t>(NiFloatKey_CreateArray);
    NiAnimationKey_ms_interpd2s = static_cast<uint64_t>(0);
    NiAnimationKey_ms_deletes = reinterpret_cast<uintptr_t>(NiFloatKey_DeleteArray);
    NiAnimationKey_ms_inserts = static_cast<uint64_t>(0);
    NiAnimationKey_ms_interps = reinterpret_cast<uintptr_t>(NiFloatKey_Interpolate);
    NiAnimationKey_ms_equals = reinterpret_cast<uintptr_t>(NiFloatKey_Equal);
    NiAnimationKey_ms_fillderived = reinterpret_cast<uintptr_t>(NiFloatKey_FillDerivedVals);
    return static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1);
}
}   // namespace ns_NiFloatKey_RegisterLoader

// @f4 0x141c2d030  gamebryo/corelibs/nianimation/NiFloatKey.cpp:28
extern void* NiAnimationKey_ms_interps[];
extern char NiFloatKey_Interpolate_address[];
extern unsigned __int64 NiAnimationKey_ms_curves[];
extern void* NiAnimationKey_ms_equals[];
extern unsigned __int64 NiAnimationKey_ms_interpd1s[];
extern unsigned __int64 NiAnimationKey_ms_interpd2s[];
extern unsigned __int64 NiAnimationKey_ms_inserts[];
extern void* NiAnimationKey_ms_fillderived[];
extern char NiFloatKey_FillDerivedVals_address[];
void NiFloatKey_Equal();

void NiFloatKey_RegisterSupportedFunctions(unsigned int auiArg0, unsigned int auiArg1)
{
	NiAnimationKey_ms_interps[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiFloatKey_Interpolate_address;
	NiAnimationKey_ms_curves[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_equals[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiFloatKey_Equal;
	NiAnimationKey_ms_interpd1s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_interpd2s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_inserts[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_fillderived[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiFloatKey_FillDerivedVals_address;
}

// @f4 0x141c2d0a0  gamebryo/corelibs/nianimation/NiFloatKey.cpp:154
namespace ns_NiFloatKey_CreateFromStream {
int NiFloatKey_CreateFromStream()
{
    return 0;
}
}   // namespace ns_NiFloatKey_CreateFromStream

// @f4 0x141c2d0b0  gamebryo/corelibs/nianimation/NiFloatKey.cpp:161
namespace ns_NiFloatKey_LoadBinary {
uint64_t NiAnimationKey_LoadBinary();
class NiBinaryStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};

uint64_t NiFloatKey_LoadBinary(uint64_t self, NiStream* stream)
{
    NiAnimationKey_LoadBinary();
    const uint64_t value2 = reinterpret_cast<uint64_t>(stream->m_pkIstr);
    const uint64_t callResult2 = reinterpret_cast<NiBinaryStream*>(value2)->DoRead(self + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    return callResult2;
}
}   // namespace ns_NiFloatKey_LoadBinary

// @f4 0x141c2d100  gamebryo/corelibs/nianimation/NiFloatKey.cpp:169
// Same code as 0x140043a30 (matched). Original name unknown.

void NiFloatKey_SaveToStream()
{
}

// @f4 0x141c2d110  gamebryo/corelibs/nianimation/NiFloatKey.cpp:177
namespace ns_NiFloatKey_SaveBinary {
uint64_t NiAnimationKey_SaveBinary();
class NiBinaryStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, uint32_t) = 0;
};

uint64_t NiFloatKey_SaveBinary(NiStream* stream, uint64_t pkKey)
{
    NiAnimationKey_SaveBinary();
    const uint64_t value2 = reinterpret_cast<uint64_t>(stream->m_pkOstr);
    const uint64_t callResult2 = reinterpret_cast<NiBinaryStream*>(value2)->DoWrite(pkKey + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    return callResult2;
}
}   // namespace ns_NiFloatKey_SaveBinary

// @f4 0x141c2d160  gamebryo/corelibs/nianimation/NiFloatKey.cpp:116
namespace ns_NiFloatKey_Interpolate {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiFloatKey_Interpolate()
{
}
}   // namespace ns_NiFloatKey_Interpolate

// @f4 0x141c2d410  gamebryo/corelibs/nianimation/NiFloatKey.cpp:22
int NiFloatKey_RegisterLoader(void* object);
extern int NiFloatKeyautoloaderresult;

void* NiFloatKeyautoloader_ctor(void* object)
{
    NiFloatKeyautoloaderresult = NiFloatKey_RegisterLoader(object);
    return object;
}

// @f4 0x141c2d430  gamebryo/corelibs/nianimation/NiFloatKey.inl:72
namespace ns_NiFloatKey_Copy {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiFloatKey_Copy()
{
}
}   // namespace ns_NiFloatKey_Copy

// @f4 0x141c2d440  gamebryo/corelibs/nianimation/NiFloatKey.inl:78
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int NiFloatKey_CreateArray()
{
    return 0;
}

// @f4 0x141c2d450  gamebryo/corelibs/nianimation/NiFloatKey.inl:85
namespace ns_NiFloatKey_DeleteArray {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiFloatKey_DeleteArray()
{
}
}   // namespace ns_NiFloatKey_DeleteArray

// @f4 0x141c2d460  gamebryo/corelibs/nianimation/NiFloatKey.inl:66
// Same code as 0x140043a30 (matched). Original name unknown.

void NiFloatKey_FillDerivedVals()
{
}

// @f4 0x142af1210  gamebryo/corelibs/nianimation/NiFloatKey.cpp:22
namespace ns_init_theNiFloatKeyautoloader {
extern int NiFloatKeyautoloaderresult;
int NiFloatKey_RegisterLoader();

void init_theNiFloatKeyautoloader()
{
    NiFloatKeyautoloaderresult = NiFloatKey_RegisterLoader();
}
}   // namespace ns_init_theNiFloatKeyautoloader
