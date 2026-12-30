// Functions of bsdevices/BSInputDeviceManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include "Setting.h"
#include "BSTSingletonSDM.h"

// @f4 0x141b2c360  bsdevices/BSInputEvent.h:260
namespace ns_BSInputEventQueue_ctor {
// src: PC_PDB_2019 0x141b2c360 (function name)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts; the singleton template and its accessor)

// src: PDB 1.10.155 (member)
struct BSStringPool
{
    struct Entry;
};

// src: PDB 1.10.155 (member, the constructors, the destructor, QEmptyString with its local empty)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char*);
    BSFixedString(const BSFixedString&);
    ~BSFixedString();

    // the one empty string every caller shares
    static const BSFixedString& QEmptyString();

    BSStringPool::Entry* pData;
};

extern unsigned int BSFixedString_QEmptyString_local_static_guard;   // QEmptyString's guard bit
extern BSFixedString BSFixedString_QEmptyString_empty;  // QEmptyString's empty (src: PDB 1.10.155)
void atexit_BSFixedString_QEmptyString_empty();                // empty's destructor, run at exit

// The function-local static of BSFixedString::QEmptyString, which the game inlines here, written out as the compiler
// generates it (guard bit, construction, registration), because the checker binds only placeholders.
inline const BSFixedString& BSFixedString::QEmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

// src: PDB 1.10.155 (members, the constructor); uiLock is volatile as the PDB declares it
class BSReadWriteLock
{
public:
    BSReadWriteLock();

    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};

class BSInputEventQueue;

// pinstanceS (src: PDB 1.10.155), QInstancePtr's local: the queue singleton; the shared map does not name it
extern BSInputEventQueue* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;



template <class Traits>
struct BSTSingletonSDMBase;

template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : public BSTSDMTraits<T, Op>, private Op
{
    BSTSingletonSDMBase() { QInstancePtr() = static_cast<T*>(this); }

    // The function-local static of QInstancePtr, which the game inlines here, read through its placeholder because the
    // checker binds only placeholders; it is zero-initialized, so there is no guard or registration to write.
    static T*& QInstancePtr() { return BSTSingletonSDMBase_pinstanceS_BSInputEventQueue; }
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > >
{
};

// src: PDB 1.10.155 (enumerators)
enum INPUT_DEVICE
{
    ID_NONE = -1,
    ID_KEYBOARD = 0,
    ID_MOUSE = 1,
    ID_GAMEPAD = 2,
    ID_KINECT = 3,
    ID_VIRTUAL_KEYBOARD = 4
};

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

enum DIRECTION_VAL
{
    DV_NONE = 0,
    DV_UP = 1,
    DV_RIGHT = 2,
    DV_DOWN = 3,
    DV_LEFT = 4
};

// src: PDB 1.10.155 (the event classes: members, virtual slots 0-2, the default constructors); the constructors'
// bodies are written from the game's kept copies (0x140b44060, 0x140b43fd0, 0x140b43f50, 0x141b2c820, 0x141b2c850,
// 0x141b2c890, 0x141b2c8d0, 0x141b2c910, 0x141b2c950); private stand-ins until include/ has them
class InputEvent
{
public:
    enum HANDLED_RESULT
    {
        HR_UNHANDLED = 0,
        HR_HANDLED_CONTINUE = 1,
        HR_HANDLED_STOP = 2
    };

    InputEvent() :
        eDevice(ID_NONE), _DeviceID(0), eEventType(IET_NONE), pNext(0), uiTimeCode(0xFFFFFFFF), eHandled(HR_UNHANDLED)
    {
    }
    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    INPUT_DEVICE eDevice;
    int _DeviceID;
    INPUT_EVENT_TYPE eEventType;
    InputEvent* pNext;
    unsigned int uiTimeCode;
    HANDLED_RESULT eHandled;
};

class IDEvent : public InputEvent
{
public:
    IDEvent() : strUserEvent(BSFixedString::QEmptyString()), iIDCode(-1), bDisabled(false) {}
    virtual ~IDEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    BSFixedString strUserEvent;
    int iIDCode;
    bool bDisabled;
};

class ButtonEvent : public IDEvent
{
public:
    ButtonEvent() : fValue(0.0f), fHeldDownSecs(0.0f) { eEventType = IET_BUTTON; }
    virtual ~ButtonEvent();

    float fValue;
    float fHeldDownSecs;
};

class CharacterEvent : public InputEvent
{
public:
    CharacterEvent() : uiChar(0) { eEventType = IET_CHAR; }
    virtual ~CharacterEvent();

    unsigned int uiChar;
};

class MouseMoveEvent : public IDEvent
{
public:
    MouseMoveEvent() : iMouseInputX(0), iMouseInputY(0)
    {
        eDevice = ID_MOUSE;
        eEventType = IET_MOUSE_MOVE;
        iIDCode = 0xA00;
    }
    virtual ~MouseMoveEvent();

    int iMouseInputX;
    int iMouseInputY;
};

class CursorMoveEvent : public IDEvent
{
public:
    CursorMoveEvent() : iCursorPosX(0), iCursorPosY(0)
    {
        eDevice = ID_MOUSE;
        eEventType = IET_CURSOR_MOVE;
        iIDCode = 0xA00;
    }
    virtual ~CursorMoveEvent();

    int iCursorPosX;
    int iCursorPosY;
};

class ThumbstickEvent : public IDEvent
{
public:
    ThumbstickEvent() : fXValue(0.0f), fYValue(0.0f), ePrevDir(DV_NONE), eCurrDir(DV_NONE)
    {
        eDevice = ID_GAMEPAD;
        eEventType = IET_THUMBSTICK;
    }
    virtual ~ThumbstickEvent();

    float fXValue;
    float fYValue;
    DIRECTION_VAL ePrevDir;
    DIRECTION_VAL eCurrDir;
};

class DeviceConnectEvent : public InputEvent
{
public:
    DeviceConnectEvent() : bConnected(true) { eEventType = IET_DEVICE_CONNECT; }
    virtual ~DeviceConnectEvent();

    bool bConnected;
};

class KinectEvent : public IDEvent
{
public:
    KinectEvent()
    {
        eDevice = ID_KINECT;
        eEventType = IET_KINECT;
    }
    virtual ~KinectEvent();

    BSFixedString strHeard;
};

// src: PDB 1.10.155 (members, the constructor); a private stand-in until include/ has it
class BSInputEventQueue : public BSTSingletonSDM<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer>
{
public:
    BSInputEventQueue();

    ButtonEvent ButtonEventsA[30];
    CharacterEvent CharEventsA[15];
    MouseMoveEvent MouseEventsA[3];
    CursorMoveEvent CursorEventsA[3];
    ThumbstickEvent ThumbstickEventsA[6];
    DeviceConnectEvent ConnectEventsA[3];
    KinectEvent KinectEventsA[3];
    BSReadWriteLock InputLock;
    InputEvent* pQueueHead;
    InputEvent* pQueueTail;
    unsigned int uiEventTimeCounter;
};

// Registers the queue as the singleton and builds its caches of reusable events and its empty event queue.
BSInputEventQueue::BSInputEventQueue() : pQueueHead(0), pQueueTail(0), uiEventTimeCounter(0)
{
}
}   // namespace ns_BSInputEventQueue_ctor

// @f4 0x142aed2e0  bsdevices/BSInputDeviceManager.cpp:23
namespace ns_init_bGamepadEnable_G {
// src: PC_PDB_2019 0x142aed2e0: bGamepadEnable_G. One definition, two functions: its dynamic initializer 0x142aed2e0 and its atexit
// destructor 0x142bfd730.
SettingT<INIPrefSettingCollection> bGamepadEnable_G("bGamepadEnable:General", true);
}   // namespace ns_init_bGamepadEnable_G

// @f4 0x142aed340  bsdevices/BSInputDeviceManager.cpp:24
// src: PC_PDB_2019 0x142aed340: bUseDebugGamepad. One definition, two functions: its dynamic initializer 0x142aed340 and its atexit
// destructor 0x142bfd770.
SettingT<INISettingCollection> bUseDebugGamepad("bUseDebugGamepad:General", false);

// @f4 0x142aed3a0  bsdevices/BSInputDeviceManager.cpp:37
namespace ns_init_iGamepadLight_PipboyLightB {
// src: PC_PDB_2019 0x142aed3a0: iGamepadLight_PipboyLightB. One definition, two functions: its dynamic initializer 0x142aed3a0 and its atexit
// destructor 0x142bfd7b0.
SettingT<INISettingCollection> iGamepadLight_PipboyLightB("uiPipboyLightB:GamepadLight", 0u);
}   // namespace ns_init_iGamepadLight_PipboyLightB

// @f4 0x142aed400  bsdevices/BSInputDeviceManager.cpp:36
// src: PC_PDB_2019 0x142aed400: iGamepadLight_PipboyLightG. One definition, two functions: its dynamic initializer 0x142aed400 and its atexit
// destructor 0x142bfd7f0.
SettingT<INISettingCollection> iGamepadLight_PipboyLightG("uiPipboyLightG:GamepadLight", 255u);

// @f4 0x142aed460  bsdevices/BSInputDeviceManager.cpp:35
namespace ns_init_iGamepadLight_PipboyLightR {
// src: PC_PDB_2019 0x142aed460: iGamepadLight_PipboyLightR. One definition, two functions: its dynamic initializer 0x142aed460 and its atexit
// destructor 0x142bfd830.
SettingT<INISettingCollection> iGamepadLight_PipboyLightR("uiPipboyLightR:GamepadLight", 0u);
}   // namespace ns_init_iGamepadLight_PipboyLightR

// @f4 0x142aed4c0  bsdevices/BSInputDeviceManager.cpp:33
// src: PC_PDB_2019 0x142aed4c0: iGamepadLight_PowerArmorB. One definition, two functions: its dynamic initializer 0x142aed4c0 and its atexit
// destructor 0x142bfd870.
SettingT<INISettingCollection> iGamepadLight_PowerArmorB("uiPowerArmorB:GamepadLight", 0u);

// @f4 0x142aed520  bsdevices/BSInputDeviceManager.cpp:32
namespace ns_init_iGamepadLight_PowerArmorG {
// src: PC_PDB_2019 0x142aed520: iGamepadLight_PowerArmorG. One definition, two functions: its dynamic initializer 0x142aed520 and its atexit
// destructor 0x142bfd8b0.
SettingT<INISettingCollection> iGamepadLight_PowerArmorG("uiPowerArmorG:GamepadLight", 173u);
}   // namespace ns_init_iGamepadLight_PowerArmorG

// @f4 0x142aed580  bsdevices/BSInputDeviceManager.cpp:28
// src: PC_PDB_2019 0x142aed580: iGamepadLight_PowerArmorLightB. One definition, two functions: its dynamic initializer 0x142aed580 and its atexit
// destructor 0x142bfd8f0.
SettingT<INISettingCollection> iGamepadLight_PowerArmorLightB("uiPowerArmorLightB:GamepadLight", 255u);

// @f4 0x142aed5e0  bsdevices/BSInputDeviceManager.cpp:27
namespace ns_init_iGamepadLight_PowerArmorLightG {
// src: PC_PDB_2019 0x142aed5e0: iGamepadLight_PowerArmorLightG. One definition, two functions: its dynamic initializer 0x142aed5e0 and its atexit
// destructor 0x142bfd930.
SettingT<INISettingCollection> iGamepadLight_PowerArmorLightG("uiPowerArmorLightG:GamepadLight", 255u);
}   // namespace ns_init_iGamepadLight_PowerArmorLightG

// @f4 0x142aed640  bsdevices/BSInputDeviceManager.cpp:26
// src: PC_PDB_2019 0x142aed640: iGamepadLight_PowerArmorLightR. One definition, two functions: its dynamic initializer 0x142aed640 and its atexit
// destructor 0x142bfd970.
SettingT<INISettingCollection> iGamepadLight_PowerArmorLightR("uiPowerArmorLightR:GamepadLight", 255u);

// @f4 0x142aed6a0  bsdevices/BSInputDeviceManager.cpp:31
namespace ns_init_iGamepadLight_PowerArmorR {
// src: PC_PDB_2019 0x142aed6a0: iGamepadLight_PowerArmorR. One definition, two functions: its dynamic initializer 0x142aed6a0 and its atexit
// destructor 0x142bfd9b0.
SettingT<INISettingCollection> iGamepadLight_PowerArmorR("uiPowerArmorR:GamepadLight", 255u);
}   // namespace ns_init_iGamepadLight_PowerArmorR

// @f4 0x142bfd730
// src: PC_PDB_2019 0x142aed2e0: bGamepadEnable_G. One definition, two functions: its dynamic initializer 0x142aed2e0 and its atexit
// destructor 0x142bfd730.
SettingT<INIPrefSettingCollection> bGamepadEnable_G("bGamepadEnable:General", true);

// @f4 0x142bfd770
namespace ns_atexit_bUseDebugGamepad {
// src: PC_PDB_2019 0x142aed340: bUseDebugGamepad. One definition, two functions: its dynamic initializer 0x142aed340 and its atexit
// destructor 0x142bfd770.
SettingT<INISettingCollection> bUseDebugGamepad("bUseDebugGamepad:General", false);
}   // namespace ns_atexit_bUseDebugGamepad

// @f4 0x142bfd7b0
// src: PC_PDB_2019 0x142aed3a0: iGamepadLight_PipboyLightB. One definition, two functions: its dynamic initializer 0x142aed3a0 and its atexit
// destructor 0x142bfd7b0.
SettingT<INISettingCollection> iGamepadLight_PipboyLightB("uiPipboyLightB:GamepadLight", 0u);

// @f4 0x142bfd7f0
namespace ns_atexit_iGamepadLight_PipboyLightG {
// src: PC_PDB_2019 0x142aed400: iGamepadLight_PipboyLightG. One definition, two functions: its dynamic initializer 0x142aed400 and its atexit
// destructor 0x142bfd7f0.
SettingT<INISettingCollection> iGamepadLight_PipboyLightG("uiPipboyLightG:GamepadLight", 255u);
}   // namespace ns_atexit_iGamepadLight_PipboyLightG

// @f4 0x142bfd830
// src: PC_PDB_2019 0x142aed460: iGamepadLight_PipboyLightR. One definition, two functions: its dynamic initializer 0x142aed460 and its atexit
// destructor 0x142bfd830.
SettingT<INISettingCollection> iGamepadLight_PipboyLightR("uiPipboyLightR:GamepadLight", 0u);

// @f4 0x142bfd870
namespace ns_atexit_iGamepadLight_PowerArmorB {
// src: PC_PDB_2019 0x142aed4c0: iGamepadLight_PowerArmorB. One definition, two functions: its dynamic initializer 0x142aed4c0 and its atexit
// destructor 0x142bfd870.
SettingT<INISettingCollection> iGamepadLight_PowerArmorB("uiPowerArmorB:GamepadLight", 0u);
}   // namespace ns_atexit_iGamepadLight_PowerArmorB

// @f4 0x142bfd8b0
// src: PC_PDB_2019 0x142aed520: iGamepadLight_PowerArmorG. One definition, two functions: its dynamic initializer 0x142aed520 and its atexit
// destructor 0x142bfd8b0.
SettingT<INISettingCollection> iGamepadLight_PowerArmorG("uiPowerArmorG:GamepadLight", 173u);

// @f4 0x142bfd8f0
namespace ns_atexit_iGamepadLight_PowerArmorLightB {
// src: PC_PDB_2019 0x142aed580: iGamepadLight_PowerArmorLightB. One definition, two functions: its dynamic initializer 0x142aed580 and its atexit
// destructor 0x142bfd8f0.
SettingT<INISettingCollection> iGamepadLight_PowerArmorLightB("uiPowerArmorLightB:GamepadLight", 255u);
}   // namespace ns_atexit_iGamepadLight_PowerArmorLightB

// @f4 0x142bfd930
// src: PC_PDB_2019 0x142aed5e0: iGamepadLight_PowerArmorLightG. One definition, two functions: its dynamic initializer 0x142aed5e0 and its atexit
// destructor 0x142bfd930.
SettingT<INISettingCollection> iGamepadLight_PowerArmorLightG("uiPowerArmorLightG:GamepadLight", 255u);

// @f4 0x142bfd970
namespace ns_atexit_iGamepadLight_PowerArmorLightR {
// src: PC_PDB_2019 0x142aed640: iGamepadLight_PowerArmorLightR. One definition, two functions: its dynamic initializer 0x142aed640 and its atexit
// destructor 0x142bfd970.
SettingT<INISettingCollection> iGamepadLight_PowerArmorLightR("uiPowerArmorLightR:GamepadLight", 255u);
}   // namespace ns_atexit_iGamepadLight_PowerArmorLightR

// @f4 0x142bfd9b0
// src: PC_PDB_2019 0x142aed6a0: iGamepadLight_PowerArmorR. One definition, two functions: its dynamic initializer 0x142aed6a0 and its atexit
// destructor 0x142bfd9b0.
SettingT<INISettingCollection> iGamepadLight_PowerArmorR("uiPowerArmorR:GamepadLight", 255u);
