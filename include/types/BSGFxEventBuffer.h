// BSGFxEventBuffer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"

class BSGFxEventBuffer : public BSTSingletonSDM<BSGFxEventBuffer,BSTSingletonSDMOpStaticBuffer>
{
public:
    void *GetKeyEvent(int, int, unsigned char, unsigned long, unsigned char);
    void *GetCharEvent(unsigned long, unsigned char);
    void *GetMouseEvent(int, unsigned int, int, int, float, unsigned int);
    void *GetGamePadAnalogEvent(int, float, float);
    void ClearEventBuffers();

    unsigned int uiTopKeyEventIndex;   // 0x4
    unsigned int uiTopCharEventIndex;   // 0x8
    unsigned int uiTopMouseEventIndex;   // 0xc
    unsigned int uiTopGamePadAnalogEventIndex;   // 0x10
    __declspec(align(4)) uint8_t KeyEventsA[0x300];   // Scaleform::GFx::KeyEvent[768], 0x14
    __declspec(align(4)) uint8_t CharEventsA[0x200];   // Scaleform::GFx::CharEvent[512], 0x314
    __declspec(align(4)) uint8_t MouseEventsA[0x1c0];   // Scaleform::GFx::MouseEvent[448], 0x514
    __declspec(align(4)) uint8_t GamePadAnalogEventsA[0x60];   // Scaleform::GFx::GamePadAnalogEvent[96], 0x6d4
};   // 0x734
