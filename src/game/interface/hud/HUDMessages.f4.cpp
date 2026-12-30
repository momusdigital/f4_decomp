// Functions of game/interface/hud/HUDMessages in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BSTOptional.h"
#include "shared/UsesBSGFXFunctionHandler.h"
#include "BSTSingletonSDM.h"
#include "shared/BSTValueEvent.h"
#include "BSTEventSink.h"
#include "shared/HasHUDMessagesEvent.h"
#include "shared/CanDisplayNextHUDMessage.h"
#include "BSTEventSource.h"
#include "shared/BSTValueRequestEvent.h"
#include "types/HUDModeInitParams.h"
#include "types/HUDQuestVaultBoySwfName.h"
#include "types/ShowingFeaturedItemVaultBoyEvent.h"
#include "types/ApplyColorUpdateEvent.h"
#include "types/HUDMessageDisplayDataEvent.h"

// @f4 0x140a3dae0  game/interface/hud/HUDMessages.cpp:28
#pragma push_macro("SF_INLINE")
namespace ns_HUDMessages_ctor {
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
    // HUDComponentBase::DisableWidgetDisplay  // src: PC_PDB_2019 0x140a22ce0
    void DisableWidgetDisplay();

    uint8_t padB0[0x48];
};

// The alpha of the shaded objects.  src: reasoned
extern float real_3f800000;

// The HUD's modes.  src: PC_PDB_2019 (namespace name)
namespace nsHUDModes {
    // src: PC_PDB_2019 (bound name)
    const HUDModeInitParams& QMessagesModesA();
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

struct ClearHUDMessagesEvent;
// The clear-messages event's source, made on first use, and its storage.  src: PC_PDB_2019 (pinstanceS, cBuffer)
extern BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>* BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_ClearHUDMessagesEvent[];
// The clear-messages event's source.  src: reasoned (made in place on first use)
__forceinline BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>* GetClearHUDMessagesEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent) {
        BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_ClearHUDMessagesEvent) BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->eventSources);
    }
    return BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent;
}

// Sends value events of one kind.  src: PC_PDB_2019 (class name)
template <class T>
class BSTValueEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSource();
    uint8_t pad00[0x18];
};
// Receives the events of one kind and keeps the latest value.  src: PC_PDB_2019 (class name)
template <class T>
class BSTValueEventSink {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSink();
    uint8_t pad00[0x28];
};
// The sink of the HUD message display events: BSTValueEventSink<HUDMessageDisplayDataEvent>, under the name the
// symbols bind its constructor to.  src: PC_PDB_2019 (class name)
class BSTValueEventSink_HUDMessageDisplayDataEvent {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSink_HUDMessageDisplayDataEvent();
    uint8_t pad00[0x38];
};

// The HUD's messages.  src: PC_PDB_2019 (class name, bases and field names)
class HUDMessages : public HUDComponentBase, public BSTEventSink<ClearHUDMessagesEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    HUDMessages(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName);
    virtual ~HUDMessages();

    BSGFxObject MessageArray;                                                      // +100
    BSTValueEventSource<HasHUDMessagesEvent> HasHUDMessages;                       // +138
    BSTValueEventSource<CanDisplayNextHUDMessage> CanShowNextMessage;              // +150
    BSTValueEventSink<HUDQuestVaultBoySwfName> QuestVaultBoySwfName;               // +168
    BSTValueEventSink_HUDMessageDisplayDataEvent NextMessageData;                  // +190
    BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy;  // +1C8
};

// Builds the HUD's messages with their HUD modes: the message list, the value events, and the clear event; then
// hides it.
// src: PC_PDB_2019 0x140a3dae0
HUDMessages::HUDMessages(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QMessagesModesA()), MessageArray(GetMember("MessageArray"))
{
    GetClearHUDMessagesEventSource()->source.RegisterSink(this);
    DisableWidgetDisplay();
}
}   // namespace ns_HUDMessages_ctor
#pragma pop_macro("SF_INLINE")

// @f4 0x140a3e060  game/interface/hud/HUDMessages.cpp:81
namespace ns_HUDMessages_ProcessEvent {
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
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetElement(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetUndefined()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetElement(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// A Scaleform object the game holds.  src: modding community (Buffout 4 PDB)
class BSGFxObject : public Scaleform::GFx::Value {
public:
    // BSGFxObject::Invoke  // src: modding community (Buffout 4 PDB)
    bool Invoke(const char* name, Scaleform::GFx::Value* result, Scaleform::GFx::Value* args, uint32_t count);
    // BSGFxObject::ClearElements  // src: modding community (Buffout 4 PDB)
    void ClearElements();
};

// Sent to clear the HUD's messages.  src: RTTI
class ClearHUDMessagesEvent;


// What a sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue,
    BSEventNotifyControl_Stop
};

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// A part of the HUD.  src: RTTI
class HUDComponentBase {
public:
    virtual ~HUDComponentBase();

    // HUDComponentBase::DisableWidgetDisplay  // src: modding community (Buffout 4 PDB)
    void DisableWidgetDisplay();

    BSGFxObject object;  // src: reasoned (+0x8)
    uint8_t pad028[0xd0];  // src: reasoned (the size is 0xf8)
};

// The HUD's message list.  src: RTTI
class HUDMessages : public HUDComponentBase, public BSTEventSink<ClearHUDMessagesEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const ClearHUDMessagesEvent& event, BSTEventSource<ClearHUDMessagesEvent>* source);

    BSGFxObject messages;  // src: reasoned (+0x100)
};

// Hides the widget and removes every message.
BSEventNotifyControl HUDMessages::ProcessEvent(const ClearHUDMessagesEvent&, BSTEventSource<ClearHUDMessagesEvent>*)
{
    DisableWidgetDisplay();
    messages.ClearElements();
    Scaleform::GFx::Value arg(false);
    object.Invoke("RemoveMessages", 0, &arg, 1);
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_HUDMessages_ProcessEvent

// @f4 0x140a3e0f0  game/interface/hud/HUDMessages.cpp:39
namespace ns_HUDMessages_AddQueuedMessage {
// src: PC_PDB_2019 0x140a3e0f0

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* QString() const;
    const char* data;
};

class BSFixedStringCS {
public:
    ~BSFixedStringCS();
    const char* data;
};

void BSTArray_dtor_BSGFxFunctionBase(void* array);   // BSTArray<unique_ptr<BSGFxFunctionBase>>::~BSTArray

namespace UIUtils {
void PlayMenuSound(const char* sound);
}

namespace Scaleform {
namespace GFx {
class Movie;
class Value {
public:
    enum ValueType { VT_Boolean = 2, VT_String = 6 };
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* data);
    };

    Value(const char* s) : pObjectInterface(0), Type(VT_String) { mValue.pString = s; }
    Value(bool b) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = b; }
    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = 0;
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }

    union ValueUnion {
        const char* pString;
        bool BValue;
        void* pData;
    };

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}
}

class NamedValue {
public:
    NamedValue(const char* name, void* data, unsigned int count);
    BSFixedStringCS name;
    void* data;
    unsigned int count;
};

class BSGFxObject : public Scaleform::GFx::Value {
public:
    struct BSGFxObjectInit : public NamedValue {
        BSGFxObjectInit(const char* name, Scaleform::GFx::Value* data, unsigned int count) : NamedValue(name, data, count) {}
    };

    BSGFxObject(Scaleform::GFx::Movie& movie, const BSGFxObjectInit& init);
    ~BSGFxObject() { BSTArray_dtor_BSGFxFunctionBase(&functions); }
    unsigned int GetArraySize() const;
    void PushBack(const Scaleform::GFx::Value& value);
    Scaleform::GFx::Movie& GetParentMovie();

    unsigned char functions[0x18];
};

class BSGFxDisplayObject {
public:
    virtual void Slot0();

    BSGFxObject object;
    BSGFxDisplayObject* pParentDisplayObject;
    uint64_t InitialState;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject {
public:
    virtual void AppendShaderFXInfos();
    unsigned char pad[0xb0 - 0x50];
};

class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    virtual void ProcessHUDMessage();
    unsigned char pad2[0xf8 - 0xb0];
};


class ClearHUDMessagesEvent;
class HUDQuestVaultBoySwfName;
class ShowingFeaturedItemVaultBoyEvent;

struct HUDMessageDisplayData {
    HUDMessageDisplayData(const HUDMessageDisplayData& other)
        : messageText(other.messageText), soundName(other.soundName), flag0(other.flag0), flag1(other.flag1), flag2(other.flag2) {}

    BSFixedString messageText;
    BSFixedString soundName;
    bool flag0;
    bool flag1;
    bool flag2;
};

struct HUDMessageDisplayDataEvent;

template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& other) : hasValue(false) {
        if (other.hasValue) {
            new (buffer) T(other.Get());
            hasValue = true;
        }
    }
    ~BSTOptional() {
        if (hasValue)
            Get().~T();
    }
    T& Get() { return *reinterpret_cast<T*>(buffer); }
    const T& Get() const { return *reinterpret_cast<const T*>(buffer); }

    uint64_t buffer[(sizeof(T) + 7) / 8];
    bool hasValue;
};

struct HUDMessageEventData {
    BSTOptional<HUDMessageDisplayData> Data;
    bool EventReceived;
};

template <class T>
class BSTValueEventSink {
public:
    virtual void SinkSlot0();
    __forceinline HUDMessageEventData GetEventData() {
        BSAutoLock<BSSpinLock> lock(DataLock);
        HUDMessageEventData data(EventDataStruct);
        EventDataStruct.EventReceived = false;
        return data;
    }

    HUDMessageEventData EventDataStruct;
    BSSpinLock DataLock;
};

template <class T>
class BSTValueEventSource {
public:
    virtual void SourceSlot0();
    bool value;
    bool hasValue;
    unsigned char pad[2];
    BSSpinLock DataLock;
};

template <class T>
class BSTValueEventSinkPad {
public:
    virtual void SinkSlot0();
    unsigned char pad[0x20];
};

template <class T>
class BSTValueEventSinkSmall {
public:
    virtual void SinkSlot0();
    unsigned char pad[0x10];
};

class HUDMessages : public HUDComponentBase, public BSTEventSink<ClearHUDMessagesEvent> {
    void AddQueuedMessage();

public:
    BSGFxObject MessageArray;
    BSTValueEventSource<HasHUDMessagesEvent> HasHUDMessages;
    BSTValueEventSource<CanDisplayNextHUDMessage> CanShowNextMessage;
    BSTValueEventSinkPad<HUDQuestVaultBoySwfName> QuestVaultBoySwfName;
    BSTValueEventSink<HUDMessageDisplayDataEvent> NextMessageData;
    BSTValueEventSinkSmall<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy;
};

void HUDMessages::AddQueuedMessage() {
    if (MessageArray.GetArraySize() == 0) {
        HUDMessageEventData nextMessage = NextMessageData.GetEventData();
        if (nextMessage.EventReceived && nextMessage.Data.hasValue) {
            const HUDMessageDisplayData& data = nextMessage.Data.Get();
            Scaleform::GFx::Value initParams[3] = { data.messageText.QString(), data.flag1, data.flag2 };
            BSGFxObject::BSGFxObjectInit initObj("HUDMessageItemData", initParams, 3);
            BSGFxObject newData(object.GetParentMovie(), initObj);
            MessageArray.PushBack(newData);
            UIUtils::PlayMenuSound(data.soundName.QString());
        }
    }
}
}   // namespace ns_HUDMessages_AddQueuedMessage

// @f4 0x140a3f310  bsmenu/components/BSGFxObject.h:163
namespace ns_BSGFxObject_InvokeT_bool {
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

    // BSGFxObject::InvokeT<bool>  // src: modding community (Buffout 4 PDB)
    void InvokeT(const char* name, bool arg);
};

// Calls a function of the object with one argument and no result.  src: modding community (Buffout 4 PDB)
void BSGFxObject::InvokeT(const char* apMemberName, bool aArg0)
{
    Scaleform::GFx::Value pargsA(aArg0);
    Invoke(apMemberName, 0, &pargsA, 1);
}
}   // namespace ns_BSGFxObject_InvokeT_bool

// @f4 0x140a40710  bscore/BSTOptional.h:142
namespace ns_BSTOptional_ShowHUDMessageEvent_ctor_HUDMessages {
// Engine string handle.  src: RTTI (symbol map)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// Two strings and three flag bytes.
struct Entry {
    BSFixedString name;
    BSFixedString path;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
};

// Optional value: the entry and a presence flag at +0x18.
struct OptionalEntry {
    Entry value;
    bool hasValue;

    OptionalEntry* BSTOptional_ShowHUDMessageEvent_ctor_HUDMessages(const OptionalEntry& other);
};

OptionalEntry* OptionalEntry::BSTOptional_ShowHUDMessageEvent_ctor_HUDMessages(const OptionalEntry& arRHS)
{
    hasValue = false;
    if (arRHS.hasValue) {
        ::new (&value) Entry(arRHS.value);
        hasValue = true;
    }
    return this;
}
}   // namespace ns_BSTOptional_ShowHUDMessageEvent_ctor_HUDMessages

// @f4 0x140a40f10  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_HasHUDMessagesEvent_ctor {
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    BSTOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            value = a_value;
        } else {
            value = a_value;
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};



template <class T>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<T>* a_sink);
};

namespace BSTGlobalEvent {
template <class T>
class EventSource {
public:
    explicit EventSource(void* a_owner);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    uint8_t unk00[0x10];
    BSTEventSource<T> source;   // +0x10
};
}


extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HasHUDMessagesEvent[];
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

template <class E>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<E> > {
public:
    BSTValueEventSource();
    virtual int ProcessEvent(const BSTValueRequestEvent<E>& a_event, void* a_source);
    void BroadcastEvent();

    BSTOptional<bool> OptionalValue;   // +0x08
    BSSpinLock DataLock;                // +0xc
};

// src: PC_PDB_2019 0x140a40f10
// Starts with no value, registers itself for value requests with the global event source, then broadcasts.
template <>
BSTValueEventSource<HasHUDMessagesEvent>::BSTValueEventSource()
{
    DataLock.owningThread = 0;
    DataLock.lockCount = 0;
    DataLock;   // the game reads the new lock back once (its count is volatile)
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HasHUDMessagesEvent) BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent->source.RegisterSink(this);
    BroadcastEvent();
}
}   // namespace ns_BSTValueEventSource_HasHUDMessagesEvent_ctor

// @f4 0x140a40fb0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct ClearHUDMessagesEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>* BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent;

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
    class EventSource<ClearHUDMessagesEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ClearHUDMessagesEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent = static_cast<BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_ctor

// @f4 0x140a41060  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDMessage {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class CanDisplayNextHUDMessage;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage;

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
    class EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDMessage

// @f4 0x140a41110  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_HUDMessageDisplayDataEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDMessageDisplayDataEvent;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent;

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
    class EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_HUDMessageDisplayDataEvent

// @f4 0x140a411c0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_HUDQuestVaultBoySwfName {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDQuestVaultBoySwfName;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName;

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
    class EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_HUDQuestVaultBoySwfName

// @f4 0x140a41270  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_HasHUDMessagesEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HasHUDMessagesEvent;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent;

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
    class EventSource<BSTValueRequestEvent<HasHUDMessagesEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<HasHUDMessagesEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_HasHUDMessagesEvent_ctor

// @f4 0x140a41320  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_ShowingFeaturedItemVaultBoyEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ShowingFeaturedItemVaultBoyEvent;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent;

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
    class EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a413d0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_CanDisplayNextHUDMessage_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class CanDisplayNextHUDMessage;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage;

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
    class EventSource<CanDisplayNextHUDMessage> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<CanDisplayNextHUDMessage> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage = static_cast<BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_CanDisplayNextHUDMessage_ctor

// @f4 0x140a41480  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_HUDMessageDisplayDataEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDMessageDisplayDataEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent;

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
    class EventSource<HUDMessageDisplayDataEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDMessageDisplayDataEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent = static_cast<BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDMessageDisplayDataEvent_ctor

// @f4 0x140a41530  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_HUDQuestVaultBoySwfName_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDQuestVaultBoySwfName;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName;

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
    class EventSource<HUDQuestVaultBoySwfName> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDQuestVaultBoySwfName> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName = static_cast<BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDQuestVaultBoySwfName_ctor

// @f4 0x140a415e0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_HasHUDMessagesEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HasHUDMessagesEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<HasHUDMessagesEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent;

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
    class EventSource<HasHUDMessagesEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HasHUDMessagesEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent = static_cast<BSTGlobalEvent::EventSource<HasHUDMessagesEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HasHUDMessagesEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_HasHUDMessagesEvent_ctor

// @f4 0x140a41690  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ShowingFeaturedItemVaultBoyEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ShowingFeaturedItemVaultBoyEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent;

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
    class EventSource<ShowingFeaturedItemVaultBoyEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ShowingFeaturedItemVaultBoyEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent = static_cast<BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingFeaturedItemVaultBoyEvent_ctor

// @f4 0x140a41740
namespace ns_BSTValueEventSink_BSTEventValueData_ctor_HUDMessageDisplayDataEvent {
// A pooled string.  src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

struct NameInfo {
    NameInfo(const NameInfo& other) : name(other.name), alias(other.alias), first(other.first), second(other.second), third(other.third) {}

    BSFixedString name;
    BSFixedString alias;
    uint8_t first;
    uint8_t second;
    uint8_t third;
};

// An optional value.
template <class T>
struct Optional {
    Optional(const Optional& other) : hasValue(false) {
        if (other.hasValue) {
            new (storage) T(*reinterpret_cast<const T*>(other.storage));
            hasValue = true;
        }
    }

    union {
        char storage[sizeof(T)];
        void* align;
    };
    bool hasValue;
};

struct NameRecord {
    NameRecord(const NameRecord& other);

    Optional<NameInfo> info;
    bool flag;
};

NameRecord::NameRecord(const NameRecord& other) : info(other.info), flag(other.flag) {
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_ctor_HUDMessageDisplayDataEvent

// @f4 0x140a43100
namespace ns_BSTValueEventSink_HUDMessageDisplayDataEvent_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140a43100
// Game/Interface/HUD/HUDMessages.cpp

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

// From BSTValueEventSource<HUDMessageDisplayDataEvent>::SetValue(const ShowHUDMessageEvent&) (0x140a4d8b0) and the
// optional's copy (0x140a478c0): two strings and three bytes.  Member names are reasoned.
struct ShowHUDMessageEvent
{
    BSFixedString strMessage;
    BSFixedString strSound;
    bool bThrottle;
    bool bWarning;
    bool bAlwaysShow;
};

class HUDMessageDisplayDataEvent
{
public:
    typedef ShowHUDMessageEvent ValueType;
};

// BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>'s singleton pointer
extern BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent;

template <>
inline BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>* BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>::GetInstance()
{
    return BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent;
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

// BSTValueEventSink<HUDMessageDisplayDataEvent>::`scalar deleting destructor'
void* BSTValueEventSink_HUDMessageDisplayDataEvent_scalar_deleting_dtor(BSTValueEventSink<HUDMessageDisplayDataEvent>* p, unsigned int uiFlags)
{
    p->BSTValueEventSink<HUDMessageDisplayDataEvent>::~BSTValueEventSink();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_BSTValueEventSink_HUDMessageDisplayDataEvent_scalar_deleting_dtor

// @f4 0x140a431b0
namespace ns_BSTValueEventSink_HUDQuestVaultBoySwfName_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140a431b0
// Game/Interface/HUD/HUDMessages.cpp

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

// The value type, from BSTValueEventSource<HUDQuestVaultBoySwfName>::SetValue(const BSFixedString&) (0x140a74fd0).
class HUDQuestVaultBoySwfName
{
public:
    typedef BSFixedString ValueType;
};

// BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>'s singleton pointer
extern BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName;

template <>
inline BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>* BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>::GetInstance()
{
    return BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName;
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

// BSTValueEventSink<HUDQuestVaultBoySwfName>::`scalar deleting destructor'
void* BSTValueEventSink_HUDQuestVaultBoySwfName_scalar_deleting_dtor(BSTValueEventSink<HUDQuestVaultBoySwfName>* p, unsigned int uiFlags)
{
    p->BSTValueEventSink<HUDQuestVaultBoySwfName>::~BSTValueEventSink();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_BSTValueEventSink_HUDQuestVaultBoySwfName_scalar_deleting_dtor

// @f4 0x140a44090  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_CanDisplayNextHUDMessage_BroadcastEvent {
// BSTValueEventSource_CanDisplayNextHUDMessage_BroadcastEvent: under the object's spin lock, sends the object's optional byte (or an empty one) to the event
// source of a manager that is created on first use (BSTGlobalEvent_EventSource_CanDisplayNextHUDMessage_ctor). The shared BSSpinLock (scoped lock and unlock
// after CommonLibF4's BSAutoLock); the object, the optional value and the manager are private stand-ins.

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        BSSpinLock_Lock(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

struct CanDisplayNextHUDMessage
{
    CanDisplayNextHUDMessage() : hasValue(false) {}
    CanDisplayNextHUDMessage(uint8_t value) : value(value), hasValue(true) {}

    uint8_t value;
    bool hasValue;
};

struct EventSource
{
    uint8_t unknown000[1];
};

struct EventManager
{
    uint8_t unknown000[0x10];
    EventSource source;
};

struct ManagerOwner
{
    uint8_t unknown000[0x10];
    uint8_t managerData[1];   // handed to the manager when it is made
};

extern EventManager* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage;      // the manager, made on first use
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CanDisplayNextHUDMessage[];          // the manager's storage
extern ManagerOwner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

EventManager* BSTGlobalEvent_EventSource_CanDisplayNextHUDMessage_ctor(void* storage, uint8_t* managerData);
void BSTEventSource_CanDisplayNextHUDMessage_Notify(EventSource* source, const CanDisplayNextHUDMessage& event);

static inline EventManager* GetEventManager()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage == 0)
        BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage = BSTGlobalEvent_EventSource_CanDisplayNextHUDMessage_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CanDisplayNextHUDMessage, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->managerData);
    return BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage;
}

struct LockedSetting
{
    void BSTValueEventSource_CanDisplayNextHUDMessage_BroadcastEvent();

    uint8_t unknown000[8];
    CanDisplayNextHUDMessage value;
    bool changed;
    uint8_t unknown00b[1];
    BSSpinLock lock;
};

void LockedSetting::BSTValueEventSource_CanDisplayNextHUDMessage_BroadcastEvent()
{
    AutoLock guard(lock);
    if (value.hasValue)
        BSTEventSource_CanDisplayNextHUDMessage_Notify(&GetEventManager()->source, CanDisplayNextHUDMessage(value.value));
    else
        BSTEventSource_CanDisplayNextHUDMessage_Notify(&GetEventManager()->source, CanDisplayNextHUDMessage());
}
}   // namespace ns_BSTValueEventSource_CanDisplayNextHUDMessage_BroadcastEvent

// @f4 0x140a445d0  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_HUDMessageDisplayDataEvent_CopyEventData {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();

    void* data;
};

struct ShowHUDMessageEvent {
    BSFixedString MessageText;
    BSFixedString SoundName;
    bool CanBeThrottled;
    bool IsWarningMessage;
    bool IsRadioMessage;
};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.Value());
            hasValue = true;
        }
    }
    ~BSTOptional() { Reset(); }
    const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }
    T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    void Reset()
    {
        if (hasValue) {
            Value().~T();
            hasValue = false;
        }
    }

    union {
        double alignment;
        char bytes[24];
    } AlignedBuffer;     // +0x00
    bool hasValue;       // +0x18
};




template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<ShowHUDMessageEvent> OptionalValue;     // +0x00
        bool EventReceived;     // +0x20
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x30
};

// src: PC_PDB_2019 0x140a445d0
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<HUDMessageDisplayDataEvent>::BSTEventValueData
BSTValueEventSink<HUDMessageDisplayDataEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace ns_BSTValueEventSink_HUDMessageDisplayDataEvent_CopyEventData

// @f4 0x140a446c0  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_HUDQuestVaultBoySwfName_CopyEventData {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();

    void* data;
};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.Value());
            hasValue = true;
        }
    }
    ~BSTOptional() { Reset(); }
    const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }
    T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    void Reset()
    {
        if (hasValue) {
            Value().~T();
            hasValue = false;
        }
    }

    union {
        double alignment;
        char bytes[8];
    } AlignedBuffer;     // +0x00
    bool hasValue;       // +0x08
};




template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<BSFixedString> OptionalValue;     // +0x00
        bool EventReceived;     // +0x10
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x20
};

// src: PC_PDB_2019 0x140a446c0
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<HUDQuestVaultBoySwfName>::BSTEventValueData
BSTValueEventSink<HUDQuestVaultBoySwfName>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace ns_BSTValueEventSink_HUDQuestVaultBoySwfName_CopyEventData

// @f4 0x140a44780  bscore/BSTOptional.h:348
namespace ns_BSTOptional_ShowHUDMessageEvent_Create {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    const char* data;
};

struct ShowHUDMessageEvent {
    BSFixedString MessageText;
    BSFixedString SoundName;
    bool CanBeThrottled;
    bool IsWarningMessage;
    bool IsRadioMessage;
};

template <class T>
class BSTOptional {
    void Create(const T& arValue);
    __declspec(align(8)) unsigned char AlignedBuffer[24];
    bool hasValue;
};

template <class T>
void BSTOptional<T>::Create(const T& arValue) {
    if (this) {
        new (AlignedBuffer) T(arValue);
    }
    hasValue = true;
}

// src: PC_PDB_2019 0x140a44780
template void BSTOptional<ShowHUDMessageEvent>::Create(const ShowHUDMessageEvent&);
}   // namespace ns_BSTOptional_ShowHUDMessageEvent_Create

// @f4 0x140a47a20  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_HasHUDMessagesEvent_SetValueIfDifferent {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
void BSTValueEventSource_HasHUDMessagesEvent_BroadcastEvent(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool BSTValueEventSource_HasHUDMessagesEvent_SetValueIfDifferent(LockedValue* object, const uint8_t* arValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *arValue);
    if (changed) {
        object->value = *arValue;
        if (!hadValue)
            object->hasValue = 1;
        BSTValueEventSource_HasHUDMessagesEvent_BroadcastEvent(object);
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_HasHUDMessagesEvent_SetValueIfDifferent
