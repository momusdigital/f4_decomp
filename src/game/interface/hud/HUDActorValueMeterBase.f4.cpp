// Functions of game/interface/hud/HUDActorValueMeterBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSTEventSink.h"
#include "types/ApplyColorUpdateEvent.h"

// @f4 0x140a0db00  game/interface/hud/HUDActorValueMeterBase.cpp:50
#pragma push_macro("SF_INLINE")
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
    // Adds a callback on another movie object.  src: PC_PDB_2019 (bound name)
    template <class T>
    void AddFunction(T& object, void (T::*function)(const Scaleform::GFx::FunctionHandler::Params&), const BSFixedStringCS& name,
                     const Scaleform::GFx::Value& target);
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
    BSFixedString();
    const char* data;
};

// A meter of the HUD.  src: PC_PDB_2019 (class name); layout src: reasoned
class HUDMeter : public HUDComponentBase {
public:
    // src: PC_PDB_2019 (bound name)
    HUDMeter(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName, const HUDModeInitParams& modes);

    uint8_t padF8[0xB0];
    BSGFxShaderFXTarget MeterBar_mc;   // +1A8  src: reasoned
    uint8_t pad258[0xD8];
};

class ActorValueInfo;
// A HUD meter of one actor value.  src: PC_PDB_2019 (class name, base and field names)
class HUDActorValueMeterBase : public HUDMeter {
public:
    // src: PC_PDB_2019 (bound name)
    HUDActorValueMeterBase(const ActorValueInfo& info, const Scaleform::GFx::Value& arFlashObject, const char* apMemberName,
                           const HUDModeInitParams& modes);
    virtual ~HUDActorValueMeterBase();

protected:
    // src: PC_PDB_2019 (bound names)
    void onBarFlashedDark(const Scaleform::GFx::FunctionHandler::Params& params);
    void onBarFlashedBright(const Scaleform::GFx::FunctionHandler::Params& params);
    // The movie's call when the bar stops flashing.  src: reasoned
    void onBarFlashingDone(const Scaleform::GFx::FunctionHandler::Params& params);

public:
    BSGFxShaderFXTarget MeterBarInternal_mc;   // +330
    BSFixedString BarFlashStartSound;          // +3E0
    BSFixedString BarFlashedBrightSound;       // +3E8
    BSFixedString BarFlashedDarkSound;         // +3F0
    const ActorValueInfo* pActorValue;         // +3F8
    bool MeterBarFlashing;                     // +400
};

// Builds a HUD meter of one actor value: the inner bar, its sound names and actor value, and the bar's three flash
// callbacks.
// src: PC_PDB_2019 0x140a0db00
HUDActorValueMeterBase::HUDActorValueMeterBase(const ActorValueInfo& arInfo, const Scaleform::GFx::Value& arFlashObject,
                                               const char* apMemberName, const HUDModeInitParams& arInitParams)
    : HUDMeter(arFlashObject, apMemberName, arInitParams),
      MeterBarInternal_mc(MeterBar_mc.GetMember("MeterBarInternal_mc")),
      pActorValue(&arInfo),
      MeterBarFlashing(false)
{
    AddFunction(*this, &HUDActorValueMeterBase::onBarFlashedDark, BSFixedStringCS("onBarFlashedDark"), MeterBarInternal_mc);
    AddFunction(*this, &HUDActorValueMeterBase::onBarFlashedBright, BSFixedStringCS("onBarFlashedBright"), MeterBarInternal_mc);
    AddFunction(*this, &HUDActorValueMeterBase::onBarFlashingDone, BSFixedStringCS("onBarFlashingDone"), MeterBarInternal_mc);
}
#pragma pop_macro("SF_INLINE")
