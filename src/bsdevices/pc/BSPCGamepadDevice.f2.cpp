// Functions of bsdevices/pc/BSPCGamepadDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "types/ThumbstickDirectionHandler.h"
#include "types/BSInputEventQueue.h"
#include "enums/DIRECTION_VAL.h"

// @f4 0x141b32580  bsdevices/pc/BSPCGamepadDevice.cpp:36
struct __declspec(align(8)) GamepadState {
    unsigned packet;
    unsigned short buttons;
    unsigned char leftTrigger, rightTrigger;
    short leftX, leftY, rightX, rightY;
    float leftValue, rightValue, lx, ly, rx, ry;
};


struct BSPCGamepadDeviceHandler {
    struct Methods {
        void *deviceMethods[14];
        void (*disconnect)(BSPCGamepadDeviceHandler *);
    } *methods;
};
struct BSPCGamepadDevice {
    virtual void Poll(float afPollDelta);
    int eDeviceType, _DeviceID;
    char DeviceButtons[48], ButtonNameIDMap[48];
    ThumbstickDirectionHandler LTDirectionHandler, RTDirectionHandler;
    int iForceGamepadID;
    bool bConnected, bListeningForInput;
    BSPCGamepadDeviceHandler *handler;
    GamepadState PrevState, CurrState;
};

extern bool bGamepadEnable_G_uValue_str;
extern const unsigned short buttonEnumsA[14];
extern float fTriggerDeadzone_G_uValue_str, fLThumbDeadzoneMax_G_uValue_str, fLThumbDeadzone_G_uValue_str, fRThumbDeadzoneMax_G_uValue_str, fRThumbDeadzone_G_uValue_str;
extern BSInputEventQueue *BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
extern unsigned XInputGetState(int, GamepadState *);
extern void BSInputDevice_CreateButtonEvent_bool(BSPCGamepadDevice *, int, float, bool, bool);
extern float BSGamepadDevice_NormalizeTriggerValue(const BSPCGamepadDevice *, int, float);
extern void BSGamepadDevice_ProcessThumbstickValue(BSPCGamepadDevice *, int, int, float, float, float &, float &);
extern void BSInputDevice_CreateButtonEvent(BSPCGamepadDevice *, int, float, float, float);
extern void ThumbstickDirectionHandler_HandleThumbstickEvent(ThumbstickDirectionHandler *, float, float, float, int &, int &);
extern void BSInputEventQueue_AddThumbstickEvent(BSInputEventQueue *, int, int, float, float, int, int);

// src: PC_PDB_2019 0x141b32580
void BSPCGamepadDevice::Poll(float afPollDelta)
{
    memcpy(&PrevState, &CurrState, sizeof(PrevState));
    unsigned result = 1167;
    if (_DeviceID != -1 && bGamepadEnable_G_uValue_str)
        result = XInputGetState(_DeviceID, &CurrState);
    if (result == 0) {
        for (unsigned i = 0; i < 14; ++i) {
            BSInputDevice_CreateButtonEvent_bool(this, buttonEnumsA[i], afPollDelta,
                (PrevState.buttons & buttonEnumsA[i]) != 0, (CurrState.buttons & buttonEnumsA[i]) != 0);
        }
        CurrState.leftValue = BSGamepadDevice_NormalizeTriggerValue(this, CurrState.leftTrigger, fTriggerDeadzone_G_uValue_str);
        CurrState.rightValue = BSGamepadDevice_NormalizeTriggerValue(this, CurrState.rightTrigger, fTriggerDeadzone_G_uValue_str);
        BSGamepadDevice_ProcessThumbstickValue(this, CurrState.leftX, CurrState.leftY, fLThumbDeadzone_G_uValue_str,
            fLThumbDeadzoneMax_G_uValue_str, CurrState.lx, CurrState.ly);
        BSGamepadDevice_ProcessThumbstickValue(this, CurrState.rightX, CurrState.rightY, fRThumbDeadzone_G_uValue_str,
            fRThumbDeadzoneMax_G_uValue_str, CurrState.rx, CurrState.ry);
        BSInputDevice_CreateButtonEvent(this, 9, afPollDelta, PrevState.leftValue, CurrState.leftValue);
        BSInputDevice_CreateButtonEvent(this, 10, afPollDelta, PrevState.rightValue, CurrState.rightValue);
        if (PrevState.lx || PrevState.ly || CurrState.lx || CurrState.ly) {
            int eprevDir = DV_NONE, ecurrDir = DV_NONE;
            ThumbstickDirectionHandler_HandleThumbstickEvent(&LTDirectionHandler, afPollDelta, CurrState.lx, CurrState.ly, eprevDir, ecurrDir);
            BSInputEventQueue_AddThumbstickEvent(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, _DeviceID, ThumbstickEvent::TI_LEFT, CurrState.lx, CurrState.ly, eprevDir, ecurrDir);
        }
        if (PrevState.rx || PrevState.ry || CurrState.rx || CurrState.ry) {
            int eprevDir = DV_NONE, ecurrDir = DV_NONE;
            ThumbstickDirectionHandler_HandleThumbstickEvent(&RTDirectionHandler, afPollDelta, CurrState.rx, CurrState.ry, eprevDir, ecurrDir);
            BSInputEventQueue_AddThumbstickEvent(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, _DeviceID, ThumbstickEvent::TI_RIGHT, CurrState.rx, CurrState.ry, eprevDir, ecurrDir);
        }
    } else if (result == 1167) {
        memset(&CurrState, 0, sizeof(CurrState));
        handler->methods->disconnect(handler);
    }
}
