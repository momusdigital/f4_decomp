// Functions of bsdevices/pc/BSPCOrbisGamePadDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/ThumbstickDirectionHandler.h"
#include "types/BSInputEventQueue.h"
#include "enums/DIRECTION_VAL.h"

// @f4 0x141b33890  bsdevices/pc/BSPCOrbisGamepadDevice.cpp:83
namespace ns_BSPCOrbisGamepadDevice_Poll {
class BSInputDevice { public: virtual void Poll(float) = 0; };
class BSGamepadDevice : public BSInputDevice {};
extern void BSInputDevice_CreateButtonEvent_bool(BSInputDevice *self, int aiButtonID, float afDelta, bool abPrevPressed, bool abCurrPressed);
extern float BSGamepadDevice_NormalizeTriggerValue(BSGamepadDevice const *self, int aiValue, float afDeadZoneThreshold);
extern void BSGamepadDevice_ProcessThumbstickValue(BSGamepadDevice *self, int aiXHardware, int aiYHardware, float afMinDeadzone, float afMaxDeadzone, float & arfXOut, float & arfYOut);
extern void BSInputDevice_CreateButtonEvent(BSInputDevice *self, int aiButtonID, float afDelta, float afPrevValue, float afCurrValue);
extern void ThumbstickDirectionHandler_HandleThumbstickEvent(ThumbstickDirectionHandler *self, float afPollDelta, float afX, float afY, void * arPrevDir, void * arCurrDir);
extern void BSInputEventQueue_AddThumbstickEvent(BSInputEventQueue *self, int aDeviceID, int aeID, float afXValue, float afYValue, int aePrevDir, int aeCurrDir);
struct PadState {
    unsigned buttons;
    unsigned char lx, ly, rx, ry, l2, r2;
    char sensorData[66];
    bool connected;
    char deviceData[43];
    float leftTrigger, rightTrigger, leftX, leftY, rightX, rightY;
};
extern int scePadReadState(int, PadState*);
extern void scePadClose(int);
extern bool bGamepadEnable_G_uValue_str;
extern int buttonMapA[14];
extern float fTriggerDeadzone_G_uValue_str, fLThumbDeadzone_G_uValue_str, fLThumbDeadzoneMax_G_uValue_str, fRThumbDeadzone_G_uValue_str, fRThumbDeadzoneMax_G_uValue_str;
extern BSInputEventQueue *BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
struct Delegate;
struct DelegateMethods {
    void (*deviceFunctions[14])();
    void (*Disconnect)(Delegate*);
};
struct Delegate { DelegateMethods *methods; };
class BSPCOrbisGamepadDevice : public BSGamepadDevice {
public:
    char deviceHeader[4];
    int id;
    char inputState[96];
    ThumbstickDirectionHandler leftHandler, rightHandler;
    unsigned gamepadIndex;
    bool connected;
    Delegate *delegate;
    PadState PrevState, CurrState;
    virtual void Poll(float);
};

// src: PC_PDB_2019 0x141b33890
void BSPCOrbisGamepadDevice::Poll(float afPollDelta) {
    memcpy_s(&PrevState, sizeof(PrevState), &CurrState, sizeof(CurrState));
    if (id <= 0 || !bGamepadEnable_G_uValue_str || scePadReadState(id, &CurrState)) return;
    connected = CurrState.connected;
    if (connected) {
        for (unsigned i = 0; i < 14; ++i)
            BSInputDevice_CreateButtonEvent_bool(this, buttonMapA[i], afPollDelta, (PrevState.buttons & buttonMapA[i]) != 0, (CurrState.buttons & buttonMapA[i]) != 0);
        int leftTrigger = CurrState.l2, rightTrigger = CurrState.r2;
        CurrState.leftTrigger = BSGamepadDevice_NormalizeTriggerValue(this, leftTrigger, fTriggerDeadzone_G_uValue_str);
        CurrState.rightTrigger = BSGamepadDevice_NormalizeTriggerValue(this, rightTrigger, fTriggerDeadzone_G_uValue_str);
        {
            int x = CurrState.lx, y = CurrState.ly;
            if (y >= 111 && y <= 145) y = 128;
            if (x > 110 && x < 146) x = 128;
            BSGamepadDevice_ProcessThumbstickValue(this, x, y, fLThumbDeadzone_G_uValue_str, fLThumbDeadzoneMax_G_uValue_str, CurrState.leftX, CurrState.leftY);
        }
        {
            int x = CurrState.rx, y = CurrState.ry;
            if (y >= 111 && y <= 145) y = 128;
            if (x > 110 && x < 146) x = 128;
            BSGamepadDevice_ProcessThumbstickValue(this, x, y, fRThumbDeadzone_G_uValue_str, fRThumbDeadzoneMax_G_uValue_str, CurrState.rightX, CurrState.rightY);
        }
        BSInputDevice_CreateButtonEvent(this, 9, afPollDelta, PrevState.leftTrigger, CurrState.leftTrigger);
        BSInputDevice_CreateButtonEvent(this, 10, afPollDelta, PrevState.rightTrigger, CurrState.rightTrigger);
        if (PrevState.leftX != 0 || PrevState.leftY != 0 || CurrState.leftX != 0 || CurrState.leftY != 0) {
            int eprevDir = DV_NONE, ecurrDir = DV_NONE;
            ThumbstickDirectionHandler_HandleThumbstickEvent(&leftHandler, afPollDelta, CurrState.leftX, CurrState.leftY, &eprevDir, &ecurrDir);
            BSInputEventQueue_AddThumbstickEvent(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, id, ThumbstickEvent::TI_LEFT, CurrState.leftX, CurrState.leftY, eprevDir, ecurrDir);
        }
        if (PrevState.rightX != 0 || PrevState.rightY != 0 || CurrState.rightX != 0 || CurrState.rightY != 0) {
            int eprevDir = DV_NONE, ecurrDir = DV_NONE;
            ThumbstickDirectionHandler_HandleThumbstickEvent(&rightHandler, afPollDelta, CurrState.rightX, CurrState.rightY, &eprevDir, &ecurrDir);
            BSInputEventQueue_AddThumbstickEvent(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, id, ThumbstickEvent::TI_RIGHT, CurrState.rightX, CurrState.rightY, eprevDir, ecurrDir);
        }
    } else {
        memset(&CurrState, 0, sizeof(CurrState));
        if (id > 0) scePadClose(id);
        delegate->methods->Disconnect(delegate);
    }
}
}   // namespace ns_BSPCOrbisGamepadDevice_Poll

// @f4 0x141b33ca0  bsdevices/pc/BSPCOrbisGamepadDevice.cpp:170
extern float real_437f0000; // 255

// src: reasoned (the rumble strengths, one byte each)
struct Rumble
{
    uint8_t low;
    uint8_t high;
};

void scePadSetVibration(uint32_t handle, Rumble* rumble);

// src: RTTI
class BSPCOrbisGamepadDevice
{
public:
    void SetVibration(float low, float high);

    uint8_t  unk00[0xC];
    uint32_t handle; // 0x0C
};

// Virtual slot 6: sets the rumble (each strength 0..1, scaled to a byte and clamped).
void BSPCOrbisGamepadDevice::SetVibration(float low, float high)
{
    low *= real_437f0000;
    high *= real_437f0000;
    if (low > real_437f0000)
        low = real_437f0000;
    else if (low < 0.0f)
        low = 0.0f;
    if (high > real_437f0000)
        high = real_437f0000;
    else if (high < 0.0f)
        high = 0.0f;
    Rumble rumble;
    rumble.low = (uint8_t)low;
    rumble.high = (uint8_t)high;
    scePadSetVibration(handle, &rumble);
}
