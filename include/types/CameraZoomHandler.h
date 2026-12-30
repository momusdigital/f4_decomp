// CameraZoomHandler: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSInputEventUser.h"

class ButtonEvent;

struct CameraZoomHandler : public BSInputEventUser
{
public:
    virtual ~CameraZoomHandler();
    void UpdateTimer();
    virtual void HandleEvent(const ButtonEvent *);

    float fDisablePipboyOnZoomTimer;   // 0x10
    __declspec(align(8)) uint8_t spInputLayer[0x8];   // BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>, 0x18
};   // 0x20
