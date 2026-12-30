#include "f4_common.h"
#include "enums/INPUT_EVENT_TYPE.h"

// src: PC_PDB_2019 0x140b15120

extern "C" int atexit(void (*)());

class BSFixedString
{
public:
    BSFixedString() throw();
    BSFixedString(char const* apText) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString const& arOther) throw();
    char const* m_data;
};

namespace UserEvents
{
    BSFixedString const& QActivate();
    BSFixedString const& QCancel();
}

class InputEvent
{
public:
    virtual void Unk00();
    virtual void HasIDCode();
    virtual BSFixedString* GetName() const;
    unsigned int eDevice;
    int iDeviceID;
    unsigned int eEventType;
    InputEvent* pNext;
    unsigned int uiTimeCode;
    unsigned int eHandled;
    void* pUserData;
};

class ExamineConfirmMenu
{
public:
    virtual bool ShouldHandleEvent(InputEvent const* apEvent);
};

extern "C" BSFixedString UserEvents_QLeftStick_LeftStickStr;
extern "C" unsigned int UserEvents_QLeftStick_local_static_guard;
extern "C" char str_LeftStick[];
extern "C" void atexit_UserEvents_QLeftStick_LeftStickStr();

extern "C" BSFixedString UserEvents_QAccept_AcceptStr;
extern "C" unsigned int UserEvents_QAccept_local_static_guard;
extern "C" char str_Accept[];
extern "C" void atexit_UserEvents_QAccept_AcceptStr();

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }

bool ExamineConfirmMenu::ShouldHandleEvent(InputEvent const* apEvent)
{
    if (!(UserEvents_QLeftStick_local_static_guard & 1))
    {
        UserEvents_QLeftStick_local_static_guard |= 1;
        new (&UserEvents_QLeftStick_LeftStickStr) BSFixedString(str_LeftStick);
        atexit(atexit_UserEvents_QLeftStick_LeftStickStr);
    }

    if (apEvent->GetName()->m_data != UserEvents_QLeftStick_LeftStickStr.m_data)
    {
        if (!(UserEvents_QAccept_local_static_guard & 1))
        {
            UserEvents_QAccept_local_static_guard |= 1;
            new (&UserEvents_QAccept_AcceptStr) BSFixedString(str_Accept);
            atexit(atexit_UserEvents_QAccept_AcceptStr);
        }

        if (apEvent->GetName()->m_data != UserEvents_QAccept_AcceptStr.m_data)
        {
            if (apEvent->eEventType != IET_BUTTON || apEvent->pUserData != UserEvents::QActivate().m_data)
            {
                BSFixedString const* cancel = &UserEvents::QCancel();
                if (apEvent->GetName()->m_data != cancel->m_data)
                    return false;
            }
        }
    }

    return true;
}
