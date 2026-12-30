// Functions of game/interface/menus/LevelUpMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/InputEvent.h"

// @f4 0x140b38cd0  game/interface/menus/LevelUpMenu.cpp:523
// src: PDB 1.10.155 ButtonEvent
struct ButtonEvent {
    void** vtable;
    char reserved0[0x1c];
    int eHandled;
    char reserved1[0x10];
    float fValue;
    float fHeldDownSecs;
};

typedef BSFixedString* UserEventFn(void*);

// Returns the event's interned user-event name. // src: PDB 1.10.155
static inline BSFixedString* userEvent(ButtonEvent* apEvent)
{
    return ((UserEventFn**)apEvent->vtable)[2](apEvent);
}

// src: PDB 1.10.155 LevelUpMenu
struct LevelUpMenu {
    void HandleEvent(ButtonEvent* apEvent); // src: PDB 1.10.155
};

extern const float real_3f800000;
extern const float real_bf800000;
extern const unsigned char str_empty[];
extern const char str_ZoomIn[];
extern const char str_ZoomOut[];
extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString UserEvents_QZoomIn_ZoomInStr;
extern unsigned UserEvents_QZoomIn_local_static_guard;
extern BSFixedString UserEvents_QZoomOut_ZoomOutStr;
extern unsigned UserEvents_QZoomOut_local_static_guard;
extern BSFixedString strCurrZoomDirection;
extern unsigned S4_LevelUpMenu;

extern void BSFixedString_ctor(void* aString);
extern void BSFixedString_ctor_char(void* aString, const void* aSource);
extern void BSFixedString_operator_assign(void* aString, const void* aSource);
extern BSFixedString* BSFixedString_QEmptyString();
extern void LevelUpMenu_ZoomGrid(void* aMenu, float aDelta);
extern const BSFixedString* UserEvents_QZoomOut();
extern bool IMenu_ShouldHandleEvent(void* aMenu, void* apEvent);
extern void IMenu_HandleEvent(void* aMenu, void* apEvent);
extern void atexit_atonexit(void (*aCleanup)());
extern void atexit_LevelUpMenu_HandleEvent_strCurrZoomDirection();
extern void atexit_UserEvents_QZoomIn_ZoomInStr();
extern void atexit_UserEvents_QZoomOut_ZoomOutStr();
extern void atexit_BSFixedString_QEmptyString_empty();

void LevelUpMenu::HandleEvent(ButtonEvent* apEvent)
{
    unsigned guard;
    const BSFixedString* firstZoomDirection;
    float step;
    const BSFixedString* source;
    const BSFixedString* secondZoomDirection;

    guard = S4_LevelUpMenu;
    if ((guard & 1) == 0) {
        S4_LevelUpMenu = guard | 1;
        BSFixedString_ctor(&strCurrZoomDirection);
        atexit_atonexit(atexit_LevelUpMenu_HandleEvent_strCurrZoomDirection);
    }
    guard = UserEvents_QZoomIn_local_static_guard;
    if ((guard & 1) == 0) {
        UserEvents_QZoomIn_local_static_guard = guard | 1;
        BSFixedString_ctor_char(&UserEvents_QZoomIn_ZoomInStr, str_ZoomIn);
        atexit_atonexit(atexit_UserEvents_QZoomIn_ZoomInStr);
    }
    if (userEvent(apEvent)->pData == UserEvents_QZoomIn_ZoomInStr.pData)
        goto zoomKey;
    guard = UserEvents_QZoomOut_local_static_guard;
    if ((guard & 1) == 0) {
        UserEvents_QZoomOut_local_static_guard = guard | 1;
        BSFixedString_ctor_char(&UserEvents_QZoomOut_ZoomOutStr, str_ZoomOut);
        atexit_atonexit(atexit_UserEvents_QZoomOut_ZoomOutStr);
    }
    if (userEvent(apEvent)->pData != UserEvents_QZoomOut_ZoomOutStr.pData)
        goto baseHandle;

zoomKey:
    if (apEvent->fValue != 0.0f) {
        if (apEvent->fHeldDownSecs == 0.0f) {
            guard = BSFixedString_QEmptyString_local_static_guard;
            if ((guard & 1) == 0) {
                BSFixedString_QEmptyString_local_static_guard = guard | 1;
                BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
                atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
            }
            if (strCurrZoomDirection.pData != BSFixedString_QEmptyString_empty.pData)
                goto heldBranch;
            firstZoomDirection = UserEvents_QZoomOut();
            step = (userEvent(apEvent)->pData == firstZoomDirection->pData) ? real_bf800000 : real_3f800000;
            LevelUpMenu_ZoomGrid(this - 16, step);
            source = userEvent(apEvent);
            goto assignSource;
        }
heldBranch:
        if (apEvent->fValue != 0.0f) {
            if (apEvent->fHeldDownSecs >= 0.0f &&
                (strCurrZoomDirection.pData == userEvent(apEvent)->pData ||
                 strCurrZoomDirection.pData == BSFixedString_QEmptyString()->pData)) {
                secondZoomDirection = UserEvents_QZoomOut();
                step = (userEvent(apEvent)->pData == secondZoomDirection->pData) ? real_bf800000 : real_3f800000;
                LevelUpMenu_ZoomGrid(this - 16, step);
                goto setHandled;
            }
            if (apEvent->fValue != 0.0f)
                goto setHandled;
        }
    }
    if (apEvent->fHeldDownSecs < 0.0f ||
        !(strCurrZoomDirection.pData == userEvent(apEvent)->pData ||
          strCurrZoomDirection.pData == BSFixedString_QEmptyString()->pData))
        goto setHandled;
    LevelUpMenu_ZoomGrid(this - 16, 0.0);
    BSFixedString_operator_assign(&strCurrZoomDirection, BSFixedString_QEmptyString());
    goto setHandled;
assignSource:
    BSFixedString_operator_assign(&strCurrZoomDirection, source);
setHandled:
    apEvent->eHandled = InputEvent::HR_HANDLED_STOP;
baseHandle:
    if (IMenu_ShouldHandleEvent(this, apEvent))
        IMenu_HandleEvent(this, apEvent);
}

// @f4 0x140b3a570  game/interface/menus/LevelUpMenu.cpp:70
// src: PC_PDB_2019 0x140b3a570
// Game/Interface/Menus/LevelUpMenu.cpp

extern bool nsLevelUpMenu_LevelUpReminderTimer_IsActive;
extern float nsLevelUpMenu_LevelUpReminderTimer;
extern float nsLevelUpMenu_LevelUpReminderTimer_CountdownDuration;
extern float appTimer_fRealTimeDelta;
extern float real_3a83126f;
extern const char* sLevelUpAvailable_uValue_str;
extern unsigned int iLevelUpReminder_uValue_str;

namespace SendHUDMessage
{
void ShowHUDMessage(const char* apText, const char* apSound, bool aUnk1, bool aUnk2);
}

namespace nsLevelUpMenu
{
void TickLevelUpReminder()
{
    if (!nsLevelUpMenu_LevelUpReminderTimer_IsActive)
        return;

    nsLevelUpMenu_LevelUpReminderTimer -= appTimer_fRealTimeDelta;
    if (nsLevelUpMenu_LevelUpReminderTimer < 0.0f)
        nsLevelUpMenu_LevelUpReminderTimer = 0.0f;
    if (nsLevelUpMenu_LevelUpReminderTimer == 0.0f)
    {
        SendHUDMessage::ShowHUDMessage(sLevelUpAvailable_uValue_str, nullptr, true, true);
        nsLevelUpMenu_LevelUpReminderTimer_IsActive = true;
        float fDuration = (float)iLevelUpReminder_uValue_str * real_3a83126f;
        nsLevelUpMenu_LevelUpReminderTimer = fDuration;
        nsLevelUpMenu_LevelUpReminderTimer_CountdownDuration = fDuration;
    }
}
}
