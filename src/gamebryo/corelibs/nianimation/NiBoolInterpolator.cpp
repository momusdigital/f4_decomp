// Functions of gamebryo/corelibs/nianimation/NiBoolInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <atomic>
#include <stddef.h>
#include <new>
#include "NiPointer.h"
#include "NiObject.h"
#include "shared/RefCounted.h"
#include "types/NiCloningProcess.h"
#include "types/NiBoolData.h"
#include "shared/NiBinaryStream.h"
#include "types/NiBoolKey.h"

// @f4 0x141c33e70  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:234
namespace ns_NiBoolInterpolator_CopyMembers {



class NiBoolInterpolator;

class NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiKeyBasedInterpolator*, NiCloningProcess&);

    uint8_t unknown000[0x18];
};

class NiBoolInterpolator : public NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiBoolInterpolator*, NiCloningProcess&);

    uint8_t m_bBoolValue;
    uint8_t unknown019[0x7];
    NiPointer<NiBoolData> m_spBoolData;
    uint32_t m_uiLastIdx;
};


// src: PC_PDB_2019 0x141c33e70 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void NiBoolInterpolator::CopyMembers(NiBoolInterpolator* pkDest, NiCloningProcess& kCloning)
{
    // 0x141c2c970 is NiKeyBasedInterpolator::CopyMembers (PDB 1.10.155); the shared map names this address NiKeyBasedInterpolator::LinkObject
    NiKeyBasedInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_bBoolValue = this->m_bBoolValue;
    pkDest->m_spBoolData = this->m_spBoolData;
    pkDest->m_uiLastIdx = this->m_uiLastIdx;
}
}   // namespace ns_NiBoolInterpolator_CopyMembers

// @f4 0x141c33ed0  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:250
uint64_t NiKeyBasedInterpolator_LoadBinary();
class DispatchInterface_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t NiStream_ResolveLinkID(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_64 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiBoolInterpolator_LoadBinary(uint64_t self, uint64_t kStream)
{
    NiKeyBasedInterpolator_LoadBinary();
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(kStream + 0x398);
    const uint64_t callResult491 = reinterpret_cast<DispatchInterface_31*>(value261)->Invoke(self + 0x18, 1);
    *reinterpret_cast<uint64_t*>(value261 + 0x8) = (*reinterpret_cast<const uint64_t*>(value261 + 0x8) + callResult491);
    const uint64_t callResult591 = NiStream_ResolveLinkID(kStream);
    const uint64_t value641 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    if (value641 == callResult591) {
        return callResult591;
    } else {
        if (!(callResult591 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult591)->value);
        }
        *reinterpret_cast<uint64_t*>(self + 0x20) = callResult591;
        if (value641 == 0) {
            return callResult591;
        } else {
            const uint32_t atomicValue911 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value641)->value));
            if (atomicValue911 != 0) {
                return callResult591;
            } else {
                const uint64_t value971 = *reinterpret_cast<const uint64_t*>(value641);
                const uint64_t callResult1001 = reinterpret_cast<DispatchInterface_64*>(value641)->Invoke();
                return callResult1001;
            }
        }
    }
}

// @f4 0x141c33f50  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:258
void NiKeyBasedInterpolator_LinkObject();

void NiBoolInterpolator_LinkObject(void)
{
    NiKeyBasedInterpolator_LinkObject();
    return;
}

// @f4 0x141c33f60  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:263
namespace ns_NiBoolInterpolator_RegisterStreamables {
extern "C" bool NiKeyBasedInterpolator_RegisterStreamables(void* self);

typedef void (*FUN_VTABLE_FUNC)(void*, void*);

class NiBoolData;
struct NiBoolInterpolator {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    NiBoolData* m_spBoolData;
};

extern "C" bool NiBoolInterpolator_RegisterStreamables(NiBoolInterpolator* self, void* kStream)
{
    if (!NiKeyBasedInterpolator_RegisterStreamables(self)) {
        return false;
    }
    void* obj = self->m_spBoolData;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        FUN_VTABLE_FUNC func =
            reinterpret_cast<FUN_VTABLE_FUNC>(vtable[0x1d]);
        func(obj, kStream);
    }
    return true;
}
}   // namespace ns_NiBoolInterpolator_RegisterStreamables

// @f4 0x141c33fb0  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:276
namespace ns_NiBoolInterpolator_SaveBinary {
struct NiBoolInterpolator;
struct NiStream;


struct NiStream
{
    struct Dispatch
    {
        void* streamOperations[11];
        void (*SaveLink)(NiStream*, const void*);
    };

    Dispatch* dispatch;
    uint64_t streamState[115];
    NiBinaryStream* m_pkOstr;
};

struct NiBoolInterpolator
{
    void* vtable;
    uint64_t interpolatorState[2];
    bool value;
    const NiBoolData* data;

    void SaveBinary(NiStream& stream);
};

void NiKeyBasedInterpolator_SaveBinary(NiBoolInterpolator* interpolator, NiStream* stream);

void NiBoolInterpolator::SaveBinary(NiStream& kStream)
{
    NiKeyBasedInterpolator_SaveBinary(this, &kStream);
    kStream.m_pkOstr->Write(&value, sizeof(value));
    return kStream.dispatch->SaveLink(&kStream, data);
}
}   // namespace ns_NiBoolInterpolator_SaveBinary

// @f4 0x141c34010  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:284
namespace ns_NiBoolInterpolator_IsEqual {

// src: RTTI (.?AVNiBoolInterpolator@@); fields from this function, names from the modding community (Gamebryo)
class NiBoolInterpolator {
public:
    virtual ~NiBoolInterpolator();

    void* unk08;
    void* unk10;
    bool value;          // 18
    NiBoolData* boolData;  // 20
};

bool NiKeyBasedInterpolator_IsEqual(NiBoolInterpolator* interpolator, NiBoolInterpolator* other);  // NiKeyBasedInterpolator::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiBoolInterpolator) and RTTI. Equal when the base
// is equal, the constant value matches and both hold equal key data or neither holds any.
bool IsEqual(NiBoolInterpolator* interpolator, NiBoolInterpolator* pkObject)
{
    if (!NiKeyBasedInterpolator_IsEqual(interpolator, pkObject)) {
        return false;
    }
    if (interpolator->value != pkObject->value) {
        return false;
    }
    if ((interpolator->boolData && !pkObject->boolData) || (!interpolator->boolData && pkObject->boolData)) {
        return false;
    }
    if (interpolator->boolData && !interpolator->boolData->IsEqual(pkObject->boolData)) {
        return false;
    }
    return true;
}
}   // namespace ns_NiBoolInterpolator_IsEqual

// @f4 0x141c34090  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:246
namespace ns_NiBoolInterpolator_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char NiInterpolator_INVALID_BOOL;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kBoolInterpolator = 0x74
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiKeyBasedInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiKeyBasedInterpolator();

private:
    char interpolatorState[8];
};



class NiBoolInterpolator : public NiKeyBasedInterpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBoolInterpolator();

private:
    NiBoolInterpolator()
        : m_bBoolValue(NiInterpolator_INVALID_BOOL), m_spBoolData(nullptr), m_uiLastIdx(0) {}

    unsigned char m_bBoolValue;
    NiPointer<NiBoolData> m_spBoolData;
    unsigned int m_uiLastIdx;
};

// src: PC_PDB_2019 0x141c34090
NiObject* NiBoolInterpolator::CreateObject()
{
    AutoMemContext context(kBoolInterpolator);
    return new NiBoolInterpolator;
}
}   // namespace ns_NiBoolInterpolator_CreateObject

// @f4 0x141c34160  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:25
extern uint8_t NiInterpolator_INVALID_BOOL;
extern uint8_t NiBoolInterpolator_vftable[];
void NiKeyBasedInterpolator_ctor();

uint64_t * NiBoolInterpolator_ctor_NiBoolData(uint64_t *self,int64_t pkBoolData)

{
  NiKeyBasedInterpolator_ctor();
  *self = (uint64_t)NiBoolInterpolator_vftable;
  *(uint8_t *)(self + 3) = NiInterpolator_INVALID_BOOL;
  self[4] = pkBoolData;
  if (pkBoolData != 0) {
        _InterlockedIncrement((long *)((int *)(pkBoolData + 8)));
  }
  *(uint32_t *)(self + 5) = 0;
  return self;
}

// @f4 0x141c341c0  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:30
namespace ns_NiBoolInterpolator_ctor_bool {
// The derived interpolator built here.  src: RTTI
class NiBoolData;
struct NiBoolInterpolator {
    void* vtable;        // +0x00
    char pad08[0x10];
    uint8_t value;       // +0x18
    char pad19[7];
    NiBoolData* m_spBoolData_m_pObject;       // +0x20
    uint32_t m_uiLastIdx;    // +0x28
    char pad2c[4];
};

// The interpolator's vtable.  src: RTTI
extern "C" char NiBoolInterpolator_vftable[];

extern "C" void NiKeyBasedInterpolator_ctor(NiBoolInterpolator* self);

// Constructs a boolean interpolator.  src: RTTI
NiBoolInterpolator* NiBoolInterpolator_ctor_bool(NiBoolInterpolator* self, bool bPoseValue)
{
    NiKeyBasedInterpolator_ctor(self);

    self->vtable = NiBoolInterpolator_vftable;
    self->value = bPoseValue;
    self->m_spBoolData_m_pObject = NULL;
    self->m_uiLastIdx = 0;

    return self;
}
}   // namespace ns_NiBoolInterpolator_ctor_bool

// @f4 0x141c342e0  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:34
class NiBoolInterpolator;

bool NiBoolInterpolator_IsBoolValueSupported(const NiBoolInterpolator*)
{
    return true;
}

// @f4 0x141c342f0  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:156
class DispatchInterface_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void NiBoolInterpolator_SetPoseValue(uint64_t self, uint8_t bPoseValue)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    if (value1 == 0) {
        *reinterpret_cast<uint8_t*>(self + 0x18) = static_cast<uint8_t>(static_cast<uint32_t>(bPoseValue));
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 0x20) = 0;
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value1 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        *reinterpret_cast<uint8_t*>(self + 0x18) = static_cast<uint8_t>(static_cast<uint32_t>(bPoseValue));
        return;
    }
    reinterpret_cast<DispatchInterface_2a*>(value1)->Invoke();
    *reinterpret_cast<uint8_t*>(self + 0x18) = static_cast<uint8_t>(static_cast<uint32_t>(bPoseValue));
    return;
}

// @f4 0x141c34340  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:39
class NiBoolInterpolator;

unsigned int NiBoolInterpolator_GetKeyChannelCount(const NiBoolInterpolator*)
{
    return 1u;
}

// @f4 0x141c34350  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:44
namespace ns_NiBoolInterpolator_GetKeyCount {

struct NiBoolInterpolator {
    char unk00[0x20];
    NiBoolData* m_spBoolData;  // 20
};

// src: reasoned; the data +0x10 value, or 0 without data. Name unknown.
unsigned int NiBoolInterpolator_GetKeyCount(const NiBoolInterpolator* object)
{
    NiBoolData* data = object->m_spBoolData;
    if (!data) {
        return 0;
    }
    return data->m_uiNumKeys;
}
}   // namespace ns_NiBoolInterpolator_GetKeyCount

// @f4 0x141c34370  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:54
namespace ns_NiBoolInterpolator_GetKeyType {

struct NiBoolInterpolator {
    char unk00[0x20];
    NiBoolData* m_spBoolData;  // 20
};

// src: reasoned; the data +0x20 value, or 0 without data. Name unknown.
unsigned int NiBoolInterpolator_GetKeyType(const NiBoolInterpolator* object)
{
    NiBoolData* data = object->m_spBoolData;
    if (!data) {
        return NiAnimationKey::NOINTERP;
    }
    return data->m_eType;
}
}   // namespace ns_NiBoolInterpolator_GetKeyType

// @f4 0x141c34390  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:68
class NiBoolInterpolator;

unsigned int NiBoolInterpolator_GetKeyContent(const NiBoolInterpolator*)
{
    return 5u;
}

// @f4 0x141c343a0  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:75
namespace ns_NiBoolInterpolator_GetKeyArray {

struct NiBoolInterpolator {
    char unk00[0x20];
    NiBoolData* m_spBoolData;  // 20
};

// src: reasoned; the data +0x18 pointer, or null without data. Name unknown.
void* NiBoolInterpolator_GetKeyArray(const NiBoolInterpolator* object)
{
    NiBoolData* data = object->m_spBoolData;
    if (!data) {
        return 0;
    }
    return data->m_pkKeys;
}
}   // namespace ns_NiBoolInterpolator_GetKeyArray

// @f4 0x141c343c0  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:90
namespace ns_NiBoolInterpolator_GetKeyStride {

struct NiBoolInterpolator {
    char unk00[0x20];
    NiBoolData* m_spBoolData;  // 20
};

// src: reasoned; the data +0x24 byte, or 0 without data. Name unknown.
unsigned long long NiBoolInterpolator_GetKeyStride(const NiBoolInterpolator* object)
{
    NiBoolData* data = object->m_spBoolData;
    if (!data) {
        return 0;
    }
    return data->m_ucKeySize;
}
}   // namespace ns_NiBoolInterpolator_GetKeyStride

// @f4 0x141c343e0  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:103
namespace ns_NiBoolInterpolator_GetChannelPosed {
// Posed (any channel) when there is no key data and the value differs from the invalid value.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern bool NiInterpolator_INVALID_BOOL;   // the value that marks an interpolator's bool as invalid



// src: RTTI (NiBoolInterpolator)
class NiBoolInterpolator : public NiObject
{
public:
    bool GetChannelPosed(uint16_t channel) const;

    unsigned char unknown010[0x8];
    bool value;
    unsigned char unknown019[0x7];
    NiBoolData* data;
};

bool NiBoolInterpolator::GetChannelPosed(uint16_t usChannel) const
{
    if (data != NULL)
        return false;
    if (value == NiInterpolator_INVALID_BOOL)
        return false;
    return true;
}
}   // namespace ns_NiBoolInterpolator_GetChannelPosed

// @f4 0x141c34400  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:113
namespace ns_NiBoolInterpolator_Collapse {
// src: PC_PDB_2019 0x141c34400 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, enumerators)



// src: PDB 1.10.155 (the key types with their literal values, member)
class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP = 0,
        LINKEY = 1,
        BEZKEY = 2,
        TCBKEY = 3,
        EULERKEY = 4,
        STEPKEY = 5,
        NUMKEYTYPES = 6
    };

protected:
    float m_fTime;
};

// src: PDB 1.10.155 (base, member, GetBool, GetKeyAt and its parameters); keys of one array are ucKeySize bytes apart
class NiBoolKey : public NiAnimationKey
{
public:
    const bool GetBool() const { return m_bBool; }
    NiBoolKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize)
    {
        return reinterpret_cast<NiBoolKey*>(reinterpret_cast<char*>(this) + uiIndex * ucKeySize);
    }

private:
    bool m_bBool;
};

// src: PDB 1.10.155 (base, members, GetAnim and its parameters)
class NiBoolData : public NiRefObject
{
public:
    NiBoolKey* GetAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

private:
    unsigned int m_uiNumKeys;
    NiBoolKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};

// NiInterpolator::INVALID_BOOL (src: PDB 1.10.155), a static member the shared map does not name
extern const unsigned char NiInterpolator_INVALID_BOOL;

// src: PDB 1.10.155 (members, Collapse)
class NiBoolInterpolator
{
public:
    void Collapse();

private:
    uint8_t unknown000[0x18];
    unsigned char m_bBoolValue;
    NiPointer<NiBoolData> m_spBoolData;
};

// Drops the keys when they cannot change the value: without keys the value is invalid; with one key, or linear or step
// keys that all hold the first key's value, that value is kept as the pose.
void NiBoolInterpolator::Collapse()
{
    if (m_spBoolData)
    {
        unsigned int keyCount;
        NiAnimationKey::KeyType keyType;
        unsigned char keySize;
        NiBoolKey* keys = m_spBoolData->GetAnim(keyCount, keyType, keySize);
        if (keyCount == 0)
        {
            m_spBoolData = 0;
            m_bBoolValue = NiInterpolator_INVALID_BOOL;
        }
        else
        {
            bool firstValue = keys->GetKeyAt(0, keySize)->GetBool();

            bool posed = false;
            if (keyCount == 1)
            {
                posed = true;
            }
            else if (keyType == NiAnimationKey::LINKEY || keyType == NiAnimationKey::STEPKEY)
            {
                posed = true;
                for (unsigned int index = 1; posed && index < keyCount; index++)
                {
                    if (keys->GetKeyAt(index, keySize)->GetBool() != firstValue)
                    {
                        posed = false;
                    }
                }
            }

            if (posed)
            {
                m_spBoolData = 0;
                m_bBoolValue = firstValue;
            }
        }
    }
}
}   // namespace ns_NiBoolInterpolator_Collapse

// @f4 0x141c344f0  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:163
namespace ns_NiBoolInterpolator_GuaranteeTimeRange {
void NiBoolData_GuaranteeKeysAtStartAndEnd(void* data);

class NiBoolData;
struct NiBoolInterpolator {
    char unk00[0x20];
    NiBoolData* m_spBoolData;  // 20
};

// src: reasoned; NiBoolData_GuaranteeKeysAtStartAndEnd on the data when there is some. Name unknown.
void NiBoolInterpolator_GuaranteeTimeRange(const NiBoolInterpolator* object)
{
    void* data = object->m_spBoolData;
    if (data) {
        NiBoolData_GuaranteeKeysAtStartAndEnd(data);
    }
}
}   // namespace ns_NiBoolInterpolator_GuaranteeTimeRange

// @f4 0x141c34510  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:176
namespace ns_NiBoolInterpolator_GetSequenceInterpolator {

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& ptr)
    {
        T* pObject = ptr.m_pObject;
        T* old = m_pObject;
        if (old != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    operator bool() const { return m_pObject != 0; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class NiBoolData : public NiObject {
public:
    void GetSequenceData(float aStartTime, float aEndTime, NiPointer<NiBoolData>& spnewBoolData) throw();
};

class NiInterpolator : public NiObject {
public:
    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime) throw();
    float m_fLastTime;
};

class NiBoolInterpolator : public NiInterpolator {
public:
    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime) throw();
    unsigned char m_bBoolValue;
    NiPointer<NiBoolData> m_spBoolData;
    unsigned int m_uiLastIdx;
};

// src: PC_PDB_2019 0x141c34510
NiInterpolator* NiBoolInterpolator::GetSequenceInterpolator(float aStartTime, float aEndTime) throw()
{
    NiBoolInterpolator* interp = static_cast<NiBoolInterpolator*>(NiInterpolator::GetSequenceInterpolator(aStartTime, aEndTime));
    if (m_spBoolData && interp) {
        NiPointer<NiBoolData> spnewBoolData;
        m_spBoolData->GetSequenceData(aStartTime,aEndTime,spnewBoolData);
        interp->m_spBoolData = spnewBoolData;
        interp->m_uiLastIdx = 0;
    }
    return interp;
}
}   // namespace ns_NiBoolInterpolator_GetSequenceInterpolator

// @f4 0x141c345d0  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:246
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBoolInterpolator_CreateObject();

void CreateNS_NiBoolInterpolator_Create(void)
{
    NiBoolInterpolator_CreateObject();
    return;
}

// @f4 0x141c345e0
extern "C" {
    void NiKeyBasedInterpolator_dtor(void* param);
}


struct RefCountedVTable {
    void* unk_0;
    void (*Release)(RefCounted* self);
};

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    RefCounted* refCounted;
};

void NiBoolInterpolator_dtor(TargetObject* self) {
    RefCounted* rc = self->refCounted;
    if (rc != nullptr) {
        if (_InterlockedDecrement((long*)&rc->refCount) == 0) {
            RefCountedVTable* vtable = *(RefCountedVTable**)rc;
            vtable->Release(rc);
        }
    }
    NiKeyBasedInterpolator_dtor(self);
}

// @f4 0x141c34610  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiBoolData_operator_assign_NiBoolInterpolator(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x141c34660
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void NiKeyBasedInterpolator_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiBoolInterpolator_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[4]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    NiKeyBasedInterpolator_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x141c34740  gamebryo/corelibs/nianimation/NiBoolInterpolator.h:27
namespace ns_NiBoolInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBoolInterpolator_ms_RTTI;

class NiBoolInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBoolInterpolator::GetRTTI() const
{
    return &NiBoolInterpolator_ms_RTTI;
}
}   // namespace ns_NiBoolInterpolator_GetRTTI

// @f4 0x141c34750  gamebryo/corelibs/nianimation/NiBoolInterpolator.h:73
class NiBoolInterpolator;

NiBoolInterpolator* NiBoolInterpolator_IsNiBoolInterpolator(NiBoolInterpolator* self)
{
    return self;
}

// @f4 0x141c34760  gamebryo/corelibs/nianimation/NiBoolInterpolator.inl:22
struct RefObject
{
    void* vtable;
    long refCount;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    RefObject* unk20;
};


extern "C" void NiBoolInterpolator_SetBoolData(RefObject* rcx, RefObject* rdx)
{
    RefObject* self = rcx;
    RefObject* other = rdx;

    RefObject* current_ptr = self->unk20;

    if (current_ptr == other)
    {
        return;
    }

    if (other != nullptr)
    {
        _InterlockedIncrement(&other->refCount);
    }

    self->unk20 = other;

    if (current_ptr != nullptr)
    {
        if (_InterlockedDecrement(&current_ptr->refCount) == 0)
        {
            void** vtable_ptr = (void**)current_ptr->vtable;
            void (*destructor)(void*) = (void (*)(void*))vtable_ptr[1];
            destructor(current_ptr);
        }
    }
}

// @f4 0x141c34790  gamebryo/corelibs/nianimation/NiBoolInterpolator.h:76
void NiInterpolator_Update();

void NiBoolInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}

// @f4 0x141c347a0  gamebryo/corelibs/nianimation/NiBoolInterpolator.h:79
void NiInterpolator_Update_NiColorA();

void NiBoolInterpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}

// @f4 0x141c347b0  gamebryo/corelibs/nianimation/NiBoolInterpolator.h:78
void NiInterpolator_Update_NiPoint3();

void NiBoolInterpolator_Update_NiPoint3(void)
{
    NiInterpolator_Update_NiPoint3();
    return;
}

// @f4 0x141c347c0  gamebryo/corelibs/nianimation/NiBoolInterpolator.h:80
void NiInterpolator_Update_NiQuatTransform();

void NiBoolInterpolator_Update_NiQuatTransform(void)
{
    NiInterpolator_Update_NiQuatTransform();
    return;
}

// @f4 0x141c347d0  gamebryo/corelibs/nianimation/NiBoolInterpolator.h:77
void NiInterpolator_Update_NiQuaternion();

void NiBoolInterpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x142af1590  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBoolInterpolator_ms_RTTI;
extern TypeInfo NiKeyBasedInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBoolInterpolator type by name.  src: STRING "NiBoolInterpolator"
void init_NiBoolInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBoolInterpolator_ms_RTTI, "NiBoolInterpolator", &NiKeyBasedInterpolator_ms_RTTI);
}
