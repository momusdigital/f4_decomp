#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "shared/HandleManager.h"

namespace BSScript {
class ICachedErrorMessage {
public:
  ICachedErrorMessage() throw();
  virtual ~ICachedErrorMessage() throw();
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};
} // namespace BSScript
extern void BSFixedString_ctor(BSFixedString *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
struct ErrorText : BSFixedString {
  ErrorText() throw() { BSFixedString_ctor(this); }
  ~ErrorText() throw() { BSFixedString_dtor(this); }
};
namespace BSScript {
namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T text;
  ErrorText cache;

public:
  CachedErrorMessageImpl(T s) throw() : text(s) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
class IVirtualMachine {
public:
  struct Methods {
    void *scriptMethods[60];
    void (*PostErrorToLogger)(IVirtualMachine *, const ICachedErrorMessage &,
                              unsigned, int) throw();
  } *methods;
  __forceinline void PostError(const char *text, unsigned stackID) throw() {
    Internal::CachedErrorMessageImpl<const char *> error(text);
    methods->PostErrorToLogger(this, error, stackID, 2);
  }
};
} // namespace BSScript
extern short TESObjectREFR_GetCalcLevel(TESObjectREFR const *self) throw();
extern class TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR const *self) throw();
extern class TESObjectREFR *
GameScript_PlaceAtMeHelper(class NiPoint3 const &aPos, class NiPoint3 const &aRot,
              class TESObjectCELL *apCell, class TESWorldSpace *apWorld,
              class TESForm &arObject, unsigned int auiCount,
              unsigned short ausCalcLevel, bool abForcePersist,
              bool abInitiallyDisable, bool abTransient,
              class TESObjectREFR *apAttachParent) throw();
#include "BSPointerHandle.h"
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
class ExtraDataList {
public:
  ObjectRefHandle GetContainerReferenceHandle() const throw();
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  explicit NiPointer(const ObjectRefHandle &handle) throw();
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  NiPointer &operator=(T *obj) throw() {
    if (m_pObject != obj) {
      T *old = m_pObject;
      if (obj)
        obj->IncRefCount();
      m_pObject = obj;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(const NiPointer &rhs) throw() {
    if (m_pObject != rhs.m_pObject) {
      T *old = m_pObject;
      if (rhs.m_pObject)
        rhs.m_pObject->IncRefCount();
      m_pObject = rhs.m_pObject;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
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
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefHandles;
template <class T>
inline NiPointer<T>::NiPointer(const ObjectRefHandle &handle) throw()
    : m_pObject(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                     *this);
}
namespace GameScript {
class RefrOrInventoryObj {
public:
  TESObjectREFR *pRef;
  TESObjectREFR *pContainer;
  unsigned short usUniqueID;
};
// src: PC_PDB_2019 0x14140b0e0
TESObjectREFR *mem_ObjectReference_PlaceAtMe(
    BSScript::IVirtualMachine *apVM, unsigned auiStackID,
    RefrOrInventoryObj *apSelf, TESForm *object, unsigned arg2,
    bool arg3, bool arg4, bool arg5) {
  TESObjectREFR *result = 0;
  if (!object) {
    apVM->PostError("Cannot place a None object", auiStackID);
  } else if (arg2) {
    ObjectRefHandle handle;
    handle.iBits = BSUntypedPointerHandle_21_5_hNull;
    NiPointer<TESObjectREFR> spplaceatref(handle);
    unsigned short level;
    if (apSelf->pRef) {
      spplaceatref = NiPointer<TESObjectREFR>(
          apSelf->pRef->spExtraList.pPtr->GetContainerReferenceHandle());
      if (!spplaceatref.m_pObject)
        spplaceatref = apSelf->pRef;
      level = TESObjectREFR_GetCalcLevel(apSelf->pRef);
    } else {
      spplaceatref = apSelf->pContainer;
      level = TESObjectREFR_GetCalcLevel(spplaceatref.m_pObject);
    }

    TESObjectREFR *place = spplaceatref.m_pObject;
    TESObjectCELL *cell = place->pParentCell;
    result = GameScript_PlaceAtMeHelper(place->data.Location, place->data.Angle, cell,
                           TESObjectREFR_GetWorldSpace(place), *object, arg2, level,
                           arg3, arg4, arg5, 0);
  }
  return result;
}
} // namespace GameScript
