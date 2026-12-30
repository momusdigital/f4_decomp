// Functions of gamebryo/corelibs/nianimation/NiFloatData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "shared/OwnedRef.h"
#include "shared/VirtualObject.h"

// @f4 0x141c1d250  gamebryo/corelibs/nianimation/NiFloatData.cpp:108
namespace ns_NiFloatData_LoadBinary {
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

typedef void* (*MakeFunc_141c1d250)(NiStream*, uint32_t);
typedef void (*FillFunc_141c1d250)(void*, uint32_t, uint8_t);

// Per value type: element size, construct and fill functions.
extern uint8_t NiAnimationKey_ms_keysizes[];
extern MakeFunc_141c1d250 NiAnimationKey_ms_loaders[];
extern FillFunc_141c1d250 NiAnimationKey_ms_fillderived[];

void NiObject_LoadBinary(void* self, NiStream* stream);

struct NiFloatData {
    uint64_t unk00, unk08, unk10, unk18;
    uint32_t unk20;
    uint8_t unk24;
};

// Takes over the data block.
void NiFloatData_ReplaceAnim(NiFloatData* value, void* data, int count, int type);

static inline void ReadBytes_141c1d250(NiStream* stream, void* buffer, uint32_t size)
{
    NiBinaryStream* r = stream->m_pkIstr;
    r->m_uiAbsoluteCurrentPos += r->Read(buffer, size);
}

void NiFloatData_LoadBinary(NiFloatData* self, NiStream& stream)
{
    int eType;
    uint32_t uiNumKeys;

    NiObject_LoadBinary(self, &stream);
    ReadBytes_141c1d250(&stream, &uiNumKeys, 4);
    if (uiNumKeys > 0) {
        ReadBytes_141c1d250(&stream, &eType, 4);
        self->unk24 = NiAnimationKey_ms_keysizes[eType];
        MakeFunc_141c1d250 make = NiAnimationKey_ms_loaders[eType];
        void* data = make(&stream, uiNumKeys);
        NiAnimationKey_ms_fillderived[eType](data, uiNumKeys, self->unk24);
        NiFloatData_ReplaceAnim(self, data, uiNumKeys, eType);
    }
}
}   // namespace ns_NiFloatData_LoadBinary

// @f4 0x141c1d320  gamebryo/corelibs/nianimation/NiFloatData.cpp:136
void NiObject_LinkObject();

void NiFloatData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}

// @f4 0x141c1d330  gamebryo/corelibs/nianimation/NiFloatData.cpp:141
void NiObject_RegisterStreamables();

void NiFloatData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}

// @f4 0x141c1d340  gamebryo/corelibs/nianimation/NiFloatData.cpp:146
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
struct NiFloatDataSaveKey;
typedef void (*NiFloatDataKeySave)(PairStream& stream, NiFloatDataSaveKey* keys, unsigned int count);

extern NiFloatDataKeySave NiAnimationKey_ms_saves[];  // the save function for each key type

// src: RTTI (.?AVNiFloatData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiFloatDataSaveView {
    void* vtable;
    void* unk08;
    uint32_t numKeys;         // 10
    uint32_t unk14;
    NiFloatDataSaveKey* keys;     // 18
    int keyType;              // 20
};

void NiObject_SaveBinary(NiFloatDataSaveView* data, PairStream& stream);  // NiObject::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiFloatData) and RTTI. Saves the key count and,
// when there are keys, the key type and the keys themselves.
void SaveBinary(NiFloatDataSaveView* data, PairStream& stream)
{
    NiObject_SaveBinary(data, stream);
    PairSaveBinary(stream, data->numKeys);
    if (data->numKeys > 0) {
        PairSaveBinary(stream, data->keyType);
        NiAnimationKey_ms_saves[data->keyType](stream, data->keys, data->numKeys);
    }
}

// @f4 0x141c1d3f0  gamebryo/corelibs/nianimation/NiFloatData.cpp:164
// src: modding community (Gamebryo NiAnimationKey: keys of one type compared through a per-type function)
struct NiFloatDataKey;
typedef bool (*NiFloatDataKeyEqual)(const NiFloatDataKey& key, const NiFloatDataKey& other);

extern NiFloatDataKeyEqual NiAnimationKey_ms_equals[];  // NiFloatKey's equality function for each key type

// src: RTTI (.?AVNiFloatData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiFloatDataView {
    void* vtable;
    void* unk08;
    uint32_t numKeys;    // 10
    uint32_t unk14;
    char* keys;          // 18 numKeys keys of keySize bytes
    int keyType;         // 20
    uint8_t keySize;     // 24
};

bool NiObject_IsEqual(NiFloatDataView* data, NiFloatDataView* other);  // NiObject::IsEqual

// src: modding community (Gamebryo NiAnimationKey::GetKeyAt, inlined)
inline NiFloatDataKey* GetKeyAt(char* keys, unsigned int index, uint8_t keySize)
{
    return reinterpret_cast<NiFloatDataKey*>(keys + index * keySize);
}

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiFloatData) and RTTI. Equal when the base part,
// the key count, key type and key size agree and every key compares equal with the type's function.
bool IsEqual(NiFloatDataView* data, NiFloatDataView* other)
{
    if (!NiObject_IsEqual(data, other)) {
        return false;
    }
    if (data->numKeys != other->numKeys || data->keyType != other->keyType || data->keySize != other->keySize) {
        return false;
    }
    NiFloatDataKeyEqual equal = NiAnimationKey_ms_equals[data->keyType];
    for (unsigned int i = 0; i < data->numKeys; ++i) {
        if (!equal(*GetKeyAt(data->keys, i, data->keySize), *GetKeyAt(other->keys, i, data->keySize))) {
            return false;
        }
    }
    return true;
}

// @f4 0x141c1d5a0  gamebryo/corelibs/nianimation/NiFloatData.cpp:36
class NiFloatData;
class NiFloatKey;
namespace NiAnimationKey {
enum KeyType {};
}
class NiFloatData {
public:
    void ReplaceAnim(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
};

extern uint8_t NiAnimationKey_ms_deletes;
extern uint8_t NiAnimationKey_ms_keysizes;

// src: PC_PDB_2019 0x141c1d5a0
void NiFloatData::ReplaceAnim(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)pkKeys;
    uint32_t a3 = (uint32_t)eType;
    struct { uint8_t v; } w_NVar1;

    if (*(int64_t *)(self + 0x18) != 0) {
        (*(void (**)(int64_t))(&NiAnimationKey_ms_deletes + (int64_t)*(int *)(self + 0x20) * 8))(*(int64_t *)(self + 0x18));
    }
    if (!(((a1 == (uint8_t *)0x0) || (uiNumKeys == 0)) || (a3 == 0))) {
        w_NVar1.v = *(uint8_t *)(&NiAnimationKey_ms_keysizes + (int)a3);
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

// @f4 0x141c1d640  gamebryo/corelibs/nianimation/NiFloatData.cpp:51
namespace ns_NiFloatData_SetAnim {
// NiFloatData_SetAnim: conditionally initializes fields at +0x10, +0x18, +0x20, +0x24.
// If any of rdx, r8d, r9d is zero, zero all four fields; otherwise set them from the args.
// field24 is looked up from a byte table at NiAnimationKey_ms_keysizes using r9d as index.
// src: reasoned from the conditional field stores (test/je pattern) and the table lookup.

struct NiFloatData {
    uint8_t pad[0x10];
    uint32_t m_uiNumKeys;
    uint8_t pad2[4];
    uint64_t m_pkKeys;
    uint32_t m_eType;
    uint8_t m_ucKeySize;
    void SetAnim(uint64_t value, uint32_t index, uint32_t count);
};

extern uint8_t NiAnimationKey_ms_keysizes[];

void NiFloatData::SetAnim(uint64_t pkKeys, uint32_t uiNumKeys, uint32_t eType)
{
    if (pkKeys != 0 && uiNumKeys != 0 && eType != 0) {
        uint8_t lookup = NiAnimationKey_ms_keysizes[(int32_t)eType];
        m_ucKeySize = lookup;
        m_uiNumKeys = uiNumKeys;
        m_pkKeys = pkKeys;
        m_eType = eType;
    } else {
        m_uiNumKeys = 0;
        m_pkKeys = 0;
        m_eType = 0;
        m_ucKeySize = 0;
    }
}
}   // namespace ns_NiFloatData_SetAnim

// @f4 0x141c1d690  gamebryo/corelibs/nianimation/NiFloatData.cpp:69
// A released-entry queue: a count, a slot word and a flags word.
struct ReleaseQueue
{
    uint32_t unk00;   // 0x00
    uint32_t unk04;   // 0x04
    uint32_t unk08;   // 0x08
    uint32_t unk0c;   // 0x0c
    uint32_t count;   // 0x10
    uint32_t unk14;   // 0x14
    uint64_t slot;    // 0x18
    uint32_t flags;   // 0x20
};

// Rebuilds the queue payload; the two floats are passed on the stack.
void NiAnimationKey_GuaranteeKeyAtStartAndEnd(uint32_t a1, uint32_t a2, uint64_t* slot, uint32_t* count, float f1, float f2);

// Rewrites the queue slot when the queue still holds entries.
void NiFloatData_GuaranteeKeysAtStartAndEnd(ReleaseQueue* queue, float first, float second)
{
    if (queue->count > 0)
    {
        uint64_t slot = queue->slot;
        NiAnimationKey_GuaranteeKeyAtStartAndEnd(0, queue->flags, &slot, &queue->count, first, second);
        queue->slot = slot;
    }
}

// @f4 0x141c1d6e0  gamebryo/corelibs/nianimation/NiFloatData.cpp:80
namespace ns_NiFloatData_GetSequenceData {
struct NiRefObject;
struct NiFloatData;
struct Object3;
struct Object4;
struct Object5;

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

class NiFloatKey;
struct NiFloatData
{
    uint8_t pad0[0x10];
    int m_uiNumKeys;
    uint8_t pad14[0x4];
    NiFloatKey* m_pkKeys;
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

void* NiObject_CreateDeepCopy(void*, void*, float, void*);
void* NiFloatData_ReplaceAnim(void*, void*, int, int);
void* NiAnimationKey_CopySequence(int, int, void*, int, float, float, void*, void*);

void NiFloatData::GetSequenceData(float fStartTime, float fEndTime, Object3* apArg4)
{
    NiRefObject* spDeepCopy;
    int uiNewNumKeys;
    void* pkNewKeys;
    spDeepCopy = 0;
    NiObject_CreateDeepCopy(this, &spDeepCopy, fEndTime, apArg4);
    Object4* value8 = (Object4*)spDeepCopy;
    if (spDeepCopy != 0)
    {
        _InterlockedIncrement((long*)&spDeepCopy->m_uiRefCount);
    }
    if (m_uiNumKeys != 0)
    {
        int value2 = m_uiNumKeys;
        void* value3 = m_pkKeys;
        int value4 = m_eType;
        pkNewKeys = 0;
        uiNewNumKeys = 0;
        NiAnimationKey_CopySequence(0, value4, value3, value2, fStartTime, fEndTime, &pkNewKeys, &uiNewNumKeys);
        NiFloatData_ReplaceAnim(value8, pkNewKeys, uiNewNumKeys, m_eType);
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
    NiRefObject* value12 = spDeepCopy;
    if (value12 != 0)
    {
        if (_InterlockedDecrement((long*)&value12->m_uiRefCount) == 0)
        {
            value12->DeleteThis();
        }
    }
}
}   // namespace ns_NiFloatData_GetSequenceData

// @f4 0x141c1d810  gamebryo/corelibs/nianimation/NiFloatData.cpp:105
// Same code as 0x14019c020 (matched). Original name unknown.
void NiFloatData_CreateObject();

void CreateNS_NiFloatData_Create(void)
{
    NiFloatData_CreateObject();
    return;
}

// @f4 0x141c1d820  gamebryo/corelibs/nisystem/nibinaryloadsave.h:77
namespace ns_NiBinaryStreamLoadEnum_NiAnimationKey_KeyType {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoadEnum_NiAnimationKey_KeyType(NiBinaryStream* is, void* pValue)
{
	is->m_uiAbsoluteCurrentPos += is->Read(pValue, 4);
}
}   // namespace ns_NiBinaryStreamLoadEnum_NiAnimationKey_KeyType

// @f4 0x141c1d840  gamebryo/corelibs/nisystem/nibinaryloadsave.h:130
struct PositionTrackingStream141c1d840 {
    typedef size_t (*Transfer)(PositionTrackingStream141c1d840*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord_141c1d840(PositionTrackingStream141c1d840* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}

// @f4 0x141c1d860  gamebryo/corelibs/nimain/NiStream.inl:42
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiStreamLoadEnum_NiAnimationKey_KeyType(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}

// @f4 0x141c1d890  gamebryo/corelibs/nimain/NiStream.inl:69
namespace ns_NiStreamSaveEnum_NiAnimationKey_KeyType {
struct NiStream
{
    uint8_t unknown000[0x3a0];
    VirtualObject* m_pkOstr;
};

void NiStreamSaveEnum_NiAnimationKey_KeyType(NiStream* kStream, void* context)
{
    VirtualObject* vo = kStream->m_pkOstr;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveEnum_NiAnimationKey_KeyType

// @f4 0x141c1d900  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiFloatData_operator_assign(OwnedRef** destination, OwnedRef* const* source) {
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

// @f4 0x142af0a20  gamebryo/corelibs/nianimation/NiFloatData.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatData type by name.  src: STRING "NiFloatData"
void init_NiFloatData_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatData_ms_RTTI, "NiFloatData", &NiObject_ms_RTTI);
}
