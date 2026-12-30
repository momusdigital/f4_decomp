// Functions of bsdevices/pc/BSPCGamepadDeviceHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "types/BSInputEventQueue.h"

// @f4 0x141b31cf0  bsdevices/pc/BSPCGamepadDeviceHandler.cpp:82
extern SettingT<INIPrefSettingCollection> bGamepadEnable_G;


extern BSInputEventQueue* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;

struct XINPUT_CAPABILITIES {
    uint8_t Type;
    uint8_t SubType;
    uint16_t Flags;
    uint16_t wButtons;
    uint8_t bLeftTrigger;
    uint8_t bRightTrigger;
    int16_t sThumbLX;
    int16_t sThumbLY;
    int16_t sThumbRX;
    int16_t sThumbRY;
    uint16_t wLeftMotorSpeed;
    uint16_t wRightMotorSpeed;
};

struct ScePadData {
    uint32_t buttons;
    uint8_t leftStickX;
    uint8_t leftStickY;
    uint8_t rightStickX;
    uint8_t rightStickY;
    uint8_t l2Analog;
    uint8_t r2Analog;
    uint8_t analogReserved[2];
    float orientation[4];
    float acceleration[3];
    float angularVelocity[3];
    uint8_t touchData[24];
    bool connected;
    uint64_t timestamp;
    uint8_t extUnitData[16];
    uint8_t connectedCount;
    uint8_t reserve[15];
};

uint32_t XInputGetCapabilities(uint32_t dwUserIndex, uint32_t dwFlags, XINPUT_CAPABILITIES* pCapabilities);
int scePadReadState(int handle, ScePadData* pData);
int scePadOpen(int userID, int type, int index, void* param);
int scePadClose(int handle);

class BSGamepadDevice {
public:
    BSGamepadDevice();

    virtual void Initialize() = 0;
    virtual void Poll(float delta) = 0;
    virtual void Shutdown() = 0;
    virtual bool IsEnabled() const;
    virtual ~BSGamepadDevice();
    virtual void ClearInputState() = 0;
    virtual void SetRumble(float leftMotor, float rightMotor) = 0;
    virtual void SetLEDColor(uint8_t r, uint8_t g, uint8_t b);
    virtual void RestoreDirectionRepeatRates(bool reset);
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void NormalizeThumbstick(int32_t rawX, int32_t rawY, float* outX, float* outY);
    virtual void VirtualSlot13();

    uint32_t deviceType;
    int32_t deviceID;
    uint64_t inputDeviceData[12];
    uint32_t leftThumbstickHandler[7];
    uint32_t rightThumbstickHandler[7];
    int32_t debugGamepadID;
    bool connected;
    bool allowRumble;
};

class BSPCGamepadDeviceHandler;

class BSPCGamepadDeviceDelegate : public BSGamepadDevice {
public:
    BSPCGamepadDeviceHandler* pGamepadHandler;
};

class BSPCGamepadDevice : public BSPCGamepadDeviceDelegate {
public:
    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    virtual void Initialize();
    virtual void Poll(float delta);
    virtual void Shutdown();
    virtual ~BSPCGamepadDevice();
    virtual void ClearInputState();
    virtual void SetRumble(float leftMotor, float rightMotor);

    uint32_t prevPacketNumber;
    uint16_t prevButtons;
    uint8_t prevLeftTrigger;
    uint8_t prevRightTrigger;
    int16_t prevThumbLX;
    int16_t prevThumbLY;
    int16_t prevThumbRX;
    int16_t prevThumbRY;
    float prevTriggerAndStickFloats[6];
    uint32_t currPacketNumber;
    uint16_t currButtons;
    uint8_t currLeftTrigger;
    uint8_t currRightTrigger;
    int16_t currThumbLX;
    int16_t currThumbLY;
    int16_t currThumbRX;
    int16_t currThumbRY;
    float currTriggerAndStickFloats[6];
};

class BSPCOrbisGamepadDevice : public BSPCGamepadDeviceDelegate {
public:
    virtual void Initialize();
    virtual void Poll(float delta);
    virtual void Shutdown();
    virtual ~BSPCOrbisGamepadDevice();
    virtual void ClearInputState();
    virtual void SetRumble(float leftMotor, float rightMotor);

    ScePadData prevPadData;
    float prevTriggerAndStickFloats[6];
    ScePadData currPadData;
    float currTriggerAndStickFloats[6];
};

class BSPCGamepadDeviceHandler : public BSGamepadDevice {
public:
    virtual void FindConnectedGamepadID();

    BSPCGamepadDeviceDelegate* pCurrentPCGamePadDelegate;
};

// src: PC_PDB_2019 0x141b31cf0
void BSPCGamepadDeviceHandler::FindConnectedGamepadID() {
    BSPCGamepadDeviceDelegate* newDelegate = nullptr;
    bool wasConnected = (deviceID != -1);
    deviceID = -1;
    connected = false;

    uint32_t i = 0;
    while (!connected && bGamepadEnable_G.uValue.b && i < 4) {
        if (debugGamepadID != -1) {
            i = debugGamepadID;
        }

        XINPUT_CAPABILITIES caps;
        if (XInputGetCapabilities(i, 1, &caps) == 0) {
            deviceID = i;
            newDelegate = new BSPCGamepadDevice();
        } else if (deviceID < 0) {
            deviceID = scePadOpen(i + 1, 0, 0, nullptr);
            if (deviceID > 0) {
                ScePadData testState;
                if (scePadReadState(deviceID, &testState) == 0) {
                    if (testState.connected) {
                        newDelegate = new BSPCOrbisGamepadDevice();
                    } else {
                        scePadClose(deviceID);
                        deviceID = -1;
                    }
                }
            }
        }

        if (newDelegate) {
            connected = true;
            if (pCurrentPCGamePadDelegate) {
                delete pCurrentPCGamePadDelegate;
                pCurrentPCGamePadDelegate = nullptr;
            }
            if (!pCurrentPCGamePadDelegate) {
                pCurrentPCGamePadDelegate = newDelegate;
                newDelegate->pGamepadHandler = this;
                pCurrentPCGamePadDelegate->deviceID = deviceID;
                pCurrentPCGamePadDelegate->Initialize();
            }
        }

        if (deviceID < -1) {
            deviceID = -1;
        }

        if (debugGamepadID != -1) {
            break;
        }
        ++i;
    }

    if (!connected) {
        if (wasConnected) {
            BSTSingletonSDMBase_pinstanceS_BSInputEventQueue->AddConnectEvent(deviceType, deviceID, false);
        }
        deviceID = -1;
    } else {
        BSTSingletonSDMBase_pinstanceS_BSInputEventQueue->AddConnectEvent(deviceType, deviceID, true);
    }
}
