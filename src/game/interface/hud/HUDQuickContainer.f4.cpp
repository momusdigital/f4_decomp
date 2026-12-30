// Functions of game/interface/hud/HUDQuickContainer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <type_traits>
#include <memory>
#include <intrin.h>
#include "Setting.h"
#include "shared/UsesBSGFXFunctionHandler.h"
#include "BSTEventSink.h"
#include "types/InventoryItemDisplayData.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/BSGFxFunctionBase.h"
#include "types/ApplyColorUpdateEvent.h"

// @f4 0x140a8a090  game/interface/hud/HUDQuickContainer.cpp:40
#pragma push_macro("SF_INLINE")
namespace ns_HUDQuickContainer_ctor {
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

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480
    void CreateObject(Value* value, const char* className, const Value* args, unsigned int argCount);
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
    uint32_t Add(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != uint32_t(-1)) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
};


// A movie object the game holds.  src: PC_PDB_2019 (class name, bases and size)
class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    // src: PC_PDB_2019 (bound names)
    BSGFxObject(const Scaleform::GFx::Value& value);
    Scaleform::GFx::Value GetMember(const char* name) const;
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    Scaleform::GFx::Movie& GetParentMovie();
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

// The HUD's modes.  src: PC_PDB_2019 (namespace name)
namespace nsHUDModes {
    // nsHUDModes::QActivatePromptModesA  // src: PC_PDB_2019 0x140a4fb10
    const HUDModeInitParams& QActivatePromptModesA();
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);

// A BSTArray block with room for N bytes inside the array itself.  src: PC_PDB_2019 (class name); layout src:
// modding community (CommonLibF4: the local flag in the capacity's top bit)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator() : capacityAndFlags(0x80000000) {}
    uint32_t capacityAndFlags;
    union {
        void* heapBuffer;
        uint8_t localBuffer[N];
    };
};
// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() { BSTArrayBase_ctor(&base); }
    // src: PC_PDB_2019 (bound name)
    template <class U>
    uint32_t Add(U item);

    Allocator allocator;
    BSTArrayBase base;
};

// The bar of button hints of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned
class ButtonHintBar : public BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    ButtonHintBar(const Scaleform::GFx::Value& value);
    uint8_t padB0[0x28];
};
// One button hint of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned
class ButtonHintData {
public:
    // src: PC_PDB_2019 (bound name)
    ButtonHintData(const Scaleform::GFx::Value& value);
    uint8_t pad00[0x98];
};

// Receives the events of one kind and keeps the latest value.  src: PC_PDB_2019 (class name)
template <class T>
class BSTValueEventSink {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSink();
    uint8_t pad00[0xD8];
};
class QuickContainerStateEvent;
class ControlsRemappedEvent;

// The HUD's quick container: the list shown when the player looks at a container.  src: PC_PDB_2019 (class name,
// base and field names)
class HUDQuickContainer : public HUDComponentBase {
public:
    // src: PC_PDB_2019 (bound name)
    HUDQuickContainer(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName);
    virtual ~HUDQuickContainer();

private:
    // src: PC_PDB_2019 (bound name)
    void RefreshRolloverIconsFromMappings();

public:
    BSGFxShaderFXTarget ListHeaderAndBracket_mc;                                  // +F8
    BSGFxShaderFXTarget BracketPairHolder_mc;                                     // +1A8
    BSGFxShaderFXTarget ListItems_mc;                                             // +258
    ButtonHintBar ButtonHintbar_mc;                                               // +308
    BSGFxObject ItemDataA;                                                        // +3E0
    ButtonHintData AButton;                                                       // +418
    ButtonHintData XButton;                                                       // +4B0
    ButtonHintData YButton;                                                       // +548
    // BSTSmallArray<BSGFxObject,5>: the BSTArray its Add is bound under.
    BSTArray<BSGFxObject, BSTSmallArrayHeapAllocator<0x118> > ItemDataPoolA;       // +5E0
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerState;              // +708
    BSTValueEventSink<ControlsRemappedEvent> ControllerRemappedEvent;             // +7E0
};

// Builds the HUD's quick container: its movie objects and button hints, the value events, and five item objects
// made in the movie; then sets the button icons.
// src: PC_PDB_2019 0x140a8a090
HUDQuickContainer::HUDQuickContainer(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QActivatePromptModesA()),
      ListHeaderAndBracket_mc(GetMember("ListHeaderAndBracket_mc")),
      BracketPairHolder_mc(GetMemberObjectByPath("ListHeaderAndBracket_mc.BracketPairHolder_mc")),
      ListItems_mc(GetMember("ListItems_mc")),
      ButtonHintbar_mc(GetMember("ButtonHintBar_mc")),
      ItemDataA(GetMember("ItemDataA")),
      AButton(GetMember("AButton")),
      XButton(GetMember("XButton")),
      YButton(GetMember("YButton"))
{
    ShaderFXObjectsA.push_back(&ListHeaderAndBracket_mc);
    ShaderFXObjectsA.push_back(&BracketPairHolder_mc);
    ShaderFXObjectsA.push_back(&ListItems_mc);
    ShaderFXObjectsA.Add(&ButtonHintbar_mc);
    Scaleform::GFx::Movie& movie = GetParentMovie();
    for (int i = 0; i < 5; ++i) {
        Scaleform::GFx::Value gfxNewValue;
        movie.CreateObject(&gfxNewValue, "QuickContainerItemData", 0, 0);
        ItemDataPoolA.Add(gfxNewValue);
    }
    RefreshRolloverIconsFromMappings();
}
}   // namespace ns_HUDQuickContainer_ctor
#pragma pop_macro("SF_INLINE")

// @f4 0x140a8a670  game/interface/hud/HUDQuickContainer.cpp:65
namespace ns_HUDQuickContainer_UpdateDisplayObject {
class BSFixedString {
public:
    ~BSFixedString();
private:
    const char* data;
};

class BSFixedStringCS {
public:
    ~BSFixedStringCS();
private:
    const char* data;
};

class SmallArr {
public:
    ~SmallArr() { Clear(); }
    void Clear();
private:
    unsigned int capacity;
    void* inlineStorage[15];
    unsigned int size;
};

// src: reasoned layout of the quick-container snapshot
struct QuickContainerStateData {
    SmallArr items;
    unsigned int itemListState[2];
    BSFixedStringCS activateButtonText;
    BSFixedString containerName;
    BSFixedStringCS transferButtonText;
    unsigned int selectedIndex;
    unsigned int interactionMode;
    bool interactionFlags[8];
};

struct CopyObject : QuickContainerStateData {
    CopyObject(const CopyObject&);
};

template <class T>
class BSTOptional {
public:
    BSTOptional(const BSTOptional& other) : hasValue(false) {
        if (other.hasValue) {
            new (&storage) T(other.Get());
            hasValue = true;
        }
    }

    ~BSTOptional() {
        if (hasValue) {
            reinterpret_cast<T*>(&storage)->~T();
        }
    }

    bool HasValue() const { return hasValue; }
    const T& Get() const { return *reinterpret_cast<const T*>(&storage); }

private:
    typename std::aligned_storage<sizeof(T), __alignof(T)>::type storage;
    bool hasValue;
};

class QuickContainerEventState {
public:
    struct Snapshot {
        BSTOptional<CopyObject> value;
        bool eventReceived;
    };

    Snapshot Consume() {
        BSAutoLock<BSSpinLock> guard(lock);
        Snapshot result = data;
        data.eventReceived = false;
        return result;
    }

private:
    virtual void ReceiveEvent();
    Snapshot data;
    BSSpinLock lock;
};

class RolloverMappingsEventState {
public:
    struct Snapshot {
        BSTOptional<bool> value;
        bool eventReceived;
    };

    Snapshot Consume() {
        BSAutoLock<BSSpinLock> guard(lock);
        Snapshot result = data;
        data.eventReceived = false;
        return result;
    }

private:
    virtual void ReceiveEvent();
    Snapshot data;
    BSSpinLock lock;
};

class HUDComponentBase {
public:
    virtual void UpdateDisplayObject();
private:
    unsigned char componentState[0x2B8];
};

class HUDQuickContainer : public HUDComponentBase {
private:
    virtual void UpdateDisplayObject();
    void PopulateItemList(const QuickContainerStateData&);
    void RefreshRolloverIconsFromMappings();
    unsigned char quickContainerState[0x448];
    QuickContainerEventState containerEvents;
    RolloverMappingsEventState rolloverEvents;
};

void HUDComponentBase_EnableWidgetDisplay(HUDComponentBase*); // Request the component be shown.
void HUDComponentBase_DisableWidgetDisplay(HUDComponentBase*); // Request the component be hidden.

// src: PC_PDB_2019 0x140a8a670
void HUDQuickContainer::UpdateDisplayObject() {
    const auto copyEvent = containerEvents.Consume();
    if (copyEvent.eventReceived) {
        if (copyEvent.value.HasValue()) {
            const CopyObject currentState(copyEvent.value.Get());
            HUDComponentBase_EnableWidgetDisplay(this);
            PopulateItemList(currentState);
        } else {
            HUDComponentBase_DisableWidgetDisplay(this);
        }
    }
    const auto mappings = rolloverEvents.Consume();
    if (mappings.eventReceived) {
        RefreshRolloverIconsFromMappings();
    }
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace ns_HUDQuickContainer_UpdateDisplayObject

// @f4 0x140a8a830  game/interface/hud/HUDQuickContainer.cpp:137
namespace ns_HUDQuickContainer_SetColor {
class BSFixedString {
public:
    ~BSFixedString();

private:
    const char* data;
};

class BSFixedStringCS {
public:
    ~BSFixedStringCS();

private:
    const char* data;
};

class InventoryItemDisplayData;

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
    unsigned int capacity;
    void* inlineStorage[Bytes / sizeof(void*)];
};

template <class T, class Allocator>
class BSTArray : public Allocator {
public:
    ~BSTArray();

private:
    unsigned int size;
};

struct QuickContainerStateData {
    QuickContainerStateData(const QuickContainerStateData&);
    bool IsStealingMode() const;

    BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> > items;
    unsigned int itemListState[2];
    BSFixedStringCS activateButtonText;
    BSFixedString containerName;
    BSFixedStringCS transferButtonText;
    unsigned int selectedIndex;
    unsigned int interactionMode;
    bool interactionFlags[8];
};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}

    BSTOptional(const BSTOptional& other) : hasValue(false) {
        if (other.hasValue) {
            new (&storage) T(other.Get());
            hasValue = true;
        }
    }

    ~BSTOptional() {
        if (hasValue) {
            reinterpret_cast<T*>(&storage)->~T();
        }
    }

    bool HasValue() const { return hasValue; }
    const T& Get() const { return *reinterpret_cast<const T*>(&storage); }

private:
    typename std::aligned_storage<sizeof(T), __alignof(T)>::type storage;
    bool hasValue;
};

class QuickContainerStateEvent {
public:
    typedef QuickContainerStateData ValueType;
};

template <class Event>
class BSTValueEventSink {
public:
    class BSTEventValueData {
    public:
        BSTOptional<typename Event::ValueType> value;
        bool eventReceived;
    };

    BSTEventValueData CopyEventData() const {
        BSAutoLock<BSSpinLock> guard(lock);
        return eventData;
    }

private:
    void* vtable;
    BSTEventValueData eventData;
    mutable BSSpinLock lock;
};


class ButtonHintBar : public BSGFxShaderFXTarget {
    void* buttonBarState[5];
};

class HUDQuickContainer {
    virtual void SetColor();

    unsigned char hudBase[0xF8 - sizeof(void*)];
    BSGFxShaderFXTarget ListHeaderAndBracket_mc;
    BSGFxShaderFXTarget BracketPairHolder_mc;
    BSGFxShaderFXTarget ListItems_mc;
    ButtonHintBar ButtonHintbar_mc;
    unsigned char ItemDataA[0x38];
    unsigned char AButton[0x98];
    unsigned char XButton[0x98];
    unsigned char YButton[0x98];
    unsigned char ItemDataPoolA[0x128];
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerState;
};

// src: PC_PDB_2019 0x140a8a830
void HUDQuickContainer::SetColor() {
    bool stealing = false;
    const auto copyEvent = QuickContainerState.CopyEventData();
    if (copyEvent.value.HasValue()) {
        stealing = copyEvent.value.Get().IsStealingMode();
    }

    ListHeaderAndBracket_mc.SetToHUDColor(false);
    ListItems_mc.SetToHUDColor(stealing);
    ButtonHintbar_mc.SetToHUDColor(false);
}
}   // namespace ns_HUDQuickContainer_SetColor

// @f4 0x140a8b020  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSGFxObject {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<280> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_280_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

namespace Scaleform {
namespace GFx {

// A user-interface value: an interface, a type whose bit 6 marks managed data, the data and one more field.
// src: f4decomp_symbols.json (Scaleform::GFx::Value::ObjectInterface)
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectAddRef(Value* val, void* pobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value(const Value& src) : pObjectInterface(nullptr), Type(src.Type), pData(src.pData), DataAux(src.DataAux)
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
        Type = 0;
    }

    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = nullptr;
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};

}
}

// A user-interface object built on a value.  src: f4decomp_symbols.json (BSGFxObject)
class BSGFxObject {
public:
    BSGFxObject(const Scaleform::GFx::Value& arValue);

    Scaleform::GFx::Value value;
    void* pFunctionsA_pBuffer;
    void* unk28;
    void* unk30;
};

// The bytes of one BSGFxObject, as the local storage holds them.
struct Unknown_Slot {
    void* unk00;
    uint32_t unk08;
    void* unk10;
    uint64_t unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

// The allocator of a BSTSmallArray with 280 bytes of local storage: the top bit of the capacity says the items sit
// in the local storage.  src: RTTI (BSTSmallArrayHeapAllocator<280>)
struct Unknown_Allocator {
    uint32_t capacity;
    union {
        void* data;
        Unknown_Slot local[5];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<280> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// A BSTArray<BSGFxObject, BSTSmallArrayHeapAllocator<280> >.
struct Unknown_Array {
    BSGFxObject* Data()
    {
        BSGFxObject* items;
        if (allocator.capacity & 0x80000000) {
            items = reinterpret_cast<BSGFxObject*>(allocator.local);
        } else {
            items = static_cast<BSGFxObject*>(allocator.data);
        }
        return items;
    }

    uint32_t BSTArray_Add_BSGFxObject(Scaleform::GFx::Value aP0);

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// Appends an object built on the value; returns its index, or -1 when there is no room.  src: PC_PDB_2019 0x140a8b020
uint32_t Unknown_Array::BSTArray_Add_BSGFxObject(Scaleform::GFx::Value aP0)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_280_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, sizeof(BSGFxObject));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        Scaleform::GFx::Value value(aP0);
        new (&Data()[index]) BSGFxObject(value);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSGFxObject

// @f4 0x140a8b700  bsmenu/components/BSGFxObject.h:163
namespace ns_BSGFxObject_InvokeT_int {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VTC_ManagedBit = 0x40
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// A Scaleform object the game holds.  src: modding community (Buffout 4 PDB)
class BSGFxObject {
public:
    // BSGFxObject::Invoke  // src: modding community (Buffout 4 PDB)
    bool Invoke(const char* name, Scaleform::GFx::Value* result, Scaleform::GFx::Value* args, uint32_t count);

    // BSGFxObject::InvokeT<int32_t>  // src: modding community (Buffout 4 PDB)
    void InvokeT(const char* name, int32_t arg);
};

// Calls a function of the object with one argument and no result.  src: modding community (Buffout 4 PDB)
void BSGFxObject::InvokeT(const char* apMemberName, int32_t aArg0)
{
    Scaleform::GFx::Value pargsA(aArg0);
    Invoke(apMemberName, 0, &pargsA, 1);
}
}   // namespace ns_BSGFxObject_InvokeT_int

// @f4 0x140a8c2a0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_ControlsRemappedEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ControlsRemappedEvent;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent;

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
    class EventSource<BSTValueRequestEvent<ControlsRemappedEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<ControlsRemappedEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_ControlsRemappedEvent

// @f4 0x140a8c350  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_QuickContainerStateEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class QuickContainerStateEvent;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent;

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
    class EventSource<BSTValueRequestEvent<QuickContainerStateEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<QuickContainerStateEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_QuickContainerStateEvent

// @f4 0x140a8c400  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ControlsRemappedEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ControlsRemappedEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ControlsRemappedEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent;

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
    class EventSource<ControlsRemappedEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ControlsRemappedEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent = static_cast<BSTGlobalEvent::EventSource<ControlsRemappedEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ControlsRemappedEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ControlsRemappedEvent_ctor

// @f4 0x140a8c4b0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_QuickContainerStateEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class QuickContainerStateEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<QuickContainerStateEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent;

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
    class EventSource<QuickContainerStateEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<QuickContainerStateEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent = static_cast<BSTGlobalEvent::EventSource<QuickContainerStateEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<QuickContainerStateEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_QuickContainerStateEvent_ctor

// @f4 0x140a8cca0  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_QuickContainerStateEvent_dtor {
// src: RTTI (vtable symbols BSTValueEventSink<QuickContainerStateEvent> and
// BSTEventSink<QuickContainerStateEvent>)

class QuickContainerStateEvent;

template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}
	virtual int ReceiveEvent(T* evn, void* source) = 0;
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
	virtual ~BSTValueEventSink();

	T m_value;
};

class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct Unk90
{
	uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
	uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
	uint64_t unk80, unk88;
};

struct Unk8
{
	uint64_t unk00;
};

struct Unk18
{
	uint64_t unk00, unk08, unk10;
};

void BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(void* object);
void BSFixedStringCS_dtor(void* object);
void BSTEventSource_QuickContainerStateEvent_UnregisterSink(void* source, void* sink);

class QuickContainerStateEvent
{
public:
	~QuickContainerStateEvent()
	{
		if (m_flag)
		{
			BSFixedStringCS_dtor(&m_c);
			((BSFixedString&)m_s).~BSFixedString();
			BSFixedStringCS_dtor(&m_b);
			BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(&m_a);
			m_flag = false;
		}
	}

	Unk90 m_a;
	Unk8 m_b;
	Unk8 m_s;
	Unk18 m_c;
	bool m_flag;
};

struct GlobalEventSource
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
};

extern GlobalEventSource* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent;

template <class T>
BSTValueEventSink<T>::~BSTValueEventSink()
{
	if (BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent)
		BSTEventSource_QuickContainerStateEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent->unk10, this);
}

template class BSTValueEventSink<QuickContainerStateEvent>;
}   // namespace ns_BSTValueEventSink_QuickContainerStateEvent_dtor

// @f4 0x140a8d4c0
namespace ns_BSGFxObject_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140a8d4c0
// Game/Interface/HUD/HUDQuickContainer.cpp: BSGFxObject::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    enum ValueTypeControl
    {
        VTC_ManagedBit = 0x40
    };

    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* val, void* pobj);
    };

    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = 0;
    }

    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    unsigned int Type;
    void* mValue;
    void* DataAux;
};
}
}


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();
};

// Keeps the function handlers registered for a Scaleform object alive.
class UsesBSGFXFunctionHandler
{
public:
    BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> kFunctionHandlers;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler
{
};

void* BSGFxObject_scalar_deleting_dtor(BSGFxObject* pObject, unsigned int uiFlags)
{
    pObject->~BSGFxObject();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pObject, false);
    return pObject;
}
}   // namespace ns_BSGFxObject_scalar_deleting_dtor

// @f4 0x140a8dc10  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_QuickContainerStateEvent_CopyEventData_CopyEventDataAction {
template <class T>
class BSTOptional {
public:
    BSTOptional() : bHasValue(false) {}
    BSTOptional(const BSTOptional& arOther) : bHasValue(false)
    {
        if (arOther.bHasValue) {
            new (acStorage) T(arOther.Get());
            bHasValue = true;
        }
    }
    ~BSTOptional() { Reset(); }

    const T& Get() const { return *reinterpret_cast<const T*>(acStorage); }
    T& Get() { return *reinterpret_cast<T*>(acStorage); }
    void Reset()
    {
        if (bHasValue) {
            Get().~T();
            bHasValue = false;
        }
    }

    typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type acStorage[1];
    bool bHasValue;
};

void BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(void* apArray);

class QuickContainerItemArray {
public:
    ~QuickContainerItemArray() { BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(this); }

    uint64_t auiData[0x12];
};

class BSFixedString {
public:
    ~BSFixedString();

    void* pData;
};

class BSFixedStringCS {
public:
    ~BSFixedStringCS();

    void* pData;
};

struct CopyObject {
    CopyObject(const CopyObject& arOther);

    QuickContainerItemArray kItems;   // +0x00
    BSFixedStringCS kString90;
    BSFixedString kString98;
    BSFixedStringCS kStringA0;
    uint64_t uiDataA8;
    uint64_t uiDataB0;
};

class QuickContainerStateEvent {
public:
    CopyObject kData;
};

enum CopyEventDataAction {
    kCopyEventData_ClearChanged = 1,
    kCopyEventData_ClearEvent = 2
};


template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    class BSTEventValueData {
    public:
        BSTEventValueData(const BSTOptional<Event>& arEvent, bool abChanged) : optEvent(arEvent), bChanged(abChanged) {}

        BSTOptional<Event> optEvent;
        bool bChanged;
    };

    BSTEventValueData CopyEventData(CopyEventDataAction aeAction);

    BSTEventValueData kEventData;
    BSSpinLock kLock;
};

// src: shared symbols (mangled name)
template <>
BSTValueEventSink<QuickContainerStateEvent>::BSTEventValueData BSTValueEventSink<QuickContainerStateEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> kAutoLock(kLock);
    BSTEventValueData kData(kEventData);
    if (0 != (eActionFlag & kCopyEventData_ClearChanged))
        kEventData.bChanged = false;
    if (0 != (eActionFlag & kCopyEventData_ClearEvent))
        kEventData.optEvent.Reset();
    return kData;
}
}   // namespace ns_BSTValueEventSink_QuickContainerStateEvent_CopyEventData_CopyEventDataAction

// @f4 0x140a8e940  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_QuickContainerStateEvent_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        BSSpinLock_Lock(lock, 0);
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};


struct PendingList;
void BSTOptional_QuickContainerStateData_operator_assign(PendingList* list, void* item);

struct PendingQueue {
    void BSTValueEventSink_QuickContainerStateEvent_OnEventReceived(void* item);

    uint64_t unk00;
    uint8_t list[0xc0];
    bool dirty;
    uint8_t unkc9[7];
    BSSpinLock lock;
};

// Queues the item under the lock.
void PendingQueue::BSTValueEventSink_QuickContainerStateEvent_OnEventReceived(void* arRHS) {
    BSAutoLock guard(&lock);
    BSTOptional_QuickContainerStateData_operator_assign(reinterpret_cast<PendingList*>(list), arRHS);
    dirty = true;
}
}   // namespace ns_BSTValueEventSink_QuickContainerStateEvent_OnEventReceived

// @f4 0x142a80940  game/interface/hud/HUDQuickContainer.cpp:25
namespace ns_init_bAutoSizeQuickContainer {
// src: PC_PDB_2019 0x142a80940: bAutoSizeQuickContainer. One definition, two functions: its dynamic initializer 0x142a80940 and its atexit
// destructor 0x142bcaa50.
SettingT<INISettingCollection> bAutoSizeQuickContainer("bAutoSizeQuickContainer:Interface", false);
}   // namespace ns_init_bAutoSizeQuickContainer

// @f4 0x142bcaa50
// src: PC_PDB_2019 0x142a80940: bAutoSizeQuickContainer. One definition, two functions: its dynamic initializer 0x142a80940 and its atexit
// destructor 0x142bcaa50.
SettingT<INISettingCollection> bAutoSizeQuickContainer("bAutoSizeQuickContainer:Interface", false);
