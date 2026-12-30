// Functions of game/interface/hud/HUDFatigueWarning in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <type_traits>
#include "Setting.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "shared/BSTValueEventSink.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "shared/ShowingWideSubtitleEvent.h"
#include "shared/BSTValueRequestEvent.h"
#include "types/HUDModeInitParams.h"
#include "types/DisplayFatigueWarningEvent.h"
#include "types/ApplyColorUpdateEvent.h"

// @f4 0x140a349e0  game/interface/hud/HUDFatigueWarning.cpp:32
namespace ns_HUDFatigueWarning_ctor {
namespace Scaleform {
namespace GFx {

// A movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateString  src: PC_PDB_2019 (bound name)
    void CreateString(class Value* value, const char* string);
};

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VTC_ManagedBit = 0x40,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;

protected:
    // Leaves the value unset, for the game's GFxValue, whose constructor does not initialise it.  src: reasoned
    // (the game's code stores nothing before passing a new GFxValue to GetChildElement)
    struct NoInit {};
    Value(NoInit) {}
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() : Scaleform::GFx::Value(NoInit()) {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds (0x38 bytes: the value and its display data).  src: PC_PDB_2019 (class name);
// size src: reasoned (BSTSmallArrayHeapAllocator<0x118> holds five)
class BSGFxObject : public GFxValue {
public:
    // BSGFxObject::BSGFxObject  // src: PC_PDB_2019 (bound name)
    BSGFxObject(const Scaleform::GFx::Value& value);
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
    // BSGFxObject::GetMemberFloat  // src: PC_PDB_2019 0x1420f1020
    float GetMemberFloat(const char* name) const;
    // BSGFxObject::GetParentMovie  // src: PC_PDB_2019 (bound name)
    Scaleform::GFx::Movie& GetParentMovie();
    // BSGFxObject::Invoke  src: PC_PDB_2019 (bound name)
    bool Invoke(const char* name, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, uint32_t argCount);

    uint8_t displayData[0x18];
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    // How a display object is created inside its parent.  src: PC_PDB_2019 (struct name); size src: reasoned
    struct DisplayObjectInit {
        uint8_t pad00[0x110];
    };

    virtual ~BSGFxDisplayObject();
    // BSGFxDisplayObject::SetText  src: PC_PDB_2019 (bound name)
    bool SetText(const char* text);
    uint8_t pad40[0x10];
};

enum BSEventNotifyControl {
    kContinue = 0,
};


// The HUD colours.  src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kPlayerSetColor = 3,
    kPowerArmorColorOnly = 4,
    kWarningColor = 5,
    kAltWarningColor = 6,
    kCustomColor = 7,
};

enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&data[index]) T(item);
        }
        return index;
    }
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4: shaderFXObjects at +0x90)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    // BSGFxShaderFXTarget::BSGFxShaderFXTarget  // src: PC_PDB_2019 0x1420f1770
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    // src: PC_PDB_2019 (bound name)
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// The HUD modes a HUD part shows in.  src: PC_PDB_2019 (struct name)

// One part of the HUD.  src: PC_PDB_2019 (class name); size src: reasoned (the first member of each part at +0xF8)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    // HUDComponentBase::HUDComponentBase  // src: PC_PDB_2019 0x140a22a70
    HUDComponentBase(const Scaleform::GFx::Value& value, const char* name, const HUDModeInitParams& params);

protected:
    // HUDComponentBase::SetDisplayWarningColor  src: PC_PDB_2019 (bound name)
    void SetDisplayWarningColor(bool warning);

public:

    uint8_t padB0[0x48];
};

// The HUD modes of each HUD part.  src: PC_PDB_2019 (namespace name)
namespace nsHUDModes {
    // src: PC_PDB_2019 (bound names)
    const HUDModeInitParams& QActionPointsMeterModesA();
}


// The fatigue warning's text.  src: PC_PDB_2019 (bound name)
extern SettingT<GameSettingCollection> sFatigueWarningString;

// The HUD's fatigue warning.  src: PC_PDB_2019 (class name); layout src: PC_PDB_2019
class HUDFatigueWarning : public HUDComponentBase {
public:
    HUDFatigueWarning(const Scaleform::GFx::Value& value, const char* name);
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    BSGFxShaderFXTarget FatigueWarning_tf;                                // +0F8
    BSGFxShaderFXTarget FatigueHead_mc;                                       // +1A8
    BSTValueEventSink<DisplayFatigueWarningEvent> ShowFatigueWarning;     // +258
    BSTValueEventSink<ShowingWideSubtitleEvent> ShowingWideSubtitle;  // +270
};

// Builds the warning's text and FatigueHead_mc, shows them in the warning colour and sets the warning text.
// src: PC_PDB_2019 0x140a349e0
HUDFatigueWarning::HUDFatigueWarning(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QActionPointsMeterModesA()),
      FatigueWarning_tf(*GetChildElement(this, GFxValue(), "FatigueWarning_tf")),
      FatigueHead_mc(*GetChildElement(this, GFxValue(), "FatigueHead_mc"))
{
    SetDisplayWarningColor(true);
    shaderFXObjects.Add(&FatigueWarning_tf);
    shaderFXObjects.Add(&FatigueHead_mc);
    FatigueWarning_tf.SetText(sFatigueWarningString.uValue.str);
}
}   // namespace ns_HUDFatigueWarning_ctor

// @f4 0x140a356b0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_DisplayFatigueWarningEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class DisplayFatigueWarningEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent;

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
    class EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_DisplayFatigueWarningEvent

// @f4 0x140a35760  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_DisplayFatigueWarningEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class DisplayFatigueWarningEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent;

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
    class EventSource<DisplayFatigueWarningEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<DisplayFatigueWarningEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent = static_cast<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_DisplayFatigueWarningEvent_ctor

// @f4 0x140a35b50
namespace ns_HUDFatigueWarning_dtor {

class DisplayFatigueWarningEvent {
public:
    bool display;
};

enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event> class BSTEventSource;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

template <class Event>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event>* sink);
};

// The global event source singleton: the event source proper sits after its own header.
template <class Event>
struct GlobalEventSource {
    void* unk00;
    void* unk08;
    BSTEventSource<Event> source;
};

extern GlobalEventSource<ShowingWideSubtitleEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent;
extern GlobalEventSource<DisplayFatigueWarningEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent;

inline GlobalEventSource<ShowingWideSubtitleEvent>* GetGlobalEventSource(const ShowingWideSubtitleEvent*) { return BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent; }
inline GlobalEventSource<DisplayFatigueWarningEvent>* GetGlobalEventSource(const DisplayFatigueWarningEvent*) { return BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent; }

template <class T>
class BSTOptional {
public:
    ~BSTOptional() {
        if (hasValue) {
            hasValue = false;
        }
    }

    T value;
    bool hasValue;
};

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    virtual ~BSTValueEventSink() {
        GlobalEventSource<Event>* global = GetGlobalEventSource(static_cast<const Event*>(0));
        if (global) {
            global->source.UnregisterSink(this);
        }
    }
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    BSTOptional<Event> optionalValue;  // 08
    bool unk0A;                         // 0A
    BSSpinLock lock;                    // 0C
};

class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();

    uint8_t data[0xb0 - 8];
};

class HUDComponentBase {
public:
    virtual ~HUDComponentBase();

    uint8_t data[0xf8 - 8];
};

class HUDFatigueWarning : public HUDComponentBase {
public:
    virtual ~HUDFatigueWarning();

    BSGFxShaderFXTarget FatigueWarning_tf;                              // 0F8
    BSGFxShaderFXTarget FatigueHead_mc;                                 // 1A8
    BSTValueEventSink<DisplayFatigueWarningEvent> ShowFatigueWarning;   // 258
    BSTValueEventSink<ShowingWideSubtitleEvent> ShowingWideSubtitle;    // 270
};

// HUDFatigueWarning::~HUDFatigueWarning (src: PC_PDB_2019 0x140a35b50), written out member by member.
void HUDFatigueWarning_dtor(HUDFatigueWarning* self)
{
    self->ShowingWideSubtitle.BSTValueEventSink<ShowingWideSubtitleEvent>::~BSTValueEventSink();
    self->ShowFatigueWarning.BSTValueEventSink<DisplayFatigueWarningEvent>::~BSTValueEventSink();
    self->FatigueHead_mc.BSGFxShaderFXTarget::~BSGFxShaderFXTarget();
    self->FatigueWarning_tf.BSGFxShaderFXTarget::~BSGFxShaderFXTarget();
    self->HUDComponentBase::~HUDComponentBase();
}
}   // namespace ns_HUDFatigueWarning_dtor

// @f4 0x142a7a3e0  game/interface/hud/HUDFatigueWarning.cpp:23
namespace ns_init_uFatigueWarningDisplayDurationMS {
// src: PC_PDB_2019 0x142a7a3e0: uFatigueWarningDisplayDurationMS. One definition, two functions: its dynamic initializer 0x142a7a3e0 and its atexit
// destructor 0x142bc8cd0.
SettingT<INISettingCollection> uFatigueWarningDisplayDurationMS("uFatigueWarningDisplayDurationMS:Interface", 1000u);
}   // namespace ns_init_uFatigueWarningDisplayDurationMS

// @f4 0x142bc8cd0
// src: PC_PDB_2019 0x142a7a3e0: uFatigueWarningDisplayDurationMS. One definition, two functions: its dynamic initializer 0x142a7a3e0 and its atexit
// destructor 0x142bc8cd0.
SettingT<INISettingCollection> uFatigueWarningDisplayDurationMS("uFatigueWarningDisplayDurationMS:Interface", 1000u);
