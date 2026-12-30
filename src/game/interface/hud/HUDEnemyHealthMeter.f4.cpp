// Functions of game/interface/hud/HUDEnemyHealthMeter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <type_traits>
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"
#include "shared/BSTOptional.h"
#include "BSTEventSink.h"
#include "shared/BSTValueRequestEvent.h"
#include "BSTSingletonSDM.h"

// @f4 0x140a2b780  game/interface/hud/HUDEnemyHealthMeter.cpp:32
namespace ns_HUDEnemyHealthMeter_ctor {
class BSGFxObject;

// The Scaleform object interface that owns managed values.
class ObjectInterface {
public:
    void ObjectRelease(BSGFxObject* value, void* data);
};

// A Scaleform value: the object interface, the type and the data.
class BSGFxObject {
public:
    ~BSGFxObject()
    {
        if (IsManaged()) {
            objectInterface->ObjectRelease(this, data);
        }
    }

    bool IsManaged() const { return (Type >> 6) & 1; }

    ObjectInterface* objectInterface;
    uint32_t Type;
    void* data;
};

// Finds the named child of a display object; the result is written to (and returned from) child.
BSGFxObject* GetChildElement(BSGFxObject* parent, BSGFxObject& child, const char* name);

float BSGFxObject_GetMemberFloat(BSGFxObject* object, const char* member);
void BSGFxObject_SetMemberString(BSGFxObject* object, const char* member, const char* text);
void* nsHUDModes_QEnemyHealthMeterModesA();

extern const char str_empty_11[];

struct ApplyColorUpdateEvent;


// A heap-allocated array of pointers.
template <class T>
class PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        new (static_cast<T*>(data) + index) T(value);
    }
};

// src: RTTI
class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject();

    BSGFxObject value;
    uint64_t DataAux;
    uint64_t pFunctionsA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pParentDisplayObject;
    uint64_t unk48;
};

// src: RTTI (BSGFxShaderFXTarget); its constructor from a value is BSGFxShaderFXTarget_ctor_Scaleform_Value.
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    BSGFxShaderFXTarget(const BSGFxObject& value);
    virtual ~BSGFxShaderFXTarget();

    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    PointerArray<BSGFxShaderFXTarget*> shaderTargets;
    uint64_t unkA8;
};

// src: RTTI
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    virtual ~HUDComponentBase();
    void HUDComponentBase_DisableWidgetDisplay();

    uint64_t FadeOutTimer_StartTime;
    uint64_t FadeOutTimer_EndTime;
    uint64_t unkC0;
    uint64_t ValidHUDModes_ValidHUDModesA_pBuffer;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
};

// src: RTTI
class HUDMeterBase : public HUDComponentBase {
public:
    virtual ~HUDMeterBase();

    BSGFxShaderFXTarget displayText;
    BSGFxShaderFXTarget meterBar;
    BSGFxShaderFXTarget bracket;
    BSGFxShaderFXTarget* optional;
    uint64_t CurrentLabelText_AlignedBuffer;
    bool CurrentLabelText_hasValue;
};

// src: RTTI (HUDMeter); its constructor is HUDMeter_ctor.
class HUDMeter_ctor_ : public HUDMeterBase {
public:
    HUDMeter_ctor_(const BSGFxObject& value, void* arg2, void* arg3);
    virtual ~HUDMeter_ctor_();
    void HUDMeterBase_SetLabel(const char* name, uint32_t arg);
    void HUDMeterBase_SetBackgroundPercent(float percent);

    float unk320;
    uint32_t unk324;
    uint32_t unk328;
    bool unk32C;
};

// src: symbol map
class BSTValueEventSink_HUDEnemyHealthDisplayEvent {
public:
    BSTValueEventSink_HUDEnemyHealthDisplayEvent();

    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

// src: RTTI
class HUDEnemyHealthMeter : public HUDMeter_ctor_ {
public:
    HUDEnemyHealthMeter(const BSGFxObject& value, void* arg2);
    virtual ~HUDEnemyHealthMeter();

    BSTValueEventSink_HUDEnemyHealthDisplayEvent displayEventSink;
    BSGFxShaderFXTarget legendaryIcon;
    BSGFxShaderFXTarget skullIcon;
    float legendaryIconWidth;
    float skullIconWidth;
};

// src: RTTI (vtable ??_7HUDEnemyHealthMeter@@6BBSGFxDisplayObject@@@)
HUDEnemyHealthMeter::HUDEnemyHealthMeter(const BSGFxObject& arFlashObject, void* apMemberName)
    : HUDMeter_ctor_(arFlashObject, apMemberName, nsHUDModes_QEnemyHealthMeterModesA()),
      legendaryIcon(*GetChildElement(&this->value, BSGFxObject(), "LegendaryIcon_mc")),
      skullIcon(*GetChildElement(&this->value, BSGFxObject(), "SkullIcon_mc"))
{
    legendaryIconWidth = BSGFxObject_GetMemberFloat(&legendaryIcon.value, "width");
    skullIconWidth = BSGFxObject_GetMemberFloat(&skullIcon.value, "width");
    HUDComponentBase_DisableWidgetDisplay();
    BSGFxObject_SetMemberString(&displayText.value, "autoSize", "center");
    unk328 = 2;
    HUDMeterBase_SetLabel(str_empty_11, 0);
    HUDMeterBase_SetBackgroundPercent(0.0f);
    shaderTargets.push_back(&legendaryIcon);
    shaderTargets.push_back(&skullIcon);
}
}   // namespace ns_HUDEnemyHealthMeter_ctor

// @f4 0x140a2b980  game/interface/hud/HUDEnemyHealthMeter.cpp:47
namespace ns_HUDEnemyHealthMeter_UpdateDisplayObject {
// src: PC_PDB_2019 0x140a2b980
// virtual void HUDEnemyHealthMeter::UpdateDisplayObject()
// Takes the latest enemy health event under the sink's lock and, when it changed, shows or hides the meter, sets the
// name, health and background percentages and the warning colour, and lines the legendary and skull icons up after
// the label.

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* QString() const;

    const char* data;
};

class BSGFxObject {
public:
    float GetMemberFloat(const char* name) const;
    void SetMemberBool(const char* name, bool value);
    void SetMemberFloat(const char* name, float value);

    uint8_t value[0x40];
};

class BSGFxShaderFXTarget {
public:
    void* vtable;          // 00
    BSGFxObject object;    // 08
    uint8_t unknown48[0x68];
};

struct HUDEnemyHealthDisplayEvent {
    BSFixedString sName;            // 00
    float fCurrentHealthPercent;    // 08
    float fBackgroundPercent;       // 0c
    bool bShowWarningColor;         // 10
    bool bLegendary;                // 11
    bool bShowSkull;                // 12
};

template <class T>
struct BSTOptional {
    uint64_t storage[(sizeof(T) + 7) / 8];
    bool hasValue;

    T& Value() { return *reinterpret_cast<T*>(storage); }
    const T& Value() const { return *reinterpret_cast<const T*>(storage); }

    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            new (storage) T(other.Value());
            hasValue = true;
        }
    }
    ~BSTOptional()
    {
        if (hasValue) {
            Value().~T();
        }
    }
};

template <class T>
struct BSTValueEventData {
    BSTOptional<T> optionalValue;   // 00
    bool valueChanged;              // 20
};

template <class T>
class BSTValueEventSink {
public:
    void* vtable;                    // 00
    BSTValueEventData<T> eventData;  // 08
    BSSpinLock dataLock;             // 30
};

struct BSAutoLock {
    BSSpinLock* lock;

    explicit BSAutoLock(BSSpinLock* spinLock) : lock(spinLock) { lock->Lock(); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

class HUDComponentBase {
public:
    virtual void UpdateDisplayObject();

protected:
    void SetDisplayWarningColor(bool warning);

public:
    uint8_t unknown08[0xf8];
    BSGFxObject displayObject;      // 100
};

void HUDComponentBase_EnableWidgetDisplay(HUDComponentBase* component);   // shows the widget
void HUDComponentBase_DisableWidgetDisplay(HUDComponentBase* component);   // hides the widget

class HUDMeterBase : public HUDComponentBase {
protected:
    void SetMeterPercent(float percent);
    void SetBackgroundPercent(float percent);
    void SetLabel(const char* label, bool show);

public:
    uint8_t unknown140[0x1f0];
};

class HUDMeter : public HUDMeterBase {
};

extern const char str_x[];   // "x"
extern const float fSpacingBetweenStarAndSkull_uValue_str;    // gap between the label and an icon

class HUDEnemyHealthMeter : public HUDMeter {
public:
    virtual void UpdateDisplayObject();

    BSTValueEventSink<HUDEnemyHealthDisplayEvent> CurrentEnemyHealthData;  // 330
    BSGFxShaderFXTarget LegendaryIcon_mc;                                  // 368
    BSGFxShaderFXTarget SkullIcon_mc;                                      // 418
    float LegendaryWidth;                                                  // 4c8
    float SkullWidth;                                                      // 4cc
};

static inline BSTValueEventData<HUDEnemyHealthDisplayEvent> TakeEventData(
    BSTValueEventSink<HUDEnemyHealthDisplayEvent>& sink)
{
    BSAutoLock locker(&sink.dataLock);
    BSTValueEventData<HUDEnemyHealthDisplayEvent> eventDataCopy(sink.eventData);
    sink.eventData.valueChanged = false;
    return eventDataCopy;
}

void HUDEnemyHealthMeter::UpdateDisplayObject()
{
    BSTValueEventData<HUDEnemyHealthDisplayEvent> eventDataCopy(TakeEventData(CurrentEnemyHealthData));
    if (eventDataCopy.valueChanged) {
        if (eventDataCopy.optionalValue.hasValue) {
            const HUDEnemyHealthDisplayEvent& data = eventDataCopy.optionalValue.Value();
            HUDComponentBase_EnableWidgetDisplay(this);
            SetLabel(data.sName.QString(), true);
            SetMeterPercent(data.fCurrentHealthPercent);
            SetBackgroundPercent(data.fBackgroundPercent);
            SetDisplayWarningColor(data.bShowWarningColor);
            LegendaryIcon_mc.object.SetMemberBool("visible", data.bLegendary);
            SkullIcon_mc.object.SetMemberBool("visible", data.bShowSkull);
            if (data.bLegendary || data.bShowSkull) {
                const float labelX = displayObject.GetMemberFloat(str_x);
                float iconX = displayObject.GetMemberFloat("width") + labelX;
                if (data.bLegendary) {
                    LegendaryIcon_mc.object.SetMemberFloat(str_x, iconX);
                    iconX += fSpacingBetweenStarAndSkull_uValue_str + LegendaryWidth;
                }
                if (data.bShowSkull) {
                    SkullIcon_mc.object.SetMemberFloat(str_x, iconX);
                }
            }
        } else {
            HUDComponentBase_DisableWidgetDisplay(this);
        }
    }
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace ns_HUDEnemyHealthMeter_UpdateDisplayObject

// @f4 0x140a2c400  bscore/BSTOptional.h:142
namespace ns_BSTOptional_HUDEnemyHealthDisplayData_ctor_HUDEnemyHealthMeter {
// BSTOptional<HUDEnemyHealthDisplayData> copy constructor.  src: PDB 1.10.155

struct BSFixedString;  // src: PDB 1.10.155

void BSFixedString_ctor_2(BSFixedString* self, const BSFixedString* rhs);

struct BSFixedString
{
    void* pData;

    BSFixedString(const BSFixedString& arRHS)
    {
        BSFixedString_ctor_2(this, &arRHS);
    }
};

struct HUDEnemyHealthDisplayData  // src: PDB 1.10.155
{
    BSFixedString TargetName;
    float EnemyHealth;
    float BackgroundHealth;
    bool UseHUDWarningColor;
    bool ShowLegendaryIcon;
    bool ShowSkullIcon;
};

struct __declspec(align(8)) BSTOptionalHUDEnemyHealthDisplayData  // src: PDB 1.10.155
{
    HUDEnemyHealthDisplayData Value;
    bool hasValue;
};

BSTOptionalHUDEnemyHealthDisplayData* BSTOptional_HUDEnemyHealthDisplayData_ctor_HUDEnemyHealthMeter(BSTOptionalHUDEnemyHealthDisplayData* self,
                                                    const BSTOptionalHUDEnemyHealthDisplayData* arRHS)
{
    self->hasValue = false;
    if (arRHS->hasValue)
    {
        new (&self->Value) HUDEnemyHealthDisplayData(arRHS->Value);
        self->hasValue = true;
    }
    return self;
}
}   // namespace ns_BSTOptional_HUDEnemyHealthDisplayData_ctor_HUDEnemyHealthMeter

// @f4 0x140a2c610  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_HUDEnemyHealthDisplayEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDEnemyHealthDisplayEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent;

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
    class EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_HUDEnemyHealthDisplayEvent

// @f4 0x140a2c770
namespace ns_BSTValueEventSink_BSTEventValueData_ctor_HUDEnemyHealthDisplayEvent {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);


// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            new (storage) T(other.GetValue());
            hasValue = true;
        }
    }

    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDEnemyHealthDisplayEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
};

// The value of HUDEnemyHealthDisplayEvent: a string, two 32-bit values and three bytes.  src: modding community
// (Buffout 4 PDB, name); layout src: reasoned (copied as a BSFixedString, two dwords and three bytes)
struct HUDEnemyHealthDisplayData {
    BSFixedString name;
    uint32_t pad08;
    uint32_t pad0C;
    bool pad10;
    bool pad11;
    bool pad12;
};
template <>
struct BSTValueEventValue<HUDEnemyHealthDisplayEvent> {
    typedef HUDEnemyHealthDisplayData Type;
};

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTEventValueData(BSTEventValueData& other);

        BSTOptional<typename BSTValueEventValue<Event>::Type> optionalValue;
        bool eventReceived;
    };

    virtual ~BSTValueEventSink();


    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// Copies the value (when there is one) and the received flag.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSink<HUDEnemyHealthDisplayEvent>::BSTEventValueData::BSTEventValueData(BSTEventValueData& other)
    : optionalValue(other.optionalValue), eventReceived(other.eventReceived)
{
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_ctor_HUDEnemyHealthDisplayEvent

// @f4 0x140a2cd80
namespace ns_BSTValueEventSink_HUDEnemyHealthDisplayEvent_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140a2cd80
// Game/Interface/HUD/HUDEnemyHealthMeter.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// Layout from BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>'s constructor (0x140a6bd20).  src: modding community (names)
template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* pSink);

    struct SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    };

    BSSpinLock kLock;
    SinkArray SinksA;
    SinkArray PendingRegisterA;
    SinkArray PendingUnregisterA;
    bool bNotifying;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};


template <class Traits>
struct BSTSingletonSDMBase : public Traits
{
};

template <class T, class Policy>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Policy> >, public Policy
{
};

namespace BSTGlobalEvent
{
    struct KillSDMEvent;

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent>,
                        public BSTSingletonSDM<EventSource<Event>, BSTSingletonSDMOpStaticBuffer<EventSource<Event> > >
    {
    public:
        static EventSource* GetInstance();

        BSTEventSource<Event> kSource;
    };

    template <class Event>
    inline void UnregisterSink(BSTEventSink<Event>* pSink)
    {
        if (EventSource<Event>* pSource = EventSource<Event>::GetInstance())
            pSource->kSource.UnregisterSink(pSink);
    }
}

// The value type's layout is from BSTValueEventSink<HUDEnemyHealthDisplayEvent>::BSTEventValueData's copy constructor
// (0x140a2c770): a string, two 4-byte values and three bytes.  Its name and member names are placeholders (the real ones are not known).
struct HUDEnemyHealthDisplayData
{
    BSFixedString strName;
    unsigned int uiLevel;
    float fHealthPercent;
    bool bLegendary;
    bool bEssential;
    bool bShow;
};

class HUDEnemyHealthDisplayEvent
{
public:
    typedef HUDEnemyHealthDisplayData ValueType;
};

// BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>'s singleton pointer
extern BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent;

template <>
inline BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>* BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>::GetInstance()
{
    return BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent;
}

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    struct BSTEventValueData
    {
        BSTOptional<typename Event::ValueType> optValue;
        bool bEventReceived;
    };

    virtual ~BSTValueEventSink() { BSTGlobalEvent::UnregisterSink<Event>(this); }

    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;
};

// BSTValueEventSink<HUDEnemyHealthDisplayEvent>::`scalar deleting destructor'
void* BSTValueEventSink_HUDEnemyHealthDisplayEvent_scalar_deleting_dtor(BSTValueEventSink<HUDEnemyHealthDisplayEvent>* p, unsigned int uiFlags)
{
    p->BSTValueEventSink<HUDEnemyHealthDisplayEvent>::~BSTValueEventSink();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_BSTValueEventSink_HUDEnemyHealthDisplayEvent_scalar_deleting_dtor

// @f4 0x142bc88f0
// src: PC_PDB_2019 0x142a79b90: fSpacingBetweenStarAndSkull. One definition, two functions: its dynamic initializer 0x142a79b90 and its atexit
// destructor 0x142bc88f0.
SettingT<INISettingCollection> fSpacingBetweenStarAndSkull("fSpacingBetweenStarAndSkull:Interface", 4.0f);
