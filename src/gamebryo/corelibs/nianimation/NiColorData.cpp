// Functions of gamebryo/corelibs/nianimation/NiColorData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "shared/OwnedRef.h"

// @f4 0x141c1e530  gamebryo/corelibs/nianimation/NiColorData.cpp:108
namespace ns_NiColorData_LoadBinary {
// src: modding community (NiBinaryStream: Read is slot 5, the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Seek(); virtual void GetPosition(); virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t bytes);   // slot 5

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: its input stream at +0x398)
struct NiStream {
    uint8_t unk000[0x398];
    NiBinaryStream* m_pkIstr;   // 398
};

// src: modding community (NiStreamLoadBinary, inlined)
template <class T>
inline void ColorDataLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStream* input = stream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&value, sizeof(T));
}

typedef void* (*ColorKeyLoader)(NiStream& stream, uint32_t count);
extern ColorKeyLoader NiAnimationKey_ms_loaders_18[];   // NiAnimationKey's per-type key loaders

struct NiColorData;
void NiObject_LoadBinary(NiColorData* data, NiStream& stream);                       // NiObject::LoadBinary
void NiColorData_ReplaceAnim(NiColorData* data, void* keys, uint32_t count, int32_t type);     // NiColorData::ReplaceAnim

// src: RTTI (.?AVNiColorData@@)
struct NiColorData {
    uint8_t unk00[8];
};

// src: RTTI (slot 27 of NiColorData's vtable) and Gamebryo (NiColorData::LoadBinary): the base object, the key count
// and, when there are keys, their type and the keys read by that type's loader.
void LoadBinary(NiColorData* data, NiStream& stream)
{
    NiObject_LoadBinary(data, stream);
    uint32_t uiNumKeys;
    ColorDataLoadBinary(stream, uiNumKeys);
    if (uiNumKeys > 0) {
        int32_t eColorType;
        ColorDataLoadBinary(stream, eColorType);
        ColorKeyLoader loader = NiAnimationKey_ms_loaders_18[eColorType];
        void* keys = loader(stream, uiNumKeys);
        NiColorData_ReplaceAnim(data, keys, uiNumKeys, eColorType);
    }
}
}   // namespace ns_NiColorData_LoadBinary

// @f4 0x141c1e5e0  gamebryo/corelibs/nianimation/NiColorData.cpp:132
void NiObject_LinkObject();

void NiColorData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}

// @f4 0x141c1e5f0  gamebryo/corelibs/nianimation/NiColorData.cpp:137
void NiObject_RegisterStreamables();

void NiColorData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}

// @f4 0x141c1e600  gamebryo/corelibs/nianimation/NiColorData.cpp:142
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: modding community (Gamebryo NiAnimationKey: keys of one type saved through a per-type function)
struct NiColorDataSaveKey;
typedef void (*NiColorDataKeySave)(PairStream& stream, NiColorDataSaveKey* keys, unsigned int count);

extern NiColorDataKeySave NiAnimationKey_ms_saves_18[];  // the save function for each key type

// src: RTTI (.?AVNiColorData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiColorDataSaveView {
    void* vtable;
    void* unk08;
    uint32_t numKeys;         // 10
    uint32_t unk14;
    NiColorDataSaveKey* keys;     // 18
    int keyType;              // 20
};

void NiObject_SaveBinary(NiColorDataSaveView* data, PairStream& stream);  // NiObject::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiColorData) and RTTI. Saves the key count and,
// when there are keys, the key type and the keys themselves.
void SaveBinary(NiColorDataSaveView* data, PairStream& stream)
{
    NiObject_SaveBinary(data, stream);
    PairSaveBinary(stream, data->numKeys);
    if (data->numKeys > 0) {
        PairSaveBinary(stream, data->keyType);
        NiAnimationKey_ms_saves_18[data->keyType](stream, data->keys, data->numKeys);
    }
}

// @f4 0x141c1e6b0  gamebryo/corelibs/nianimation/NiColorData.cpp:160
namespace ns_NiColorData_IsEqual {
typedef bool (*KeyEqual_141c1e6b0)(const void* left, const void* right);

// Key comparison functions, by key type.
extern KeyEqual_141c1e6b0 NiAnimationKey_ms_equals_18[];

// src: RTTI
class NiColorData
{
public:
    bool NiObject_IsEqual(NiColorData* other); // base class IsEqual
    bool NiColorData_IsEqual(NiColorData* other);

    uint64_t unk00;
    uint64_t unk08;
    uint32_t keyCount; // 0x10
    uint8_t* keys;     // 0x18
    int32_t  keyType;  // 0x20
    uint8_t  keySize;  // 0x24
};

// IsEqual: the same number, type and size of keys, each comparing equal.
bool NiColorData::NiColorData_IsEqual(NiColorData* pkObject)
{
    if (!NiObject_IsEqual(pkObject))
    {
        return false;
    }
    if (keyCount != pkObject->keyCount || keyType != pkObject->keyType || keySize != pkObject->keySize)
    {
        return false;
    }
    KeyEqual_141c1e6b0 equal = NiAnimationKey_ms_equals_18[keyType];
    for (uint32_t i = 0; i < keyCount; ++i)
    {
        if (!equal(keys + keySize * i, pkObject->keys + keySize * i))
        {
            return false;
        }
    }
    return true;
}
}   // namespace ns_NiColorData_IsEqual

// @f4 0x141c1e860  gamebryo/corelibs/nianimation/NiColorData.cpp:36
class NiColorData;
class NiColorKey;
namespace NiAnimationKey {
enum KeyType {};
}
class NiColorData {
public:
    void ReplaceAnim(NiColorKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
};

extern uint8_t NiAnimationKey_ms_deletes_18;
extern uint8_t NiAnimationKey_ms_keysizes_18;

// src: PC_PDB_2019 0x141c1e860
void NiColorData::ReplaceAnim(NiColorKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)pkKeys;
    uint32_t a3 = (uint32_t)eType;
    struct { uint8_t v; } w_NVar1;

    if (*(int64_t *)(self + 0x18) != 0) {
        (*(void (**)(int64_t))(&NiAnimationKey_ms_deletes_18 + (int64_t)*(int *)(self + 0x20) * 8))(*(int64_t *)(self + 0x18));
    }
    if (!((a1 == (uint8_t *)0x0) || (uiNumKeys == 0))) {
        w_NVar1.v = *(uint8_t *)(&NiAnimationKey_ms_keysizes_18 + (int)a3);
        *(uint32_t *)(self + 0x10) = uiNumKeys;
        *(uint8_t **)(self + 0x18) = a1;
        *(uint32_t *)(self + 0x20) = a3;
    }
    else {
        w_NVar1.v = (uint8_t)0x0;
        *(uint32_t *)(self + 0x10) = 0;
        *(uint64_t *)(self + 0x18) = 0;
        *(uint32_t *)(self + 0x20) = 0;
    }
    self[0x24] = w_NVar1.v;
    return;
}

// @f4 0x141c1e930  gamebryo/corelibs/nianimation/NiColorData.cpp:69
uint64_t NiAnimationKey_GuaranteeKeyAtStartAndEnd(uint32_t, uint32_t, uint64_t, uint64_t, float, float);

void NiColorData_GuaranteeKeysAtStartAndEnd(uint64_t self, float fStartTime, float fEndTime)
{
    uint64_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    if (value1 <= 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(self + 0x20);
    outputValue1 = value2;
    NiAnimationKey_GuaranteeKeyAtStartAndEnd(3, value3, reinterpret_cast<uintptr_t>(&outputValue1), self + 0x10, fStartTime, fEndTime);
    const uint64_t value6 = outputValue1;
    *reinterpret_cast<uint64_t*>(self + 0x18) = value6;
    return;
}

// @f4 0x141c1e980  gamebryo/corelibs/nianimation/NiColorData.cpp:80
namespace ns_NiColorData_GetSequenceData {
struct Object;
struct NiColorData;
struct Object3;
struct NiRefObject;
struct Object5;

struct Object
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

class NiColorKey;
struct NiColorData
{
    uint8_t pad0[0x10];
    int m_uiNumKeys;
    uint8_t pad14[0x4];
    NiColorKey* m_pkKeys;
    int m_eType;
    void GetSequenceData(float apArg2, float apArg3, Object3* apArg4);
};

struct Object3
{
    Object5* m0;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object5
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

extern "C" void NiObject_CreateDeepCopy(void*, void*, float, void*);
extern "C" void NiColorData_ReplaceAnim(void*, void*, int, int);
extern "C" void NiAnimationKey_CopySequence(int, int, void*, int, float, float, void*, void*);

void NiColorData::GetSequenceData(float fStartTime, float fEndTime, Object3* apArg4)
{
    Object* spDeepCopy;
    int uiNewNumKeys;
    void* pkNewKeys;
    spDeepCopy = 0;
    NiObject_CreateDeepCopy(this, &spDeepCopy, fEndTime, apArg4);
    NiRefObject* value8 = (NiRefObject*)spDeepCopy;
    if (spDeepCopy != 0)
    {
        _InterlockedIncrement((long*)&spDeepCopy->m8);
    }
    if (m_uiNumKeys != 0)
    {
        int value2 = m_uiNumKeys;
        void* value3 = m_pkKeys;
        int value4 = m_eType;
        pkNewKeys = 0;
        uiNewNumKeys = 0;
        NiAnimationKey_CopySequence(3, value4, value3, value2, fStartTime, fEndTime, &pkNewKeys, &uiNewNumKeys);
        NiColorData_ReplaceAnim(value8, pkNewKeys, uiNewNumKeys, m_eType);
    }
    if (apArg4->m0 != (void*)value8)
    {
        Object5* value10 = apArg4->m0;
        if (value8 != 0)
        {
            void* value9 = apArg4->m0;
            _InterlockedIncrement((long*)&value8->m_uiRefCount);
            value10 = (Object5*)value9;
        }
        apArg4->m0 = (Object5*)value8;
        if (value10 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value10->m_uiRefCount);
            if (count0 == 0)
            {
                value10->DeleteThis();
            }
        }
    }
    if (value8 != 0)
    {
        if (_InterlockedDecrement((long*)&value8->m_uiRefCount) == 0)
        {
            value8->DeleteThis();
        }
    }
    if (spDeepCopy != 0)
    {
        NiRefObject* value12 = (NiRefObject*)spDeepCopy;
        if (_InterlockedDecrement((long*)&spDeepCopy->m8) == 0)
        {
            value12->DeleteThis();
        }
    }
}
}   // namespace ns_NiColorData_GetSequenceData

// @f4 0x141c1eab0  gamebryo/corelibs/nianimation/NiColorData.cpp:104
// Same code as 0x14019c020 (matched). Original name unknown.
void NiColorData_CreateObject();

void CreateNS_NiColorData_Create(void)
{
    NiColorData_CreateObject();
    return;
}

// @f4 0x141c1eb00  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiColorData_operator_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x142af0a60  gamebryo/corelibs/nianimation/NiColorData.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiColorData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiColorData type by name.  src: STRING "NiColorData"
void init_NiColorData_ms_RTTI()
{
    NiRTTI_ctor(&NiColorData_ms_RTTI, "NiColorData", &NiObject_ms_RTTI);
}
