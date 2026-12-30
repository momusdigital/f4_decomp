// Functions of gamebryo/corelibs/nianimation/NiBoolData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/OwnedRef.h"
#include "types/NiBoolKey.h"
#include "types/NiStream.h"
#include "types/NiRTTI.h"

// @f4 0x141c33500  gamebryo/corelibs/nianimation/NiBoolData.cpp:103
namespace ns_NiBoolData_LoadBinary {
class NiBinaryStream
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(void* pvBuffer, uint32_t uiBytes);

    uint64_t m_uiAbsoluteCurrentPos;
};

class NiStream
{
public:
    uint8_t m_aucData[0x398];
    NiBinaryStream* m_pkIstr;
};

struct NiAnimationKey
{
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };
};

typedef NiBoolKey* (*NiBoolKeyCreateFunction)(NiStream& kStream, unsigned int uiNumKeys);
typedef void (*NiBoolKeyFillDerivedFunction)(NiBoolKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);

extern NiBoolKeyCreateFunction NiAnimationKey_ms_loaders_30[NiAnimationKey::NUMKEYTYPES];
extern NiBoolKeyFillDerivedFunction NiAnimationKey_ms_fillderived_30[NiAnimationKey::NUMKEYTYPES];
extern unsigned char NiAnimationKey_ms_keysizes_30[NiAnimationKey::NUMKEYTYPES];

void NiObject_LoadBinary(void* pkObject, NiStream& kStream);

class NiBoolData
{
public:
    virtual void Slot00();
    void ReplaceAnim(NiBoolKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void LoadBinary(NiStream& kStream);

    uint32_t m_uiRefCount;
    uint64_t m_pkUnused10;
    NiBoolKey* m_pkKeys;
    uint32_t m_uiNumKeys;
    uint8_t m_ucKeySize;
};

static inline void LoadBinaryBytes(NiStream& kStream, void* pvBuffer, uint32_t uiBytes)
{
    NiBinaryStream* pkStream = kStream.m_pkIstr;
    pkStream->m_uiAbsoluteCurrentPos += pkStream->DoRead(pvBuffer, uiBytes);
}

// src: PC_PDB_2019 0x141c33500
void NiBoolData::LoadBinary(NiStream& kStream)
{
    NiObject_LoadBinary(this, kStream);

    unsigned int uiNumKeys;
    NiAnimationKey::KeyType eBoolType = NiAnimationKey::STEPKEY;
    LoadBinaryBytes(kStream, &uiNumKeys, 4);
    if (uiNumKeys > 0)
    {
        LoadBinaryBytes(kStream, &eBoolType, 4);
        m_ucKeySize = NiAnimationKey_ms_keysizes_30[eBoolType];
        NiBoolKeyCreateFunction pfnCreate = NiAnimationKey_ms_loaders_30[eBoolType];
        NiBoolKey* pkKeys = pfnCreate(kStream, uiNumKeys);
        NiBoolKeyFillDerivedFunction pfnFill = NiAnimationKey_ms_fillderived_30[eBoolType];
        pfnFill(pkKeys, uiNumKeys, m_ucKeySize);
        ReplaceAnim(pkKeys, uiNumKeys, eBoolType);
    }
}
}   // namespace ns_NiBoolData_LoadBinary

// @f4 0x141c335e0  gamebryo/corelibs/nianimation/NiBoolData.cpp:132
void NiObject_LinkObject();

void NiBoolData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}

// @f4 0x141c335f0  gamebryo/corelibs/nianimation/NiBoolData.cpp:137
namespace ns_NiBoolData_RegisterStreamables {
// src: PC_PDB_2019 0x141c335f0

class NiObject
{
public:
    virtual bool RegisterStreamables(NiStream& stream);
};

class NiBoolData : public NiObject
{
public:
    virtual bool RegisterStreamables(NiStream& stream) override;
};

// src: PC_PDB_2019 0x141c335f0
bool NiBoolData::RegisterStreamables(NiStream& stream)
{
    return NiObject::RegisterStreamables(stream);
}
}   // namespace ns_NiBoolData_RegisterStreamables

// @f4 0x141c33600  gamebryo/corelibs/nianimation/NiBoolData.cpp:142
namespace ns_NiBoolData_SaveBinary {
struct NiBinaryStream {
    virtual void Close();
    virtual bool IsOpen() const;
    virtual bool AtEnd() const;
    virtual size_t Length() const;
    virtual bool Seek(size_t position);
    virtual void Flush();
    virtual size_t Read(void* data, size_t bytes);

    size_t m_uiAbsoluteCurrentPos;

    void ReadUInt32(void* value)
    {
        m_uiAbsoluteCurrentPos += Read(value, sizeof(uint32_t));
    }
};

struct Archive {
    unsigned char archiveState[0x3a0];
    NiBinaryStream* input;

    void ReadUInt32(void* value) { input->ReadUInt32(value); }
};

struct SerializedBuffer {
    uint32_t count;
    void* entries;
    int32_t type;
};

struct NiBoolData {
    const void* dispatch;
    uint32_t referenceCount;
    uint32_t recordFlags;
    SerializedBuffer buffer;
};

typedef void (*BufferReader)(Archive*, void*, uint32_t);

extern "C" {
    extern BufferReader NiAnimationKey_ms_saves_30[];
    void NiObject_SaveBinary(NiBoolData*, Archive*);
}

void NiBoolData_SaveBinary(NiBoolData* record, Archive* kStream)
{
    NiObject_SaveBinary(record, kStream);
    kStream->ReadUInt32(&record->buffer.count);
    if (record->buffer.count > 0) {
        kStream->ReadUInt32(&record->buffer.type);
        NiAnimationKey_ms_saves_30[record->buffer.type](kStream, record->buffer.entries, record->buffer.count);
    }
}
}   // namespace ns_NiBoolData_SaveBinary

// @f4 0x141c336b0  gamebryo/corelibs/nianimation/NiBoolData.cpp:158
namespace ns_NiBoolData_IsEqual {
typedef bool (__cdecl* KeyCompare)(void*, void*);
extern KeyCompare NiAnimationKey_ms_equals_30[];
class NiFloatKey;
struct NiFloatData {
    uintptr_t unk00, unk08;
    unsigned int m_uiNumKeys;
    NiFloatKey* m_pKeyArray;
    int m_eRequestType;
    unsigned char m_ucKeyDataSize;
    bool NiObject_IsEqual(NiFloatData* other);
    bool Equals(NiFloatData* other);
};
// src: New Vegas NiFloatData equality twin.
bool NiFloatData::Equals(NiFloatData* pkObject)
{
    if (!NiObject_IsEqual(pkObject))
    {
        return false;
    }
    if (m_uiNumKeys != pkObject->m_uiNumKeys)
    {
        return false;
    }
    if (m_eRequestType != pkObject->m_eRequestType)
    {
        return false;
    }
    if (m_ucKeyDataSize != pkObject->m_ucKeyDataSize)
    {
        return false;
    }
    KeyCompare cmp = NiAnimationKey_ms_equals_30[m_eRequestType];
    unsigned int iKeyIndex = 0;
    if (m_uiNumKeys > 0)
    {
        do
        {
            void* a = (char*)pkObject->m_pKeyArray + (unsigned int)m_ucKeyDataSize * iKeyIndex;
            void* n = (char*)m_pKeyArray + (unsigned int)m_ucKeyDataSize * iKeyIndex;
            if (!cmp(n, a))
            {
                return false;
            }
            ++iKeyIndex;
        } while (iKeyIndex < m_uiNumKeys);
    }
    return true;
}
}   // namespace ns_NiBoolData_IsEqual

// @f4 0x141c33750  gamebryo/corelibs/nianimation/NiBoolData.cpp:99
namespace ns_NiBoolData_CreateObject {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class NiObject_ctor_
{
public:
    NiObject_ctor_() throw();
    virtual void Slot0();
    long references;
    char unknown0c[4];
};

class NiBoolKey;
class NiBoolData : public NiObject_ctor_
{
public:
    NiBoolData() throw() : count(0), keys(0), keyType(0), flag(0) {}
    virtual void Slot0();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    uint32_t count;
    uint32_t pad14;
    NiBoolKey* keys;
    uint32_t keyType;
    uint8_t flag;
};

NiBoolData* NiBoolData_CreateObject()
{
    ScopedMemoryContext context(0x74);
    return new NiBoolData;
}
}   // namespace ns_NiBoolData_CreateObject

// @f4 0x141c33890  gamebryo/corelibs/nianimation/NiBoolData.cpp:30
namespace ns_NiBoolData_ReplaceAnim {
typedef void(*DeleteKeys)(void*);extern DeleteKeys NiAnimationKey_ms_deletes_30[];extern unsigned char NiAnimationKey_ms_keysizes_30[];struct NiBoolData{void* field00;void* field08;unsigned count,field14;void* keys;int type;unsigned char stride;void NiBoolData_ReplaceAnim(void*,unsigned,int);};void NiBoolData::NiBoolData_ReplaceAnim(void* pkKeys,unsigned uiNumKeys,int eType){if(keys)NiAnimationKey_ms_deletes_30[type](keys);if(pkKeys&&uiNumKeys){unsigned char s=NiAnimationKey_ms_keysizes_30[eType];stride=s;count=uiNumKeys;keys=pkKeys;type=eType;}else{count=0;keys=0;type=0;stride=0;}}
}   // namespace ns_NiBoolData_ReplaceAnim

// @f4 0x141c33960  gamebryo/corelibs/nianimation/NiBoolData.cpp:63
uint64_t NiAnimationKey_GuaranteeKeyAtStartAndEnd(uint32_t, uint32_t, uint64_t, uint64_t, float, float);

void NiBoolData_GuaranteeKeysAtStartAndEnd(uint64_t self, float fStartTime, float fEndTime)
{
    uint64_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    if (value1 <= 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(self + 0x20);
    outputValue1 = value2;
    NiAnimationKey_GuaranteeKeyAtStartAndEnd(NiAnimationKey::BOOLKEY, value3, reinterpret_cast<uintptr_t>(&outputValue1), self + 0x10, fStartTime, fEndTime);
    const uint64_t value6 = outputValue1;
    *reinterpret_cast<uint64_t*>(self + 0x18) = value6;
    return;
}

// @f4 0x141c339b0  gamebryo/corelibs/nianimation/NiBoolData.cpp:74
namespace ns_NiBoolData_GetSequenceData {
struct NiRefObject;
struct NiBoolData;
struct Object3;
struct Object4;
struct Object5;

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct NiBoolData
{
    uint8_t pad0[0x10];
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    int m20;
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

extern "C" void* NiObject_CreateDeepCopy(void*, void*, float, void*);
extern "C" void* NiAnimationKey_CopySequence(int, int, void*, int, float, float, void*, void*);
extern "C" void* NiBoolData_ReplaceAnim(void*, void*, int, int);

void NiBoolData::GetSequenceData(float fStartTime, float fEndTime, Object3* apArg4)
{
    NiRefObject* spDeepCopy;
    int uiNewNumKeys;
    void* pkNewKeys;
    (&spDeepCopy)[0] = 0;
    NiObject_CreateDeepCopy(this, &spDeepCopy, fEndTime, apArg4);
    Object4* value8 = (Object4*)spDeepCopy;
    if (spDeepCopy != 0)
    {
        _InterlockedIncrement((long*)&value8->m_uiRefCount);
    }
    if (m10 != 0)
    {
        int value2 = m10;
        void* value3 = m18;
        int value4 = m20;
        (&pkNewKeys)[0] = 0;
        (&uiNewNumKeys)[0] = 0;
        NiAnimationKey_CopySequence(NiAnimationKey::BOOLKEY, value4, value3, value2, fStartTime, fEndTime, &pkNewKeys, &uiNewNumKeys);
        NiBoolData_ReplaceAnim(value8, pkNewKeys, uiNewNumKeys, m20);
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
}   // namespace ns_NiBoolData_GetSequenceData

// @f4 0x141c33ae0  gamebryo/corelibs/nianimation/NiBoolData.cpp:99
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBoolData_CreateObject();

void CreateNS_NiBoolData_Create(void)
{
    NiBoolData_CreateObject();
    return;
}

// @f4 0x141c33b10  gamebryo/corelibs/nianimation/NiBoolData.inl:18
struct Base_NiObject_ctor
{
    virtual void slot0();
    virtual void slot1();
    long referenceCount;
    Base_NiObject_ctor() throw();
};
struct NiBoolData : Base_NiObject_ctor
{
    unsigned int count;
    NiBoolKey* keys;
    int type;
    unsigned char typeByte;
    NiBoolData() throw();
};
// src: RTTI vtable.
NiBoolData::NiBoolData() throw()
{
    count = 0;
    keys = 0;
    type = 0;
    typeByte = 0;
}

// @f4 0x141c33b70  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiBoolData_operator_assign(OwnedRef** destination, OwnedRef* const* source) {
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

// @f4 0x141c33bc0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiBoolKey_vector_deleting_dtor(void* apArg1, unsigned char apArg2)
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

// @f4 0x141c33c50
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBoolData_dtor(void*, int);

void* NiBoolData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiBoolData_dtor(apArg1, apArg2);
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

// @f4 0x141c33d20  gamebryo/corelibs/nianimation/NiBoolData.h:35
namespace ns_NiBoolData_GetRTTI {
extern const NiRTTI NiBoolData_ms_RTTI;

class NiBoolData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBoolData::GetRTTI() const
{
    return &NiBoolData_ms_RTTI;
}
}   // namespace ns_NiBoolData_GetRTTI

// @f4 0x141c33d30  gamebryo/corelibs/nianimation/NiBoolKey.inl:139
extern void* NiAnimationKey_ms_saves_30[];

void* NiBoolKey_GetSaveFunction(int32_t index)
{
    return NiAnimationKey_ms_saves_30[index];
}

// @f4 0x141c33d40  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_NiBoolData_Release {
// NiPointer_NiBoolData_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class NiBoolData {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiBoolData_Release(NiBoolData* a_object);
};

void Object::NiPointer_NiBoolData_Release(NiBoolData* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->DeleteThis();
    }
}
}   // namespace ns_NiPointer_NiBoolData_Release

// @f4 0x142af1570  gamebryo/corelibs/nianimation/NiBoolData.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBoolData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBoolData type by name.  src: STRING "NiBoolData"
void init_NiBoolData_ms_RTTI()
{
    NiRTTI_ctor(&NiBoolData_ms_RTTI, "NiBoolData", &NiObject_ms_RTTI);
}
