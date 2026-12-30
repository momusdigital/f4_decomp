// Functions of game/interface/hud/HUDRadiationMeter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>
#include "Setting.h"
#include "shared/ShowingWideSubtitleEvent.h"
#include "BSTEventSink.h"
#include "shared/BSTValueRequestEvent.h"
#include "types/CurrentRadsDisplayMagnitude.h"
#include "types/ApplyColorUpdateEvent.h"

// @f4 0x140aa7360  game/interface/hud/HUDRadiationMeter.cpp:39
namespace ns_HUDRadiationMeter_ctor {
class GFxObjectInterface;

class GFxValue {
public:
    GFxValue() throw() {}
    ~GFxValue() throw();
    GFxValue& Storage() throw() { return *this; }

private:
    GFxObjectInterface* interface;
    uint32_t type;
    bool IsManaged() const { return (type >> 6) & 1; }
    void* object;
};

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(GFxObjectInterface*, GFxValue*, void*) throw();

inline GFxValue::~GFxValue() throw() {
    if (IsManaged())
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(interface, this, object);
}

GFxValue* BSGFxObject_GetMember(GFxValue*, GFxValue&, const char*) throw();

class __declspec(novtable) BSGFxDisplayObject {
public:
    virtual void UpdateDisplay() = 0;
protected:
    GFxValue value;
    unsigned char displayState[0x30];
};


template <class Event>
class __declspec(novtable) BSTEventSink {
public:
    virtual void ProcessEvent() = 0;
};

class BSGFxShaderFXTarget_ctor_Scaleform_Value_;

struct DisplayChildren {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(BSGFxShaderFXTarget_ctor_Scaleform_Value_* display) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(display));
        BSGFxShaderFXTarget_ctor_Scaleform_Value_** data =
            static_cast<BSGFxShaderFXTarget_ctor_Scaleform_Value_**>(allocator.data);
        BSGFxShaderFXTarget_ctor_Scaleform_Value_** slot = data + index;
        if (slot)
            *slot = display;
    }
};

class __declspec(novtable) BSGFxShaderFXTarget_ctor_Scaleform_Value_
    : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    BSGFxShaderFXTarget_ctor_Scaleform_Value_(const GFxValue&) throw();

    virtual void UpdateDisplay();
    virtual void ProcessEvent();

protected:
    unsigned char effects[0x38];
    DisplayChildren children;
    void* effectOwner;
};

typedef BSGFxShaderFXTarget_ctor_Scaleform_Value_ DisplayTarget;

class HUDMeterBase;

void* nsHUDModes_QRadiationMeterModesA(HUDMeterBase*) throw();
void HUDComponentBase_ctor(HUDMeterBase*, const GFxValue&, void*, void*) throw();

class __declspec(novtable) HUDMeterBase : public BSGFxDisplayObject,
                                        public BSTEventSink<ApplyColorUpdateEvent> {
public:
    HUDMeterBase(const GFxValue& parent, void* flags) throw() {
        void* initialization = nsHUDModes_QRadiationMeterModesA(this);
        HUDComponentBase_ctor(this, parent, flags, initialization);
    }

protected:
    unsigned char effects[0x38];
    DisplayChildren children;
    unsigned char meterState[0x50];
};


template <class Event>
struct BSTValueEventSink {
    BSTValueEventSink() throw();
    void* sinkState; unsigned char state[0x18];
};

class HUDRadiationMeter;
void HUDComponentBase_SetDisplayWarningColor(HUDRadiationMeter*, bool);
void BSGFxDisplayObject_SetText(DisplayTarget*, const char*);
extern const char str_empty_11[], str_RadsNumber_tf[], str_RADS_tf[], str_RadsIcon_mc[], str_RADS[];

class HUDRadiationMeter : public HUDMeterBase { // src: named vtables
public:
    HUDRadiationMeter(const GFxValue& parent, void* flags);
    virtual void UpdateDisplay();
    virtual void ProcessEvent();

private:
    DisplayTarget radiationValue;
    DisplayTarget radiationLabel;
    DisplayTarget radiationIcon;
    unsigned char valueState[0x10];
    void* currentValue;
    uint32_t displayState;
    BSTValueEventSink<CurrentRadsDisplayMagnitude> radiationEvents;
    BSTValueEventSink<ShowingWideSubtitleEvent> subtitleEvents;
};

HUDRadiationMeter::HUDRadiationMeter(const GFxValue& arFlashObject, void* apMemberName)
    : HUDMeterBase(arFlashObject, apMemberName),
      radiationValue(*BSGFxObject_GetMember(&value, GFxValue().Storage(), str_RadsNumber_tf)),
      radiationLabel(*BSGFxObject_GetMember(&value, GFxValue().Storage(), str_RADS_tf)),
      radiationIcon(*BSGFxObject_GetMember(&value, GFxValue().Storage(), str_RadsIcon_mc)),
      currentValue(0), displayState(0) {
    HUDComponentBase_SetDisplayWarningColor(this, true);
    children.Add(&radiationValue);
    children.Add(&radiationLabel);
    children.Add(&radiationIcon);
    BSGFxDisplayObject_SetText(&radiationLabel, str_RADS);
    BSGFxDisplayObject_SetText(&radiationValue, str_empty_11);
}
}   // namespace ns_HUDRadiationMeter_ctor

// @f4 0x140aa75c0  game/interface/hud/HUDRadiationMeter.cpp:67
namespace ns_HUDRadiationMeter_UpdateRadsCounter {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

template <class T>
struct BSTOptional {
    T m_value;
    bool m_hasValue;

    BSTOptional() : m_hasValue(false) {}
    BSTOptional(const BSTOptional& a_rhs) : m_hasValue(false) {
        if (a_rhs.m_hasValue) {
            m_value = a_rhs.m_value;
            m_hasValue = true;
        }
    }
    void Reset() {
        if (m_hasValue) {
            m_hasValue = false;
        }
    }
};

extern uint32_t uRadCounterFadeInDurationMS_uValue_str;
extern uint32_t uRadCounterFadeOutDurationMS_uValue_str;
extern float real_47c35000;

struct RadState {
    BSTOptional<float> rad;
    bool flag;
};

class HUDRadiationMeter {
public:
    uint64_t unk00[0xe8 / 8];
    float m_unkE8;
    uint32_t eFadeState;
    uint64_t unkF0[(0x330 - 0xf0) / 8];
    BSTOptional<float> m_rad;
    bool m_flag;
    uint8_t unk339;
    uint8_t unk33a;
    uint8_t unk33b;
    BSSpinLock m_lock;

    void HUDComponentBase_EnableWidgetDisplay();
    void HUDComponentBase_DisableWidgetDisplay();
    void Update();

private:
    void OnDamagedByRadiation(float a_rad);

    RadState ReadAndClear() {
        LockGuard guard(&m_lock);
        RadState res;
        if (m_rad.m_hasValue) {
            res.rad.m_value = m_rad.m_value;
            res.rad.m_hasValue = true;
        }
        res.flag = m_flag;
        m_flag = false;
        m_rad.Reset();
        return res;
    }
};

void HUDRadiationMeter::Update() {
    RadState radsCountEvent = ReadAndClear();
    if (radsCountEvent.flag) {
        if (radsCountEvent.rad.m_hasValue) {
            if (radsCountEvent.rad.m_value > 0.0f) {
                m_unkE8 = real_47c35000 / static_cast<float>(uRadCounterFadeInDurationMS_uValue_str);
                HUDComponentBase_EnableWidgetDisplay();
                OnDamagedByRadiation(radsCountEvent.rad.m_value);
            }
        } else {
            m_unkE8 = real_47c35000 / static_cast<float>(uRadCounterFadeOutDurationMS_uValue_str);
            HUDComponentBase_DisableWidgetDisplay();
        }
    }
}
}   // namespace ns_HUDRadiationMeter_UpdateRadsCounter

// @f4 0x140aa8350  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_CurrentRadsDisplayMagnitude_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct CurrentRadsDisplayMagnitude;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<CurrentRadsDisplayMagnitude> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<CurrentRadsDisplayMagnitude> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude = static_cast<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_CurrentRadsDisplayMagnitude_ctor

// @f4 0x140aa8400  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_CurrentRadsDisplayMagnitude {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct CurrentRadsDisplayMagnitude;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_CurrentRadsDisplayMagnitude

// @f4 0x142a80ee0  game/interface/hud/HUDRadiationMeter.cpp:27
namespace ns_init_uRadCounterFadeInDurationMS {
// src: PC_PDB_2019 0x142a80ee0: uRadCounterFadeInDurationMS. One definition, two functions: its dynamic initializer 0x142a80ee0 and its atexit
// destructor 0x142bcacc0.
SettingT<INISettingCollection> uRadCounterFadeInDurationMS("uRadCounterFadeInDurationMS:Interface", 100u);
}   // namespace ns_init_uRadCounterFadeInDurationMS

// @f4 0x142a80f40  game/interface/hud/HUDRadiationMeter.cpp:28
namespace ns_init_uRadCounterFadeOutDurationMS {
// src: PC_PDB_2019 0x142a80f40: uRadCounterFadeOutDurationMS. One definition, two functions: its dynamic initializer 0x142a80f40 and its atexit
// destructor 0x142bcad00.
SettingT<INISettingCollection> uRadCounterFadeOutDurationMS("uRadCounterFadeOutDurationMS:Interface", 250u);
}   // namespace ns_init_uRadCounterFadeOutDurationMS

// @f4 0x142bcacc0
namespace ns_atexit_uRadCounterFadeInDurationMS {
// src: PC_PDB_2019 0x142a80ee0: uRadCounterFadeInDurationMS. One definition, two functions: its dynamic initializer 0x142a80ee0 and its atexit
// destructor 0x142bcacc0.
SettingT<INISettingCollection> uRadCounterFadeInDurationMS("uRadCounterFadeInDurationMS:Interface", 100u);
}   // namespace ns_atexit_uRadCounterFadeInDurationMS

// @f4 0x142bcad00
// src: PC_PDB_2019 0x142a80f40: uRadCounterFadeOutDurationMS. One definition, two functions: its dynamic initializer 0x142a80f40 and its atexit
// destructor 0x142bcad00.
SettingT<INISettingCollection> uRadCounterFadeOutDurationMS("uRadCounterFadeOutDurationMS:Interface", 250u);
