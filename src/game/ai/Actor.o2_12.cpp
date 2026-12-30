// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "TESObjectREFR.h"

// @f4 0x140db7be0  game/ai/Actor.cpp:35073
namespace ns_Actor_ShouldEscortPlayerToRef {
class Actor;

class NiPoint3 {
public:
  float x, y, z;
  bool CloseEnoughXY(const NiPoint3 &aptOther, float afDelta) const throw();
};

class BSPathingLocation {
public:
  NiPoint3 pt;
  char data[0x30 - 0xc];
  BSPathingLocation() throw();
  ~BSPathingLocation() throw();
};

extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class BSPathingSolution {
public:
  volatile long refCount;
  ~BSPathingSolution() throw();
  void operator delete(void *apMem) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState((char *)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(apMem, false);
  }
  bool FindClosestPointOnVirtualPath(BSPathingLocation &arLocation, BSPathingLocation &arRetClosestPoint,
                                     float &arfRetParameter) throw();
};

template <class T> class BSTSmartPointer {
public:
  T *_ptr;
  BSTSmartPointer() throw() : _ptr(0) {}
  ~BSTSmartPointer() throw() {
    T *p = _ptr;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
  T *operator->() const throw() { return _ptr; }
  operator bool() const throw() { return _ptr != 0; }
};

class IMovementQueryPathingState {
public:
  virtual void v0();
  virtual void GetCurrentRequest();
  virtual void GetPathSolution(BSTSmartPointer<BSPathingSolution> &arspSolution);
  void GetPathSolutionNoThrow(BSTSmartPointer<BSPathingSolution> &arspSolution) throw() {
    GetPathSolution(arspSolution);
  }
};
class MovementControllerNPC {
public:
  virtual void v0();
  virtual void RegisterInterface();
  virtual void v2();
  virtual IMovementQueryPathingState *QueryInterface(const void *apID);
  IMovementQueryPathingState *QueryInterfaceNoThrow(const void *apID) throw() { return QueryInterface(apID); }
};
extern char IMovementQueryPathingState_TypeString[];

class Pathing {
public:
  BSPathingLocation MakePathingLocation(const class Actor *apActor) throw();
  BSPathingLocation MakePathingLocation(const TESObjectREFR *apRef) throw();
};
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;

class Actor {
public:
  char pad0[0x318];
  MovementControllerNPC *spMovementController;
  bool IsEscortingPlayer() throw();
  bool ShouldEscortPlayerToRef(TESObjectREFR &arMarker);
};

// src: PC_PDB_2019 0x140db7be0
bool Actor::ShouldEscortPlayerToRef(TESObjectREFR &arMarker) {
  bool bresult = false;
  if (IsEscortingPlayer()) {
    IMovementQueryPathingState *pPath = spMovementController->QueryInterfaceNoThrow(IMovementQueryPathingState_TypeString);
    if (pPath) {
      BSTSmartPointer<BSPathingSolution> sppath;
      pPath->GetPathSolutionNoThrow(sppath);
      if (sppath) {
        BSPathingLocation current = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(this);
        BSPathingLocation marker = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(&arMarker);
        BSPathingLocation currentOnPath;
        BSPathingLocation markerOnPath;
        float fparamCurrent;
        float fparamMarker;
        if (sppath->FindClosestPointOnVirtualPath(current, currentOnPath, fparamCurrent) &&
            sppath->FindClosestPointOnVirtualPath(marker, markerOnPath, fparamMarker))
          bresult = fparamMarker > fparamCurrent && markerOnPath.pt.CloseEnoughXY(marker.pt, 5000.0f);
      }
    }
  }
  return bresult;
}
}   // namespace ns_Actor_ShouldEscortPlayerToRef
