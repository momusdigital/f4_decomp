#include "f4_common.h"
#include "enums/UI_MESSAGE_TYPE.h"

// src: PC_PDB_2019 0x140b152b0
class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(const char* aText) throw();
    const char* text;
};

class StringHolder {
public:
    const char* text;
};

class MenuObject {
public:
    virtual void unk00();
    virtual void HasIDCode();
    virtual StringHolder* getText();
    char padding08[0x20];
    void* compareValue;
    char padding30[8];
    float minValue;
    float maxValue;
};

namespace UserEvents {
    const BSFixedString& QActivate();
    const BSFixedString& QCancel();
}
namespace UIUtils {
    void PlayMenuSound(const char* aName);
}
namespace InterfaceStrings {
    const BSFixedString& QExamineConfirmMenu();
}

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& aMessage, UI_MESSAGE_TYPE aType);
};

extern "C" {
    int atexit(void (*aFn)());
    extern unsigned int UserEvents_QAccept_local_static_guard;
    extern BSFixedString UserEvents_QAccept_AcceptStr;
    extern char str_Accept[];
    void atexit_UserEvents_QAccept_AcceptStr();
    extern char nsExamineConfirmMenu_LastResult;
    extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    extern char str_UIMenuCancel[];
}

inline void* operator new(size_t, void* aWhere) throw() { return aWhere; }

class ButtonEvent;
class ExamineConfirmMenu {
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);
};

void ExamineConfirmMenu::HandleEvent(const ButtonEvent* apEvent)
{
    MenuObject* menu = (MenuObject*)apEvent;
    if (0.0f != menu->minValue || 0.0f > menu->maxValue)
        return;

    unsigned int flags = UserEvents_QAccept_local_static_guard;
    if (!(flags & 1)) {
        flags |= 1;
        UserEvents_QAccept_local_static_guard = flags;
        new (&UserEvents_QAccept_AcceptStr) BSFixedString(str_Accept);
        atexit(&atexit_UserEvents_QAccept_AcceptStr);
    }

    if (menu->getText()->text == UserEvents_QAccept_AcceptStr.text)
        goto accepted;

    const BSFixedString& active = UserEvents::QActivate();
    if (menu->compareValue == active.text)
        goto accepted;

    const BSFixedString& cancel = UserEvents::QCancel();
    if (menu->getText()->text != cancel.text)
        return;

    UIUtils::PlayMenuSound(str_UIMenuCancel);
    nsExamineConfirmMenu_LastResult = 0;
    goto done;

accepted:
    nsExamineConfirmMenu_LastResult = 1;

done:
    void* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    const BSFixedString& name = InterfaceStrings::QExamineConfirmMenu();
    ((UIMessageQueue*)queue)->AddMessage(name, UIMT_HIDE);
}
