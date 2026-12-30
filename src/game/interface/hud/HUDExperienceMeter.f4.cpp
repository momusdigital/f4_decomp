// Functions of game/interface/hud/HUDExperienceMeter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include "BSSpinLock.h"
#include <math.h>
#include "shared/BSTValueEventSink.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "Actor.h"
#include "shared/BSTValueRequestEvent.h"
#include "types/HUDModeInitParams.h"
#include "types/ExperienceMeterDisplayData.h"
#include "types/ApplyColorUpdateEvent.h"
#include "types/ExperienceMeterDisplayEvent.h"

// @f4 0x140a2e380  game/interface/hud/HUDExperienceMeter.cpp:36
namespace ns_HUDExperienceMeter_ctor {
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

// The experience meter's label.  src: PC_PDB_2019 (bound name)
extern SettingT<GameSettingCollection> sHUDXP;

// src: PC_PDB_2019 (class name); size src: reasoned (the next member at +0x3E0)
class BSTValueEventSink_ExperienceMeterDisplayEvent {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSink_ExperienceMeterDisplayEvent();
    uint8_t pad00[0x28];
};

// The HUD's experience meter.  src: PC_PDB_2019 (class name); layout src: PC_PDB_2019
class HUDExperienceMeter : public HUDComponentBase {
public:
    HUDExperienceMeter(const Scaleform::GFx::Value& value, const char* name);
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    BSGFxShaderFXTarget XPLabel;            // +0F8
    BSGFxShaderFXTarget XPBar;        // +1A8
    BSGFxShaderFXTarget LevelUpText;   // +258
    BSGFxShaderFXTarget NumberText;        // +308
    BSTValueEventSink_ExperienceMeterDisplayEvent ExperienceDisplayData;  // +3B8
    bool ShowingSyncedXP;                       // +3E0
};

// Builds the meter's movie parts and sets its label.  src: PC_PDB_2019 0x140a2e380
HUDExperienceMeter::HUDExperienceMeter(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes_QExperienceMeterModesA()),
      XPLabel(*GetChildElement(this, GFxValue(), "xptext")),
      XPBar(*GetChildElement(this, GFxValue(), "LevelUPBar")),
      LevelUpText(*GetChildElement(this, GFxValue(), "LeveUpTextClip")),
      NumberText(*GetChildElement(this, GFxValue(), "NumberText")),
      ShowingSyncedXP(false)
{
    XPLabel.SetText(sHUDXP.uValue.str);
}
}   // namespace ns_HUDExperienceMeter_ctor

// @f4 0x140a2e5d0  game/interface/hud/HUDExperienceMeter.cpp:51
namespace ns_HUDExperienceMeter_UpdateDisplayObject {
namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            enum ValueType
            {
                VT_String = 6,
                VTC_ManagedBit = 0x40
            };

            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* val, void* pobj);
            };

            Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
            ~Value()
            {
                if (IsManagedValue())
                {
                    ReleaseManagedValue();
                }
            }

            bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
            void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

            ObjectInterface* pObjectInterface;  // 00
            unsigned int Type;                  // 08
            union
            {
                const char* pString;
                void* pData;
            } mValue;                           // 10
            unsigned __int64 DataAux;           // 18
        };
    }
}

class BSGFxObject : public Scaleform::GFx::Value
{
public:
    void SetMemberFloat(const char* apMemberName, float afValue);
    bool Invoke(const char* apFunctionName, Scaleform::GFx::Value* apResult, const Scaleform::GFx::Value* apArgs,
                unsigned int auiNumArgs);
};

class BSGFxDisplayObject : public BSGFxObject
{
public:
    virtual ~BSGFxDisplayObject();
    bool SetText(const char* apText);

    BSGFxDisplayObject* pDisplayParent;  // 28
    float fOriginalWidth;                // 30
    float fOriginalHeight;               // 34
    float fOriginalX;                    // 38
    float fOriginalY;                    // 3c
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject
{
public:
    float fBrightnessColorR;    // 40
    float fBrightnessColorG;    // 44
    float fBrightnessColorB;    // 48
    float fBrightnessColorA;    // 4c
    float fTargetColorR;        // 50
    float fTargetColorG;        // 54
    float fTargetColorB;        // 58
    float fTargetColorA;        // 5c
    float fBackgroundColorR;    // 60
    float fBackgroundColorG;    // 64
    float fBackgroundColorB;    // 68
    float fBackgroundColorA;    // 6c
    float fFadeStartColorR;     // 70
    float fFadeStartColorG;     // 74
    float fFadeStartColorB;     // 78
    float fFadeStartColorA;     // 7c
    void* pShaderFXEffects;     // 80
    unsigned int uiEffectCount; // 88
    unsigned int uiFxFlags;     // 8c
    float fBlinkTimer;          // 90
    float fFadeTimer;           // 94
    unsigned int eFxType;       // 98
    unsigned int eLastFxType;   // 9c
    void* pEventSinkVtable;     // a0
    bool bIsWarning;            // a8
    bool bIsAlternate;          // a9
};

class HUDComponentBase : public BSGFxShaderFXTarget
{
public:
    virtual void UpdateDisplayObject();

    void* pShaderFXInfos;       // b0
    unsigned int uiInfoCount;   // b8
    unsigned int uiInfoFlags;   // bc
    float fFadeTargetAlpha;     // c0
    float fFadeStartAlpha;      // c4
    float fFadeElapsed;         // c8
    float fFadeDuration;        // cc
    float fCurrentAlpha;        // d0
    float fDisplayTimer;        // d4
    float fDisplayTime;         // d8
    float fLastUpdate;          // dc
    float fShowTime;            // e0
    float fHideTime;            // e4
    float fFadePerSecond;       // e8
    unsigned int uiHUDMode;     // ec
    bool bIsVisible;            // f0
    bool bWidgetEnabled;        // f1
};

void HUDComponentBase_EnableWidgetDisplay(HUDComponentBase* apComponent);
void HUDComponentBase_DisableWidgetDisplay(HUDComponentBase* apComponent);

template <class T>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}

    BSTOptional(const BSTOptional& arOther) : hasValue(false)
    {
        if (arOther.hasValue)
        {
            new (AlignedBuffer) T(arOther.Value());
            hasValue = true;
        }
    }

    const T& Value() const { return *reinterpret_cast<const T*>(AlignedBuffer); }

    union
    {
        char AlignedBuffer[sizeof(T)];
        unsigned int uiAlign;
    };
    bool hasValue;
};



template <class T>
class BSTValueEventSink
{
public:
    virtual ~BSTValueEventSink();

    // The last value received and whether a new event arrived since it was read.
    struct ValueState
    {
        ValueState() : EventReceived(false) {}
        ValueState(const ValueState& arOther) : OptionalValue(arOther.OptionalValue), EventReceived(arOther.EventReceived) {}

        BSTOptional<ExperienceMeterDisplayData> OptionalValue;  // 00
        bool EventReceived;                                     // 10
    };

    ValueState State;      // 08
    BSSpinLock DataLock;   // 1c
};

class HUDExperienceMeter : public HUDComponentBase
{
public:
    virtual void UpdateDisplayObject();

    BSGFxShaderFXTarget XPLabel;                                          // 0f8
    BSGFxShaderFXTarget XPBar;                                            // 1a8
    BSGFxShaderFXTarget LevelUpText;                                      // 258
    BSGFxShaderFXTarget NumberText;                                       // 308
    BSTValueEventSink<ExperienceMeterDisplayEvent> ExperienceDisplayData; // 3b8
    bool ShowingSyncedXP;                                                 // 3e0
};

// A string with a fixed 260-character buffer.
struct FixedString260
{
    FixedString260() : pString(0), sLen(0), sMaxLen(0) {}
    const char* c_str() const { return pString ? pString : ""; }

    char Buffer[260];         // 000
    char* pString;            // 108
    unsigned short sLen;      // 110
    unsigned short sMaxLen;   // 112
};

int BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(FixedString260* apString, const char* apFormat, ...);

unsigned short Actor_GetLevel(const Actor* apActor);
extern Actor* pPlayer_2;

void SendHUDMessage_ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
void UIUtils_PlayMenuSound_char(const char* apSoundName);
void nsLevelUpMenu_OnLevelUpMessageDisplayed();

extern bool bWrapLevelPercentBetween_uValue_str;
extern const char* sHUDLevelUp_uValue_str;
extern float fDefaultFadePerSecond_uValue_str;
extern float fQuestFadePerSecond_uValue_str;

// src: PC_PDB_2019 0x140a2e5d0
void HUDExperienceMeter::UpdateDisplayObject()
{
    BSTValueEventSink<ExperienceMeterDisplayEvent>::ValueState xpData;
    {
        BSAutoLock<BSSpinLock> lock(ExperienceDisplayData.DataLock);
        new (&xpData) BSTValueEventSink<ExperienceMeterDisplayEvent>::ValueState(ExperienceDisplayData.State);
        ExperienceDisplayData.State.EventReceived = false;
    }

    if (xpData.EventReceived)
    {
        if (xpData.OptionalValue.hasValue)
        {
            FixedString260 numberText;
            BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(&numberText, "%04u", xpData.OptionalValue.Value().XPAmount);
            NumberText.SetText(numberText.c_str());

            float fPercent = xpData.OptionalValue.Value().ProgressPercent;
            if (bWrapLevelPercentBetween_uValue_str)
            {
                if (fPercent > 1.0f)
                {
                    fPercent = fmodf(fPercent, 1.0f);
                }
                else if (!(fPercent >= 0.0f))
                {
                    fPercent = fmodf(fPercent, 1.0f) + 1.0f;
                }
            }
            else if (fPercent > 1.0f)
            {
                fPercent = 1.0f;
            }
            else if (!(fPercent >= 0.0f))
            {
                fPercent = 0.0f;
            }
            XPBar.SetMemberFloat("Percent", fPercent);

            ShowingSyncedXP = xpData.OptionalValue.Value().SyncedXP;
            if (xpData.OptionalValue.Value().ShowLevelUp)
            {
                FixedString260 youveReachedLevel;
                BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(&youveReachedLevel, "$$YOU'VE_REACHED_LEVEL %u.", Actor_GetLevel(pPlayer_2));
                SendHUDMessage_ShowHUDMessage(youveReachedLevel.c_str(), 0, true, true);

                Scaleform::GFx::Value gfxLevelUpString(sHUDLevelUp_uValue_str);
                LevelUpText.Invoke("AnimateText", 0, &gfxLevelUpString, 1);
                UIUtils_PlayMenuSound_char("UILevelUpText");
                nsLevelUpMenu_OnLevelUpMessageDisplayed();
            }
            fFadePerSecond = fDefaultFadePerSecond_uValue_str;
            HUDComponentBase_EnableWidgetDisplay(this);
        }
        else
        {
            fFadePerSecond = ShowingSyncedXP ? fQuestFadePerSecond_uValue_str : fDefaultFadePerSecond_uValue_str;
            HUDComponentBase_DisableWidgetDisplay(this);
        }
    }
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace ns_HUDExperienceMeter_UpdateDisplayObject

// @f4 0x140a2f2d0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_ExperienceMeterDisplayEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ExperienceMeterDisplayEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent;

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
    class EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_ExperienceMeterDisplayEvent

// @f4 0x140a2f380  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ExperienceMeterDisplayEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ExperienceMeterDisplayEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent;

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
    class EventSource<ExperienceMeterDisplayEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ExperienceMeterDisplayEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent = static_cast<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ExperienceMeterDisplayEvent_ctor

// @f4 0x142a79e30  game/interface/hud/HUDExperienceMeter.cpp:27
namespace ns_init_bWrapLevelPercentBetween {
// src: PC_PDB_2019 0x142a79e30: bWrapLevelPercentBetween. One definition, two functions: its dynamic initializer 0x142a79e30 and its atexit
// destructor 0x142bc8a80.
SettingT<INISettingCollection> bWrapLevelPercentBetween("bWrapLevelPercentBetween:Interface", true);
}   // namespace ns_init_bWrapLevelPercentBetween

// @f4 0x142bc8a80
// src: PC_PDB_2019 0x142a79e30: bWrapLevelPercentBetween. One definition, two functions: its dynamic initializer 0x142a79e30 and its atexit
// destructor 0x142bc8a80.
SettingT<INISettingCollection> bWrapLevelPercentBetween("bWrapLevelPercentBetween:Interface", true);
