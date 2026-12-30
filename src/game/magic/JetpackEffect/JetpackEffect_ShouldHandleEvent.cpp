#include "f4_common.h"
#include "BSTEventSink.h"
#include "Actor.h"
#include "types/BSInputEventReceiver.h"

extern "C" int atexit(void (*)());

class InputEvent;
class ButtonEvent;
class MenuModeChangeEvent;

class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(char const* aText) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString const& arOther) throw();
    char const* m_data;                 // +0x00
};

class ValueModifierEffect {
public:
    virtual void vf0();
    virtual void AdjustForPerks();
protected:
    Actor* GetTarget();
private:
    char pad0[0xa0];   // ValueModifierEffect occupies 0xa8 bytes
};


class BSInputEventUser {
public:
    virtual void vf0();
    virtual bool ShouldHandleEvent(InputEvent const* apEvent);
    virtual void HandleEvent(ButtonEvent const* apEvent);
};

class BSInputEventSingleUser : public BSInputEventReceiver, public BSInputEventUser {
};


class InputEvent {
public:
    virtual void vf0();
    virtual void HasIDCode();
    virtual BSFixedString const& GetName() const;
};

class JetpackEffect : public ValueModifierEffect,
                      public BSInputEventSingleUser,
                      public BSTEventSink<MenuModeChangeEvent> {
public:
    // inherited virtuals
    virtual bool ShouldHandleEvent(InputEvent const* apEvent);
};

extern "C" Actor* pPlayer_2;
extern "C" BSFixedString UserEvents_QJump_JumpStr;      // JumpStr
extern "C" unsigned int UserEvents_QJump_local_static_guard;       // JumpStr init guard
extern "C" char str_Jump[];             // "Jump"
extern "C" void atexit_UserEvents_QJump_JumpStr();             // JumpStr teardown, registered with atexit

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }

// src: PC_PDB_2019 0x140c608e0
bool JetpackEffect::ShouldHandleEvent(InputEvent const* apEvent)
{
    Actor* pTarget = pPlayer_2;
    if (GetTarget() == pTarget)
    {
        if (!(UserEvents_QJump_local_static_guard & 1))
        {
            UserEvents_QJump_local_static_guard |= 1;
            new (&UserEvents_QJump_JumpStr) BSFixedString(str_Jump);
            atexit(&atexit_UserEvents_QJump_JumpStr);
        }
        if (apEvent->GetName().m_data == UserEvents_QJump_JumpStr.m_data)
            return true;
    }
    return false;
}
