// Functions of gamebryo/corelibs/nianimation/NiBezFloatKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <math.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "types/NiStream.h"

// @f4 0x141c4abc0  gamebryo/corelibs/nianimation/NiBezFloatKey.cpp:23
namespace ns_NiBezFloatKey_RegisterLoader {
extern uint8_t bRegistered_NiBezFloatKey;
extern uint8_t NiAnimationKey_ms_keysizes_2;

typedef void (*Fn)();
void NiBezFloatKey_CreateFromStream();
void NiBezFloatKey_SaveToStream();
void NiBezFloatKey_CreateArray();
void NiBezFloatKey_DeleteArray();
void NiBezFloatKey_Interpolate();
void NiBezFloatKey_Equal();
void NiBezFloatKey_Insert();
extern char NiBezFloatKey_Copy_address[];
extern char NiBezFloatKey_FillDerivedVals[];

extern Fn NiAnimationKey_ms_loaders_2;
extern Fn NiAnimationKey_ms_saves_2;
extern void* NiAnimationKey_ms_curves_2;
extern void* NiAnimationKey_ms_copies_2;
extern void* NiAnimationKey_ms_interpd1s_2;
extern Fn NiAnimationKey_ms_arrays_2;
extern void* NiAnimationKey_ms_interpd2s_2;
extern Fn NiAnimationKey_ms_deletes_2;
extern Fn NiAnimationKey_ms_interps_2;
extern Fn NiAnimationKey_ms_equals_2;
extern void* NiAnimationKey_ms_fillderived_2;
extern Fn NiAnimationKey_ms_inserts_2;

int NiBezFloatKey_RegisterLoader()
{
    if (bRegistered_NiBezFloatKey)
        return 0;
    bRegistered_NiBezFloatKey = 1;
    NiAnimationKey_ms_loaders_2 = NiBezFloatKey_CreateFromStream;
    NiAnimationKey_ms_keysizes_2 = 0x10;
    NiAnimationKey_ms_saves_2 = NiBezFloatKey_SaveToStream;
    NiAnimationKey_ms_curves_2 = 0;
    NiAnimationKey_ms_copies_2 = NiBezFloatKey_Copy_address;
    NiAnimationKey_ms_interpd1s_2 = 0;
    NiAnimationKey_ms_arrays_2 = NiBezFloatKey_CreateArray;
    NiAnimationKey_ms_interpd2s_2 = 0;
    NiAnimationKey_ms_deletes_2 = NiBezFloatKey_DeleteArray;
    NiAnimationKey_ms_interps_2 = NiBezFloatKey_Interpolate;
    NiAnimationKey_ms_equals_2 = NiBezFloatKey_Equal;
    NiAnimationKey_ms_fillderived_2 = NiBezFloatKey_FillDerivedVals;
    NiAnimationKey_ms_inserts_2 = NiBezFloatKey_Insert;
    return 1;
}
}   // namespace ns_NiBezFloatKey_RegisterLoader

// @f4 0x141c4ac80  gamebryo/corelibs/nianimation/NiBezFloatKey.cpp:28
namespace ns_NiBezFloatKey_RegisterSupportedFunctions {
// Fills one slot of the per-category callback tables with this module's handlers.
typedef void (*SlotCallback)();

void NiBezFloatKey_Interpolate();
void NiBezFloatKey_Equal();
void NiBezFloatKey_Insert();
extern char NiBezFloatKey_FillDerivedVals[];

extern SlotCallback NiAnimationKey_ms_interps[][6];
extern void* NiAnimationKey_ms_curves[][6];
extern SlotCallback NiAnimationKey_ms_equals[][6];
extern void* NiAnimationKey_ms_interpd1s[][6];
extern void* NiAnimationKey_ms_fillderived[][6];
extern void* NiAnimationKey_ms_interpd2s[][6];
extern SlotCallback NiAnimationKey_ms_inserts[][6];

void NiBezFloatKey_RegisterSupportedFunctions(int eContent, int eType)
{
    NiAnimationKey_ms_interps[eContent][eType] = NiBezFloatKey_Interpolate;
    NiAnimationKey_ms_curves[eContent][eType] = 0;
    NiAnimationKey_ms_equals[eContent][eType] = NiBezFloatKey_Equal;
    NiAnimationKey_ms_interpd1s[eContent][eType] = 0;
    NiAnimationKey_ms_fillderived[eContent][eType] = NiBezFloatKey_FillDerivedVals;
    NiAnimationKey_ms_interpd2s[eContent][eType] = 0;
    NiAnimationKey_ms_inserts[eContent][eType] = NiBezFloatKey_Insert;
}
}   // namespace ns_NiBezFloatKey_RegisterSupportedFunctions

// @f4 0x141c4ae30  gamebryo/corelibs/nianimation/NiBezFloatKey.cpp:186
namespace ns_NiBezFloatKey_LoadBinary {
uint64_t NiFloatKey_LoadBinary();
class NiBinaryStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
class DispatchInterface_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};

uint64_t NiBezFloatKey_LoadBinary(uint64_t self, NiStream* stream)
{
    NiFloatKey_LoadBinary();
    const uint64_t value2 = reinterpret_cast<uint64_t>(stream->m_pkIstr);
    const uint64_t callResult2 = reinterpret_cast<NiBinaryStream*>(value2)->DoRead(self + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = reinterpret_cast<uint64_t>(stream->m_pkIstr);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_4f*>(value6)->DoRead(self + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace ns_NiBezFloatKey_LoadBinary

// @f4 0x141c4aea0  gamebryo/corelibs/nianimation/NiBezFloatKey.cpp:194
namespace ns_NiBezFloatKey_SaveToStream {
class NiBinaryStream {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t DoWrite(void* destination, uint32_t size);

    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream {
    uint8_t field00[0x3a0];
    NiBinaryStream* m_pkOstr;
};

struct Record {
    uint8_t field00[0x8];
    uint32_t first;
    uint32_t second;
};

void NiFloatKey_SaveBinary(NiStream* loader, Record* record);

void NiBezFloatKey_SaveToStream(NiStream& loader, Record* pkKeys, uint32_t uiNumKeys)
{
    for (uint32_t i = 0; i < uiNumKeys; i++)
    {
        Record* record = &pkKeys[i];
        NiFloatKey_SaveBinary(&loader, record);
        NiBinaryStream* stream = loader.m_pkOstr;
        stream->m_uiAbsoluteCurrentPos += stream->DoWrite(&record->first, 4);
        stream = loader.m_pkOstr;
        stream->m_uiAbsoluteCurrentPos += stream->DoWrite(&record->second, 4);
    }
}
}   // namespace ns_NiBezFloatKey_SaveToStream

// @f4 0x141c4af40  gamebryo/corelibs/nianimation/NiBezFloatKey.cpp:204
namespace ns_NiBezFloatKey_SaveBinary {
uint64_t NiFloatKey_SaveBinary();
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
class DispatchInterface_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, uint32_t) = 0;
};

uint64_t NiBezFloatKey_SaveBinary(NiStream* stream, uint64_t pkKey)
{
    NiFloatKey_SaveBinary();
    const uint64_t value2 = reinterpret_cast<uint64_t>(stream->m_pkOstr);
    const uint64_t callResult2 = reinterpret_cast<NiBinaryStream*>(value2)->DoWrite(pkKey + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = reinterpret_cast<uint64_t>(stream->m_pkOstr);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_4f*>(value6)->DoWrite(pkKey + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace ns_NiBezFloatKey_SaveBinary

// @f4 0x141c4afb0  gamebryo/corelibs/nianimation/NiBezFloatKey.cpp:70
// Same code as 0x141d28110 (matched). Original name unknown.

struct FourU32 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

void NiBezFloatKey_Copy(FourU32* dst, const FourU32* src) {
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
}

// @f4 0x141c4b070  gamebryo/corelibs/nianimation/NiBezFloatKey.cpp:85
namespace ns_NiBezFloatKey_DeleteArray {
class NiAnimationKey;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiBezFloatKey_DeleteArray(NiAnimationKey* pkKeyArray)
{
    if (pkKeyArray != 0)
    {
        void* rbx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(pkKeyArray) - 4);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
    }
}
}   // namespace ns_NiBezFloatKey_DeleteArray

// @f4 0x141c4b3b0  gamebryo/corelibs/nianimation/NiBezFloatKey.cpp:59
namespace ns_NiBezFloatKey_Interpolate {
// Wrapper that evaluates a cubic blend from two float vectors and writes the
// result through the caller's out pointer.

struct Float4 {
    float x;
    float y;
    float z;
    float w;
};

float NiInterpScalar_Bezier(float scale, float a, float b, float c, float d);

float NiBezFloatKey_Interpolate(float fTime, const Float4 *pKey0, const Float4 *pKey1, float *pResult)
{
    float y = pKey0->y;
    float w = pKey0->w;
    float v = pKey1->y;
    float z = pKey1->z;
    return *pResult = NiInterpScalar_Bezier(fTime, y, w, v, z);
}
}   // namespace ns_NiBezFloatKey_Interpolate

// @f4 0x141c4b450  gamebryo/corelibs/nianimation/NiBezFloatKey.cpp:40
// Same code as 0x140043a30 (matched). Original name unknown.

void NiBezFloatKey_FillDerivedVals()
{
}

// @f4 0x141c4b470  gamebryo/corelibs/nianimation/NiBezFloatKey.cpp:23
namespace ns_NiBezFloatKeyautoloader_ctor {
struct NiBezFloatKeyautoloader;
extern int NiBezFloatKeyautoloaderresult;
int NiBezFloatKey_RegisterLoader(void*);

void* NiBezFloatKeyautoloader_ctor(NiBezFloatKeyautoloader* apArg1)
{
    NiBezFloatKeyautoloaderresult = NiBezFloatKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace ns_NiBezFloatKeyautoloader_ctor

// @f4 0x141c4b4a0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiBezFloatKey_vector_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x142af1f20  gamebryo/corelibs/nianimation/NiBezFloatKey.cpp:23
namespace ns_init_theNiBezFloatKeyautoloader {
extern uint32_t NiBezFloatKeyautoloaderresult;
uint32_t NiBezFloatKey_RegisterLoader();

void init_theNiBezFloatKeyautoloader()
{
    NiBezFloatKeyautoloaderresult = NiBezFloatKey_RegisterLoader();
}
}   // namespace ns_init_theNiBezFloatKeyautoloader
