// Functions of shared/pathfinding/searches/PathingRequestFlyAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "shared/HandleManager.h"

// @f4 0x1407932e0  shared/pathfinding/searches/PathingRequestFlyAction.cpp:91
class BSPathingStreamWrite {
public:
    virtual ~BSPathingStreamWrite();
    virtual void WriteFloat(float) = 0;
    virtual void WriteDouble(double) = 0;
    virtual void WriteInt(int) = 0;
    virtual void WriteUInt(unsigned int) = 0;
    virtual void WriteShort(short) = 0;
    virtual void WriteUShort(unsigned short) = 0;
    virtual void WriteChar(char) = 0;
    virtual void WriteByte(unsigned char) = 0;
    virtual void WriteString(const char *) = 0;
    virtual void WriteBool(bool) = 0;
    virtual void WriteNumericID(unsigned int) = 0;
};

class TESIdleForm : public TESForm {};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

enum DEFAULT_OBJECT {};

template <class T> static inline void WriteForm(BSPathingStreamWrite &arStream, const T *const &apForm) {
    bool bHasForm = apForm != 0;
    arStream.WriteBool(bHasForm);
    if (bHasForm)
        arStream.WriteNumericID(apForm->GetFormID());
}

class PathingRequestFly {
public:
    virtual ~PathingRequestFly();
    virtual void Write(BSPathingStreamWrite &arStream) const;
    char flyData[0x158];
};

class PathingRequestFlyAction : public PathingRequestFly {
public:
    virtual void Write(BSPathingStreamWrite &arStream) const;
    DEFAULT_OBJECT eActionType;
    BSPointerHandle<TESObjectREFR> hTarget;
    NiPoint3 TargetLocation;
    const TESIdleForm *pFormEntry;
    const TESIdleForm *pFormAction;
    const TESIdleForm *pFormActionFailed;
    bool bDisableCollisionChecks;
    unsigned int uiTargetCollisionGroup;
};

// src: PC_PDB_2019 0x1407932e0
void PathingRequestFlyAction::Write(BSPathingStreamWrite &arStream) const {
    PathingRequestFly::Write(arStream);
    arStream.WriteUInt(eActionType);
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    WriteForm<TESObjectREFR>(arStream, sptarget);
    arStream.WriteFloat(TargetLocation.x);
    arStream.WriteFloat(TargetLocation.y);
    arStream.WriteFloat(TargetLocation.z);
    WriteForm(arStream, pFormEntry);
    WriteForm(arStream, pFormAction);
    WriteForm(arStream, pFormActionFailed);
    arStream.WriteBool(bDisableCollisionChecks);
    arStream.WriteUInt(uiTargetCollisionGroup);
}
