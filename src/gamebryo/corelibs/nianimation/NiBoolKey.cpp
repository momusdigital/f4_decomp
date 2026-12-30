// Functions of gamebryo/corelibs/nianimation/NiBoolKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>
#include "types/NiBoolKey.h"

// @f4 0x141c4cf30  gamebryo/corelibs/nianimation/NiBoolKey.cpp:23

struct Record;
typedef int (*RecordComparator)(const Record* left, const Record* right);

int NiBoolKey_CreateFromStream(const Record* left, const Record* right);
int NiBoolKey_Equal(const Record* left, const Record* right);
int NiBoolKey_SaveToStream(const Record* left, const Record* right);
int NiBoolKey_ComputeMaxCurvature(const Record* left, const Record* right);
int NiBoolKey_Copy(const Record* left, const Record* right);
int NiBoolKey_CreateArray(const Record* left, const Record* right);
int NiBoolKey_DeleteArray(const Record* left, const Record* right);
int NiBoolKey_FillDerivedVals(const Record* left, const Record* right);
int NiBoolKey_Interpolate(const Record* left, const Record* right);
int NiBoolKey_InterpolateD1(const Record* left, const Record* right);
int NiBoolKey_InterpolateD2(const Record* left, const Record* right);

extern bool bRegistered_NiBoolKey;
extern uint8_t NiAnimationKey_ms_keysizes_30;
extern RecordComparator NiAnimationKey_ms_loaders_30;
extern RecordComparator NiAnimationKey_ms_inserts_30;
extern RecordComparator NiAnimationKey_ms_saves_30;
extern RecordComparator NiAnimationKey_ms_copies_30;
extern RecordComparator NiAnimationKey_ms_arrays_30;
extern RecordComparator NiAnimationKey_ms_deletes_30;
extern RecordComparator NiAnimationKey_ms_curves_30;
extern RecordComparator NiAnimationKey_ms_interps_30;
extern RecordComparator NiAnimationKey_ms_interpd1s_30;
extern RecordComparator NiAnimationKey_ms_interpd2s_30;
extern RecordComparator NiAnimationKey_ms_equals_30;
extern RecordComparator NiAnimationKey_ms_fillderived_30;

int NiBoolKey::RegisterLoader()
{
    if (bRegistered_NiBoolKey)
    {
        return 0;
    }
    bRegistered_NiBoolKey = true;
    NiAnimationKey_ms_keysizes_30 = 8;
    NiAnimationKey_ms_loaders_30 = NiBoolKey_CreateFromStream;
    NiAnimationKey_ms_inserts_30 = 0;
    NiAnimationKey_ms_saves_30 = NiBoolKey_SaveToStream;
    NiAnimationKey_ms_copies_30 = NiBoolKey_Copy;
    NiAnimationKey_ms_arrays_30 = NiBoolKey_CreateArray;
    NiAnimationKey_ms_deletes_30 = NiBoolKey_DeleteArray;
    NiAnimationKey_ms_curves_30 = NiBoolKey_ComputeMaxCurvature;
    NiAnimationKey_ms_interps_30 = NiBoolKey_Interpolate;
    NiAnimationKey_ms_interpd1s_30 = NiBoolKey_InterpolateD1;
    NiAnimationKey_ms_interpd2s_30 = NiBoolKey_InterpolateD2;
    NiAnimationKey_ms_equals_30 = NiBoolKey_Equal;
    NiAnimationKey_ms_fillderived_30 = NiBoolKey_FillDerivedVals;
    return 1;
}


// @f4 0x141c4d000  gamebryo/corelibs/nianimation/NiBoolKey.cpp:31

typedef void (*Handler)();

// Handler tables indexed by [first kind][second kind].
extern Handler NiAnimationKey_ms_curves[][6];
extern Handler NiAnimationKey_ms_interps[][6];
extern Handler NiAnimationKey_ms_interpd1s[][6];
extern Handler NiAnimationKey_ms_interpd2s[][6];
extern Handler NiAnimationKey_ms_equals[][6];
extern Handler NiAnimationKey_ms_inserts[][6];
extern Handler NiAnimationKey_ms_fillderived[][6];

void NiBoolKey_ComputeMaxCurvature_address();
void NiBoolKey_Interpolate_address();
void NiBoolKey_InterpolateD1_address();
void NiBoolKey_InterpolateD2_address();
void NiBoolKey_Equal();
void NiBoolKey_FillDerivedVals_address();

// Registers the handlers for one pair of kinds.
void NiBoolKey::RegisterSupportedFunctions(int first, int second)
{
    NiAnimationKey_ms_curves[first][second] = NiBoolKey_ComputeMaxCurvature_address;
    NiAnimationKey_ms_inserts[first][second] = 0;
    NiAnimationKey_ms_interps[first][second] = NiBoolKey_Interpolate_address;
    NiAnimationKey_ms_interpd1s[first][second] = NiBoolKey_InterpolateD1_address;
    NiAnimationKey_ms_interpd2s[first][second] = NiBoolKey_InterpolateD2_address;
    NiAnimationKey_ms_equals[first][second] = NiBoolKey_Equal;
    NiAnimationKey_ms_fillderived[first][second] = NiBoolKey_FillDerivedVals_address;
}


// @f4 0x141c4d090  gamebryo/corelibs/nianimation/NiBoolKey.cpp:149
namespace ns_NiBoolKey_CreateFromStream {
// Returns a null pointer; nothing to look up yet.
void *NiBoolKey_CreateFromStream()
{
    return 0;
}
}   // namespace ns_NiBoolKey_CreateFromStream

// @f4 0x141c4d0a0  gamebryo/corelibs/nianimation/NiBoolKey.cpp:166
class DispatchInterface_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

void NiBoolKey_LoadBinary(uint64_t self, uint64_t stream)
{
    uint8_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(stream + 0x398);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_2b*>(value1)->Invoke(self, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(stream + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_4a*>(value5)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 1);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint8_t value9 = outputValue1;
    *reinterpret_cast<uint8_t*>(self + 0x4) = static_cast<uint8_t>(value9 != 0);
    return;
}

// @f4 0x141c4d120  gamebryo/corelibs/nianimation/NiBoolKey.cpp:157
// Same code as 0x140043a30 (matched). Original name unknown.

void NiBoolKey_SaveToStream()
{
}

// @f4 0x141c4d130  gamebryo/corelibs/nianimation/NiBoolKey.cpp:176
class Stream
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual uint64_t Write(const void* data, uint32_t size);

    uint64_t position;      // 0x08
};

struct Data
{
    char pad00[4];
    uint8_t flag;           // 0x04
};

class Saver
{
public:
    void NiBoolKey_SaveBinary(Data* data);
    void NiAnimationKey_SaveBinary(Data* data);

    char pad00[0x3a0];
    Stream* stream;   // 0x3a0
};

void Saver::NiBoolKey_SaveBinary(Data* data)
{
    NiAnimationKey_SaveBinary(data);
    bool flag = data->flag != 0;
    Stream* s = stream;
    s->position += s->Write(&flag, 1);
}

// @f4 0x141c4d180  gamebryo/corelibs/nianimation/NiBoolKey.cpp:133
namespace ns_NiBoolKey_Equal {
// A value carrying a float key and a trailing one-byte flag.
struct FloatKeyedValue {
    float key;
    uint8_t flag;
};

bool NiAnimationKey_Equal(const FloatKeyedValue* lhs, const FloatKeyedValue* rhs);

// Equal when the float keys match and the trailing flags match.
bool NiBoolKey_Equal(const FloatKeyedValue* key0, const FloatKeyedValue* key1) {
    if (!NiAnimationKey_Equal(key0, key1))
        return false;
    return key0->flag == key1->flag;
}
}   // namespace ns_NiBoolKey_Equal

// @f4 0x141c4d3b0  gamebryo/corelibs/nianimation/NiBoolKey.cpp:106
namespace ns_NiBoolKey_GenInterpDefault {
// NiBoolKey_GenInterpDefault: bool animation key lookup at time a_time. Uses the first key before the first
// key time and the last key after the last key time; otherwise interpolates through the general
// key search. With no keys it returns the default value.

struct NiBoolKey
{
    float m_fTime;
    bool m_bBool;
};

extern bool NiBoolKey_ms_bDefault;

bool NiBoolKey_GenInterp(float a_time, NiBoolKey* a_keys, uint32_t a_keyType, uint32_t a_numKeys, uint32_t* a_lastIndex,
                   uint8_t a_stride);

bool NiBoolKey_GenInterpDefault(float fTime, NiBoolKey* pkKeys, uint32_t eType, uint32_t a_numKeys, uint8_t ucSize)
{
    if (a_numKeys != 0) {
        if (!(fTime >= pkKeys->m_fTime)) {
            return pkKeys->m_bBool;
        }
        uint32_t lastOffset = (a_numKeys - 1) * ucSize;
        char* keyBytes = reinterpret_cast<char*>(pkKeys);
        if (fTime > *reinterpret_cast<float*>(keyBytes + lastOffset)) {
            return *reinterpret_cast<bool*>(keyBytes + lastOffset + 4);
        }
        uint32_t lastIndex = 0;
        return NiBoolKey_GenInterp(fTime, pkKeys, eType, a_numKeys, &lastIndex, ucSize);
    }
    return NiBoolKey_ms_bDefault;
}
}   // namespace ns_NiBoolKey_GenInterpDefault

// @f4 0x141c4d420  gamebryo/corelibs/nianimation/NiBoolKey.cpp:23
namespace ns_NiBoolKeyautoloader_ctor {
struct NiBoolKeyautoloader;
extern int NiBoolKeyautoloaderresult;
int NiBoolKey_RegisterLoader(void*);

void* NiBoolKeyautoloader_ctor(NiBoolKeyautoloader* apArg1)
{
    NiBoolKeyautoloaderresult = NiBoolKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace ns_NiBoolKeyautoloader_ctor

// @f4 0x141c4d440  gamebryo/corelibs/nianimation/NiBoolKey.inl:72
// Same code as 0x14104dbb0 (matched). Original name unknown.
float NiBoolKey_ComputeMaxCurvature()
{
    return 0.0f;
}

// @f4 0x141c4d450  gamebryo/corelibs/nianimation/NiBoolKey.inl:79
namespace ns_NiBoolKey_Copy {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiBoolKey_Copy()
{
}
}   // namespace ns_NiBoolKey_Copy

// @f4 0x141c4d460  gamebryo/corelibs/nianimation/NiBoolKey.inl:85
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int NiBoolKey_CreateArray()
{
    return 0;
}

// @f4 0x141c4d470  gamebryo/corelibs/nianimation/NiBoolKey.inl:92
namespace ns_NiBoolKey_DeleteArray {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiBoolKey_DeleteArray()
{
}
}   // namespace ns_NiBoolKey_DeleteArray

// @f4 0x141c4d480  gamebryo/corelibs/nianimation/NiBoolKey.inl:66
// Same code as 0x140043a30 (matched). Original name unknown.

void NiBoolKey_FillDerivedVals()
{
}

// @f4 0x141c4d4a0  gamebryo/corelibs/nianimation/NiBoolKey.inl:42
namespace ns_NiBoolKey_Interpolate {
extern unsigned char NiBoolKey_ms_bDefault;

void NiBoolKey_Interpolate(void*, void*, void*, unsigned char* pResult)
{
    *pResult = NiBoolKey_ms_bDefault;
}
}   // namespace ns_NiBoolKey_Interpolate

// @f4 0x141c4d4b0  gamebryo/corelibs/nianimation/NiBoolKey.inl:50
extern unsigned char NiBoolKey_ms_bDefault;

void NiBoolKey_InterpolateD1(void*, void*, void*, unsigned char* result)
{
    *result = NiBoolKey_ms_bDefault;
}

// @f4 0x141c4d4c0  gamebryo/corelibs/nianimation/NiBoolKey.inl:58
namespace ns_NiBoolKey_InterpolateD2 {
extern unsigned char NiBoolKey_ms_bDefault;

void NiBoolKey_InterpolateD2(void*, void*, void*, unsigned char* pResult)
{
    *pResult = NiBoolKey_ms_bDefault;
}
}   // namespace ns_NiBoolKey_InterpolateD2

// @f4 0x142af1fd0  gamebryo/corelibs/nianimation/NiBoolKey.cpp:23
extern uint32_t NiBoolKeyautoloaderresult;
uint32_t NiBoolKey_RegisterLoader();

void init_theNiBoolKeyautoloader()
{
    NiBoolKeyautoloaderresult = NiBoolKey_RegisterLoader();
}
