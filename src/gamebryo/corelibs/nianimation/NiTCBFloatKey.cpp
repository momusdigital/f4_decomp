// Functions of gamebryo/corelibs/nianimation/NiTCBFloatKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>
#include "shared/NiAnimationKey.h"

// @f4 0x141c52200  gamebryo/corelibs/nianimation/NiTCBFloatKey.cpp:23
namespace ns_NiTCBFloatKey_RegisterLoader {
// Forward declarations for callee functions // src: PDB 1.10.155
__int64 NiTCBFloatKey_CreateFromStream(void); // NiTCBFloatKey::CreateFromStream
__int64 NiTCBFloatKey_SaveToStream(void); // NiTCBFloatKey::SaveToStream
__int64 NiTCBFloatKey_Copy(void); // NiTCBFloatKey::Copy
__int64 NiTCBFloatKey_CreateArray(void); // NiTCBFloatKey::CreateArray
__int64 NiTCBFloatKey_DeleteArray(void); // NiTCBFloatKey::DeleteArray
__int64 NiTCBFloatKey_Interpolate(void); // NiTCBFloatKey::Interpolate
__int64 NiTCBFloatKey_Equal(void); // NiTCBFloatKey::Equal
__int64 NiTCBFloatKey_FillDerivedVals(void); // NiTCBFloatKey::FillDerivedVals
__int64 NiTCBFloatKey_Insert(void); // NiTCBFloatKey::Insert

// Globals from DECLS.txt
extern unsigned __int64 NiAnimationKey_ms_loaders_3;
extern unsigned __int64 NiAnimationKey_ms_curves_3;
extern unsigned __int64 NiAnimationKey_ms_interps_3;
extern unsigned __int64 NiAnimationKey_ms_interpd1s_3;
extern unsigned __int64 NiAnimationKey_ms_interpd2s_3;
extern unsigned __int64 NiAnimationKey_ms_equals_3;
extern unsigned __int64 NiAnimationKey_ms_copies_3;
extern unsigned __int64 NiAnimationKey_ms_arrays_3;
extern unsigned __int64 NiAnimationKey_ms_deletes_3;
extern unsigned __int64 NiAnimationKey_ms_inserts_3;
extern unsigned __int64 NiAnimationKey_ms_saves_3;
extern unsigned __int64 NiAnimationKey_ms_fillderived_3;
extern unsigned char NiAnimationKey_ms_keysizes_3;
extern unsigned char bRegistered_NiTCBFloatKey;

// NiTCBFloatKey::RegisterLoader // src: PDB 1.10.155
__int64 NiTCBFloatKey_RegisterLoader(void)
{
    if (bRegistered_NiTCBFloatKey)
        return 0;
    bRegistered_NiTCBFloatKey = 1;
    NiAnimationKey_ms_loaders_3 = (__int64)NiTCBFloatKey_CreateFromStream;
    NiAnimationKey_ms_keysizes_3 = 28;
    NiAnimationKey_ms_saves_3 = (__int64)NiTCBFloatKey_SaveToStream;
    NiAnimationKey_ms_curves_3 = 0;
    NiAnimationKey_ms_copies_3 = (__int64)NiTCBFloatKey_Copy;
    NiAnimationKey_ms_interpd1s_3 = 0;
    NiAnimationKey_ms_arrays_3 = (__int64)NiTCBFloatKey_CreateArray;
    NiAnimationKey_ms_interpd2s_3 = 0;
    NiAnimationKey_ms_deletes_3 = (__int64)NiTCBFloatKey_DeleteArray;
    NiAnimationKey_ms_interps_3 = (__int64)NiTCBFloatKey_Interpolate;
    NiAnimationKey_ms_equals_3 = (__int64)NiTCBFloatKey_Equal;
    NiAnimationKey_ms_fillderived_3 = (__int64)NiTCBFloatKey_FillDerivedVals;
    NiAnimationKey_ms_inserts_3 = (__int64)NiTCBFloatKey_Insert;
    return 1;
}
}   // namespace ns_NiTCBFloatKey_RegisterLoader

// @f4 0x141c522c0  gamebryo/corelibs/nianimation/NiTCBFloatKey.cpp:28
// Callback tables filled in for every (row, slot) pair.  src: reasoned name
extern "C" uint64_t NiAnimationKey_ms_curves[];
extern "C" uint64_t NiAnimationKey_ms_interps[];
extern "C" uint64_t NiAnimationKey_ms_interpd1s[];
extern "C" uint64_t NiAnimationKey_ms_interpd2s[];
extern "C" uint64_t NiAnimationKey_ms_equals[];
extern "C" uint64_t NiAnimationKey_ms_inserts[];
extern "C" uint64_t NiAnimationKey_ms_fillderived[];

extern "C" void NiTCBFloatKey_Insert();
extern "C" void NiTCBFloatKey_Interpolate();
extern "C" void NiTCBFloatKey_Equal();
extern "C" void NiTCBFloatKey_FillDerivedVals();

// Installs the four callbacks and clears the matching state slots for one entry.
// src: reasoned name
extern "C" void NiTCBFloatKey_RegisterSupportedFunctions(int row, int slot)
{
    int64_t index = (int64_t)row * 6 + (int64_t)slot;

    NiAnimationKey_ms_interps[index] = (uint64_t)&NiTCBFloatKey_Interpolate;
    NiAnimationKey_ms_curves[index] = 0;
    NiAnimationKey_ms_equals[index] = (uint64_t)&NiTCBFloatKey_Equal;
    NiAnimationKey_ms_interpd1s[index] = 0;
    NiAnimationKey_ms_fillderived[index] = (uint64_t)&NiTCBFloatKey_FillDerivedVals;
    NiAnimationKey_ms_interpd2s[index] = 0;
    NiAnimationKey_ms_inserts[index] = (uint64_t)&NiTCBFloatKey_Insert;
}

// @f4 0x141c52490  gamebryo/corelibs/nianimation/NiTCBFloatKey.cpp:216
// LoadBinary-style loader: base class data, then three 4-byte values.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary(NiPoint3* point, NiStream* stream);
struct Emitter
{
	char pad00[0x8];
	float width;   // +0x8
	float height;  // +0xC
	float depth;   // +0x10
};

void NiFloatKey_LoadBinary(Emitter* self, NiStream* stream);

void NiTCBFloatKey_LoadBinary(Emitter* self, NiStream* stream)
{
	NiFloatKey_LoadBinary(self, stream);
	StreamRead(stream, &self->width, 4);
	StreamRead(stream, &self->height, 4);
	StreamRead(stream, &self->depth, 4);
}

// @f4 0x141c52520  gamebryo/corelibs/nianimation/NiTCBFloatKey.cpp:226
namespace ns_NiTCBFloatKey_SaveToStream {
// Helper that serializes the first two words of one record.
void NiFloatKey_SaveBinary(void* owner, void* record);

struct Record {
    uint32_t word00;
    uint32_t word04;
    uint32_t word08;
    uint32_t word0C;
    uint32_t word10;
    uint32_t word14;
    uint32_t word18;
};

// A sink with a fixed vtable; slot 6 appends a block of bytes.
struct NiBinaryStream {
    virtual void unused0() {}
    virtual void unused1() {}
    virtual void unused2() {}
    virtual void unused3() {}
    virtual void unused4() {}
    virtual void unused5() {}
    virtual uint64_t append(const void* data, uint64_t size) { return size; }
    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream {
    uint8_t precedingFields[0x3a0];
    NiBinaryStream* m_pkOstr;
};

void NiTCBFloatKey_SaveToStream(NiStream& owner, Record* pkKeys, uint32_t uiNumKeys)
{
    if (uiNumKeys == 0)
        return;

    uint64_t remaining = uiNumKeys;
    Record* record = pkKeys;
    do {
        NiFloatKey_SaveBinary(&owner, record);

        NiBinaryStream* stream = owner.m_pkOstr;
        stream->m_uiAbsoluteCurrentPos += stream->append(&record->word08, 4);

        stream = owner.m_pkOstr;
        stream->m_uiAbsoluteCurrentPos += stream->append(&record->word0C, 4);

        stream = owner.m_pkOstr;
        stream->m_uiAbsoluteCurrentPos += stream->append(&record->word10, 4);

        ++record;
        --remaining;
    } while (remaining != 0);
}
}   // namespace ns_NiTCBFloatKey_SaveToStream

// @f4 0x141c525e0  gamebryo/corelibs/nianimation/NiTCBFloatKey.cpp:236
namespace ns_NiTCBFloatKey_SaveBinary {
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
class DispatchInterface_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, uint32_t) = 0;
};

uint64_t NiTCBFloatKey_SaveBinary(uint64_t stream, uint64_t pkKey)
{
    NiFloatKey_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(stream + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<NiBinaryStream*>(value2)->DoWrite(pkKey + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(stream + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_4f*>(value6)->DoWrite(pkKey + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(stream + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_6d*>(value10)->DoWrite(pkKey + 0x10, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    return callResult4;
}
}   // namespace ns_NiTCBFloatKey_SaveBinary

// @f4 0x141c52670  gamebryo/corelibs/nianimation/NiTCBFloatKey.cpp:67
namespace ns_NiTCBFloatKey_Copy {
// Same code as 0x142433c40 (matched). Original name unknown.

struct DataBlock7
{
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
};

extern "C" void NiTCBFloatKey_Copy(DataBlock7* pkNewKey, DataBlock7* pkOrigKey)
{
    pkNewKey->field00 = pkOrigKey->field00;
    pkNewKey->field04 = pkOrigKey->field04;
    pkNewKey->field08 = pkOrigKey->field08;
    pkNewKey->field0c = pkOrigKey->field0c;
    pkNewKey->field10 = pkOrigKey->field10;
    pkNewKey->field14 = pkOrigKey->field14;
    pkNewKey->field18 = pkOrigKey->field18;
}
}   // namespace ns_NiTCBFloatKey_Copy

// @f4 0x141c52740  gamebryo/corelibs/nianimation/NiTCBFloatKey.cpp:86
namespace ns_NiTCBFloatKey_DeleteArray {
class NiAnimationKey;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiTCBFloatKey_DeleteArray(NiAnimationKey* pkKeyArray)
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
}   // namespace ns_NiTCBFloatKey_DeleteArray

// @f4 0x141c52970  gamebryo/corelibs/nianimation/NiTCBFloatKey.cpp:56
namespace ns_NiTCBFloatKey_Interpolate {
struct BlendInputA {
    int unk00;
    float f04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    float f18;
};

struct BlendInputB {
    int unk00;
    float f04;
    int unk08;
    int unk0c;
    int unk10;
    float f14;
};

float NiInterpScalar_TCB(float a, float b, float c, float d, float e);

// Packs fields of two inputs with a pass-through scalar and stores the result.
void NiTCBFloatKey_Interpolate(float fTime, const BlendInputA* pKey0, const BlendInputB* pKey1, float* pResult) {
    const float b14 = pKey1->f14;
    const float b4 = pKey1->f04;
    const float a4 = pKey0->f04;
    const float a18 = pKey0->f18;
    *pResult = NiInterpScalar_TCB(fTime, a4, a18, b4, b14);
}
}   // namespace ns_NiTCBFloatKey_Interpolate

// @f4 0x141c52a30  gamebryo/corelibs/nianimation/NiTCBFloatKey.cpp:124
class NiFloatKey : public NiAnimationKey {
protected:
    float value;
};

class NiTCBFloatKey : public NiFloatKey {
protected:
    static void FillDerivedVals(NiAnimationKey* animationKeys, unsigned int keyCount, unsigned char keySize);
    static void CalculateDVals(NiTCBFloatKey& key, float previousValue, float nextValue, float previousInterval,
                               float nextInterval);

private:
    float tension;
    float continuity;
    float bias;
    float incomingTangent;
    float outgoingTangent;
};

// src: PC_PDB_2019 0x141c52a30
void NiTCBFloatKey::FillDerivedVals(NiAnimationKey* animationKeys, unsigned int keyCount, unsigned char)
{
    if (keyCount < 2)
        return;

    NiTCBFloatKey* keys = static_cast<NiTCBFloatKey*>(animationKeys);
    CalculateDVals(keys[0], 2.0f * keys[0].value - keys[1].value, keys[1].value, 1.0f, 1.0f);

    const unsigned int last = keyCount - 1;
    for (unsigned int index = 1; index < last; ++index) {
        CalculateDVals(keys[index], keys[index - 1].value, keys[index + 1].value,
                       keys[index].time - keys[index - 1].time, keys[index + 1].time - keys[index].time);
    }

    const unsigned int previous = keyCount - 2;
    CalculateDVals(keys[last], keys[previous].value, keys[last].value * 2.0f - keys[previous].value, 1.0f, 1.0f);
}

// @f4 0x141c52b40  gamebryo/corelibs/nianimation/NiTCBFloatKey.cpp:93
namespace ns_NiTCBFloatKey_CalculateDVals {
// src: PC_PDB_2019 0x141c52b40 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)


// src: PDB 1.10.155 (base, member, GetValue)
class NiFloatKey : public NiAnimationKey
{
public:
    float GetValue() const { return m_fValue; }

    float m_fValue;
};

// src: PDB 1.10.155 (base, members, accessors, CalculateDVals and its parameters)
class NiTCBFloatKey : public NiFloatKey
{
public:
    float GetTension() const { return m_fTension; }
    float GetContinuity() const { return m_fContinuity; }
    float GetBias() const { return m_fBias; }

    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    float m_fDS;
    float m_fDD;

protected:
    static void CalculateDVals(NiTCBFloatKey& result, float fValSub1, float fValPlus1, float fPreLen, float fNextLen);
};

// The key's outgoing and incoming tangents from the values of its neighbours: the differences to the previous and the
// next value, weighted by tension, continuity and bias, then scaled by the lengths of the time spans on either side
// relative to their mean.
void NiTCBFloatKey::CalculateDVals(NiTCBFloatKey& result, float fValSub1, float fValPlus1, float fPreLen,
                                   float fNextLen)
{
    float fromPrevious = result.GetValue() - fValSub1;
    float toNext = fValPlus1 - result.GetValue();

    float continuityMore = 1.0f + result.GetContinuity();
    float continuityLess = 1.0f - result.GetContinuity();
    float biasMore = 1.0f + result.GetBias();
    float biasLess = 1.0f - result.GetBias();
    float halfTension = 0.5f * (1.0f - result.GetTension());
    float tensionMore = halfTension * continuityMore;
    float tensionLess = halfTension * continuityLess;

    result.m_fDS = (tensionLess * biasMore) * fromPrevious + (tensionMore * biasLess) * toNext;
    result.m_fDD = (tensionMore * biasMore) * fromPrevious + (tensionLess * biasLess) * toNext;

    // scaled for the time spans on either side
    float scale = 2.0f / (fPreLen + fNextLen);
    result.m_fDS *= fPreLen * scale;
    result.m_fDD *= fNextLen * scale;
}
}   // namespace ns_NiTCBFloatKey_CalculateDVals

// @f4 0x141c52c60  gamebryo/corelibs/nianimation/NiTCBFloatKey.cpp:23
namespace ns_NiTCBFloatKeyautoloader_ctor {
// NiTCBFloatKeyautoloader_ctor: refreshes the cached global value from the given object and returns it.

extern unsigned int NiTCBFloatKeyautoloaderresult;

struct NiTCBFloatKeyautoloader
{
    NiTCBFloatKeyautoloader* NiTCBFloatKeyautoloader_ctor();
    unsigned int NiTCBFloatKey_RegisterLoader();
};

NiTCBFloatKeyautoloader* NiTCBFloatKeyautoloader::NiTCBFloatKeyautoloader_ctor()
{
    NiTCBFloatKeyautoloaderresult = NiTCBFloatKey_RegisterLoader();
    return this;
}
}   // namespace ns_NiTCBFloatKeyautoloader_ctor

// @f4 0x141c52c90
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiTCBFloatKey_vector_deleting_dtor(void* apArg1, unsigned char apArg2)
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

// @f4 0x142af2220  gamebryo/corelibs/nianimation/NiTCBFloatKey.cpp:23
namespace ns_init_theNiTCBFloatKeyautoloader {
extern uint32_t NiTCBFloatKeyautoloaderresult;
uint32_t NiTCBFloatKey_RegisterLoader();

void init_theNiTCBFloatKeyautoloader()
{
    NiTCBFloatKeyautoloaderresult = NiTCBFloatKey_RegisterLoader();
}
}   // namespace ns_init_theNiTCBFloatKeyautoloader
