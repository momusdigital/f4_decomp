// Functions of gamebryo/corelibs/nianimation/NiTCBPosKey in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>
#include "shared/NiAnimationKey.h"
#include "types/NiTCBPosKey.h"
#include "types/NiPosKey.h"

// @f4 0x141c52d50  gamebryo/corelibs/nianimation/NiTCBPosKey.cpp:20

typedef void (*Handler)();

extern char bRegistered_NiTCBPosKey;
extern char NiAnimationKey_ms_keysizes_9;
extern Handler NiAnimationKey_ms_loaders_9;
extern Handler NiAnimationKey_ms_saves_9;
extern Handler NiAnimationKey_ms_copies_9;
extern Handler NiAnimationKey_ms_arrays_9;
extern Handler NiAnimationKey_ms_deletes_9;
extern Handler NiAnimationKey_ms_curves_9;
extern Handler NiAnimationKey_ms_interps_9;
extern Handler NiAnimationKey_ms_interpd1s_9;
extern Handler NiAnimationKey_ms_interpd2s_9;
extern Handler NiAnimationKey_ms_equals_9;
extern Handler NiAnimationKey_ms_fillderived_9;
extern Handler NiAnimationKey_ms_inserts_9;

void NiTCBPosKey_CreateFromStream();
void NiTCBPosKey_SaveToStream();
void NiTCBPosKey_Copy();
void NiTCBPosKey_CreateArray();
void NiTCBPosKey_DeleteArray();
void NiTCBPosKey_ComputeMaxCurvature();
void NiTCBPosKey_Interpolate();
void NiTCBPosKey_InterpolateD1();
void NiTCBPosKey_InterpolateD2();
void NiTCBPosKey_Equal();
void NiTCBPosKey_FillDerivedVals();
void NiTCBPosKey_Insert();

int NiTCBPosKey::RegisterLoader()
{
    if (bRegistered_NiTCBPosKey) {
        return 0;
    }
    bRegistered_NiTCBPosKey = 1;
    NiAnimationKey_ms_keysizes_9 = 0x4c;
    NiAnimationKey_ms_loaders_9 = NiTCBPosKey_CreateFromStream;
    NiAnimationKey_ms_saves_9 = NiTCBPosKey_SaveToStream;
    NiAnimationKey_ms_copies_9 = NiTCBPosKey_Copy;
    NiAnimationKey_ms_arrays_9 = NiTCBPosKey_CreateArray;
    NiAnimationKey_ms_deletes_9 = NiTCBPosKey_DeleteArray;
    NiAnimationKey_ms_curves_9 = NiTCBPosKey_ComputeMaxCurvature;
    NiAnimationKey_ms_interps_9 = NiTCBPosKey_Interpolate;
    NiAnimationKey_ms_interpd1s_9 = NiTCBPosKey_InterpolateD1;
    NiAnimationKey_ms_interpd2s_9 = NiTCBPosKey_InterpolateD2;
    NiAnimationKey_ms_equals_9 = NiTCBPosKey_Equal;
    NiAnimationKey_ms_fillderived_9 = NiTCBPosKey_FillDerivedVals;
    NiAnimationKey_ms_inserts_9 = NiTCBPosKey_Insert;
    return 1;
}


// @f4 0x141c52e20  gamebryo/corelibs/nianimation/NiTCBPosKey.cpp:25
namespace ns_NiTCBPosKey_RegisterSupportedFunctions {
extern void* NiAnimationKey_ms_curves[];
extern void* NiAnimationKey_ms_interps[];
extern char NiTCBPosKey_Interpolate[];
extern void* NiAnimationKey_ms_interpd1s[];
extern void* NiAnimationKey_ms_interpd2s[];
extern void* NiAnimationKey_ms_equals[];
extern void* NiAnimationKey_ms_fillderived[];
extern void* NiAnimationKey_ms_inserts[];
void NiTCBPosKey_ComputeMaxCurvature();
void NiTCBPosKey_InterpolateD1();
void NiTCBPosKey_InterpolateD2();
void NiTCBPosKey_Equal();
void NiTCBPosKey_FillDerivedVals();
void NiTCBPosKey_Insert();

void NiTCBPosKey_RegisterSupportedFunctions(unsigned int eContent, unsigned int eType)
{
	NiAnimationKey_ms_curves[(int)((unsigned int)eType) + (((int)((unsigned int)eContent) * 3) * 2)] = NiTCBPosKey_ComputeMaxCurvature;
	NiAnimationKey_ms_interps[(int)((unsigned int)eType) + (((int)((unsigned int)eContent) * 3) * 2)] = NiTCBPosKey_Interpolate;
	NiAnimationKey_ms_interpd1s[(int)((unsigned int)eType) + (((int)((unsigned int)eContent) * 3) * 2)] = NiTCBPosKey_InterpolateD1;
	NiAnimationKey_ms_interpd2s[(int)((unsigned int)eType) + (((int)((unsigned int)eContent) * 3) * 2)] = NiTCBPosKey_InterpolateD2;
	NiAnimationKey_ms_equals[(int)((unsigned int)eType) + (((int)((unsigned int)eContent) * 3) * 2)] = NiTCBPosKey_Equal;
	NiAnimationKey_ms_fillderived[(int)((unsigned int)eType) + (((int)((unsigned int)eContent) * 3) * 2)] = NiTCBPosKey_FillDerivedVals;
	NiAnimationKey_ms_inserts[(int)((unsigned int)eType) + (((int)((unsigned int)eContent) * 3) * 2)] = NiTCBPosKey_Insert;
}
}   // namespace ns_NiTCBPosKey_RegisterSupportedFunctions

// @f4 0x141c53000  gamebryo/corelibs/nianimation/NiTCBPosKey.cpp:283
struct BinaryStream {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual __int64 Read(void* dst, unsigned __int64 size);
    __int64 position;
};
inline void ReadValue(BinaryStream* s, void* dst) { s->position += s->Read(dst, 4); }
struct NiStream { char pad[0x398]; BinaryStream* input; };
struct Obj {
    char pad[0x10]; float a; float b; float c;
    void NiPosKey_LoadBinary(NiStream*);
    void NiTCBPosKey_LoadBinary(NiStream* stream);
};
void Obj::NiTCBPosKey_LoadBinary(NiStream* stream) {
    NiPosKey_LoadBinary(stream);
    ReadValue(stream->input, &a);
    ReadValue(stream->input, &b);
    ReadValue(stream->input, &c);
}

// @f4 0x141c53090  gamebryo/corelibs/nianimation/NiTCBPosKey.cpp:293
namespace ns_NiTCBPosKey_SaveToStream {
class NiBinaryStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Read(void* destination, uint32_t size);

    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream {
    uint8_t unk00[0x3a0];
    NiBinaryStream* m_pkOstr;
};

struct Record {
    uint8_t unk00[0x10];
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint8_t unk1c[0x30];
};

void NiPosKey_SaveBinary(NiStream* loader, Record* record);

void NiTCBPosKey_SaveToStream(NiStream& loader, Record* pkKeys, uint32_t uiNumKeys)
{
    for (uint32_t i = 0; i < uiNumKeys; i++)
    {
        Record* record = &pkKeys[i];
        NiPosKey_SaveBinary(&loader, record);
        NiBinaryStream* stream = loader.m_pkOstr;
        stream->m_uiAbsoluteCurrentPos += stream->Read(&record->first, 4);
        stream = loader.m_pkOstr;
        stream->m_uiAbsoluteCurrentPos += stream->Read(&record->second, 4);
        stream = loader.m_pkOstr;
        stream->m_uiAbsoluteCurrentPos += stream->Read(&record->third, 4);
    }
}
}   // namespace ns_NiTCBPosKey_SaveToStream

// @f4 0x141c53150  gamebryo/corelibs/nianimation/NiTCBPosKey.cpp:303
namespace ns_NiTCBPosKey_SaveBinary {
uint64_t NiPosKey_SaveBinary();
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

uint64_t NiTCBPosKey_SaveBinary(uint64_t stream, uint64_t pkKey)
{
    NiPosKey_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(stream + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<NiBinaryStream*>(value2)->DoWrite(pkKey + 0x10, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(stream + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_4f*>(value6)->DoWrite(pkKey + 0x14, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(stream + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_6d*>(value10)->DoWrite(pkKey + 0x18, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    return callResult4;
}
}   // namespace ns_NiTCBPosKey_SaveBinary

// @f4 0x141c531e0  gamebryo/corelibs/nianimation/NiTCBPosKey.cpp:55

class NiAnimationKey;
struct TCBPositionKeyData
{
    TCBPositionKeyData& operator=(const TCBPositionKeyData& other)
    {
        time = other.time;
        positionX = other.positionX;
        positionY = other.positionY;
        positionZ = other.positionZ;
        tension = other.tension;
        continuity = other.continuity;
        bias = other.bias;
        unk1c = other.unk1c;
        unk20 = other.unk20;
        unk24 = other.unk24;
        firstCoefficientX = other.firstCoefficientX;
        firstCoefficientY = other.firstCoefficientY;
        firstCoefficientZ = other.firstCoefficientZ;
        secondCoefficientX = other.secondCoefficientX;
        secondCoefficientY = other.secondCoefficientY;
        secondCoefficientZ = other.secondCoefficientZ;
        thirdCoefficientX = other.thirdCoefficientX;
        thirdCoefficientY = other.thirdCoefficientY;
        thirdCoefficientZ = other.thirdCoefficientZ;
        return *this;
    }

    float time;     // 0x00
    float positionX;     // 0x04
    float positionY;     // 0x08
    float positionZ;     // 0x0c
    float tension;     // 0x10
    float continuity;     // 0x14
    float bias;     // 0x18
    float unk1c;     // 0x1c
    float unk20;     // 0x20
    float unk24;     // 0x24
    float firstCoefficientX;     // 0x28
    float firstCoefficientY;     // 0x2c
    float firstCoefficientZ;     // 0x30
    float secondCoefficientX;     // 0x34
    float secondCoefficientY;     // 0x38
    float secondCoefficientZ;     // 0x3c
    float thirdCoefficientX;     // 0x40
    float thirdCoefficientY;     // 0x44
    float thirdCoefficientZ;     // 0x48
};

// Copy function in the table of the animation keys: assigns one position key with tension, continuity and bias to another.
void NiTCBPosKey::Copy(NiAnimationKey* target, const NiAnimationKey* source)
{
    *reinterpret_cast<TCBPositionKeyData*>(target) = *reinterpret_cast<const TCBPositionKeyData*>(source);
}


// @f4 0x141c53300  gamebryo/corelibs/nianimation/NiTCBPosKey.cpp:76
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiTCBPosKey_DeleteArray(void* apArg1)
{
    if (apArg1 != 0)
    {
        void* rbx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) - 4);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
    }
}

// @f4 0x141c53780  gamebryo/corelibs/nianimation/NiTCBPosKey.cpp:83
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiTCBPosKey_Interpolate {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiPosKey : public NiAnimationKey
{
protected:
    NiPoint3 position;  // 0x04
};
class NiTCBPosKey : public NiPosKey
{
protected:
    float tension;              // 0x10
    float continuity;           // 0x14
    float bias;                 // 0x18
    NiPoint3 unk1c;
    NiPoint3 firstCoefficient;  // 0x28
    NiPoint3 secondCoefficient; // 0x34
    NiPoint3 thirdCoefficient;  // 0x40
    static void Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (Interpolate slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiTCBPosKey::Interpolate(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey* /*endKey*/, void* pResult)
{
    const NiTCBPosKey& start = *static_cast<const NiTCBPosKey*>(pKey0);
    *static_cast<NiPoint3*>(pResult) = ((start.thirdCoefficient * fTime + start.secondCoefficient) * fTime + start.firstCoefficient) * fTime + start.position;
}
}   // namespace ns_NiTCBPosKey_Interpolate
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c53800  gamebryo/corelibs/nianimation/NiTCBPosKey.cpp:94


// src: PC_PDB_2019 0x141c53800
void NiTCBPosKey::InterpolateD1(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey* pKey1, void* pResult)
{
    const NiTCBPosKey* key = (const NiTCBPosKey*)pKey0;
    NiPoint3* result = (NiPoint3*)pResult;
    *result = (key->m_A * 2.0f + key->m_B * (fTime * 3.0f)) * fTime + key->m_DD;
}

// @f4 0x141c538a0  gamebryo/corelibs/nianimation/NiTCBPosKey.cpp:105
namespace ns_NiTCBPosKey_InterpolateD2 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(fScalar * x, fScalar * y, fScalar * z); }
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float x, y, z;
};


class NiTCBPosKey : public NiPosKey {
public:
    static void InterpolateD2(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey*, void* pResult);
    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    NiPoint3 m_DS;
    NiPoint3 m_DD;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

// src: PC_PDB_2019 0x141c538a0
void NiTCBPosKey::InterpolateD2(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey*, void* pResult)
{
    NiTCBPosKey* pTCB0 = (NiTCBPosKey*)pKey0;
    *(NiPoint3*)pResult = pTCB0->m_A * 2.0f + pTCB0->m_B * (6.0f * fTime);
}
}   // namespace ns_NiTCBPosKey_InterpolateD2

// @f4 0x141c53a20  gamebryo/corelibs/nianimation/NiTCBPosKey.cpp:146
namespace ns_NiTCBPosKey_FillDerivedVals {
struct NiPoint3 {
    float x, y, z;

    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3 &other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 &operator=(const NiPoint3 &other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3 &other) const {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }

    NiPoint3 operator+(const NiPoint3 &other) const {
        return NiPoint3(x + other.x, y + other.y, z + other.z);
    }

    NiPoint3 operator*(float scale) const { return NiPoint3(scale * x, scale * y, scale * z); }
};

struct NiTCBPosKey {
    float m_fTime;
    NiPoint3 m_Pos;
    float tension, continuity, bias;
    NiPoint3 incoming, outgoing, quadratic, cubic;
};

void NiTCBPosKey_CalculateDVals(NiTCBPosKey *key, const NiPoint3 &previous, const NiPoint3 &next,
                   float previousInterval, float nextInterval);

// src: reasoned from the registered TCB position-key tangent and coefficient calculations.
void FillTCBPositionCoefficients(NiTCBPosKey *pkKeys, unsigned uiNumKeys) {
    const unsigned last = uiNumKeys - 1;
    if (uiNumKeys >= 2) {
        NiTCBPosKey_CalculateDVals(pkKeys, pkKeys[0].m_Pos * 2.0f - pkKeys[1].m_Pos, pkKeys[1].m_Pos, 1.0f, 1.0f);
        for (unsigned i = 1, previousIndex = 0; i < last; ++i, ++previousIndex) {
            NiTCBPosKey &center = pkKeys[i];
            const NiTCBPosKey &previous = pkKeys[previousIndex];
            const NiTCBPosKey &following = pkKeys[i + 1];
            NiTCBPosKey_CalculateDVals(&center, previous.m_Pos, following.m_Pos, center.m_fTime - previous.m_fTime,
                          following.m_fTime - center.m_fTime);
        }
        const unsigned penultimate = uiNumKeys - 2;
        NiTCBPosKey_CalculateDVals(&pkKeys[last], pkKeys[penultimate].m_Pos,
                      pkKeys[last].m_Pos * 2.0f - pkKeys[penultimate].m_Pos, 1.0f, 1.0f);
    }
    for (unsigned i = 0; i < last; ++i) {
        NiTCBPosKey &left = pkKeys[i];
        const NiTCBPosKey &right = pkKeys[i + 1];
        const NiPoint3 &start = left.m_Pos;
        left.quadratic = (right.m_Pos - start) * 3.0f - (left.outgoing * 2.0f + right.incoming);
        left.cubic = (left.outgoing + right.incoming) - (right.m_Pos - start) * 2.0f;
    }
}
}   // namespace ns_NiTCBPosKey_FillDerivedVals

// @f4 0x141c53cb0  gamebryo/corelibs/nianimation/NiTCBPosKey.cpp:115
namespace ns_NiTCBPosKey_CalculateDVals {
struct NiPoint3 {
    float x, y, z;

    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& other) const {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }

    NiPoint3 operator+(const NiPoint3& other) const {
        NiPoint3 result = *this;
        result += other;
        return result;
    }

    NiPoint3 operator*(float scale) const {
        return NiPoint3(scale * x, scale * y, scale * z);
    }

    NiPoint3& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
};

struct NiTCBPosKey {
    float m_fTime;
    NiPoint3 m_Pos;
    float tension, continuity, bias;
    NiPoint3 incoming, outgoing;
    void CalculateDVals(const NiPoint3& previous, const NiPoint3& next, float previousInterval, float nextInterval);
};

void NiTCBPosKey::CalculateDVals(const NiPoint3& ptSub1, const NiPoint3& ptPlus1,
                   float fPreLen, float fNextLen)
{
    NiPoint3 before = m_Pos - ptSub1;
    NiPoint3 after = ptPlus1 - m_Pos;

    float plusBias = 1.0f + bias;
    float minusBias = 1.0f - bias;
    float tension = (1.0f - this->tension) * 0.5f;
    float plusContinuity = (1.0f + continuity) * tension;
    float minusContinuity = (1.0f - continuity) * tension;

    incoming = before * (minusContinuity * plusBias) + after * (plusContinuity * minusBias);
    outgoing = before * (plusContinuity * plusBias) + after * (minusContinuity * minusBias);

    float invTime = 2.0f / (fPreLen + fNextLen);
    incoming *= fPreLen * invTime;
    outgoing *= fNextLen * invTime;
}
}   // namespace ns_NiTCBPosKey_CalculateDVals

// @f4 0x141c53f00  gamebryo/corelibs/nianimation/NiTCBPosKey.cpp:20
namespace ns_NiTCBPosKeyautoloader_ctor {
struct NiTCBPosKeyautoloader;
extern int NiTCBPosKeyautoloaderresult;
int NiTCBPosKey_RegisterLoader(void*);

void* NiTCBPosKeyautoloader_ctor(NiTCBPosKeyautoloader* apArg1)
{
    NiTCBPosKeyautoloaderresult = NiTCBPosKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace ns_NiTCBPosKeyautoloader_ctor

// @f4 0x141c53f30
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiTCBPosKey_vector_deleting_dtor(void* apArg1, unsigned char apArg2)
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

// @f4 0x142af2240  gamebryo/corelibs/nianimation/NiTCBPosKey.cpp:20
namespace ns_init_theNiTCBPosKeyautoloader {
// Static initializer: caches the result of NiTCBPosKey_RegisterLoader in NiTCBPosKeyautoloaderresult.

uint32_t NiTCBPosKey_RegisterLoader();

extern uint32_t NiTCBPosKeyautoloaderresult;

void init_theNiTCBPosKeyautoloader()
{
	NiTCBPosKeyautoloaderresult = NiTCBPosKey_RegisterLoader();
}
}   // namespace ns_init_theNiTCBPosKeyautoloader
