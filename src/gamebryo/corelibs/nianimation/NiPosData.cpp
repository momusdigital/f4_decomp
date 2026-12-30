// Functions of gamebryo/corelibs/nianimation/NiPosData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <type_traits>
#include <stdint.h>
#include "shared/OwnedRef.h"
#include "NiObject.h"
#include "types/NiPosKey.h"

// @f4 0x141c2fba0  gamebryo/corelibs/nianimation/NiPosData.cpp:107
namespace ns_NiPosData_LoadBinary {
class NiBinaryStream {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint32_t size);

    uint64_t m_uiAbsoluteCurrentPos;
};

class NiStream {
public:
    uint64_t unk000[115];
    NiBinaryStream* m_pkIstr;
};

typedef void* (*MakeFunc)(NiStream*, uint32_t);
typedef void (*FillFunc)(void*, uint32_t, uint8_t);

// Per value type: element size, construct and fill functions.
extern uint8_t NiAnimationKey_ms_keysizes_6;
extern void* NiAnimationKey_ms_loaders_6;
extern void* NiAnimationKey_ms_fillderived_6;

void NiObject_LoadBinary(void* self, NiStream* stream);

struct NiPosData {
    uint64_t unk00, unk08, unk10, unk18;
    uint32_t unk20;
    uint8_t unk24;
};

// Takes over the data block.
void NiPosData_ReplaceAnim(NiPosData* value, void* data, int count, int type);

static inline void ReadBytes(NiStream* stream, void* buffer, uint32_t size)
{
    NiBinaryStream* r = stream->m_pkIstr;
    r->m_uiAbsoluteCurrentPos += r->Read(buffer, size);
}

void NiPosData_LoadBinary(NiPosData* self, NiStream& stream)
{
    int ePosType;
    uint32_t uiNumKeys;

    NiObject_LoadBinary(self, &stream);
    ReadBytes(&stream, &uiNumKeys, 4);
    if (uiNumKeys > 0) {
        ReadBytes(&stream, &ePosType, 4);
        self->unk24 = (&NiAnimationKey_ms_keysizes_6)[ePosType];
        MakeFunc make = reinterpret_cast<MakeFunc*>(&NiAnimationKey_ms_loaders_6)[ePosType];
        void* data = make(&stream, uiNumKeys);
        reinterpret_cast<FillFunc*>(&NiAnimationKey_ms_fillderived_6)[ePosType](data, uiNumKeys, self->unk24);
        NiPosData_ReplaceAnim(self, data, uiNumKeys, ePosType);
    }
}
}   // namespace ns_NiPosData_LoadBinary

// @f4 0x141c2fc70  gamebryo/corelibs/nianimation/NiPosData.cpp:135
void NiObject_LinkObject();

void NiPosData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}

// @f4 0x141c2fc80  gamebryo/corelibs/nianimation/NiPosData.cpp:140
void NiObject_RegisterStreamables();

void NiPosData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}

// @f4 0x141c2fc90  gamebryo/corelibs/nianimation/NiPosData.cpp:145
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
struct NiPosDataSaveKey;
typedef void (*NiPosDataKeySave)(PairStream& stream, NiPosDataSaveKey* keys, unsigned int count);

extern NiPosDataKeySave NiAnimationKey_ms_saves_6[];  // the save function for each key type

// src: RTTI (.?AVNiPosData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiPosDataSaveView {
    void* vtable;
    void* unk08;
    uint32_t numKeys;         // 10
    uint32_t unk14;
    NiPosDataSaveKey* keys;     // 18
    int keyType;              // 20
};

void NiObject_SaveBinary(NiPosDataSaveView* data, PairStream& stream);  // NiObject::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiPosData) and RTTI. Saves the key count and,
// when there are keys, the key type and the keys themselves.
void SaveBinary(NiPosDataSaveView* data, PairStream& stream)
{
    NiObject_SaveBinary(data, stream);
    PairSaveBinary(stream, data->numKeys);
    if (data->numKeys > 0) {
        PairSaveBinary(stream, data->keyType);
        NiAnimationKey_ms_saves_6[data->keyType](stream, data->keys, data->numKeys);
    }
}

// @f4 0x141c2fd40  gamebryo/corelibs/nianimation/NiPosData.cpp:163
namespace ns_NiPosData_IsEqual {
// src: modding community (Gamebryo NiAnimationKey: keys of one type compared through a per-type function)
struct NiPosDataKey;
typedef bool (*NiPosDataKeyEqual)(const NiPosDataKey& key, const NiPosDataKey& other);

extern NiPosDataKeyEqual NiAnimationKey_ms_equals_6[];  // NiPosKey's equality function for each key type

// src: RTTI (.?AVNiPosData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiPosDataView {
    void* vtable;
    void* unk08;
    uint32_t numKeys;    // 10
    uint32_t unk14;
    char* keys;          // 18 numKeys keys of keySize bytes
    int keyType;         // 20
    uint8_t keySize;     // 24
};

bool NiObject_IsEqual(NiPosDataView* data, NiPosDataView* other);  // NiObject::IsEqual

// src: modding community (Gamebryo NiAnimationKey::GetKeyAt, inlined)
inline NiPosDataKey* GetKeyAt(char* keys, unsigned int index, uint8_t keySize)
{
    return reinterpret_cast<NiPosDataKey*>(keys + index * keySize);
}

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiPosData) and RTTI. Equal when the base part,
// the key count, key type and key size agree and every key compares equal with the type's function.
bool IsEqual(NiPosDataView* data, NiPosDataView* pkObject)
{
    if (!NiObject_IsEqual(data, pkObject)) {
        return false;
    }
    if (data->numKeys != pkObject->numKeys || data->keyType != pkObject->keyType || data->keySize != pkObject->keySize) {
        return false;
    }
    NiPosDataKeyEqual equal = NiAnimationKey_ms_equals_6[data->keyType];
    for (unsigned int i = 0; i < data->numKeys; ++i) {
        if (!equal(*GetKeyAt(data->keys, i, data->keySize), *GetKeyAt(pkObject->keys, i, data->keySize))) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_NiPosData_IsEqual

// @f4 0x141c2fde0  gamebryo/corelibs/nianimation/NiPosData.cpp:104
namespace ns_NiPosData_CreateObject {
struct MemoryManager {
    void* Allocate(size_t size, uint32_t align, bool aligned) throw();
};

struct NiPosData {
    void* vtable;
    void* base;
    uint32_t a;
    uint8_t pad14[0x4];
    uint64_t b;
    uint32_t c;
    uint8_t d;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char NiPosData_vftable[];
extern __declspec(thread) int etMemContextS;
void NiObject_ctor(void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

void* NiPosData_CreateObject()
{
    ContextGuard guard(0x74);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    NiPosData* obj = (NiPosData*)MemoryManager_Instance_cbuffer.Allocate(0x28, 0, false);
    if (obj)
    {
        NiObject_ctor(obj);
        ((void**)obj)[0] = NiPosData_vftable;
        obj->a = 0;
        obj->b = 0;
        obj->c = 0;
        obj->d = 0;
        return obj;
    }
    return obj;
}
}   // namespace ns_NiPosData_CreateObject

// @f4 0x141c2fef0  gamebryo/corelibs/nianimation/NiPosData.cpp:36
#pragma push_macro("ms_deletes")
#pragma push_macro("ms_keysizes")
namespace ns_NiPosData_ReplaceAnim {
// NiPosData::ReplaceAnim // src: PC_PDB_2019 0x141c2fef0
// Replaces the position key array of the data block. The per-key-type delete helpers and key sizes are
// static tables of NiAnimationKey, addressed relative to the module base.

extern "C" char __ImageBase;

// src: PDB 1.10.155
class NiAnimationKey
{
public:
    enum KeyType : int
    {
        NOINTERP = 0,
        LINKEY = 1,
        BEZKEY = 2,
        TCBKEY = 3,
        EULERKEY = 4,
        STEPKEY = 5,
        NUMKEYTYPES = 6
    };
};

// src: PDB 1.10.155



// src: PDB 1.10.155
struct NiPosData : NiObject
{
    unsigned int m_uiNumKeys;
    NiPosKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned __int8 m_ucKeySize;

    void ReplaceAnim(NiPosKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
};

typedef void (*KeyDeleteFunc)(NiPosKey*);

// NiAnimationKey::ms_deletes / ms_keysizes: one delete helper (stride 8) and one key size per key type
#define ms_deletes ((KeyDeleteFunc*)((char*)&__ImageBase + 0x5C0B390))
#define ms_keysizes ((const unsigned char*)&__ImageBase + 0x5C0B7E6)

void NiPosData::ReplaceAnim(NiPosKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    if (m_pkKeys)
        ms_deletes[m_eType](m_pkKeys);

    if (pkKeys && uiNumKeys)
    {
        m_ucKeySize = ms_keysizes[eType];
        m_uiNumKeys = uiNumKeys;
        m_pkKeys = pkKeys;
        m_eType = eType;
    }
    else
    {
        m_uiNumKeys = 0;
        m_pkKeys = 0;
        m_eType = NiAnimationKey::NOINTERP;
        m_ucKeySize = 0;
    }
}
}   // namespace ns_NiPosData_ReplaceAnim
#pragma pop_macro("ms_deletes")
#pragma pop_macro("ms_keysizes")

// @f4 0x141c2ff80  gamebryo/corelibs/nianimation/NiPosData.cpp:51
// src: RTTI (NiPosData vtable in the neighbouring destructor); Gamebryo NiPosData::SetAnim
// Key size in bytes for each NiAnimationKey::KeyType.
extern const unsigned char NiAnimationKey_ms_keysizes_6[];

class NiPosData : public NiRefObject
{
public:
    void SetAnim(void* pkKeys, unsigned int uiNumKeys, int eType);

    unsigned int m_uiNumKeys;    // 10
    void* m_pkKeys;              // 18
    int m_eType;                 // 20
    unsigned char m_ucKeySize;   // 24
};

void NiPosData::SetAnim(void* pkKeys, unsigned int uiNumKeys, int eType)
{
    if (!pkKeys || uiNumKeys == 0)
    {
        m_uiNumKeys = 0;
        m_pkKeys = 0;
        m_eType = 0;
        m_ucKeySize = 0;
        return;
    }

    m_ucKeySize = NiAnimationKey_ms_keysizes_6[eType];
    m_uiNumKeys = uiNumKeys;
    m_pkKeys = pkKeys;
    m_eType = eType;
}

// @f4 0x141c2ffc0  gamebryo/corelibs/nianimation/NiPosData.cpp:69
uint64_t NiAnimationKey_GuaranteeKeyAtStartAndEnd(uint32_t, uint32_t, uint64_t, uint64_t, float, float);

void NiPosData_GuaranteeKeysAtStartAndEnd(uint64_t self, float fStartTime, float fEndTime)
{
    uint64_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    if (value1 <= 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(self + 0x20);
    outputValue1 = value2;
    NiAnimationKey_GuaranteeKeyAtStartAndEnd(::NiAnimationKey::POSKEY, value3, reinterpret_cast<uintptr_t>(&outputValue1), self + 0x10, fStartTime, fEndTime);
    const uint64_t value6 = outputValue1;
    *reinterpret_cast<uint64_t*>(self + 0x18) = value6;
    return;
}

// @f4 0x141c30010  gamebryo/corelibs/nianimation/NiPosData.cpp:80
namespace ns_NiPosData_GetSequenceData {
struct NiRefObject;
struct NiPosData;
struct Object3;
struct Object4;
struct Object5;

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

class NiPosKey;
struct NiPosData
{
    uint8_t pad0[0x10];
    int m_uiNumKeys;
    uint8_t pad14[0x4];
    NiPosKey* m_pkKeys;
    int m_eType;
    void GetSequenceData(float apArg2, float apArg3, Object3* apArg4);
};

struct Object3
{
    Object5* m0;
};

struct Object4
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

void NiObject_CreateDeepCopy(NiPosData*, NiRefObject**, float, void*);
void NiAnimationKey_CopySequence(int, int, void*, int, float, float, void*&, unsigned int&);
void NiPosData_ReplaceAnim(Object4*, void*, unsigned int, int);

void NiPosData::GetSequenceData(float fStartTime, float fEndTime, Object3* apArg4)
{
    NiRefObject* spDeepCopy;
    unsigned int uiNewNumKeys;
    void* pkNewKeys;
    (&spDeepCopy)[0] = 0;
    NiObject_CreateDeepCopy(this, &spDeepCopy, fEndTime, apArg4);
    Object4* value8 = (Object4*)spDeepCopy;
    if (value8 != 0)
    {
        _InterlockedIncrement((long*)&value8->m_uiRefCount);
    }
    if (m_uiNumKeys != 0)
    {
        int value2 = m_uiNumKeys;
        void* value3 = m_pkKeys;
        int value4 = m_eType;
        (&pkNewKeys)[0] = 0;
        (&uiNewNumKeys)[0] = 0;
        NiAnimationKey_CopySequence(NiAnimationKey::POSKEY, value4, value3, value2, fStartTime, fEndTime, pkNewKeys, uiNewNumKeys);
        NiPosData_ReplaceAnim(value8, pkNewKeys, uiNewNumKeys, m_eType);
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
        (&apArg4->m0)[0] = (Object5*)value8;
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
    NiRefObject* value12 = spDeepCopy;
    if (value12 != 0)
    {
        if (_InterlockedDecrement((long*)&value12->m_uiRefCount) == 0)
        {
            value12->DeleteThis();
        }
    }
}
}   // namespace ns_NiPosData_GetSequenceData

// @f4 0x141c30140  gamebryo/corelibs/nianimation/NiPosData.cpp:104
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPosData_CreateObject();

void CreateNS_NiPosData_Create(void)
{
    NiPosData_CreateObject();
    return;
}

// @f4 0x141c30150  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiPosData_operator_assign(OwnedRef** destination, OwnedRef* const* source) {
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

// @f4 0x142af1430  gamebryo/corelibs/nianimation/NiPosData.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPosData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPosData type by name.  src: STRING "NiPosData"
void init_NiPosData_ms_RTTI()
{
    NiRTTI_ctor(&NiPosData_ms_RTTI, "NiPosData", &NiObject_ms_RTTI);
}
