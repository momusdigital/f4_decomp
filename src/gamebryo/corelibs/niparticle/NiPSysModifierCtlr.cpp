// Functions of gamebryo/corelibs/niparticle/NiPSysModifierCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <atomic>
#include <intrin.h>
#include "NiRefObject.h"
#include <stddef.h>
#include <new>
#include "shared/HashEntry.h"
#include "NiObject.h"
#include "NiPointer.h"
#include "types/NiStream.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiInterpController.h"
#include "types/NiInterpolator.h"
#include "types/NiRTTI.h"
#include "BSFixedString.h"
#include "types/NiSingleInterpController.h"

// @f4 0x141c647e0  gamebryo/corelibs/niparticle/NiPSysModifierCtlr.cpp:89
namespace ns_NiPSysModifierCtlr_CopyMembers {
struct NiPSysModifierCtlr;
struct Arg1;

struct Member50_Object
{
	char data[0x8];
};

struct NiPSysModifierCtlr
{
	char pad00[0x50];
	Member50_Object k50;
    void CopyMembers(Arg1* apArg1);
};

struct BSFixedString
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x50];
	BSFixedString k50;
};

void NiSingleInterpController_CopyMembers();
void BSFixedString_operator_assign(void*, void*);

void NiPSysModifierCtlr::CopyMembers(Arg1* pkDest)
{
	NiSingleInterpController_CopyMembers();
	BSFixedString_operator_assign(&pkDest->k50, &k50);
}
}   // namespace ns_NiPSysModifierCtlr_CopyMembers

// @f4 0x141c64820  gamebryo/corelibs/niparticle/NiPSysModifierCtlr.cpp:120
namespace ns_NiPSysModifierCtlr_LoadBinary {
// NiPSysModifierCtlr::LoadBinary (vtable slot 27): loads the base
// controller data, then the modifier name (old or new string format).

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

struct NiPSysModifierCtlr
{
	char pad00[0x50];
	BSFixedString modifierName;  // +0x50
};

void NiSingleInterpController_LoadBinary(NiPSysModifierCtlr* self, NiStream* stream);
void NiStream_LoadFixedString(NiStream* stream, BSFixedString* str);
void NiStream_LoadCStringAsFixedString(NiStream* stream, BSFixedString* str);

void NiPSysModifierCtlr_LoadBinary(NiPSysModifierCtlr* self, NiStream& kStream)
{
	NiSingleInterpController_LoadBinary(self, &kStream);
	if (kStream.fileVersion < 0x14010001)
		NiStream_LoadCStringAsFixedString(&kStream, &self->modifierName);
	else
		NiStream_LoadFixedString(&kStream, &self->modifierName);
}
}   // namespace ns_NiPSysModifierCtlr_LoadBinary

// @f4 0x141c64870  gamebryo/corelibs/niparticle/NiPSysModifierCtlr.cpp:134
void NiSingleInterpController_LinkObject();

void NiPSysModifierCtlr_LinkObject(void)
{
    NiSingleInterpController_LinkObject();
    return;
}

// @f4 0x141c64880  gamebryo/corelibs/niparticle/NiPSysModifierCtlr.cpp:149
void NiSingleInterpController_RegisterStreamables();

void NiPSysModifierCtlr_RegisterStreamables(void)
{
    NiSingleInterpController_RegisterStreamables();
    return;
}

// @f4 0x141c64890  gamebryo/corelibs/niparticle/NiPSysModifierCtlr.cpp:154
namespace ns_NiPSysModifierCtlr_SaveBinary {
struct NiPSysModifierCtlr;

struct BSFixedString
{
	char data[0x8];
};

struct NiPSysModifierCtlr
{
	char pad00[0x50];
	BSFixedString m_kModifierName;
};

void NiSingleInterpController_SaveBinary();
void NiStream_SaveFixedString(unsigned __int64, void*);

void NiPSysModifierCtlr_SaveBinary(NiPSysModifierCtlr* apThis, unsigned __int64 kStream)
{
	NiSingleInterpController_SaveBinary();
	NiStream_SaveFixedString(kStream, &apThis->m_kModifierName);
}
}   // namespace ns_NiPSysModifierCtlr_SaveBinary

// @f4 0x141c648d0  gamebryo/corelibs/niparticle/NiPSysModifierCtlr.cpp:162
namespace ns_NiPSysModifierCtlr_IsEqual {
struct NiPSysModifierCtlr
{
	char pad00[0x50];
	const char* modifierName;  // +0x50
	NiObject* interpolator;    // +0x58
};

bool NiSingleInterpController_IsEqual(NiPSysModifierCtlr* self, NiPSysModifierCtlr* other);

bool NiPSysModifierCtlr_IsEqual(NiPSysModifierCtlr* self, NiPSysModifierCtlr* pkObject)
{
	if (!NiSingleInterpController_IsEqual(self, pkObject))
		return false;
	if (self->interpolator && !pkObject->interpolator || !self->interpolator && pkObject->interpolator)
		return false;
	if (self->interpolator && pkObject->interpolator && !self->interpolator->IsEqual(pkObject->interpolator))
		return false;
	if (self->modifierName != pkObject->modifierName)
		return false;
	return true;
}
}   // namespace ns_NiPSysModifierCtlr_IsEqual

// @f4 0x141c64950  gamebryo/corelibs/niparticle/NiPSysModifierCtlr.cpp:34
namespace ns_NiPSysModifierCtlr_dtor {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t NiTimeController_dtor(uint64_t);
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

extern unsigned char NiPSysModifierCtlr_vftable[];

uint64_t NiPSysModifierCtlr_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 0x50) - 0x50) = reinterpret_cast<uintptr_t>(NiPSysModifierCtlr_vftable);
    BSFixedString_dtor((self + 0x50));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x48);
    if (value3 == 0) {
        return NiTimeController_dtor(self);
    }
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value3 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        return NiTimeController_dtor(self);
    }
    reinterpret_cast<NiRefObject*>(value3)->DeleteThis();
    return NiTimeController_dtor(self);
}
}   // namespace ns_NiPSysModifierCtlr_dtor

// @f4 0x141c649a0  gamebryo/corelibs/niparticle/NiPSysModifierCtlr.cpp:38
namespace ns_NiPSysModifierCtlr_SetTarget {
// src: PC_PDB_2019 0x141c649a0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (member); two fixed strings are equal when they hold the same pooled string
class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

private:
    const char* pData;
};


// src: PDB 1.10.155 (list item members; the list's head, GetHeadPos; the pointer list's GetNext)
template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T>
class NiTPointerList
{
public:
    void* GetHeadPos() const { return m_pkHead; }

    // the element at the position, which then moves on to the next item
    const T& GetNext(void*& position) const
    {
        const T& current = static_cast<NiTListItem<T>*>(position)->m_element;
        position = static_cast<NiTListItem<T>*>(position)->m_pkNext;
        return current;
    }

private:
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    uint8_t unknown010[0x8];
};


class NiObjectNET : public NiObject
{
};

// src: PDB 1.10.155 (member, GetName)
class NiPSysModifier : public NiObject
{
public:
    const BSFixedString& GetName() const { return m_kName; }

private:
    BSFixedString m_kName;
};

// src: PDB 1.10.155 (member, GetModifierByName and its parameter); the base classes in between are not touched
class NiParticleSystem : public NiObjectNET
{
public:
    // the first modifier with the name, or none
    NiPSysModifier* GetModifierByName(const BSFixedString& kName)
    {
        void* position = m_kModifierList.GetHeadPos();
        while (position)
        {
            NiPSysModifier* modifier = m_kModifierList.GetNext(position);
            if (modifier && modifier->GetName() == kName)
                return modifier;
        }
        return 0;
    }

private:
    uint8_t unknown010[0x160];
    NiTPointerList<NiPointer<NiPSysModifier> > m_kModifierList;
};

// src: PDB 1.10.155 (member, SetTarget and its parameter)
class NiTimeController : public NiObject
{
public:
    virtual void SetTarget(NiObjectNET* pkTarget);

protected:
    uint8_t unknown010[0x28];
    NiObjectNET* m_pkTarget;
    uint8_t unknown040[0x8];
};

class NiInterpController : public NiTimeController
{
};

class NiSingleInterpController : public NiInterpController
{
private:
    uint8_t unknown048[0x8];
};

// src: PDB 1.10.155 (members, SetTarget, GetModifierPointerFromName)
class NiPSysModifierCtlr : public NiSingleInterpController
{
public:
    virtual void SetTarget(NiObjectNET* pkTarget);

    void GetModifierPointerFromName()
    {
        m_pkModifier = static_cast<NiParticleSystem*>(m_pkTarget)->GetModifierByName(m_kModifierName);
    }

private:
    BSFixedString m_kModifierName;
    NiPSysModifier* m_pkModifier;
};

// Sets the target and, when there is one, finds the target particle system's modifier this controller drives by its
// name.
void NiPSysModifierCtlr::SetTarget(NiObjectNET* pkTarget)
{
    m_pkModifier = 0;

    NiSingleInterpController::SetTarget(pkTarget);

    if (m_pkTarget)
        GetModifierPointerFromName();
}
}   // namespace ns_NiPSysModifierCtlr_SetTarget

// @f4 0x141c64a10  gamebryo/corelibs/niparticle/NiPSysModifierCtlr.cpp:54
class NiPSysEmitterCtlr;

void NiPSysModifierCtlr_HandleReset(NiPSysEmitterCtlr*)
{
}

// @f4 0x141c64a20  gamebryo/corelibs/niparticle/NiPSysModifierCtlr.cpp:59
namespace ns_NiPSysModifierCtlr_GetCtlrID {
struct NiPSysModifierCtlr;

struct NiPSysModifierCtlr
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void* BSFixedString_QString(void*);

void NiPSysModifierCtlr_GetCtlrID(NiPSysModifierCtlr* apArg1)
{
    BSFixedString_QString(&apArg1->m50);
}
}   // namespace ns_NiPSysModifierCtlr_GetCtlrID

// @f4 0x141c64a30  gamebryo/corelibs/niparticle/NiPSysModifierCtlr.cpp:96
// The hash table the lookup walks: the bucket count, the end of every chain and
// the bucket array.  src: reasoned name
struct HashTable {
    uint32_t unknown00;     // 0x00
    uint32_t unknown04;     // 0x04
    uint32_t unknown08;     // 0x08
    uint32_t bucketCount;   // 0x0c
    uint64_t unknown10;     // 0x10
    HashEntry* chainEnd;    // 0x18
    uint64_t unknown20;     // 0x20
    HashEntry* buckets;     // 0x28
};

// The object looked up in the table; only the two pointer fields the function
// touches are modelled.  src: reasoned name
struct TableObject {
    unsigned char unknown00[0x38];  // 0x00
    TableObject* linked;            // 0x38
    unsigned char unknown40[0x18];  // 0x40
    TableObject* owner;             // 0x58
};

extern "C" void NiSingleInterpController_ProcessClone(TableObject* object, HashTable* table);
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

// Finds the entry with the key inside the bucket the hash selects.  src: reasoned name
static inline HashEntry* HashTable_Find(HashTable* table, uint64_t key, uint32_t hash)
{
    HashEntry* result = 0;
    if (table->buckets != 0) {
        HashEntry* entry = &table->buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->chainEnd);
        }
    }
    return result;
}

// Points the object's owner at the object registered for it, or at itself.
// src: RTTI (NiPSysModifierCtlr vtable slot 32), reasoned name
void NiPSysModifierCtlr_ResolveOwner(TableObject* object, HashTable* table)
{
    NiSingleInterpController_ProcessClone(object, table);

    uint32_t hash;
    uint64_t value = 0;
    BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)object, 0);

    HashEntry* entry = HashTable_Find(table, (uint64_t)object, hash);
    if (entry != 0)
        value = entry->value;

    TableObject* owner = (TableObject*)value;
    if (object->linked != 0 && owner->linked != 0) {
        uint64_t ownerKey = (uint64_t)object->owner;
        BSCRC32_GenerateCRC_uint64(&hash, ownerKey, 0);
        HashEntry* ownerEntry = HashTable_Find(table, ownerKey, hash);
        if (ownerEntry != 0)
            value = ownerEntry->value;
        owner->owner = (TableObject*)value;
    }
}

// @f4 0x141c64b40  gamebryo/corelibs/niparticle/NiPSysModifierCtlr.cpp:139
namespace ns_NiPSysModifierCtlr_PostLinkObject {
class BSFixedString
{
    const char* pData;
public:
    bool operator==(const BSFixedString& other) const {return pData==other.pData;}
};
class NiPSysModifier
{
    unsigned char objectLayout[16];
    BSFixedString m_kName;
public:
    const BSFixedString& GetName() const {return m_kName;}
};
template<class T> class ModifierPointerList
{
    struct Node {Node* next;Node* previous;T value;};
    Node* head;
public:
    typedef Node* Position;
    Position GetHeadPos() const {return head;}
    T& GetNext(Position& position) const {T& value=position->value;position=position->next;return value;}
};
class NiParticleSystem
{
    unsigned char particleLayout[368];
    ModifierPointerList<NiPSysModifier*> m_kModifiers;
public:
    NiPSysModifier* GetModifierByName(const BSFixedString& name) const
    {
        ModifierPointerList<NiPSysModifier*>::Position position=m_kModifiers.GetHeadPos();
        while(position) {
            NiPSysModifier* modifier=m_kModifiers.GetNext(position);
            if(modifier && modifier->GetName()==name) return modifier;
        }
        return 0;
    }
};
class NiSingleInterpController
{
    unsigned char beforeTarget[48];
protected:
    NiParticleSystem* m_pkTarget;
    unsigned char interpolatorLayout[16];
public:
    virtual void PostLinkObject(NiStream&);
};
class NiPSysModifierCtlr : public NiSingleInterpController
{
    BSFixedString m_kModifierName;
    NiPSysModifier* m_pkModifier;
public:
    virtual void PostLinkObject(NiStream& kStream);
};
extern void NiObject_PostLinkObject(NiPSysModifierCtlr*,NiStream&);
// src: PC_PDB_2019 0x141c64b40
void NiPSysModifierCtlr::PostLinkObject(NiStream& kStream)
{
    NiObject_PostLinkObject(this,kStream);
    if(m_pkTarget) m_pkModifier=m_pkTarget->GetModifierByName(m_kModifierName);
}
}   // namespace ns_NiPSysModifierCtlr_PostLinkObject

// @f4 0x141c64bb0  gamebryo/corelibs/niparticle/NiPSysModifierCtlr.cpp:25
namespace ns_NiPSysModifierCtlr_ctor_BSFixedString {
struct NiPSysModifierCtlr;


struct NiPSysModifierCtlr
{
	void** pVtable;
	char pad08[0x48];
	BSFixedString m_kModifierName;
	unsigned __int64 m_pkModifier;
};

extern void* NiPSysModifierCtlr_vftable[];
void NiSingleInterpController_ctor();
void BSFixedString_ctor(void*);
void BSFixedString_operator_assign(void*, unsigned __int64);

NiPSysModifierCtlr* NiPSysModifierCtlr_ctor_BSFixedString(NiPSysModifierCtlr* apThis, unsigned __int64 kModifierName)
{
	NiSingleInterpController_ctor();
	apThis->pVtable = NiPSysModifierCtlr_vftable;
	BSFixedString_ctor(&apThis->m_kModifierName);
	apThis->m_pkModifier = 0;
	BSFixedString_operator_assign(&apThis->m_kModifierName, kModifierName);
	return apThis;
}
}   // namespace ns_NiPSysModifierCtlr_ctor_BSFixedString

// @f4 0x141c64c10  gamebryo/corelibs/niparticle/NiPSysModifierCtlr.cpp:30
namespace ns_NiPSysModifierCtlr_ctor {
struct BSFixedString
{
	char data[0x8];
};

struct NiPSysModifierCtlr
{
	void** pVtable;
	char pad08[0x48];
	BSFixedString m_kModifierName;
	unsigned __int64 m_pkModifier;
};
void NiSingleInterpController_ctor(NiPSysModifierCtlr* apThis);
extern void* NiPSysModifierCtlr_vftable[];
void BSFixedString_ctor(void* apThis);

NiPSysModifierCtlr* NiPSysModifierCtlr_ctor(NiPSysModifierCtlr* apThis)
{
	NiSingleInterpController_ctor(apThis);
	apThis->pVtable = NiPSysModifierCtlr_vftable;
	BSFixedString_ctor(&apThis->m_kModifierName);
	apThis->m_pkModifier = 0;
	return apThis;
}
}   // namespace ns_NiPSysModifierCtlr_ctor

// @f4 0x141c64c50  gamebryo/corelibs/niparticle/NiPSysModifierCtlr.cpp:65
namespace ns_NiPSysModifierCtlr_InterpTargetIsCorrectType {
// NiPSysModifierCtlr::InterpTargetIsCorrectType
// src: PC_PDB_2019 0x141c64c50

struct NiRTTI;

// Q5: the Gamebryo particle classes are not in the shared headers yet.
struct BSFixedString
{
    void* pData;                    // 0x00  BSStringPool::Entry*

    bool operator==(const BSFixedString& kOther) const
    {
        return pData == kOther.pData;
    }
};

struct NiObject : NiRefObject
{
    virtual const NiRTTI* GetRTTI() const;  // vtable slot 2
};

struct NiRTTI
{
    const char* m_pcName;           // 0x00
    const NiRTTI* m_pkBaseRTTI;     // 0x08

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkTest = this;
        while (pkTest != NULL)
        {
            if (pkTest == pkRTTI)
                return true;
            pkTest = pkTest->m_pkBaseRTTI;
        }
        return false;
    }
};

struct NiObjectNET : NiObject
{
    BSFixedString m_kName;          // 0x10
    NiTimeController* m_spControllers;          // 0x18
    NiExtraDataContainer* pExtra;                   // 0x20
};

struct NiTimeController : NiObject
{
    char m_kFlagsAndTimes[0x38 - sizeof(NiObject)];
    NiObjectNET* m_pkTarget;        // 0x38
    NiTimeController* m_spNext;                 // 0x40
};



struct NiPSysModifier : NiObject
{
    BSFixedString m_kName;          // 0x10
    unsigned int m_uiOrder;         // 0x18
    NiParticleSystem* m_pkTarget;               // 0x20
    bool m_bActive;                 // 0x28
};

struct NiPointerModifier          // NiPointer<NiPSysModifier>
{
    NiPSysModifier* m_pObject;      // 0x00
};

struct NiTListItem
{
    NiTListItem* m_pkNext;          // 0x00
    NiTListItem* m_pkPrev;          // 0x08
    NiPointerModifier m_kModifier;  // 0x10
};

struct NiTPointerList
{
    NiTListItem* m_pkHead;          // 0x00
    NiTListItem* m_pkTail;          // 0x08
};

struct NiParticleSystem : NiObjectNET
{
    char m_kParticles[0x170 - sizeof(NiObjectNET)];
    NiTPointerList m_kModifierList; // 0x170
};

class NiPSysModifierCtlr : public NiSingleInterpController
{
public:
    virtual bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;

protected:
    BSFixedString m_kModifierName;  // 0x50
    NiPSysModifier* m_pkModifier;   // 0x58
};

extern "C" NiRTTI NiParticleSystem_ms_RTTI;                      // NiParticleSystem::ms_RTTI
extern "C" bool BSFixedString_operator_not(const BSFixedString*);  // BSFixedString::operator!

bool NiPSysModifierCtlr::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    NiParticleSystem* pkParticleSystem = (NiParticleSystem*)pkTarget;
    const BSFixedString& kModifierName = m_kModifierName;

    if (pkTarget == NULL)
        return false;

    const NiRTTI* pkRTTI = pkTarget->GetRTTI();
    if (pkRTTI == NULL || !pkRTTI->IsKindOf(&NiParticleSystem_ms_RTTI))
        return false;

    if (BSFixedString_operator_not(&kModifierName))
        return false;

    if (m_pkTarget == NULL)
        return false;

    NiTListItem* pkItem = pkParticleSystem->m_kModifierList.m_pkHead;
    while (pkItem != NULL)
    {
        NiPointerModifier& rspModifier = pkItem->m_kModifier;
        pkItem = pkItem->m_pkNext;
        if (rspModifier.m_pObject != NULL && rspModifier.m_pObject->m_kName == kModifierName)
            return true;
    }

    return false;
}
}   // namespace ns_NiPSysModifierCtlr_InterpTargetIsCorrectType

// @f4 0x141c64d10
namespace ns_NiPSysModifierCtlr_scalar_deleting_dtor {
struct NiPSysModifierCtlr;
struct NiInterpolator;

struct NiPSysModifierCtlr
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    NiInterpolator* m_spInterpolator; // +0x48
    unsigned char m50; // +0x50
};

struct NiInterpolator
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiPSysModifierCtlr_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*, int);
void* NiTimeController_dtor(void*);

void* NiPSysModifierCtlr_scalar_deleting_dtor(NiPSysModifierCtlr* apArg1, int apArg2)
{
    apArg1->m0 = NiPSysModifierCtlr_vftable;
    BSFixedString_dtor(&apArg1->m50, apArg2);
    if (apArg1->m_spInterpolator != 0)
    {
        NiInterpolator* value2 = apArg1->m_spInterpolator;
        if (_InterlockedDecrement((long*)&apArg1->m_spInterpolator->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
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
}   // namespace ns_NiPSysModifierCtlr_scalar_deleting_dtor

// @f4 0x141c64de0  gamebryo/corelibs/niparticle/NiPSysModifierCtlr.h:31
namespace ns_NiPSysModifierCtlr_GetRTTI {
extern const NiRTTI NiPSysModifierCtlr_ms_RTTI;

class NiPSysModifierCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysModifierCtlr::GetRTTI() const
{
    return &NiPSysModifierCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysModifierCtlr_GetRTTI

// @f4 0x141c64df0  gamebryo/corelibs/niparticle/NiPSysModifierCtlr.inl:34
namespace ns_NiPSysModifierCtlr_SetModifierName {
struct NiPSysModifierCtlr;

struct NiPSysModifierCtlr
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    void SetModifierName();
};

void BSFixedString_operator_assign(void*);

void NiPSysModifierCtlr::SetModifierName()
{
    BSFixedString_operator_assign(&m50);
}
}   // namespace ns_NiPSysModifierCtlr_SetModifierName

// @f4 0x142af2b20  gamebryo/corelibs/niparticle/NiPSysModifierCtlr.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysModifierCtlr_ms_RTTI;
extern TypeInfo NiSingleInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysModifierCtlr type by name.  src: STRING "NiPSysModifierCtlr"
void init_NiPSysModifierCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysModifierCtlr_ms_RTTI, "NiPSysModifierCtlr", &NiSingleInterpController_ms_RTTI);
}
