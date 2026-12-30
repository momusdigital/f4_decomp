// Functions of game/interface/PipboyManager in the original source (src: PDB 1.10.155).
#define NIPOINT2_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "NiPointer_NiTexture.h"
#include <math.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <cstdint>
#include <float.h>
#include "Setting.h"
#include "shared/BSTPointDefaultOps.h"
#include "BSSoundHandle.h"
#include "TESObjectREFR.h"
#include "types/ButtonEvent.h"
#include "types/CharacterEvent.h"
#include "types/CursorMoveEvent.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSTriShape.h"
#include "types/BSInputDeviceManager.h"
#include "types/ThumbstickEvent.h"
#include "types/DeviceConnectEvent.h"
#include "types/KinectEvent.h"
#include "types/PipboyRadioController.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "shared/BGSSaveLoadManager.h"

// @f4 0x140c20210  game/interface/PipboyManager.cpp:1092
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
namespace ns_PipboyManager_HandleEvent_MouseMoveEvent {
#define NIPOINT2_SPECIAL_MEMBERS

class MouseMoveEvent;

// src: RTTI and reasoned event layout.
class InputEvent
{
public:
    enum HandledResult
    {
        kUnhandled,
        kContinue,
        kStop
    };

    virtual ~InputEvent();

    int device;
    int deviceID;
    int eventType;
    InputEvent* next;
    float timeCode;
    mutable HandledResult handledResult;
};

// src: PC_PDB_2019 0x140c20210 for the inheritance and mouse deltas. The ID fields are reasoned.
class IDEvent : public InputEvent
{
public:
    BSFixedString userEvent;
    int idCode;
};

class MouseMoveEvent : public IDEvent
{
public:
    int iMouseInputX;
    int iMouseInputY;
};

// src: RTTI and the input callback slots.
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    virtual void HandleEvent(const ButtonEvent* apEvent);
    virtual void HandleEvent(const CharacterEvent* apEvent);
    virtual void HandleEvent(const MouseMoveEvent* apEvent);
    virtual void HandleEvent(const CursorMoveEvent* apEvent);
    virtual void HandleEvent(const ThumbstickEvent* apEvent);
    virtual void HandleEvent(const DeviceConnectEvent* apEvent);
    virtual void HandleEvent(const KinectEvent* apEvent);

    bool inputEventHandlingEnabled;
};

// src: RTTI. The state after the input interface occupies the rest of the embedded manager.
class Inventory3DManager : public BSInputEventUser
{
    std::aligned_storage<0x130, 8>::type modelState;
};

// src: PC_PDB_2019 0x140c20210 for the vector type. The component names are reasoned.

template <class T, class Ops>
class BSTPoint2
{
public:
    T SqrLength() const { return x * x + y * y; }

    T x;
    T y;
};



namespace InventoryInterface
{
    class Handle
    {
        unsigned int itemID;
    };
}

class BGSNote;
class BGSTerminal;
class TESBoundObject;

// src: PC_PDB_2019 0x140c20210 for the member type. The pointer layout follows the texture specialization.
template <>
class NiPointer<BSTriShape>
{
    BSTriShape* m_pObject;
};

extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
bool BSInputDeviceManager_QUsingGamepad(BSInputDeviceManager* deviceManager); // src: PC_PDB_2019, IsGamepadConnected.

extern float fPipboyMouseRotateSpeed_uValue_str;
extern float fPipboyMouseAdjust_uValue_str;
extern unsigned __int64 appTimer_uiLastTime;

// src: PC_PDB_2019 0x140c20210
class PipboyManager :
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSInputEventUser,
    public BSTSingletonSDM<PipboyManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual void HandleEvent(const MouseMoveEvent* apEvent);

protected:
    void SmoothInput();
    void SetInputGraphVariables();

    typedef BSTPoint2<float, BSTPointDefaultOps<float> > InputPoint;

    BSSoundHandle hPipboyHumSound;
    InputPoint InputVector;
    InputPoint NewInput;
    NiPointer<BSTriShape> spDebugModeGeom;
    Inventory3DManager _3DModelManager;
    BGSNote* pHolotapeToLoad;
    BGSTerminal* pTerminalToLoad;
    BSFixedString strMenuToOpen;
    BSFixedString strOpenAnimEvent;
    BSFixedString strCloseAnimEvent;
    int eLoweringReason;
    PipboyRadioController RadioController;
    TESBoundObject* pItemAnimOnClose;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FastTravelLocation;
    InventoryInterface::Handle hInspectRequestItem;
    unsigned int InspectRequestStack;
    bool bPipboyExamineMode;
    bool bPipboyExamineDirtyFlag;
};

// src: PC_PDB_2019 0x140c20210
void PipboyManager::HandleEvent(const MouseMoveEvent* apEvent)
{
    static_assert(offsetof(MouseMoveEvent, iMouseInputX) == 0x38, "Mouse input layout");
    static_assert(offsetof(InputEvent, handledResult) == 0x24, "Input event layout");
    static_assert(offsetof(PipboyManager, NewInput) == 0x2C, "Pipboy input layout");
    static_assert(offsetof(PipboyManager, _3DModelManager) == 0x40, "Pipboy model layout");
    static_assert(offsetof(PipboyManager, bPipboyExamineDirtyFlag) == 0x1C5, "Pipboy examine layout");

    if (_3DModelManager.ShouldHandleEvent(apEvent))
    {
        _3DModelManager.HandleEvent(apEvent);
        return;
    }

    if (!BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager))
    {
        NiPoint2 delta(static_cast<float>(apEvent->iMouseInputX),
                         static_cast<float>(-apEvent->iMouseInputY));
        const float scale = (static_cast<float>(appTimer_uiLastTime) * 0.001f) * fPipboyMouseRotateSpeed_uValue_str;
        delta.x *= scale;
        delta.y *= scale;

        const float deltaLength = sqrtf(delta.SqrLength());
        if (deltaLength > 1.0f)
        {
            const float inverseLength = 1.0f / deltaLength;
            delta.x *= inverseLength;
            delta.y *= inverseLength;
        }

        delta.x *= fPipboyMouseAdjust_uValue_str;
        delta.y *= fPipboyMouseAdjust_uValue_str;

        const float inputLength = sqrtf(NewInput.SqrLength());
        if (inputLength > 1.0f)
        {
            const float inverseLength = 1.0f / inputLength;
            NewInput.x *= inverseLength;
            NewInput.y = inverseLength * NewInput.y;
        }

        // Q14: Calculate each squared component as its input is updated.
        NewInput.x += delta.x;
        float newInputLengthSquared = NewInput.x * NewInput.x;
        NewInput.y += delta.y;
        newInputLengthSquared += NewInput.y * NewInput.y;

        const float newInputLength = sqrtf(newInputLengthSquared);
        if (newInputLength > 1.0f)
        {
            const float inverseLength = 1.0f / newInputLength;
            NewInput.x *= inverseLength;
            NewInput.y *= inverseLength;
        }

        SmoothInput();
        SetInputGraphVariables();

        bPipboyExamineDirtyFlag = true;
        apEvent->handledResult = InputEvent::kStop;
    }
}
}   // namespace ns_PipboyManager_HandleEvent_MouseMoveEvent
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")

// @f4 0x140c20420  game/interface/PipboyManager.cpp:787
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Global8D0898 {
    uint64_t pad00[0x1e0 / 8];
    uint32_t m1e0;
};

struct GlobalAA4388 {
    void** vtbl;
};

struct GlobalEB28 {
    void** vtbl;
};

struct MsgC20420 {
    float f00;
    uint32_t pad04;
    uint64_t pad08;
    uint64_t m10;
    uint32_t m18;
    uint32_t pad1c;
};

struct Target0C20420 {
    uint64_t pad00[5];
    uint32_t pad28;
    float m2c;           // +0x2c
    float m30;           // +0x30
    uint32_t pad34;
    uint32_t pad38[(0x1ac - 0x38) / 4];
    uint8_t m1ac[0x18];  // +0x1ac
    uint8_t m1c4;        // +0x1c4
    uint8_t pad1c5;
    uint16_t pad1c6;
    uint64_t pad1c8;
    uint8_t m1d0;        // +0x1d0
    uint8_t pad1d1;
    uint16_t pad1d2;
    BSSpinLock lock1d4;  // +0x1d4
    uint32_t pad1dc;
    uint8_t pad1e0;
    uint8_t m1e1;        // +0x1e1
    uint8_t m1e2;        // +0x1e2
};

extern "C" {
    void PipboyManager_SmoothInput(Target0C20420* self);
    void PipboyManager_SetInputGraphVariables(Target0C20420* self);
    void* InterfaceStrings_QPauseMenu();
    bool UI_GetMenuOpen_BSFixedString(Global8D0898* g, void* p);
    void NiAVObject_Update(void* p, MsgC20420* msg);
    void BGSSaveLoadManager_QueueSaveLoadTask(void* p, uint32_t v);
    void* InterfaceStrings_QPipboyMenu();
    void BSUIMessageData_SendUIBoolMessage(void* p, uint32_t a, uint8_t b);
    void PipboyRadioController_UpdateStationChase(void* p);
    extern float BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
    extern float BSTPoint2_float_BSTPointDefaultOps_float_ZERO_y;
    extern Global8D0898* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    extern GlobalAA4388* pPlayer_2;
    extern float appTimer_fRealTimeDelta;
    extern float fCellAppTime;
    extern GlobalEB28* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
    extern void* pSaveLoadManager;
    extern uint64_t appTimer_uiLastTime;
    extern uint64_t uiAutoSaveTime;
}

void match(Target0C20420* self) {
    uint8_t flag;
    {
        LockGuard guard(&self->lock1d4);
        flag = self->m1d0;
    }
    if (flag) {
        if (!self->m1c4 || sqrtf(self->m2c * self->m2c + self->m30 * self->m30) == 0.0f) {
            if (!self->m1c4) {
                self->m2c = BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
                self->m30 = BSTPoint2_float_BSTPointDefaultOps_float_ZERO_y;
            }
            PipboyManager_SmoothInput(self);
            PipboyManager_SetInputGraphVariables(self);
        }
        Global8D0898* g = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
        if (g->m1e0 > 0 && !UI_GetMenuOpen_BSFixedString(g, InterfaceStrings_QPauseMenu())) {
            typedef void (*VFn4F8)(GlobalAA4388*, float);
            ((VFn4F8)pPlayer_2->vtbl[0x4f8 / 8])(pPlayer_2, appTimer_fRealTimeDelta);
            MsgC20420 msg;
            msg.pad08 = 0;
            msg.m10 = 1;
            msg.m18 = 0;
            msg.f00 = fCellAppTime;
            typedef void* (*VFn458)(GlobalAA4388*, uint8_t);
            void* p = ((VFn458)pPlayer_2->vtbl[0x458 / 8])(pPlayer_2, 1);
            if (p) {
                NiAVObject_Update(p, &msg);
            }
            typedef void (*VFn18)(GlobalEB28*);
            ((VFn18)BSTSingletonSDMBase_pinstanceS_PlayerCamera->vtbl[0x18 / 8])(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
        }
    } else {
        if (self->m1e1) {
            BGSSaveLoadManager_QueueSaveLoadTask(pSaveLoadManager, BGSSaveLoadManager::QUEUED_AUTO_SAVE);
            uiAutoSaveTime = appTimer_uiLastTime;
            self->m1e1 = 0;
        }
    }
    if (self->m1e2) {
        BSUIMessageData_SendUIBoolMessage(InterfaceStrings_QPipboyMenu(), UIMT_HIDE, 1);
        self->m1e2 = 0;
    }
    PipboyRadioController_UpdateStationChase(self->m1ac);
}

// @f4 0x140c20fb0  game/interface/PipboyManager.cpp:974
namespace ns_PipboyManager_SetInputGraphVariables {
struct StickPoint {
  float x, y;

  StickPoint(float horizontal, float vertical) : x(horizontal), y(vertical) {}
  StickPoint(const StickPoint &p) : x(p.x), y(p.y) {}
  StickPoint &operator*=(float factor) {
    x *= factor;
    y *= factor;
    return *this;
  }
  static float length(const float &horizontal, const float &vertical) {
    return sqrtf(horizontal * horizontal + vertical * vertical);
  }
  float length() const { return length(x, y); }
  static float magnitude(float x, float y) { return sqrtf(x * x + y * y); }
};

inline StickPoint unitDirection(const StickPoint &p) {
  const float &horizontal = p.x;
  const float &vertical = p.y;
  StickPoint d(horizontal, vertical);
  float scale = 1.0f / StickPoint::magnitude(horizontal, vertical);
  d *= scale;
  return d;
}

struct PipboyManager {
  char inputState[0x24];
  StickPoint InputVector;
    void SetInputGraphVariables();
};

struct AnimationGraphHolder {};
struct PlayerReference {
  char referenceState[0x48];
  AnimationGraphHolder graph;
};
struct ParameterName {
  const char *value;
};
extern PlayerReference *pPlayer_2;
extern ParameterName strPipboyInputMagnitude, strPipboyInputX, strPipboyInputY, strPipboyInputXScaled,
    strPipboyInputYScaled, strZeroToOneAngle;
extern float fPipboyRotationInputScalar_uValue_str;
void IAnimationGraphManagerHolder_SetGraphVariable_float(AnimationGraphHolder *, const ParameterName &, float);

// Publishes the Pip-Boy input axes and heading to the player animation graph.
void PipboyManager::SetInputGraphVariables() {
  StickPoint &axis = InputVector;
  if (StickPoint::magnitude(axis.x, axis.y) < 0.01 || _isnan(axis.x) ||
      _isnan(axis.y)) {
    axis.x = axis.y = 0.0f;
  } else {
    float length = axis.length();
    if (length > 1.0f) {
      float scale = 1.0f / length;
      axis.x *= scale;
      axis.y *= scale;
    }
  }

  IAnimationGraphManagerHolder_SetGraphVariable_float(&pPlayer_2->graph, strPipboyInputMagnitude, axis.length());
  IAnimationGraphManagerHolder_SetGraphVariable_float(&pPlayer_2->graph, strPipboyInputX, (axis.x - -1.0f) * 0.5f);
  IAnimationGraphManagerHolder_SetGraphVariable_float(&pPlayer_2->graph, strPipboyInputY, (axis.y - -1.0f) * 0.5f);
  IAnimationGraphManagerHolder_SetGraphVariable_float(&pPlayer_2->graph, strPipboyInputXScaled, fPipboyRotationInputScalar_uValue_str * axis.x);
  IAnimationGraphManagerHolder_SetGraphVariable_float(&pPlayer_2->graph, strPipboyInputYScaled, fPipboyRotationInputScalar_uValue_str * axis.y);

  float angle;
  if (StickPoint(axis.x, axis.y).length() == 0.0f) {
    IAnimationGraphManagerHolder_SetGraphVariable_float(&pPlayer_2->graph, strZeroToOneAngle, 0.0f);
  } else {
    StickPoint direction = unitDirection(axis);
    angle =
        (atan2f(direction.x, direction.y) - -3.14159274f) * 0.159154937f + 0.5f;
    if (angle > 1.0f)
      angle = fmodf(angle, 1.0f);
    else if (angle < 0.0f)
      angle = fmodf(angle, 1.0f) + 1.0f;
    IAnimationGraphManagerHolder_SetGraphVariable_float(&pPlayer_2->graph, strZeroToOneAngle, angle);
  }
}
}   // namespace ns_PipboyManager_SetInputGraphVariables

// @f4 0x140c21580  game/interface/PipboyManager.cpp:1008
namespace ns_PipboyManager_SmoothInput {
template <class T, class Ops = BSTPointDefaultOps<T> >
struct BSTPoint2 {
    T x, y;
    BSTPoint2(T ax, T ay) : x(ax), y(ay) {}
    BSTPoint2 operator*(T scale) const { return BSTPoint2(x * scale, y * scale); }
    BSTPoint2 operator/(T scale) const { return *this * (T(1) / scale); }
    BSTPoint2& operator+=(const BSTPoint2& other) { x += other.x; y += other.y; return *this; }
    BSTPoint2& operator=(const BSTPoint2& other) { x = other.x; y = other.y; return *this; }
};

extern SettingT<INISettingCollection> fPipboyRotateFollowSpeed, fPipboyRotateSpeed;
extern float appTimer_fRealTimeDelta;

class PipboyManager {
    char pad00[0x24];
    BSTPoint2<float> InputVector, NewInput;
protected:
    void SmoothInput();
};

// src: PC_PDB_2019 0x140c21580
void PipboyManager::SmoothInput()
{
    // Q14: Compute the rotation step before reading the follow speed.
    const float step = fPipboyRotateSpeed.uValue.f * appTimer_fRealTimeDelta;
    const float follow = fPipboyRotateFollowSpeed.uValue.f;
    const float whole = floorf(follow);
    const float oldWeight = whole * step;
    const float newWeight = (follow - whole) * step;
    const float totalWeight = follow * step;
    BSTPoint2<float> weighted = InputVector * oldWeight;
    weighted += NewInput * newWeight;
    InputVector = weighted / totalWeight;
}
}   // namespace ns_PipboyManager_SmoothInput
