// Functions of game/interface/menus/HUDFlashObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "Setting.h"
#include <memory>
#include <intrin.h>
#include "shared/BSTValueEventSink.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/BSTOptional.h"
#include "shared/BSTValueRequestEvent.h"
#include "types/HUDModeInitParams.h"
#include "types/HUDComponentBase.h"
#include "types/BSFixedStringCS.h"
#include "types/ApplyColorUpdateEvent.h"

// @f4 0x140b34630  game/interface/menus/HUDFlashObjects.cpp:32
#pragma push_macro("SF_INLINE")
namespace ns_FlashHitIndicator_ctor {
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
        new (&data[index]) T(item);
    }
};


// The Scaleform callbacks an object takes.  src: PC_PDB_2019 (class name)
namespace Scaleform {
namespace GFx {
// A Scaleform callback.  src: PC_PDB_2019 (class name)
class FunctionHandler {
public:
    // The arguments of a callback.  src: PC_PDB_2019 (struct name)
    struct Params;
};
}  // namespace GFx
}  // namespace Scaleform
// The engine's shared string that ignores case.  src: PC_PDB_2019 (class name)
class BSFixedStringCS {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedStringCS(const char* text);
    ~BSFixedStringCS();
    const char* data;
};
class UsesBSGFXFunctionHandler {
public:
    // Adds a callback the movie can call by name.  src: PC_PDB_2019 (bound name)
    template <class T>
    void AddFunction(T& object, void (T::*function)(const Scaleform::GFx::FunctionHandler::Params&), const BSFixedStringCS& name);
    uint8_t pad00[0x18];
};
// A movie object the game holds.  src: PC_PDB_2019 (class name, bases and size)
class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    // src: PC_PDB_2019 (bound names)
    BSGFxObject(const Scaleform::GFx::Value& value);
    Scaleform::GFx::Value GetMember(const char* name) const;
    void SetMemberString(const char* name, const char* value);
};
// A display object of a movie.  src: PC_PDB_2019 (class name, bases and field names)
class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    // src: PC_PDB_2019 (bound name)
    bool SetText(const char* text);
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

    uint8_t ShaderFX[0x38];                                  // +58
    PointerArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;     // +90
    HUDColorTypes eHUDColorType;                             // +A8
    BackgroundColorTypes eBackgroundColorType;               // +AC
};

// The HUD modes a part shows in.  src: PC_PDB_2019 (struct name)

// The base of the HUD's parts.  src: PC_PDB_2019 (class name and layout)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    HUDComponentBase(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName, const HUDModeInitParams& modes);
    // HUDComponentBase::DisableWidgetDisplay  // src: modding community (Buffout 4 PDB) 0x140a22ce0
    void HUDComponentBase_DisableWidgetDisplay();

    uint8_t padB0[0x38];
    float fadeTime;   // +E8  src: reasoned
    uint8_t padEC[0xC];
};

// The alpha of the shaded objects.  src: reasoned
extern float real_3f800000;

// The HUD's modes.  src: PC_PDB_2019 (namespace name)
namespace nsHUDModes {
    // nsHUDModes::QHitIndicatorModesA  // src: PC_PDB_2019 0x140a4f930
    const HUDModeInitParams& QHitIndicatorModesA();
}

// The HUD's hit indicator.  src: PC_PDB_2019 (class name and base)
class FlashHitIndicator : public HUDComponentBase {
public:
    // src: PC_PDB_2019 (bound name)
    FlashHitIndicator(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName);
    virtual ~FlashHitIndicator();
    // The movie's call when the hit animation ends.  src: reasoned
    void onAnimationComplete(const Scaleform::GFx::FunctionHandler::Params& params);
};

// Builds the HUD's hit indicator with its HUD modes and the callback for the end of its animation.
// src: PC_PDB_2019 0x140b34630
FlashHitIndicator::FlashHitIndicator(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QHitIndicatorModesA())
{
    fadeTime = 100000.0f;
    AddFunction(*this, &FlashHitIndicator::onAnimationComplete, BSFixedStringCS("onAnimationComplete"));
}
}   // namespace ns_FlashHitIndicator_ctor
#pragma pop_macro("SF_INLINE")

// @f4 0x140b347e0  game/interface/menus/HUDFlashObjects.cpp:75
namespace ns_FlashStealth_SetStealthMeterValues {
namespace Scaleform {
namespace GFx {
class Value {
    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    enum ValueType : unsigned { VT_Undefined = 0, VT_Boolean = 2, VT_Number = 5, VT_String = 6 };
    ObjectInterface* objectInterface;
    ValueType type;
    union ValueUnion {
        const char* string;
        double number;
        bool boolean;
        void* object;
    } data;
    uint64_t dataAux;

    bool IsManagedValue() const { return (static_cast<unsigned char>(type >> 6) & 1) != 0; }

public:
    Value() : objectInterface(nullptr), type(VT_Undefined) {}
    void SetString(const char* text)
    {
        ReleaseManagedValue();
        type = VT_String;
        data.string = text;
    }
    void SetNumber(double number)
    {
        ReleaseManagedValue();
        type = VT_Number;
        data.number = number;
    }
    void SetBoolean(bool boolean)
    {
        ReleaseManagedValue();
        type = VT_Boolean;
        data.boolean = boolean;
    }
    ~Value()
    {
        ReleaseManagedValue();
        type = VT_Undefined;
    }

private:
    void ReleaseManagedValue()
    {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
    }
};
}
}

class BSGFxObject {
    unsigned char objectState[0x38];

public:
    bool Invoke(const char* method, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, unsigned count);
};

class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject();

protected:
    BSGFxObject FlashObject;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject {
public:
    virtual void AppendShaderFXInfos(class BSTArrayUIShaderFXInfo* hud, class BSTArrayUIShaderFXInfo* background);
};

class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    virtual void OnHUDModeChanged();
    virtual void Update();
    virtual void UpdateDisplayObject();
    virtual void UpdateDisplayVisibility();
    virtual void UpdateDisplayColor();

protected:
    void SetDisplayWarningColor(bool warning);
};

class FlashStealth : public HUDComponentBase {
protected:
    void SetStealthMeterValues(const char* apSneakText, float afPercent, bool abForceValue, bool abInWarningMode);
};

// src: PC_PDB_2019 0x140b347e0
void FlashStealth::SetStealthMeterValues(const char* apSneakText, float afPercent, bool abForceValue, bool abInWarningMode)
{
    SetDisplayWarningColor(abInWarningMode);
    UpdateDisplayColor();
    Scaleform::GFx::Value args[3];
    args[0].SetString(apSneakText);
    if (afPercent > 100.0f)
        afPercent = 100.0f;
    else if (!(afPercent >= 0.0f))
        afPercent = 0.0f;
    args[1].SetNumber(afPercent * 0.7f);
    args[2].SetBoolean(abForceValue);
    FlashObject.Invoke("SetStealthMeter", nullptr, args, 3);
}
}   // namespace ns_FlashStealth_SetStealthMeterValues

// @f4 0x140b34b60  game/interface/menus/HUDFlashObjects.cpp:135
namespace ns_FlashVaultBoyCondition_UpdateDisplayObject {
extern SettingT<INISettingCollection> uVaultBoyConditionDisplayTime;

template<class T> struct BSTOptional
{
    BSTOptional(const BSTOptional& rhs) : hasValue(false)
    {
        if (rhs.hasValue)
        {
            value = rhs.value;
            hasValue = true;
        }
    }
    void Reset()   // name is a guess
    {
        if (hasValue)
            hasValue = false;
    }
    T value;
    bool hasValue;
};

struct ConditionBoyEventData
{
    unsigned int BodyFlags;   // named from the Flash member it sets
    unsigned int HeadFlags;   // named from the Flash member it sets
};
class ConditionBoyEvent { public: typedef ConditionBoyEventData Value; };

// Bit flags; enumerator names are guesses.
enum CopyEventDataAction
{
    COPY_ONLY = 0,
    CLEAR_CHANGED = 1,
    CLEAR_DATA = 2,
    CLEAR_ALL = 3
};

template<class E> struct BSTValueEventSink : BSTEventSink<E>
{
    class BSTEventValueData
    {
    public:
        BSTOptional<typename E::Value> data;
        bool changed;
    };
    BSTEventValueData CopyEventData(CopyEventDataAction action)
    {
        BSAutoLock<BSSpinLock> guard(lock);
        BSTEventValueData current(eventData);
        if (action & CLEAR_CHANGED)
            eventData.changed = false;
        if (action & CLEAR_DATA)
            eventData.data.Reset();
        return current;
    }
    BSTEventValueData eventData;   // field name is a guess
    mutable BSSpinLock lock;
};

class BSGFxObject
{
public:
    void SetMemberUInt(const char* name, unsigned int value);
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
};

class BSGFxDisplayObject : public BSGFxObject
{
public:
    virtual ~BSGFxDisplayObject();
    BSGFxDisplayObject* pParentDisplayObject;
    uint64_t InitialState;   // BSGFxDisplayObject::InitialDisplayState, layout unknown
};


class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    uint64_t ShaderFX;           // UIShaderColors (+0x58, 56 bytes), layout unknown
    uint64_t uiUnknown60;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown68;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown70;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown78;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown80;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown88;        // rest of ShaderFX, meaning unknown
    uint64_t ShaderFXObjectsA;   // BSTArray<BSGFxShaderFXTarget*> (+0x90, 24 bytes), layout unknown
    uint64_t uiUnknown98;        // rest of ShaderFXObjectsA, meaning unknown
    uint64_t uiUnknownA0;        // rest of ShaderFXObjectsA, meaning unknown
    int eHUDColorType;
    int eBackgroundColorType;
};

class HUDComponentBase : public BSGFxShaderFXTarget
{
public:
    virtual void UpdateDisplayObject();
    bool IsWidgetDisplayEnabled() const;
    void EnableWidgetDisplayMS(unsigned int ms);
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
};

// HUDComponentBase::DisableWidgetDisplay: two overloads, not bound in the symbol map.
void HUDComponentBase_EnableWidgetDisplay(HUDComponentBase* component);
void HUDComponentBase_DisableWidgetDisplay(HUDComponentBase* component);

class FlashVaultBoyCondition : public HUDComponentBase
{
    BSGFxDisplayObject ConditionBoy_mc;
    BSTValueEventSink<ConditionBoyEvent> ConditionBoy;
    virtual void UpdateDisplayObject();
};

// src: PC_PDB_2019 0x140b34b60
void FlashVaultBoyCondition::UpdateDisplayObject()
{
    BSTValueEventSink<ConditionBoyEvent>::BSTEventValueData conditionBoyEvent = ConditionBoy.CopyEventData(CLEAR_ALL);
    if (conditionBoyEvent.changed)
    {
        if (conditionBoyEvent.data.hasValue)
        {
            ConditionBoy_mc.SetMemberUInt("BodyFlags", conditionBoyEvent.data.value.BodyFlags);
            ConditionBoy_mc.SetMemberUInt("HeadFlags", conditionBoyEvent.data.value.HeadFlags);
            if (conditionBoyEvent.data.value.BodyFlags == 0 && (conditionBoyEvent.data.value.HeadFlags & 0x10) == 0)
            {
                if (IsWidgetDisplayEnabled())
                    EnableWidgetDisplayMS(uVaultBoyConditionDisplayTime.uValue.u);
            }
            else
            {
                HUDComponentBase_EnableWidgetDisplay(this);
            }
        }
        else
        {
            HUDComponentBase_DisableWidgetDisplay(this);
        }
    }
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace ns_FlashVaultBoyCondition_UpdateDisplayObject

// @f4 0x140b350c0  game/interface/menus/HUDFlashObjects.cpp:249
namespace ns_FlashExplosiveIndicators_SingleExplosiveIndicator_ctor {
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


// The HUD modes of each HUD part.  src: PC_PDB_2019 (namespace name)
namespace nsHUDModes {
    // src: PC_PDB_2019 (bound names)
    const HUDModeInitParams& QActionPointsMeterModesA();
}
// nsHUDModes::QExperienceMeterModesA  src: PC_PDB_2019 0x140a4f7e0
const HUDModeInitParams& nsHUDModes_QExperienceMeterModesA();
// nsHUDModes::QQuestUpdateModesA  src: PC_PDB_2019 0x140a4fa40
const HUDModeInitParams& nsHUDModes_QQuestUpdateModesA();

// The HUD's explosive indicators.  src: PC_PDB_2019 (class name)
class FlashExplosiveIndicators {
public:
    // One explosive's indicator.  src: PC_PDB_2019 (class name); layout src: PC_PDB_2019
    class SingleExplosiveIndicator : public BSGFxShaderFXTarget {
    public:
        SingleExplosiveIndicator(BSGFxDisplayObject& arParentObject, const BSGFxDisplayObject::DisplayObjectInit& arObjectInit);
        BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

        BSGFxDisplayObject GrenadeIcon_mc;   // +0B0
        BSGFxDisplayObject CarIcon_mc;       // +100
        BSGFxDisplayObject MineIcon_mc;      // +150
        BSGFxDisplayObject Arrow_mc;         // +1A0
    };
};

// Creates the indicator inside its arParentObject and finds its icons and Arrow_mc.  src: PC_PDB_2019 0x140b350c0
FlashExplosiveIndicators::SingleExplosiveIndicator::SingleExplosiveIndicator(BSGFxDisplayObject& arParentObject,
                                                                             const BSGFxDisplayObject::DisplayObjectInit& arObjectInit)
    : BSGFxShaderFXTarget(arParentObject, arObjectInit),
      GrenadeIcon_mc(*GetChildElement(this, GFxValue(), "GrenadeIcon_mc")),
      CarIcon_mc(*GetChildElement(this, GFxValue(), "CarIcon_mc")),
      MineIcon_mc(*GetChildElement(this, GFxValue(), "MineIcon_mc")),
      Arrow_mc(*GetChildElement(this, GFxValue(), "Arrow_mc"))
{
}
}   // namespace ns_FlashExplosiveIndicators_SingleExplosiveIndicator_ctor

// @f4 0x140b35e50  bsmenu/components/BSGFxDisplayObject.h:72
namespace ns_BSGFxDisplayObject_AddChild_FlashDirectionalHitIndicators {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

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
    // The game's heap for its movie objects.  src: reasoned (the allocation in make_unique_ptr)
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

    // Makes a T from the argument and gives it to the pointer.  src: PC_PDB_2019 (bound name)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);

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

    // Makes a child display object from the init data and adds it to the array; returns the child.
    // src: PC_PDB_2019 (bound name)
    template <class Array, class Init>
    typename Array::value_type::element_type& AddChild(Array& children, const Init& init);
    // BSGFxDisplayObject::SetText  src: PC_PDB_2019 (bound name)
    bool SetText(const char* text);
    uint8_t pad40[0x10];
};

struct ApplyColorUpdateEvent;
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

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef T value_type;

    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t currentCapacity = Allocator::capacity;
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(Allocator::data)[index]) T(item);
        }
        return index;
    }

    T& operator[](uint32_t index) { return static_cast<T*>(Allocator::data)[index]; }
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

// The HUD's hit direction indicators.  src: PC_PDB_2019 (class name)
class FlashDirectionalHitIndicators {
public:
    // One hit's indicator.  src: PC_PDB_2019 (class name); size src: reasoned (the allocation)
    class SingleDirectionalHitIndicator : public BSGFxShaderFXTarget {
    public:
        // src: PC_PDB_2019 (bound name)
        SingleDirectionalHitIndicator(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);

        uint8_t padB0[0x50];
    };
};

// src: PC_PDB_2019 0x140b35e50
template <>
FlashDirectionalHitIndicators::SingleDirectionalHitIndicator& BSGFxDisplayObject::AddChild<BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator> >, BSGFxDisplayObject::DisplayObjectInit>(
    BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator> >& children, const BSGFxDisplayObject::DisplayObjectInit& init)
{
    children.Add(new FlashDirectionalHitIndicators::SingleDirectionalHitIndicator(*this, init));
    return *children[children.size - 1];
}
}   // namespace ns_BSGFxDisplayObject_AddChild_FlashDirectionalHitIndicators

// @f4 0x140b35fd0  bsmenu/components/BSGFxFunctionHandler.h:116
namespace ns_UsesBSGFXFunctionHandler_AddFunction_FlashHitIndicator {
// src: PC_PDB_2019 0x140b35fd0 (Game/Interface/Menus/HUDFlashObjects.cpp)
// UsesBSGFXFunctionHandler::AddFunction<FlashHitIndicator>: wraps a member function of the owner as a named Flash
// callback and keeps it in the handler's function list.

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage (cbuffer)
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence (uiinitFence)

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

namespace Scaleform
{
    namespace GFx
    {
        // src: Scaleform SDK (GFx::Value)
        class Value
        {
        public:
            void* pObjectInterface;   // 00
            int Type;                 // 08
            void* mValue;             // 10
            void* DataAux;            // 18
        };

        // src: Scaleform SDK (GFx::FunctionHandler)
        class FunctionHandler
        {
        public:
            struct Params;
        };
    }
}


class UsesBSGFXFunctionHandler;

// src: PC_PDB_2019 (BSGFxFunctionBase, reduced)
class BSGFxFunctionBase
{
public:
    BSGFxFunctionBase(UsesBSGFXFunctionHandler& arHandler, const BSFixedStringCS& arName,
                      const Scaleform::GFx::Value& arObject);
    virtual ~BSGFxFunctionBase();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& arParams) = 0;

    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory);

    char unk08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSTFunction<T>: calls a member function of its owner)
template <class T>
class BSTFunction : public BSGFxFunctionBase
{
public:
    typedef void (T::*Function)(const Scaleform::GFx::FunctionHandler::Params&);

    BSTFunction(T* apOwner, Function apFunction, const BSFixedStringCS& arName) :
        BSGFxFunctionBase(*apOwner, arName, apOwner->kFlashObject),
        pFunction(apFunction),
        pOwner(apOwner)
    {
    }
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& arParams);

    Function pFunction;   // 20
    T* pOwner;            // 30
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T>
class BSTHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    template <class A>
    void Add(A aArg)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF)
            new (&static_cast<T*>(data)[index]) T(aArg);
    }
};

// src: PC_PDB_2019
class UsesBSGFXFunctionHandler
{
public:
    template <class T>
    void AddFunction(T& arOwner, void (T::*apFunction)(const Scaleform::GFx::FunctionHandler::Params&),
                     const BSFixedStringCS& arFuncName);

    BSTHeapArray<std::unique_ptr<BSGFxFunctionBase> > pFunctionsA;   // 00
};

// src: PC_PDB_2019 (HUD component base: a Flash object that handles Flash callbacks)
class BSGFxObject
{
public:
    virtual ~BSGFxObject();

    Scaleform::GFx::Value kFlashObject;   // 08
};

class HUDComponentBase : public BSGFxObject, public UsesBSGFXFunctionHandler
{
public:
};

class FlashHitIndicator : public HUDComponentBase
{
public:
};

template <class T>
void UsesBSGFXFunctionHandler::AddFunction(T& arOwner, void (T::*pMemberFunc)(const Scaleform::GFx::FunctionHandler::Params&),
                                           const BSFixedStringCS& arFuncName)
{
    BSGFxFunctionBase* pFunction = new BSTFunction<T>(&arOwner, pMemberFunc, arFuncName);
    pFunctionsA.Add(pFunction);
}

template void UsesBSGFXFunctionHandler::AddFunction<FlashHitIndicator>(
    FlashHitIndicator& arOwner, void (FlashHitIndicator::*apFunction)(const Scaleform::GFx::FunctionHandler::Params&),
    const BSFixedStringCS& arFuncName);
}   // namespace ns_UsesBSGFXFunctionHandler_AddFunction_FlashHitIndicator

// @f4 0x140b36670  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_ConditionBoyEvent_dtor {


// src: modding community (Buffout 4 PDB)
class ConditionBoyEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;

template <>
struct BSTValueEventValue<ConditionBoyEvent> {
    typedef uint64_t Type;  // src: reasoned (8 bytes, nothing to destroy)
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource {
public:
    // BSTEventSource<ConditionBoyEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<Event>* sink);
};

namespace BSTGlobalEvent {
// A global event source: an event source that goes away with the data model.  src: modding community (Buffout 4 PDB)
template <class Event>
class EventSource {
public:
    uint8_t pad00[0x10];
    BSTEventSource<Event> source;  // src: reasoned (+0x10)
};
}

// The global source of ConditionBoyEvent, when it exists.  src: reasoned
extern BSTGlobalEvent::EventSource<ConditionBoyEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent;

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTOptional<typename BSTValueEventValue<Event>::Type> optionalValue;
        bool eventReceived;
    };

    ~BSTValueEventSink();

    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// Stops listening to the global source; the held value goes with the object.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSink<ConditionBoyEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent->source.UnregisterSink(this);
    }
}
}   // namespace ns_BSTValueEventSink_ConditionBoyEvent_dtor

// @f4 0x142a84390  game/interface/menus/HUDFlashObjects.cpp:20
namespace ns_init_uVaultBoyConditionDisplayTime {
// src: PC_PDB_2019 0x142a84390: uVaultBoyConditionDisplayTime. One definition, two functions: its dynamic initializer 0x142a84390 and its atexit
// destructor 0x142bcc5d0.
SettingT<INISettingCollection> uVaultBoyConditionDisplayTime("uVaultBoyConditionDisplayTime:Interface", 5000u);
}   // namespace ns_init_uVaultBoyConditionDisplayTime

// @f4 0x142bcc5d0
// src: PC_PDB_2019 0x142a84390: uVaultBoyConditionDisplayTime. One definition, two functions: its dynamic initializer 0x142a84390 and its atexit
// destructor 0x142bcc5d0.
SettingT<INISettingCollection> uVaultBoyConditionDisplayTime("uVaultBoyConditionDisplayTime:Interface", 5000u);
