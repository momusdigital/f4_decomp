// Functions of gamebryo/corelibs/nianimation/NiExtraDataController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <cstdint>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "shared/NiBinaryStream.h"
#include "NiExtraData.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "BSReadWriteLock.h"
#include "types/NiStream.h"
#include "types/NiNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/BSLines.h"
#include "types/NiCloningProcess.h"
#include "types/NiInterpolator.h"
#include "types/NiRTTI.h"
#include "types/NiTimeController.h"
#include "types/NiSwitchNode.h"
#include "types/NiTriStrips.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/bhkNPCollisionObject.h"

// @f4 0x141c54f00  gamebryo/corelibs/nianimation/NiExtraDataController.cpp:90
namespace ns_NiExtraDataController_CopyMembers {
struct NiExtraDataController;
struct Arg1;

struct Member50_Object
{
	char data[0x8];
};

struct NiExtraDataController
{
	char pad00[0x50];
	Member50_Object k50;
    void CopyMembers(Arg1* apArg1);
};


struct Arg1
{
	char pad00[0x50];
	BSFixedString k50;
};

void NiSingleInterpController_CopyMembers();
void BSFixedString_operator_assign(void*, void*);

void NiExtraDataController::CopyMembers(Arg1* pkDest)
{
	NiSingleInterpController_CopyMembers();
	BSFixedString_operator_assign(&pkDest->k50, &k50);
}
}   // namespace ns_NiExtraDataController_CopyMembers

// @f4 0x141c54f40  gamebryo/corelibs/nianimation/NiExtraDataController.cpp:121
// Links an extra-data controller after loading: its base class's links, then the name of its extra data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// src: RTTI (NiSingleInterpController)
class NiSingleInterpController
{
public:
    void LoadBinary(NiStream& stream);   // NiSingleInterpController::LinkObject, the base class's own

    unsigned char unknown000[0x50];
};

// src: RTTI (NiExtraDataController); the field as the NIF format names it (NifTools nif.xml).
class NiExtraDataController : public NiSingleInterpController
{
public:
    void LoadBinary(NiStream& stream);

    BSFixedString extraDataName;
};

void NiExtraDataController::LoadBinary(NiStream& stream)
{
    NiSingleInterpController::LoadBinary(stream);
    stream.LoadFixedString(extraDataName);
}

// @f4 0x141c54f80  gamebryo/corelibs/nianimation/NiExtraDataController.cpp:127
void NiSingleInterpController_LinkObject();

void NiExtraDataController_LinkObject(void)
{
    NiSingleInterpController_LinkObject();
    return;
}

// @f4 0x141c54f90  gamebryo/corelibs/nianimation/NiExtraDataController.cpp:142
namespace ns_NiExtraDataController_RegisterStreamables {
// Registers an extra-data controller with the stream: its base class's objects, then the name of its extra data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;



// src: RTTI (NiSingleInterpController)
class NiSingleInterpController : public NiObject
{
public:
    bool RegisterStreamables(NiStream& stream);   // NiSingleInterpController::RegisterStreamables, the base class's own
};

// src: RTTI (NiExtraDataController); the name field as the NIF format names it (NifTools nif.xml).
class NiExtraDataController : public NiSingleInterpController
{
public:
    bool RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x40];
    BSFixedString extraDataName;
};

bool NiExtraDataController::RegisterStreamables(NiStream& kStream)
{
    if (!NiSingleInterpController::RegisterStreamables(kStream))
        return false;
    kStream.RegisterFixedString(extraDataName);
    return true;
}
}   // namespace ns_NiExtraDataController_RegisterStreamables

// @f4 0x141c54fe0  gamebryo/corelibs/nianimation/NiExtraDataController.cpp:154
namespace ns_NiExtraDataController_SaveBinary {
struct NiExtraDataController;


struct NiExtraDataController
{
	char pad00[0x50];
	BSFixedString m_kExtraDataName;
};

void NiSingleInterpController_SaveBinary();
void NiStream_SaveFixedString(unsigned __int64, void*);

void NiExtraDataController_SaveBinary(NiExtraDataController* apThis, unsigned __int64 kStream)
{
	NiSingleInterpController_SaveBinary();
	NiStream_SaveFixedString(kStream, &apThis->m_kExtraDataName);
}
}   // namespace ns_NiExtraDataController_SaveBinary

// @f4 0x141c55020  gamebryo/corelibs/nianimation/NiExtraDataController.cpp:162
namespace ns_NiExtraDataController_IsEqual {

// src: RTTI (.?AVNiExtraDataController@@); fields from this function, names from the modding community (Gamebryo)
class NiTimeController;
class NiExtraDataController {
public:
    virtual ~NiExtraDataController();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext_m_pObject;
    NiInterpolator* m_spInterpolator_m_pObject;
    const char* extraDataName;  // 50 (BSFixedString)
    NiExtraData* extraData;     // 58
};

bool NiSingleInterpController_IsEqual(NiExtraDataController* controller, NiExtraDataController* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiExtraDataController) and RTTI. Equal when the
// base is equal, both or neither hold extra data (and held data is equal), and both name the same extra data.
bool IsEqual(NiExtraDataController* controller, NiExtraDataController* pkObject)
{
    if (!NiSingleInterpController_IsEqual(controller, pkObject)) {
        return false;
    }
    if ((controller->extraData && !pkObject->extraData) || (!controller->extraData && pkObject->extraData)) {
        return false;
    }
    if (controller->extraData && pkObject->extraData && !controller->extraData->IsEqual(pkObject->extraData)) {
        return false;
    }
    if (pkObject->extraDataName != controller->extraDataName) {
        return false;
    }
    return true;
}
}   // namespace ns_NiExtraDataController_IsEqual

// @f4 0x141c55110  gamebryo/corelibs/nianimation/NiExtraDataController.cpp:39
namespace ns_NiExtraDataController_SetTarget {
uint64_t NiTimeController_SetTarget(uint64_t, uint64_t);
uint64_t NiObjectNET_GetExtraData(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_73 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

struct NiExtraDataController {
    uint8_t unknown0[56];
    uint64_t m_pkTarget;
    uint8_t unknown40[24];
    uint64_t m_spExtraData;
};

uint64_t NiExtraDataController_SetTarget(NiExtraDataController* typed1, uint64_t pkTarget)
{
    const uint64_t value181 = typed1->m_spExtraData;
    if (!(value181 == 0)) {
        typed1->m_spExtraData = 0;
        const uint32_t atomicValue381 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value181)->value));
        if (!(atomicValue381 != 0)) {
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value181);
            reinterpret_cast<NiRefObject*>(value181)->DeleteThis();
        }
    }
    const uint64_t callResult561 = NiTimeController_SetTarget(reinterpret_cast<uintptr_t>(typed1), pkTarget);
    const uint64_t value611 = typed1->m_pkTarget;
    if (value611 == 0) {
        return callResult561;
    } else {
        const uint64_t callResult741 = NiObjectNET_GetExtraData(value611, reinterpret_cast<uintptr_t>(typed1) + 0x50);
        const uint64_t value791 = typed1->m_spExtraData;
        if (value791 == callResult741) {
            return callResult741;
        } else {
            if (!(callResult741 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult741)->value);
            }
            typed1->m_spExtraData = callResult741;
            if (value791 == 0) {
                return callResult741;
            } else {
                const uint32_t atomicValue1061 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value791)->value));
                if (atomicValue1061 != 0) {
                    return callResult741;
                } else {
                    const uint64_t value1121 = *reinterpret_cast<const uint64_t*>(value791);
                    const uint64_t callResult1151 = reinterpret_cast<DispatchInterface_73*>(value791)->DeleteThis();
                    return callResult1151;
                }
            }
        }
    }
}
}   // namespace ns_NiExtraDataController_SetTarget

// @f4 0x141c551a0  gamebryo/corelibs/nianimation/NiExtraDataController.cpp:98
namespace ns_NiExtraDataController_ProcessClone {
namespace BSCRC32
{
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}




class NiCloneMap
{
public:
    bool GetAt(NiObject* const& key, NiObject*& object) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        const Entry* entry = FindEntry(hash, key);
        if (!entry)
            return false;
        object = entry->value;
        return true;
    }

private:
    struct Entry
    {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    const Entry* FindEntry(unsigned int hash, NiObject* const& key) const
    {
        const Entry* found = nullptr;
        if (m_entries) {
            const Entry* entry = &m_entries[(m_capacity - 1) & static_cast<size_t>(hash)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return found;
    }

    unsigned char m_policyState[12];
    unsigned int m_capacity;
    unsigned int m_freeCount;
    unsigned int m_lastFree;
    const Entry* m_sentinel;
    void* m_allocatorState;
    Entry* m_entries;
};

class NiCloningProcess
{
public:
    NiCloneMap m_kCloneMap;
};

class NiTimeController : public NiObject
{
protected:
    unsigned short m_flags;
    float m_frequency, m_phase, m_lowKeyTime, m_highKeyTime;
    float m_startTime, m_lastTime, m_weightedLastTime, m_scaledTime;
    NiObjectNET* m_target;
    NiTimeController* m_next;
};

class NiInterpController : public NiTimeController
{
};

class NiSingleInterpController : public NiInterpController
{
public:
    virtual void ProcessClone(NiCloningProcess& cloning);

protected:
    NiInterpolator* m_interpolator;
};

struct BSStringPoolEntry;
class NiExtraDataController : public NiSingleInterpController
{
public:
    virtual void ProcessClone(NiCloningProcess& cloning);

private:
    BSStringPoolEntry* m_extraDataName;
    NiPointer<NiExtraData> m_extraData;
};

// src: PC_PDB_2019 0x141c551a0
void NiExtraDataController::ProcessClone(NiCloningProcess& kCloning)
{
    NiSingleInterpController::ProcessClone(kCloning);

    NiObject* clonedObject;
    kCloning.m_kCloneMap.GetAt(this, clonedObject);
    NiExtraDataController* clone = static_cast<NiExtraDataController*>(clonedObject);

    if (m_target && clone->m_target) {
        NiObject* clonedExtraData;
        kCloning.m_kCloneMap.GetAt(m_extraData, clonedExtraData);
        clone->m_extraData = static_cast<NiExtraData*>(clonedExtraData);
    }
}
}   // namespace ns_NiExtraDataController_ProcessClone

// @f4 0x141c552e0  gamebryo/corelibs/nianimation/NiExtraDataController.cpp:132
namespace ns_NiExtraDataController_PostLinkObject {
struct NiExtraData
{
    virtual ~NiExtraData();
    virtual void DeleteThis();

    long references;
};


struct NiTimeController
{
    void* vtable;
    long references;
    uint16_t flags;
    float frequency;
    float phase;
    float lowKeyTime;
    float highKeyTime;
    float startTime;
    float lastTime;
    float weightedLastTime;
    float scaledTime;
    bool updateScaledTime;
    NiObjectNET* target;
    NiTimeController* next;
};

struct NiFloatExtraDataController : NiTimeController
{
    NiInterpolator* interpolator;
    BSFixedString extraDataName;
    NiExtraData* extraData;

    void NiExtraDataController_PostLinkObject(NiObjectNET* object);
};

void NiObject_PostLinkObject(NiTimeController* controller, NiObjectNET* object);
NiExtraData* NiObjectNET_GetExtraData(NiObjectNET* object, const BSFixedString* name);

void NiFloatExtraDataController::NiExtraDataController_PostLinkObject(NiObjectNET* kStream)
{
    NiObject_PostLinkObject(this, kStream);
    if (target)
    {
        NiExtraData* replacement = NiObjectNET_GetExtraData(target, &extraDataName);
        NiExtraData* previous = extraData;
        if (previous != replacement)
        {
            if (replacement)
            {
                _InterlockedIncrement(&replacement->references);
            }
            extraData = replacement;
            if (previous && _InterlockedDecrement(&previous->references) == 0)
            {
                previous->DeleteThis();
            }
        }
    }
}
}   // namespace ns_NiExtraDataController_PostLinkObject

// @f4 0x141c55340  gamebryo/corelibs/nianimation/NiExtraDataController.cpp:80
namespace ns_NiExtraDataController_GetCtlrID {
struct NiExtraDataController;

struct NiExtraDataController
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void* BSFixedString_QString(void*);

void NiExtraDataController_GetCtlrID(NiExtraDataController* apArg1)
{
    BSFixedString_QString(&apArg1->m50);
}
}   // namespace ns_NiExtraDataController_GetCtlrID

// @f4 0x141c55350  gamebryo/corelibs/nianimation/NiExtraDataController.cpp:26
namespace ns_NiExtraDataController_ctor_BSFixedString {
extern const unsigned char NiExtraDataController_vftable[];

struct BSStringPoolEntry;

void NiSingleInterpController_ctor(void* p);
void BSFixedString_ctor(BSFixedString* p);
void BSFixedString_operator_assign(BSFixedString* p, const BSFixedString* src);

// NiExtraDataController  // src: PDB 1.10.155
class NiExtraData;
struct NiExtraDataController
{
    const unsigned char* vftable;    // 0x00
    char pad08[0x48];                // 0x08..0x50
    BSFixedString m_kExtraDataName;  // 0x50
    NiExtraData* m_spExtraData;             // 0x58
};

// NiExtraDataController::NiExtraDataController  // src: PDB 1.10.155
NiExtraDataController* NiExtraDataController_ctor_BSFixedString(NiExtraDataController* self, const BSFixedString* kExtraDataName)
{
    NiSingleInterpController_ctor(self);
    self->vftable = NiExtraDataController_vftable;
    BSFixedString_ctor(&self->m_kExtraDataName);
    self->m_spExtraData = nullptr;
    BSFixedString_operator_assign(&self->m_kExtraDataName, kExtraDataName);
    return self;
}
}   // namespace ns_NiExtraDataController_ctor_BSFixedString

// @f4 0x141c553b0  gamebryo/corelibs/nianimation/NiExtraDataController.cpp:31
namespace ns_NiExtraDataController_ctor {

struct NiExtraDataController
{
	void** pVtable;
	char pad08[0x48];
	BSFixedString m_kExtraDataName;
	unsigned __int64 m_spExtraData;
};
void NiSingleInterpController_ctor(NiExtraDataController* apThis);
extern void* NiExtraDataController_vftable[];
void BSFixedString_ctor(void* apThis);

NiExtraDataController* NiExtraDataController_ctor(NiExtraDataController* apThis)
{
	NiSingleInterpController_ctor(apThis);
	apThis->pVtable = NiExtraDataController_vftable;
	BSFixedString_ctor(&apThis->m_kExtraDataName);
	apThis->m_spExtraData = 0;
	return apThis;
}
}   // namespace ns_NiExtraDataController_ctor

// @f4 0x141c553f0  gamebryo/corelibs/nianimation/NiExtraDataController.cpp:56
namespace ns_NiExtraDataController_InterpTargetIsCorrectType {
namespace BSStringPool { struct Entry; }

// src: PC_PDB_2019 (layout)
class BSFixedString {
public:
    // src: BSFixedString::operator!
    bool BSFixedString_operator_not() const;
    bool operator!() const { return BSFixedString_operator_not(); }
    bool operator==(const BSFixedString& right) const { return pData == right.pData; }

    BSStringPool::Entry* pData;
};


// Holds a read-write lock for reading while in scope.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }
    BSReadWriteLock* pLock;
};


// NiObjectNET::ms_RTTI
extern const NiRTTI NiObjectNET_ms_RTTI;

class NiExtraData {
public:
    // src: NiExtraData::GetName
    const BSFixedString& GetName() const;
};

// The extra data of an object: an array and its size, guarded by a read-write lock.
class NiExtraDataContainer {
public:
    NiExtraData** ppData;
    uint8_t unk08[8];
    unsigned int uiSize;           // 10
    uint8_t pad14[4];
    BSReadWriteLock kLock;         // 18
};

// src: PC_PDB_2019 (layout, 0x28 bytes)
class NiObjectNET {
public:
    virtual ~NiObjectNET();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    unsigned int GetExtraDataSize() const
    {
        NiExtraDataContainer* container = pExtra;
        if (!container)
            return 0;
        BSAutoReadLock lock(&container->kLock);
        return container->uiSize;
    }
    NiExtraData* GetExtraDataAt(unsigned short index) const
    {
        NiExtraDataContainer* container = pExtra;
        if (container) {
            BSAutoReadLock lock(&container->kLock);
            return container->ppData[index];
        }
        return 0;
    }

    uint8_t unk08[8];
    BSFixedString m_kName;           // 10
    NiTimeController* m_spControllers;           // 18
    NiExtraDataContainer* pExtra;    // 20
};

inline bool IsKindOfNiObjectNET(const NiObjectNET* object)
{
    if (!object)
        return false;
    for (const NiRTTI* rtti = object->GetRTTI(); rtti; rtti = rtti->m_pkBaseRTTI) {
        if (rtti == &NiObjectNET_ms_RTTI)
            return true;
    }
    return false;
}

// src: PC_PDB_2019 (layout, 0x60 bytes)
class NiExtraDataController {
public:
    bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;

    uint8_t unk00[0x50];
    BSFixedString m_kExtraDataName;   // 50
    NiExtraData* m_spExtraData;              // 58
};

// The target fits when it is an NiObjectNET that carries extra data with this controller's name.
// src: PC_PDB_2019 0x141c553f0
bool NiExtraDataController::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (!IsKindOfNiObjectNET(pkTarget) || !m_kExtraDataName)
        return false;
    for (unsigned short i = 0; i < (unsigned short)pkTarget->GetExtraDataSize(); ++i) {
        if (pkTarget->GetExtraDataAt(i)->GetName() == m_kExtraDataName)
            return true;
    }
    return false;
}
}   // namespace ns_NiExtraDataController_InterpTargetIsCorrectType

// @f4 0x141c55510  gamebryo/corelibs/nimain/nismartpointer.h:155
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
RefCell42a* NiPointer_NiExtraData_operator_assign(RefCell42a* self, RefCounted42a* next)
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

// @f4 0x141c55550
namespace ns_NiExtraDataController_scalar_deleting_dtor {
struct NiExtraDataController;
struct NiExtraData;
struct NiInterpolator;

struct NiExtraDataController
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    NiInterpolator* m_spInterpolator; // +0x48
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    NiExtraData* m_spExtraData; // +0x58
};

struct NiExtraData
{
    virtual void vf0();
    virtual void* DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct NiInterpolator
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiExtraDataController_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* NiTimeController_dtor(void*);

void* NiExtraDataController_scalar_deleting_dtor(NiExtraDataController* apArg1, int apArg2)
{
    apArg1->m0 = NiExtraDataController_vftable;
    if (apArg1->m_spExtraData != 0)
    {
        NiExtraData* value = apArg1->m_spExtraData;
        long count0 = _InterlockedDecrement((long*)&apArg1->m_spExtraData->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    BSFixedString_dtor(&apArg1->m50);
    if (apArg1->m_spInterpolator != 0)
    {
        NiInterpolator* value4 = apArg1->m_spInterpolator;
        if (_InterlockedDecrement((long*)&apArg1->m_spInterpolator->m_uiRefCount) == 0)
        {
            value4->DeleteThis();
        }
    }
    NiTimeController_dtor(apArg1);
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
}   // namespace ns_NiExtraDataController_scalar_deleting_dtor

// @f4 0x141c555f0  gamebryo/corelibs/nianimation/NiExtraDataController.inl:29
namespace ns_NiExtraDataController_GetExtraDataPointerFromName {
struct NiExtraData;

void* NiObjectNET_GetExtraData(void* owner, void* key);

struct NiExtraData {
    virtual void unk00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

class NiObjectNET;
struct NiExtraDataController {
    uint8_t unk00[0x38];
    NiObjectNET* m_pkTarget;
    uint8_t unk40[0x10];
    void* m_kExtraDataName;
    NiExtraData* m_spExtraData;
    void GetExtraDataPointerFromName();
};

void NiExtraDataController::GetExtraDataPointerFromName()
{
    NiExtraData* found = (NiExtraData*)NiObjectNET_GetExtraData(m_pkTarget, &m_kExtraDataName);
    NiExtraData* previous = m_spExtraData;

    if (previous != found)
    {
        if (found != 0)
            _InterlockedIncrement(&found->m_uiRefCount);

        m_spExtraData = found;

        if (previous != 0 && _InterlockedDecrement(&previous->m_uiRefCount) == 0)
            previous->DeleteThis();
    }
}
}   // namespace ns_NiExtraDataController_GetExtraDataPointerFromName

// @f4 0x141c55640  gamebryo/corelibs/nianimation/NiExtraDataController.h:30
namespace ns_NiExtraDataController_GetRTTI {
extern const NiRTTI NiExtraDataController_ms_RTTI;

class NiExtraDataController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiExtraDataController::GetRTTI() const
{
    return &NiExtraDataController_ms_RTTI;
}
}   // namespace ns_NiExtraDataController_GetRTTI

// @f4 0x141c55650  gamebryo/corelibs/nianimation/NiExtraDataController.inl:36
namespace ns_NiExtraDataController_SetExtraDataName {
struct NiExtraDataController;

struct NiExtraDataController
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    void SetExtraDataName();
};

void BSFixedString_operator_assign(void*);

void NiExtraDataController::SetExtraDataName()
{
    BSFixedString_operator_assign(&m50);
}
}   // namespace ns_NiExtraDataController_SetExtraDataName

// @f4 0x142af22d0  gamebryo/corelibs/nianimation/NiExtraDataController.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiExtraDataController_ms_RTTI;
extern TypeInfo NiSingleInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiExtraDataController type by name.  src: STRING "NiExtraDataController"
void init_NiExtraDataController_ms_RTTI()
{
    NiRTTI_ctor(&NiExtraDataController_ms_RTTI, "NiExtraDataController", &NiSingleInterpController_ms_RTTI);
}
