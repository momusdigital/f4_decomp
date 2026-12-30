// BSGamepadDevice: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSInputDevice.h"
#include "types/ThumbstickDirectionHandler.h"

class BSGamepadDevice : public BSInputDevice
{
public:
    virtual ~BSGamepadDevice();
    virtual void SetVibration(float, float);
    virtual void SetDirectionRepeatRates(float, float, bool);
    virtual void RestoreDirectionRepeatRates(bool);
    virtual void SetDeviceLight();
    virtual void ResetDeviceLight();
    virtual bool IsRemoteController();
    virtual void NormalizeThumbstickValue(int, int, float &, float &) const;
    virtual void DoEnableListeningMode();
    virtual void Initialize();
    virtual void Poll(float);
    virtual void Shutdown();
    virtual void ClearInputState();
    virtual bool IsConnected() const;
    void ProcessThumbstickValue(int, int, float, float, float &, float &);
    void ProcessThumbstickValueNormalized(float, float, float, float, float &, float &);

    ThumbstickDirectionHandler LTDirectionHandler;   // 0x70
    ThumbstickDirectionHandler RTDirectionHandler;   // 0x8c
    int iForceGamepadID;   // 0xa8
    bool bConnected;   // 0xac
    bool bListeningForInput;   // 0xad

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float NormalizeTriggerValue(const int, const float) const;
    static float FLerp01(float, float, float);
};   // 0xb0
