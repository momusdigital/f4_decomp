// Functions of game/interface/hud/HUDCompassMarker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <memory>
#include "Setting.h"
#include "shared/BSTValueEventSink.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "types/HUDComponentBase.h"
#include "types/ApplyColorUpdateEvent.h"

// @f4 0x140a21620  game/interface/hud/HUDCompassMarker.cpp:104
namespace ns_HUDCompassMarker_ctor {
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
    // BSGFxShaderFXTarget::SetToHUDColor  src: PC_PDB_2019 (bound name)
    void SetToHUDColor(bool warning);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// The HUD modes a HUD part shows in.  src: PC_PDB_2019 (struct name)
struct HUDModeInitParams;


// The HUD modes of each HUD part.  src: PC_PDB_2019 (namespace name)
namespace nsHUDModes {
    // src: PC_PDB_2019 (bound names)
    const HUDModeInitParams& QActionPointsMeterModesA();
}
// nsHUDModes::QExperienceMeterModesA  src: PC_PDB_2019 0x140a4f7e0
const HUDModeInitParams& nsHUDModes_QExperienceMeterModesA();
// nsHUDModes::QQuestUpdateModesA  src: PC_PDB_2019 0x140a4fa40
const HUDModeInitParams& nsHUDModes_QQuestUpdateModesA();

// The engine's case-sensitive string handle.  src: PC_PDB_2019 (class name)
class BSFixedStringCS {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedStringCS();

    void* data;
};

// What a compass marker shows.  src: PC_PDB_2019 (class name); size src: reasoned (the next member at +0xF0)
class HUDMarkerData {
public:
    // src: PC_PDB_2019 (bound name)
    HUDMarkerData();

    uint64_t data[7];
};

// The shared part of the compass's markers.  src: PC_PDB_2019 (class name); layout src: reasoned (the constructor)
class HUDCompassMarkerBase : public BSGFxShaderFXTarget {
public:
    HUDCompassMarkerBase(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init)
        : BSGFxShaderFXTarget(parent, init),
          shown(false)
    {
        SetToHUDColor(false);
    }
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    bool shown;   // +B0
};

// A map marker's type.  src: PC_PDB_2019 (enum name)
enum MARKER_TYPE {};

// One marker on the compass.  src: PC_PDB_2019 (class name, layout)
class HUDCompassMarker : public HUDCompassMarkerBase {
public:
    HUDCompassMarker(BSGFxDisplayObject& arParentObject, const BSGFxDisplayObject::DisplayObjectInit& arObjectInit);
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    HUDMarkerData CompassMarkerData;                         // +0B8
    BSFixedStringCS MajorFrameLabel;                         // +0F0
    BSFixedStringCS MinorFrameLabel;                         // +0F8
    std::unique_ptr<BSGFxDisplayObject> spLocationIcon_mc;   // +100
    std::unique_ptr<BSGFxDisplayObject> spMarkerShape_mc;    // +108
    float MarkerDistanceSqr;                                 // +110
    MARKER_TYPE eMapMarkerType;                              // +114
};

// Makes the marker in its parent, in the HUD colour, with empty data.  src: PC_PDB_2019 0x140a21620
HUDCompassMarker::HUDCompassMarker(BSGFxDisplayObject& arParentObject, const BSGFxDisplayObject::DisplayObjectInit& arObjectInit)
    : HUDCompassMarkerBase(arParentObject, arObjectInit),
      MarkerDistanceSqr(0.0f),
      eMapMarkerType(static_cast<MARKER_TYPE>(90))
{
}
}   // namespace ns_HUDCompassMarker_ctor

// @f4 0x142bc8350
// src: PC_PDB_2019 0x142a78c80: fCompMarkerY. One definition, two functions: its dynamic initializer 0x142a78c80 and its atexit
// destructor 0x142bc8350.
SettingT<INISettingCollection> fCompMarkerY("fCompMarkerY:Interface", -3.0f);

// @f4 0x142bc8390
// src: PC_PDB_2019 0x142a78cf0: fCompassViewAngleMultiplier. One definition, two functions: its dynamic initializer 0x142a78cf0 and its atexit
// destructor 0x142bc8390.
SettingT<INISettingCollection> fCompassViewAngleMultiplier("fAestheticMaskTuningFactor:Interface", 1.15f);
