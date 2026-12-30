// Functions of game/interface/hud/HUDCrosshair in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include "BSSpinLock.h"
#include <type_traits>
#include "shared/BSGFxDisplayObject.h"
#include "BSTEventSink.h"
#include "shared/HUDRolloverIsCrime.h"
#include "shared/BSTValueRequestEvent.h"
#include "BSTEventSource.h"
#include "types/HUDComponentBase.h"
#include "types/HUDModeInitParams.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/ApplyColorUpdateEvent.h"

// @f4 0x140a23d00  game/interface/hud/HUDCrosshair.cpp:116
namespace ns_HUDCrosshair_UpdateCrosshairColor {
// src: PC_PDB_2019 0x140a23d00

// Bit flags for BSTValueEventSink::CopyEventData (enum name from the symbols; value names are descriptive).
enum CopyEventDataAction {
    CEDA_CLEAR_CHANGED = 1,
    CEDA_CLEAR_VALUE   = 2
};

template <class T>
class BSTOptional {
public:
    BSTOptional(const BSTOptional& arOther) : bHasValue(false) {
        if (arOther.bHasValue) {
            Value = arOther.Value;
            bHasValue = true;
        }
    }

    bool HasValue() const { return bHasValue; }
    const T& GetValue() const { return Value; }
    void Reset() {
        if (bHasValue) {
            bHasValue = false;
        }
    }

    T Value;
    bool bHasValue;
};


// Keeps the last event value received and whether it changed since it was last read.
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTEventValueData(const BSTOptional<T>& arValue, const bool& abChanged) : Value(arValue), bChanged(abChanged) {}

        BSTOptional<T> Value;
        bool bChanged;
    };

    BSTEventValueData CopyEventData(CopyEventDataAction aeAction) {
        BSAutoLock<BSSpinLock> kLock(Lock);
        BSTEventValueData kData(OptValue, bChanged);
        if ((aeAction & CEDA_CLEAR_CHANGED) != 0) {
            bChanged = false;
        }
        if ((aeAction & CEDA_CLEAR_VALUE) != 0) {
            OptValue.Reset();
        }
        return kData;
    }

    BSTOptional<T> OptValue;  // 0x08
    bool bChanged;            // 0x0A
    BSSpinLock Lock;          // 0x0C
};

struct HUDRolloverIsCrime {
    bool bIsCrime;
};


class HUDCrosshair : public HUDComponentBase {
private:
    void UpdateCrosshairColor();

public:
    void* CrosshairBase_mc[154];                                // 0x0F8 (HUDCrosshair::FXCrosshairBase)
    void* CrosshairModeEvent[4];                                // 0x5C8 (BSTValueEventSink<PlayerCrosshairModeEvent>)
    BSTValueEventSink<HUDRolloverIsCrime> RolloverIsCrime;      // 0x5E8
};

// Switches the crosshair to the warning colour when the rollover target changed and is a crime.
void HUDCrosshair::UpdateCrosshairColor() {
    BSTValueEventSink<HUDRolloverIsCrime>::BSTEventValueData currentCrime = RolloverIsCrime.CopyEventData(CEDA_CLEAR_CHANGED);
    if (currentCrime.bChanged) {
        const bool bWarning = currentCrime.Value.HasValue() && currentCrime.Value.GetValue().bIsCrime;
        SetDisplayWarningColor(bWarning);
    }
}
}   // namespace ns_HUDCrosshair_UpdateCrosshairColor

// @f4 0x140a25080  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_HUDRolloverIsCrime_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct HUDRolloverIsCrime;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<HUDRolloverIsCrime>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime;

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
    class EventSource<HUDRolloverIsCrime> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDRolloverIsCrime> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime = static_cast<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDRolloverIsCrime>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDRolloverIsCrime_ctor

// @f4 0x140a25130  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_HUDRolloverIsCrime_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime;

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
    class EventSource<BSTValueRequestEvent<HUDRolloverIsCrime> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<HUDRolloverIsCrime> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_HUDRolloverIsCrime_ctor

// @f4 0x140a25210  game/interface/hud/HUDCrosshair.h:58
namespace ns_HUDCrosshair_FXCrosshairBase_ctor {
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
            new (&static_cast<T*>(data)[index]) T(item);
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


// The HUD's crosshair.  src: PC_PDB_2019 (class name)
class HUDCrosshair {
public:
    // The crosshair's movie clip.  src: PC_PDB_2019 (class name); layout src: PC_PDB_2019
    class FXCrosshairBase : public BSGFxShaderFXTarget {
    public:
        // The crosshair's ticks.  src: PC_PDB_2019 (class name); size src: reasoned (the next member at +0x420)
        class FXCrosshairTicks : public BSGFxShaderFXTarget {
        public:
            // src: PC_PDB_2019 (bound name)
            FXCrosshairTicks(const GFxValue& value);

            uint8_t padB0[0x2c0];
        };

        FXCrosshairBase(const Scaleform::GFx::Value& value);
        BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

        FXCrosshairTicks CrosshairTicks_mc;          // +0B0
        BSGFxShaderFXTarget CrosshairClips_mc;       // +420
    };
};

// Builds the crosshair's ticks and clips and registers them for the shader effects.  src: PC_PDB_2019 0x140a25210
HUDCrosshair::FXCrosshairBase::FXCrosshairBase(const Scaleform::GFx::Value& arValue)
    : BSGFxShaderFXTarget(arValue),
      CrosshairTicks_mc(*GetChildElement(this, GFxValue(), "CrosshairTicks_mc")),
      CrosshairClips_mc(*GetChildElement(this, GFxValue(), "CrosshairClips_mc"))
{
    shaderFXObjects.Add(&CrosshairTicks_mc);
    shaderFXObjects.Add(&CrosshairClips_mc);
}
}   // namespace ns_HUDCrosshair_FXCrosshairBase_ctor

// @f4 0x140a25370  game/interface/hud/HUDCrosshair.h:73
namespace ns_HUDCrosshair_FXCrosshairBase_FXCrosshairTicks_ctor {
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

struct ApplyColorUpdateEvent;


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


extern const char str_Up[];

namespace HUDCrosshair { namespace FXCrosshairBase {
class FXCrosshairTicks : public BSGFxShaderFXTarget_ctor_Scaleform_Value_ { // src: named vtables
public:
    FXCrosshairTicks(const GFxValue& parent);
    virtual void UpdateDisplay();
    virtual void ProcessEvent();

private:
    BSGFxShaderFXTarget_ctor_Scaleform_Value_ up;
    BSGFxShaderFXTarget_ctor_Scaleform_Value_ down;
    BSGFxShaderFXTarget_ctor_Scaleform_Value_ left;
    BSGFxShaderFXTarget_ctor_Scaleform_Value_ right;
};

FXCrosshairTicks::FXCrosshairTicks(const GFxValue& arValue)
    : BSGFxShaderFXTarget_ctor_Scaleform_Value_(arValue),
      up(*BSGFxObject_GetMember(&value, GFxValue().Storage(), str_Up)),
      down(*BSGFxObject_GetMember(&value, GFxValue().Storage(), "Down")),
      left(*BSGFxObject_GetMember(&value, GFxValue().Storage(), "Left")),
      right(*BSGFxObject_GetMember(&value, GFxValue().Storage(), "Right")) {
    children.Add(&up);
    children.Add(&down);
    children.Add(&left);
    children.Add(&right);
}
}
}
}   // namespace ns_HUDCrosshair_FXCrosshairBase_FXCrosshairTicks_ctor

// @f4 0x140a258c0
namespace ns_HUDCrosshair_FXCrosshairBase_dtor {

struct CrosshairArms
{
    BSGFxShaderFXTarget first;
    BSGFxShaderFXTarget second;
    BSGFxShaderFXTarget third;
};

class HUDCrosshair
{
public:
    class __declspec(novtable) FXCrosshairBase : public BSGFxShaderFXTarget
    {
    public:
        virtual ~FXCrosshairBase();

        CrosshairArms armsA;
        CrosshairArms armsB;
    };
};

// src: PC_PDB_2019 0x140a258c0
HUDCrosshair::FXCrosshairBase::~FXCrosshairBase()
{
}
}   // namespace ns_HUDCrosshair_FXCrosshairBase_dtor

// @f4 0x140a25980  game/interface/hud/HUDCrosshair.h:36
namespace ns_HUDCrosshair_dtor {
class BSFixedStringCS {const char* data;public:~BSFixedStringCS();};
template<class T>class BSTOptional {
    typename std::aligned_storage<sizeof(T),__alignof(T)>::type storage;
    bool initialized;
public:~BSTOptional(){if(initialized){reinterpret_cast<T*>(&storage)->~T();initialized=false;}}
};
template<class T>class BSTValueEvent {public:typedef T Value;private:BSTOptional<T> OptionalValue;};
enum CrosshairMode { UnknownCrosshairMode=0 };
class PlayerCrosshairModeEvent:public BSTValueEvent<CrosshairMode> {};
struct HUDRolloverIsCrime:public BSTValueEvent<bool> {};
template<class T>class BSTEventSink {public:virtual ~BSTEventSink(){}};
template<class T>class BSTEventSource {public:void UnregisterSink(BSTEventSink<T>*);};
namespace BSTGlobalEvent {template<class T>class EventSource {unsigned char base[16];public:BSTEventSource<T> source;};}
extern BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent;
extern BSTGlobalEvent::EventSource<HUDRolloverIsCrime>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime;
template<class T>BSTGlobalEvent::EventSource<T>* GlobalSource();
template<>inline BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>* GlobalSource<PlayerCrosshairModeEvent>(){return BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent;}
template<>inline BSTGlobalEvent::EventSource<HUDRolloverIsCrime>* GlobalSource<HUDRolloverIsCrime>(){return BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime;}
template<class T>class BSTValueEventSink:public BSTEventSink<T> {
public:
    struct BSTEventValueData {BSTOptional<typename T::Value> OptionalValue;bool EventReceived;} EventDataStruct;
    BSSpinLock DataLock;
    virtual ~BSTValueEventSink(){BSTGlobalEvent::EventSource<T>* source=GlobalSource<T>();if(source)source->source.UnregisterSink(this);}
};
class BSGFxShaderFXTarget:public BSGFxDisplayObject,public BSTEventSink<ApplyColorUpdateEvent> {unsigned char storage[88];public:virtual ~BSGFxShaderFXTarget();};
class HUDComponentBase:public BSGFxShaderFXTarget {unsigned char storage[72];public:virtual ~HUDComponentBase();};
class NiPoint2 {public:float x,y;};
class HUDCrosshair:public HUDComponentBase {
public:
    class FXCrosshairBase:public BSGFxShaderFXTarget {
    public:
        class FXCrosshairTicks:public BSGFxShaderFXTarget {BSGFxShaderFXTarget Tick_Up_mc,Tick_Down_mc,Tick_Left_mc,Tick_Right_mc;};
        FXCrosshairTicks CrosshairTicks_mc;
        BSGFxShaderFXTarget CrosshairClips_mc;
        virtual ~FXCrosshairBase();
    };
private:
    FXCrosshairBase CrosshairBase_mc;
    BSTValueEventSink<PlayerCrosshairModeEvent> CrosshairModeEvent;
    BSTValueEventSink<HUDRolloverIsCrime> RolloverIsCrime;
    BSFixedStringCS CurrentReticleState;
    NiPoint2 TopLeft,BottomRight;
    float fScreenWidth,fMinRadius,fMaxRadius,fOldRadius,CrosshairAlphaPercent;
    bool CrosshairSettingEnabled;
public:virtual ~HUDCrosshair();
};
// src: PC_PDB_2019 0x140a25980
HUDCrosshair::~HUDCrosshair() {}
}   // namespace ns_HUDCrosshair_dtor

// @f4 0x142a79750  game/interface/hud/HUDCrosshair.cpp:35
namespace ns_init_fCrosshairAlphaPercent {
// src: PC_PDB_2019 0x142a79750: fCrosshairAlphaPercent. One definition, two functions: its dynamic initializer 0x142a79750 and its atexit
// destructor 0x142bc8750.
SettingT<INISettingCollection> fCrosshairAlphaPercent("fCrosshairAlphaPercent:Interface", 100.0f);
}   // namespace ns_init_fCrosshairAlphaPercent

// @f4 0x142bc8750
// src: PC_PDB_2019 0x142a79750: fCrosshairAlphaPercent. One definition, two functions: its dynamic initializer 0x142a79750 and its atexit
// destructor 0x142bc8750.
SettingT<INISettingCollection> fCrosshairAlphaPercent("fCrosshairAlphaPercent:Interface", 100.0f);
