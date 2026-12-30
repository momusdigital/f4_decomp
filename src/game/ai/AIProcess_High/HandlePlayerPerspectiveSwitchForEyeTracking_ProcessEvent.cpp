#include "Actor.h"
#include "BSFixedString.h"
#include "shared/HandleManager.h"
#include "AIProcess.h"
#include "BSFaceGenAnimationData.h"
#include "NiPoint2.h"
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  ~NiPointer() {
    T *held = m_pObject;
    if (held)
      held->DecRefCount();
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

struct HandleEntry {
  unsigned int iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) {
    if (aHandle.iBits) {
      unsigned int uiIndex = aHandle.iBits & 0x1fffff;
      unsigned int uiAge = aHandle.iBits & 0x3e00000;
      HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
      spSmartPointerOut = static_cast<T *>(rEntry.pObject);
      if (!(rEntry.iHandleEntryBits & 0x4000000) ||
          (rEntry.iHandleEntryBits & 0x3e00000) != uiAge ||
          (spSmartPointerOut->BSHandleRefObject::GetRefCount() >> 11) !=
              uiIndex) {
        spSmartPointerOut = 0;
      }
    } else
      spSmartPointerOut = 0;
    return spSmartPointerOut.m_pObject != 0;
  }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class NiAVObject : public NiRefObject {};
class NiCamera : public NiAVObject {};
struct HighProcessData {
  char processState[0x26c];
  unsigned uiEyeTrackHandle;
};
class BGSHeadPart {
public:
  char headPartData[0x170];
  BSFixedString partName;
};
class PlayerCameraData {
public:
  char cameraState[0x140];
  NiCamera *camera;
};
extern PlayerCameraData *Main_spWorldRoot;
extern Actor *pPlayer_2;
extern const unsigned EyeTrackingService_uiInvalidEyeHandleC;
struct ReferenceMethods {
  void *beforeGet3D[139];
  NiAVObject *(*get3D)(const Actor *, bool);
  static NiAVObject *Get3D(Actor *actor, bool firstPerson) {
    return (*reinterpret_cast<const ReferenceMethods *const *>(actor))
        ->get3D(actor, firstPerson);
  }
};
class TESNPC;
extern void EyeTrackingService_RemoveEyeTarget(unsigned &, NiPoint2 *) throw();
extern BSFaceGenAnimationData *AIProcess_GetFaceAnimationData(AIProcess *, Actor &) throw();
extern void SetupEyeTrackingTarget(HighProcessData &, const Actor *, NiAVObject *,
                          BSFaceGenAnimationData *) throw();
extern TESNPC *Actor_GetNPC(const Actor *) throw();
extern BGSHeadPart *TESNPC_GetHeadPart_2(TESNPC *, int) throw();
extern NiAVObject *BSUtilities_GetObjectByName(NiAVObject *, const BSFixedString &, bool,
                                 bool) throw();
extern void EyeTrackingService_ChangePlayersEye(const NiPointer<NiAVObject> &,
                          const NiPointer<NiAVObject> &) throw();
extern void FindActorEyeObject(const Actor *, NiPointer<NiAVObject> &) throw();
extern void EyeTrackingService_ChangeEyeTarget(unsigned, const NiPointer<NiAVObject> &) throw();
inline void ResetEyes(AIProcess *process, Actor *actor) {
  if (process->pHigh) {
    if (process->pHigh->uiEyeTrackHandle != EyeTrackingService_uiInvalidEyeHandleC)
      EyeTrackingService_RemoveEyeTarget(process->pHigh->uiEyeTrackHandle, 0);
    SetupEyeTrackingTarget(*process->pHigh, actor, 0, AIProcess_GetFaceAnimationData(process, *actor));
  }
}
namespace FirstThirdPersonSwitch {
struct Event {
  unsigned perspective;
};
} // namespace FirstThirdPersonSwitch
enum BSEventNotifyControl { kContinue };
namespace {
class HandlePlayerPerspectiveSwitchForEyeTracking {
public:
  virtual BSEventNotifyControl
  ProcessEvent(const FirstThirdPersonSwitch::Event &,
               BSTEventSource<FirstThirdPersonSwitch::Event> *) throw();
};
// src: PC_PDB_2019 0x140e6d030
BSEventNotifyControl HandlePlayerPerspectiveSwitchForEyeTracking::ProcessEvent(
    const FirstThirdPersonSwitch::Event &arEvent,
    BSTEventSource<FirstThirdPersonSwitch::Event> *) throw() {
  if (pPlayer_2) {
    AIProcess *process = pPlayer_2->pCurrentProcess;
    ResetEyes(process, pPlayer_2);
    NiPointer<NiAVObject> spCamera(Main_spWorldRoot->camera);
    NiPointer<NiAVObject> sp3rdPersonEye;
    BGSHeadPart *eyes = TESNPC_GetHeadPart_2(Actor_GetNPC(pPlayer_2), 2);
    if (eyes)
      sp3rdPersonEye =
          BSUtilities_GetObjectByName(ReferenceMethods::Get3D(pPlayer_2, false),
                        eyes->partName, true, true);
    if (!arEvent.perspective) {
      EyeTrackingService_ChangePlayersEye(spCamera, sp3rdPersonEye);
      ObjectRefHandle handle = pPlayer_2->hDialogueItemTarget;
      NiPointer<TESObjectREFR> spdialogueTarget;
      BSPointerHandleManagerInterface<
          TESObjectREFR, HandleManager>::GetSmartPointer(handle,
                                                         spdialogueTarget);
      if (spdialogueTarget) {
        Actor *dialogueActor =
            spdialogueTarget->cFormType == 0x41
                ? static_cast<Actor *>(spdialogueTarget.m_pObject)
                : 0;
        NiPointer<NiAVObject> speyeTarget;
        FindActorEyeObject(dialogueActor, speyeTarget);
        if (speyeTarget)
          EyeTrackingService_ChangeEyeTarget(process->pHigh ? process->pHigh->uiEyeTrackHandle
                                       : EyeTrackingService_uiInvalidEyeHandleC,
                        speyeTarget);
      }
    } else
      EyeTrackingService_ChangePlayersEye(sp3rdPersonEye, spCamera);
  }
  return kContinue;
}
} // namespace
