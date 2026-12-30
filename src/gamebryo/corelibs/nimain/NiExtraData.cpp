// Functions of gamebryo/corelibs/nimain/NiExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <atomic>
#include <windows.h>
#include "BSSpinLock.h"
#include "shared/BSFixedString_dtor_.h"
#include "shared/Member10_Object.h"
#include "shared/NiBinaryStream.h"
#include "BSReadWriteLock.h"
#include "NiExtraData.h"
#include "NiPointer.h"
#include "fields/NiExtraData.h"
#include "types/NiStream.h"
#include "types/BSFadeNode.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSGeometry.h"

// @f4 0x141b963c0  gamebryo/corelibs/nimain/NiExtraData.cpp:311
namespace ns_NiExtraData_CopyMembers {
// Inserts an entry into an intrusive container.  src: reasoned name (0x141b949a0)
extern "C" void NiObject_CopyMembers(void* key, void* value, void* container);

// Assigns one reference-counted pointer from another.  src: reasoned name
// (0x141b41ed0: compares, takes a reference, releases the old object)
extern "C" void* BSFixedString_operator_assign(void* dest, const void* source);


// An entry with a reference-counted pointer at +0x10.  src: reasoned name
struct NiExtraData
{
    uint8_t unknown000[0x10];   // 0x00
    BSFixedString m_kName;         // 0x10
    void* CopyMembers(NiExtraData* dest, void* container);
};

// Copies this entry's pointer into another entry.  src: reasoned name
void* NiExtraData::CopyMembers(NiExtraData* pDest, void* kCloning)
{
    NiObject_CopyMembers(this, pDest, kCloning);
    return BSFixedString_operator_assign(&pDest->m_kName, &m_kName);
}
}   // namespace ns_NiExtraData_CopyMembers

// @f4 0x141b96400  gamebryo/corelibs/nimain/NiExtraData.cpp:324
namespace ns_NiExtraData_LoadBinary {
class NiExtraData;

void NiObject_LoadBinary(NiExtraData* object, NiStream& stream);
void NiStream_LoadFixedString(NiStream* stream, BSFixedString* string);

// Extra data on a scene graph object: its name at 0x10.  src: modding community (F4SE NiExtraData)
class NiExtraData {
public:
    void LoadBinary(NiStream& stream);

    void* vtable;
    uint64_t refCount;
    BSFixedString name;
};

// Reads the object, then the extra data's name.  src: modding community (F4SE 0.6.23, Internal_LoadBinary)
void NiExtraData::LoadBinary(NiStream& kStream)
{
    NiObject_LoadBinary(this, kStream);
    NiStream_LoadFixedString(&kStream, &name);
}
}   // namespace ns_NiExtraData_LoadBinary

// @f4 0x141b96440  gamebryo/corelibs/nimain/NiExtraData.cpp:330
class BGSRetargetOnDeleteExtraData;

void NiExtraData_LinkObject(BGSRetargetOnDeleteExtraData*)
{
}

// @f4 0x141b96450  gamebryo/corelibs/nimain/NiExtraData.cpp:334
namespace ns_NiExtraData_RegisterStreamables {
// Registers extra data with the stream: its base object, then its name as a fixed string.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    bool NiObject_RegisterStreamables(NiStream& stream);   // NiObject::RegisterStreamables, called directly

    unsigned char unknown008[0x8];
};

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual uint8_t RegisterFixedString(const BSFixedString& string);   // CommonLibF4 declares bool; the callers test a byte
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

};

// src: RTTI (NiExtraData); name after CommonLibF4 NiExtraData.h.
class NiExtraData : public NiObject
{
public:
    bool NiExtraData_RegisterStreamables(NiStream& stream);

    BSFixedString name;
};

bool NiExtraData::NiExtraData_RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::NiObject_RegisterStreamables(kStream))
        return false;
    return kStream.RegisterFixedString(name) != 0;
}
}   // namespace ns_NiExtraData_RegisterStreamables

// @f4 0x141b964a0  gamebryo/corelibs/nimain/NiExtraData.cpp:348
namespace ns_NiExtraData_SaveBinary {
class NiExtraData;

void NiObject_SaveBinary(NiExtraData* object, NiStream& stream);
void NiStream_SaveFixedString(NiStream* stream, BSFixedString* string);

// Extra data on a scene graph object: its name at 0x10.  src: modding community (F4SE NiExtraData)
class NiExtraData {
public:
    void SaveBinary(NiStream& stream);

    void* vtable;
    uint64_t refCount;
    BSFixedString name;
};

// Writes the object, then the extra data's name.  src: modding community (F4SE 0.6.23, Internal_SaveBinary)
void NiExtraData::SaveBinary(NiStream& kStream)
{
    NiObject_SaveBinary(this, kStream);
    NiStream_SaveFixedString(&kStream, &name);
}
}   // namespace ns_NiExtraData_SaveBinary

// @f4 0x141b964e0  gamebryo/corelibs/nimain/NiExtraData.cpp:355
namespace ns_NiExtraData_IsEqual {
// Equal when the base comparison holds and the names match.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSMultiBoundNode;
class NiTriStrips;
class BSTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    bool NiObject_IsEqual(NiObject* object);   // NiObject::IsEqual, called directly

    unsigned char unknown008[0x8];
};

class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return _data == other._data; }
    bool operator!=(const BSFixedString& other) const { return _data != other._data; }

    const char* _data;
};

// src: RTTI (NiExtraData); name after CommonLibF4 NiExtraData.h.
class NiExtraData : public NiObject
{
public:
    bool NiExtraData_IsEqual(NiObject* object);

    BSFixedString name;
};

bool NiExtraData::NiExtraData_IsEqual(NiObject* pObject)
{
    if (!NiObject::NiObject_IsEqual(pObject))
        return false;
    if (name != static_cast<NiExtraData*>(pObject)->name)
        return false;
    return true;
}
}   // namespace ns_NiExtraData_IsEqual

// @f4 0x141b965e0  gamebryo/corelibs/nimain/NiExtraData.cpp:257
namespace ns_NiExtraData_ctor {
struct BSFixedString
{
	char data[0x8];
};

struct NiExtraData
{
	void** pVtable;
	char pad08[0x8];
	BSFixedString m_kName;
};
void NiObject_ctor(NiExtraData* apThis);
extern void* NiExtraData_vftable[];
void BSFixedString_ctor(void* apThis);

NiExtraData* NiExtraData_ctor(NiExtraData* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiExtraData_vftable;
	BSFixedString_ctor(&apThis->m_kName);
	return apThis;
}
}   // namespace ns_NiExtraData_ctor

// @f4 0x141b96610  gamebryo/corelibs/nimain/NiExtraData.cpp:262
namespace ns_NiExtraData_ctor_BSFixedString {
struct NiExtraData;

struct NiExtraData
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
};

extern void* NiExtraData_vftable[];
void NiObject_ctor();
void BSFixedString_ctor(void*);
void BSFixedString_operator_assign(void*, unsigned __int64);

NiExtraData* NiExtraData_ctor_BSFixedString(NiExtraData* apThis, unsigned __int64 kName)
{
	NiObject_ctor();
	apThis->pVtable = NiExtraData_vftable;
	BSFixedString_ctor(&apThis->k10);
	BSFixedString_operator_assign(&apThis->k10, kName);
	return apThis;
}
}   // namespace ns_NiExtraData_ctor_BSFixedString

// @f4 0x141b96670  gamebryo/corelibs/nimain/NiExtraData.cpp:268
namespace ns_NiExtraData_dtor {
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }

    volatile long refCount;   // 0x08
};

// src: RTTI (vtable ??_7NiExtraData@@6B@)
class NiExtraData : public NiRefObject
{
public:
    virtual ~NiExtraData() throw();

    BSFixedString_dtor_ name;   // 0x10
};

NiExtraData::~NiExtraData() throw()
{
}
}   // namespace ns_NiExtraData_dtor

// @f4 0x141b966b0  gamebryo/corelibs/nimain/NiExtraData.cpp:273
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* NiExtraData_GetName(UnkObject* self) {
    return &self->unk10;
}

// @f4 0x141b966c0  gamebryo/corelibs/nimain/NiExtraData.cpp:278
namespace ns_NiExtraData_SetName {
struct NiExtraData;

struct NiExtraData
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    void SetName();
};

void BSFixedString_operator_assign(void*);

void NiExtraData::SetName()
{
    BSFixedString_operator_assign(&m10);
}
}   // namespace ns_NiExtraData_SetName

// @f4 0x141b966d0  gamebryo/corelibs/nimain/NiExtraData.cpp:291
namespace ns_NiExtraData_IsStreamable {
namespace BSConnectPoint {
class ChildOrigin;
}

bool NiExtraData_IsStreamable(const BSConnectPoint::ChildOrigin*)
{
    return true;
}
}   // namespace ns_NiExtraData_IsStreamable

// @f4 0x141b966e0  gamebryo/corelibs/nimain/NiExtraData.cpp:286
namespace ns_NiExtraData_IsCloneable {
namespace BSConnectPoint {
class ChildOrigin;
}

bool NiExtraData_IsCloneable(const BSConnectPoint::ChildOrigin*)
{
    return true;
}
}   // namespace ns_NiExtraData_IsCloneable

// @f4 0x141b966f0  gamebryo/corelibs/nimain/NiExtraData.cpp:303
void NiExtraData_ClearName(void* rcx)
{
    *(void* *)&((fields::NiExtraData *)rcx)->m_kName_pData = nullptr;
}

// @f4 0x141b96910  gamebryo/corelibs/nimain/NiExtraData.cpp:66
class Argument;
class Element;

class ElementArray
{
public:
    void NiExtraDataContainer_ProcessClone(Argument* source);

    Element** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100(Argument* source);
};

void ElementArray::NiExtraDataContainer_ProcessClone(Argument* source)
{
    Element** begin = count == 0 ? 0 : items;
    Element** end = count == 0 ? 0 : items + count;
    for (; begin != end; ++begin)
    {
        Element* element = *begin;
        if (element != 0)
            element->unknown100(source);
    }
}

// @f4 0x141b96980  gamebryo/corelibs/nimain/NiExtraData.cpp:83
namespace ns_NiExtraDataContainer_Remove {
class BSReadWriteLock
{
public:
    void BSReadWriteLock_LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_141b96980
{
    explicit BSAutoWriteLock_141b96980(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForWrite(); }
    ~BSAutoWriteLock_141b96980() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class NiExtraDataContainer
{
public:
    bool NiExtraDataContainer_Remove(uint32_t count);
    void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_RemoveFast(uint32_t count, uint32_t flag) throw();

    char pad00[0x10];
    uint32_t ExtraA_iSize;          // 0x10
    uint32_t pad14;
    BSReadWriteLock Lock;   // 0x18
};

bool NiExtraDataContainer::NiExtraDataContainer_Remove(uint32_t auiIndex)
{
    BSAutoWriteLock_141b96980 guard(&Lock);
    bool result = auiIndex < ExtraA_iSize;
    if (result)
        BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_RemoveFast(auiIndex, 1);
    return result;
}
}   // namespace ns_NiExtraDataContainer_Remove

// @f4 0x141b96aa0  gamebryo/corelibs/nimain/NiExtraData.cpp:151
namespace ns_NiExtraDataContainer_RemoveExtra {
// src: reasoned name. Removes an item from a write-locked collection: under the lock at +0x18, finds the item
// (NiExtraDataContainer_FindIndex) and removes it at that index (BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_RemoveFast); returns whether it was there.


void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock) throw();   // BSReadWriteLock::LockWrite

// src: reasoned name (scoped write lock holding a pointer)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct LockedItem;

class LockedCollection141b96aa0
{
public:
    bool Remove(LockedItem* item);
    int NiExtraDataContainer_FindIndex(LockedItem* item) throw();                 // find, -1 when missing
    void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_RemoveFast(int index, uint32_t count) throw();       // remove count items at index

    char unk00[0x18];
    BSReadWriteLock lock;   // 18
};

bool LockedCollection141b96aa0::Remove(LockedItem* arKey)
{
    BSAutoWriteLock guard(&lock);
    int index = NiExtraDataContainer_FindIndex(arKey);
    bool found = index >= 0;
    if (found)
        BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_RemoveFast(index, 1);
    return found;
}
}   // namespace ns_NiExtraDataContainer_RemoveExtra

// @f4 0x141b96bd0  gamebryo/corelibs/nimain/NiExtraData.cpp:183
namespace ns_NiExtraDataContainer_RegisterStreamables {
class NiExtraData {
public:
    virtual void V00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void V03();
    virtual void V04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void Apply(void* message);
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void KeepForExport();
    virtual void KeepForExporterOnly();
    virtual bool IsActive();
};

struct BSReadWriteLock {
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

struct WriteLockScope {
    BSReadWriteLock* lock;

    void Unlock() {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }
};

struct MessageListenerArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct iterator {
        NiExtraData** ptr;
        iterator(NiExtraData** p) : ptr(p) {}
        NiExtraData*& operator*() const { return *ptr; }
        iterator& operator++() {
            ++ptr;
            return *this;
        }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };
    iterator begin() {
        NiExtraData** first = 0;
        if (size)
            first = static_cast<NiExtraData**>(data);
        return iterator(first);
    }
    iterator end() {
        NiExtraData** last = 0;
        if (size)
            last = static_cast<NiExtraData**>(data) + size;
        return iterator(last);
    }
};

struct NiExtraDataContainer {
    MessageListenerArray listeners;
    BSReadWriteLock Lock;

    void NiExtraDataContainer_RegisterStreamables(void* message);
};

// Passes the message to every active listener under the write lock.
void NiExtraDataContainer::NiExtraDataContainer_RegisterStreamables(void* arStream) {
    WriteLockScope scope = {&Lock};
    scope.lock->BSReadWriteLock_LockForRead();
    for (NiExtraData*& listener : listeners) {
        if (listener && listener->IsActive())
            listener->Apply(arStream);
    }
    scope.Unlock();

}
}   // namespace ns_NiExtraDataContainer_RegisterStreamables

// @f4 0x141b96e80  gamebryo/corelibs/nimain/NiExtraData.cpp:245
// Does nothing (an empty override or callback).
void NiExtraDataContainer_CheckLargeSize()
{
}

// @f4 0x141b96e90  gamebryo/corelibs/nimain/NiExtraData.cpp:321
void NiExtraData_CreateObject();

void CreateNS_NiExtraData_Create(void)
{
    NiExtraData_CreateObject();
    return;
}

// @f4 0x141b970b0
namespace ns_NiExtraData_scalar_deleting_dtor {
extern "C" void* NiExtraData_vftable;
extern "C" void* NiRefObject_vftable;
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;
extern "C" volatile long NiRefObject_ms_uiObjects;

struct NiExtraData {
    void* vtable;
    uint64_t unk08;
    void* m_kName;
};

extern "C" NiExtraData* NiExtraData_scalar_deleting_dtor(NiExtraData* self, uint32_t flags)
{
    self->vtable = &NiExtraData_vftable;
    BSFixedString_dtor(&self->m_kName);
    self->vtable = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_NiExtraData_scalar_deleting_dtor

// @f4 0x141b97130  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add {



// BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>
struct NiExtraDataNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<NiExtraData>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t NiExtraDataNiPtrArray::Add(const NiPointer<NiExtraData>& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<NiExtraData>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<NiExtraData>*>(data)[index]) NiPointer<NiExtraData>(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add

// @f4 0x141b971a0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_MoveItems {
struct NiPointerNiExtraData;  // NiPointer<NiExtraData>

// BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>
struct NiPointerNiExtraDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerNiExtraDataArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(NiPointer<NiExtraData>) */);
}
}   // namespace ns_BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_MoveItems

// @f4 0x141b971e0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_RemoveFast {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray_141b971e0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_RemoveFast(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_141b971e0::BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
	uint32_t tail = size - aiIndex - aiHowMany;
	uint32_t moveCount = tail < aiHowMany ? tail : aiHowMany;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + aiIndex;
	for (uint32_t i = 0; i < aiHowMany; ++i)
		items[i].Release();
	MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= aiHowMany;
}
}   // namespace ns_BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_RemoveFast

// @f4 0x141b97280  bscore/BSTArray.inl:451
namespace ns_BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x142aee9d0  gamebryo/corelibs/nimain/NiExtraData.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiExtraData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiExtraData type by name.  src: STRING "NiExtraData"
void init_NiExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiExtraData_ms_RTTI, "NiExtraData", &NiObject_ms_RTTI);
}
