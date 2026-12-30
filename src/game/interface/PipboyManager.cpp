// Functions of game/interface/PipboyManager in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <type_traits>
#include "TESForm.h"
#include <intrin.h>
#include <stdlib.h>
#include "BSFixedString.h"
#include <cstdint>
#include <stdint.h>
#include "NiPoint3.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTPoint2.h"
#include "shared/Form.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "BSTEventSink.h"
#include "BSSoundHandle.h"
#include "BSPointerHandle.h"
#include "BSTEventSource.h"
#include "BSHandleRefObject.h"
#include "shared/BSInputEventUser.h"
#include "shared/BSTPointDefaultOps.h"
#include "TESObjectREFR.h"
#include "fields/PipboyManager.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/PlayerCamera.h"
#include "BSTSingletonSDM.h"
#include "NiPointer.h"
#include "types/BSTriShape.h"
#include "types/PipboyRadioController.h"
#include "shared/BSISoundDescriptor.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BSAudioManager.h"
#include "types/BSInputDeviceManager.h"
#include "types/MenuCursor.h"
#include "types/IsPipboyActiveEvent.h"
#include "types/BSShaderProperty.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/BSVisit.h"
#include "enums/DEFAULT_OBJECT.h"
#include "enums/Interface3D.h"
#include "enums/UI_DEPTH_PRIORITY.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "types/ActionInput.h"

// @f4 0x140c1ecc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyManager_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyManager_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyManager_lambda_3917b636_operator_call

// @f4 0x140c1ed10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyManager_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyManager_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PipboyManager_lambda_4b841932_operator_call

// @f4 0x140c1ed60  game/interface/PipboyManager.cpp:203
namespace ns_PipboyManager_ctor {

class BSInputEventUser {
public:
  BSInputEventUser() : bInputEventHandlingEnabled(true) {}
  virtual ~BSInputEventUser();
  bool bInputEventHandlingEnabled;
};

class PipboyManager;
extern PipboyManager *BSTSingletonSDMBase_pinstanceS_PipboyManager;
struct BSTSingletonSDMOpStaticBuffer;
template <class T, class Buffer> class BSTSingletonSDM {
public:
  BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_PipboyManager = static_cast<T *>(this); }
  char pad;
};

class BSSoundHandle {
public:
  BSSoundHandle() : uiID(0xffffffff), bAssumeSuccess(false), eState(0) {}
  unsigned int uiID;
  bool bAssumeSuccess;
  unsigned char eState;
};

extern float BSTPoint2_float_BSTPointDefaultOps_float_ZERO, BSTPoint2_float_BSTPointDefaultOps_float_ZERO_y;
template <class T> struct BSTPointDefaultOps;
template <class T, class Ops> class BSTPoint2 {
public:
  BSTPoint2() : x(BSTPoint2_float_BSTPointDefaultOps_float_ZERO), y(BSTPoint2_float_BSTPointDefaultOps_float_ZERO_y) {}
  T x, y;
};

class BSTriShape;
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  T *m_pObject;
};

class Inventory3DManager {
public:
  Inventory3DManager() throw();
  char data[0x140];
};
class BGSNote;
class BGSTerminal;
class TESBoundObject;
class BSFixedString {
public:
  BSFixedString() throw();
  void *data;
};
class PipboyRadioController {
public:
  PipboyRadioController() throw();
  unsigned int data;
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;
class TESObjectREFR;
template <class T> class BSPointerHandle {
public:
  BSPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
  unsigned int uiHandle;
};

extern void InventoryInterface_Handle_ctor_uint(void *self, const void *arOther) throw();
extern const unsigned int InventoryInterface_Handle_INVALID_HANDLE;
namespace InventoryInterface {
class Handle {
public:
  __forceinline Handle() throw() { InventoryInterface_Handle_ctor_uint(this, &InventoryInterface_Handle_INVALID_HANDLE); }
  unsigned int id;
};
}

template <class T> class BSTValueRequestEvent {};
class IsPipboyActiveEvent;
template <class T> class BSTEventSource;
extern void BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_RegisterSink(BSTEventSource<BSTValueRequestEvent<IsPipboyActiveEvent> > *self, BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *pSink) throw();
extern char *BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char *BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_IsPipboyActiveEvent[];
extern char *BSTGlobalEvent_EventSource_BSTValueRequestEvent_IsPipboyActiveEvent_ctor(void *apBuffer, void *apData) throw();

template <class T> class BSTOptional {
public:
  BSTOptional() : value(false), engaged(true) {}
  T value;
  bool engaged;
};

template <class T> class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> > {
public:
  BSTOptional<bool> optionalValue;
  struct EventLock : BSSpinLock {
    EventLock() {
      owningThread = 0;
      lockCount = 0;
    }
  } dataLock;
  BSTValueEventSource() throw();
  void BroadcastEvent() throw();
};
template <>
__forceinline BSTValueEventSource<IsPipboyActiveEvent>::BSTValueEventSource() throw() {
  if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent)
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent = BSTGlobalEvent_EventSource_BSTValueRequestEvent_IsPipboyActiveEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_IsPipboyActiveEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 16);
  BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_RegisterSink(reinterpret_cast<BSTEventSource<BSTValueRequestEvent<IsPipboyActiveEvent> > *>(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent + 16), this);
  BroadcastEvent();
}

class PipboyManager : public BSTSingletonSDM<PipboyManager, BSTSingletonSDMOpStaticBuffer>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSInputEventUser {
public:
  enum LOWER_REASON { NONE = 0 };
  PipboyManager();
  virtual ~PipboyManager();
  BSSoundHandle hPipboyHumSound;
  BSTPoint2<float, BSTPointDefaultOps<float> > InputVector;
  BSTPoint2<float, BSTPointDefaultOps<float> > NewInput;
  NiPointer<BSTriShape> spDebugModeGeom;
  Inventory3DManager _3DModelManager;
  BGSNote *pHolotapeToLoad;
  BGSTerminal *pTerminalToLoad;
  BSFixedString strMenuToOpen;
  BSFixedString strOpenAnimEvent;
  BSFixedString strCloseAnimEvent;
  LOWER_REASON eLoweringReason;
  PipboyRadioController RadioController;
  TESBoundObject *pItemAnimOnClose;
  BSPointerHandle<TESObjectREFR> FastTravelLocation;
  InventoryInterface::Handle hInspectRequestItem;
  unsigned int InspectRequestStack;
  bool bPipboyExamineMode;
  bool bPipboyExamineDirtyFlag;
  bool bPipboyOpening;
  bool bPipboyClosing;
  BSTValueEventSource<IsPipboyActiveEvent> bPipboyActive;
  bool bIgnoreOpeningFlag;
  bool bAutoSaveOnClose;
  bool _PipboyMenuCloseQueued;
  bool _PipboyRaising;
  bool _WasMotionBlurActive;
  bool _WasPipboyLightActive;
};

// src: PC_PDB_2019 0x140c1ed60
PipboyManager::PipboyManager()
    : pHolotapeToLoad(0), pTerminalToLoad(0), eLoweringReason(NONE), pItemAnimOnClose(0), InspectRequestStack(0),
      bPipboyExamineMode(false), bPipboyExamineDirtyFlag(false), bPipboyOpening(false), bPipboyClosing(false),
      bIgnoreOpeningFlag(false), bAutoSaveOnClose(false), _PipboyMenuCloseQueued(false), _PipboyRaising(false),
      _WasMotionBlurActive(false), _WasPipboyLightActive(false) {}
}   // namespace ns_PipboyManager_ctor

// @f4 0x140c1eef0  game/interface/PipboyManager.cpp:207
namespace ns_PipboyManager_dtor {
class InputEvent;             // src: PC_PDB_2019 0x1409f5280
class ThumbstickEvent;        // src: PC_PDB_2019 0x140c20170
class MouseMoveEvent;         // src: PC_PDB_2019 0x140c20210
class ButtonEvent;            // src: PC_PDB_2019 0x14128bb50
class CharacterEvent;         // src: modding community
class CursorMoveEvent;        // src: modding community
class DeviceConnectEvent;    // src: modding community
class KinectEvent;            // src: modding community

enum BSEventNotifyControl { kContinue, kStop }; // src: reasoned from event dispatch


template <class Event>
class BSTEventSink { // src: RTTI
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) {
        return kContinue;
    }
};

class BSInputEventUser { // src: RTTI
public:
    virtual ~BSInputEventUser() {}
    virtual bool ShouldHandleEvent(const InputEvent*) { return enabled; }
    virtual void HandleEvent(const ButtonEvent*) {}
    virtual void HandleEvent(const CharacterEvent*) {}
    virtual void HandleEvent(const CursorMoveEvent*) {}
    virtual void HandleEvent(const DeviceConnectEvent*) {}
    virtual void HandleEvent(const KinectEvent*) {}
    virtual void HandleEvent(const MouseMoveEvent*) {}
    virtual void HandleEvent(const ThumbstickEvent*) {}

private:
    bool enabled; // src: modding community
};

class PipboyManager; // src: RTTI
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;

template <class T>
struct BSTSingletonSDMOpStaticBuffer { // src: RTTI
    unsigned char : 8; // The singleton base occupies one byte in the object layout.
};

template <class T, class Policy>
struct BSTSDMTraits : public Policy {}; // src: RTTI

template <class Traits>
struct BSTSingletonSDMBase : public Traits { // src: RTTI
    ~BSTSingletonSDMBase() { BSTSingletonSDMBase_pinstanceS_PipboyManager = nullptr; }
};

template <class T, template <class> class Policy>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Policy<T> > > {}; // src: RTTI

class BSFixedString { // src: PC_PDB_2019 0x141b41e60
public:
    ~BSFixedString();

private:
    const char* data; // src: modding community
};

namespace InterfaceStrings {
const BSFixedString& QPipboyMenu(); // src: PC_PDB_2019 0x14204bd30
}

namespace Interface3D {
class Renderer { // src: PC_PDB_2019 0x140ae5ca0
public:
    static Renderer* GetByName(const BSFixedString& name); // src: PC_PDB_2019 0x140ae5ca0
    void Release();                                      // src: PC_PDB_2019 0x140ae5ad0
};
}


class BSTriShape : public NiRefObject {}; // src: RTTI

template <class T>
class NiPointer { // src: PC_PDB_2019 0x140c1eef0
public:
    ~NiPointer() {
        if (!pointer) {
            return;
        }
        pointer->DecRefCount();
    }

private:
    T* pointer; // src: reasoned from the referenced object
};

class Inventory3DManager : public BSInputEventUser { // src: PC_PDB_2019 0x14128a280
public:
    virtual ~Inventory3DManager();

private:
    // src: reasoned from the manager's 320-byte extent and its input handler base
    __declspec(align(16)) std::aligned_storage<304, 8>::type modelState;
};

class BGSNote;
class BGSTerminal;
class TESBoundObject;
class TESObjectREFR;



class PipboyRadioController { // src: PC_PDB_2019 0x140c1eef0
    float targetFrequency; // src: reasoned from SetRadioStation
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle { // src: PC_PDB_2019 0x140c1eef0
    unsigned int value; // src: modding community
};


namespace InventoryInterface {
class Handle { // src: PC_PDB_2019 0x1401a3530
public:
    ~Handle();

private:
    unsigned int value; // src: reasoned from the inventory handle
};
}

class IsPipboyActiveEvent { // src: PC_PDB_2019 0x140c1eef0
public:
    typedef bool ValueType;
};

template <class Event>
class BSTValueRequestEvent; // src: RTTI

template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > { // src: PC_PDB_2019 0x140c22540
public:
    virtual ~BSTValueEventSource();

    // src: reasoned from value synchronization
    BSSpinLock& GetValueLock() const { return lock; }

    // The caller holds the value lock.
    typename Event::ValueType GetLockedValue() const { return value; } // src: reasoned from the guarded read

private:
    typename Event::ValueType value; // src: PC_PDB_2019 0x140c23040
    mutable BSSpinLock lock;         // src: reasoned from the locked value read
};

class PipboyManager
    : public BSTSingletonSDM<PipboyManager, BSTSingletonSDMOpStaticBuffer>,
      public BSTEventSink<BSAnimationGraphEvent>,
      public BSInputEventUser { // src: PC_PDB_2019 0x140c1eef0
public:
    virtual ~PipboyManager() throw();

protected:
    void StopAnimationGraphListening(); // src: PC_PDB_2019 0x140c21780
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent&,
                                             BSTEventSource<BSAnimationGraphEvent>*);
    virtual void HandleEvent(const ThumbstickEvent*);
    virtual void HandleEvent(const MouseMoveEvent*);

private:
    enum LOWER_REASON { kLowerDefault }; // src: PC_PDB_2019 0x140c1eef0
    // src: PC_PDB_2019 0x140c1eef0
    BSSoundHandle hPipboyHumSound;
    BSTPoint2<float, BSTPointDefaultOps<float> > InputVector;
    BSTPoint2<float, BSTPointDefaultOps<float> > NewInput;
    NiPointer<BSTriShape> spDebugModeGeom;
    Inventory3DManager _3DModelManager;
    BGSNote* pHolotapeToLoad;
    BGSTerminal* pTerminalToLoad;
    BSFixedString strMenuToOpen;
    BSFixedString strOpenAnimEvent;
    BSFixedString strCloseAnimEvent;
    LOWER_REASON eLoweringReason;
    PipboyRadioController RadioController;
    TESBoundObject* pItemAnimOnClose;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FastTravelLocation;
    InventoryInterface::Handle hInspectRequestItem;
    unsigned int InspectRequestStack;
    bool bPipboyExamineMode;
    bool bPipboyExamineDirtyFlag;
    bool bPipboyOpening;
    bool bPipboyClosing;
    BSTValueEventSource<IsPipboyActiveEvent> bPipboyActive;
    bool bIgnoreOpeningFlag;
    bool bAutoSaveOnClose;
    bool _PipboyMenuCloseQueued;
    bool _PipboyRaising;
    bool _WasMotionBlurActive;
    bool _WasPipboyLightActive;
};

static_assert(sizeof(PipboyManager) == 496, "PipboyManager layout");

// src: PC_PDB_2019 0x140c1eef0
PipboyManager::~PipboyManager() throw() {
    const BSFixedString& menuName = InterfaceStrings::QPipboyMenu();
    Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(menuName);
    if (renderer) {
        renderer->Release();
    }

    bool wasActive;
    {
        BSAutoLock<BSSpinLock> guard(bPipboyActive.GetValueLock());
        wasActive = bPipboyActive.GetLockedValue();
    }
    if (wasActive) {
        StopAnimationGraphListening();
    }
}
}   // namespace ns_PipboyManager_dtor

// @f4 0x140c1f010  game/interface/PipboyManager.cpp:226
namespace ns_PipboyManager_PlayPipboyOpenAnim {
void BSFixedString_ctor_char(char*, const char*);
void atexit_atonexit(char*);
void BSFixedString_operator_assign(char*, char*);
void PlayerCamera_StartPipboyMode(char*, uint32_t);
void PipboyManager_StartAnimationGraphListening(char*);
void TaskQueueInterface_QueueShowPipboy(char*, uint32_t);
extern char atexit_PipboyManager_PlayPipboyOpenAnim_strpipboyOpened[];
extern char strpipboyOpened[];
extern char* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern char* TaskQueueInterface_pInstance;
extern uint32_t S3_PipboyManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyManager_PlayPipboyOpenAnim(char* self, char* arMenuToOpen)
{
    uint32_t value1 = S3_PipboyManager;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        S3_PipboyManager = value2;
        BSFixedString_ctor_char(strpipboyOpened, "pipboyOpened");
        atexit_atonexit(atexit_PipboyManager_PlayPipboyOpenAnim_strpipboyOpened);
    }
    uint8_t value6 = *((self + 0x1C6));
    if (value6 == 0) {
        *((self + 0x1C6)) = 1;
        BSFixedString_operator_assign((self + 0x190), arMenuToOpen);
        char* value8 = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
        PlayerCamera_StartPipboyMode(value8, 0);
        BSFixedString_operator_assign((self + 0x198), strpipboyOpened);
        PipboyManager_StartAnimationGraphListening(self);
        char* value12 = TaskQueueInterface_pInstance;
        TaskQueueInterface_QueueShowPipboy(value12, DO_ACTION_PIPBOY);
    }
}
}   // namespace ns_PipboyManager_PlayPipboyOpenAnim

// @f4 0x140c1f0c0  game/interface/PipboyManager.cpp:247
namespace ns_PipboyManager_PlayPipboyOpenTerminalAnim {
class BGSTerminal;
// Stand-in for the object that owns the stored slot at offset 0x188.
struct PipboyManager {
    void* unused;
    void* PlayPipboyOpenTerminalAnim(BGSTerminal* arg);
};

// Helpers bound by address in the shared symbol map.
void* InterfaceStrings_QTerminalMenu(PipboyManager* owner, void* arg);
void* PipboyManager_PlayPipboyOpenAnim(PipboyManager* owner, void* value);

// Store the argument in the owner's slot, then chain through the two helpers.
void* PipboyManager::PlayPipboyOpenTerminalAnim(BGSTerminal* apTerminalRef) {
    *(void* *)&((fields::PipboyManager *)this)->pTerminalToLoad = apTerminalRef;
    void* value = InterfaceStrings_QTerminalMenu(this, apTerminalRef);
    return PipboyManager_PlayPipboyOpenAnim(this, value);
}
}   // namespace ns_PipboyManager_PlayPipboyOpenTerminalAnim

// @f4 0x140c1f0f0  game/interface/PipboyManager.cpp:256
namespace ns_PipboyManager_PlayPipboyLoadHolotapeAnim {
struct PipboyManager;
struct Object2;

class BGSNote;
struct PipboyManager
{
    uint8_t pad0[0x180];
    void* pHolotapeToLoad; // +0x180
    uint8_t pad188[0x8];
    unsigned char m190; // +0x190
    uint8_t pad191[0x7];
    unsigned char m198; // +0x198
    uint8_t pad199[0x2d];
    unsigned char bPipboyOpening; // +0x1c6
    void PlayPipboyLoadHolotapeAnim(BGSNote* apArg2, bool apArg3);
};

struct Object2
{
    void* m0; // +0x0
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern int S4_PipboyManager;
extern unsigned char str_empty[];
extern unsigned char strholotapeLoaded[];
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern void* BSFixedString_QEmptyString_empty;
extern void* TaskQueueInterface_pInstance;
void* BSstristr_BGSModelMaterialSwap(void*, const char*);
void* BSFixedString_QEmptyString();
Object2* BGSNote_GetNoteProgram(void*);
void* BGSNote_GetNoteTerminal(void*);
void* PipboyManager_OnPipboyOpenAnim(void*);
void* PipboyManager_StartAnimationGraphListening(void*);
void TaskQueueInterface_QueueShowPipboy(void*, int);
void* PlayerCamera_StartPipboyMode(void*, int);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_assign(void*, void*);
void* BSFixedString_QString(Object2*);
void* InterfaceStrings_QPipboyHolotapeMenu();
void* InterfaceStrings_QSitWaitMenu();
void* InterfaceStrings_QTerminalMenu();
void* InterfaceStrings_QVoiceHolotape();
void* UIMessageQueue_AddMessage(void*, void*, int);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();
void atexit_PipboyManager_PlayPipboyLoadHolotapeAnim_strholotapeLoaded();

void PipboyManager::PlayPipboyLoadHolotapeAnim(BGSNote* apHolotape, bool abNoAnim)
{
    void* result;
    void* result2;
    void* result3;
    void* result4;
    Object2* result5;
    Object2* result6;
    void* result7;
    void* result8;
    void* result9;
    void* result10;
    void* result11;
    void* result12;
    void* result13;
    void* result14;
    void* value17;
    void* result15;
    void* result16;
    void* result17;
    void* result18;
    void* result19;
    void* result20;
    void* result21;
    if ((S4_PipboyManager & 1) == 0)
    {
        S4_PipboyManager = S4_PipboyManager | 1;
        result = BSFixedString_ctor_char(strholotapeLoaded, "holotapeLoaded");
        result2 = atexit_atonexit(atexit_PipboyManager_PlayPipboyLoadHolotapeAnim_strholotapeLoaded);
    }
    if (bPipboyOpening == 0)
    {
        bPipboyOpening = (abNoAnim == 0);
    }
    pHolotapeToLoad = apHolotape;
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        result3 = BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        result4 = atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    result5 = BGSNote_GetNoteProgram(apHolotape);
    void* value14;
    if (result5->m0 != BSFixedString_QEmptyString_empty)
    {
        result6 = BGSNote_GetNoteProgram(apHolotape);
        result7 = BSFixedString_QString(result6);
        result8 = BSstristr_BGSModelMaterialSwap(result7, ".swf");
        if (result8 == 0)
        {
            goto L_fd;
        }
        result9 = InterfaceStrings_QPipboyHolotapeMenu();
        value14 = result9;
    }
    else
    {
        result10 = BGSNote_GetNoteTerminal(apHolotape);
        void* value13;
        if (result10 != 0)
        {
            result11 = InterfaceStrings_QTerminalMenu();
            value13 = result11;
        }
        else
        {
            result12 = InterfaceStrings_QVoiceHolotape();
            value13 = result12;
        }
        value14 = value13;
    }
    result13 = BSFixedString_operator_assign(&m190, value14);
    L_fd: ;
    result14 = PlayerCamera_StartPipboyMode(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 0);
    value17 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    result15 = InterfaceStrings_QSitWaitMenu();
    result16 = UIMessageQueue_AddMessage(value17, result15, UIMT_UPDATE);
    if (abNoAnim == 0)
    {
        result17 = BSFixedString_operator_assign(&m198, strholotapeLoaded);
        result18 = PipboyManager_StartAnimationGraphListening(this);
        TaskQueueInterface_QueueShowPipboy(TaskQueueInterface_pInstance, DO_ACTION_PIPBOY_LOAD_HOLOTAPE);
        return;
    }
    if (bPipboyOpening == 0)
    {
        result19 = BSFixedString_QEmptyString();
        result20 = BSFixedString_operator_assign(&m198, result19);
        result21 = PipboyManager_OnPipboyOpenAnim(this);
    }
}
}   // namespace ns_PipboyManager_PlayPipboyLoadHolotapeAnim

// @f4 0x140c1f290  game/interface/PipboyManager.cpp:307
namespace ns_PipboyManager_PlayPipboyGenericOpenAnim {
struct PipboyManager
{
    uint8_t unk000[0x190];
    uint8_t unk190[0x08];
    uint8_t unk198[0x08];
    uint8_t unk1A0[0x26];
    uint8_t bPipboyOpening;
    void PlayPipboyGenericOpenAnim(void* value, void* arg, bool force);
};

struct Object2
{
    uint64_t unk00;
};

struct Dispatch
{
    virtual void unk00() {}
    virtual void unk08(void* value) {}
};

struct GlobalState
{
    uint8_t unk000[0x48];
    Dispatch unk48;
};

struct Registry
{
    uint64_t unk00;
};

extern "C" {

extern Object2 BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern Registry atexit_BSFixedString_QEmptyString_empty_address;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern GlobalState* pPlayer_2;

bool PowerArmor_QActorInPowerArmor(void* object);
void BSFixedString_operator_assign(void* target, void* value);
void BSFixedString_ctor_char(Object2* string, const char* text);
void atexit_atonexit(Registry* registry);
void PlayerCamera_StartPipboyMode(void* object, int flags);
void PipboyManager_StartAnimationGraphListening(PipboyManager* object);
void PipboyManager_OnPipboyOpenAnim(PipboyManager* object);

}

void PipboyManager::PlayPipboyGenericOpenAnim(void* astrMenuToOpen, void* astrAnimType, bool abNoAnim)
{
    bool enabled = abNoAnim || PowerArmor_QActorInPowerArmor(pPlayer_2) != 0;
    if (bPipboyOpening == 0)
    {
        bPipboyOpening = !enabled;
        BSFixedString_operator_assign(&unk190, astrMenuToOpen);

        uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
        if ((flags & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = flags | 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty_address);
        }

        BSFixedString_operator_assign(&unk198, &BSFixedString_QEmptyString_empty);
        PlayerCamera_StartPipboyMode(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 0);
        PipboyManager_StartAnimationGraphListening(this);

        if (!enabled)
            pPlayer_2->unk48.unk08(astrAnimType);

        PipboyManager_OnPipboyOpenAnim(this);
    }
}
}   // namespace ns_PipboyManager_PlayPipboyGenericOpenAnim

// @f4 0x140c1f390  game/interface/PipboyManager.cpp:345
namespace ns_PipboyManager_OnPipboyOpenAnim {
struct PipboyManager;
struct Object2;
struct Object3;

struct PipboyManager
{
    uint8_t pad0[0x190];
    unsigned char m190; // +0x190
    uint8_t pad191[0x7];
    void* strOpenAnimEvent; // +0x198
    void* OnPipboyOpenAnim();
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern void* BSFixedString_QEmptyString_empty;
void* PipboyManager_OnPipboyOpened(void*);
void* PipboyManager_InitPipboy(void*);
void* BSFixedString_ctor_char(void*, void*);
Object2* InterfaceStrings_QPipboyMenu();
void* UIMessageQueue_AddMessage(void*, Object3*, int);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void*PipboyManager::OnPipboyOpenAnim()
{
    PipboyManager_InitPipboy(this);
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (strOpenAnimEvent == BSFixedString_QEmptyString_empty)
    {
        PipboyManager_OnPipboyOpened(this);
    }
    Object2* result5 = InterfaceStrings_QPipboyMenu();
    Object3* sub = (Object3*)&m190;
    if (sub->m0 == result5->m0)
    {
        return UIMessageQueue_AddMessage(BSTSingletonSDMBase_pinstanceS_UIMessageQueue, sub, UIMT_SHOW);
    }
    return result5->m0;
}
}   // namespace ns_PipboyManager_OnPipboyOpenAnim

// @f4 0x140c1f420  game/interface/PipboyManager.cpp:362
namespace ns_PipboyManager_OnPipboyOpenAnimFailed {
// src: PC_PDB_2019 0x140158810 (QEmptyString)
class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& other) throw();
    static const BSFixedString& QEmptyString() throw();

private:
    const char* data;
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
void atexit_BSFixedString_QEmptyString_empty_address();

inline const BSFixedString& BSFixedString::QEmptyString() throw() {
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    return BSFixedString_QEmptyString_empty;
}


extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

class PipboyManager;

// src: PC_PDB_2019 0x140c220c0
struct PipboyListeningFunctor {
    PipboyManager* manager;
    bool startListening;
    bool firstPerson;
};

// src: PC_PDB_2019 0x141607c90
class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager() throw();

    void ForEachAnimationGraph(PipboyListeningFunctor& listener) throw();

    long refCount;
};

// src: PC_PDB_2019 0x1400d9800
class AnimationGraphManagerPtr {
public:
    AnimationGraphManagerPtr() throw() : manager(0) {}

    void Release() {
        BSAnimationGraphManager* object = manager;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }

    BSAnimationGraphManager* manager;
};

struct BSActiveGraphIfInactiveEvent;

namespace BGSInventoryListEvent {
struct Event;
}


enum class BSEventNotifyControl;


// src: PC_PDB_2019 0x14081d480
class IAnimationGraphManagerHolder {
public:
    struct Dispatch {
        void (*destroy)(IAnimationGraphManagerHolder*, unsigned int);
        bool (*notifyAnimationGraph)(IAnimationGraphManagerHolder*, const BSFixedString&);
        void (*getAnimationGraphProjectName)(const IAnimationGraphManagerHolder*, BSFixedString&);
        bool (*setAnimationGraphManager)(IAnimationGraphManagerHolder*, const AnimationGraphManagerPtr&);
        bool (*getAnimationGraphManager)(const IAnimationGraphManagerHolder*, AnimationGraphManagerPtr*);
    };

    const Dispatch* vtable;
};

class TESFile;


// src: RTTI
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event> {
public:
    IAnimationGraphManagerHolder animationGraphHolder;
};

// src: RTTI
class PlayerCharacter : public TESObjectREFR {};

extern PlayerCharacter* pPlayer_2;


// src: PC_PDB_2019 0x140c1f420
template <class T, class Ops = BSTPointDefaultOps<T>>
struct BSTPoint2 {
    T x;
    T y;
};


class BGSNote;
class BGSTerminal;
class TESBoundObject;


// src: PC_PDB_2019 0x140c1f420
template <unsigned int IndexBits, unsigned int AgeBits>
struct BSUntypedPointerHandle {
    uint32_t handle;
};


// src: PC_PDB_2019 0x140c1f420
namespace InventoryInterface {
struct Handle {
    uint32_t handle;
};
}

// src: PC_PDB_2019 0x140c1f420
class PipboyManager : public BSTEventSink<BSAnimationGraphEvent>,
                      public BSInputEventUser,
                      public BSTSingletonSDM<PipboyManager, BSTSingletonSDMOpStaticBuffer> {
public:
    void OnPipboyOpenAnimFailed();

private:
    BSSoundHandle hPipboyHumSound;
    BSTPoint2<float> InputVector;
    BSTPoint2<float> NewInput;
    NiPointer<BSTriShape> spDebugModeGeom;
    std::aligned_storage<0x140, 8>::type _3DModelManager; // src: PC_PDB_2019 0x140c1f420 (member extent)
    BGSNote* pHolotapeToLoad;
    BGSTerminal* pTerminalToLoad;
    BSFixedString strMenuToOpen;
    BSFixedString strOpenAnimEvent;
    BSFixedString strCloseAnimEvent;
    enum LOWER_REASON { kNone } eLoweringReason;
    PipboyRadioController RadioController;
    TESBoundObject* pItemAnimOnClose;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> FastTravelLocation;
    InventoryInterface::Handle hInspectRequestItem;
    unsigned int InspectRequestStack;
    bool bPipboyExamineMode;
    bool bPipboyExamineDirtyFlag;
    bool bPipboyOpening;
    bool bPipboyClosing;
};

// src: PC_PDB_2019 0x140c1f420
void PipboyManager::OnPipboyOpenAnimFailed() {
    BSTSingletonSDMBase_pinstanceS_PlayerCamera->StopPipboyMode();

    {
        PlayerCharacter& player = *pPlayer_2;
        AnimationGraphManagerPtr graphManager;
        const IAnimationGraphManagerHolder::Dispatch* dispatch = player.animationGraphHolder.vtable;
        const IAnimationGraphManagerHolder& holder = player.animationGraphHolder;
        PipboyListeningFunctor listener = {this, false, true};
        if (dispatch->getAnimationGraphManager(&holder, &graphManager)) {
            graphManager.manager->ForEachAnimationGraph(listener);
        }
        graphManager.Release();
    }

    pHolotapeToLoad = 0;
    pTerminalToLoad = 0;
    strMenuToOpen = BSFixedString::QEmptyString();
    strOpenAnimEvent = BSFixedString::QEmptyString();
    strCloseAnimEvent = BSFixedString::QEmptyString();
    bPipboyOpening = bPipboyClosing = false;
}
}   // namespace ns_PipboyManager_OnPipboyOpenAnimFailed

// @f4 0x140c1f590  game/interface/PipboyManager.cpp:448
namespace ns_PipboyManager_OnPipboyOpened {
class BSFixedString {
public:
    static const BSFixedString& QEmptyString();
    bool operator==(const BSFixedString& other) const { return entry == other.entry; }
    bool operator!=(const BSFixedString& other) const { return entry != other.entry; }

private:
    const void* entry;
};

namespace InterfaceStrings {
const BSFixedString& QVoiceHolotape();
const BSFixedString& QPipboyMenu();
const BSFixedString& QPipboyHolotapeMenu();
const BSFixedString& QTerminalMenu();
const BSFixedString& QOnPipboyOpening();
}

class BGSNote {
public:
    const BSFixedString& GetNoteProgram() const;
};

class BGSTerminal {
public:
    void Show(TESObjectREFR*);
};

class UI {
public:
    bool GetMenuOpen(const BSFixedString&);
};

enum UI_MESSAGE_TYPE { kUpdate, kShow };

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString&, UI_MESSAGE_TYPE);
};

class BSUIMessageData {
public:
    static void SendUIStringMessage(const BSFixedString&, UI_MESSAGE_TYPE, const BSFixedString&);
};

class PlayerCharacter {
public:
    void PlayHolotape(BGSNote*);
};

class BSGamepadDevice {
public:
    virtual ~BSGamepadDevice();
    virtual void Initialize();
    virtual void Poll(float);
    virtual void Release();
    virtual void Reset();
    virtual void ReadButton();
    virtual void ReadButtonName();
    virtual void ReadButtonID();
    virtual void ReadKeyCode();
    virtual void SetLightState();
    virtual void ProcessEnabledChange();
    virtual bool IsEnabled() const;
};

class BSInputDeviceManager {
public:
    BSGamepadDevice* BSInputDeviceManager_QGamepad();  // QGamepad
};

enum DEFAULT_OBJECT { kActionPipboyOpen = 0x7d };
namespace ActionInput {
enum ACTIONPRIORITY { kActionPriorityTry = 1 };
}

class PlayerControls {
public:
    bool DoAction(DEFAULT_OBJECT, ActionInput::ACTIONPRIORITY);
};

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern PlayerCharacter* pPlayer_2;
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern bool PipboyManager_bPipboyZoomedIn;  // Whether the Pip-Boy opening action was started.
void HolotapeMenu_ShowHolotapeInPipboy(const BSFixedString& program);  // Request the program holotape menu.

class PipboyManager {
public:
    void OnPipboyOpened();
    void PlayPipboyCloseAnim(bool);

private:
    void* managerStorage[0x180 / sizeof(void*)];
    BGSNote* pendingHolotape;
    BGSTerminal* pendingTerminal;
    BSFixedString pendingMenu;
    BSFixedString pendingAnimationEvent;
    unsigned char pendingActionStorage[0x26];
    bool loadingHolotape;
};

// src: PC_PDB_2019 0x140c1f590
void PipboyManager::OnPipboyOpened()
{
    loadingHolotape = false;
    if (pendingMenu == InterfaceStrings::QVoiceHolotape()) {
        UI* const ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
        if (!ui->GetMenuOpen(InterfaceStrings::QPipboyMenu())) {
            PlayPipboyCloseAnim(false);
        } else if (pendingAnimationEvent == BSFixedString::QEmptyString()) {
            pPlayer_2->PlayHolotape(pendingHolotape);
        }
    } else if (pendingMenu == InterfaceStrings::QPipboyHolotapeMenu()) {
        HolotapeMenu_ShowHolotapeInPipboy(pendingHolotape->GetNoteProgram());
    } else if (pendingMenu == InterfaceStrings::QTerminalMenu() && pendingTerminal) {
        pendingTerminal->Show(nullptr);
    } else if (pendingMenu != InterfaceStrings::QPipboyMenu()) {
        BSTSingletonSDMBase_pinstanceS_UIMessageQueue->AddMessage(pendingMenu, kShow);
    } else {
        BSUIMessageData::SendUIStringMessage(pendingMenu, kUpdate, InterfaceStrings::QOnPipboyOpening());
    }

    if (BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager->BSInputDeviceManager_QGamepad() && BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager->BSInputDeviceManager_QGamepad()->IsEnabled() && !PipboyManager_bPipboyZoomedIn) {
        PipboyManager_bPipboyZoomedIn = BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(kActionPipboyOpen, ActionInput::kActionPriorityTry) && !PipboyManager_bPipboyZoomedIn;
    }
}
}   // namespace ns_PipboyManager_OnPipboyOpened

// @f4 0x140c1f700  game/interface/PipboyManager.cpp:1019
// An object with two single-byte fields that belong together at +0x1C4, and a count at +0x128.
struct Block
{
    uint8_t pad[0x128];
    unsigned char counter;
    uint8_t gap[0x9B];
    unsigned char low;
    unsigned char high;
};

// PipboyManager_StartExamineMode  // src: unknown
//
// Gives the pair of bytes at +0x1C4 the value one: the byte there is set to one and the byte after it
// cleared, so the pair read together holds 1 rather than one plus whatever the high byte happened to
// hold. Then it counts one more use of whatever that pair qualifies, by raising the byte at +0x128;
// the count is eight bits wide, so it returns to zero after its top value instead of growing. Neither
// the pair nor the count is read back here, and the value is written before the count is raised.
void PipboyManager_StartExamineMode(Block* block)
{
    unsigned char& low = block->low;
    unsigned char& high = block->high;
    low = 1;
    high = 0;
    block->counter++;
}

// @f4 0x140c1f720  game/interface/PipboyManager.cpp:1027
namespace ns_PipboyManager_StopExamineMode {
struct BSGamepadDevice {
    virtual void Initialize(); virtual void Poll(); virtual void Shutdown(); virtual void IsConnected(); virtual void v4();
    virtual void ClearInputState(); virtual void SetVibration(); virtual void SetDirectionRepeatRates(); virtual void RestoreDirectionRepeatRates(); virtual void SetDeviceLight();
    virtual void ResetDeviceLight();
    virtual bool Query();
};

extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern bool PipboyManager_bPipboyZoomedIn;
BSGamepadDevice* BSInputDeviceManager_QGamepad(void* p);
void PlayerControls_DoAction(void* p, int a, int b);

struct Inventory3DManager {
    char pad[0xe8];
    unsigned char ucDisableCount;   // 0xe8
    void Enable() { if (ucDisableCount) --ucDisableCount; }
};

struct PipboyManager {
    char pad[0x40];
    Inventory3DManager _3DModelManager;   // 0x40
    char pad2[0x1c4 - 0x129];
    bool bPipboyExamineMode;        // 0x1c4
    bool bPipboyExamineDirtyFlag;   // 0x1c5
    void PipboyManager_StopExamineMode();
};

// src: PC_PDB_2019 0x140c1f720 (PipboyManager::StopExamineMode)
void PipboyManager::PipboyManager_StopExamineMode()
{
    if (!bPipboyExamineDirtyFlag) {
        if (!BSInputDeviceManager_QGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) || !BSInputDeviceManager_QGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)->Query()) {
            PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_PIPBOY_ZOOM, ActionInput::AP_TRY);
            PipboyManager_bPipboyZoomedIn = !PipboyManager_bPipboyZoomedIn;
        }
    }
    bPipboyExamineMode = false;
    bPipboyExamineDirtyFlag = false;
    _3DModelManager.Enable();
}
}   // namespace ns_PipboyManager_StopExamineMode

// @f4 0x140c1f7b0  game/interface/PipboyManager.cpp:1224
namespace ns_PipboyManager_AddMenuToPipboy {
const BSFixedString& InterfaceStrings_QPipboyMenu();                                // PipboyMenu's MENU_NAME ("PipboyMenu")
void BSFixedString_operator_assign(BSFixedString* a_this, const BSFixedString& a_rhs);  // BSFixedString assignment
bool PowerArmor_QActorInPowerArmor(void* a_actor);                                  // state test on the actor below
extern void* pPlayer_2;                                         // the player character

// The object being pointed at the Pip-Boy menu; only what this function needs.
class IMenu
{
public:
    virtual void Slot00();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual void CanAdvanceMovie();
    virtual void CanHandleWhenDisabled();
    virtual void OnButtonEventRelease();
    virtual void CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetSource(const void* a_source);   // slot 18

    char pad08[0x40];
    BSFixedString menuName;                         // 48
};

class PipboyMenuTargetHelper
{
public:
    void Setup(IMenu* a_target, const void* a_source, const void* a_altSource);
};

// src: reasoned name; points the target at the Pip-Boy menu and hands it the source matching the player's state
void PipboyMenuTargetHelper::Setup(IMenu* arMenu, const void* aStandardVP, const void* aPowerArmorVP)
{
    BSFixedString_operator_assign(&arMenu->menuName, InterfaceStrings_QPipboyMenu());
    const void* source = PowerArmor_QActorInPowerArmor(pPlayer_2) ? aPowerArmorVP : aStandardVP;
    arMenu->SetSource(source);
}
}   // namespace ns_PipboyManager_AddMenuToPipboy

// @f4 0x140c1f810  game/interface/PipboyManager.cpp:695
namespace ns_PipboyManager_LowerPipboy {
struct PipboyManager;
struct Object2;

struct PipboyManager
{
    uint8_t pad0[0x1a8];
    int eLoweringReason;
    uint8_t pad1ac[0x10];
    unsigned int hInspectRequestItem;
    unsigned int InspectRequestStack;
    void LowerPipboy(int aeReason);
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned int m8;
    uint8_t padc[0xc];
    unsigned int m18;
    unsigned char m1c;
};

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern "C" void* BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern "C" void* pPlayer_2;
extern "C" void InventoryInterface_Handle_operator_assign(void*, void*);
extern "C" bool PowerArmor_QActorInPowerArmor(void*);
extern "C" Object2* WorkbenchMenuBase_InitParams_ctor(void*);
extern "C" void PipboyManager_ProcessLoweringReason(PipboyManager*);
extern "C" void PipboyManager_UpdateCursorConstraint(PipboyManager*, bool);
extern "C" bool PlayerControls_DoAction(void*, int, int);
extern "C" void* MemoryManager_Allocate(void*, int, int, int);
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void* InterfaceStrings_QExamineMenu();
extern "C" void BSUIMessageData_SendUIPtrMessage(void*, int, Object2*);
extern "C" void MenuCursor_ClearConstraints(void*);

void PipboyManager::LowerPipboy(int aeReason)
{
    if (eLoweringReason == 0)
    {
        eLoweringReason = aeReason;
        MenuCursor_ClearConstraints(BSTSingletonSDMBase_pinstanceS_MenuCursor);
        bool bResult = true;
        if (eLoweringReason != 2 && !PowerArmor_QActorInPowerArmor(pPlayer_2))
        {
            bResult = PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_PIPBOY_INSPECT, ActionInput::AP_TRY);
        }
        else
        {
            PipboyManager_ProcessLoweringReason(this);
        }
        if (aeReason == 3)
        {
            if (bResult)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                void* result6 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x28, 0, 0);
                Object2* pParams;
                if (result6 != 0)
                {
                    pParams = WorkbenchMenuBase_InitParams_ctor(result6);
                }
                else
                {
                    pParams = 0;
                }
                InventoryInterface_Handle_operator_assign(&pParams->m8, &hInspectRequestItem);
                unsigned int inspectRequestStack = InspectRequestStack;
                pParams->m1c = 1;
                pParams->m18 = inspectRequestStack;
                BSUIMessageData_SendUIPtrMessage(InterfaceStrings_QExamineMenu(), UIMT_SHOW, pParams);
            }
            else
            {
                eLoweringReason = 0;
                PipboyManager_UpdateCursorConstraint(this, true);
            }
        }
    }
}
}   // namespace ns_PipboyManager_LowerPipboy

// @f4 0x140c1f950  game/interface/PipboyManager.cpp:735
namespace ns_PipboyManager_RaisePipboy {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern void* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
// Two sets of four integer settings passed to MenuCursor_SetCursorConstraintsRaw.
extern int uPipboyConstraintTLX_PowerArmor_uValue_str;
extern int uPipboyConstraintTLY_PowerArmor_uValue_str;
extern int uPipboyConstraintWidth_PowerArmor_uValue_str;
extern int uPipboyConstraintHeight_PowerArmor_uValue_str;
extern int uPipboyConstraintTLX_uValue_str;
extern int uPipboyConstraintTLY_uValue_str;
extern int uPipboyConstraintWidth_uValue_str;
extern int uPipboyConstraintHeight_uValue_str;

void* InterfaceStrings_QPipboyMenu();
void* Interface3D_Renderer_GetByName(void* owner);
void Interface3D_Renderer_Enable(void* obj, int arg);
bool BSInputDeviceManager_QUsingGamepad(void* obj);
bool PowerArmor_QActorInPowerArmor(void* obj);
void MenuCursor_SetCursorConstraintsRaw(void* obj, int a, int b, int c, int d);
void MenuCursor_ClearConstraints(void* obj);
void PlayerControls_DoAction(void* obj, int id, int arg);

struct PipboyManager {
    char pad0[0x1a8];
    int eLoweringReason;
    char pad1ac[0x1e3 - 0x1ac];
    bool _PipboyRaising;

    void PipboyManager_RaisePipboy();
};

// Finishes a pending state: resets the object from Interface3D_Renderer_GetByName, applies one of two
// setting sets (or the default) to BSTSingletonSDMBase_pinstanceS_MenuCursor, then either clears the state or
// posts message 0x7b.
void PipboyManager::PipboyManager_RaisePipboy()
{
    if (eLoweringReason == 0)
        return;
    _PipboyRaising = true;
    void* obj = Interface3D_Renderer_GetByName(InterfaceStrings_QPipboyMenu());
    if (obj)
        Interface3D_Renderer_Enable(obj, 0);
    if (BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)) {
        if (PowerArmor_QActorInPowerArmor(pPlayer_2))
            MenuCursor_SetCursorConstraintsRaw(BSTSingletonSDMBase_pinstanceS_MenuCursor, uPipboyConstraintTLX_PowerArmor_uValue_str, uPipboyConstraintTLY_PowerArmor_uValue_str, uPipboyConstraintWidth_PowerArmor_uValue_str, uPipboyConstraintHeight_PowerArmor_uValue_str);
        else
            MenuCursor_SetCursorConstraintsRaw(BSTSingletonSDMBase_pinstanceS_MenuCursor, uPipboyConstraintTLX_uValue_str, uPipboyConstraintTLY_uValue_str, uPipboyConstraintWidth_uValue_str, uPipboyConstraintHeight_uValue_str);
    } else {
        MenuCursor_ClearConstraints(BSTSingletonSDMBase_pinstanceS_MenuCursor);
    }
    if (eLoweringReason != 2 && !PowerArmor_QActorInPowerArmor(pPlayer_2)) {
        PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_PIPBOY, ActionInput::AP_TRY);
        return;
    }
    eLoweringReason = 0;
    _PipboyRaising = false;
}
}   // namespace ns_PipboyManager_RaisePipboy

// @f4 0x140c1fa60  game/interface/PipboyManager.cpp:504
namespace ns_PipboyManager_PlayPipboyCloseAnim {
extern "C" {
extern const char str_pipboyClosed[];       // "pipboyClosed"
extern unsigned __int64 strpipboyClosed;   // the interned "pipboyClosed" handle
extern unsigned S6_PipboyManager;           // its one-time-initialization guard
extern unsigned __int64 strForceClose;   // "forceClose" handle  // src: PDB 1.10.155
extern unsigned __int64 strPowerArmorClose;   // "powerArmorClose" handle  // src: PDB 1.10.155
extern unsigned __int64 pPlayer_2;   // the player actor
extern unsigned __int64 TaskQueueInterface_pInstance;   // task queue instance

void BSFixedString_ctor_char(unsigned __int64 self, unsigned __int64 text);   // BSFixedString::BSFixedString  // src: PDB 1.10.155
void BSFixedString_operator_assign(unsigned __int64 dest, unsigned __int64 source); // BSFixedString::operator=  // src: PDB 1.10.155
void atexit_atonexit(unsigned __int64 callback);                     // atexit
void atexit_PipboyManager_PlayPipboyCloseAnim_strpipboyClosed();                                              // dynamic atexit destructor for "pipboyClosed"  // src: PDB 1.10.155
bool PowerArmor_QActorInPowerArmor(unsigned __int64 player);                       // PowerArmor::QActorInPowerArmor  // src: PDB 1.10.155
bool PipboyManager_QPipboyActive(unsigned __int64 self);                         // PipboyManager::QPipboyActive  // src: PDB 1.10.155
void PipboyManager_OnPipboyCloseAnim(unsigned __int64 self);                         // PipboyManager::OnPipboyCloseAnim  // src: PDB 1.10.155
void TaskQueueInterface_QueueClosePipboy(unsigned __int64 queue);                        // TaskQueueInterface::QueueClosePipboy  // src: PDB 1.10.155
}

// PipboyManager::PlayPipboyCloseAnim  // src: PDB 1.10.155
struct PipboyManager
{
	char pad0[0x1a0];
	unsigned __int64 strCloseAnimEvent;   // 0x1a0
	char pad1[0x1f];
	bool bPipboyClosing;                 // 0x1c7
    void PlayPipboyCloseAnim(bool abNoAnim);
};

void PipboyManager::PlayPipboyCloseAnim(bool abNoAnim)
{
	if ((S6_PipboyManager & 1) == 0)
	{
		S6_PipboyManager |= 1;
		BSFixedString_ctor_char((unsigned __int64)&strpipboyClosed, (unsigned __int64)str_pipboyClosed);
		atexit_atonexit((unsigned __int64)&atexit_PipboyManager_PlayPipboyCloseAnim_strpipboyClosed);
	}
	if (!bPipboyClosing && PipboyManager_QPipboyActive((unsigned __int64)this))
	{
		bPipboyClosing = true;
		if (abNoAnim)
		{
			BSFixedString_operator_assign((unsigned __int64)&strCloseAnimEvent, (unsigned __int64)&strForceClose);
			PipboyManager_OnPipboyCloseAnim((unsigned __int64)this);
		}
		else
		{
			if (PowerArmor_QActorInPowerArmor(pPlayer_2))
				BSFixedString_operator_assign((unsigned __int64)&strCloseAnimEvent, (unsigned __int64)&strPowerArmorClose);
			else
				BSFixedString_operator_assign((unsigned __int64)&strCloseAnimEvent, (unsigned __int64)&strpipboyClosed);
		}
		TaskQueueInterface_QueueClosePipboy(TaskQueueInterface_pInstance);
	}
}
}   // namespace ns_PipboyManager_PlayPipboyCloseAnim

// @f4 0x140c1fb30  game/interface/PipboyManager.cpp:535
namespace ns_PipboyManager_OnPipboyCloseAnim {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct PlayerCharacter {
    void** vtbl;
};

struct Sub50_C1FB30 {
    uint64_t pad00;
    uint8_t m08;
};

struct Sub18_C1FB30 {
    uint64_t pad00[0x50 / 8];
    Sub50_C1FB30* m50;
};

struct Global67220E8 {
    uint64_t pad00[3];
    Sub18_C1FB30* m18; // +0x18
    uint64_t pad20[(0x1b0 - 0x20) / 8];
    uint32_t m1b0;     // +0x1b0
};

struct Target0C1FB30 {
    uint64_t pad00[0x40 / 8];
    uint64_t m40[(0x1a0 - 0x40) / 8]; // +0x40
    uint64_t m1a0;      // +0x1a0
    uint64_t pad1a8;
    uint64_t m1b0;      // +0x1b0
    uint32_t m1b8;      // +0x1b8
    uint32_t pad1bc;
    uint64_t pad1c0[2];
    uint8_t m1d0;       // +0x1d0
    uint8_t pad1d1;
    uint16_t pad1d2;
    BSSpinLock lock1d4; // +0x1d4
    uint32_t pad1dc;
    uint8_t pad1e0;
    uint8_t m1e1;       // +0x1e1
    uint8_t m1e2;       // +0x1e2
    uint8_t pad1e3;
    uint8_t m1e4;       // +0x1e4
    uint8_t m1e5;       // +0x1e5
};

extern "C" {
    void* InterfaceStrings_QPipboyMenu();
    bool UI_GetMenuOpen_BSFixedString(void* g, void* p);
    void PlayerCharacter_ShowPipboyLight(PlayerCharacter* g, uint8_t b, uint32_t u);
    void MenuCursor_ClearConstraints(void* p);
    void Inventory3DManager_End3D(void* p);
    void IAnimationGraphManagerHolder_SetGraphVariable_float(void* p1, void* p2, float f);
    void ImageSpaceModifierInstanceForm_Stop_BSFixedString(void* p);
    void BSGraphics_RenderTargetManager_SetEnableDynamicResolution(void* p, uint8_t b);
    uint32_t PlayerCharacter_GetDifficultyLevel(PlayerCharacter* g);
    void PipboyManager_OnPipboyClosed(Target0C1FB30* self);
    extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    extern PlayerCharacter* pPlayer_2;
    extern void* BSTSingletonSDMBase_pinstanceS_MenuCursor;
    extern uint8_t strPipboyInputMagnitude[];
    extern uint8_t strPipboyIMod[];
    extern uint8_t BSGraphics_gRenderTargetManager[];
    extern uint8_t ImageSpaceEffectFullScreenBlur_bDisable;
    extern uint8_t ImageSpaceEffectRadialBlur_bDisable;
    extern uint8_t ImageSpaceEffectGetHit_bDisable;
    extern uint32_t ImageSpaceEffectTemporalAA_MaskS;
    extern Global67220E8* ImageSpaceManager_pInstance;
    extern uint8_t bSaveOnPause_uValue_str;
    extern uint32_t BSUntypedPointerHandle_21_5_hNull;
    extern uint64_t appTimer_uiLastTime;
    extern uint64_t uiAutoSaveTime;
    extern float real_378bcf65;
    extern float fAutosaveEveryXMins_uValue_str;
    extern uint64_t strForceClose;
    extern uint64_t strPowerArmorClose;
}

void match(Target0C1FB30* self) {
    void* g = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (UI_GetMenuOpen_BSFixedString(g, InterfaceStrings_QPipboyMenu())) {
        self->m1e2 = 1;
    }
    uint8_t flag;
    {
        LockGuard guard(&self->lock1d4);
        flag = self->m1d0;
    }
    if (flag) {
        if (self->m1e5) {
            PlayerCharacter_ShowPipboyLight(pPlayer_2, 1, 0);
            self->m1e5 = 0;
        }
        MenuCursor_ClearConstraints(BSTSingletonSDMBase_pinstanceS_MenuCursor);
        Inventory3DManager_End3D(self->m40);
        IAnimationGraphManagerHolder_SetGraphVariable_float((char*)pPlayer_2 + 0x48, strPipboyInputMagnitude, 0.0f);
        ImageSpaceModifierInstanceForm_Stop_BSFixedString(strPipboyIMod);
        ImageSpaceEffectFullScreenBlur_bDisable = 0;
        ImageSpaceEffectRadialBlur_bDisable = 0;
        ImageSpaceEffectGetHit_bDisable = 0;
        ImageSpaceEffectTemporalAA_MaskS = 0;
        BSGraphics_RenderTargetManager_SetEnableDynamicResolution(BSGraphics_gRenderTargetManager, 1);
        ImageSpaceManager_pInstance->m1b0--;
        ImageSpaceManager_pInstance->m18->m50->m08 = self->m1e4;
        self->m1e4 = 0;
    }
    typedef bool (*VFn7F0)(PlayerCharacter*);
    if (!((VFn7F0)pPlayer_2->vtbl[0x7f0 / 8])(pPlayer_2) &&
        bSaveOnPause_uValue_str != 0 &&
        self->m1b8 == BSUntypedPointerHandle_21_5_hNull) {
        uint64_t diff = appTimer_uiLastTime - uiAutoSaveTime;
        if ((float)diff * real_378bcf65 > fAutosaveEveryXMins_uValue_str && PlayerCharacter_GetDifficultyLevel(pPlayer_2) != 6) {
            self->m1e1 = 1;
        }
    }
    if (self->m1a0 == strForceClose) {
        self->m1e1 = 0;
        self->m1b0 = 0;
        self->m1b8 = BSUntypedPointerHandle_21_5_hNull;
        PipboyManager_OnPipboyClosed(self);
    } else if (self->m1a0 == strPowerArmorClose) {
        PipboyManager_OnPipboyClosed(self);
    }
}
}   // namespace ns_PipboyManager_OnPipboyCloseAnim

// @f4 0x140c1fed0  game/interface/PipboyManager.cpp:595
namespace ns_PipboyManager_OnPipboyCloseAnimFailed {
struct PipboyManager;

class BGSNote;
class BGSTerminal;
struct PipboyManager
{
    uint8_t pad0[0x180];
    BGSNote* pHolotapeToLoad; // +0x180
    BGSTerminal* pTerminalToLoad; // +0x188
    unsigned char m190; // +0x190
    uint8_t pad191[0x7];
    unsigned char m198; // +0x198
    uint8_t pad199[0x7];
    unsigned char m1a0; // +0x1a0
    uint8_t pad1a1[0x25];
    uint8_t bPipboyOpening;
    uint8_t bPipboyClosing; // +0x1c6
    void OnPipboyCloseAnimFailed();
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_assign(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void PipboyManager::OnPipboyCloseAnimFailed()
{
    pHolotapeToLoad = 0;
    pTerminalToLoad = 0;
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign(&m190, BSFixedString_QEmptyString_empty);
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign(&m198, BSFixedString_QEmptyString_empty);
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign(&m1a0, BSFixedString_QEmptyString_empty);
    bPipboyOpening = 0x0; bPipboyClosing = 0x0;
}
}   // namespace ns_PipboyManager_OnPipboyCloseAnimFailed

// @f4 0x140c1ffd0  game/interface/PipboyManager.cpp:607
namespace ns_PipboyManager_QPipboyActive {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct PipboyManager {
    uint8_t unk00[0x1d0];
    bool bPipboyActive_OptionalValue_AlignedBuffer;
    uint8_t unk1d1[3];
    BSSpinLock lock;
    bool QPipboyActive();
};

bool PipboyManager::QPipboyActive() {
    LockGuard guard(&lock);
    return bPipboyActive_OptionalValue_AlignedBuffer;
}
}   // namespace ns_PipboyManager_QPipboyActive

// @f4 0x140c20040  game/interface/PipboyManager.cpp:677
namespace ns_PipboyManager_PlayItemAnimOnClose {
uint8_t AIProcess_FindSpecialIdletoPlay(char*, char*, uint32_t, char*, uint64_t);
void BGSObjectInstance_ctor_TESForm(void*, char*, uint32_t);
void ActorEquipManager_EquipObject(char*, char*, void*, uint32_t, uint32_t, uint64_t, uint8_t, uint8_t, uint8_t, uint8_t, uint8_t);
extern char* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern char* StimpakObject_pForm;
extern char* pPlayer_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyManager_PlayItemAnimOnClose(char* self)
{
    struct Local60 {
        uint64_t f0;
        char* f8;
    };
    Local60 out1;
    char* value1 = *reinterpret_cast<char**>((self + 0x1B0));
    if (value1 != 0) {
        char* value2 = pPlayer_2;
        char* value3 = *reinterpret_cast<char**>((value2 + 0x300));
        uint8_t result4 = AIProcess_FindSpecialIdletoPlay(value3, value2, DO_ACTION_ACTIVATE, value1, 0x0);
        if (result4 == 0) {
            char* value5 = *reinterpret_cast<char**>((self + 0x1B0));
            char* value6 = StimpakObject_pForm;
            if (value5 != value6) {
                BGSObjectInstance_ctor_TESForm(&out1, value5, 0);
                char* value8 = pPlayer_2;
                char* value9 = BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
                ActorEquipManager_EquipObject(value9, value8, &out1, 0, 0x1, 0x0, 0x0, 0x1, 0x1, 0x0, 0x0);
                char* value11 = out1.f8;
                if (value11 != 0) {
                    long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value11 + 0x8)));
                    if (interlockedDecrement == 0) {
                        char* value13 = *reinterpret_cast<char**>(value11);
                        (*reinterpret_cast<void (***)(char*, uint32_t)>(value11))[0](value11, 1);
                    }
                }
            }
            *reinterpret_cast<char**>((self + 0x1B0)) = 0;
        }
    }
}
}   // namespace ns_PipboyManager_PlayItemAnimOnClose

// @f4 0x140c20120  game/interface/PipboyManager.cpp:218
namespace ns_PipboyManager_Get3DRendererName {
void InterfaceStrings_QPipboyMenu();

void PipboyManager_Get3DRendererName(void)
{
    InterfaceStrings_QPipboyMenu();
    return;
}
}   // namespace ns_PipboyManager_Get3DRendererName

// @f4 0x140c20130  game/interface/PipboyManager.cpp:1043
namespace ns_PipboyManager_ShouldHandleEvent {
// The sub-object's vtable: slot 1 reports readiness.  src: reasoned name
struct BSTriShape {
    void* m_pad00;                       // +0x00
    bool (*slot1)(void* self);           // +0x08
};

// The sub-object at +0x38.  src: reasoned name
struct SubObject {
    BSTriShape* m_pVTable;   // +0x00
};

// The pipboy manager object.  src: RTTI (PipboyManager)
struct PipboyManager {
    uint8_t m_pad00[0x38];
    SubObject m_kSub38;      // +0x38
    uint8_t m_pad40[0x17c];
    uint8_t m_ucField1bc;    // +0x1bc
};

// Tells whether the manager is ready or flagged.  src: RTTI (PipboyManager,
// virtual function slot 1)
//
// Keeping the readiness result in a local bool makes cl branch to the shared
// `mov al, 1` tail and compare the flag byte against al (known zero) with
// `cmp byte [rbx+0x1bc], al`.
bool PipboyManager_ShouldHandleEvent(PipboyManager* self)
{
    SubObject* pSub = &self->m_kSub38;
    bool bReady = pSub->m_pVTable->slot1(pSub);

    if (!bReady && self->m_ucField1bc == 0)
        return false;

    return true;
}
}   // namespace ns_PipboyManager_ShouldHandleEvent

// @f4 0x140c20170  game/interface/PipboyManager.cpp:1053
namespace ns_PipboyManager_HandleEvent_ThumbstickEvent {
class Object {
public:
    virtual ~Object();
    uint8_t pad08[0x1c];
    mutable int32_t handled;
    uint8_t pad28[0x8];
    int32_t idCode;
    uint8_t pad34[0x4];
};

// src: RTTI
class ThumbstickEvent : public Object {
public:
    float fXValue;
    float fYValue;
    int32_t ePrevDir;
    int32_t eCurrDir;
};

class EventSink {
public:
    virtual ~EventSink();
};

class Object2 {
public:
    virtual ~Object2();
    virtual bool ShouldHandleEvent(const Object* apEvent);
    virtual void unk08(const void* apEvent);
    virtual void unk10(const void* apEvent);
    // src: PC_PDB_2019 0x14128b8b0
    virtual void HandleEvent(const ThumbstickEvent* apEvent);
    bool bInputEventHandlingEnabled;
};

class Inventory3DManager : public Object2 {
public:
    uint8_t pad10[0x130];
};

struct Point2 {
    float x;
    float y;
    Point2(float afX, float afY) : x(afX), y(afY) {}
    Point2& operator=(const Point2& aRhs)
    {
        x = aRhs.x;
        y = aRhs.y;
        return *this;
    }
};

// src: PC_PDB_2019 0x140c21580
class PipboyManager : public EventSink, public Object2 {
public:
    virtual void HandleEvent(const ThumbstickEvent* apEvent);

    uint8_t pad18[0x14];
    Point2 NewInput;
    uint8_t pad34[0xc];
    Inventory3DManager _3DModelManager;
    uint8_t pad180[0x45];
    bool bPipboyExamineDirtyFlag;

protected:
    void SmoothInput();  // src: PC_PDB_2019 0x140c21580
    void SetInputGraphVariables();  // src: PC_PDB_2019 0x140c20fb0
};

// src: PC_PDB_2019 0x140c20170
void PipboyManager::HandleEvent(const ThumbstickEvent* apEvent)
{
    if (_3DModelManager.ShouldHandleEvent(apEvent)) {
        _3DModelManager.HandleEvent(apEvent);
        return;
    }
    if (apEvent->idCode == 12) {
        NewInput = Point2(apEvent->fXValue, apEvent->fYValue);
        SmoothInput();
        SetInputGraphVariables();
        bPipboyExamineDirtyFlag = true;
        apEvent->handled = 2;
    }
}
}   // namespace ns_PipboyManager_HandleEvent_ThumbstickEvent

// @f4 0x140c203b0  game/interface/PipboyManager.cpp:1076
namespace ns_PipboyManager_HandleEvent_ButtonEvent {
typedef uint64_t (*MemberCallback_1d)(uint64_t);
typedef uint64_t (*MemberCallback_3e)(uint64_t, uint64_t);

uint64_t PipboyManager_HandleEvent(uint64_t self, uint64_t apEvent)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(self + 0x38);
    const uint64_t callResult291 = (*reinterpret_cast<const MemberCallback_1d*>(value151 + 0x8))((self + 0x38));
    if (!(static_cast<uint8_t>(callResult291) == 0)) {
        const uint64_t value361 = *reinterpret_cast<const uint64_t*>(self + 0x38);
        return (*reinterpret_cast<const MemberCallback_3e*>(value361 + 0x40))(self + 0x38, apEvent);
    } else {
        const uint8_t value661 = *reinterpret_cast<const uint8_t*>(self + 0x1bc);
        if (!(value661 == 0)) {
            *reinterpret_cast<uint32_t*>(apEvent + 0x24) = 2;
        }
        return callResult291;
    }
}
}   // namespace ns_PipboyManager_HandleEvent_ButtonEvent

// @f4 0x140c205e0  game/interface/PipboyManager.cpp:880
namespace ns_PipboyManager_EnableRenderer {
void Interface3D_Renderer_Enable(void*, int);
void Interface3D_Renderer_Disable(void*);
void* Interface3D_Renderer_GetByName(void*);
void* InterfaceStrings_QPipboyMenu();

void PipboyManager_EnableRenderer(void*, bool abEnable)
{
    void* result = Interface3D_Renderer_GetByName(InterfaceStrings_QPipboyMenu());
    if (result != 0) {
        if (abEnable != 0) {
            Interface3D_Renderer_Enable(result, 0);
            return;
        }
        Interface3D_Renderer_Disable(result);
    }
}
}   // namespace ns_PipboyManager_EnableRenderer

// @f4 0x140c20630  game/interface/PipboyManager.cpp:896
namespace ns_PipboyManager_GetRendererEnabled {
uint64_t InterfaceStrings_QPipboyMenu();
uint64_t Interface3D_Renderer_GetByName(uint64_t);

uint64_t PipboyManager_GetRendererEnabled()
{
    const uint64_t callResult1 = InterfaceStrings_QPipboyMenu();
    const uint64_t callResult2 = Interface3D_Renderer_GetByName(callResult1);
    if (!(callResult2 == 0)) {
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(callResult2 + 0x4c);
        return static_cast<uint64_t>(static_cast<uint32_t>(value3));
    }
    return callResult2;
}
}   // namespace ns_PipboyManager_GetRendererEnabled

// @f4 0x140c20660  game/interface/PipboyManager.cpp:859
namespace ns_PipboyManager_Revert {
// addr: 0x140c20660
// src: public symbol PC_PDB_2019 0x140c20660
// PipboyManager::Revert(BGSLoadGameBuffer*)

struct NiPoint2
{
    float x;
    float y;

    NiPoint2& operator=(const NiPoint2& other)
    {
        x = other.x;
        y = other.y;
        return *this;
    }
};

extern NiPoint2 BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint32_t InventoryInterface_Handle_INVALID_HANDLE;

struct LocalBGSLoadGameBuffer;

// BSTValueEventSource<IsPipboyActiveEvent>::SetValueIfDifferent, InventoryInterface::Handle::operator=
extern bool BSTValueEventSource_IsPipboyActiveEvent_SetValueIfDifferent(void* self, const bool& value);
extern void* InventoryInterface_Handle_operator_assign(void* self, const uint32_t& value);
class LocalIsPipboyActiveEvent;

template <class T>
class LocalBSTValueEventSource
{
public:
    bool SetValueIfDifferent(const bool& value)
    {
        return BSTValueEventSource_IsPipboyActiveEvent_SetValueIfDifferent(this, value);
    }
    uint8_t pad00[0x18];
};

class Handle
{
public:
    class LocalHandle
    {
    public:
        LocalHandle& operator=(const uint32_t& value)
        {
            return *static_cast<LocalHandle*>(InventoryInterface_Handle_operator_assign(this, value));
        }
        uint32_t value;
    };
};

class PipboyManager
{
public:
    void PipboyManager_Revert(LocalBGSLoadGameBuffer* buffer);

    uint8_t pad00[0x24];
    NiPoint2 InputVector;
    NiPoint2 NewInput;
    uint8_t pad34[0x180 - 0x34];
    uint64_t pHolotapeToLoad;
    uint64_t pTerminalToLoad;
    uint8_t pad190[0x1a8 - 0x190];
    uint32_t eLoweringReason;
    uint8_t pad1ac[4];
    uint64_t pItemAnimOnClose;
    uint32_t FastTravelLocation;
    Handle::LocalHandle inspectHandle;
    uint32_t InspectRequestStack;
    uint32_t field1c4;
    LocalBSTValueEventSource<LocalIsPipboyActiveEvent> pipboyActive;
    uint16_t field1e0;
};

void PipboyManager::PipboyManager_Revert(LocalBGSLoadGameBuffer* __formal)
{
    InputVector = BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
    NewInput = BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
    pHolotapeToLoad = 0;
    pTerminalToLoad = 0;
    eLoweringReason = 0;
    field1c4 = 0;
    bool active = false;
    pipboyActive.SetValueIfDifferent(active);
    field1e0 = 0;
    pItemAnimOnClose = 0;
    FastTravelLocation = BSUntypedPointerHandle_21_5_hNull;
    inspectHandle = InventoryInterface_Handle_INVALID_HANDLE;
    InspectRequestStack = 0;
}
}   // namespace ns_PipboyManager_Revert

// @f4 0x140c20720  game/interface/PipboyManager.cpp:904
namespace ns_PipboyManager_TriggerScreenEffect {
struct PipBoyScreen;

int BSRandom_Int_2(int arg0, int arg1);
void PipboyManager_TriggerLargeBurst(PipBoyScreen* screen);
void PipboyManager_TriggerSmallBurst(PipBoyScreen* screen);
void PipboyManager_TriggerShudder(PipBoyScreen* screen);
void PipboyManager_TriggerVHold(PipBoyScreen* screen);
void UIUtils_PlayPipboySound(const char* name);
extern int iPipboyTabVariationChance_uValue_str;
extern int iPipboyCategoryVariationChance_uValue_str;

void PipboyManager_TriggerScreenEffect(PipBoyScreen* screen, int aeType)
{
    int value = BSRandom_Int_2(0, 100);
    switch (aeType) {
    case 0:
        PipboyManager_TriggerVHold(screen);
        break;
    case 1:
        if (value < iPipboyTabVariationChance_uValue_str) {
            PipboyManager_TriggerShudder(screen);
        } else {
            PipboyManager_TriggerSmallBurst(screen);
        }
        UIUtils_PlayPipboySound("UIPipBoyScreenBurstStatic");
        break;
    case 2:
        if (value < iPipboyCategoryVariationChance_uValue_str) {
            PipboyManager_TriggerVHold(screen);
        } else {
            PipboyManager_TriggerLargeBurst(screen);
        }
        UIUtils_PlayPipboySound("UIPipBoyScreenBurstStatic");
        break;
    case 3:
        if (value < iPipboyTabVariationChance_uValue_str) {
            PipboyManager_TriggerShudder(screen);
        }
        break;
    case 4:
        PipboyManager_TriggerVHold(screen);
        UIUtils_PlayPipboySound("UIPipBoyScreenBurstStatic");
        break;
    }
}
}   // namespace ns_PipboyManager_TriggerScreenEffect

// @f4 0x140c20840  game/interface/PipboyManager.cpp:940
namespace ns_PipboyManager_TriggerLargeBurst {
extern "C" void* InterfaceStrings_QPipboyMenu();
extern "C" void* Interface3D_Renderer_GetByName(void* self);
extern "C" void* Interface3D_Renderer_Offscreen_QPipboyEffectControl(void* self);

extern "C" float fPipboyLargeBurstIntensity_uValue_str;
extern "C" float fPipboyLargeBurstFadeRate_uValue_str;

extern "C" void PipboyManager_TriggerLargeBurst()
{
    void* obj = Interface3D_Renderer_GetByName(InterfaceStrings_QPipboyMenu());
    if (obj != nullptr) {
        float one = fPipboyLargeBurstIntensity_uValue_str;
        float four = fPipboyLargeBurstFadeRate_uValue_str;
        void* result = Interface3D_Renderer_Offscreen_QPipboyEffectControl(obj);
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(result) + 0x44) = one;
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(result) + 0x48) = four;
    }
}
}   // namespace ns_PipboyManager_TriggerLargeBurst

// @f4 0x140c208a0  game/interface/PipboyManager.cpp:945
namespace ns_PipboyManager_TriggerSmallBurst {
extern "C" void* InterfaceStrings_QPipboyMenu();
extern "C" void* Interface3D_Renderer_GetByName(void* self);
extern "C" void* Interface3D_Renderer_Offscreen_QPipboyEffectControl(void* self);

extern "C" float fPipboySmallBurstIntensity_uValue_str;
extern "C" float fPipboySmallBurstFadeRate_uValue_str;

extern "C" void PipboyManager_TriggerSmallBurst()
{
    void* obj = Interface3D_Renderer_GetByName(InterfaceStrings_QPipboyMenu());
    if (obj != nullptr) {
        float one = fPipboySmallBurstIntensity_uValue_str;
        float four = fPipboySmallBurstFadeRate_uValue_str;
        void* result = Interface3D_Renderer_Offscreen_QPipboyEffectControl(obj);
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(result) + 0x44) = one;
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(result) + 0x48) = four;
    }
}
}   // namespace ns_PipboyManager_TriggerSmallBurst

// @f4 0x140c20900  game/interface/PipboyManager.cpp:950
namespace ns_PipboyManager_TriggerShudder {
extern "C" void* InterfaceStrings_QPipboyMenu();
extern "C" void* Interface3D_Renderer_GetByName(void* self);
extern "C" void* Interface3D_Renderer_Offscreen_QPipboyEffectControl(void* self);
extern "C" float fPipboyShudderIntensity_uValue_str;
extern "C" float fPipboyShudderDuration_uValue_str;

struct Cls {
    uint8_t unk00[0x4c];
    uint32_t u4c;
    uint8_t unk50[0xc];
    float f5c;
    float f60;
};

extern "C" void PipboyManager_TriggerShudder()
{
    void* a = InterfaceStrings_QPipboyMenu();
    void* b = Interface3D_Renderer_GetByName(a);
    if (b != nullptr) {
        float f6 = fPipboyShudderIntensity_uValue_str;
        float f7 = fPipboyShudderDuration_uValue_str;
        Cls* c = static_cast<Cls*>(Interface3D_Renderer_Offscreen_QPipboyEffectControl(b));
        c->f5c = f6;
        c->f60 = f7;
        c->u4c = 0;
    }
}
}   // namespace ns_PipboyManager_TriggerShudder

// @f4 0x140c20960  game/interface/PipboyManager.cpp:955
namespace ns_PipboyManager_TriggerVHold {
extern "C" void* InterfaceStrings_QPipboyMenu();
extern "C" void* Interface3D_Renderer_GetByName(void* self);
extern "C" void* Interface3D_Renderer_Offscreen_QPipboyEffectControl(void* self);
extern "C" float fPipboyVerticalHoldCount_uValue_str;
extern "C" float fPipboyVerticalHoldRate_uValue_str;

extern "C" void PipboyManager_TriggerVHold()
{
    void* a = InterfaceStrings_QPipboyMenu();
    void* b = Interface3D_Renderer_GetByName(a);
    if (b != nullptr) {
        float f6 = fPipboyVerticalHoldCount_uValue_str;
        float f7 = fPipboyVerticalHoldRate_uValue_str;
        void* c = Interface3D_Renderer_Offscreen_QPipboyEffectControl(b);
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(c) + 0x58) = f6;
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(c) + 0x64) = f7;
    }
}
}   // namespace ns_PipboyManager_TriggerVHold

// @f4 0x140c209c0  game/interface/PipboyManager.cpp:960
namespace ns_PipboyManager_TriggerVScan {
char* InterfaceStrings_QPipboyMenu();
char* Interface3D_Renderer_GetByName(char*);
char* Interface3D_Renderer_Offscreen_QPipboyEffectControl(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyManager_TriggerVScan()
{
    char* result1 = InterfaceStrings_QPipboyMenu();
    char* result2 = Interface3D_Renderer_GetByName(result1);
    if (result2 != 0) {
        char* result3 = Interface3D_Renderer_Offscreen_QPipboyEffectControl(result2);
        *reinterpret_cast<uint32_t*>((result3 + 0x50)) = 0;
    }
}
}   // namespace ns_PipboyManager_TriggerVScan

// @f4 0x140c209f0  game/interface/PipboyManager.cpp:965
namespace ns_PipboyManager_TriggerFlicker {
char* InterfaceStrings_QPipboyMenu();
char* Interface3D_Renderer_GetByName(char*);
char* Interface3D_Renderer_Offscreen_QPipboyEffectControl(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyManager_TriggerFlicker()
{
    char* result1 = InterfaceStrings_QPipboyMenu();
    char* result2 = Interface3D_Renderer_GetByName(result1);
    if (result2 != 0) {
        char* result3 = Interface3D_Renderer_Offscreen_QPipboyEffectControl(result2);
        *reinterpret_cast<uint32_t*>((result3 + 0x54)) = 0;
    }
}
}   // namespace ns_PipboyManager_TriggerFlicker

// @f4 0x140c20b00  game/interface/PipboyManager.cpp:379
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PipboyManager_InitPipboy {
#define NIPOINT3_SPECIAL_MEMBERS

class Actor;
enum COMMAND_TYPE { kNoCommand, kPipboyCommand = 9 };
enum WEAPON_CULL_TYPE { kDefaultCull };
class AIProcess {
  public:
    bool SetWeaponBonesCulled(const Actor &, bool, WEAPON_CULL_TYPE);
    COMMAND_TYPE QCommandType();
    void SetCommandType(COMMAND_TYPE);
};
class Actor {
  public:
    char referenceState[0x120];
    unsigned flags;
    char actorData[0x300 - 0x124];
    AIProcess *currentProcess;
    AIProcess *GetProcess() const { return currentProcess; }
    void ClearAttackStates();
};
class PlayerCharacter : public Actor {
  public:
    bool IsPipboyLightOn() const;
    void ShowPipboyLight(bool, bool);
};
extern PlayerCharacter *pPlayer_2;
namespace PowerArmor {
bool QActorInPowerArmor(const Actor &);
}
namespace UIUtils {
void PlayPipboySound(const char *);
}
namespace BGSAudio {
BGSSoundDescriptorForm *GetSoundDescriptor(const char *);
}
extern BSAudioManager &BSAudioManager_QInstance();
namespace BSAudioUtil {
unsigned short ClampFadeTimeSeconds(float);
}
class Inventory3DManager {
  public:
    char inputUser[16];
    unsigned char flags;
    char inventoryState[0xe8 - 0x11];
    signed char disableInputUserCount;
    char renderState[0x140 - 0xe9];
    void Begin3D();
    void SetModelScreenPosition(const NiPoint3 &, bool);
    void SetModelScale(float);
};
extern BSInputDeviceManager *BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern bool BSInputDeviceManager_QUsingGamepad(const BSInputDeviceManager *);
extern MenuCursor *BSTSingletonSDMBase_pinstanceS_MenuCursor;
class ImageSpaceModifierInstanceForm {
  public:
    static ImageSpaceModifierInstanceForm *Trigger(const BSFixedString &);
};
extern BSFixedString strPipboyIMod;
class ImageSpaceEffect {
  public:
    struct Methods {
        void *beforeIsActive[8];
        bool (*IsActive)(ImageSpaceEffect *);
    };
    Methods *methods;
    bool bIsActive;
};
class ImageSpaceManager {
  public:
    char scissorAndArrayBase[24];
    ImageSpaceEffect **effects;
    char imageSpaceState[0x1b0 - 0x20];
    unsigned ForceNoBokehDepthOfField;
};
extern ImageSpaceManager *ImageSpaceManager_pInstance;
extern bool ImageSpaceEffectGetHit_bDisable, ImageSpaceEffectRadialBlur_bDisable, ImageSpaceEffectFullScreenBlur_bDisable, ImageSpaceEffectPipboyScreen_bPowerArmorPipboy;
extern unsigned ImageSpaceEffectTemporalAA_MaskS;
namespace BSGraphics {
class RenderTargetManager;
}
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern void BSGraphics_RenderTargetManager_SetEnableDynamicResolution(BSGraphics::RenderTargetManager *, bool);
extern SettingT<INISettingCollection> fPipboyLoopFadeTimeSeconds;
extern SettingT<INISettingCollection> fPipboy3DItemScreenPosX, fPipboy3DItemScreenPosY, fPipboy3DItemScale;
extern SettingT<INISettingCollection> fPipboy3DItemPAScreenPosX, fPipboy3DItemPAScreenPosY,
    fPipboy3DItemPAScale;
extern SettingT<INISettingCollection> uPipboyConstraintTLX, uPipboyConstraintTLY, uPipboyConstraintWidth,
    uPipboyConstraintHeight;
extern SettingT<INISettingCollection> uPipboyConstraintTLX_PowerArmor, uPipboyConstraintTLY_PowerArmor,
    uPipboyConstraintWidth_PowerArmor, uPipboyConstraintHeight_PowerArmor;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned saved;
    explicit MemoryContext(unsigned context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = saved; }
};
template <class T> class BSTValueEventSource {
  public:
    void *base;
    bool value, hasValue;
    BSSpinLock DataLock;
    bool SetValueIfDifferent(const bool &);
};
class PipboyManager {
    char eventBases[0x1c];
    BSSoundHandle hPipboyHumSound;
    char inputAndDebug[0x40 - 0x24];
    Inventory3DManager _3DModelManager;
    char openingState[0x1c8 - 0x180];
    BSTValueEventSource<IsPipboyActiveEvent> bPipboyActive;
    char closingState[4];
    bool _WasMotionBlurActive, _WasPipboyLightActive;

  protected:
    bool IsActive() {
        BSAutoLock<BSSpinLock> lock(bPipboyActive.DataLock);
        return bPipboyActive.value;
    }
    void EnablePipboyShader();
    void InitPipboy() throw();
};

// src: PC_PDB_2019 0x140c20b00
void PipboyManager::InitPipboy() throw() {
    MemoryContext context(0x42);
    if (IsActive())
        return;
    if (pPlayer_2->currentProcess)
        pPlayer_2->currentProcess->SetWeaponBonesCulled(*pPlayer_2, true, kDefaultCull);
    pPlayer_2->ClearAttackStates();
    if (pPlayer_2->GetProcess()->QCommandType() == kPipboyCommand)
        pPlayer_2->currentProcess->SetCommandType(kNoCommand);
    if (PowerArmor::QActorInPowerArmor(*pPlayer_2))
        UIUtils::PlayPipboySound("UIPipBoyAccessPowerArmorUp");
    const BSISoundDescriptor *sound = BGSAudio::GetSoundDescriptor("UIPipBoyHumLP");
    BSAudioManager_QInstance().GetSoundHandle(hPipboyHumSound, *sound, 0, 0, 0);
    hPipboyHumSound.FadeInPlay(BSAudioUtil::ClampFadeTimeSeconds(fPipboyLoopFadeTimeSeconds.uValue.f));
    bool powerArmor = PowerArmor::QActorInPowerArmor(*pPlayer_2);
    _3DModelManager.Begin3D();
    NiPoint3 itemLoc(powerArmor ? fPipboy3DItemPAScreenPosX.uValue.f : fPipboy3DItemScreenPosX.uValue.f,
                     powerArmor ? fPipboy3DItemPAScreenPosY.uValue.f : fPipboy3DItemScreenPosY.uValue.f,
                     1.0f);
    _3DModelManager.SetModelScreenPosition(itemLoc, true);
    _3DModelManager.SetModelScale(powerArmor ? fPipboy3DItemPAScale.uValue.f : fPipboy3DItemScale.uValue.f);
    _3DModelManager.flags |= 0x20;
    ++_3DModelManager.disableInputUserCount;
    ImageSpaceEffectGetHit_bDisable = true;
    ImageSpaceEffectRadialBlur_bDisable = true;
    ImageSpaceEffectFullScreenBlur_bDisable = true;
    ImageSpaceEffect *motionBlur = ImageSpaceManager_pInstance->effects[10];
    _WasMotionBlurActive = motionBlur->methods->IsActive(motionBlur);
    ImageSpaceManager_pInstance->effects[10]->bIsActive = false;
    if (!(pPlayer_2->flags & 2))
        ImageSpaceModifierInstanceForm::Trigger(strPipboyIMod);
    ImageSpaceEffectPipboyScreen_bPowerArmorPipboy = PowerArmor::QActorInPowerArmor(*pPlayer_2);
    ImageSpaceEffectTemporalAA_MaskS = ImageSpaceEffectPipboyScreen_bPowerArmorPipboy ? 3 : 1;
    BSGraphics_RenderTargetManager_SetEnableDynamicResolution(&BSGraphics_gRenderTargetManager, false);
    ++ImageSpaceManager_pInstance->ForceNoBokehDepthOfField;
    EnablePipboyShader();
    if (BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)) {
        if (PowerArmor::QActorInPowerArmor(*pPlayer_2))
            BSTSingletonSDMBase_pinstanceS_MenuCursor->SetCursorConstraintsRaw(
                uPipboyConstraintTLX_PowerArmor.uValue.u, uPipboyConstraintTLY_PowerArmor.uValue.u,
                uPipboyConstraintWidth_PowerArmor.uValue.u, uPipboyConstraintHeight_PowerArmor.uValue.u);
        else
            BSTSingletonSDMBase_pinstanceS_MenuCursor->SetCursorConstraintsRaw(
                uPipboyConstraintTLX.uValue.u, uPipboyConstraintTLY.uValue.u, uPipboyConstraintWidth.uValue.u,
                uPipboyConstraintHeight.uValue.u);
    } else
        BSTSingletonSDMBase_pinstanceS_MenuCursor->ClearConstraints();
    _WasPipboyLightActive =
        PowerArmor::QActorInPowerArmor(*pPlayer_2) ? false : pPlayer_2->IsPipboyLightOn();
    if (_WasPipboyLightActive)
        pPlayer_2->ShowPipboyLight(false, true);
    bPipboyActive.SetValueIfDifferent(true);
}
}   // namespace ns_PipboyManager_InitPipboy
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140c211f0  game/interface/PipboyManager.cpp:331
namespace ns_PipboyManager_GetLoadMenuImmediate {
char* InterfaceStrings_QPipboyMenu();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool PipboyManager_GetLoadMenuImmediate(char* self, char* arMenuName)
{
    char* result1 = InterfaceStrings_QPipboyMenu();
    char* value2 = *reinterpret_cast<char**>(result1);
    char* value3 = *reinterpret_cast<char**>(arMenuName);
    bool value4 = value3 == value2;
    return value4;
}
}   // namespace ns_PipboyManager_GetLoadMenuImmediate

// @f4 0x140c21220  game/interface/PipboyManager.cpp:338
namespace ns_PipboyManager_GetAnimationsAllowed {
extern void* pPlayer_2;

uint8_t PowerArmor_QActorInPowerArmor(void*);

bool PipboyManager_GetAnimationsAllowed()
{
    return PowerArmor_QActorInPowerArmor(pPlayer_2) == 0;
}
}   // namespace ns_PipboyManager_GetAnimationsAllowed

// @f4 0x140c21240  game/interface/PipboyManager.cpp:1120
namespace ns_PipboyManager_EnablePipboyShader {
struct NiAVObject { // src: PDB 1.10.155
    void* vtable; // +0x00
    char pad08[0x100]; // +0x08 to +0x108
    unsigned __int64 Flags; // +0x108

    bool IsFadeCandidate() const {
        unsigned __int64 flags = Flags;
        return ((flags >> 14) & 1) != 0;
    }
};

struct NiPointerNode { // src: PDB 1.10.155
    NiAVObject* m_pObject; // +0x00
};

struct PlayerCharacter { // src: PDB 1.10.155
    void* vtable; // +0x00
};

struct PowerArmorGeometry { // src: PDB 1.10.155
    char pad0[1];
};

struct EffectControl { // src: PDB 1.10.155
    char pad0[0x40];
    bool bDoScanlines; // +0x40
};

struct Renderer { // src: PDB 1.10.155
    char pad0[0x4E];
    bool bHideScreenWhenDisabled; // +0x4E
    char pad4F[5];
    bool bUseFullPremultAlpha; // +0x54
    char pad55[0x1A3];
    float fMenuDiffuseIntensityPA; // +0x1F8
    float fMenuEmitIntensityPA; // +0x1FC
    float fMenuDiffuseIntensityWA; // +0x200
    float fMenuEmitIntensityWA; // +0x204
};

struct Inventory3DManager { // src: PDB 1.10.155
    char pad0[0xC0];
    BSFixedString str3DRendererName; // +0xC0 (absolute 0x100)
};

class PipboyManager { // src: PC_PDB_2019 0x140c21240
    char pad0[0x40];
    Inventory3DManager _3DModelManager; // +0x40
protected:
    void EnablePipboyShader(); // src: PC_PDB_2019 0x140c21240
};

extern "C" {
extern float fPipboyScreenDiffuseIntensity_uValue_str;
extern float fPipboyScreenDiffuseIntensityPA_uValue_str;
extern float fPipboyScreenEmitIntensity_uValue_str;
extern float fPipboyScreenEmitIntensityPA_uValue_str;
extern float BSShaderManager_St_fPipboyScreenEmitIntensity;
extern PowerArmorGeometry* BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry; // PowerArmorGeometry singleton instance
extern BSFixedString standardScreenGeomName; // standardScreenGeomName
extern PlayerCharacter* pPlayer_2; // player reference handle

bool PowerArmor_QActorInPowerArmor(PlayerCharacter* player); // PowerArmor::QActorInPowerArmor
Renderer* Interface3D_Renderer_Create(const BSFixedString* name, int uidp, double depth, bool enabled); // Renderer::Create
void Interface3D_Renderer_Enable(Renderer* renderer, bool enable); // Renderer::Enable
Renderer* Interface3D_Renderer_GetByName(const BSFixedString* name); // Renderer::GetByName
void Interface3D_Renderer_MainScreen_SetBackgroundMode(Renderer* renderer, int mode); // Renderer::MainScreen_SetBackgroundMode
void Interface3D_Renderer_MainScreen_SetScreenAttached3D(Renderer* renderer, NiAVObject* node); // Renderer::MainScreen_SetScreenAttached3D
void Interface3D_Renderer_MainScreen_SetWorldAttached3D(Renderer* renderer, NiAVObject* node); // Renderer::MainScreen_SetWorldAttached3D
void Interface3D_Renderer_Offscreen_SetRenderTargetSize(Renderer* renderer, int mode); // Renderer::Offscreen_SetRenderTargetSize
void Interface3D_Renderer_Offscreen_SetDisplayMode(Renderer* renderer, int mode, const BSFixedString* name, void* unused); // Renderer::Offscreen_SetDisplayMode
void Interface3D_Renderer_Offscreen_SetPostEffect(Renderer* renderer, int effect); // Renderer::Offscreen_SetPostEffect
EffectControl* Interface3D_Renderer_Offscreen_QPipboyEffectControl(Renderer* renderer); // Renderer::Offscreen_QPipboyEffectControl
void PipboyManager_RefreshPipboyRenderSurface(PipboyManager* self); // PipboyManager::RefreshPipboyRenderSurface
void PowerArmorGeometry_ShowPipboyPAGeometry(PowerArmorGeometry* geometry); // PowerArmorGeometry::ShowPipboyPAGeometry
void PowerArmorGeometry_HidePipboyPAGeometry(PowerArmorGeometry* geometry); // PowerArmorGeometry::HidePipboyPAGeometry
NiPointerNode* PowerArmorGeometry_GetPipboyPAGeometry(PowerArmorGeometry* geometry); // PowerArmorGeometry::GetPipboyPAGeometry
void BSFixedString_operator_assign(BSFixedString* destination, const BSFixedString* source); // BSFixedString::operator=
const BSFixedString* BSFixedString_QString(const BSFixedString* source); // BSFixedString::QString
const BSFixedString* InterfaceStrings_QPipboyMenu(); // InterfaceStrings::QPipboyMenu
}

void PipboyManager::EnablePipboyShader() // src: PC_PDB_2019 0x140c21240
{
    bool inPowerArmor = PowerArmor_QActorInPowerArmor(pPlayer_2);
    const BSFixedString* menuName = InterfaceStrings_QPipboyMenu();
    Renderer* renderer = Interface3D_Renderer_GetByName(menuName);
    if (renderer == nullptr) {
        menuName = InterfaceStrings_QPipboyMenu();
        renderer = Interface3D_Renderer_Create(menuName, UIDP_STANDARD, 0.0, false);
    }
    BSFixedString_operator_assign(&this->_3DModelManager.str3DRendererName, InterfaceStrings_QPipboyMenu());
    Interface3D_Renderer_Enable(renderer, false);
    Interface3D_Renderer_MainScreen_SetBackgroundMode(renderer, Interface3D::BG_LIVE);
    if (inPowerArmor) {
        PowerArmorGeometry* geometry = BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;
        if (geometry != nullptr) {
            PowerArmorGeometry_ShowPipboyPAGeometry(geometry);
            geometry = BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;
        }
        NiPointerNode* geometryHandle = PowerArmorGeometry_GetPipboyPAGeometry(geometry);
        if (geometryHandle->m_pObject != nullptr) {
            NiAVObject* node = PowerArmorGeometry_GetPipboyPAGeometry(BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry)->m_pObject;
            NiAVObject* attached;
            if (node->IsFadeCandidate()) {
                attached = ((NiAVObject* (__fastcall*)(NiAVObject*))((void**)node->vtable)[0x30 / 8])(node); // IsFadeNode // src: PDB 1.10.155
            } else {
                attached = nullptr;
            }
            Interface3D_Renderer_MainScreen_SetScreenAttached3D(renderer, attached);
        }
        renderer->bUseFullPremultAlpha = true;
        Interface3D_Renderer_Offscreen_SetDisplayMode(renderer, Interface3D::SM_SCREEN_ATTACHED, BSFixedString_QString(&standardScreenGeomName), nullptr);
    } else {
        PipboyManager_RefreshPipboyRenderSurface(this);
        PlayerCharacter* player = pPlayer_2;
        NiAVObject* player3D = ((NiAVObject* (__fastcall*)(PlayerCharacter*))((void**)player->vtable)[0x460 / 8])(player); // Get3D // src: PDB 1.10.155
        Interface3D_Renderer_MainScreen_SetWorldAttached3D(renderer, player3D);
        PowerArmorGeometry* geometry = BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;
        if (geometry != nullptr) {
            PowerArmorGeometry_HidePipboyPAGeometry(geometry);
        }
    }
    EffectControl* effect = Interface3D_Renderer_Offscreen_QPipboyEffectControl(renderer);
    effect->bDoScanlines = !inPowerArmor;
    Interface3D_Renderer_Offscreen_SetRenderTargetSize(renderer, Interface3D::OM_PIPBOY);
    Interface3D_Renderer_Offscreen_SetPostEffect(renderer, Interface3D::PE_PIPBOY);
    renderer->bHideScreenWhenDisabled = inPowerArmor;
    Interface3D_Renderer_Enable(renderer, false);
    if (inPowerArmor) {
        float emitIntensity = fPipboyScreenEmitIntensityPA_uValue_str;
        renderer->fMenuDiffuseIntensityPA = fPipboyScreenDiffuseIntensityPA_uValue_str;
        renderer->fMenuEmitIntensityPA = emitIntensity;
        BSShaderManager_St_fPipboyScreenEmitIntensity = fPipboyScreenEmitIntensityPA_uValue_str;
    } else {
        float emitIntensity = fPipboyScreenEmitIntensity_uValue_str;
        renderer->fMenuDiffuseIntensityWA = fPipboyScreenDiffuseIntensity_uValue_str;
        renderer->fMenuEmitIntensityWA = emitIntensity;
    }
}
}   // namespace ns_PipboyManager_EnablePipboyShader

// @f4 0x140c21420  game/interface/PipboyManager.cpp:1166
char* InterfaceStrings_QPipboyMenu();
char* Interface3D_Renderer_GetByName(char*);
void Interface3D_Renderer_Disable(char*);
void Interface3D_Renderer_Release(char*);
void BSFixedString_ctor_char(char*, char*);
void atexit_atonexit(char*);
void BSFixedString_operator_assign(char*, char*);
void PowerArmorGeometry_HidePipboyPAGeometry(char*);
extern char atexit_BSFixedString_QEmptyString_empty[];
extern char str_empty[];
extern char BSFixedString_QEmptyString_empty[];
extern char* BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyManager_DisablePipboyShader(char* self)
{
    char* result1 = InterfaceStrings_QPipboyMenu();
    char* result2 = Interface3D_Renderer_GetByName(result1);
    if (result2 != 0) {
        Interface3D_Renderer_Disable(result2);
        Interface3D_Renderer_Release(result2);
    }
    uint32_t value6 = BSFixedString_QEmptyString_local_static_guard;
    if ((value6 & 1) == 0) {
        uint32_t value7 = value6 | 1;
        BSFixedString_QEmptyString_local_static_guard = value7;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign((self + 0x100), BSFixedString_QEmptyString_empty);
    char* value12 = BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;
    if (value12 != 0) {
        PowerArmorGeometry_HidePipboyPAGeometry(value12);
    }
}

// @f4 0x140c214c0  game/interface/PipboyManager.cpp:757
namespace ns_PipboyManager_ProcessLoweringReason {
extern void* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

bool PowerArmor_QActorInPowerArmor(void* value);
void* InterfaceStrings_QPipboyMenu();
void* Interface3D_Renderer_GetByName(void* value);
void Interface3D_Renderer_Disable(void* value);
void* InterfaceStrings_QBookMenu();
void nsLevelUpMenu_ShowMenu(bool flag);
void UIMessageQueue_AddMessage(void* manager, void* data, int count);

struct PipboyManager
{
    uint8_t unk00[0x1a8];
    uint32_t eLoweringReason;
    void ProcessLoweringReason();
};

void PipboyManager::ProcessLoweringReason()
{
    if ((eLoweringReason != 2 && !PowerArmor_QActorInPowerArmor(pPlayer_2)) || PowerArmor_QActorInPowerArmor(pPlayer_2))
    {
        void* created = InterfaceStrings_QPipboyMenu();
        void* entry = Interface3D_Renderer_GetByName(created);
        if (entry)
            Interface3D_Renderer_Disable(entry);
    }

    switch (eLoweringReason)
    {
    case 1:
    {
        void* manager = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        void* data = InterfaceStrings_QBookMenu();
        UIMessageQueue_AddMessage(manager, data, UIMT_SHOW);
        break;
    }
    case 2:
        nsLevelUpMenu_ShowMenu(true);
        break;
    default:
        break;
    }
}
}   // namespace ns_PipboyManager_ProcessLoweringReason

// @f4 0x140c21630  game/interface/PipboyManager.cpp:1235
namespace ns_PipboyManager_UpdateCursorConstraint {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern unsigned __int64 pPlayer_2;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern unsigned int uPipboyConstraintHeight_PowerArmor_uValue_str;
extern unsigned int uPipboyConstraintWidth_PowerArmor_uValue_str;
extern unsigned int uPipboyConstraintTLY_PowerArmor_uValue_str;
extern unsigned int uPipboyConstraintTLX_PowerArmor_uValue_str;
extern unsigned int uPipboyConstraintHeight_uValue_str;
extern unsigned int uPipboyConstraintWidth_uValue_str;
extern unsigned int uPipboyConstraintTLY_uValue_str;
extern unsigned int uPipboyConstraintTLX_uValue_str;
unsigned char BSInputDeviceManager_QUsingGamepad(unsigned __int64);
unsigned char PowerArmor_QActorInPowerArmor(unsigned __int64);
void MenuCursor_SetCursorConstraintsRaw(unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned int);
void MenuCursor_ClearConstraints(unsigned __int64);

void PipboyManager_UpdateCursorConstraint(void*, bool abEnable)
{
	if ((unsigned char)abEnable)
	{
	unsigned char usingGamepad = BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager);
	if ((unsigned char)usingGamepad)
	{
	unsigned __int64 v0 = usingGamepad;
	unsigned char actorInPowerArmor = PowerArmor_QActorInPowerArmor(pPlayer_2);
	unsigned __int64 v1 = BSTSingletonSDMBase_pinstanceS_MenuCursor;
	if ((unsigned char)actorInPowerArmor)
	{
	unsigned int v2 = uPipboyConstraintHeight_PowerArmor_uValue_str;
	MenuCursor_SetCursorConstraintsRaw(v1, uPipboyConstraintTLX_PowerArmor_uValue_str, uPipboyConstraintTLY_PowerArmor_uValue_str, uPipboyConstraintWidth_PowerArmor_uValue_str, uPipboyConstraintHeight_PowerArmor_uValue_str);
	return;
	}
	unsigned int v3 = uPipboyConstraintHeight_uValue_str;
	MenuCursor_SetCursorConstraintsRaw(v1, uPipboyConstraintTLX_uValue_str, uPipboyConstraintTLY_uValue_str, uPipboyConstraintWidth_uValue_str, uPipboyConstraintHeight_uValue_str);
	return;
	}
	}
	MenuCursor_ClearConstraints(BSTSingletonSDMBase_pinstanceS_MenuCursor);
}
}   // namespace ns_PipboyManager_UpdateCursorConstraint

// @f4 0x140c216d0  game/interface/PipboyManager.cpp:1251
namespace ns_PipboyManager_ShouldAnimateLowering {
struct PipboyManager;

struct PipboyManager
{
	char pad00[0x1a8];
	unsigned int eLoweringReason;
    unsigned char ShouldAnimateLowering();
};

extern unsigned __int64 pPlayer_2;
unsigned char PowerArmor_QActorInPowerArmor(unsigned __int64);

unsigned char PipboyManager::ShouldAnimateLowering()
{
	if (eLoweringReason != 2)
	{
	unsigned char actorInPowerArmor = PowerArmor_QActorInPowerArmor(pPlayer_2);
	unsigned __int64 v0 = actorInPowerArmor;
	if (!(unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_PipboyManager_ShouldAnimateLowering

// @f4 0x140c21710  game/interface/PipboyManager.cpp:832
namespace ns_PipboyManager_StartAnimationGraphListening {
// addr: 0x140c21710
// src: twin of the stop listening routine; PC_PDB_2019 0x140c21710 (PipboyManager::StartAnimationGraphListening)

class PipboyManager;

struct ListeningFunctor
{
    PipboyManager* pManager;
    bool bListen;
    bool bFlag;
};

struct BSAnimationGraphManager
{
    virtual void DeleteThis(int flags);
    void BSAnimationGraphManager_ForEachAnimationGraph_PipboyListeningFunctor(ListeningFunctor& arFunctor);

    volatile long refCount;
};

class IAnimationGraphManagerHolder
{
public:
    virtual void V00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager*& aspOut);
};

struct TESObjectREFR
{
    virtual void R00();
    char pad08[0x40];
};

struct PlayerCharacter : public TESObjectREFR, public IAnimationGraphManagerHolder
{
};

extern PlayerCharacter* pPlayer_2;

inline void Listen(PipboyManager* apManager, bool abListen, PlayerCharacter* apPlayer, BSAnimationGraphManager*& spmanager)
{
    ListeningFunctor hookupFunctor = { apManager, abListen, true };
    if (apPlayer->GetAnimationGraphManagerImpl(spmanager))
        spmanager->BSAnimationGraphManager_ForEachAnimationGraph_PipboyListeningFunctor(hookupFunctor);
}

class PipboyManager
{
public:
    void PipboyManager_StartAnimationGraphListening();
};

void PipboyManager::PipboyManager_StartAnimationGraphListening()
{
    BSAnimationGraphManager* spmanager = 0;
    Listen(this, true, pPlayer_2, spmanager);
    if (BSAnimationGraphManager* p = spmanager)
    {
        if (_InterlockedDecrement(&p->refCount) == 0)
            p->DeleteThis(1);
    }
}
}   // namespace ns_PipboyManager_StartAnimationGraphListening

// @f4 0x140c21780  game/interface/PipboyManager.cpp:842
namespace ns_PipboyManager_StopAnimationGraphListening {
// addr: 0x140c21780
// src: reasoned; PC_PDB_2019 0x140c21780 (PipboyManager::StopAnimationGraphListening)

class PipboyManager;

struct ListeningFunctor
{
    PipboyManager* pManager;
    bool bListen;
    bool bFlag;
};

struct BSAnimationGraphManager
{
    virtual void DeleteThis(int flags);
    void BSAnimationGraphManager_ForEachAnimationGraph_PipboyListeningFunctor(ListeningFunctor& arFunctor);

    volatile long refCount;
};

class IAnimationGraphManagerHolder
{
public:
    virtual void V00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager*& aspOut);
};

struct TESObjectREFR
{
    virtual void R00();
    char pad08[0x40];
};

struct PlayerCharacter : public TESObjectREFR, public IAnimationGraphManagerHolder
{
};

extern PlayerCharacter* pPlayer_2;

inline void Listen(PipboyManager* apManager, bool abListen, PlayerCharacter* apPlayer, BSAnimationGraphManager*& spmanager)
{
    ListeningFunctor hookupFunctor = { apManager, abListen, true };
    if (apPlayer->GetAnimationGraphManagerImpl(spmanager))
        spmanager->BSAnimationGraphManager_ForEachAnimationGraph_PipboyListeningFunctor(hookupFunctor);
}

class PipboyManager
{
public:
    void PipboyManager_StopAnimationGraphListening();
};

void PipboyManager::PipboyManager_StopAnimationGraphListening()
{
    BSAnimationGraphManager* spmanager = 0;
    Listen(this, false, pPlayer_2, spmanager);
    if (BSAnimationGraphManager* p = spmanager)
    {
        if (_InterlockedDecrement(&p->refCount) == 0)
            p->DeleteThis(1);
    }
}
}   // namespace ns_PipboyManager_StopAnimationGraphListening

// @f4 0x140c217f0  game/interface/PipboyManager.cpp:853
struct ByteValueList
{
	void BSTValueEventSource_IsPipboyActiveEvent_SetValueIfDifferent(const uint8_t& a_value);
};

// src: reasoned - forwards a byte value to the list member at +0x1C8.
struct ByteValueOwner
{
	void PipboyManager_SetPipboyActive(uint8_t a_value);

	uint64_t      unk000;   // 000
	uint64_t      unk008;   // 008
	uint64_t      unk010;   // 010
	uint64_t      unk018;   // 018
	uint64_t      unk020;   // 020
	uint64_t      unk028;   // 028
	uint64_t      unk030;   // 030
	uint64_t      unk038;   // 038
	uint64_t      unk040;   // 040
	uint64_t      unk048;   // 048
	uint64_t      unk050;   // 050
	uint64_t      unk058;   // 058
	uint64_t      unk060;   // 060
	uint64_t      unk068;   // 068
	uint64_t      unk070;   // 070
	uint64_t      unk078;   // 078
	uint64_t      unk080;   // 080
	uint64_t      unk088;   // 088
	uint64_t      unk090;   // 090
	uint64_t      unk098;   // 098
	uint64_t      unk0A0;   // 0A0
	uint64_t      unk0A8;   // 0A8
	uint64_t      unk0B0;   // 0B0
	uint64_t      unk0B8;   // 0B8
	uint64_t      unk0C0;   // 0C0
	uint64_t      unk0C8;   // 0C8
	uint64_t      unk0D0;   // 0D0
	uint64_t      unk0D8;   // 0D8
	uint64_t      unk0E0;   // 0E0
	uint64_t      unk0E8;   // 0E8
	uint64_t      unk0F0;   // 0F0
	uint64_t      unk0F8;   // 0F8
	uint64_t      unk100;   // 100
	uint64_t      unk108;   // 108
	uint64_t      unk110;   // 110
	uint64_t      unk118;   // 118
	uint64_t      unk120;   // 120
	uint64_t      unk128;   // 128
	uint64_t      unk130;   // 130
	uint64_t      unk138;   // 138
	uint64_t      unk140;   // 140
	uint64_t      unk148;   // 148
	uint64_t      unk150;   // 150
	uint64_t      unk158;   // 158
	uint64_t      unk160;   // 160
	uint64_t      unk168;   // 168
	uint64_t      unk170;   // 170
	uint64_t      unk178;   // 178
	uint64_t      unk180;   // 180
	uint64_t      unk188;   // 188
	uint64_t      unk190;   // 190
	uint64_t      unk198;   // 198
	uint64_t      unk1A0;   // 1A0
	uint64_t      unk1A8;   // 1A8
	uint64_t      unk1B0;   // 1B0
	uint64_t      unk1B8;   // 1B8
	uint64_t      unk1C0;   // 1C0
	ByteValueList values;   // 1C8
};

void ByteValueOwner::PipboyManager_SetPipboyActive(uint8_t a_value)
{
	values.BSTValueEventSource_IsPipboyActiveEvent_SetValueIfDifferent(a_value);
}

// @f4 0x140c21820  game/interface/PipboyManager.cpp:483
namespace ns_PipboyManager_ProcessEvent {
struct PipboyManager;
struct BSAnimationGraphEvent;

struct PipboyManager
{
    uint8_t pad0[0x198];
    void* strOpenAnimEvent; // +0x198
    void* strCloseAnimEvent; // +0x1a0
    int eLoweringReason; // +0x1a8
    uint8_t pad1ac[0x1a];
    unsigned char bPipboyOpening; // +0x1c6
    uint8_t pad1c7[0x1c];
    unsigned char _PipboyRaising; // +0x1e3
};

struct BSAnimationGraphEvent
{
    uint8_t pad0[0x8];
    void* TagC; // +0x8
};

extern int S5_PipboyManager;
extern void* strLowerPipboy_S;
void* PipboyManager_OnPipboyOpened(void*);
void* PipboyManager_OnPipboyClosed(void*);
void* PipboyManager_ProcessLoweringReason(void*);
void* BSFixedString_ctor_char(void*, const char*);
unsigned char operator_eq_BSFixedString_char(void*, const char*);
void* atexit_atonexit(void (*)());
void atexit_PipboyManager_ProcessEvent_strLowerPipboy_S();

int PipboyManager_ProcessEvent(PipboyManager* apArg1, BSAnimationGraphEvent* arEventC)
{
    if ((S5_PipboyManager & 1) == 0)
    {
        S5_PipboyManager = S5_PipboyManager | 1;
        BSFixedString_ctor_char(&strLowerPipboy_S, "pipboyLowered");
        atexit_atonexit(atexit_PipboyManager_ProcessEvent_strLowerPipboy_S);
    }
    if (apArg1->bPipboyOpening != 0 && arEventC->TagC == apArg1->strOpenAnimEvent)
    {
        PipboyManager_OnPipboyOpened(apArg1);
        return Continue;
    }
    if (arEventC->TagC == apArg1->strCloseAnimEvent)
    {
        PipboyManager_OnPipboyClosed(apArg1);
        return Continue;
    }
    if (apArg1->eLoweringReason != 0 && arEventC->TagC == strLowerPipboy_S)
    {
        PipboyManager_ProcessLoweringReason(apArg1);
        return Continue;
    }
    if (apArg1->_PipboyRaising != 0)
    {
        unsigned char result6 = operator_eq_BSFixedString_char(&arEventC->TagC, "pipboyExamineStop");
        if (result6 != 0)
        {
            apArg1->eLoweringReason = 0;
            apArg1->_PipboyRaising = 0;
        }
    }
    return Continue;
}
}   // namespace ns_PipboyManager_ProcessEvent

// @f4 0x140c21930  game/ai/AIProcess.h:1380
namespace ns_PipboyManager_lambda_0264c12f_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PipboyManager_lambda_0264c12f_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyManager_lambda_0264c12f_operator_call

// @f4 0x140c21960  game/ai/AIProcess.h:1395
namespace ns_PipboyManager_lambda_3456f9d8_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PipboyManager_lambda_3456f9d8_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyManager_lambda_3456f9d8_operator_call

// @f4 0x140c219a0  game/interface/PipboyManager.cpp:1189
namespace ns_PipboyManager_lambda_500049ae_operator_call {
const char* BSFixedString_QString(const BSFixedString* str);

extern BSFixedString standardScreenGeomName;
extern BSFixedString stealthScreenGeomName;
extern BSFixedString screenDustGeomName_PipboyManager;


struct Geometry;

struct GeometryVtable {
    void* unk00;                               
    void* unk08;                               
    void* unk10;                               
    void* unk18;                               
    void* unk20;                               
    void* unk28;                               
    void* unk30;                               
    void* unk38;                               
    void* unk40;                               
    void* unk48;                               
    void* unk50;                               
    void* unk58;                               
    void* unk60;                               
    void* unk68;                               
    void* unk70;                               
    void* unk78;                               
    void* unk80;                               
    void* unk88;                               
    void* unk90;                               
    void* unk98;                               
    void* unka0;                               
    void* unka8;                               
    void* unkb0;                               
    void* unkb8;                               
    void* unkc0;                               
    void* unkc8;                               
    void* unkd0;                               
    void* unkd8;                               
    void* unke0;                               
    void* unke8;                               
    void* unkf0;                               
    void* unkf8;                               
    void* unk100;                              
    void* unk108;                              
    void* unk110;                              
    void* unk118;                              
    void* unk120;                              
    void* unk128;                              
    void* unk130;                              
    void* unk138;                              
    void* unk140;                              
    void* unk148;                              
    void* unk150;                              
    void* unk158;                              
    void* unk160;                              
    void (*unk168)(Geometry*, bool); 
};

struct Geometry {
    GeometryVtable* vtable;          
    void* Verts_Ptr;                               
    BSFixedString name;                        
    uint64_t pTriIndices;                            
    uint64_t VertColors_Ptr;                            
    uint64_t Normals_Ptr;                            
    uint64_t unk30;                            
    uint64_t unk38;                            
    uint64_t unk40;                            
    uint64_t unk48;                            
    uint64_t unk50;                            
    uint64_t unk58;                            
    uint64_t unk60;                            
    uint64_t unk68;                            
    uint64_t unk70;                            
    uint64_t unk78;                            
    uint64_t unk80;                            
    uint64_t unk88;                            
    uint64_t unk90;                            
    uint64_t unk98;                            
    uint64_t unka0;                            
    uint64_t unka8;                            
    uint64_t unkb0;                            
    uint64_t unkb8;                            
    uint64_t unkc0;                            
    uint64_t unkc8;                            
    uint64_t unkd0;                            
    uint64_t unkd8;                            
    uint64_t unke0;                            
    uint64_t unke8;                            
    uint64_t unkf0;                            
    uint64_t unkf8;                            
    uint64_t unk100;                           
    uint64_t unk108;                           
    uint64_t unk110;                           
    uint64_t unk118;                           
    uint64_t unk120;                           
    uint64_t unk128;                           
    uint64_t unk130;                           
    BSShaderProperty* property;                
};

struct Context {
    const bool* source;                        
    bool* output;                              
};

uint32_t PipboyManager_lambda_500049ae_operator_call(Context* context, Geometry* apGeometry)
{
    {
        const char* name = BSFixedString_QString(&apGeometry->name);
        const char* match = BSFixedString_QString(&standardScreenGeomName);
        if (strcmp(name, match) == 0)
            apGeometry->vtable->unk168(apGeometry, *context->source);
    }
    {
        const char* name = BSFixedString_QString(&apGeometry->name);
        const char* match = BSFixedString_QString(&stealthScreenGeomName);
        if (strcmp(name, match) == 0) {
            apGeometry->vtable->unk168(apGeometry, *context->source == 0);
            *context->output = true;
        }
    }
    {
        const char* match = BSFixedString_QString(&screenDustGeomName_PipboyManager);
        const char* name = BSFixedString_QString(&apGeometry->name);
        if (strcmp(name, match) == 0)
            apGeometry->property->SetFlag(0x3f, true);
    }
    return BSVisit::Continue;
}
}   // namespace ns_PipboyManager_lambda_500049ae_operator_call

// @f4 0x140c21ad0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyManager_lambda_a789c17c_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool PipboyManager_lambda_a789c17c_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_PipboyManager_lambda_a789c17c_operator_call

// @f4 0x140c21b50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyManager_lambda_6763a719_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool PipboyManager_lambda_6763a719_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyManager_lambda_6763a719_operator_call

// @f4 0x140c21bd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyManager_lambda_b33b5000_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyManager_lambda_b33b5000_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyManager_lambda_b33b5000_operator_call

// @f4 0x140c21c50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyManager_lambda_99c9ba37_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyManager_lambda_99c9ba37_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyManager_lambda_99c9ba37_operator_call

// @f4 0x140c21cd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyManager_lambda_13444106_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PipboyManager_lambda_13444106_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyManager_lambda_13444106_operator_call

// @f4 0x140c21d40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyManager_lambda_1c176fe0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyManager_lambda_1c176fe0_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PipboyManager_lambda_1c176fe0_operator_call

// @f4 0x140c21d90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyManager_lambda_1c176fe0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyManager_lambda_1c176fe0_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PipboyManager_lambda_1c176fe0_helper_func_cdecl

// @f4 0x140c21df0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyManager_lambda_def6199d_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool PipboyManager_lambda_def6199d_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_PipboyManager_lambda_def6199d_operator_call

// @f4 0x140c21e10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyManager_lambda_def6199d_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyManager_lambda_def6199d_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_PipboyManager_lambda_def6199d_helper_func_cdecl

// @f4 0x140c21e40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyManager_lambda_b21d7a3c_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool PipboyManager_lambda_b21d7a3c_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_PipboyManager_lambda_b21d7a3c_operator_call

// @f4 0x140c21e60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyManager_lambda_b21d7a3c_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyManager_lambda_b21d7a3c_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_PipboyManager_lambda_b21d7a3c_helper_func_cdecl

// @f4 0x140c21eb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyManager_lambda_7749fcd0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyManager_lambda_7749fcd0_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PipboyManager_lambda_7749fcd0_operator_call

// @f4 0x140c21f00  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyManager_lambda_7749fcd0_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140c21f80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyManager_lambda_89e3078b_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyManager_lambda_89e3078b_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyManager_lambda_89e3078b_operator_call

// @f4 0x140c21fa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyManager_lambda_89e3078b_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyManager_lambda_89e3078b_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyManager_lambda_89e3078b_helper_func_cdecl

// @f4 0x140c22010  game/ai/AIProcess.h:1441
namespace ns_PipboyManager_lambda_df7abedf_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int PipboyManager_lambda_df7abedf_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyManager_lambda_df7abedf_operator_call

// @f4 0x140c22050  game/ai/AIProcess.h:1453
namespace ns_PipboyManager_lambda_17de37ab_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int PipboyManager_lambda_17de37ab_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyManager_lambda_17de37ab_operator_call

// @f4 0x140c22090  game/ai/AIProcess.h:1441
namespace ns_PipboyManager_lambda_aa71acff_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int PipboyManager_lambda_aa71acff_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyManager_lambda_aa71acff_operator_call

// @f4 0x140c221d0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_IsPipboyActiveEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_IsPipboyActiveEvent[];
Manager* BSTGlobalEvent_EventSource_IsPipboyActiveEvent_ctor(void* storage, void* source);
void BSTEventSource_IsPipboyActiveEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_IsPipboyActiveEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_IsPipboyActiveEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_IsPipboyActiveEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent = manager;
    }
    BSTEventSource_IsPipboyActiveEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_IsPipboyActiveEvent

// @f4 0x140c22220  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_BSTValueRequestEvent_IsPipboyActiveEvent {
struct Registry
{
    uint8_t unk00[0x10];
    uint8_t items[1]; // 0x10
};

struct Settings
{
    uint8_t unk00[0x10];
    uint8_t source[1]; // 0x10
};

struct Factory;

extern Registry* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent;
extern Settings* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Factory   BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_IsPipboyActiveEvent;

Registry* BSTGlobalEvent_EventSource_BSTValueRequestEvent_IsPipboyActiveEvent_ctor(Factory* factory, void* source);
void                BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_RegisterSink(void* items, void* item);

// Adds the item to the registry, creating the registry on first use.
void BSTGlobalEvent_RegisterSink_BSTValueRequestEvent_IsPipboyActiveEvent(void* apSink)
{
    Registry* registry = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent;
    if (!registry)
    {
        registry = BSTGlobalEvent_EventSource_BSTValueRequestEvent_IsPipboyActiveEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_IsPipboyActiveEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->source);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent = registry;
    }
    BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_RegisterSink(registry->items, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_BSTValueRequestEvent_IsPipboyActiveEvent

// @f4 0x140c22270  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_500049ae {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int PipboyManager_lambda_500049ae_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_500049ae(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = PipboyManager_lambda_500049ae_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_500049ae(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_500049ae

// @f4 0x140c22430  bscore/BSTValueEvent.h:332
namespace ns_BSTValueEventSource_IsPipboyActiveEvent_ctor {
// The event type the source holds.  src: RTTI
class IsPipboyActiveEvent {
public:
    bool value;
};

// A value that may be unset.  src: reasoned name
template <class T>
struct OptionalValue {
    T value;
    bool hasValue;

    OptionalValue(const T& v) : hasValue(false) { value = v; hasValue = true; }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct SourceLock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SourceLock() : owningThread(0), lockCount(0) {}
};

// The manager that owns the event dispatchers; the dispatcher sits at +0x10.  src: reasoned name
struct EventHub {
    char unknown000[0x10];
    char dispatcher[8];
};

// src: reasoned name
struct HubKey {
    char unknown000[0x10];
    char key[8];
};

extern EventHub* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_IsPipboyActiveEvent;
extern HubKey* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
EventHub* BSTGlobalEvent_EventSource_BSTValueRequestEvent_IsPipboyActiveEvent_ctor(void* storage, void* key);
void BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_RegisterSink(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void BSTValueEventSource_IsPipboyActiveEvent_BroadcastEvent(BSTValueEventSource<IsPipboyActiveEvent>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<IsPipboyActiveEvent>::BSTValueEventSource(const IsPipboyActiveEvent& initial)
    : current(initial)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent = BSTGlobalEvent_EventSource_BSTValueRequestEvent_IsPipboyActiveEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_IsPipboyActiveEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->key);
    BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent->dispatcher, this);
    BSTValueEventSource_IsPipboyActiveEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_IsPipboyActiveEvent_ctor

// @f4 0x140c22540  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_IsPipboyActiveEvent_dtor {
extern "C" void* BSTValueEventSource_IsPipboyActiveEvent_vftable[];
extern "C" void* BSTEventSink_BSTValueRequestEvent_IsPipboyActiveEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent;
extern "C" void BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_UnregisterSink(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_IsPipboyActiveEvent_BroadcastEvent(void* self);

struct AutoSpinLock {
    BSSpinLock* lock;
    AutoSpinLock(BSSpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    ~AutoSpinLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap {
    uint8_t val;
    ~FlagWrap() {
        if (val) val = 0;
    }
};

struct EventSink {
    void* vtbl;
    ~EventSink() {
        vtbl = BSTEventSink_BSTValueRequestEvent_IsPipboyActiveEvent_vftable;
    }
};

struct EventSource : EventSink {
    uint8_t pad08[0x1];
    FlagWrap flag28;
    uint8_t padMid[0x2];
    BSSpinLock lock;

    ~EventSource();
};

// Unregisters and clears the VIsPipboyActiveEvent value event source under spin-lock.
// src: reasoned name
EventSource::~EventSource()
{
    vtbl = BSTValueEventSource_IsPipboyActiveEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent) {
        BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent + 0x10, this);
    }
    {
        AutoSpinLock guard(&lock);
        if (flag28.val) flag28.val = 0;
        BSTValueEventSource_IsPipboyActiveEvent_BroadcastEvent(this);
    }
}
}   // namespace ns_BSTValueEventSource_IsPipboyActiveEvent_dtor

// @f4 0x140c22690  game/interface/PipboyManager.cpp:158
void BSTEventSource_BSAnimationGraphEvent_RegisterSink(void* c, void* v);
void BSTEventSource_BSAnimationGraphEvent_UnregisterSink(void* c, void* v);
struct SubCollection { char entries[0x18]; };
struct Registration { char prefix[0x68]; SubCollection list; };
struct Update { Registration* registration; };
struct Owner { void* store; bool add; bool pending; };
int PipboyListeningFunctor_operator_call(Owner* self, Update* update)
{
    Registration* registration = update->registration;
    if (!registration) { self->pending = false; return 1; }
    if (self->pending) { self->pending = false; return 1; }
    if (self->add) { BSTEventSource_BSAnimationGraphEvent_RegisterSink(&registration->list, self->store); self->pending = false; return 1; }
    BSTEventSource_BSAnimationGraphEvent_UnregisterSink(&registration->list, self->store);
    self->pending = false;
    return 1;
}

// @f4 0x140c22730
namespace ns_BSTEventSink_scalar_deleting_dtor_IsPipboyActiveEvent {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class IsPipboyActiveEvent;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VIsPipboyActiveEvent@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_IsPipboyActiveEvent

// @f4 0x140c22780
namespace ns_BSTValueEventSource_IsPipboyActiveEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class IsPipboyActiveEvent;

template <class T> class BSTValueEventSource;

void BSTValueEventSource_IsPipboyActiveEvent_dtor(BSTValueEventSource<IsPipboyActiveEvent>* object);  // BSTValueEventSource<IsPipboyActiveEvent>'s destructor

// src: RTTI (slot 0 of BSTValueEventSource<IsPipboyActiveEvent>'s vtable, .?AV?$BSTValueEventSource@VIsPipboyActiveEvent@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTValueEventSource<IsPipboyActiveEvent>* object, unsigned int flags)
{
    BSTValueEventSource_IsPipboyActiveEvent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTValueEventSource_IsPipboyActiveEvent_scalar_deleting_dtor

// @f4 0x140c227e0
namespace ns_PipboyManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PipboyManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PipboyManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PipboyManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_PipboyManager_scalar_deleting_dtor

// @f4 0x140c22840  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_IsPipboyActiveEvent_BroadcastEvent {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_IsPipboyActiveEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_IsPipboyActiveEvent_ctor(void* table, char* name);
void BSTEventSource_IsPipboyActiveEvent_Notify(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        uint32_t count = lock->lockCount;
        if (count - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_IsPipboyActiveEvent_BroadcastEvent(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent)
            BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent = BSTGlobalEvent_EventSource_IsPipboyActiveEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_IsPipboyActiveEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_IsPipboyActiveEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent)
            BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent = BSTGlobalEvent_EventSource_IsPipboyActiveEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_IsPipboyActiveEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_IsPipboyActiveEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent->registry, &request);
    }
    Release(lock);
}
}   // namespace ns_BSTValueEventSource_IsPipboyActiveEvent_BroadcastEvent

// @f4 0x140c22a40  bscore/bstevent.h:207
namespace ns_BSTEventSource_IsPipboyActiveEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_IsPipboyActiveEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_IsPipboyActiveEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_IsPipboyActiveEvent_Notify

// @f4 0x140c22e50  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(pSink);
        }
    } else {
        if (sinks.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(pSink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_RegisterSink

// @f4 0x140c23190  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_IsPipboyActiveEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTValueRequestEvent_IsPipboyActiveEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_UnregisterSink

// @f4 0x142a8fd10  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyManager

// @f4 0x142a8fd40  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a8fd50  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a8fda0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyManager

// @f4 0x142a8fdb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyManager

// @f4 0x142a8fdc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyManager

// @f4 0x142a8fdd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyManager();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyManager

// @f4 0x142a8fde0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyManager();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyManager

// @f4 0x142a8fdf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyManager {
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyManager;
void atexit_atonexit(void *object);

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyManager() { atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyManager); }
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyManager

// @f4 0x142a8fe00  bscore/bscoremath.h:47
extern float DEG_1_PipboyManager;
extern float DEG_15_PipboyManager;

// Derives one global setting from another at startup.
void init_DEG_15_PipboyManager()
{
    DEG_15_PipboyManager = DEG_1_PipboyManager * 15.0f;
}

// @f4 0x142a8fe20  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PipboyManager {
extern float DEG_TO_RAD_PipboyManager;
extern float DEG_1_PipboyManager;

void init_DEG_1_PipboyManager()
{
    DEG_1_PipboyManager = DEG_TO_RAD_PipboyManager;
}
}   // namespace ns_init_DEG_1_PipboyManager

// @f4 0x142a8fe40  bsanimation/BSSubGraphDataTypes.h:71
extern char EmptyIdentifierSC_PipboyManager;
void SubgraphIdentifier_ctor_uint64(void *object, int value);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyManager() { SubgraphIdentifier_ctor_uint64(&EmptyIdentifierSC_PipboyManager, 0); }

// @f4 0x142a8feb0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyManager {
extern float fHk2BSScaleSC_PipboyManager;
extern float fBS2HkScaleSC_PipboyManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PipboyManager()
{
    fBS2HkScaleSC_PipboyManager = 1.0f / fHk2BSScaleSC_PipboyManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyManager

// @f4 0x142a8fed0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyManager {
extern float DEG_15_PipboyManager;
extern float fMaxAngleToConsiderForwardC_PipboyManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyManager()
{
    fMaxAngleToConsiderForwardC_PipboyManager = DEG_15_PipboyManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyManager

// @f4 0x142a8fef0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PipboyManager {
extern float DEG_15_PipboyManager;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_PipboyManager;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PipboyManager()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_PipboyManager = DEG_15_PipboyManager;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PipboyManager

// @f4 0x142a90e60  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyManager {
extern float DEG_1_PipboyManager;
extern float fSmallAngleS_PipboyManager;

void init_Movement_Constants_fSmallAngleS_PipboyManager()
{
    fSmallAngleS_PipboyManager = DEG_1_PipboyManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyManager

// @f4 0x142a90e80  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyManager {
extern float DEG_1_PipboyManager;
extern float fSmallAngleSpeedS_PipboyManager;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyManager()
{
    fSmallAngleSpeedS_PipboyManager = DEG_1_PipboyManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyManager

// @f4 0x142a90ea0  game/interface/PipboyManager.cpp:136
namespace ns_init_screenDustGeomName {
class BSFixedString;

extern BSFixedString screenDustGeomName_PipboyManager;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_screenDustGeomName();
extern int atexit_atonexit(void (*cleanup)());

void init_screenDustGeomName()
{
    BSFixedString_ctor_char(&screenDustGeomName_PipboyManager, "ScreenDust:0");
    atexit_atonexit(atexit_screenDustGeomName);
}
}   // namespace ns_init_screenDustGeomName

// @f4 0x142a90ed0  game/interface/PipboyManager.cpp:134
namespace ns_init_standardScreenGeomName {
class BSFixedString;

extern BSFixedString standardScreenGeomName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_standardScreenGeomName();
extern int atexit_atonexit(void (*cleanup)());

void init_standardScreenGeomName()
{
    BSFixedString_ctor_char(&standardScreenGeomName, "Screen:0");
    atexit_atonexit(atexit_standardScreenGeomName);
}
}   // namespace ns_init_standardScreenGeomName

// @f4 0x142a90f00  game/interface/PipboyManager.cpp:135
namespace ns_init_stealthScreenGeomName {
class BSFixedString;

extern BSFixedString stealthScreenGeomName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_stealthScreenGeomName();
extern int atexit_atonexit(void (*cleanup)());

void init_stealthScreenGeomName()
{
    BSFixedString_ctor_char(&stealthScreenGeomName, "ScreenStealthBoy:0");
    atexit_atonexit(atexit_stealthScreenGeomName);
}
}   // namespace ns_init_stealthScreenGeomName

// @f4 0x142a90f30  game/interface/PipboyManager.cpp:148
namespace ns_init_strForceClose {
class BSFixedString;

extern BSFixedString strForceClose;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strForceClose();

// src: The initializer's string literal supplies the name.
void InitializeForceCloseFixedString()
{
    BSFixedString_ctor_char(&strForceClose, "ForceClose");
    atexit_atonexit(atexit_strForceClose);
}
}   // namespace ns_init_strForceClose

// @f4 0x142a90f60  game/interface/PipboyManager.cpp:138
namespace ns_init_strPipboyArm {
class BSFixedString;

extern BSFixedString strPipboyArm;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strPipboyArm();

// src: The initializer's string literal supplies the name.
void InitializePipboyArmFixedString()
{
    BSFixedString_ctor_char(&strPipboyArm, "PipboyArm");
    atexit_atonexit(atexit_strPipboyArm);
}
}   // namespace ns_init_strPipboyArm

// @f4 0x142a90f90  game/interface/PipboyManager.cpp:146
namespace ns_init_strPipboyIMod {
class BSFixedString;

extern BSFixedString strPipboyIMod;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strPipboyIMod();

// src: The initializer's string literal supplies the name.
void InitializePipboyMenuImodFixedString()
{
    BSFixedString_ctor_char(&strPipboyIMod, "PipboyMenuImod");
    atexit_atonexit(atexit_strPipboyIMod);
}
}   // namespace ns_init_strPipboyIMod

// @f4 0x142a90fc0  game/interface/PipboyManager.cpp:140
namespace ns_init_strPipboyInputMagnitude {
class BSFixedString;

extern BSFixedString strPipboyInputMagnitude;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strPipboyInputMagnitude();

// src: The initializer's string literal supplies the name.
void InitializeFPipboyInputMagnitudeFixedString()
{
    BSFixedString_ctor_char(&strPipboyInputMagnitude, "fPipboyInputMagnitude");
    atexit_atonexit(atexit_strPipboyInputMagnitude);
}
}   // namespace ns_init_strPipboyInputMagnitude

// @f4 0x142a90ff0  game/interface/PipboyManager.cpp:141
namespace ns_init_strPipboyInputX {
class BSFixedString;

extern BSFixedString strPipboyInputX;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strPipboyInputX();

// src: The initializer's string literal supplies the name.
void InitializeFPipboyInputXFixedString()
{
    BSFixedString_ctor_char(&strPipboyInputX, "fPipboyInputX");
    atexit_atonexit(atexit_strPipboyInputX);
}
}   // namespace ns_init_strPipboyInputX

// @f4 0x142a91020  game/interface/PipboyManager.cpp:143
class BSFixedString;

extern BSFixedString strPipboyInputXScaled;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strPipboyInputXScaled();

// src: The initializer's string literal supplies the name.
void InitializeFPipboyInputXScaledFixedString()
{
    BSFixedString_ctor_char(&strPipboyInputXScaled, "fPipboyInputXScaled");
    atexit_atonexit(atexit_strPipboyInputXScaled);
}

// @f4 0x142a91050  game/interface/PipboyManager.cpp:142
namespace ns_init_strPipboyInputY {
class BSFixedString;

extern BSFixedString strPipboyInputY;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strPipboyInputY();

// src: The initializer's string literal supplies the name.
void InitializeFPipboyInputYFixedString()
{
    BSFixedString_ctor_char(&strPipboyInputY, "fPipboyInputY");
    atexit_atonexit(atexit_strPipboyInputY);
}
}   // namespace ns_init_strPipboyInputY

// @f4 0x142a91080  game/interface/PipboyManager.cpp:144
namespace ns_init_strPipboyInputYScaled {
class BSFixedString;

extern BSFixedString strPipboyInputYScaled;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strPipboyInputYScaled();

// src: The initializer's string literal supplies the name.
void InitializeFPipboyInputYScaledFixedString()
{
    BSFixedString_ctor_char(&strPipboyInputYScaled, "fPipboyInputYScaled");
    atexit_atonexit(atexit_strPipboyInputYScaled);
}
}   // namespace ns_init_strPipboyInputYScaled

// @f4 0x142a910b0  game/interface/PipboyManager.cpp:149
namespace ns_init_strPowerArmorClose {
class BSFixedString;

extern BSFixedString strPowerArmorClose;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strPowerArmorClose();

// src: The initializer's string literal supplies the name.
void InitializePowerArmorCloseFixedString()
{
    BSFixedString_ctor_char(&strPowerArmorClose, "PowerArmorClose");
    atexit_atonexit(atexit_strPowerArmorClose);
}
}   // namespace ns_init_strPowerArmorClose

// @f4 0x142a910e0  game/interface/PipboyManager.cpp:145
namespace ns_init_strZeroToOneAngle {
class BSFixedString;

extern BSFixedString strZeroToOneAngle;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strZeroToOneAngle();

// src: The initializer's string literal supplies the name.
void InitializeFZeroToOneAngleFixedString()
{
    BSFixedString_ctor_char(&strZeroToOneAngle, "fZeroToOneAngle");
    atexit_atonexit(atexit_strZeroToOneAngle);
}
}   // namespace ns_init_strZeroToOneAngle

// @f4 0x142a91410  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyManager {
extern float fBS2HkScaleSC_PipboyManager;
extern float vBS2HkScaleSC_PipboyManager;
extern float vBS2HkScaleSC_m128_f32_1_PipboyManager;
extern float vBS2HkScaleSC_m128_f32_2_PipboyManager;

void init_bhkConvert_vBS2HkScaleSC_PipboyManager()
{
	vBS2HkScaleSC_PipboyManager = fBS2HkScaleSC_PipboyManager;
	vBS2HkScaleSC_m128_f32_1_PipboyManager = fBS2HkScaleSC_PipboyManager;
	vBS2HkScaleSC_m128_f32_2_PipboyManager = fBS2HkScaleSC_PipboyManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyManager

// @f4 0x142a91440  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyManager {
extern float fHk2BSScaleSC_PipboyManager;
extern float vHk2BSScaleSC_PipboyManager;
extern float vHk2BSScaleSC_m128_f32_1_PipboyManager;
extern float vHk2BSScaleSC_m128_f32_2_PipboyManager;

void init_bhkConvert_vHk2BSScaleSC_PipboyManager()
{
	vHk2BSScaleSC_PipboyManager = fHk2BSScaleSC_PipboyManager;
	vHk2BSScaleSC_m128_f32_1_PipboyManager = fHk2BSScaleSC_PipboyManager;
	vHk2BSScaleSC_m128_f32_2_PipboyManager = fHk2BSScaleSC_PipboyManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyManager

// @f4 0x142bd2b60
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bd2bc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyManager

// @f4 0x142bd2bd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyManager

// @f4 0x142bd2be0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyManager

// @f4 0x142bd2bf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyManager

// @f4 0x142bd2c00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyManager

// @f4 0x142bd2c10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyManager

// @f4 0x142bd3520
namespace ns_atexit_screenDustGeomName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char screenDustGeomName_PipboyManager;
void BSFixedString_dtor(void *object);

void atexit_screenDustGeomName() { BSFixedString_dtor(&screenDustGeomName_PipboyManager); }
}   // namespace ns_atexit_screenDustGeomName

// @f4 0x142bd3530
namespace ns_atexit_standardScreenGeomName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char standardScreenGeomName;
void BSFixedString_dtor(void *object);

void atexit_standardScreenGeomName() { BSFixedString_dtor(&standardScreenGeomName); }
}   // namespace ns_atexit_standardScreenGeomName

// @f4 0x142bd3540
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char stealthScreenGeomName;
void BSFixedString_dtor(void *object);

void atexit_stealthScreenGeomName() { BSFixedString_dtor(&stealthScreenGeomName); }

// @f4 0x142bd3550
namespace ns_atexit_strForceClose {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strForceClose;
void BSFixedString_dtor(void *object);

void atexit_strForceClose() { BSFixedString_dtor(&strForceClose); }
}   // namespace ns_atexit_strForceClose

// @f4 0x142bd3560
namespace ns_atexit_PipboyManager_ProcessEvent_strLowerPipboy_S {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strLowerPipboy_S;
void BSFixedString_dtor(void *object);

void atexit_PipboyManager_ProcessEvent_strLowerPipboy_S() { BSFixedString_dtor(&strLowerPipboy_S); }
}   // namespace ns_atexit_PipboyManager_ProcessEvent_strLowerPipboy_S

// @f4 0x142bd3570
namespace ns_atexit_strPipboyArm {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPipboyArm;
void BSFixedString_dtor(void *object);

void atexit_strPipboyArm() { BSFixedString_dtor(&strPipboyArm); }
}   // namespace ns_atexit_strPipboyArm

// @f4 0x142bd3580
namespace ns_atexit_strPipboyIMod {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPipboyIMod;
void BSFixedString_dtor(void *object);

void atexit_strPipboyIMod() { BSFixedString_dtor(&strPipboyIMod); }
}   // namespace ns_atexit_strPipboyIMod

// @f4 0x142bd3590
namespace ns_atexit_strPipboyInputMagnitude {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPipboyInputMagnitude;
void BSFixedString_dtor(void *object);

void atexit_strPipboyInputMagnitude() { BSFixedString_dtor(&strPipboyInputMagnitude); }
}   // namespace ns_atexit_strPipboyInputMagnitude

// @f4 0x142bd35a0
namespace ns_atexit_strPipboyInputX {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPipboyInputX;
void BSFixedString_dtor(void *object);

void atexit_strPipboyInputX() { BSFixedString_dtor(&strPipboyInputX); }
}   // namespace ns_atexit_strPipboyInputX

// @f4 0x142bd35b0
namespace ns_atexit_strPipboyInputXScaled {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPipboyInputXScaled;
void BSFixedString_dtor(void *object);

void atexit_strPipboyInputXScaled() { BSFixedString_dtor(&strPipboyInputXScaled); }
}   // namespace ns_atexit_strPipboyInputXScaled

// @f4 0x142bd35c0
namespace ns_atexit_strPipboyInputY {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPipboyInputY;
void BSFixedString_dtor(void *object);

void atexit_strPipboyInputY() { BSFixedString_dtor(&strPipboyInputY); }
}   // namespace ns_atexit_strPipboyInputY

// @f4 0x142bd35d0
namespace ns_atexit_strPipboyInputYScaled {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPipboyInputYScaled;
void BSFixedString_dtor(void *object);

void atexit_strPipboyInputYScaled() { BSFixedString_dtor(&strPipboyInputYScaled); }
}   // namespace ns_atexit_strPipboyInputYScaled

// @f4 0x142bd35e0
namespace ns_atexit_strPowerArmorClose {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPowerArmorClose;
void BSFixedString_dtor(void *object);

void atexit_strPowerArmorClose() { BSFixedString_dtor(&strPowerArmorClose); }
}   // namespace ns_atexit_strPowerArmorClose

// @f4 0x142bd35f0
namespace ns_atexit_strZeroToOneAngle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strZeroToOneAngle;
void BSFixedString_dtor(void *object);

void atexit_strZeroToOneAngle() { BSFixedString_dtor(&strZeroToOneAngle); }
}   // namespace ns_atexit_strZeroToOneAngle

// @f4 0x142bd3600
namespace ns_atexit_PipboyManager_PlayPipboyLoadHolotapeAnim_strholotapeLoaded {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strholotapeLoaded;
void BSFixedString_dtor(void *object);

void atexit_PipboyManager_PlayPipboyLoadHolotapeAnim_strholotapeLoaded() { BSFixedString_dtor(&strholotapeLoaded); }
}   // namespace ns_atexit_PipboyManager_PlayPipboyLoadHolotapeAnim_strholotapeLoaded

// @f4 0x142bd3610
namespace ns_atexit_PipboyManager_PlayPipboyCloseAnim_strpipboyClosed {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strpipboyClosed;
void BSFixedString_dtor(void *object);

void atexit_PipboyManager_PlayPipboyCloseAnim_strpipboyClosed() { BSFixedString_dtor(&strpipboyClosed); }
}   // namespace ns_atexit_PipboyManager_PlayPipboyCloseAnim_strpipboyClosed

// @f4 0x142bd3620
namespace ns_atexit_PipboyManager_PlayPipboyOpenAnim_strpipboyOpened {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strpipboyOpened;
void BSFixedString_dtor(void *object);

void atexit_PipboyManager_PlayPipboyOpenAnim_strpipboyOpened() { BSFixedString_dtor(&strpipboyOpened); }
}   // namespace ns_atexit_PipboyManager_PlayPipboyOpenAnim_strpipboyOpened
