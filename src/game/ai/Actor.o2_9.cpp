// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140d9ee60  game/ai/Actor.cpp:18183
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long uiRefCount;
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

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
};

class HandleManager;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) throw() {
    Interface::GetSmartPointer(aHandle, *this);
  }
};

class TESObjectCELL;
class TESWorldSpace;
class TESPackage {
public:
  void SetWaiting(bool abVal) throw();
};

class TESForm {
public:
  virtual ~TESForm();
  char pad08[0x18];
};
class DoorTeleportData {
public:
  const NiPoint3 &GetTeleportPosition() throw();
  const NiPoint3 &GetTeleportRotation() throw();
  TESWorldSpace *GetTeleportWorldSpace() throw();
  TESObjectCELL *GetTeleportCell() throw();
  char pad00[8];
  BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> > linkedDoor;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xe0 - 0x30];
  DoorTeleportData *GetTeleport() const throw();
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

struct ActorPackage {
  char pad00[8];
  TESPackage *pPackage;
};
class AIProcess {
public:
  char pad00[0x18];
  ActorPackage CurrentPackage;
};

class Actor : public TESObjectREFR {
public:
  char padE0[0x300 - 0xe0];
  AIProcess *pCurrentProcess;
  void WarpTo(const NiPoint3 &arPos, float afHeading, float afPitch, TESObjectCELL *apInterior,
              TESWorldSpace *apWorld, bool abUpdateData, bool abFromMount,
              bool abIgnorePlayerFollowerWarpRestrictions) throw();
  void WaitforPlayerAtJailMarker(TESObjectREFR *apPrisonMarker, bool abSetWaiting);
};

// src: PC_PDB_2019 0x140d9ee60
void Actor::WaitforPlayerAtJailMarker(TESObjectREFR *apPrisonMarker, bool abSetWaiting) {
  if (apPrisonMarker) {
    DoorTeleportData *pteleport = apPrisonMarker->GetTeleport();
    BSPointerHandleSmartPointer<RefManager> spinsideprison(pteleport->linkedDoor);
    if (spinsideprison) {
      DoorTeleportData *pinside = spinsideprison->GetTeleport();
      if (pinside) {
        TESObjectCELL *pcell = pinside->GetTeleportCell();
        TESWorldSpace *pworld = pinside->GetTeleportWorldSpace();
        const NiPoint3 &rRotation = pinside->GetTeleportRotation();
        const NiPoint3 &rPosition = pinside->GetTeleportPosition();
        WarpTo(rPosition, rRotation.z, 0.0f, pcell, pworld, true, false, false);
        TESPackage *ppackage = pCurrentProcess->CurrentPackage.pPackage;
        if (ppackage) {
          if (abSetWaiting)
            ppackage->SetWaiting(true);
          else
            ppackage->SetWaiting(false);
        }
      }
    }
  }
}
