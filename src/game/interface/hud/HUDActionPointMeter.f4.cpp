// Functions of game/interface/hud/HUDActionPointMeter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "shared/UsesBSGFXFunctionHandler.h"
#include "BSTEventSink.h"
#include "BSTSingletonImplicit.h"
#include "shared/BSTValueEventSink.h"
#include "shared/ShowingWideSubtitleEvent.h"
#include "shared/BSTValueRequestEvent.h"
#include "types/ApplyColorUpdateEvent.h"

// @f4 0x140a033f0  game/interface/hud/HUDActionPointMeter.cpp:34
#pragma push_macro("SF_INLINE")
namespace ns_HUDActionPointMeter_ctor {
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    SF_INLINE void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    SF_INLINE void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    SF_INLINE void SetString(const char* v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = v;
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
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
};

}  // namespace GFx
}  // namespace Scaleform

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};


// A movie object the game holds.  src: PC_PDB_2019 (class name, bases and size)
class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    // src: PC_PDB_2019 (bound names)
    BSGFxObject(const Scaleform::GFx::Value& value);
    Scaleform::GFx::Value GetMember(const char* name) const;
};
// A display object of a movie.  src: PC_PDB_2019 (class name, bases and field names)
class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    BSGFxDisplayObject* pParentDisplayObject;   // +40
    uint8_t InitialState[8];                    // +48
};
// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name, bases and field names)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    virtual ~BSGFxShaderFXTarget();
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableVerticalGradient();
    // src: PC_PDB_2019 (bound name)
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);

    uint8_t ShaderFX[0x38];                                  // +58
    PointerArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;     // +90
    HUDColorTypes eHUDColorType;                             // +A8
    BackgroundColorTypes eBackgroundColorType;               // +AC
};

// The HUD modes a part shows in.  src: PC_PDB_2019 (struct name)
struct HUDModeInitParams;

// The base of the HUD's parts.  src: PC_PDB_2019 (class name and layout)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    HUDComponentBase(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName, const HUDModeInitParams& modes);
    // HUDComponentBase::DisableWidgetDisplay  // src: modding community (Buffout 4 PDB) 0x140a22ce0
    void HUDComponentBase_DisableWidgetDisplay();

    uint8_t padB0[0x48];
};

// The alpha of the shaded objects.  src: reasoned
extern float real_3f800000;

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString& operator=(const char* text);
    const char* data;
};

class ActorValueInfo;
// The actor value forms.  src: PC_PDB_2019 (class name); layout src: reasoned
class ActorValue {
public:
    uint8_t pad00[0x8];
    ActorValueInfo* actionPoints;   // +8
    // src: reasoned
    const ActorValueInfo& GetActionPoints() const { return *actionPoints; }
};

// The HUD's modes.  src: PC_PDB_2019 (namespace name)
namespace nsHUDModes {
    // src: PC_PDB_2019 (bound name)
    const HUDModeInitParams& QActionPointsMeterModesA();
}

// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void RegisterSink(BSTEventSink<Event>* sink);
};
// The game's global event sources.  src: PC_PDB_2019 (class name); layout src: reasoned (the list of sources at +10)
class BSTGlobalEvent {
public:
    // One global event source.  src: PC_PDB_2019 (class name); layout src: reasoned (the source at +10)
    template <class Event>
    class EventSource {
    public:
        // src: PC_PDB_2019 (bound name)
        EventSource(void* sourceList);
        uint8_t pad00[0x10];
        BSTEventSource<Event> source;   // +10
    };

    uint8_t pad00[0x10];
    uint8_t eventSources[8];   // +10
};
// The global event singleton.  src: PC_PDB_2019 (BSTGlobalEvent* pinstanceS)
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

struct MeleeAttackJustReleasedEvent;
// The melee-release event's source, made on first use, and its storage.  src: PC_PDB_2019 (pinstanceS, cBuffer)
extern BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>* BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_MeleeAttackJustReleasedEvent[];
// The melee-release event's source.  src: reasoned (made in place on first use)
__forceinline BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>* GetMeleeAttackJustReleasedEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent) {
        BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_MeleeAttackJustReleasedEvent) BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->eventSources);
    }
    return BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent;
}


// A meter of the HUD.  src: PC_PDB_2019 (class name); layout src: reasoned
class HUDMeterBase : public HUDComponentBase {
protected:
    // src: PC_PDB_2019 (bound name)
    void SetLabel(const char* label, bool force);
public:

    uint8_t padF8[0x230];
    uint32_t meterState;           // +328  src: reasoned
    uint8_t pad32C[0xB4];
    BSFixedString lowSoundName;    // +3E0  src: reasoned (holds a sound's name)
    uint8_t pad3E8[0x20];
};
// A HUD meter of one actor value.  src: PC_PDB_2019 (class name)
class HUDActorValueMeterBase : public HUDMeterBase {
public:
    // src: PC_PDB_2019 (bound name)
    HUDActorValueMeterBase(const ActorValueInfo& info, const Scaleform::GFx::Value& arFlashObject, const char* apMemberName,
                           const HUDModeInitParams& modes);
};
// The HUD's action point meter.  src: PC_PDB_2019 (class name, bases and field names)
class HUDActionPointMeter : public HUDActorValueMeterBase, public BSTEventSink<MeleeAttackJustReleasedEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    HUDActionPointMeter(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName);
    virtual ~HUDActionPointMeter();

    BSTValueEventSink<ShowingWideSubtitleEvent> ShowingWideSubtitle;   // +410
    BSGFxShaderFXTarget ActionPointSegments_mc;                         // +428
    bool SuppressLowAPSoundEffect;                                      // +4D8
};

// The action point meter's label.  src: reasoned
extern const char str_AP[];

// Builds the HUD's action point meter: the meter of the action points with their HUD modes, the segments, the
// label, the melee-release event and the low sound.
// src: PC_PDB_2019 0x140a033f0
HUDActionPointMeter::HUDActionPointMeter(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDActorValueMeterBase(BSTSingletonImplicit<ActorValue>::QInstance().GetActionPoints(), arFlashObject, apMemberName,
                             nsHUDModes::QActionPointsMeterModesA()),
      ActionPointSegments_mc(GetMember("ActionPointSegments_mc")),
      SuppressLowAPSoundEffect(false)
{
    SetLabel(str_AP, false);
    GetMeleeAttackJustReleasedEventSource()->source.RegisterSink(this);
    lowSoundName = "UIActionPointsLow";
    meterState = 0;
    ShaderFXObjectsA.push_back(&ActionPointSegments_mc);
}
}   // namespace ns_HUDActionPointMeter_ctor
#pragma pop_macro("SF_INLINE")

// @f4 0x140a037a0  game/interface/hud/HUDActionPointMeter.cpp:113
namespace ns_HUDActionPointMeter_ProcessHUDMessage {
namespace Scaleform { namespace GFx {
class Value { public:
    class ObjectInterface { public: void ObjectRelease(Value*,void*); bool PushBack(void*,const Value&); };
    ObjectInterface* interface; unsigned type; union { void* object; double number; }; size_t auxiliary;
    Value():interface(0),type(0){} Value(double n):interface(0),type(5),number(n){}
    ~Value(){ if (static_cast<unsigned char>(type>>6)&1) interface->ObjectRelease(this,object); }
    bool PushBack(const Value& v){ return interface->PushBack(object,v); }
};
class Movie { public: void CreateArray(Value*); };
} }
class BSGFxObject { public: Scaleform::GFx::Movie& GetParentMovie(); bool Invoke(const char*,Scaleform::GFx::Value*,const Scaleform::GFx::Value*,unsigned); };
class HUDDataBase { public: char baseData[32]; unsigned type; };
class SegmentData : public HUDDataBase { public: unsigned alignStorage; unsigned flags; union { const float* heap; float small[16]; }; unsigned count;
    const float* data() const { return (flags & 0x80000000u) ? small : heap; }
    const float* begin() const { if(!count) return 0; return data(); } const float* end() const { if(!count) return 0; return data()+count; }
};
class HUDActorValueMeterBase { protected: virtual bool ProcessHUDMessage(const HUDDataBase&); BSGFxObject display; };
class HUDActionPointMeter : public HUDActorValueMeterBase { virtual bool ProcessHUDMessage(const HUDDataBase&); };
// src: PC_PDB_2019 0x140a037a0
bool HUDActionPointMeter::ProcessHUDMessage(const HUDDataBase& arHUDDataBase) {
    bool handled=HUDActorValueMeterBase::ProcessHUDMessage(arHUDDataBase);
    if(!handled && arHUDDataBase.type==2) {
        Scaleform::GFx::Value gfxsegmentArray;
        display.GetParentMovie().CreateArray(&gfxsegmentArray);
        const SegmentData& segments=static_cast<const SegmentData&>(arHUDDataBase);
        for(const float* i=segments.begin(), *end=segments.end();i!=end;++i) {
            Scaleform::GFx::Value gfxdata(*i);
            gfxsegmentArray.PushBack(gfxdata);
        }
        display.Invoke("AddSegments",0,&gfxsegmentArray,1);
        handled=true;
    }
    return handled;
}
}   // namespace ns_HUDActionPointMeter_ProcessHUDMessage

// @f4 0x140a04800  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_MeleeAttackJustReleasedEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct MeleeAttackJustReleasedEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>* BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent;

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
    class EventSource<MeleeAttackJustReleasedEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<MeleeAttackJustReleasedEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent = static_cast<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_MeleeAttackJustReleasedEvent_ctor

// @f4 0x140a048b0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_ShowingWideSubtitleEvent {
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent;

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
    class EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_ShowingWideSubtitleEvent

// @f4 0x140a04960  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ShowingWideSubtitleEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ShowingWideSubtitleEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent;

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
    class EventSource<ShowingWideSubtitleEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ShowingWideSubtitleEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent = static_cast<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingWideSubtitleEvent_ctor
