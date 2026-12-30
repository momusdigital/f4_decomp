#include "f4_common.h"
#include "BSExtraData.h"
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include "MagicTarget.h"
#include "MemoryManager.h"
#include <new>

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct LOADED_REF_DATA;
class TESObjectCELL;
namespace BGSInventoryListEvent {
    struct Event;
}

// TESObjectREFR.h layout, plus the member this function defines (Q5 debt: TESObjectREFR.h is flag-only).
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual MagicTarget* GetMagicTarget();

    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
};

// BSReadWriteLock.h layout, plus its members (Q5 debt: flag-only).
class BSReadWriteLock
{
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();
    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;   // 0x4
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
    BSReadWriteLock* pLock;
};

class TESBoundObject : public TESForm {
};

class TESMagicTargetForm {
public:
    virtual ~TESMagicTargetForm();
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);
    BSExtraData* pHead;   // 0x0
    BSExtraData** ppTail;   // 0x8
    unsigned char* pPresence;   // 0x10
};

class ExtraDataList {
public:
    BSExtraData* GetByType(unsigned char aucType) const
    {
        BSAutoReadLock kLock(&kExtraRWLock);
        return kExtraData.GetExtraData(aucType);
    }
    BSExtraData* AddExtra(BSExtraData* apExtra)
    {
        BSAutoWriteLock kLock(&kExtraRWLock);
        return kExtraData.AddExtra(apExtra);
    }
    unsigned int uiRefCount;   // 0x0
    BaseExtraList kExtraData;   // 0x8
    mutable BSReadWriteLock kExtraRWLock;   // 0x20
};

class NonActorMagicTarget : public BSExtraData, public MagicTarget {
public:
    NonActorMagicTarget(TESObjectREFR* apRef);
};

enum { EXTRA_MAGIC_TARGET = 0x32 };

// src: PC_PDB_2019 0x1404020f0
MagicTarget* TESObjectREFR::GetMagicTarget()
{
    NonActorMagicTarget* pTarget = 0;
    if (dynamic_cast<TESMagicTargetForm*>(static_cast<TESForm*>(data.pObjectReference))) {
        BSAutoWriteLock kLock(&spExtraList.pPtr->kExtraRWLock);
        pTarget = dynamic_cast<NonActorMagicTarget*>(spExtraList.pPtr->GetByType(EXTRA_MAGIC_TARGET));
        if (!pTarget) {
            // NonActorMagicTarget is 0x58 bytes; its fields are not in a shared header yet.
            void* pMemory = MemoryManager::Instance().Allocate(0x58, 0, false);
            pTarget = new (pMemory) NonActorMagicTarget(this);
            spExtraList.pPtr->AddExtra(pTarget);
            AddChange(0x80000000);
        }
    }
    return pTarget;
}
