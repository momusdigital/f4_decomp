// ExamineConfirmMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/GameMenuBase.h"

class ButtonEvent;
class InputEvent;
class ThumbstickEvent;
class UIMessage;

class ExamineConfirmMenu : public GameMenuBase
{
public:
    virtual ~ExamineConfirmMenu();
    static bool QLastResult();
    static void SetConfirmCallback(void *);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void MapCodeObjectFunctions();
    virtual int ProcessMessage(UIMessage &);
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const ButtonEvent *);
    virtual void HandleEvent(const ThumbstickEvent *);
    void Initialize(void *);

    __declspec(align(8)) uint8_t ConfirmObj[0x20];   // Scaleform::GFx::Value, 0xe0
};   // 0x100
