#include "NiRefObject.h"
#include "TESForm.h"
#include "types/BGSScene.h"
#include "types/ActorMover.h"

class BSHandleRefObject : public NiRefObject {
public:
  virtual ~BSHandleRefObject();
  void Release() throw() {
    unsigned count =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 1023))
      DeleteThis();
  }
};
class Actor;
class NiAVObject;
struct ReferenceMethods {
  void *formAndRefMethods[92];
  BGSScene *(*GetCurrentScene)(const TESObjectREFR *) throw();
  void *refMethods[140 - 93];
  NiAVObject *(*Get3D)(const TESObjectREFR *) throw();
  void *actorMethods[254 - 141];
  bool (*IsInCombat)(const Actor *) throw();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0xe0 - 0x30];
  TESForm *pObjectReference;
  const ReferenceMethods &Methods() const {
    return **reinterpret_cast<const ReferenceMethods *const *>(this);
  }
  bool IsFurniture() const throw();
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  template <class H> explicit NiPointer(const H &handle);
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->Release();
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  void Set(T *value) throw() {
    T *old = m_pObject;
    if (old != value) {
      if (value)
        value->IncRefCount();
      m_pObject = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) throw() { value = rhs.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.m_pObject->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.m_pObject != 0;
  }
};

class TESRace {
public:
  char raceData[0x1a0];
  unsigned iFlags;
};
struct ActorState {
  enum StateFlagBit { HeadTrackRotation = 20 };
  struct VirtualFunctions {
    void *movementQueries[36];
    int (*DoGetSitSleepState)(const ActorState *) throw();
  } *methods;
  unsigned movementFlags;
  unsigned stateFlags;
};
enum PACK_LOC_TYPE {};
class PackageLocation {
public:
  TESObjectREFR *GetLocReference() const throw();
  PACK_LOC_TYPE GetLocType() const throw();
};
class TESPackage : public TESForm {
public:
  unsigned iPackFlags;
  signed char cPackType;
  char data[0x38 - 0x25];
  PackageLocation *pPackLoc;
  PackageLocation *GetPackageSecondLocation() throw();
};
class AIProcess {
public:
  enum HEAD_TRACK_TYPE {};
  char processData[0x20];
  TESPackage *pCurrentPackage;
  bool IsPCapLineFired() const throw();
  HEAD_TRACK_TYPE GetCurrentHeadTrackType() const throw();
  ObjectRefHandle GetCurrentHeadTrackTarget() const throw();
  ObjectRefHandle GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE) const throw();
};
extern bool AIProcess_GetSkipVoiceEndIdleStop(const AIProcess *) throw();
enum DETECTION_PRIORITY {};
class Actor : public TESObjectREFR {
public:
  char actorComponents[0x128 - sizeof(TESObjectREFR)];
  ActorState state;
  char actorData[0x300 - 0x138];
  AIProcess *currentProcess;
  char processData[0x418 - 0x308];
  TESRace *pRace;
  char raceFlags[0x43c - 0x420];
  unsigned uiFlags;
  ActorMover *GetCurrentActorMover() const throw();
  bool IsSneaking() const throw();
  bool GetMoving() const throw();
  int RequestDetectionLevel(Actor *, DETECTION_PRIORITY) throw();
  bool ShouldRotateToTrack() throw();
};
extern Actor *pPlayer_2, *TESObjectREFR_pPlayerRefr;

class NiRTTI;
extern NiRTTI NiFloatExtraDataController_ms_RTTI, NiBlendFloatInterpolator_ms_RTTI;

class NiInterpolator {
public:
  struct Functions {
    void *refMethods[2];
    const NiRTTI *(*GetRTTI)(const NiInterpolator *) throw();
  } *methods;
  char interpolationData[0x48 - 8];
  float angle;
};
class NiTimeController {
public:
  struct Functions {
    void *controllerMethods[54];
    NiInterpolator *(*GetInterpolator)(NiTimeController *,
                                       unsigned short) throw();
  } *methods;
};
class NiObjectNET {
public:
  NiTimeController *GetController(const NiRTTI *) const throw();
};
class NiAVObject : public NiObjectNET {};
namespace BGSBodyPartDefs {
enum LIMB_ENUM { Head = 1 };
}
namespace ActorUtils {
NiAVObject *GetBodyPart3D(const Actor &, const BGSBodyPartDefs::LIMB_ENUM &,
                          bool, bool) throw();
}
inline bool HasBit(unsigned flags, unsigned bit) {
  return ((flags >> bit) & 1) != 0;
}
template <class T>
template <class H>
NiPointer<T>::NiPointer(const H &handle) : m_pObject(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                     *this);
}
// src: PC_PDB_2019 0x140db9930
bool Actor::ShouldRotateToTrack() throw() {
  if (!HasBit(state.stateFlags, ActorState::HeadTrackRotation))
    return false;
  if (AIProcess_GetSkipVoiceEndIdleStop(currentProcess) || !currentProcess->IsPCapLineFired() ||
      this == TESObjectREFR_pPlayerRefr)
    return false;
  if (Methods().GetCurrentScene(this) && !HasBit(uiFlags, 22) &&
      currentProcess->GetCurrentHeadTrackType() != 5)
    return false;
  if (!Methods().Get3D(this) || HasBit(pRace->iFlags, 12) ||
      state.methods->DoGetSitSleepState(&state) ||
      !currentProcess->GetCurrentHeadTrackTarget().value)
    return false;
  if (NiPointer<TESObjectREFR>(currentProcess->GetCurrentHeadTrackTarget())
          .m_pObject == this)
    return false;
  if (GetCurrentActorMover()->IsPathing())
    return false;
  if (Methods().IsInCombat(this))
    return false;
  NiPointer<TESObjectREFR> spref(currentProcess->GetCurrentHeadTrackTarget());
  if (currentProcess->GetCurrentHeadTrackType()) {
    TESObjectREFR *target = spref.m_pObject;
    NiAVObject *head =
        ActorUtils::GetBodyPart3D(*this, BGSBodyPartDefs::Head, false, false);
    if (head) {
      NiTimeController *controller = head->GetController(&NiFloatExtraDataController_ms_RTTI);
      if (controller) {
        NiInterpolator *interpolator =
            controller->methods->GetInterpolator(controller, 0);
        if (interpolator &&
            interpolator->methods->GetRTTI(interpolator) == &NiBlendFloatInterpolator_ms_RTTI &&
            interpolator->angle >= 90.0f)
          return false;
      }
    }
    if (pPlayer_2->IsSneaking() && target == pPlayer_2 &&
        RequestDetectionLevel(pPlayer_2,
                              static_cast<DETECTION_PRIORITY>(3)) <= 0)
      return false;
    TESPackage *package = currentProcess->pCurrentPackage;
    if (package) {
      switch (package->cPackType) {

      case 6:
      case 13:
      case 14: {
        if (currentProcess
                ->GetCurrentHeadTrackTarget(
                    static_cast<AIProcess::HEAD_TRACK_TYPE>(5))
                .value)
          return true;
        TESObjectREFR *location =
            package->pPackLoc ? package->pPackLoc->GetLocReference() : 0;
        if (!location && package->GetPackageSecondLocation())
          location = package->GetPackageSecondLocation()->GetLocReference();
        if (location) {
          if (location->pObjectReference->IsHeadingMarker() ||
              (package->pPackLoc && package->pPackLoc->GetLocType() == 3) ||
              target->IsFurniture())
            return false;
          GetCurrentActorMover();
        }
        break;
      }
      case 8:
      case 15:
      case 16:
      case 20:
      case 28:
      case 32:
        return false;
      case 0:
      case 2:
      case 5:
        if (currentProcess && GetMoving())
          return false;
        break;
      }
    }
    return true;
  }
  return false;
}
