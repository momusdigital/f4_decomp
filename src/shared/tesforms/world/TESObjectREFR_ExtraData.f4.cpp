// Functions of shared/tesforms/world/TESObjectREFR_ExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiMatrix3.h"
#include "BaseFormComponent.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include <stddef.h>
#include "Setting.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/TESMagicTargetForm.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "TESFileContainer.h"
#include "OBJ_REFR.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "Actor.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTScatterTableEntry.h"
#include "AIProcess.h"
#include "NiPoint3A.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "types/BGSLocation.h"
#include "types/BaseExtraList.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSSoundOutput.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSTransform.h"
#include "types/BGSMaterialSwap.h"
#include "types/DestructibleObjectData.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSSoundTagComponent.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSPropertySheet.h"
#include "types/BGSForcedLocRefType.h"
#include "types/BGSNativeTerminalForm.h"
#include "types/DoorTeleportData.h"
#include "types/TESFaction.h"
#include "types/REFR_LOCK.h"
#include "ENUM_FORM_ID.h"
#include "types/TESObject.h"
#include "types/TESWaterForm.h"
#include "types/TESFullName.h"
#include "types/TESModel.h"
#include "types/ExtraLock.h"
#include "types/NiCamera.h"

// @f4 0x14047bbd0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:154
namespace ns_TESObjectREFR_HasUsedMarker {

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj47bbd0 {
    uint8_t unk00[0x100];
    Inner100* inner100;
};

extern void* BaseExtraList_GetExtraData(void* sub, uint8_t key);
extern bool ExtraUsedMarkers_HasUsedMarker(void* e);

// src: PC_PDB_2019 0x14047bbd0
bool LocalFn(Obj47bbd0* self) {
    ScopedReadLock outerGuard(&self->inner100->lock20);
    Inner100* inner = self->inner100;
    void* e;
    {
        ScopedReadLock innerGuard(&inner->lock20);
        e = BaseExtraList_GetExtraData(inner->sub8, 0x12);
    }
    return e && ExtraUsedMarkers_HasUsedMarker(e);
}
}   // namespace ns_TESObjectREFR_HasUsedMarker

// @f4 0x14047bc70  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:166
namespace ns_TESObjectREFR_GetMarkerUsed {

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct SubE0 {
    uint8_t unk00[0x1a];
    uint8_t b1a;
};

struct Obj47bc70 {
    uint8_t unk00[0xe0];
    SubE0* subE0;
    uint8_t unkE8[0x18];
    Inner100* inner100;
};

extern void* BaseExtraList_GetExtraData(void* sub, uint8_t key);
extern bool ExtraUsedMarkers_GetMarkerUsed(void* e1, uint32_t val);
extern bool ExtraReservedMarkers_GetMarkerReserved(void* e2, uint32_t val);

// src: PC_PDB_2019 0x14047bc70
bool LocalFn(Obj47bc70* self, uint32_t aiMarkerIndex, uint8_t abIgnoreReservations) {
    ScopedReadLock outerGuard(&self->inner100->lock20);
    bool ok = false;
    Inner100* i1 = self->inner100;
    void* e1;
    {
        ScopedReadLock g1(&i1->lock20);
        e1 = BaseExtraList_GetExtraData(i1->sub8, 0x12);
    }
    Inner100* i2 = self->inner100;
    void* e2;
    {
        ScopedReadLock g2(&i2->lock20);
        e2 = BaseExtraList_GetExtraData(i2->sub8, 0x7e);
    }
    if (e1) {
        SubE0* sub = self->subE0;
        if (sub && (sub->b1a == 0x2a || sub->b1a == 0x37)) {
            ok = ExtraUsedMarkers_GetMarkerUsed(e1, aiMarkerIndex);
        }
    }
    if (e2 && !ok && !abIgnoreReservations) {
        ok = ExtraReservedMarkers_GetMarkerReserved(e2, aiMarkerIndex);
    }
    return ok;
}
}   // namespace ns_TESObjectREFR_GetMarkerUsed

// @f4 0x14047bd90  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:193
namespace ns_TESObjectREFR_GetMarkerUser {

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* lock;
    ScopedReadLock(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ScopedReadLock() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

struct SubE0 {
    uint8_t unk00[0x1a];
    uint8_t b1a;
};

struct Inner47bd90 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj47bd90 {
    uint8_t unk00[0xe0];
    SubE0* subE0;
    uint8_t unkE8[0x18];
    Inner47bd90* inner100;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern void* BaseExtraList_GetExtraData(void* sub, uint8_t key);
extern uint32_t* ExtraUsedMarkers_GetMarkerUser(void* e, uint32_t* tmp, uint32_t arg3);
extern uint32_t* ExtraReservedMarkers_GetMarkerReserver(void* e, uint32_t* tmp, uint32_t arg3);

// src: PC_PDB_2019 0x14047bd90
uint32_t* LocalFn(Obj47bd90* self, uint32_t* pOut, uint32_t aiMarkerIndex, uint8_t abIgnoreReservations) {
    ScopedReadLock guard(&self->inner100->lock20);
    void* e1;
    {
        Inner47bd90* in1 = self->inner100;
        *pOut = 0;
        ScopedReadLock g1(&in1->lock20);
        e1 = BaseExtraList_GetExtraData(in1->sub8, 0x12);
    }
    void* e2;
    {
        Inner47bd90* in2 = self->inner100;
        ScopedReadLock g2(&in2->lock20);
        e2 = BaseExtraList_GetExtraData(in2->sub8, 0x7e);
    }
    if (e1 && self->subE0 && (self->subE0->b1a == 0x2a || self->subE0->b1a == 0x37)) {
        uint32_t tmp;
        *pOut = *ExtraUsedMarkers_GetMarkerUser(e1, &tmp, aiMarkerIndex);
    }
    if (e2 && *pOut == BSUntypedPointerHandle_21_5_hNull && !abIgnoreReservations) {
        uint32_t tmp;
        *pOut = *ExtraReservedMarkers_GetMarkerReserver(e2, &tmp, aiMarkerIndex);
    }
    return pOut;
}
}   // namespace ns_TESObjectREFR_GetMarkerUser

// @f4 0x14047bec0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:221
namespace ns_TESObjectREFR_SetMarkerUsed {
class BSExtraData;
class Actor;


// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void* pVTable;
};

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);

    BSExtraData* pHead;
    void* pPresence;
    void* pTail;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType)
    {
        BSAutoReadLock kLock(ExtraRWLock);
        return ExtraData.GetExtraData(aucType);
    }
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void AddExtraLocked(BSExtraData* apExtra)
    {
        BSAutoWriteLock kLock(ExtraRWLock);
        ExtraData.AddExtra(apExtra);
    }
    // ExtraDataList::GetExtraData.
    BSExtraData* GetExtraData(unsigned char aucType);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

template <int I, int J> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle
{
};

// src: PC_PDB_2019 (NiPointer)
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};


template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 (ExtraUsedMarkers)
class ExtraUsedMarkers : public BSExtraData
{
public:
    ExtraUsedMarkers();
    bool GetMarkerUsed(unsigned int auiIndex) const;
    BSPointerHandle<Actor> GetMarkerUser(unsigned int auiIndex) const;
    void SetMarkerUsed(unsigned int auiIndex, Actor& arActor, bool abVal);

    char pad008[0x28];
};

// src: PC_PDB_2019 (ExtraReservedMarkers)
class ExtraReservedMarkers : public BSExtraData
{
public:
    ExtraReservedMarkers();
    BSPointerHandle<Actor> GetMarkerReserver(unsigned int auiIndex) const;
    void SetMarkerReserved(unsigned int auiIndex, Actor* apActor, bool abVal);

    char pad008[0x28];
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot028();
    virtual void Slot030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(unsigned int auiChangeFlags);

    bool SetMarkerUsed(unsigned int aiMarkerIndex, Actor& arActor, bool abVal, bool abIgnoreReservations);

    char pad008[0x18];
    void* pHandleVTable;
    unsigned int uiRefCount;
    char pad02C[0xd4];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

// The form part of an actor that precedes its handle object.
class ActorFormPart
{
public:
    virtual ~ActorFormPart();

    char pad008[0x18];
};

// src: PC_PDB_2019 (Actor)
class Actor : public ActorFormPart, public BSHandleRefObject
{
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle> class BSPointerHandleManager
{
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
            spSmartPointerOut = 0;
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

// The player.
extern Actor* TESObjectREFR_pPlayerRefr;

// Resolves an actor handle into a smart pointer.
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& aHandle)
{
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(aHandle, spActor);
    return spActor;
}

// src: PC_PDB_2019 0x14047bec0
bool TESObjectREFR::SetMarkerUsed(unsigned int aiMarkerIndex, Actor& arActor, bool abVal, bool abIgnoreReservations)
{
    BSAutoWriteLock kLock(spExtraList->ExtraRWLock);
    bool bResult = true;
    AddChange(0x80000000);
    ExtraUsedMarkers* pUsed = static_cast<ExtraUsedMarkers*>(spExtraList->GetByType(0x12));
    bool bWasUsed = pUsed && pUsed->GetMarkerUsed(aiMarkerIndex);
    if (abVal && !pUsed)
    {
        pUsed = new ExtraUsedMarkers;
        spExtraList->AddExtraLocked(pUsed);
    }
    if (pUsed)
    {
        if (!abIgnoreReservations)
        {
            ExtraReservedMarkers* pReserved = static_cast<ExtraReservedMarkers*>(spExtraList->GetByType(0x7e));
            NiPointer<Actor> spreserver = LookupActorByHandle(pReserved->GetMarkerReserver(aiMarkerIndex));
            bResult = !(spreserver && spreserver != &arActor);
        }
        if (bResult)
        {
            NiPointer<Actor> spuser = LookupActorByHandle(pUsed->GetMarkerUser(aiMarkerIndex));
            if (spuser && spuser != &arActor)
            {
                bResult = false;
            }
            else
            {
                bResult = true;
                pUsed->SetMarkerUsed(aiMarkerIndex, arActor, abVal);
            }
        }
    }
    if (bResult && &arActor != TESObjectREFR_pPlayerRefr && !abVal && bWasUsed)
    {
        ExtraReservedMarkers* pReserved = static_cast<ExtraReservedMarkers*>(spExtraList->GetExtraData(0x7e));
        if (pReserved)
            pReserved->SetMarkerReserved(aiMarkerIndex, &arActor, false);
    }
    return bResult;
}
}   // namespace ns_TESObjectREFR_SetMarkerUsed

// @f4 0x14047c180  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:284
namespace ns_TESObjectREFR_SetMarkerReserved {
class BSExtraData;


// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void* pVTable;
};

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;

    BSExtraData* pHead;
    void* pPresence;
    void* pTail;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType)
    {
        BSAutoReadLock kLock(ExtraRWLock);
        return ExtraData.GetExtraData(aucType);
    }
    BSExtraData* AddExtra(BSExtraData* apExtra);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

template <int I, int J> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle
{
};



template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 (ExtraUsedMarkers)
class ExtraUsedMarkers : public BSExtraData
{
public:
    BSPointerHandle<Actor> GetMarkerUser(unsigned int auiIndex) const;
};

// src: PC_PDB_2019 (ExtraReservedMarkers)
class ExtraReservedMarkers : public BSExtraData
{
public:
    ExtraReservedMarkers();
    BSPointerHandle<Actor> GetMarkerReserver(unsigned int auiIndex) const;
    void SetMarkerReserved(unsigned int auiIndex, Actor* apActor, bool abVal);

    char pad008[0x28];
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot028();
    virtual void Slot030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(unsigned int auiChangeFlags);

    bool SetMarkerReserved(unsigned int aiMarkerIndex, Actor* apActor, bool abVal, bool abAllowOverwriting);

    char pad008[0x18];
    void* pHandleVTable;
    unsigned int uiRefCount;
    char pad02C[0xd4];
    ExtraDataList* spExtraList;
};



// Resolves an actor handle into a smart pointer.
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& aHandle)
{
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(aHandle, spActor);
    return spActor;
}

// src: PC_PDB_2019 0x14047c180
bool TESObjectREFR::SetMarkerReserved(unsigned int aiMarkerIndex, Actor* apActor, bool abVal, bool abAllowOverwriting)
{
    bool bResult = true;
    BSAutoWriteLock kLock(spExtraList->ExtraRWLock);
    AddChange(0x80000000);
    if (apActor && abVal)
    {
        ExtraUsedMarkers* pUsed = static_cast<ExtraUsedMarkers*>(spExtraList->GetByType(0x12));
        if (pUsed)
        {
            NiPointer<Actor> spuser = LookupActorByHandle(pUsed->GetMarkerUser(aiMarkerIndex));
            bResult = !(spuser && spuser != apActor && !abAllowOverwriting);
        }
    }
    if (bResult)
    {
        ExtraReservedMarkers* pReserved = static_cast<ExtraReservedMarkers*>(spExtraList->GetByType(0x7e));
        if (abVal && !pReserved)
        {
            pReserved = new ExtraReservedMarkers;
            spExtraList->AddExtra(pReserved);
        }
        if (pReserved)
        {
            if (!abAllowOverwriting)
            {
                NiPointer<Actor> spprevUser = LookupActorByHandle(pReserved->GetMarkerReserver(aiMarkerIndex));
                bResult = !(spprevUser && spprevUser != apActor);
            }
            if (bResult)
                pReserved->SetMarkerReserved(aiMarkerIndex, apActor, abVal);
        }
    }
    return bResult;
}
}   // namespace ns_TESObjectREFR_SetMarkerReserved

// @f4 0x14047c640  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:344
namespace ns_TESObjectREFR_SetFirstFreeMarkerUsed {

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct TESObjectREFR {
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v28();
    virtual void v30();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(uint32_t flag);
    uint8_t unk08[0xf8];
    uint8_t* spExtraList;
    int32_t SetFirstFreeMarkerUsed(void* arActor, bool abIgnoreReservations);
};

extern "C" {
int32_t TESObjectREFR_GetFirstFreeMarkerIndex(TESObjectREFR* self, void* arg2, bool arg3);
void TESObjectREFR_SetMarkerUsed(TESObjectREFR* self, int32_t idx, void* arg2, bool arg4, bool arg5);
}

int32_t TESObjectREFR::SetFirstFreeMarkerUsed(void* arActor, bool abIgnoreReservations) {
    AutoWriteLock guard(reinterpret_cast<BSReadWriteLock*>(spExtraList + 0x20));
    AddChange(0x80000000u);
    int32_t idx = TESObjectREFR_GetFirstFreeMarkerIndex(this, arActor, abIgnoreReservations);
    if (idx != -1) {
        TESObjectREFR_SetMarkerUsed(this, idx, arActor, true, true);
    }
    return idx;
}
}   // namespace ns_TESObjectREFR_SetFirstFreeMarkerUsed

// @f4 0x14047c6e0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:362
namespace ns_TESObjectREFR_SetFirstFreeMarkerReserved {
class Actor;

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct TESObjectREFR {
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v28();
    virtual void v30();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(uint32_t flag);
    uint8_t unk08[0xf8];
    uint8_t* spExtraList;
    int32_t SetFirstFreeMarkerReserved(Actor* apActor, bool abIgnoreReservations);
};

extern "C" {
int32_t TESObjectREFR_GetFirstFreeMarkerIndex(TESObjectREFR* self, void* arg2, bool arg3);
void TESObjectREFR_SetMarkerReserved(TESObjectREFR* self, int32_t idx, void* arg2, bool arg4, bool arg5);
}

int32_t TESObjectREFR::SetFirstFreeMarkerReserved(Actor* apActor, bool abIgnoreReservations) {
    AutoWriteLock guard(reinterpret_cast<BSReadWriteLock*>(spExtraList + 0x20));
    AddChange(0x80000000u);
    int32_t idx = TESObjectREFR_GetFirstFreeMarkerIndex(this, apActor, abIgnoreReservations);
    if (idx != -1) {
        TESObjectREFR_SetMarkerReserved(this, idx, apActor, true, false);
    }
    return idx;
}
}   // namespace ns_TESObjectREFR_SetFirstFreeMarkerReserved

// @f4 0x14047ca00  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:709
namespace ns_TESObjectREFR_SetRadioStation {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};




enum EXTRA_DATA_TYPE : uint8_t { kExtraRadioData = 0x64 };

class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton()->Allocate(size, 0, false);
    }

    static void operator delete(void* memory) throw()
    {
        MemoryManager::GetSingleton()->Deallocate(memory, false);
    }

protected:
    explicit BSExtraData(EXTRA_DATA_TYPE extraType) : next(nullptr), flags(0), type(extraType) {}

private:
    BSExtraData* next;
    uint16_t flags;
    EXTRA_DATA_TYPE type;
};

struct RADIO_DATA {
    RADIO_DATA() : station(0.0f), radius(0.0f), staticPercentage(0.0f), flags(0) {}

    float station;
    float radius;
    float staticPercentage;
    union {
        bool useEmitterLocation;
        uint32_t flags;
    };
};

class ExtraRadioData : public BSExtraData {
public:
    ExtraRadioData() : BSExtraData(kExtraRadioData), data() {}
    virtual ~ExtraRadioData();

    RADIO_DATA data;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t type) const;
    BSExtraData* AddExtra(BSExtraData* entry);
    bool RemoveExtra(uint8_t type);

private:
    char listData[0x18];
};

class ExtraDataList {
public:
    BSExtraData* GetExtraData(uint8_t type) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(extraDataLock);
        return extraData.GetExtraData(type);
    }

    BSExtraData* AddExtra(BSExtraData* entry)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(extraDataLock);
        return extraData.AddExtra(entry);
    }

    bool RemoveExtra(uint8_t type)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(extraDataLock);
        return extraData.RemoveExtra(type);
    }

private:
    char precedingExtraData[8];
    BaseExtraList extraData;
    mutable BSReadWriteLock extraDataLock;
};

class TESObjectREFR {
public:
    void SetRadioStation(float frequency);

private:
    char precedingExtraList[0x100];
    ExtraDataList* extraList;
};

// src: PC_PDB_2019 0x14047ca00
void TESObjectREFR::SetRadioStation(float afVal)
{
    ExtraRadioData* radioData = static_cast<ExtraRadioData*>(extraList->GetExtraData(kExtraRadioData));
    if (afVal > 0.0f) {
        if (!radioData) {
            radioData = new ExtraRadioData;
            extraList->AddExtra(radioData);
        }
        radioData->data.station = afVal;
    } else if (radioData) {
        extraList->RemoveExtra(kExtraRadioData);
    }
}
}   // namespace ns_TESObjectREFR_SetRadioStation

// @f4 0x14047ce40  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:753
namespace ns_TESObjectREFR_GetRadioMinWeakSignalDistance {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Found
{
    char pad00[0x1c];
    float value;                // 0x1c
};

struct ExtraDataList
{
    char pad00[8];
    char entries[0x18];         // 0x08
    BSReadWriteLock ExtraRWLock;     // 0x20
};

extern const float real_bf800000;
Found* BaseExtraList_GetExtraData(void* entries, uint8_t kind);

struct TESObjectREFR
{
    char pad00[0x100];
    ExtraDataList* spExtraList;     // 0x100

    float TESObjectREFR_GetRadioMinWeakSignalDistance();
};

float TESObjectREFR::TESObjectREFR_GetRadioMinWeakSignalDistance()
{
    ExtraDataList* t = spExtraList;
    Found* found;
    {
        BSAutoWriteLock guard(&t->ExtraRWLock);
        found = BaseExtraList_GetExtraData(t->entries, 0x64);
    }
    if (found)
        return found->value;
    return real_bf800000;
}
}   // namespace ns_TESObjectREFR_GetRadioMinWeakSignalDistance

// @f4 0x14047d030  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:807
namespace ns_TESObjectREFR_GetTransmitterData {




class ExtraDataList {
public:
    BSExtraData* GetExtraData(unsigned char type) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(extraDataLock);
        return extraData.GetExtraData(type);
    }

private:
    char precedingExtraData[8];
    BaseExtraList extraData;
    mutable BSReadWriteLock extraDataLock;
};

extern "C" BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, unsigned char type);


class TESFileArray;



template <class T> class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}
    T* get() const { return ptr; }

private:
    T* ptr;
};

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
    Handle handle;
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result);
};

struct RADIO_DATA {
    uint32_t stationFormID;
    float radius;
    float staticPercentage;
    union {
        bool useEmitterLocation;
        uint32_t flags;
    };
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool GetTransmitterData(RADIO_DATA& data) const;

private:
    char precedingExtraList[0x100 - 0x30];
    ExtraDataList* spExtraList;
};

class ExtraRadioData : public BSExtraData {
public:
    RADIO_DATA data;
};

class ExtraRadioRepeater : public BSExtraData {
public:
    BSPointerHandle<TESObjectREFR> transmitter;
    float radius;
    float staticPercentage;
    bool useEmitterLocation;
};

enum { kExtraRadioData = 0x64, kExtraRadioRepeater = 0x82 };

// src: PC_PDB_2019 0x14047d030
bool TESObjectREFR::GetTransmitterData(RADIO_DATA& arOutData) const
{
    bool found = false;
    ExtraRadioData* radio = static_cast<ExtraRadioData*>(spExtraList->GetExtraData(kExtraRadioData));
    if (!radio) {
        ExtraRadioRepeater* repeater = static_cast<ExtraRadioRepeater*>(spExtraList->GetExtraData(kExtraRadioRepeater));
        if (repeater) {
            NiPointer<TESObjectREFR> sptransRef;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(repeater->transmitter, sptransRef);
            if (TESObjectREFR* source = sptransRef.get()) {
                ExtraRadioData* sourceRadio = static_cast<ExtraRadioData*>(ExtraDataList_GetExtraData(source->spExtraList, kExtraRadioData));
                if (sourceRadio) {
                    found = true;
                    arOutData.stationFormID = sourceRadio->data.stationFormID;
                    arOutData.radius = repeater->radius;
                    arOutData.staticPercentage = repeater->staticPercentage;
                    arOutData.useEmitterLocation = repeater->useEmitterLocation;
                }
                source->DecRefCount();
            }
        }
    } else {
        arOutData = radio->data;
        found = true;
    }
    return found;
}
}   // namespace ns_TESObjectREFR_GetTransmitterData

// @f4 0x14047d3b0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:839
namespace ns_TESObjectREFR_GetCurrentReceiverData {
class TESBoundObject;
namespace TESObjectACTIDefs {
struct RadioReceiverData {
    BGSSoundOutput* pOutputOverride;
    float fFrequency;
    float fVolume;
    bool bActive;
    bool NoStatic;
};
}
class TESFileArray;
struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};








class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    bool GetCurrentReceiverData(TESObjectACTIDefs::RadioReceiverData& arOutData) const;
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
};

class BGSTerminal;

namespace BGSMod
{
    namespace Template
    {
        class Template;

        class Items : public BaseFormComponent
        {
        public:
            BSTArray<Template*> Templates;  // +08 guess
        };
    }
}



class TESBoundObject : public TESObject
{
public:
    struct BOUND_DATA
    {
        short sMinX;  // guess
        short sMinY;  // guess
        short sMinZ;  // guess
        short sMaxX;  // guess
        short sMaxY;  // guess
        short sMaxZ;  // guess
    };

    BOUND_DATA BoundData;                       // +20
    BGSMod::Template::Items ObjectTemplate;     // +30
    BGSPreviewTransform PreviewTransform;       // +50
    BGSSoundTagComponent SoundTagComponent;     // +60
};

class TESBoundAnimObject : public TESBoundObject
{
};










class TESObjectACTI : public TESBoundAnimObject,
                      public TESFullName,
                      public BGSModelMaterialSwap,
                      public TESMagicTargetForm,
                      public BGSDestructibleObjectForm,
                      public BGSOpenCloseForm,
                      public BGSKeywordForm,
                      public BGSPropertySheet,
                      public BGSForcedLocRefType,
                      public BGSNativeTerminalForm,
                      public BGSNavmeshableObject
{
public:
    void QReceiverData(TESObjectACTIDefs::RadioReceiverData& arOutData) const;
    BGSSoundDescriptorForm* pSoundLoop;       // +128
    BGSSoundDescriptorForm* pSoundActivate;   // +130
    TESWaterForm* pWaterForm;                 // +138
    unsigned short uiFlags;                   // +140
};


class ExtraRadioReceiver : public BSExtraData {
public:
    TESObjectACTIDefs::RadioReceiverData data; // inferred
};




typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> ReadGuard;


class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BaseExtraList list;
    mutable BSReadWriteLock lock;

    BSExtraData* GetExtraData(unsigned char type) const {
        ReadGuard guard(lock);
        return list.GetExtraData(type);
    }
};

// src: PC_PDB_2019 0x14047d3b0
bool TESObjectREFR::GetCurrentReceiverData(TESObjectACTIDefs::RadioReceiverData& arOutData) const
{
    bool found = false;
    {
        ReadGuard guard(spExtraList.pPtr->lock);
        const ExtraRadioReceiver* receiver =
            static_cast<ExtraRadioReceiver*>(spExtraList.pPtr->GetExtraData(0xc0));
        if (receiver) {
            arOutData = receiver->data;
            found = true;
        }
    }
    if (!found) {
        bool hasReceiver = false;
        TESBoundObject* base = data.pObjectReference;
        if (base && base->cFormType == 0x1b) {
            const TESObjectACTI* activator = static_cast<const TESObjectACTI*>(base);
            bool isRadio = (activator->uiFlags >> 4) & 1;
            if (isRadio) {
                activator->QReceiverData(arOutData);
                hasReceiver = true;
            }
        }
        found = hasReceiver;
    }
    return found;
}
}   // namespace ns_TESObjectREFR_GetCurrentReceiverData

// @f4 0x14047df90  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1112
namespace ns_TESObjectREFR_AddAnimSound {
// The copy constructor and destructor are needed for the stored sound node name.
namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}


template <class Policy>
class BSAutoReadWriteLock
{
public:
    explicit BSAutoReadWriteLock(BSReadWriteLock& arLock) : pLock(&arLock)
    {
        Policy::Lock(arLock);
    }

    ~BSAutoReadWriteLock()
    {
        if (pLock)
            Policy::Unlock(*pLock);
    }

private:
    BSReadWriteLock* pLock;
};

struct ExtraReadLock
{
    static void Lock(BSReadWriteLock& arLock) { arLock.LockForRead(); }
    static void Unlock(BSReadWriteLock& arLock) { arLock.UnlockRead(); }
};

struct ExtraWriteLock
{
    static void Lock(BSReadWriteLock& arLock) { arLock.LockForWrite(); }
    static void Unlock(BSReadWriteLock& arLock) { arLock.UnlockWrite(); }
};

class BSExtraData
{
public:
    explicit BSExtraData(unsigned char aeType) : pNext(0), usFlags(0), eType(aeType) {}
    virtual ~BSExtraData();

private:
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char eType;
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);

private:
    char pad00[0x18];
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType)
    {
        BSAutoReadWriteLock<ExtraReadLock> lock(kLock);
        return kList.GetExtraData(aeType);
    }

    void AddExtra(BSExtraData* apExtra)
    {
        BSAutoReadWriteLock<ExtraWriteLock> lock(kLock);
        kList.AddExtra(apExtra);
    }

private:
    char pad00[8];
    BaseExtraList kList;
    BSReadWriteLock kLock;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRefCount();
    }

    static void Release(T* apObject)
    {
        if (apObject && apObject->DecRefCount() == 0)
            delete apObject;
    }

private:
    T* pObject;
};

extern "C" const unsigned int BSTScatterTableKernel_deadbeef_ExtraAnimSounds;

template <class K>
struct BSTScatterTableDefaultHashPolicy
{
    static unsigned int GetHash(unsigned int& arHash, const K& arKey)
    {
        BSCRC32::GenerateCRC(arHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return arHash;
    }
};


template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K Key;
    typedef V Value;
    typedef H HashPolicy;
    typedef BSTScatterTableEntry<K, V, S> Entry;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    struct NoOpPreviousValueFunctor {};

    template <class F>
    bool SetAt(typename Traits::Entry* apEntries, unsigned int auiHash,
        const typename Traits::Key& arKey, const typename Traits::Value& arValue, F& arPrevious);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef typename Traits::Entry Entry;

public:
    BSTScatterTableBase() : uiCapacity(0), uiFree(0), uiLastFree(0), pEntries(0)
    {
        pSentinel = reinterpret_cast<const Entry*>(&BSTScatterTableKernel_deadbeef_ExtraAnimSounds);
    }

    struct InsertData
    {
        template <class T>
        explicit InsertData(T* apValue) : spdata(apValue) {}

        unsigned int uiHash;
        typename Traits::Value spdata;
    };

    __forceinline void SetAt(const typename Traits::Key& arKey, InsertData& arData)
    {
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previous;
        const unsigned int uiHash = Traits::HashPolicy::GetHash(arData.uiHash, arKey);
        while (!BSTScatterTableKernel<Traits>::SetAt(pEntries, uiHash, arKey, arData.spdata, previous))
            Rehash();
    }

private:
    void Rehash();

    unsigned int uiAllocatorFlags;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    const Entry* pSentinel;
    void* pAllocatorData;
    Entry* pEntries;
};

class ExtraAnimSounds : public BSExtraData
{
public:
    class SoundData
    {
    public:
        SoundData(const BSFixedString& arNodeName, unsigned int aDescriptorID)
            : iRefCount(0), kNodeName(arNodeName), uiDescriptorID(aDescriptorID) {}

        void IncRefCount() { _InterlockedIncrement(&iRefCount); }
        long DecRefCount() { return _InterlockedDecrement(&iRefCount); }

        static void* operator new(size_t auiSize)
        {
            return MemoryManager::Instance().Allocate(auiSize, 0, false);
        }

        static void operator delete(void* apMemory)
        {
            MemoryManager::Instance().Deallocate(apMemory, false);
        }

    private:
        long iRefCount;
        BSFixedString kNodeName;
        unsigned int uiDescriptorID;
    };

    typedef BSTSmartPointer<SoundData> SoundPtr;
    typedef BSTScatterTableEntry<BSFixedString, SoundPtr, BSTScatterTableDefaultKVStorage> SoundEntry;
    typedef BSTScatterTableTraits<BSFixedString, SoundPtr, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<SoundEntry>, 8> SoundTraits;

    enum { TYPE = 0xcf };

    ExtraAnimSounds() : BSExtraData(TYPE) {}
    virtual ~ExtraAnimSounds();

    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }

private:
    char pad18[8];

public:
    BSTScatterTableBase<SoundTraits> kSounds;
};

class TESObjectREFR : public TESForm
{
public:
    void AddAnimSound(const BSFixedString& arSoundKey, const BSFixedString& arNodeName, unsigned int aDescriptorID);

private:
    char pad20[0xe0];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 0x14047df90
void TESObjectREFR::AddAnimSound(const BSFixedString& arSoundKey, const BSFixedString& arNodeName,
    unsigned int aDescriptorID)
{
    ExtraAnimSounds* pSounds = static_cast<ExtraAnimSounds*>(spExtraList->GetExtraData(ExtraAnimSounds::TYPE));
    if (!pSounds) {
        pSounds = new ExtraAnimSounds;
        spExtraList->AddExtra(pSounds);
        AddChange(0x80000000u);
    }

    ExtraAnimSounds::SoundData* pData = new ExtraAnimSounds::SoundData(arNodeName, aDescriptorID);
    BSTScatterTableBase<ExtraAnimSounds::SoundTraits>::InsertData data(pData);
    pSounds->kSounds.SetAt(arSoundKey, data);
    ExtraAnimSounds::SoundPtr::Release(pData);
}
}   // namespace ns_TESObjectREFR_AddAnimSound

// @f4 0x14047e290  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1138
namespace ns_TESObjectREFR_StartSavedAnimSounds {

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() {
        if (pLock)
            pLock->UnlockRead();
    }
    BSReadWriteLock* pLock;
};


class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;
    BSExtraData* pHead;  // +0x00
};

class ExtraDataList {
public:
    void* vtable;            // +0x00
    BaseExtraList extra;     // +0x08
    void* pTail;             // +0x10
    void* pFlags;            // +0x18
    BSReadWriteLock lock;    // +0x20
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

template <class K, class V>
struct BSTScatterTableEntry {
    K key;                          // +0x00
    V value;                        // +0x08
    BSTScatterTableEntry* pNext;    // +0x10
};

template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    class iterator {
    public:
        iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        Entry& operator*() const { return *pEntry; }
        Entry* operator->() const { return pEntry; }
        iterator& operator++() {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    // Slot test used when the iterator seeks its first occupied entry.
    static bool IsEmptySlot(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }

    iterator begin() const {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pEntries) {
            pEnd = pEntries + uiCapacity;
            pEntry = pEntries;
            while (IsEmptySlot(pEntry, pEnd))
                ++pEntry;
        }
        return iterator(pEntry, pEnd);
    }
    iterator end() const {
        Entry* pEnd = pEntries ? pEntries + uiCapacity : 0;
        return iterator(pEnd, pEnd);
    }

    uint64_t uiPad00;     // +0x00
    uint32_t uiPad08;     // +0x08
    uint32_t uiCapacity;  // +0x0c
    uint32_t uiFree;      // +0x10
    uint32_t uiGood;      // +0x14
    Entry* pSentinel;     // +0x18
    uint64_t uiPad20;     // +0x20
    Entry* pEntries;      // +0x28
};

class ExtraAnimSounds : public BSExtraData {
public:
    class SoundData {
    public:
        uint32_t uiRefCount;        // +0x00
        BSFixedString strSound;     // +0x08
        uint32_t uiData;            // +0x10
    };

    BSTHashMap<BSFixedString, BSTSmartPointer<SoundData> > kSounds;  // +0x18
};

class TESObjectREFR;

namespace BGSAnimSoundStateManager {
    void StartSavedSound(TESObjectREFR& arRef, const BSFixedString& arKey, const BSFixedString& arSound, unsigned int auiData);
}

class TESObjectREFR {
public:
    void StartSavedAnimSounds();

    uint8_t unk00[0x100];
    ExtraDataList* spExtraList;  // +0x100
};

// src: PC_PDB_2019 0x14047e290
void TESObjectREFR::StartSavedAnimSounds() {
    ExtraDataList* pList = spExtraList;
    ExtraAnimSounds* pSounds;
    {
        BSAutoReadLock kLock(&pList->lock);
        pSounds = static_cast<ExtraAnimSounds*>(pList->extra.GetExtraData(0xcf));
    }
    if (pSounds) {
        for (auto& rEntry : pSounds->kSounds) {
            BGSAnimSoundStateManager::StartSavedSound(*this, rEntry.key, rEntry.value->strSound, rEntry.value->uiData);
        }
    }
}
}   // namespace ns_TESObjectREFR_StartSavedAnimSounds

// @f4 0x14047f260  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3713
namespace ns_TESObjectREFR_SetRank {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};



class TESObjectREFR;


// A smart pointer looked up from a handle.  src: PC_PDB_2019 (BSPointerHandleSmartPointer)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > ObjectRefSmartPointer;

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr) throw();   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer
__declspec(noalias) void GetLinkedDoorFromTeleportData(DoorTeleportData* apTeleport, ObjectRefSmartPointer& arspdoor) throw();

extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;   // the invalid reference handle

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: its BSHandleRefObject at 0x20, spExtraList at 0x100)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    __declspec(noalias) virtual bool AddChange(int aiChangeFlags) throw();   // slot 13 (+0x68)

    void SetRank(int aiRank);
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20 - 8];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0x100 - 0x30];
    ExtraDataList* pExtraList;            // 0x100
};

// Sets the reference's ownership rank and clears the rank of the door it links to.
// src: PC_PDB_2019 0x14047f260
void TESObjectREFR::SetRank(int aiRank)
{
    pExtraList->SetRank(aiRank);
    AddChange(0x40);
    DoorTeleportData* pTeleport = pExtraList->GetTeleport();
    BSPointerHandle<TESObjectREFR> hDoor = BSUntypedPointerHandle_21_5_hNull;
    ObjectRefSmartPointer spdoor;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hDoor, spdoor);
    GetLinkedDoorFromTeleportData(pTeleport, spdoor);
    if (spdoor)
    {
        spdoor->pExtraList->SetRank(-1);
        spdoor->AddChange(0x40);
    }
}
}   // namespace ns_TESObjectREFR_SetRank

// @f4 0x14047f770  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3860
namespace ns_TESObjectREFR_IsAnOwner {
class TESBoundObject : public TESForm {};
class TESNPC : public TESBoundObject {};
class Actor;
class PlayerCharacter;
class ExtraOwnership : public BSExtraData {
public:
  TESForm *owner;
  unsigned ownerRefID;
};
class ExtraDataList {
public:
  long refCount;
  unsigned listFlags;
  BaseExtraList base;
  BSReadWriteLock lock;
  TBO_InstanceData *GetInstanceData() const;
  int GetRank() const;
};
extern BSExtraData *ExtraDataList_GetExtraData(ExtraDataList *, unsigned char);
struct ExtraReadLock {
  BSReadWriteLock *lock;
  explicit ExtraReadLock(BSReadWriteLock &l) : lock(&l) { l.LockForRead(); }
  ~ExtraReadLock() {
    if (lock)
      lock->UnlockRead();
  }
};
template <class T> class BSTSmartPointer {
public:
  T *pObject;
  T *operator->() const { return pObject; }
  operator T *() const { return pObject; }
};
class TESObjectCELL : public TESForm {
public:
  char cellState[0x28];
  BSTSmartPointer<ExtraDataList> extraList;
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(const BGSKeyword *, const void *) const;
};
struct REFR_LOCK {
  unsigned lockLevel;
  TESBoundObject *key;
  unsigned char flags;
};
class BGSInventoryList;
class TESObjectREFR : public TESForm {
public:
  char refInterfaces[0x30];
  IKeywordFormBase keywordForm;
  char actorValuesAndEvents[0x60];
  TESObjectCELL *pParentCell;
  struct {
    char transform[0x20];
    TESBoundObject *objectReference;
    char scale[8];
  } data;
  LOADED_REF_DATA* pLoadedData;
  BGSInventoryList* pInventoryList;
  ExtraDataList *spExtraList;
  unsigned short usRefScale;
  unsigned char eModelState, bPredestroyed;
  REFR_LOCK *GetLock() const;
  int GetValue() const;
  TESBoundObject *GetOriginalObjectReference() const;
  bool IsAnOwner(const Actor *, bool, bool) const;
};
extern bool AIProcess_GetCommandWorkShopState(const AIProcess *);
enum PACKAGE_OBJECT_TYPE { POT_NONE };
struct FactionDispatch {
  void *preceding[266];
  bool (*IsInFaction)(const Actor *, const TESFaction *);
};
struct ActorDispatchView {
  const FactionDispatch *methods;
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x2d0 - sizeof(TESObjectREFR)];
  unsigned flags;
  char processState[0x300 - 0x2d4];
  AIProcess *currentProcess;
  bool HasObjects(TESBoundObject *, PACKAGE_OBJECT_TYPE, int, unsigned,
                  PACKAGE_OBJECT_TYPE &) const;
  int GetFactionRank(const TESFaction *, bool) const;
  TESNPC *GetNPC() const;
  bool IsInFaction(const TESFaction *faction) const {
    return reinterpret_cast<const ActorDispatchView *>(this)
        ->methods->IsInFaction(this, faction);
  }
  bool IsPlayerTeammate() const { return ((flags >> 26) & 1) != 0; }
};
class PlayerCharacter : public Actor {
public:
  Actor *GetActorDoingPlayerCommand();
  bool IsFriendAnOwner(TESForm *, int) const;
};
class TESValueForm {
public:
  static int GetFormValue(const TESForm *, const TBO_InstanceData *);
};
extern BGSKeyword *PowerArmor_GetFurnitureKeyword();
extern PlayerCharacter *pPlayer_2;
extern Actor *TESObjectREFR_pPlayerRefr;
extern int iCrimeStealDontCareValue_uValue_str;
enum OwnerFormType {
  Faction = 14,
  Activator = 27,
  Armor = 29,
  Book = 30,
  Container = 31,
  Door = 32,
  Ingredient = 33,
  Light = 34,
  Misc = 35,
  Furniture = 42,
  Weapon = 43,
  Ammo = 44,
  Key = 47,
  Alchemy = 48,
  Note = 50,
  Terminal = 55
};
// src: PC_PDB_2019 0x14047f770
bool TESObjectREFR::IsAnOwner(const Actor *apTestOwner, bool abUseFaction,
                              bool abRequiresOwner) const {
  if (apTestOwner && apTestOwner->currentProcess &&
      AIProcess_GetCommandWorkShopState(apTestOwner->currentProcess))
    return true;
  bool result = !abRequiresOwner;
  int value = TESValueForm::GetFormValue(data.objectReference,
                                         spExtraList->GetInstanceData());
  bool freeItem = false;
  if (value != -1 && value <= iCrimeStealDontCareValue_uValue_str && apTestOwner &&
      apTestOwner == TESObjectREFR_pPlayerRefr) {
    switch (data.objectReference->cFormType) {
    case Armor:
    case Book:
    case Ingredient:
    case Light:
    case Misc:
    case Weapon:
    case Ammo:
    case Key:
    case Alchemy:
    case Note:
      result = freeItem = true;
      break;
    default:
      freeItem = false;
      break;
    }
  }
  if (data.objectReference->cFormType == Container ||
      data.objectReference->cFormType == Door) {
    REFR_LOCK *lock = GetLock();
    if (lock && (lock->flags & 1)) {
      PACKAGE_OBJECT_TYPE eUseItem = POT_NONE;
      if (lock->key && apTestOwner &&
          apTestOwner->HasObjects(lock->key, POT_NONE, 1, 0, eUseItem)) {
        result = true;
        goto done;
      }
    }
  }
  if (freeItem)
    goto done;
  ExtraOwnership *ownership;
  {
    ExtraDataList *list = spExtraList;
    ExtraReadLock guard(list->lock);
    ownership = static_cast<ExtraOwnership *>(list->base.GetExtraData(0x21));
  }
  if (!ownership && pParentCell) {
    TESBoundObject *base = data.objectReference;
    if (base && (base->cFormType == Furniture || base->cFormType == Terminal)) {
      BGSKeyword *keyword = PowerArmor_GetFurnitureKeyword();
      if (!keywordForm.HasKeyword(keyword, 0))
        goto done;
    }
    if (data.objectReference->cFormType != Activator)
      ownership = static_cast<ExtraOwnership *>(
          ExtraDataList_GetExtraData(pParentCell->extraList, 0x21));
  }
  if (ownership) {
    if (ownership->ownerRefID) {
      if (apTestOwner)
        result = ownership->ownerRefID == apTestOwner->iFormID;
    } else if (ownership->owner && apTestOwner) {
      TESForm *owner = ownership->owner;
      if (owner == apTestOwner->GetOriginalObjectReference())
        goto owned;
      TESFaction *faction =
          owner->cFormType == Faction ? static_cast<TESFaction *>(owner) : 0;
      if (abUseFaction) {
        result = faction && apTestOwner->IsInFaction(faction);
        if (result) {
          int rank = spExtraList->GetRank();
          if (apTestOwner->GetFactionRank(faction,
                                          apTestOwner == TESObjectREFR_pPlayerRefr) < rank)
            result = false;
        }
      }
      if (!result &&
          (apTestOwner == pPlayer_2->GetActorDoingPlayerCommand() ||
           apTestOwner->IsPlayerTeammate())) {
        if (owner == pPlayer_2->GetNPC())
          goto owned;
        else {
          PlayerCharacter *player = pPlayer_2;
          if (player->IsFriendAnOwner(owner, GetValue()))
            goto owned;
        }
      }
      if (!result && apTestOwner == TESObjectREFR_pPlayerRefr && faction) {
        PlayerCharacter *player = pPlayer_2;
        result = player->IsFriendAnOwner(owner, GetValue());
      }
    }
  }
  goto done;
owned:
  result = true;
done:
  return result;
}
}   // namespace ns_TESObjectREFR_IsAnOwner

// @f4 0x14047fdc0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1876
namespace ns_TESObjectREFR_RemoveLock {
// addr: 0x14047fdc0
// src: PC_PDB_2019 0x14047fdc0
// src: public symbol name, PC_PDB_2019 0x14047fdc0

// TESObjectREFR::RemoveLock, from Shared/TESForms/World/TESObjectREFR_ExtraData.cpp

struct DoorTeleportData {
    char pad00[0x08];
    uint32_t uiHandle;   // +0x08
};

struct NiPointer;

struct BSPointerHandle {
    uint32_t uiHandle;      // +0x00
    ~BSPointerHandle() throw() {}
    operator uint32_t*() const throw() { return (uint32_t*)&uiHandle; }
};

struct BSHandleRefObject {
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;   // +0x08
};


struct TESObjectREFR {
    virtual void V00() throw();
    virtual void GetFormComponentType() throw();
    virtual void InitializeDataComponent() throw();
    virtual void ClearDataComponent() throw();
    virtual void InitComponent() throw();
    virtual void V05() throw();
    virtual void V06() throw();
    virtual void InitializeData() throw();
    virtual void ClearData() throw();
    virtual void Load() throw();
    virtual void LoadPartial() throw();
    virtual void LoadEdit() throw();
    virtual void CreateDuplicateForm() throw();
    virtual void SendEvent(unsigned int uiFlags) throw();   // +0x68

    BSPointerHandle TESObjectREFR_GetHandle() throw();

    char pad08[0x18];                              // +0x08
    BSHandleRefObject handleRefObject;   // +0x20
    char pad30[0x100 - 0x30];                      // +0x30
    ExtraDataList* spExtraList;            // +0x100
    void RemoveLock();
};

struct NiPointer {
    TESObjectREFR* m_pObject;

    ~NiPointer() throw()
    {
        if (m_pObject)
        {
            BSHandleRefObject* o = &m_pObject->handleRefObject;
            if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
};

REFR_LOCK* ExtraDataList_GetLock(ExtraDataList* list) throw();
DoorTeleportData* ExtraDataList_GetTeleport(ExtraDataList* list) throw();
bool ExtraDataList_RemoveLockPtr(ExtraDataList* list) throw();
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(uint32_t* handle, NiPointer* out) throw();
void TESObjectREFR_Events_SendLockChanged(NiPointer* sp) throw();

void TESObjectREFR::RemoveLock()
{
    TESObjectREFR* refr = this;
    if (ExtraDataList_GetLock(refr->spExtraList))
    {
        ExtraDataList_RemoveLockPtr(refr->spExtraList);
        refr->SendEvent(0x1000);
        NiPointer spdoor;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2([&](const BSPointerHandle& h) -> uint32_t* {
            spdoor.m_pObject = 0;
            return h;
        }(refr->TESObjectREFR_GetHandle()), &spdoor);
        TESObjectREFR_Events_SendLockChanged(&spdoor);
    }
    DoorTeleportData* teleport = ExtraDataList_GetTeleport(refr->spExtraList);
    if (teleport)
    {
        uint32_t handle = teleport->uiHandle;
        NiPointer spdoor;
        spdoor.m_pObject = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &spdoor);
        if (spdoor.m_pObject)
        {
            ExtraDataList_RemoveLockPtr(spdoor.m_pObject->spExtraList);
            spdoor.m_pObject->SendEvent(0x1000);
            TESObjectREFR_Events_SendLockChanged(&spdoor);
        }
    }
}
}   // namespace ns_TESObjectREFR_RemoveLock

// @f4 0x140480070  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1909
namespace ns_TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};


class DoorTeleportData;








// Extra data attached to a reference.  src: PC_PDB_2019 ExtraDataList
class ExtraDataList : public BSIntrusiveRefCounted {
public:
    // src: PC_PDB_2019 0x1400436a0 (ExtraDataList::GetByType)
    BSExtraData* GetByType(unsigned char aeType)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ExtraRWLock);
        return ExtraData.GetExtraData(aeType);
    }

    // src: f4decomp_symbols.json (ExtraDataList::GetTeleport)
    DoorTeleportData* GetTeleport() const;

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};


// A BSTArray of event sinks on the heap allocator.
struct Unknown_SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};



class TESBoundObject;


struct BSActiveGraphIfInactiveEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class BGSInventoryList;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};




// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;

    // src: f4decomp_symbols.json (TESObjectREFR::GetExtraData)
    BSExtraData* GetExtraData(unsigned char aeType) const;
    const ExtraLock* GetExtraLock() const;
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& aRhs)
    {
        T* pOld = m_pObject;
        if (pOld != aRhs.m_pObject) {
            if (aRhs.m_pObject) {
                aRhs.m_pObject->IncRefCount();
            }
            m_pObject = aRhs.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};
// Where a door teleports to.  src: PC_PDB_2019 DoorTeleportData
class DoorTeleportData {
public:
    TESObjectCELL* pTransitionCell;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLinkedDoor;
    NiPoint3 position;
    NiPoint3 rotation;
    unsigned char cFlags;
};

// The lock of the reference, or of the door it teleports to when it has none of its own.
// src: PC_PDB_2019 0x140480070
const ExtraLock* TESObjectREFR::GetExtraLock() const
{
    const ExtraLock* pLock = static_cast<const ExtraLock*>(spExtraList->GetByType(0x2a));
    if (!pLock) {
        DoorTeleportData* pTeleportData = spExtraList->GetTeleport();
        if (pTeleportData) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spdoor(pTeleportData->hLinkedDoor);
            if (spdoor) {
                pLock = static_cast<const ExtraLock*>(spdoor->GetExtraData(0x2a));
            }
        }
    }
    return pLock;
}
}   // namespace ns_TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2

// @f4 0x140480b90  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2032
namespace ns_TESObjectREFR_SetSpawnContainer {
// src: PC_PDB_2019 0x140480b90 (Shared/TESForms/World/TESObjectREFR_ExtraData.cpp)
// TESObjectREFR::SetSpawnContainer: for a reference whose base object can live in a container, remembers the
// container it spawned in (or clears it when the handle does not resolve to a reference with a container).

// The invalid handle value (BSUntypedPointerHandle's null handle).
extern unsigned int BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (BSUntypedPointerHandle<IndexBits, AgeBits>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(BSUntypedPointerHandle_21_5_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRHS) : iHandle(aRHS.iHandle) {}

    unsigned int iHandle;   // 00
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual ~TESForm();

    char unk08[0x1a - 0x08];
    unsigned char formType;   // 1a
    char unk1b[0x20 - 0x1b];
};

class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (TESContainer, reduced)
class TESContainer
{
public:
    static bool ContainerCanHoldType(ENUM_FORM_ID aeType);
};


// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    NiPointer& operator=(NiPointer&& arOther)
    {
        T* p = arOther.pObject;
        arOther.pObject = 0;
        pObject = p;
        return *this;
    }
    ~NiPointer()
    {
        if (pObject)
            pObject->handleRefObject.DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class TESObjectREFR;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T, Manager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// Reasoned: keeps the reference behind a handle alive while it is used.
template <class T>
struct HandleLock
{
    HandleLock(BSPointerHandle<T>& arHandle) throw()
    {
        NiPointer<T> spLookup;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, spLookup);
        spObject = static_cast<NiPointer<T>&&>(spLookup);
    }

    NiPointer<T> spObject;
};

// src: PC_PDB_2019 (ExtraDataList, reduced)
class ExtraDataList
{
public:
    void SetSpawnContainer(BSPointerHandle<TESObjectREFR> ahCont);
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;   // 00
};

// TESObjectREFR::HasContainer (not bound yet)
class TESObjectREFR;
TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* apRef);

// src: PC_PDB_2019 (OBJ_REFR, reduced)
struct OBJ_REFR
{
    char angleAndLocation[0x20];          // 00 NiPoint3A angle, location
    TESBoundObject* objectReference;      // 20
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR : public TESForm
{
public:
    void SetSpawnContainer(BSPointerHandle<TESObjectREFR> ahCont);

    BSHandleRefObject handleRefObject;          // 20
    char unk30[0xc0 - 0x30];
    OBJ_REFR data;                              // c0
    char unkE8[0x100 - 0xe8];
    BSTSmartPointer<ExtraDataList> spExtraList; // 100
};

void TESObjectREFR::SetSpawnContainer(BSPointerHandle<TESObjectREFR> ahCont)
{
    if (TESContainer::ContainerCanHoldType(ENUM_FORM_ID(data.objectReference->formType)))
    {
        HandleLock<TESObjectREFR> cont(ahCont);
        if (cont.spObject && TESObjectREFR_HasContainer(cont.spObject))
            spExtraList->SetSpawnContainer(ahCont);
        else
            spExtraList->SetSpawnContainer(BSPointerHandle<TESObjectREFR>());
    }
}
}   // namespace ns_TESObjectREFR_SetSpawnContainer

// @f4 0x140481850  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2649
namespace ns_TESObjectREFR_InitChildActivates {
class TESFileArray;


template <class T>
class NiPointer {
public:
    explicit NiPointer(T* ownedPointer) : pointer(ownedPointer) {}
    ~NiPointer()
    {
        if (pointer) {
            pointer->DecRefCount();
        }
    }
    T* get() const { return pointer; }

private:
    T* pointer;
};

class TESObjectREFR;
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    uint32_t bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
// The handle resolver writes one owned reference into its one-pointer result.
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& result);

inline TESObjectREFR* ResolveChild(ObjectRefHandle& handle)
{
    TESObjectREFR* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, result);
    return result;
}

struct REF_ACTIVATE_DATA {
    ObjectRefHandle reference;
    float delay;
};

class ExtraDataList {
public:
    BSSimpleList<REF_ACTIVATE_DATA*>* GetActivateRefChildren();
    float GetActivateDelay(TESObjectREFR* parent);
};

class TESObjectCELL {
public:
    void AddActivatingRef(ObjectRefHandle reference);
};

class TESBoundObject;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void InitChildActivates(TESObjectREFR* activator);
    bool ActivateRef(TESObjectREFR* activator, TESBoundObject* object, int count, bool fromScript, bool, bool);
    ObjectRefHandle GetHandle();
    static bool IsAshPile(const TESForm& form);

private:
    char referenceComponents[0x88];
    TESObjectCELL* parentCell;
    char referenceData[0x40];
    ExtraDataList* extraDataList;
};

// src: PC_PDB_2019 0x140481850
void TESObjectREFR::InitChildActivates(TESObjectREFR* apActionRef)
{
    bool hasDelayedChildren = false;
    BSSimpleList<REF_ACTIVATE_DATA*>* child = extraDataList->GetActivateRefChildren();
    if (!child) {
        return;
    }
    do {
        auto* nextLink = &child->m_pkNext;
        if (!*nextLink && !child->m_item) {
            break;
        }

        REF_ACTIVATE_DATA* data = child->m_item;
        NiPointer<TESObjectREFR> reference(ResolveChild(data->reference));
        if (TESObjectREFR* target = reference.get()) {
            const float delay = target->extraDataList->GetActivateDelay(this);
            data->delay = delay;
            if (!(delay > 0.0f)) {
                target->ActivateRef(IsAshPile(*this) ? apActionRef : this, nullptr, 1, false, false, false);
            } else {
                hasDelayedChildren = true;
            }
        }
        child = *nextLink;
    } while (child);

    if (hasDelayedChildren) {
        if (TESObjectCELL* cell = parentCell) {
            cell->AddActivatingRef(GetHandle());
        }
    }
}
}   // namespace ns_TESObjectREFR_InitChildActivates

// @f4 0x140481b40  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3200
namespace ns_TESObjectREFR_SetEnableStateParent {
class TESObjectREFR;




template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    enum {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    BSUntypedPointerHandle() : m_uiHandle(0) {}

    unsigned int m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) { this->m_uiHandle = arOther.m_uiHandle; }
};



struct BSActiveGraphIfInactiveEvent;
struct BGSInventoryListEvent_Event;
struct ActorValueChangedEvent;

struct BSTSinkArray {
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10
};


class TESObjectREFR;

class ExtraDataList {
public:
    BSPointerHandle<TESObjectREFR> GetEnableStateParent() const;
    void SetEnableStateParent(BSPointerHandle<TESObjectREFR> ahParent);
    void RemoveEnableStateChild(BSPointerHandle<TESObjectREFR> ahChild);
};

class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent_Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueChangedEvent> {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    void SetEnableStateParent(BSPointerHandle<TESObjectREFR> ahParent, bool abRemoveFromOldParent);

    TESObjectCELL* pParentCell;     // 0xB8
    OBJ_REFR data;                  // 0xC0
    LOADED_REF_DATA* pLoadedData;              // 0xF0
    BGSInventoryList* pInventoryList;           // 0xF8
    ExtraDataList* spExtraList;     // 0x100
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry {
    unsigned int iBits;             // 0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;     // 0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];   // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Inline in the engine header; the game keeps one out-of-line copy of each form.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.m_uiHandle;
        if (iHandle) {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || ((unsigned int)aspObject->m_uiRefCount >> 11) != uiIndex) {
                ahHandle.m_uiHandle = 0;
                aspObject = 0;
            }
        } else {
            aspObject = 0;
        }
        return aspObject != 0;
    }

    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.m_uiHandle;
        if (iHandle) {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || ((unsigned int)aspObject->m_uiRefCount >> 11) != uiIndex)
                aspObject = 0;
        } else {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// src: PC_PDB_2019 0x140481b40
void TESObjectREFR::SetEnableStateParent(BSPointerHandle<TESObjectREFR> ahParent, bool abRemoveFromOldParent)
{
    const BSPointerHandle<TESObjectREFR> hCurParent = spExtraList->GetEnableStateParent();
    NiPointer<TESObjectREFR> spcurParent;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCurParent, spcurParent);
    if (spcurParent && abRemoveFromOldParent) {
        ExtraDataList* pOldList = spcurParent->spExtraList;
        pOldList->RemoveEnableStateChild(GetHandle());
    }

    NiPointer<TESObjectREFR> spparent;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahParent, spparent);
    spExtraList->SetEnableStateParent(ahParent);
}
}   // namespace ns_TESObjectREFR_SetEnableStateParent

// @f4 0x140482090  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3385
namespace ns_TESObjectREFR_UpdateEnableStateChildrenFlagsRecursive {
class Actor;
class MemoryManager;
class TESObjectREFR;

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;
typedef BSSimpleList<ObjectRefHandle> ObjectRefHandleList;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *apInstanceBuffer,
                          unsigned *apuiInitFence) throw();
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned auiAlignment,
                           bool abAlignmentRequired) throw();
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem,
                          bool abAlignmentRequired) throw();
extern ObjectRefHandleList *ExtraDataList_GetEnableStateChildren(ExtraDataList *self) throw();
extern bool ExtraDataList_IsEnableStateInverse(const ExtraDataList *self) throw();
extern void BSSimpleList_RemoveAll(ObjectRefHandleList *self, void *apDeallocateFn,
                          void *apArg) throw();

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* pSourceFiles;
  unsigned iFormFlags;
  unsigned iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
  char pad1b[5];
  bool IsDisabled() const { return (iFormFlags >> 11) & 1; }
  void SetDisabled(bool abDisabled) throw();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0x100 - 0x30];
  ExtraDataList *spExtraList;
  char pad108[0x110 - 0x108];
  void UpdateEnableStateChildrenFlagsRecursive();
};

class AIProcess {
public:
  char data[0xe8];
  AIProcess() throw();
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
  }
};

enum PROCESS_TYPE { PROCESS_TYPE_NONE = -1 };

class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x110];
  AIProcess *currentProcess;
  PROCESS_TYPE GetDesiredProcessLevel() const throw();
  bool ChangeProcessLevel(PROCESS_TYPE aeProcessLevel) throw();
};

static inline void DeleteNode(ObjectRefHandleList *apNode) {
  BSSimpleList_RemoveAll(apNode, 0, 0);
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apNode, false);
}

// src: PC_PDB_2019 0x140482090
void TESObjectREFR::UpdateEnableStateChildrenFlagsRecursive() {
  ObjectRefHandleList *pIter = ExtraDataList_GetEnableStateChildren(spExtraList);
  while (pIter && (pIter->m_pkNext || pIter->m_item.iBits)) {
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
        pIter->m_item, spref);
    if (spref) {
      bool bDisabled = IsDisabled();
      if (ExtraDataList_IsEnableStateInverse(spref->spExtraList))
        bDisabled = !bDisabled;
      if (spref->IsDisabled() != bDisabled) {
        spref->SetDisabled(bDisabled);
        if (!bDisabled) {
          Actor *pActor =
              spref->cFormType == 0x41 ? static_cast<Actor *>(spref.m_pObject) : 0;
          if (pActor && !pActor->currentProcess) {
            pActor->currentProcess = new AIProcess;
            pActor->ChangeProcessLevel(pActor->GetDesiredProcessLevel());
          }
        }
        spref->UpdateEnableStateChildrenFlagsRecursive();
      }
      pIter = pIter->m_pkNext;
    } else {
      ObjectRefHandleList *pNext = pIter->m_pkNext;
      if (pNext) {
        pIter->m_pkNext = pNext->m_pkNext;
        pIter->m_item = pNext->m_item;
        pNext->m_pkNext = 0;
        DeleteNode(pNext);
      } else {
        pIter->m_item.iBits = 0;
      }
    }
  }
}
}   // namespace ns_TESObjectREFR_UpdateEnableStateChildrenFlagsRecursive

// @f4 0x140482260  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3000
namespace ns_TESObjectREFR_AttachToParentRef3D {
class TESFileArray;
class TESObjectCELL;
class NiNode;
class NiRTTI;

class bhkNPCollisionObject;
class hknpBSWorld;
class BGSInventoryList;




class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    // MSVC places the later-declared overload first: const IsNode at 0x18, IsNode at 0x20.
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
public:
    void Update(NiUpdateData& arData);
};

class NiNode : public NiAVObject
{
};

class BSFadeNode : public NiNode
{
};







class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }




class LOADED_REF_DATA
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    float fUnknown18;       // meaning unknown
    float fUnknown1C;       // meaning unknown
    uint16_t usFlags;       // name is a guess
};

class TESObjectREFR;

class ExtraDataList
{
public:
    void GetAttachRef(NiPointer<TESObjectREFR>& arspAttachRef) const;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Placeholders for TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual250(), UnknownVirtual258(), UnknownVirtual260(), UnknownVirtual268(), UnknownVirtual270(), UnknownVirtual278();
    virtual void UnknownVirtual280(), UnknownVirtual288(), UnknownVirtual290(), UnknownVirtual298(), UnknownVirtual2A0(), UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(), UnknownVirtual2B8(), UnknownVirtual2C0(), UnknownVirtual2C8(), UnknownVirtual2D0(), UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(), UnknownVirtual2E8(), UnknownVirtual2F0(), UnknownVirtual2F8(), UnknownVirtual300(), UnknownVirtual308();
    virtual void UnknownVirtual310(), UnknownVirtual318(), UnknownVirtual320(), UnknownVirtual328(), UnknownVirtual330(), UnknownVirtual338();
    virtual void UnknownVirtual340(), UnknownVirtual348(), UnknownVirtual350(), UnknownVirtual358(), UnknownVirtual360(), UnknownVirtual368();
    virtual void UnknownVirtual370(), UnknownVirtual378(), UnknownVirtual380(), UnknownVirtual388(), UnknownVirtual390(), UnknownVirtual398();
    virtual void UnknownVirtual3A0(), UnknownVirtual3A8(), UnknownVirtual3B0(), UnknownVirtual3B8(), UnknownVirtual3C0(), UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(), UnknownVirtual3D8(), UnknownVirtual3E0(), UnknownVirtual3E8(), UnknownVirtual3F0(), UnknownVirtual3F8();
    virtual void UnknownVirtual400(), UnknownVirtual408(), UnknownVirtual410(), UnknownVirtual418(), UnknownVirtual420(), UnknownVirtual428();
    virtual void UnknownVirtual430(), UnknownVirtual438(), UnknownVirtual440(), UnknownVirtual448(), UnknownVirtual450();
    // MSVC places the later-declared overload first: Get3D(bool) at 0x458, Get3D() at 0x460.
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abBackground) const;

    bool IsMarker() const;
    void UnregisterFromPrecomputedVisibility() const;
    void AttachToParentRef3D();

    TESObjectCELL* pParentCell;                     // +B8
    OBJ_REFR data;                                  // +C0
    LOADED_REF_DATA* pLoadedData;                   // +F0
    BGSInventoryList* pInventoryList;               // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;     // +100
    unsigned short usRefScale;                      // +108
    unsigned char eModelState;                      // +10A
    bool bPredestroyed;                             // +10B
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestScenegraph, bool abDeep);
};

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

namespace TESObjectREFR_ExtraDataNS
{
    void AttachToParentPhysics(NiAVObject* apChild, NiAVObject* apParent);
}

void ConfigureFadeNodeRange(BSFadeNode& arNode, float afRange, bool abIsLOD);

// Same-unit helpers in an anonymous namespace (pdb names in the comments); the map does not bind them.
void CreateAttachRefController(TESObjectREFR* apAttachRef, NiNode* apAttachNode, TESObjectREFR* apParentRef);   // CreateAttachRefController
void AttachRef3DToParent3D(TESObjectREFR* apAttachRef, NiNode* apAttachNode, TESObjectREFR* apParentRef, NiAVObject* apParent3D);   // AttachRef3DToParent3D
hknpBSWorld* bhkNPCollisionObject_GetWorld(bhkNPCollisionObject* apCollisionObject);   // bhkNPCollisionObject::AccessWorld
void hknpBSWorld_markForWrite(hknpBSWorld* apWorld);   // marks the world for write
void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);   // unmarks the world for write
void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);   // unmarks the world for read

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;   // thread flag at TLS offset 0x1539: the world is already locked
extern const BSFixedString FixedStrings_strRefAttachNode;       // name of the attach node; real symbol name unknown

extern SettingT<INISettingCollection> bUseAttachRefController;
extern SettingT<INIPrefSettingCollection> uGridsToLoad;

// src: PC_PDB_2019 0x140482260
void TESObjectREFR::AttachToParentRef3D()
{
    NiPointer<TESObjectREFR> spattach;
    spExtraList.pPtr->GetAttachRef(spattach);
    if (spattach && spattach->Get3D() && Get3D())
    {
        NiAVObject* pAttachObject = BSUtilities::GetObjectByName(spattach->Get3D(), FixedStrings_strRefAttachNode, true, true);
        NiNode* pAttachNode = pAttachObject ? pAttachObject->IsNode() : 0;

        if (bUseAttachRefController.uValue.b)
        {
            CreateAttachRefController(spattach, pAttachNode, this);
            bool bHasPhysics = pLoadedData ? (pLoadedData->usFlags & 1) != 0 : false;   // flag meaning is a guess
            if (bHasPhysics)
            {
                bhkNPCollisionObject* pCollisionObject = bhkUtilFunctions::FindFirstCollisionObject(Get3D());
                hknpBSWorld* pWorld = pCollisionObject ? bhkNPCollisionObject_GetWorld(pCollisionObject) : 0;
                int eMode = 1;
                if (!bhkAutoWorldMark_UseEmptyMarks)
                {
                    if (pWorld)
                        hknpBSWorld_markForWrite(pWorld);
                }
                else
                {
                    pWorld = 0;
                    eMode = 2;
                }

                TESObjectREFR_ExtraDataNS::AttachToParentPhysics(spattach->Get3D(), Get3D());

                if (pWorld)
                {
                    if (eMode == 0)
                        hknpBSWorld_unmarkForRead(pWorld);
                    else
                        hknpBSWorld_unmarkForWrite(pWorld);
                }
            }
        }
        else
        {
            AttachRef3DToParent3D(spattach, pAttachNode, this, Get3D());
            NiAVObject* pAttach3D = spattach->Get3D();
            NiUpdateData ud;
            pAttach3D->Update(ud);
            ConfigureFadeNodeRange(*static_cast<BSFadeNode*>(pAttach3D), (float)uGridsToLoad.uValue.u, false);
            if (IsMarker() && spattach->pLoadedData)
                spattach->pLoadedData->usFlags |= 0x100;
            if (pLoadedData)
                pLoadedData->usFlags |= 0x2000;
            UnregisterFromPrecomputedVisibility();
        }
    }
}
}   // namespace ns_TESObjectREFR_AttachToParentRef3D

// @f4 0x140482bb0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3155
namespace ns_TESObjectREFR_UpdateChildMarkerPositions {
class TESObjectREFR;

template <int I, int J> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;
typedef BSSimpleList<ObjectRefHandle> ObjectRefHandleList;

class NiAVObject {
public:
  char pad00[0x70];
  NiMatrix3 worldRotate;
  NiPoint3 worldTranslate;
};

struct LOADED_REF_DATA {
  char pad00[0x20];
  unsigned short usFlags0 : 8;
  unsigned short bChildMarkersUpdated : 1;
  bool GetChildMarkersUpdated() const { return bChildMarkersUpdated; }
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *apInstanceBuffer, unsigned *apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();
extern ObjectRefHandleList *ExtraDataList_GetAttachRefChildren(const ExtraDataList *self) throw();
extern void BSSimpleList_RemoveAll(ObjectRefHandleList *self, void *apDeallocateFn, void *apArg) throw();

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xf0 - 0x30];
  LOADED_REF_DATA *pLoadedData;
  BGSInventoryList* pInventoryList;
  ExtraDataList *spExtraList;

  void UpdateChildMarkerPositions();
  bool GetChildMarkersUpdated() const {
    return pLoadedData ? pLoadedData->GetChildMarkersUpdated() : false;
  }
  bool IsMarker() const throw();
  void SetLocationOnReference(const NiPoint3 &arPoint) throw();
  void SetAngleOnReference(const NiPoint3 &arPoint) throw();
  NiAVObject *Get3D() const {
    typedef NiAVObject *(*Fn)(const TESObjectREFR *);
    return (*reinterpret_cast<Fn *const *>(this))[140](this);
  }
};

static inline void DeleteNode(ObjectRefHandleList *apNode) {
  BSSimpleList_RemoveAll(apNode, 0, 0);
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apNode, false);
}

// src: PC_PDB_2019 0x140482bb0
void TESObjectREFR::UpdateChildMarkerPositions() {
  if (!GetChildMarkersUpdated())
    return;
  bool bUpdated = false;
  ObjectRefHandleList *pIter = ExtraDataList_GetAttachRefChildren(spExtraList);
  if (pIter) {
    while (pIter && (pIter->m_pkNext || pIter->m_item.iBits)) {
      NiPointer<TESObjectREFR> spref;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
          pIter->m_item, spref);
      if (spref) {
        if (spref->IsMarker() && spref->Get3D()) {
          bUpdated = true;
          spref->SetLocationOnReference(spref->Get3D()->worldTranslate);
          NiPoint3 angle;
          spref->Get3D()->worldRotate.ToEulerAnglesXYZ(angle.x, angle.y, angle.z);
          spref->SetAngleOnReference(angle);
        }
        pIter = pIter->m_pkNext;
      } else {
        ObjectRefHandleList *pNext = pIter->m_pkNext;
        if (pNext) {
          pIter->m_pkNext = pNext->m_pkNext;
          pIter->m_item = pNext->m_item;
          pNext->m_pkNext = 0;
          DeleteNode(pNext);
        } else {
          pIter->m_item.iBits = 0;
        }
      }
    }
  }
  if (!bUpdated && pLoadedData)
    pLoadedData->bChildMarkersUpdated = false;
}
}   // namespace ns_TESObjectREFR_UpdateChildMarkerPositions

// @f4 0x140482f90  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:410
namespace ns_CalculateFirstFreeMarkerFunctor_operator_call {
class Actor;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
protected:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};



class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESFurniture {
public:
    BGSKeyword* GetMarkerActorMustHaveKeyword(unsigned int aiIndex);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<Actor> GetMarkerUser(unsigned int aiIndex, bool) const;

    const IKeywordFormBase& GetKeywordForm() const { return keywordForm; }
    TESFurniture* GetFurniture() const { return pBaseObject; }

private:
    uint8_t precedingKeywordForm[0x20];
    IKeywordFormBase keywordForm;
    uint8_t precedingBaseObject[0x88];
    TESFurniture* pBaseObject;
};

class Actor : public TESObjectREFR {};

class ExtraReservedMarkers {
public:
    BSPointerHandle<Actor> GetMarkerReserver(unsigned int aiIndex) const;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface;

template <class T>
class NiPointer {
public:
    explicit NiPointer(const BSPointerHandle<T>& handle) : object(nullptr)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
    }
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }
    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace {

class CalculateFirstFreeMarkerFunctor {
public:
    BSContainer::ForEachResult operator()(unsigned int aiIndex);

private:
    Actor* pActor;
    TESObjectREFR* pFurnitureRef;
    uint32_t uiFirstFreeMarker;
    ExtraReservedMarkers* pReservedMarkers;
};

// src: PC_PDB_2019 0x140482f90
BSContainer::ForEachResult CalculateFirstFreeMarkerFunctor::operator()(unsigned int aiIndex)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    NiPointer<Actor> spuser(pFurnitureRef->GetMarkerUser(aiIndex, true));

    if (spuser.get()) {
        if (spuser.get() == pActor) {
            uiFirstFreeMarker = aiIndex;
            result = BSContainer::kStop;
        }
        return result;
    }

    if (pReservedMarkers) {
        __declspec(align(16)) NiPointer<Actor> spreserver(pReservedMarkers->GetMarkerReserver(aiIndex));
        if (spreserver.get()) {
            if (spreserver.get() == pActor) {
                uiFirstFreeMarker = aiIndex;
                result = BSContainer::kStop;
            }
            return result;
        }
    }

    if (pActor) {
        BGSKeyword* keyword = pFurnitureRef->GetFurniture()->GetMarkerActorMustHaveKeyword(aiIndex);
        if (keyword) {
            if (pActor->GetKeywordForm().HasKeyword(keyword, nullptr)) {
                result = BSContainer::kStop;
                uiFirstFreeMarker = aiIndex;
            }
        } else if (uiFirstFreeMarker == static_cast<uint32_t>(-1)) {
            uiFirstFreeMarker = aiIndex;
        }
    } else {
        result = BSContainer::kStop;
        uiFirstFreeMarker = aiIndex;
    }
    return result;
}

}
}   // namespace ns_CalculateFirstFreeMarkerFunctor_operator_call

// @f4 0x140483180  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:572
namespace ns_TESObjectREFR_ExtraData_lambda_0f9d7db6_operator_call {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14047bd90
    BSPointerHandle<Actor> GetMarkerUser(unsigned int auiMarkerIndex, bool abCheckForPlayer) const;
};


// src: PC_PDB_2019 (ExtraReservedMarkers; its members are not used here)
class ExtraReservedMarkers
{
public:
    // src: PC_PDB_2019 0x1400b96a0
    BSPointerHandle<Actor> GetMarkerReserver(unsigned int auiMarkerIndex) const;
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (takes over the reference of a handle lookup that is known to have found its object and drops
// it when it goes out of scope)
template <class T>
class BSFoundHandleRef : public NiPointer<T>
{
public:
    explicit BSFoundHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSFoundHandleRef()
    {
        this->m_pObject->DecRefCount();
    }

private:
    BSFoundHandleRef(const BSFoundHandleRef&);
    BSFoundHandleRef& operator=(const BSFoundHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (the closure of a lambda in Shared/TESForms/World/TESObjectREFR_ExtraData.cpp that looks for a
// furniture marker held by an actor other than the given one)
struct lambda_0f9d7db6086c1673a2e2331a09f182b8
{
    const TESObjectREFR* pRef;              // 00
    Actor*& rpActor;                        // 08
    bool& rbOtherActor;                     // 10
    ExtraReservedMarkers*& rpMarkers;       // 18

    BSContainer::ForEachResult operator()(unsigned int aiIndex) const;
};

// src: PC_PDB_2019 0x140483180
BSContainer::ForEachResult lambda_0f9d7db6086c1673a2e2331a09f182b8::operator()(unsigned int aiIndex) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    // Find the actor using this marker of the reference; another actor there ends the search.
    // Q14: both lookups go through an inline helper; an owning pointer handed straight to the lookup is cleared
    // before the marker's handle is read and keeps other registers.
    BSScopedHandleRef<Actor> spuser(LookupActorByHandle(pRef->GetMarkerUser(aiIndex, true)));
    if (spuser && spuser != rpActor) {
        rbOtherActor = true;
        eResult = BSContainer::kStop;
    } else if (rpMarkers) {
        // Otherwise find the actor that reserved this marker; another actor there ends the search too.
        // Q14: the reserver is held by a holder made only once the lookup found it, which releases without a
        // test; the null-testing holder tests the pointer again before the release.
        NiPointer<Actor> spres(LookupActorByHandle(rpMarkers->GetMarkerReserver(aiIndex)));
        if (spres) {
            BSFoundHandleRef<Actor> spreserver(spres);
            if (spreserver != rpActor) {
                rbOtherActor = true;
                eResult = BSContainer::kStop;
            }
        }
    }
    return eResult;
}
}   // namespace ns_TESObjectREFR_ExtraData_lambda_0f9d7db6_operator_call

// @f4 0x140484af0  shared/tesforms/objects/TESFurniture.h:301
namespace ns_TESFurniture_ForEachEnabledMarkerIndex_lambda_0f9d7db6 {
// src: PC_PDB_2019 0x140484af0 (TESFurniture::ForEachEnabledMarkerIndex<lambda>, TESObjectREFR_ExtraData.cpp)
// Calls the functor for every enabled furniture marker until it asks to stop. The functor used here looks for a
// marker that is used or reserved by an actor other than the given one.




template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle Untyped;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};


class TESObjectREFR
{
public:
    BSPointerHandle<Actor> GetMarkerUser(unsigned int auiIndex, bool abCheckReserved) const;
};

class ExtraReservedMarkers
{
public:
    BSPointerHandle<Actor> GetMarkerReserver(unsigned int auiIndex) const;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;

// The lambda of the caller: is the marker taken by someone other than rpActor?
struct MarkerTakenByOtherFunctor
{
    TESObjectREFR* pRef;
    Actor*& rpActor;
    bool& rbTaken;
    ExtraReservedMarkers*& rpReserved;

    static __forceinline NiPointer<Actor> GetActor(const BSPointerHandle<Actor>& ahActor)
    {
        NiPointer<Actor> spActor;
        ActorHandleManager::GetSmartPointer(ahActor, spActor);
        return spActor;
    }

    BSContainer::ForEachResult operator()(unsigned int auiIndex)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        NiPointer<Actor> spUser = GetActor(pRef->GetMarkerUser(auiIndex, true));
        if (spUser && spUser != rpActor)
        {
            rbTaken = true;
            eResult = BSContainer::kStop;
        }
        else if (rpReserved)
        {
            NiPointer<Actor> spReserver = GetActor(rpReserved->GetMarkerReserver(auiIndex));
            if (spReserver && spReserver != rpActor)
            {
                rbTaken = true;
                eResult = BSContainer::kStop;
            }
        }
        return eResult;
    }
};

class TESFurniture
{
public:
    enum { MAX_MARKERS = 22 };

    bool GetMarkerEnabled(unsigned int auiIndex) const;
    void ForEachEnabledMarkerIndex(MarkerTakenByOtherFunctor& arFunc) throw();
};

void TESFurniture::ForEachEnabledMarkerIndex(MarkerTakenByOtherFunctor& arFunc) throw()
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; eResult == BSContainer::kContinue && i < MAX_MARKERS; ++i)
    {
        if (GetMarkerEnabled(i))
            eResult = arFunc(i);
    }
}
}   // namespace ns_TESFurniture_ForEachEnabledMarkerIndex_lambda_0f9d7db6

// @f4 0x140484c20  shared/tesforms/objects/TESFurniture.h:301
namespace ns_TESFurniture_ForEachEnabledMarkerIndex_lambda_d6da41d1 {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : m_handle(arOther.m_handle) {}

    Handle m_handle;
};


// src: PC_PDB_2019 (TESObjectCELL; the members up to the cell state)
// src: modding-community layout (the members)
class TESObjectCELL : public TESForm
{
public:
    void* fullNameComponent;    // 20  TESFullName (its virtual table pointer)
    void* fullName;             // 28  TESFullName (its string)
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint16_t cellFlags;         // 40
    uint16_t cellGameFlags;     // 42
    uint8_t cellState;          // 44
};

class Actor;

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14047bd90
    BSPointerHandle<Actor> GetMarkerUser(unsigned int auiMarkerIndex, bool abCheckForPlayer) const;

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell)
    TESObjectCELL* parentCell;              // b8
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (TaskQueueInterface; its members are not used here)
class TaskQueueInterface
{
public:
    // src: PC_PDB_2019 0x140d5fcf0
    void QueueStopInteractingQuick(BSPointerHandle<Actor> ahActor, bool abImmediate, bool abForce);
};

// src: reasoned name (the task queue the game hands its deferred jobs to)
extern TaskQueueInterface* TaskQueueInterface_pInstance;

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (the closure of a lambda in Shared/TESForms/World/TESObjectREFR_ExtraData.cpp that makes the
// user of a furniture marker stop interacting with it)
struct lambda_d6da41d18ea15e21aaa3a3bc7ee7b18a
{
    TESObjectREFR* pRef;

    BSContainer::ForEachResult operator()(unsigned int auiMarkerIndex) const
    {
        // Find the actor using this marker of the furniture reference.
        BSPointerHandle<Actor> hUser = pRef->GetMarkerUser(auiMarkerIndex, true);
        // Q14: the lookup fills a plain pointer and a second holder takes over the release; one holder handed
        // straight to GetSmartPointer keeps different registers and is 4 bytes shorter.
        NiPointer<Actor> spuser;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hUser, spuser);
        BSScopedHandleRef<Actor> spactor(spuser);
        if (spactor) {
            // An actor in a cell of state 4 or 8 is told to stop interacting at once.
            TESObjectCELL* pCell = spactor->parentCell;
            if (pCell && (pCell->cellState == 4 || pCell->cellState == 8))
                TaskQueueInterface_pInstance->QueueStopInteractingQuick(hUser, true, false);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 (TESObjectACTI, the base of TESFurniture; its members are not used here)
class TESObjectACTI
{
};

// src: PC_PDB_2019 (TESFurniture: TESObjectACTI at 0; its own members are not used here)
class TESFurniture : public TESObjectACTI
{
public:
    // src: reasoned name (the number of interaction markers a furniture can have)
    enum { MAX_MARKERS = 22 };

    // src: PC_PDB_2019 0x140315170
    bool GetMarkerEnabled(unsigned int auiMarkerIndex) const;

    template <class F>
    void ForEachEnabledMarkerIndex(F& arFunc) const;
};

// Hands the index of every enabled marker of the furniture to the function.
// src: PC_PDB_2019 0x140484c20
template <>
void TESFurniture::ForEachEnabledMarkerIndex<lambda_d6da41d18ea15e21aaa3a3bc7ee7b18a>(
    lambda_d6da41d18ea15e21aaa3a3bc7ee7b18a& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    unsigned int i = 0;
    // Q14: the answer is tested before the index; testing the index first lets the compiler move the test to the
    // end of the loop, 5 bytes shorter.
    while (eResult == BSContainer::kContinue && i < MAX_MARKERS) {
        // Only enabled markers are handed on; the function's answer decides whether to go on.
        if (GetMarkerEnabled(i))
            eResult = arFunc(i);
        ++i;
    }
}
}   // namespace ns_TESFurniture_ForEachEnabledMarkerIndex_lambda_d6da41d1

// @f4 0x140484d00  shared/tesforms/objects/TESFurniture.h:301
namespace ns_TESFurniture_ForEachEnabledMarkerIndex_CalculateFirstFreeMarkerFunctor {
class Actor;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};



// src: RTTI (IKeywordFormBase)
// src: modding-community layout (HasKeyword in virtual slot 1)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14047bd90
    BSPointerHandle<Actor> GetMarkerUser(unsigned int auiMarkerIndex, bool abCheckForPlayer) const;

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    IKeywordFormBase keywordFormBase;       // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 30-byte block: a 16-byte rotation, a 16-byte position
    // and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESForm* pObjectReference;              // e0
    uint64_t unke8;                         // e8  the last 8 bytes of the block
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    LOADED_REF_DATA* pLoadedData;                      // f0
    BGSInventoryList* pInventoryList;                   // f8
    ExtraDataList* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (ExtraReservedMarkers; its members are not used here)
class ExtraReservedMarkers
{
public:
    // src: PC_PDB_2019 0x1400b96a0
    BSPointerHandle<Actor> GetMarkerReserver(unsigned int auiMarkerIndex) const;
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (TESObjectACTI, the base of TESFurniture: a form; its own members are not used here)
class TESObjectACTI : public TESForm
{
};

// src: PC_PDB_2019 (TESFurniture: TESObjectACTI at 0; its own members are not used here)
class TESFurniture : public TESObjectACTI
{
public:
    // src: reasoned name (the number of interaction markers a furniture can have)
    enum { MAX_MARKERS = 22 };

    // src: PC_PDB_2019 0x140315170
    bool GetMarkerEnabled(unsigned int auiMarkerIndex) const;
    // src: PC_PDB_2019 0x1403153f0
    BGSKeyword* GetMarkerActorMustHaveKeyword(unsigned int auiMarkerIndex);

    template <class F>
    void ForEachEnabledMarkerIndex(F& arFunc) const;
};

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::CalculateFirstFreeMarkerFunctor in
    // Shared/TESForms/World/TESObjectREFR_ExtraData.cpp)
    struct CalculateFirstFreeMarkerFunctor
    {
        Actor* pActor;                          // 00  the actor looking for a marker, or none
        TESObjectREFR* pRef;                    // 08  the furniture reference
        int iMarker;                            // 10  the marker found so far, -1 while none
        ExtraReservedMarkers* pReservedMarkers; // 18  the marker reservations of the reference, or none

        BSContainer::ForEachResult operator()(unsigned int auiMarkerIndex)
        {
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            // Find the actor using this marker; when it is the given actor, its own marker is the answer.
            BSScopedHandleRef<Actor> spactor(LookupActorByHandle(pRef->GetMarkerUser(auiMarkerIndex, true)));
            if (spactor) {
                if (spactor == pActor) {
                    iMarker = auiMarkerIndex;
                    eResult = BSContainer::kStop;
                }
                return eResult;
            }
            // Otherwise find the actor that reserved it; a reservation by the given actor is the answer too.
            if (pReservedMarkers) {
                BSScopedHandleRef<Actor> spreserver(
                    LookupActorByHandle(pReservedMarkers->GetMarkerReserver(auiMarkerIndex)));
                if (spreserver) {
                    if (spreserver == pActor) {
                        iMarker = auiMarkerIndex;
                        eResult = BSContainer::kStop;
                    }
                    return eResult;
                }
            }
            // A free marker. With an actor, a marker whose required keyword the actor has is the answer, and the
            // first marker that requires no keyword is kept while the search goes on; without one, it is the answer.
            // Q14: the case with an actor comes first; testing for no actor first puts that case's stores in another
            // place and makes the function 5 bytes longer.
            if (pActor) {
                TESFurniture* pFurniture = static_cast<TESFurniture*>(pRef->pObjectReference);
                BGSKeyword* pKeyword = pFurniture->GetMarkerActorMustHaveKeyword(auiMarkerIndex);
                if (pKeyword) {
                    if (pActor->keywordFormBase.HasKeyword(pKeyword, 0)) {
                        iMarker = auiMarkerIndex;
                        eResult = BSContainer::kStop;
                    }
                } else if (iMarker == -1) {
                    iMarker = auiMarkerIndex;
                }
            } else {
                iMarker = auiMarkerIndex;
                eResult = BSContainer::kStop;
            }
            return eResult;
        }
    };
}

// Hands the index of every enabled marker of the furniture to the function.
// src: PC_PDB_2019 0x140484d00
template <>
void TESFurniture::ForEachEnabledMarkerIndex<CalculateFirstFreeMarkerFunctor>(
    CalculateFirstFreeMarkerFunctor& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    unsigned int i = 0;
    // Q14: the answer is tested before the index; testing the index first lets the compiler move the test to the end
    // of the loop, 5 bytes shorter.
    while (eResult == BSContainer::kContinue && i < MAX_MARKERS) {
        // Only enabled markers are handed on; the function's answer decides whether to go on.
        if (GetMarkerEnabled(i))
            eResult = arFunc(i);
        ++i;
    }
}
}   // namespace ns_TESFurniture_ForEachEnabledMarkerIndex_CalculateFirstFreeMarkerFunctor

// @f4 0x140484e60  shared/tesforms/objects/TESFurniture.h:301
namespace ns_TESFurniture_ForEachEnabledMarkerIndex {
class Actor;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14047bd90
    BSPointerHandle<Actor> GetMarkerUser(unsigned int auiMarkerIndex, bool abCheckForPlayer) const;

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 30-byte block: a 16-byte rotation, a 16-byte position
    // and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESForm* pObjectReference;              // e0
    uint64_t unke8;                         // e8  the last 8 bytes of the block
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    LOADED_REF_DATA* pLoadedData;                      // f0
    BGSInventoryList* pInventoryList;                   // f8
    ExtraDataList* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};


// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t pPostUpdateDispelList;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    // src: modding-community layout (the two flag words of ActorState)
    uint32_t uiActorStateFlags08;           // 130
    uint32_t uiActorStateFlags0C;           // 134
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t pPendingUnregistersA_pBuffer;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t pSinksA_pBuffer;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t pPendingRegistersA_pBuffer;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    BGSLocation* pEditorLocation;                  // 2f8  BGSLocation*
    AIProcess* pCurrentProcess;             // 300
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::CheckFurnitureInteractingStateFunctor in
    // Shared/TESForms/World/TESObjectREFR_ExtraData.cpp)
    struct CheckFurnitureInteractingStateFunctor
    {
        TESObjectREFR* pRef;        // 00  the furniture reference
        bool bInteracting;          // 08  stays true while every marker user is interacting

        BSContainer::ForEachResult operator()(unsigned int auiMarkerIndex)
        {
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            // Find the actor using this marker of the furniture reference.
            // Q14: the lookup fills a plain pointer and the holder that drops the reference is made only once it is
            // known to be set; one holder made right after the lookup tests the pointer again before the release.
            NiPointer<Actor> spuser(LookupActorByHandle(pRef->GetMarkerUser(auiMarkerIndex, true)));
            if (spuser) {
                BSScopedHandleRef<Actor> spactor(spuser);
                // The actor counts as interacting when its process has no instant interaction running and its
                // actor state says it is in the furniture.
                AIProcess* pProcess = spactor->pCurrentProcess;
                bool bActorInteracting = pProcess && !pProcess->IsInstantInteractionInProgress()
                    && (spactor->uiActorStateFlags0C & 0xc0000) == 0x80000;
                bInteracting &= bActorInteracting;
            } else {
                // A marker without a user: the furniture is not fully in use, stop looking.
                bInteracting = false;
                eResult = BSContainer::kStop;
            }
            return eResult;
        }
    };
}

// src: PC_PDB_2019 (TESObjectACTI, the base of TESFurniture; its members are not used here)
class TESObjectACTI
{
};

// src: PC_PDB_2019 (TESFurniture: TESObjectACTI at 0; its own members are not used here)
class TESFurniture : public TESObjectACTI
{
public:
    // src: reasoned name (the number of interaction markers a furniture can have)
    enum { MAX_MARKERS = 22 };

    // src: PC_PDB_2019 0x140315170
    bool GetMarkerEnabled(unsigned int auiMarkerIndex) const;

    template <class F>
    void ForEachEnabledMarkerIndex(F& arFunc) const;
};

// Hands the index of every enabled marker of the furniture to the function.
// src: PC_PDB_2019 0x140484e60
template <>
void TESFurniture::ForEachEnabledMarkerIndex<CheckFurnitureInteractingStateFunctor>(
    CheckFurnitureInteractingStateFunctor& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    unsigned int i = 0;
    // Q14: the answer is tested before the index; testing the index first moves the answer's test to the top of
    // the loop and the index test to its end.
    while (eResult == BSContainer::kContinue && i < MAX_MARKERS) {
        // Only enabled markers are handed on; the function's answer decides whether to go on.
        if (GetMarkerEnabled(i))
            eResult = arFunc(i);
        ++i;
    }
}
}   // namespace ns_TESFurniture_ForEachEnabledMarkerIndex

// @f4 0x1404851a0  gamebryo/corelibs/nimain/NiExtraData.h:166
namespace ns_NiExtraDataContainer_GetOrCreate_lambda_24564d09 {

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct BSAutoWriteLock
{
    BSReadWriteLock* lock;

    explicit BSAutoWriteLock(BSReadWriteLock* a_lock) : lock(a_lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSAutoWriteLock()
    {
        if (lock) {
            lock->UnlockWrite();
        }
    }
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct Entry;
void* BSXFlags_ctor(void* memory);

struct NiExtraDataContainer
{
    Entry** ExtraA_pBuffer;  // 00
    uint64_t capacity;          // 08
    uint32_t ExtraA_iSize;              // 10
    uint32_t flags;             // 14
    BSReadWriteLock lock;       // 18

    Entry* NiExtraDataContainer_GetOrCreate_lambda_24564d09(const void* key);
};

int NiExtraDataContainer_FindIndex(NiExtraDataContainer* map, const void* key);
void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(NiExtraDataContainer* map, Entry* entry);
void NiExtraDataContainer_CheckLargeSize(NiExtraDataContainer* map);

Entry* NiExtraDataContainer::NiExtraDataContainer_GetOrCreate_lambda_24564d09(const void* arKey)
{
    BSAutoWriteLock locker(&lock);
    Entry* result;
    int index = NiExtraDataContainer_FindIndex(this, arKey);
    if (index >= 0) {
        result = ExtraA_pBuffer[(uint32_t)index];
    } else {
        void* memory = GetMemoryManager().Allocate(0x20, 0, false);
        result = memory ? (Entry*)BSXFlags_ctor(memory) : 0;
        if (result) {
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(this, result);
            NiExtraDataContainer_CheckLargeSize(this);
        }
    }
    return result;
}
}   // namespace ns_NiExtraDataContainer_GetOrCreate_lambda_24564d09

// @f4 0x1429ce550  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:131
namespace ns_init_iCalcLevelAdjustDown {
// src: PC_PDB_2019 0x1429ce550: iCalcLevelAdjustDown. One definition, two functions: its dynamic initializer 0x1429ce550 and its atexit
// destructor 0x142b6aae0.
SettingT<GameSettingCollection> iCalcLevelAdjustDown("iCalcLevelAdjustDown", 1);
}   // namespace ns_init_iCalcLevelAdjustDown

// @f4 0x1429ce5b0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:132
namespace ns_init_iCalcLevelAdjustUp {
// src: PC_PDB_2019 0x1429ce5b0: iCalcLevelAdjustUp. One definition, two functions: its dynamic initializer 0x1429ce5b0 and its atexit
// destructor 0x142b6ab20.
SettingT<GameSettingCollection> iCalcLevelAdjustUp("iCalcLevelAdjustUp", 1);
}   // namespace ns_init_iCalcLevelAdjustUp

// @f4 0x142b6aae0
namespace ns_atexit_iCalcLevelAdjustDown {
// src: PC_PDB_2019 0x1429ce550: iCalcLevelAdjustDown. One definition, two functions: its dynamic initializer 0x1429ce550 and its atexit
// destructor 0x142b6aae0.
SettingT<GameSettingCollection> iCalcLevelAdjustDown("iCalcLevelAdjustDown", 1);
}   // namespace ns_atexit_iCalcLevelAdjustDown

// @f4 0x142b6ab20
// src: PC_PDB_2019 0x1429ce5b0: iCalcLevelAdjustUp. One definition, two functions: its dynamic initializer 0x1429ce5b0 and its atexit
// destructor 0x142b6ab20.
SettingT<GameSettingCollection> iCalcLevelAdjustUp("iCalcLevelAdjustUp", 1);
