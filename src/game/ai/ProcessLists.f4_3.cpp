// Functions of game/ai/ProcessLists in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"

// @f4 0x140f0f5b0  game/ai/ProcessLists.cpp:6566
namespace ns_ProcessLists_AlertActorsToDoorOpen {
// The base of every form. src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};
// An object that handles can point at; low 10 bits of its count are references. src: PC_PDB_2019
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount() {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); if ((newRefCount & 0x3ff) == 0) DeleteThis();
    }
    uint32_t uiRefCount;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<T>)
template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject) {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    void IncRef() { if (m_pObject) m_pObject->IncRefCount(); }
    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019
template <int I, int J> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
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
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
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
// const overload. src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class BSPathingLocation {
public:
    BSPathingLocation(); ~BSPathingLocation();
    NiPoint3 position; uint32_t flags; void* navMesh; void* cell; void* refr; void* edge; void* node;
};
class AIProcess { public: void SetDoorActivated(BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> > door, bool activated); };
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    float GetDistanceSqFromPoint(const NiPoint3& point) const;
};
class ActorMover { public: bool GetNextTeleportDoorOnLoadedPath(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& door, BSPathingLocation& loc) const; };
class Actor : public TESObjectREFR {
public:
    ActorMover* GetCurrentActorMover() const;
    char padActor[0x2d0];
    AIProcess* pProcess;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class IterBase { public: ~IterBase() {} };
template <class T> struct PlIter : IterBase {
    T* p;
    PlIter(T* ap) : p(ap) {}
    T& operator*() const { return *p; }
    bool operator!=(const PlIter& o) const { return p != o.p; }
    PlIter& operator++() { ++p; return *this; }
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    PlIter<T> begin() { T* first = 0; if (size) first = static_cast<T*>(this->data); return PlIter<T>(first); }
    PlIter<T> end() { T* last; if (!size) last = 0; else last = static_cast<T*>(this->data) + size; return PlIter<T>(last); }
};

extern float fDistanceAutomaticallyActivateDoor_uValue_str;

class ProcessLists {
public:
    void AlertActorsToDoorOpen(TESObjectREFR* apDoor);
    char pad[0x40];
    BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;
};

// src: PC_PDB_2019 0x140f0f5b0
void ProcessLists::AlertActorsToDoorOpen(TESObjectREFR* apDoor)
{
        for (ActorHandle& h : HighActorHandleArray) {
        ActorHandle hactor = h;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        if (spactor) {
            ActorMover* mover = spactor->GetCurrentActorMover();
            if (mover) {
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hdoor;
                BSPathingLocation loc;
                mover->GetNextTeleportDoorOnLoadedPath(hdoor, loc);
                NiPointer<TESObjectREFR> spdoor;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hdoor, spdoor);
                if (spdoor == apDoor) {
                    float r = fDistanceAutomaticallyActivateDoor_uValue_str;
                    float dist = spactor->GetDistanceSqFromPoint(loc.position);
                    if (!(dist > r * r)) {
                        spactor->pProcess->SetDoorActivated(hdoor, true);
                    }
                }
            }
        }
    }
}
}   // namespace ns_ProcessLists_AlertActorsToDoorOpen
