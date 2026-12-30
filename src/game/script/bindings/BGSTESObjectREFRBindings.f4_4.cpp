// Functions of game/script/bindings/BGSTESObjectREFRBindings in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSExtraData.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSScript_IVirtualMachine.h"
#include "NiTransform.h"
#include "NiPointer.h"

// @f4 0x1414101d0  game/script/bindings/BGSTESObjectREFRBindings.cpp:8956
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern const char str_Failed_to_setup_moving_reference_because[];
extern const char str_Failed_to_setup_moving_reference[33];
// PostErrorToLogger receives the message by array reference and the VM in the first argument.
extern void BSScript_IVirtualMachine_PostErrorToLogger_char_33_uint(const BSScript::IVirtualMachine *self, const char (&aMessage)[33],
                          unsigned aStackID, BSScript::ErrorLogger::Severity aSeverity);

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// The rotation and translation come from the same world transform.
class NiAVObject : public NiRefObject {
public:
  char sceneState[0x60];
  NiTransform m_world;
};

// Get3D occupies slot 140 in the reference's primary table.
struct RefMethods {
  void *beforeGet3D[140];
  NiAVObject *(*Get3D)(TESObjectREFR *);
};

static inline NiAVObject *Get3D(TESObjectREFR *ref) {
  return (*reinterpret_cast<const RefMethods *const *>(ref))->Get3D(ref);
}

extern void *operator_new(unsigned __int64 aSize);  // operator new
class ExtraRefrPath : public BSExtraData {
public:
  ExtraRefrPath();
  void SetupSpline(const NiPoint3 &arStartPos, const NiPoint3 &arStartEuler, const NiPoint3 &arGoalPos,
                   const NiPoint3 &arGoalEuler, float afTangentMagnitude, float afSpeed, float afMaxRotSpeed);
  static void *operator new(size_t size) { return operator_new(size); }
  char pathState[0x58];
};

// GetHandle returns a handle by value. Its hidden result pointer follows the receiver in RDX.
extern void TESObjectREFR_GetHandle(TESObjectREFR *self, ObjectRefHandle *out);
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut);
// These member calls pass the receiver first. The shared layouts omit their declarations.
extern BSExtraData *TESObjectREFR_GetExtraData(const TESObjectREFR *self, unsigned char aType);  // TESObjectREFR::GetExtraData
extern BSExtraData *ExtraDataList_AddExtra(ExtraDataList *self, BSExtraData *apExtra);       // ExtraDataList::AddExtra
extern bool ExtraDataList_RemoveExtra_uchar(ExtraDataList *self, unsigned char acType);               // ExtraDataList::RemoveExtra
extern NiAVObject *BSUtilities_GetObjectByName(NiAVObject *apScene, const BSFixedString &aName, bool bTestScenegraph, bool abDefer);
extern void TESObjectCELL_QueueMovingRefOperation(TESObjectREFR *apRef, bool abAdd);  // TESObjectCELL::QueueMovingRefOperation
// SendTranslationEvent takes the translation event enum as a 32-bit second argument.
extern void TESObjectREFR_Events_SendTranslationEvent(const NiPointer<TESObjectREFR> &aspRef, int aeType);  // SendTranslationEvent
// The angular speed conversion reads the global radians per degree.
extern float DEG_TO_RAD_BGSTESObjectREFRBindings;

namespace GameScript {
namespace {
// src: PC_PDB_2019 0x1414101d0
void mem_ObjectReference_SplineTranslateToRefNode(BSScript::IVirtualMachine *apVM, unsigned auiStackID,
                                                  TESObjectREFR *apSelf, TESObjectREFR *arg1,
                                                  const BSFixedString &arg2, float arg3, float arg4,
                                                  float arg5) {
  TESObjectCELL *pCell = apSelf->pParentCell;
  NiPointer<NiAVObject> spself3D(Get3D(apSelf));
  ObjectRefHandle hself;
  TESObjectREFR_GetHandle(apSelf, &hself);
  NiPointer<TESObjectREFR> spself;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hself, spself);

  if (pCell && spself3D && arg1 && Get3D(arg1)) {
    ExtraRefrPath *pPath = static_cast<ExtraRefrPath *>(TESObjectREFR_GetExtraData(apSelf, 0xa1));
    if (!pPath) {
      pPath = new ExtraRefrPath;
      ExtraDataList_AddExtra(apSelf->spExtraList.pPtr, pPath);
      apSelf->AddChange(0x80000000);
    }

    NiPointer<NiAVObject> sptarget3D(Get3D(arg1));
    NiPointer<NiAVObject> spnode(BSUtilities_GetObjectByName(sptarget3D, arg2, true, true));
    const bool found = spnode != 0;
    if (found) {
      NiPoint3 eulerAngles;
      const NiTransform &world = spnode->m_world;
      world.m_Rotate.ToEulerAnglesXYZ(eulerAngles.x, eulerAngles.y, eulerAngles.z);
      pPath->SetupSpline(apSelf->data.Location, apSelf->data.Angle, world.m_Translate, eulerAngles, arg3,
                         arg4, DEG_TO_RAD_BGSTESObjectREFRBindings * arg5);
      TESObjectCELL_QueueMovingRefOperation(apSelf, true);
    }
    if (!found) {
      BSScript_IVirtualMachine_PostErrorToLogger_char_33_uint(apVM, str_Failed_to_setup_moving_reference, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
      TESObjectREFR_Events_SendTranslationEvent(spself, 0);
      ExtraDataList_RemoveExtra_uchar(apSelf->spExtraList.pPtr, 0xa1);
    }
  } else {
    {
      BSScript::Internal::CachedErrorMessageImpl<const char *> error(str_Failed_to_setup_moving_reference_because);
      apVM->PostCachedErrorToLogger(error, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
    TESObjectREFR_Events_SendTranslationEvent(spself, 0);
  }
}
}
}
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
