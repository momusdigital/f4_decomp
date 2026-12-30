#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSPointerHandle.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSScript_IVirtualMachine.h"
#include "TESObjectREFR.h"
#include <string.h>
#include <utility>
#include "shared/HandleManager.h"
#include "shared/BSPointerHandleManagerInterface.h"

namespace BSScript {
static __forceinline void PostError(IVirtualMachine *vm, const char *text,
                                    unsigned stackID) {
  Internal::CachedErrorMessageImpl<const char *> error(text);
  vm->PostCachedErrorToLogger(error, stackID, ErrorLogger::ERR_ERROR);
}
class Variable {
public:
  Variable() {
    VarType.uData = 0;
    // The raw type occupies the low half of the type descriptor.
    TypeInfo::RawType none = static_cast<TypeInfo::RawType>(0);
    memcpy(&VarType.uData, &none, sizeof(none));
    uiValue = 0;
  }
  ~Variable() { Cleanup(); }
  Variable &operator=(Variable &&rhs) {
    std::swap(rhs.VarType, VarType);
    std::swap(rhs.uiValue, uiValue);
    return *this;
  }
  TypeInfo VarType;
  unsigned __int64 uiValue;

private:
  void Cleanup();
};
} // namespace BSScript

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull; // the null handle

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle &aHandle,
                          NiPointer<TESObjectREFR> &spSmartPointerOut);
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
public:
  BSPointerHandleSmartPointer() {
    RefHandle hNull;
    hNull.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hNull, *this);
  }
};
typedef BSPointerHandleSmartPointer<
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>
    RefSmartPointer;

extern TESForm *TESForm_GetFormByNumericID(unsigned int aiSearchID);

extern void GameScript_DropRefIfNecessary(TESObjectREFR &aObjOrContainer,
                          unsigned short aUniqueID,
                          RefSmartPointer &arspObjInWorld);
extern bool GameScript_IsRefLoadedOrWontLoad(TESObjectREFR &aObj);
namespace GameScript {
void LogFormError(const TESForm *apFormOrContainer, unsigned short aUniqueID,
                  const char *apError, BSScript::IVirtualMachine *apVM,
                  unsigned int aStackID,
                  BSScript::ErrorLogger::Severity aSeverity);
namespace {

class MoveToBaseFunctor {
public:
  virtual ~MoveToBaseFunctor();
  virtual BSScript::Variable operator()();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual BSScript::Variable MakeResult(TESObjectREFR *apRef);
  unsigned uiRefCount;
  unsigned uiStackID;
  BSScript::IVirtualMachine *pVM;
  unsigned uiObjectID;
  unsigned short usUniqueID;
  bool bDone;
};

// src: PC_PDB_2019 0x1413fec20
BSScript::Variable MoveToBaseFunctor::operator()() {
  BSScript::Variable kResult;
  TESForm *pform = TESForm_GetFormByNumericID(uiObjectID);
  TESObjectREFR *pobj = pform ? pform->IsReference() : 0;
  if (pobj) {
    RefSmartPointer spinWorldRef;
    GameScript_DropRefIfNecessary(*pobj, usUniqueID, spinWorldRef);
    TESObjectREFR *pWorld = spinWorldRef.ptr;
    if (pWorld) {
      // The drop transfers one reference when it returns a world object.
      struct WorldRef {
        TESObjectREFR &object;
        ~WorldRef() { object.DecRefCount(); }
      } owner = {*pWorld};
      uiObjectID = pWorld->iFormID;
      usUniqueID = 0;
      if (GameScript_IsRefLoadedOrWontLoad(*pWorld)) {
        bDone = true;
        kResult = MakeResult(pWorld);
      }
    } else {
      LogFormError(pform, usUniqueID,
                   "failed to drop the object, it will not be moved", pVM,
                   uiStackID, BSScript::ErrorLogger::ERR_ERROR);
      bDone = true;
    }
  } else {
    BSScript::PostError(pVM, "Cannot move a None object", uiStackID);
    bDone = true;
  }
  return kResult;
}

} // namespace
} // namespace GameScript
