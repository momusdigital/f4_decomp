// Functions of game/interface/menus/LooksMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include "BSHandleRefObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "shared/BSInputEventUser.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "BSTSingletonSDM.h"
#include "types/KinectEvent.h"
#include "types/DeviceConnectEvent.h"
#include "types/ThumbstickEvent.h"
#include "types/CursorMoveEvent.h"
#include "types/MouseMoveEvent.h"
#include "types/CharacterEvent.h"
#include "types/BSInputEventSingleUser.h"

// @f4 0x140b3c000  game/interface/menus/LooksMenu.cpp:2656
namespace ns_LooksInputRepeatHandler_HandleEvent {
// src: PC_PDB_2019 0x140b3c000 (LooksInputRepeatHandler::HandleEvent, apEvent)
// src: PDB 1.10.155 (class, struct, enum, member and method names and layouts)

struct BSStringPool
{
    struct Entry;
};

// src: PC_PDB_2019 0x141b41d40, 0x140158810; src: PDB 1.10.155 (member, constructor, destructor, QEmptyString)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    static const BSFixedString& QEmptyString();

    BSStringPool::Entry* pData;
};

extern unsigned int UserEvents_QLeft_local_static_guard;  // UserEvents::QLeft::LeftStr guard bit
extern BSFixedString UserEvents_QLeft_LeftStr; // UserEvents::QLeft::LeftStr (src: PDB 1.10.155)
void atexit_UserEvents_QLeft_LeftStr();               // UserEvents::QLeft::LeftStr dynamic atexit destructor (src: PDB 1.10.155)

extern unsigned int UserEvents_QRight_local_static_guard;  // UserEvents::QRight::RightStr guard bit
extern BSFixedString UserEvents_QRight_RightStr; // UserEvents::QRight::RightStr (src: PDB 1.10.155)
void atexit_UserEvents_QRight_RightStr();               // UserEvents::QRight::RightStr dynamic atexit destructor (src: PDB 1.10.155)

namespace UserEvents
{
    // src: PC_PDB_2019 0x140b45390, 0x140b453f0, 0x140b455d0, 0x140b45210, 0x140b45450, 0x140b45330
    const BSFixedString& QKeyLeft();
    const BSFixedString& QKeyRight();
    const BSFixedString& QUp();
    const BSFixedString& QDown();
    const BSFixedString& QKeyUp();
    const BSFixedString& QKeyDown();

    // src: PDB 1.10.155 (QLeft, LeftStr, QRight, RightStr; function-local statics written out because human statics lack map names)
    inline const BSFixedString& QLeft()
    {
        if ((UserEvents_QLeft_local_static_guard & 1) == 0)
        {
            UserEvents_QLeft_local_static_guard |= 1;
            new (&UserEvents_QLeft_LeftStr) BSFixedString("Left");
            atexit(atexit_UserEvents_QLeft_LeftStr);
        }
        return UserEvents_QLeft_LeftStr;
    }

    // src: PDB 1.10.155 (QRight, RightStr)
    inline const BSFixedString& QRight()
    {
        if ((UserEvents_QRight_local_static_guard & 1) == 0)
        {
            UserEvents_QRight_local_static_guard |= 1;
            new (&UserEvents_QRight_RightStr) BSFixedString("Right");
            atexit(atexit_UserEvents_QRight_RightStr);
        }
        return UserEvents_QRight_RightStr;
    }
}

extern uint64_t appTimer_uiLastTime;

// src: PDB 1.10.155 (class, enum HANDLED_RESULT, member eHandled, SetHandled_Stop)
class InputEvent
{
public:
    enum HANDLED_RESULT
    {
        HR_UNHANDLED = 0,
        HR_HANDLED_CONTINUE = 1,
        HR_HANDLED_STOP = 2
    };

    virtual ~InputEvent();

    void SetHandled_Stop() const { eHandled = HR_HANDLED_STOP; }

    uint8_t unknown008[0x1C];
    mutable HANDLED_RESULT eHandled;  // 24
};

// src: PDB 1.10.155 (class, base, member strUserEvent)
class IDEvent : public InputEvent
{
public:
    BSFixedString strUserEvent;  // 28
    uint8_t unknown030[0x8];
};

// src: PDB 1.10.155 (class, base, members fValue, fHeldDownSecs)
class ButtonEvent : public IDEvent
{
public:
    float fValue;         // 38
    float fHeldDownSecs;  // 3C
};


// src: PC_PDB_2019 0x140b3c000 (HandleEvent); src: PDB 1.10.155 (struct, base, members)
struct LooksInputRepeatHandler : public BSInputEventUser
{
    virtual void HandleEvent(const ButtonEvent* apEvent);

    float RepeatTimerA[3];               // 10
    const float fLongRepeatRate;         // 1C
    const float fShortRepeatRate;        // 20
    const BSFixedString* pLastEventA[3]; // 28
    bool ProcessInputEventA[3];          // 40
    bool SculptMode;                     // 43
    bool FeatureMode;                    // 44
    bool BumpersRepeat;                  // 45
};

void LooksInputRepeatHandler::HandleEvent(const ButtonEvent* apEvent)
{
    float fNow = (float)appTimer_uiLastTime * 0.001f;

    int iIndex = 0;
    // interned strings: equal entries are the same pointer (the PDB's BSFixedString has no operator==)
    const BSFixedString& rEvent = apEvent->strUserEvent; // Q14: the event's user-event string, kept for the bytes (the PDB lists no such local; read at each use instead, the target DIFFERs)
    if (rEvent.pData == UserEvents::QLeft().pData || rEvent.pData == UserEvents::QRight().pData
        || rEvent.pData == UserEvents::QKeyLeft().pData || rEvent.pData == UserEvents::QKeyRight().pData)
    {
        iIndex = 1;
    }
    else if (rEvent.pData == UserEvents::QUp().pData || rEvent.pData == UserEvents::QDown().pData
        || rEvent.pData == UserEvents::QKeyUp().pData || rEvent.pData == UserEvents::QKeyDown().pData)
    {
        iIndex = 2;
    }

    if (apEvent->fValue != 0.0f && apEvent->fHeldDownSecs == 0.0f
        && pLastEventA[iIndex]->pData != apEvent->strUserEvent.pData)
    {
        pLastEventA[iIndex] = &apEvent->strUserEvent;
        RepeatTimerA[iIndex] = fNow + fLongRepeatRate;
        return;
    }

    if (apEvent->fValue != 0.0f && apEvent->fHeldDownSecs >= 0.0f && fNow > RepeatTimerA[iIndex])
    {
        RepeatTimerA[iIndex] = fNow + fShortRepeatRate;
        ProcessInputEventA[iIndex] = true;
        apEvent->SetHandled_Stop();
    }
    else if (apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f)
    {
        pLastEventA[iIndex] = &BSFixedString::QEmptyString();
        return;
    }

    apEvent->SetHandled_Stop();
}
}   // namespace ns_LooksInputRepeatHandler_HandleEvent

// @f4 0x140b3e300  game/interface/menus/LooksMenu.cpp:1127
namespace ns_LooksMenu_HandleEvent_ButtonEvent {
// src: PC_PDB_2019 0x140b3e300 (function name, the parameter apEvent and the locals arg, tempEvent, mode and args)
// src: PDB 1.10.155 (class, struct, union, enumeration, enumerator, member, method and parameter names, the layouts
// of the stand-in types and the names of the globals; untouched ranges are gaps named by their offset)

namespace BSStringPool { class Entry; }

// The engine's global deallocation, through its memory manager
// src: PC_PDB_2019 0x140003110 (the parameter apPtr)
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (class, members, the constructors, the destructor and the assignment)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (function, its function-local static empty)
// The shared empty fixed string, inlined here from its helper: a function-local static the checker binds by its
// guard, object and destructor names where the map names them.
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

namespace Scaleform
{
// src: PDB 1.10.155 (class template; its new and delete operators are left out)
template <int Tag>
class NewOverrideBase
{
};

namespace GFx
{
class MovieImpl;

// src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
class Value
{
protected:
    enum ValueTypeControl
    {
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    // src: PDB 1.10.155 (class, base, the virtual destructor, ObjectRelease, GetMember, SetMember, Invoke and the owning movie)
    class ObjectInterface : public NewOverrideBase<327>
    {
        friend class MovieImpl;

    public:
        virtual ~ObjectInterface() {}
        void ObjectRelease(Value* apValue, void* apData);
        bool GetMember(void* apData, const char* apName, Value* apMember, bool abDisplayObject) const;
        bool SetMember(void* apData, const char* apName, const Value& arValue, bool abDisplayObject);
        bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiArgs,
                    bool abDisplayObject);

    protected:
        MovieImpl* pMovieRoot;
    };

public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_Boolean = 0x02,
        VT_Number = 0x05,
        VT_DisplayObject = 0x0a
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool abValue) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = abValue; }
    Value(double adNumber) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = adNumber; }

    ~Value()
    {
        if (IsManagedValue()) ReleaseManagedValue();
        Type = VT_Undefined;
    }

    __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

    __forceinline unsigned long GetUInt() const { return mValue.UIValue; }
    __forceinline void SetNumber(double adNumber)
    {
        ChangeType(VT_Number);
        mValue.NValue = adNumber;
    }

    __forceinline bool GetMember(const char* apName, Value* apMember) const
    {
        return pObjectInterface->GetMember(mValue.pData, apName, apMember, IsDisplayObject());
    }
    __forceinline bool SetMember(const char* apName, const Value& arValue)
    {
        return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
    }
    __forceinline bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgs)
    {
        return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgs, IsDisplayObject());
    }
    __forceinline bool Invoke(const char* apName, Value* apResult = 0) { return Invoke(apName, apResult, 0, 0); }

protected:
    union ValueUnion
    {
        unsigned long UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;

    __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    __forceinline void ChangeType(ValueType aeType)
    {
        if (IsManagedValue()) ReleaseManagedValue();
        Type = aeType;
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
};
}
}

// src: PDB 1.10.155 (enumeration INPUT_DEVICE and its enumerators)
enum INPUT_DEVICE
{
    ID_NONE = -1,
    ID_KEYBOARD = 0,
    ID_MOUSE = 1,
    ID_GAMEPAD = 2,
    ID_KINECT = 3,
    ID_VIRTUAL_KEYBOARD = 4
};

// src: PDB 1.10.155 (enumeration INPUT_EVENT_TYPE and its enumerators)
enum INPUT_EVENT_TYPE
{
    IET_BUTTON = 0,
    IET_MOUSE_MOVE = 1,
    IET_CURSOR_MOVE = 2,
    IET_CHAR = 3,
    IET_THUMBSTICK = 4,
    IET_DEVICE_CONNECT = 5,
    IET_KINECT = 6,
    IET_NONE = 7
};

// src: PDB 1.10.155 (class, the virtual destructor, HasIDCode, QUserEvent, SetHandled_Stop, the constructor and members)
class InputEvent
{
public:
    enum HANDLED_RESULT
    {
        HR_UNHANDLED = 0,
        HR_HANDLED_CONTINUE = 1,
        HR_HANDLED_STOP = 2
    };

    InputEvent() : eDevice(ID_NONE), _DeviceID(0), eEventType(IET_NONE), pNext(0), uiTimeCode(-1), eHandled(HR_UNHANDLED) {}

    virtual ~InputEvent() {}
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    void SetHandled_Stop() const { eHandled = HR_HANDLED_STOP; }

    INPUT_DEVICE eDevice;          // 08
    int _DeviceID;                 // 0c
    INPUT_EVENT_TYPE eEventType;   // 10
    unsigned char unknown014[4];
    InputEvent* pNext;             // 18
    unsigned int uiTimeCode;       // 20
    mutable HANDLED_RESULT eHandled;   // 24
};

// src: PDB 1.10.155 (class, base, QUserEvent, the constructor and members)
class IDEvent : public InputEvent
{
public:
    IDEvent() : strUserEvent(BSShaderDataEmptyPath()), iIDCode(-1), bDisabled(false) {}

    virtual const BSFixedString& QUserEvent() const;

    BSFixedString strUserEvent;   // 28
    int iIDCode;                  // 30
    bool bDisabled;               // 34
    unsigned char unknown035[0x3];
};

// src: PC_PDB_2019 0x141b2d050 (Init); src: PDB 1.10.155 (class, base, the constructor and members)
class ButtonEvent : public IDEvent
{
public:
    ButtonEvent() : fValue(0), fHeldDownSecs(0) { eEventType = IET_BUTTON; }

    void Init(INPUT_DEVICE aeDevice, int aiDeviceID, int aiIDCode, float afValue, float afHeldTime);

    float fValue;          // 38
    float fHeldDownSecs;   // 3c
};

namespace UserEvents
{
    // The dynamic atexit destructor of QLShoulder's function-local static (src: PDB 1.10.155): the shared map has
    // no name at this address.
    void atexit_UserEvents_QLShoulder_LShoulderStr();

    // src: PDB 1.10.155 (function, its function-local static LShoulderStr). The static, its guard and its atexit
    // destructor have no shared-map names, so the human form cannot bind and the static is written out here, inside
    // the helper that owns it: the guard test, the placement construction and the atexit registration.
    inline const BSFixedString& QLShoulder()
    {
        extern int UserEvents_QLShoulder_local_static_guard;              // the static's guard (src: PDB 1.10.155)
        extern BSFixedString UserEvents_QLShoulder_LShoulderStr;    // LShoulderStr (src: PDB 1.10.155)
        if ((UserEvents_QLShoulder_local_static_guard & 1) == 0)
        {
            UserEvents_QLShoulder_local_static_guard |= 1;
            new (&UserEvents_QLShoulder_LShoulderStr) BSFixedString("LShoulder");
            atexit(atexit_UserEvents_QLShoulder_LShoulderStr);
        }
        return UserEvents_QLShoulder_LShoulderStr;
    }

    // src: PC_PDB_2019 0x140b03f50
    const BSFixedString& QRShoulder();
    // src: PC_PDB_2019 0x140b45390
    const BSFixedString& QKeyLeft();
    // src: PC_PDB_2019 0x140b453f0
    const BSFixedString& QKeyRight();
}


// src: PDB 1.10.155 (class, the virtual destructor, ShouldHandleEvent and the event handlers, member)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent*);
    virtual void HandleEvent(const ButtonEvent*);
    virtual void HandleEvent(const CharacterEvent*);
    virtual void HandleEvent(const MouseMoveEvent*);
    virtual void HandleEvent(const CursorMoveEvent*);
    virtual void HandleEvent(const ThumbstickEvent*);
    virtual void HandleEvent(const DeviceConnectEvent*);
    virtual void HandleEvent(const KinectEvent*);

protected:
    bool InputEventHandlingEnabled;
};


// src: PDB 1.10.155 (class, bases, virtual slots 1 and 8, member MenuObj)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual ~IMenu();
    virtual bool ShouldHandleEvent(const InputEvent*);
    virtual void HandleEvent(const ButtonEvent*);

protected:
    Scaleform::GFx::Value MenuObj;   // 20
    unsigned char unknown040[0x30];
};

// src: PDB 1.10.155 (class, base, the virtual destructor)
class GameMenuBase : public IMenu
{
protected:
    virtual ~GameMenuBase();

    unsigned char unknown070[0x60];
};

// src: PDB 1.10.155 (struct, base, the virtual functions, members; the size, 0x48)
struct LooksInputRepeatHandler : public BSInputEventUser
{
    virtual bool ShouldHandleEvent(const InputEvent*);
    virtual void HandleEvent(const ButtonEvent*);
    virtual void HandleEvent(const CharacterEvent*);
    virtual void HandleEvent(const MouseMoveEvent*);
    virtual void HandleEvent(const CursorMoveEvent*);
    virtual void HandleEvent(const ThumbstickEvent*);
    virtual void HandleEvent(const DeviceConnectEvent*);
    virtual void HandleEvent(const KinectEvent*);

    float RepeatTimerA[3];              // 10
    float fLongRepeatRate;              // 1c
    float fShortRepeatRate;             // 20
    unsigned char unknown024[4];
    const BSFixedString* pLastEventA[3];   // 28
    bool ProcessInputEventA[3];         // 40
    bool SculptMode;                    // 43
    bool FeatureMode;                   // 44
    bool BumpersRepeat;                 // 45
    unsigned char unknown046[0x2];
};

// src: PC_PDB_2019 0x140b3e300; src: PDB 1.10.155 (class, the first base, the virtual destructor, members)
class LooksMenu : public GameMenuBase
{
public:
    virtual ~LooksMenu();

    virtual void HandleEvent(const ButtonEvent* apEvent);

private:
    unsigned char unknown0D0[0x20];
    LooksInputRepeatHandler InputRepeatHandler;   // e0
    unsigned char unknown128[0xd0];
    unsigned char MotionBlurActive;
    bool LeftMouseDrag;
    bool RightMouseDrag;
    unsigned char unknown1FB[5];
};

// src: PC_PDB_2019 0x140b3e300
void LooksMenu::HandleEvent(const ButtonEvent* apEvent)
{
    if (IMenu::ShouldHandleEvent(apEvent))
        IMenu::HandleEvent(apEvent);

    if (InputRepeatHandler.ShouldHandleEvent(apEvent))
    {
        InputRepeatHandler.HandleEvent(apEvent);

        if (apEvent->QUserEvent() == UserEvents::QLShoulder() || apEvent->QUserEvent() == UserEvents::QRShoulder() ||
            apEvent->QUserEvent() == UserEvents::QKeyLeft() || apEvent->QUserEvent() == UserEvents::QKeyRight())
        {
            Scaleform::GFx::Value arg;
            arg.SetNumber(apEvent->fHeldDownSecs);
            MenuObj.SetMember("BumperDurationHeld", Scaleform::GFx::Value(apEvent->fHeldDownSecs));

            if (apEvent->fValue != 0.0f && apEvent->fHeldDownSecs == 0.0f)
            {
                MenuObj.SetMember("BumperJustPressed", Scaleform::GFx::Value(true));
            }
        }

        if (apEvent->eHandled == InputEvent::HR_HANDLED_STOP)
        {
            for (unsigned int uiIndex = 0; uiIndex < 3; ++uiIndex)
            {
                if (InputRepeatHandler.ProcessInputEventA[uiIndex])
                {
                    ButtonEvent tempEvent;
                    tempEvent.Init(ID_GAMEPAD, 0, 0, 0.0f, 0.0f);
                    tempEvent.strUserEvent = *InputRepeatHandler.pLastEventA[uiIndex];
                    IMenu::HandleEvent(&tempEvent);
                    InputRepeatHandler.ProcessInputEventA[uiIndex] = false;
                }
            }
        }
    }

    if (apEvent->eDevice == ID_MOUSE && apEvent->eEventType == IET_BUTTON)
    {
        if (apEvent->iIDCode == 0)
        {
            LeftMouseDrag = apEvent->fValue > 0.0f;

            Scaleform::GFx::Value mode;
            MenuObj.GetMember("menuMode", &mode);
            if (mode.GetUInt() == 1)
                MenuObj.Invoke("SculptMode");
        }
        else if (apEvent->iIDCode == 1)
        {
            RightMouseDrag = apEvent->fValue > 0.0f;
        }
        else if (apEvent->iIDCode == 2048 || apEvent->iIDCode == 2304)
        {
            Scaleform::GFx::Value mode;
            MenuObj.GetMember("menuMode", &mode);
            if (mode.GetUInt() == 3)
            {
                Scaleform::GFx::Value args;
                args.SetNumber(apEvent->fValue);
                MenuObj.Invoke("SculptModeMouseWheel", 0, &args, 1);
            }
        }
    }
}
}   // namespace ns_LooksMenu_HandleEvent_ButtonEvent

// @f4 0x140b3e7f0  game/interface/menus/LooksMenu.cpp:1203
namespace ns_LooksMenu_HandleEvent_MouseMoveEvent {
// src: PC_PDB_2019 0x140b3e7f0 (function name, the parameter apEvent and the locals mousePosition, mouseMove, mode,
// shouldMoveCursor, sculpting and args)
// src: PDB 1.10.155 (class, struct, union, enumeration, enumerator, member, method and parameter names, the layouts of
// the stand-in types and the names of the globals; untouched ranges are gaps named by their offset)

namespace Scaleform
{
// src: PDB 1.10.155 (class template; its new and delete operators are left out)
template <int Tag>
class NewOverrideBase
{
};

namespace GFx
{
class MovieImpl;

// src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
class Value
{
protected:
    enum ValueTypeControl
    {
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    // src: PDB 1.10.155 (class, base, the virtual destructor, ObjectRelease, GetMember, Invoke and the owning movie)
    class ObjectInterface : public NewOverrideBase<327>
    {
        friend class MovieImpl;

    public:
        virtual ~ObjectInterface() {}
        void ObjectRelease(Value* apValue, void* apData);
        bool GetMember(void* apData, const char* apName, Value* apMember, bool abDisplayObject) const;
        bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiArgs,
                    bool abDisplayObject);

    protected:
        MovieImpl* pMovieRoot;
    };

public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_Number = 0x05,
        VT_DisplayObject = 0x0a
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}

    ~Value()
    {
        if (IsManagedValue()) ReleaseManagedValue();
        Type = VT_Undefined;
    }

    __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

    __forceinline bool GetBool() const { return mValue.BValue; }
    __forceinline unsigned long GetUInt() const { return mValue.UIValue; }
    __forceinline void SetNumber(double adNumber)
    {
        ChangeType(VT_Number);
        mValue.NValue = adNumber;
    }

    __forceinline bool GetMember(const char* apName, Value* apMember) const
    {
        return pObjectInterface->GetMember(mValue.pData, apName, apMember, IsDisplayObject());
    }
    __forceinline bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgs)
    {
        return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgs, IsDisplayObject());
    }
    __forceinline bool Invoke(const char* apName, Value* apResult = 0) { return Invoke(apName, apResult, 0, 0); }

protected:
    union ValueUnion
    {
        unsigned long UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;

    __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    __forceinline void ChangeType(ValueType aeType)
    {
        if (IsManagedValue()) ReleaseManagedValue();
        Type = aeType;
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
};
}
}

// src: PDB 1.10.155 (class, members, the constructor from two coordinates, the difference and the subtraction in place)
class NiPoint2
{
public:
    NiPoint2(float afX, float afY) : x(afX), y(afY) {}

    NiPoint2 operator-(const NiPoint2& arPoint) const
    {
        NiPoint2 difference = *this;
        difference -= arPoint;
        return difference;
    }

    NiPoint2& operator-=(const NiPoint2& arPoint)
    {
        x -= arPoint.x;
        y -= arPoint.y;
        return *this;
    }

    float x;
    float y;
};

// src: PDB 1.10.155 (function template BSClamp and its parameters aVal, aMin and aMax): the value is held between the
// bounds, the upper bound tested first
template <class TNumber>
inline void BSClamp(TNumber& aVal, TNumber aMin, TNumber aMax)
{
    if (aVal > aMax)
        aVal = aMax;
    else if (aVal < aMin)
        aVal = aMin;
}

// src: PDB 1.10.155 (class, the virtual destructor, the nested enumeration HANDLED_RESULT and its enumerators,
// SetHandled_Stop, member eHandled): SetHandled_Stop is a const member, so the state it writes is mutable
class InputEvent
{
public:
    enum HANDLED_RESULT
    {
        HR_UNHANDLED = 0,
        HR_HANDLED_CONTINUE = 1,
        HR_HANDLED_STOP = 2
    };

    virtual ~InputEvent();

    void SetHandled_Stop() const { eHandled = HR_HANDLED_STOP; }

protected:
    unsigned char unknown008[0x1c];
    mutable HANDLED_RESULT eHandled;   // 24
};

// src: PDB 1.10.155 (class, base)
class IDEvent : public InputEvent
{
    unsigned char unknown028[0x10];
};

// src: PDB 1.10.155 (class, base)
class MouseMoveEvent : public IDEvent
{
    unsigned char unknown038[0x8];
};

// src: PDB 1.10.155 (class, the input processing, member)
class BSInputEventReceiver
{
protected:
    virtual void PerformInputProcessing(const InputEvent*) = 0;

    unsigned int uiCurrInputTimeCount;
};

class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class CharacterEvent;
class ButtonEvent;

// src: PDB 1.10.155 (class, the virtual destructor, ShouldHandleEvent and the event handlers, member)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent*);
    virtual void HandleEvent(const KinectEvent*);
    virtual void HandleEvent(const DeviceConnectEvent*);
    virtual void HandleEvent(const ThumbstickEvent*);
    virtual void HandleEvent(const CursorMoveEvent*);
    virtual void HandleEvent(const MouseMoveEvent*);
    virtual void HandleEvent(const CharacterEvent*);
    virtual void HandleEvent(const ButtonEvent*);

protected:
    bool InputEventHandlingEnabled;
};


class MenuCursor;

// The function-local static the shared map does not name (src: PDB 1.10.155 for its name)
extern MenuCursor* BSTSingletonSDMBase_pinstanceS_MenuCursor;   // QInstancePtr's pinstanceS, MenuCursor's singleton


// src: PDB 1.10.155 (struct template BSTSDMTraits: the singleton's type and its storage operations; both typedef names
// are ours)
template <class T, class TOperations>
struct BSTSDMTraits
{
    typedef T ObjectType;
    typedef TOperations OperationsType;
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase: its traits base, its private storage-operations base,
// QInstance and QInstancePtr). QInstancePtr's function-local static pinstanceS has no map name: the one instance this
// text uses (MenuCursor's) is read through its address (the human form's failed test is kept).
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::OperationsType
{
    typedef typename TTraits::ObjectType ObjectType;

    static ObjectType& QInstance() { return *QInstancePtr(); }

private:
    static ObjectType*& QInstancePtr() { return BSTSingletonSDMBase_pinstanceS_MenuCursor; }
};

// src: PDB 1.10.155 (struct template BSTSingletonSDM: the singleton base)
template <class T, template <class> class TOperations>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, TOperations<T> > >
{
};

// src: PDB 1.10.155 (class, bases, the virtual destructor, QCursorX, QCursorY, members)
class MenuCursor : public BSTSingletonSDM<MenuCursor, BSTSingletonSDMOpStaticBuffer>, public BSInputEventSingleUser
{
public:
    virtual ~MenuCursor();

    int QCursorX() const { return iCursorPosX; }
    int QCursorY() const { return iCursorPosY; }

protected:
    int iCursorPosX;   // 24
    int iCursorPosY;   // 28
    unsigned char unknown02C[0x2c];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();

    unsigned char unknown008[0x8];
};

// src: PDB 1.10.155 (class, bases, the virtual destructor, member MenuObj)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual ~IMenu();

protected:
    Scaleform::GFx::Value MenuObj;   // 20
    unsigned char unknown040[0x30];
};

// src: PDB 1.10.155 (class, base, the virtual destructor)
class GameMenuBase : public IMenu
{
protected:
    virtual ~GameMenuBase();

    unsigned char unknown070[0x70];
};

// src: PC_PDB_2019 0x140b42800, 0x140b42910, 0x140b422c0 (MoveAroundBody, MoveSculptCursor, UpdateLookTarget); src: PDB
// 1.10.155 (class, the first base, the virtual destructor, members)
class LooksMenu : public GameMenuBase
{
public:
    virtual ~LooksMenu();

    virtual void HandleEvent(const MouseMoveEvent* apEvent);

protected:
    void UpdateLookTarget();
    void MoveAroundBody(float);
    void MoveSculptCursor(float, float);

private:
    unsigned char unknown0E0[0x129];
    bool LeftMouseDrag;            // 209
    bool RightMouseDrag;           // 20a
    NiPoint2 OldMousePosition;     // 20c
};

// Settings the shared map names; the shared header's Setting has no Float(), so their values are read from the union
extern SettingT<INISettingCollection> fLooksMenuBodyMouseScale;
extern SettingT<INISettingCollection> fLooksMenuHeadMouseYawScale;
extern SettingT<INISettingCollection> fLooksMenuHeadMousePitchScale;
extern SettingT<INISettingCollection> fLooksMenuHeadMouseSculptScale;
extern SettingT<INISettingCollection> fLooksMenuHeadTrackYawMin;
extern SettingT<INISettingCollection> fLooksMenuHeadTrackYawMax;
extern SettingT<INISettingCollection> fLooksMenuHeadTrackPitchMin;
extern SettingT<INISettingCollection> fLooksMenuHeadTrackPitchMax;

// Globals the shared map does not name (src: PDB 1.10.155 for their names)
extern float LooksMenuUtils_HeadTrackYaw;   // LooksMenuUtils::HeadTrackYaw
extern float LooksMenuUtils_HeadTrackPitch;   // LooksMenuUtils::HeadTrackPitch

// src: PC_PDB_2019 0x140b3e7f0
void LooksMenu::HandleEvent(const MouseMoveEvent* apEvent)
{
    NiPoint2 mousePosition(static_cast<float>(MenuCursor::QInstance().QCursorX()),
                           static_cast<float>(MenuCursor::QInstance().QCursorY()));

    if (RightMouseDrag)
    {
        NiPoint2 mouseMove = mousePosition - OldMousePosition;

        Scaleform::GFx::Value mode;
        MenuObj.GetMember("menuMode", &mode);
        if (mode.GetUInt() == 2)
        {
            apEvent->SetHandled_Stop();

            // the body mode: a drag turns the character
            MoveAroundBody(-mouseMove.x * fLooksMenuBodyMouseScale.uValue.f);
        }
        else
        {
            apEvent->SetHandled_Stop();

            // otherwise a drag turns the head: MoveHead's body, which the game inlines here, with its two
            // arguments named
            const float deltaYaw = mouseMove.x * fLooksMenuHeadMouseYawScale.uValue.f;
            const float deltaPitch = -mouseMove.y * fLooksMenuHeadMousePitchScale.uValue.f;
            LooksMenuUtils_HeadTrackYaw -= deltaYaw;
            LooksMenuUtils_HeadTrackPitch += deltaPitch;

            BSClamp(LooksMenuUtils_HeadTrackYaw, fLooksMenuHeadTrackYawMin.uValue.f, fLooksMenuHeadTrackYawMax.uValue.f);
            BSClamp(LooksMenuUtils_HeadTrackPitch, fLooksMenuHeadTrackPitchMin.uValue.f, fLooksMenuHeadTrackPitchMax.uValue.f);

            UpdateLookTarget();
        }
    }
    else
    {
        Scaleform::GFx::Value shouldMoveCursor;
        MenuObj.Invoke("ShouldMoveCursor", &shouldMoveCursor);
        if (shouldMoveCursor.GetBool())
        {
            MoveSculptCursor(mousePosition.x, mousePosition.y);
        }
        else
        {
            Scaleform::GFx::Value sculpting;
            MenuObj.GetMember("sculpting", &sculpting);
            if (LeftMouseDrag && sculpting.GetBool())
            {
                NiPoint2 mouseMove = mousePosition - OldMousePosition;

                Scaleform::GFx::Value args[2];
                args[0].SetNumber(mouseMove.x * fLooksMenuHeadMouseSculptScale.uValue.f);
                args[1].SetNumber(mouseMove.y * fLooksMenuHeadMouseSculptScale.uValue.f);
                MenuObj.Invoke("SculptModeLStickMouse", 0, args, 2);
            }
        }
    }

    OldMousePosition = mousePosition;
}
}   // namespace ns_LooksMenu_HandleEvent_MouseMoveEvent
