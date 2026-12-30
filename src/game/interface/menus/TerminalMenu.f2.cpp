// Functions of game/interface/menus/TerminalMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/ButtonEvent.h"
#include "types/InputEvent.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x140bca740  game/interface/menus/TerminalMenu.cpp:2632
namespace ns_TerminalMenu_HandleEvent {
// src: PC_PDB_2019 0x140bca740

class BSFixedString
{
public:
    const char* text;
};


class IMenu
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);
};

class TerminalMenu : public IMenu
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);

    uint8_t pad08[0x249];
    uint8_t cancelFlag;
};

struct StringHolder
{
    const char* text;
};

struct Info
{
    virtual void unk00();
    virtual void HasIDCode();
    virtual StringHolder* QUserEvent();
    uint8_t pad08[0x20];
    void* strUserEvent_pData;
    uint8_t unk30[8];
    float unk38;
    float unk3c;
};

extern uint32_t UserEvents_QCancel_local_static_guard;
extern BSFixedString UserEvents_QCancel_CancelStr;
extern uint8_t atexit_UserEvents_QCancel_CancelStr;
extern float fTerminalHoldButtonClose_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

extern "C" void BSFixedString_ctor_char(BSFixedString* str, const char* text);
extern "C" void atexit_atonexit(void* obj);
extern "C" StringHolder* UserEvents_QPipboy();
extern "C" void* InterfaceStrings_QTerminalMenu();
extern "C" void UIMessageQueue_AddMessage(void* target, void* handle, int mode);

static inline void InitCancel()
{
    if ((UserEvents_QCancel_local_static_guard & 1) == 0)
    {
        UserEvents_QCancel_local_static_guard |= 1;
        BSFixedString_ctor_char(&UserEvents_QCancel_CancelStr, "Cancel");
        atexit_atonexit(&atexit_UserEvents_QCancel_CancelStr);
    }
}

void TerminalMenu::HandleEvent(const ButtonEvent* apEvent)
{
    IMenu::HandleEvent(apEvent);

    InitCancel();

    Info* info = (Info*)apEvent;
    StringHolder* holder = info->QUserEvent();
    if (holder->text == UserEvents_QCancel_CancelStr.text &&
        0.0f != info->unk38 &&
        0.0f == info->unk3c)
    {
        cancelFlag = 1;
    }

    if (cancelFlag == 0)
        return;

    if (0.0f == info->unk38)
    {
        if (0.0f > info->unk3c)
            goto retry;
        if (info->strUserEvent_pData == UserEvents_QPipboy()->text)
            goto finish;
    }
    else
    {
        goto retry;
    }

retry:
    InitCancel();
    if (info->strUserEvent_pData != UserEvents_QCancel_CancelStr.text)
        return;
    if (0.0f == info->unk38)
        return;
    if (fTerminalHoldButtonClose_uValue_str > info->unk3c)
        return;

finish:
    void* target = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    void* handle = InterfaceStrings_QTerminalMenu();
    UIMessageQueue_AddMessage(target, handle, UIMT_HIDE);
}
}   // namespace ns_TerminalMenu_HandleEvent

// @f4 0x140bd2c60  game/interface/menus/TerminalMenu.cpp:369
namespace ns_TerminalMenuUtils_IsCloseMenuButtonEvent {
extern int32_t UserEvents_QCancel_local_static_guard;
extern void* UserEvents_QCancel_CancelStr;
extern uint8_t atexit_UserEvents_QCancel_CancelStr;
extern char str_Cancel;
extern float fTerminalHoldButtonClose_uValue_str;

void BSFixedString_ctor_char(void* target, const char* text);
void atexit_atonexit(void* object);

struct ButtonEvent
{
    void* unk00;
    void* unk08;
    void* unk10;
    InputEvent* pNext;
    void* unk20;
    void* strUserEvent;
    float iIDCode;
    float unk34;
    float fValue;
    float fHeldDownSecs;
};

bool TerminalMenuUtils_IsCloseMenuButtonEvent(const ButtonEvent& arEvent)
{
    if ((UserEvents_QCancel_local_static_guard & 1) == 0)
    {
        UserEvents_QCancel_local_static_guard |= 1;
        BSFixedString_ctor_char(&UserEvents_QCancel_CancelStr, &str_Cancel);
        atexit_atonexit(&atexit_UserEvents_QCancel_CancelStr);
    }

    if (arEvent.strUserEvent == UserEvents_QCancel_CancelStr)
    {
        if (arEvent.fValue != 0.0f)
        {
            if (fTerminalHoldButtonClose_uValue_str <= arEvent.fHeldDownSecs)
                return true;
        }
    }
    return false;
}
}   // namespace ns_TerminalMenuUtils_IsCloseMenuButtonEvent
