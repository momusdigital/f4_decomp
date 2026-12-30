// Functions of game/interface/hud/HUDAmmoCounter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include "BSSpinLock.h"
#include <utility>
#include "shared/BSTValueEventSink.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "WEAPON_STATE.h"
#include "types/HUDModeInitParams.h"
#include "types/PlayerWeaponReloadEvent.h"
#include "types/PlayerSetWeaponStateEvent.h"
#include "types/ApplyColorUpdateEvent.h"
#include "types/HUDExplosiveAmmoCounterData.h"

// @f4 0x140a0e530  game/interface/hud/HUDAmmoCounter.cpp:53
namespace ns_HUDAmmoCounter_ctor {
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

    // BSGFxDisplayObject::BSGFxDisplayObject  src: PC_PDB_2019 (bound name)
    BSGFxDisplayObject(const Scaleform::GFx::Value& value);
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
        new (&data[index]) T(static_cast<T&&>(item));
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
    const HUDModeInitParams& QAmmoTextModesA();
}
// nsHUDModes::QExperienceMeterModesA  src: PC_PDB_2019 0x140a4f7e0
const HUDModeInitParams& nsHUDModes_QExperienceMeterModesA();
// nsHUDModes::QQuestUpdateModesA  src: PC_PDB_2019 0x140a4fa40
const HUDModeInitParams& nsHUDModes_QQuestUpdateModesA();


class PlayerCrosshairModeEvent;
// The crosshair mode sink holds a larger value.  src: reasoned (0x20 between the sinks)
template <>
class BSTValueEventSink<PlayerCrosshairModeEvent> {
public:
    BSTValueEventSink();
    uint8_t pad00[0x20];
};

// src: PC_PDB_2019 (class name); size src: reasoned (the next member at +0x1D8)
class BSTValueEventSink_PlayerAmmoCountEvent {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSink_PlayerAmmoCountEvent();
    uint8_t pad00[0x20];
};

// HUDComponentBase::DisableWidgetDisplay  src: PC_PDB_2019 0x140a22ce0
void HUDComponentBase_DisableWidgetDisplay(HUDComponentBase* component);

// A value that may be unset.  src: PC_PDB_2019 (class name); layout src: reasoned (the value, then the flag at +4)
template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}

    T value;
    bool hasValue;
};

enum CrosshairMode {};

namespace nsUIDebug {
    // A debug logger that does nothing (empty).  src: PC_PDB_2019 (class name)
    class UIDebugLogger_NoOp {};
}

// The HUD's ammo counter.  src: PC_PDB_2019 (class name, layout)
class HUDAmmoCounter : public HUDComponentBase, public nsUIDebug::UIDebugLogger_NoOp {
public:
    HUDAmmoCounter(const Scaleform::GFx::Value& value, const char* name);
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    BSGFxDisplayObject ClipCount_tf;                              // +0F8
    BSGFxDisplayObject ReserveCount_tf;                           // +148
    BSTOptional<uint32_t> CurrentClipCount;                       // +198
    BSTOptional<uint32_t> CurrentReserveCount;                    // +1A0
    BSTOptional<CrosshairMode> CurrentCrosshairMode;              // +1A8
    BSTOptional<WEAPON_STATE> CurrentWeaponState;                 // +1B0
    BSTValueEventSink_PlayerAmmoCountEvent NextAmmoCount;          // +1B8
    BSTValueEventSink<PlayerWeaponReloadEvent> PlayerReloadedEvent;  // +1D8
    BSTValueEventSink<PlayerCrosshairModeEvent> CrosshairModeEvent;  // +1F0
    BSTValueEventSink<PlayerSetWeaponStateEvent> WeaponStateEvent;   // +210
};

// Builds the counter's texts, hides the counter and blanks both counts.  src: PC_PDB_2019 0x140a0e530
HUDAmmoCounter::HUDAmmoCounter(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QAmmoTextModesA()),
      ClipCount_tf(*GetChildElement(this, GFxValue(), "ClipCount_tf")),
      ReserveCount_tf(*GetChildElement(this, GFxValue(), "ReserveCount_tf"))
{
    HUDComponentBase_DisableWidgetDisplay(this);
    ClipCount_tf.SetText(" ");
    ReserveCount_tf.SetText(" ");
}
}   // namespace ns_HUDAmmoCounter_ctor

// @f4 0x140a0eae0  game/interface/hud/HUDAmmoCounter.cpp:148
namespace ns_HUDExplosiveAmmoCounter_ctor {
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

    // BSGFxDisplayObject::BSGFxDisplayObject  src: PC_PDB_2019 (bound name)
    BSGFxDisplayObject(const Scaleform::GFx::Value& value);
    virtual ~BSGFxDisplayObject();
    // BSGFxDisplayObject::SetText  src: PC_PDB_2019 (bound name)
    bool SetText(const char* text);
    uint8_t pad40[0x10];
};

template <class Event> class BSTEventSource;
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
        new (&data[index]) T(static_cast<T&&>(item));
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
// nsHUDModes::QExperienceMeterModesA  src: PC_PDB_2019 0x140a4f7e0
const HUDModeInitParams& nsHUDModes_QExperienceMeterModesA();
// nsHUDModes::QQuestUpdateModesA  src: PC_PDB_2019 0x140a4fa40
const HUDModeInitParams& nsHUDModes_QQuestUpdateModesA();

// nsHUDModes::QExplosiveAmmoTextModesA  src: PC_PDB_2019 0x140a4f860
const HUDModeInitParams& nsHUDModes_QExplosiveAmmoTextModesA();

// The explosive ammo counter's data.  src: PC_PDB_2019 (struct name)

// The sinks of one event type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // BSTEventSource::RegisterSink  src: PC_PDB_2019 (bound name)
    void RegisterSink(BSTEventSink<Event>* sink);
};

// Global events: one source for each event type.  src: PC_PDB_2019 (class name); layout src: RTTI (the KillSDM
// source at +0x10)
class BSTGlobalEvent {
public:
    // The source of one event type, made the first time a sink registers.  src: PC_PDB_2019 (class name); layout
    // src: RTTI (the event source at +0x10)
    template <class Event>
    class EventSource {
    public:
        // src: PC_PDB_2019 (bound name)
        EventSource(void* killSDMSource);

        uint8_t pad00[0x10];
        BSTEventSource<Event> source;   // +10
    };

    // Adds a sink to the global source of its event type, making the source first if needed.  src: PC_PDB_2019
    // (class name, template)
    template <class Event>
    static void RegisterSink(BSTEventSink<Event>* sink);

    virtual ~BSTGlobalEvent();
    uint8_t pad08[0x8];
    uint8_t killSDMSource[0x58];   // +10
};

// The global event singleton.  src: reasoned
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
// The source of HUDExplosiveAmmoCounterData events, and the static buffer it is made in.  src: reasoned
extern BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>* BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_HUDExplosiveAmmoCounterData[13];

template <>
inline void BSTGlobalEvent::RegisterSink<HUDExplosiveAmmoCounterData>(BSTEventSink<HUDExplosiveAmmoCounterData>* sink)
{
    if (!BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData) {
        BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData = new (BSTSingletonSDMOpStaticBuffer_cBuffer_HUDExplosiveAmmoCounterData) EventSource<HUDExplosiveAmmoCounterData>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->killSDMSource);
    }
    BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData->source.RegisterSink(sink);
}

// The kind of explosive the counter shows.  src: PC_PDB_2019 (enum name)
enum ExplosiveAmmoType {};

// The HUD's counter for the selected explosive.  src: PC_PDB_2019 (class name, layout)
class HUDExplosiveAmmoCounter : public HUDComponentBase, public BSTEventSink<HUDExplosiveAmmoCounterData> {
public:
    HUDExplosiveAmmoCounter(const Scaleform::GFx::Value& value, const char* name);
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);
    BSEventNotifyControl ProcessEvent(const HUDExplosiveAmmoCounterData& event, BSTEventSource<HUDExplosiveAmmoCounterData>* source);

    uint32_t ExplosiveCount;               // +100
    ExplosiveAmmoType ExplosiveType;       // +104
    bool ShowCount;                        // +108
    BSGFxDisplayObject AvailableCount_tf;  // +110
    BSGFxDisplayObject TypeIcon_mc;        // +160
};

// Builds the counter's text and icon and registers it for the counter's data.  src: PC_PDB_2019 0x140a0eae0
HUDExplosiveAmmoCounter::HUDExplosiveAmmoCounter(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes_QExplosiveAmmoTextModesA()),
      ExplosiveCount((uint32_t)-1),
      ExplosiveType(static_cast<ExplosiveAmmoType>(1)),
      ShowCount(false),
      AvailableCount_tf(*GetChildElement(this, GFxValue(), "AvailableCount_tf")),
      TypeIcon_mc(*GetChildElement(this, GFxValue(), "TypeIcon_mc"))
{
    BSTGlobalEvent::RegisterSink<HUDExplosiveAmmoCounterData>(this);
}
}   // namespace ns_HUDExplosiveAmmoCounter_ctor

// @f4 0x140a12710  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_HUDExplosiveAmmoCounterData_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct HUDExplosiveAmmoCounterData;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>* BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData;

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
    class EventSource<HUDExplosiveAmmoCounterData> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDExplosiveAmmoCounterData> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData = static_cast<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDExplosiveAmmoCounterData_ctor

// @f4 0x140a127c0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_PlayerAmmoCountEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class PlayerAmmoCountEvent;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent;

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
    class EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<PlayerAmmoCountEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_PlayerAmmoCountEvent

// @f4 0x140a12870  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_PlayerCrosshairModeEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class PlayerCrosshairModeEvent;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent;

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
    class EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_PlayerCrosshairModeEvent

// @f4 0x140a12920  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_PlayerSetWeaponStateEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class PlayerSetWeaponStateEvent;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent;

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
    class EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_PlayerSetWeaponStateEvent

// @f4 0x140a129d0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_PlayerWeaponReloadEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class PlayerWeaponReloadEvent;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent;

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
    class EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_PlayerWeaponReloadEvent

// @f4 0x140a12a80  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_PlayerAmmoCountEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class PlayerAmmoCountEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent;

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
    class EventSource<PlayerAmmoCountEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<PlayerAmmoCountEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent = static_cast<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerAmmoCountEvent_ctor

// @f4 0x140a12b30  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_PlayerCrosshairModeEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class PlayerCrosshairModeEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent;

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
    class EventSource<PlayerCrosshairModeEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<PlayerCrosshairModeEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent = static_cast<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerCrosshairModeEvent_ctor

// @f4 0x140a12be0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_PlayerSetWeaponStateEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class PlayerSetWeaponStateEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent;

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
    class EventSource<PlayerSetWeaponStateEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<PlayerSetWeaponStateEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent = static_cast<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerSetWeaponStateEvent_ctor

// @f4 0x140a12c90  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_PlayerWeaponReloadEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class PlayerWeaponReloadEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent;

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
    class EventSource<PlayerWeaponReloadEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<PlayerWeaponReloadEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent = static_cast<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerWeaponReloadEvent_ctor

// @f4 0x140a144c0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_2e96cedd_operator_call {
// src: PC_PDB_2019 0x140a144c0

template <class T>
struct BSTOptional {
    BSTOptional() : m_hasValue(false) {}
    BSTOptional(const BSTOptional& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional& operator=(const BSTOptional& rhs) {
        if (&rhs != this) {
            if (rhs.m_hasValue) {
                if (m_hasValue) {
                    m_value = rhs.m_value;
                } else {
                    new (&m_value) T(rhs.m_value);
                    m_hasValue = true;
                }
            } else if (m_hasValue) {
                m_hasValue = false;
            }
        }
        return *this;
    }

    T m_value;
    bool m_hasValue;
};

struct EventData {
    EventData(const BSTOptional<uint32_t>& opt)
        : m_opt(opt) {}

    BSTOptional<uint32_t> m_opt;
    bool m_dirty;
};

struct EventSource {
    char m_unk00[0x1f8];
    BSTOptional<uint32_t> m_opt;
    bool m_dirty;
    char m_pad[3];
    BSSpinLock m_lock;

    EventData ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData out(m_opt);
        out.m_dirty = m_dirty;
        m_dirty = false;
        return out;
    }
};

class EventSink {
public:
    const BSTOptional<EventData>& GetEventData();

    BSTOptional<EventData> m_data;
    EventSource* m_source;
};

const BSTOptional<EventData>& EventSink::GetEventData() {
    if (!m_data.m_hasValue) {
        EventData tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace ns_BSTCachedCalculation_lambda_2e96cedd_operator_call

// @f4 0x140a145c0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_31be82fb_operator_call {
// The two ammo counts shown on the HUD.
struct PlayerAmmoCountEvent
{
    uint32_t uiClipAmmo;
    uint32_t uiReserveAmmo;
};

template <class T>
class BSTOptional
{
public:
    BSTOptional() : bHasValue(false) {}

    BSTOptional(const BSTOptional& arOther) : bHasValue(false)
    {
        if (arOther.bHasValue)
        {
            new (&kValue) T(arOther.kValue);
            bHasValue = true;
        }
    }

    BSTOptional(BSTOptional&& arOther) : bHasValue(false)
    {
        if (arOther.bHasValue)
        {
            new (&kValue) T(std::move(arOther.kValue));
            bHasValue = true;
        }
    }

    BSTOptional& operator=(BSTOptional&& arOther)
    {
        if (&arOther != this)
        {
            if (arOther.bHasValue)
            {
                if (bHasValue)
                {
                    kValue = std::move(arOther.kValue);
                }
                else
                {
                    new (&kValue) T(std::move(arOther.kValue));
                    bHasValue = true;
                }
            }
            else if (bHasValue)
            {
                bHasValue = false;
            }
        }
        return *this;
    }

    T kValue;
    bool bHasValue;
};

template <class Event>
class BSTValueEventSink
{
public:
    struct BSTEventValueData
    {
        BSTEventValueData() : bChanged(false) {}
        BSTEventValueData(const BSTEventValueData& arOther) : kOptionalValue(arOther.kOptionalValue), bChanged(arOther.bChanged) {}
        BSTEventValueData(BSTEventValueData&& arOther) : kOptionalValue(std::move(arOther.kOptionalValue)), bChanged(arOther.bChanged) {}

        BSTEventValueData& operator=(BSTEventValueData&& arOther)
        {
            kOptionalValue = std::move(arOther.kOptionalValue);
            bChanged = arOther.bChanged;
            return *this;
        }

        BSTOptional<Event> kOptionalValue;
        bool bChanged;
    };

    uint8_t pad000[0x1c0];
    BSTEventValueData kEventData;
    BSSpinLock kDataLock;
};

// Reads the player's ammo count from its event sink when first asked.
struct PlayerAmmoCountCalculation
{
    BSTValueEventSink<PlayerAmmoCountEvent>* pSink;

    BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData operator()() const
    {
        BSTValueEventSink<PlayerAmmoCountEvent>* pAmmoSink = pSink;
        BSAutoLock<BSSpinLock> kLock(pAmmoSink->kDataLock);
        BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData kResult(pAmmoSink->kEventData);
        pAmmoSink->kEventData.bChanged = false;
        return kResult;
    }
};

template <class Calculation>
class BSTCachedCalculation
{
public:
    typedef BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData ValueType;

    ValueType& operator()();

    ValueType kValue;
    bool bCalculated;
    Calculation kCalculation;
};

// src: PC_PDB_2019 0x140a145c0
template <>
BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData& BSTCachedCalculation<PlayerAmmoCountCalculation>::operator()()
{
    if (!bCalculated)
    {
        ValueType kTemp = kCalculation();
        if (bCalculated)
        {
            kValue = std::move(kTemp);
        }
        else
        {
            new (&kValue) ValueType(std::move(kTemp));
            bCalculated = true;
        }
    }
    return kValue;
}
}   // namespace ns_BSTCachedCalculation_lambda_31be82fb_operator_call

// @f4 0x140a146d0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_4010ab3c_operator_call {
// src: PC_PDB_2019 0x140a146d0

template <class T>
struct BSTOptional {
    BSTOptional() : m_hasValue(false) {}
    BSTOptional(const BSTOptional& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional& operator=(const BSTOptional& rhs) {
        if (&rhs != this) {
            if (rhs.m_hasValue) {
                if (m_hasValue) {
                    m_value = rhs.m_value;
                } else {
                    new (&m_value) T(rhs.m_value);
                    m_hasValue = true;
                }
            } else if (m_hasValue) {
                m_hasValue = false;
            }
        }
        return *this;
    }

    T m_value;
    bool m_hasValue;
};

struct EventData {
    EventData(const BSTOptional<uint32_t>& opt)
        : m_opt(opt) {}

    BSTOptional<uint32_t> m_opt;
    bool m_dirty;
};

struct EventSource {
    char m_unk00[0x218];
    BSTOptional<uint32_t> m_opt;
    bool m_dirty;
    char m_pad[3];
    BSSpinLock m_lock;

    EventData ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData out(m_opt);
        out.m_dirty = m_dirty;
        m_dirty = false;
        return out;
    }
};

class EventSink {
public:
    const BSTOptional<EventData>& GetEventData();

    BSTOptional<EventData> m_data;
    EventSource* m_source;
};

const BSTOptional<EventData>& EventSink::GetEventData() {
    if (!m_data.m_hasValue) {
        EventData tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace ns_BSTCachedCalculation_lambda_4010ab3c_operator_call

// @f4 0x142a78560  game/interface/hud/HUDAmmoCounter.cpp:47
namespace ns_init_uAmmoCounterFadeTimeMS {
// src: PC_PDB_2019 0x142a78560: uAmmoCounterFadeTimeMS. One definition, two functions: its dynamic initializer 0x142a78560 and its atexit
// destructor 0x142bc80b0.
SettingT<INISettingCollection> uAmmoCounterFadeTimeMS("uAmmoCounterFadeTimeMS:Interface", 10000u);
}   // namespace ns_init_uAmmoCounterFadeTimeMS

// @f4 0x142bc80b0
// src: PC_PDB_2019 0x142a78560: uAmmoCounterFadeTimeMS. One definition, two functions: its dynamic initializer 0x142a78560 and its atexit
// destructor 0x142bc80b0.
SettingT<INISettingCollection> uAmmoCounterFadeTimeMS("uAmmoCounterFadeTimeMS:Interface", 10000u);
