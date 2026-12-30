#include "BSReadWriteLock.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "shared/HandleManager.h"
#include "BSExtraData.h"
#include "types/BaseExtraList.h"

template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned iBits;
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iBits(other.iBits) {}
};
template<class T, class Storage = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Storage {};

class Actor;
class RefrInteraction;
enum SIT_SLEEP_STATE { NotSitting };
class AIProcess {
public:
    BSPointerHandle<TESObjectREFR> GetOccupiedFurniture() const throw();
    void ClearFurniture(Actor&, SIT_SLEEP_STATE) throw();
    void SetFurniture(Actor&, BSPointerHandle<TESObjectREFR>) throw();
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;
template<class T> class NiPointer;
class ExtraDataList {
public:
    void SetInteraction(const BSTSmartPointer<RefrInteraction>&) throw();
    bool HasType(unsigned char type) const throw();
    unsigned long long refCount;
    BaseExtraList list;
    mutable BSReadWriteLock lock;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& lock) : pLock(&lock) { lock.LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};
inline bool ExtraDataList::HasType(unsigned char type) const throw() {
    BSAutoReadLock guard(lock);
    return list.HasExtra(type);
}

class BSHandleRefObject : public NiRefObject {
public:
    void DecRef() {
        long count = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(count & 0x3ff)) DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool GetInteraction(BSTSmartPointer<RefrInteraction>&) const throw();
    BSPointerHandle<TESObjectREFR> GetHandle() throw();
    char referenceData[0x100 - 0x30];
    ExtraDataList* spExtraList;
};
class Actor : public TESObjectREFR {
public:
    char actorData[0x300 - 0x108];
    AIProcess* pCurrentProcess;
};
template<class T> class NiPointer {
public:
    T* pObject;
    NiPointer& operator=(T* obj) {
        T* old = pObject;
        if (old != obj) {
            if (obj) obj->IncRefCount();
            pObject = obj;
            if (old) old->DecRef();
        }
        return *this;
    }
    NiPointer() : pObject(0) {}
    void reset() {
        if (pObject) {
            NiPointer<T> previous;
            previous.pObject = pObject;
            pObject = 0;
            previous.Release();
        }
    }
    void Release() { if (pObject) pObject->DecRef(); }
};
template<class T, class Policy> class BSTSmartPointer {
public:
    T* pObject;
    BSTSmartPointer(T* obj = 0) : pObject(obj) {
        if (obj) _InterlockedIncrement(&obj->uiRefCount);
    }
    void Release() {
        T* obj = pObject;
        if (obj && !_InterlockedDecrement(&obj->uiRefCount)) delete obj;
    }
};
class RefrInteraction {
public:
    virtual ~RefrInteraction();
    virtual int QueuedSync();
    virtual BSPointerHandle<Actor> GetTargetActorHandle() const;
    virtual bool CanInteractionTeleport() const;
    virtual bool CanInteractionExit() const;
    virtual void InitHavok();
    virtual unsigned GetFurnMarkerIndex() const;
    virtual void AssignInteractionImpl(const BSTSmartPointer<RefrInteraction>&) const throw();
    volatile long uiRefCount;
    unsigned int alignment;
    BSPointerHandle<Actor> hActor;
    BSPointerHandle<TESObjectREFR> hTargetRefr;
    bool bSynced;

    bool GetTargetAsActor(NiPointer<Actor>&) const throw();
private:
    void ClearHelper(bool) throw();
    void AssignHelper(bool abEventSent);
};
struct HandleEntry {
    uint32_t iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > const& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};

// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut.reset();
    }
    return spSmartPointerOut.pObject != 0;
}
// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > const& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut.reset();
    }
    return spSmartPointerOut.pObject != 0;
}
class FurniturePointer : public NiPointer<TESObjectREFR> {
public:
    explicit FurniturePointer(const BSPointerHandle<TESObjectREFR>& handle) {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, *this);
    }
};

// src: PC_PDB_2019 0x140f1d8a0
void RefrInteraction::AssignHelper(bool abEventSent) {
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    if (spactor.pObject) {
        BSTSmartPointer<RefrInteraction> spold;
        if (spactor.pObject->spExtraList->HasType(0xa9)) spactor.pObject->GetInteraction(spold);
        if (spold.pObject != this) {
            if (spold.pObject) spold.pObject->ClearHelper(abEventSent);
            NiPointer<Actor> spmountActor;
            GetTargetAsActor(spmountActor);
            Actor* actor = spactor.pObject;
            AIProcess*& process = actor->pCurrentProcess;
            FurniturePointer spoccupiedFurniture(process->GetOccupiedFurniture());
            if (spoccupiedFurniture.pObject && spoccupiedFurniture.pObject != spmountActor.pObject)
                process->ClearFurniture(*actor, NotSitting);
            BSTSmartPointer<RefrInteraction> spinter(this);
            spactor.pObject->spExtraList->SetInteraction(spinter);
            actor = spactor.pObject;
            actor->AddChange(0x80000000);
            AssignInteractionImpl(spinter);
            if (spmountActor.pObject) {
                AIProcess* mountProcess = process;
                mountProcess->SetFurniture(*actor, spmountActor.pObject->GetHandle());
            }
            spinter.Release();
            spoccupiedFurniture.Release();
            spmountActor.Release();
        }
        spold.Release();
        spactor.pObject->DecRef();
    }
}
