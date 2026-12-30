// Functions of game/ai/movement/PlayerControls in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>
#include "shared/InputEvent.h"
#include "BSTEventSink.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "types/MenuOpenCloseEvent.h"
#include "types/UserEventEnabledEvent.h"
#include "types/IMovementPlayerControls.h"
#include "types/MenuModeChangeEvent.h"
#include "types/TESFurnitureEvent.h"
#include "types/QuickContainerStateEvent.h"
#include "types/BSInputEnableManager.h"
#include "types/PlayerControls.h"

// @f4 0x140f42370  game/ai/movement/PlayerControls.cpp:237
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PlayerControls_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

class PlayerControls;
class BSInputEventReceiver {
public:
  virtual void PerformInputProcessing(const InputEvent *) = 0;
  unsigned uiCurrInputTimeCount;
  BSInputEventReceiver() : uiCurrInputTimeCount(~0u) {}
};
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSource {
public:
  char sinkStorage[0x58];
  void RegisterSink(BSTEventSink<E> *);
};
extern PlayerControls *BSTSingletonSDMBase_pinstanceS_PlayerControls;
template <class T> struct BSTSingletonSDM {
  char cPadding;
  BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_PlayerControls = static_cast<T *>(this); }
};
namespace BSSpring {
template <class T> struct SpringState {
  T value, velocity;
  float time;
};
} // namespace BSSpring
class PlayerControlsData {
public:
  PlayerControlsData();
  NiPoint2 MoveInputVec, LookInputVec, LookInputVecNormalized, PrevMoveVec,
      PrevLookVec;
  BSSpring::SpringState<NiPoint3> RotationSpeedSpring;
  bool bAutoMove, bRunning, bTogglePOV, bVanityModeEnabled, bCheckHeldStates,
      bSetupHeldStatesForRelease;
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
class UI {
public:
  char singleton[0x18];
  BSTEventSource<MenuOpenCloseEvent> openClose;
  BSTEventSource<MenuModeChangeEvent> menuMode;
};
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern void TESObjectREFR_Events_RegisterForFurniture(BSTEventSink<TESFurnitureEvent> *);
extern BSInputEnableManager *BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
class BSTGlobalEvent {
public:
  char state[0x10];
  struct KillSDMEventSource {
  } killSource;
  template <class E> class EventSource {
  public:
    EventSource(void *);
    char singletonState[0x10];
    BSTEventSource<E> source;
  };
};
typedef BSTGlobalEvent::EventSource<QuickContainerStateEvent> QuickEventSource;
extern BSTGlobalEvent *BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern QuickEventSource *BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent;
extern
    __declspec(align(8)) unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateEvent[sizeof(QuickEventSource)];
extern bool bAlwaysRunByDefault_G_uValue_str;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
class PlayerInputHandler;
class HeldStateHandler;
class PlayerControls : public BSInputEventReceiver,
                       public BSTEventSink<MenuOpenCloseEvent>,
                       public BSTEventSink<MenuModeChangeEvent>,
                       public BSTSingletonSDM<PlayerControls>,
                       public BSTEventSink<TESFurnitureEvent>,
                       public BSTEventSink<UserEventEnabledEvent>,
                       public IMovementPlayerControls,
                       public BSTEventSink<QuickContainerStateEvent> {
public:
  PlayerControls() throw();
  virtual ~PlayerControls();
  virtual void PerformInputProcessing(const InputEvent *);
  virtual BSEventNotifyControl
  ProcessEvent(const MenuOpenCloseEvent &,
               BSTEventSource<MenuOpenCloseEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const MenuModeChangeEvent &,
               BSTEventSource<MenuModeChangeEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const TESFurnitureEvent &, BSTEventSource<TESFurnitureEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const UserEventEnabledEvent &,
               BSTEventSource<UserEventEnabledEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const QuickContainerStateEvent &,
               BSTEventSource<QuickContainerStateEvent> *);
  void LoadControlGraph(int);

private:
  void RegisterHandlers();
  PlayerControlsData Data;
  BSTArray<PlayerInputHandler *> HandlersA;
  BSTArray<HeldStateHandler *> HeldStateHandlersA;
  unsigned uiTopGraphPoint[3];
  float pfGraphPointsA[3][10][2];
  BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>
      ActionInterestedActorA;
  struct ActorLock : BSSpinLock {
    ActorLock() {
      owningThread = 0;
      lockCount = 0;
    }
  } ActorArraySpinLock;
  class MovementHandler *pMovementHandler;
  class LookHandler *pLookHandler;
  class SprintHandler *pSprintHandler;
  class ReadyWeaponHandler *pReadyWeaponHandler;
  class AutoMoveHandler *pAutoMoveHandler;
  class ToggleRunHandler *pToggleRunHandler;
  class ActivateHandler *pActivateHandler;
  class JumpHandler *pJumpHandler;
  class AttackBlockHandler *pAttackHandler;
  class RunHandler *pRunHandler;
  class SneakHandler *pSneakHandler;
  class TogglePOVHandler *pTogglePOVHandler;
  class MeleeThrowHandler *pMeleeThrowHandler;
  class GrabRotationHandler *pGrabRotationHandler;
  bool bNotifyingHandlers;
  bool bBlockPlayerInput;
  float CameraAutoRotationX;
  float CameraAutoRotationY;
};

// src: PC_PDB_2019 0x140f42370
PlayerControls::PlayerControls() throw()
    : pMovementHandler(0), pLookHandler(0), pSprintHandler(0),
      pReadyWeaponHandler(0), pAutoMoveHandler(0), pToggleRunHandler(0),
      pActivateHandler(0), pJumpHandler(0), pAttackHandler(0), pRunHandler(0),
      pSneakHandler(0), pTogglePOVHandler(0), pMeleeThrowHandler(0),
      pGrabRotationHandler(0), bNotifyingHandlers(0), bBlockPlayerInput(0),
      CameraAutoRotationX(0), CameraAutoRotationY(0) {

  BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->openClose.RegisterSink(this);
  BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->menuMode.RegisterSink(this);
  TESObjectREFR_Events_RegisterForFurniture(this);
  BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->RegisterForUserEventEnabled(this);
  if (!BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent)
    BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent =
        new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateEvent) QuickEventSource(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->killSource);
  BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent->source.RegisterSink(this);
  RegisterHandlers();
  LoadControlGraph(::PlayerControls::LG_LOOKING);
  LoadControlGraph(::PlayerControls::LG_MOVEMENT_FIRST);
  LoadControlGraph(::PlayerControls::LG_MOVEMENT_THIRD);
  Data.bRunning = bAlwaysRunByDefault_G_uValue_str;
}
}   // namespace ns_PlayerControls_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
