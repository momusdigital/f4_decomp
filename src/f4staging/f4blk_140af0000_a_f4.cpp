// src/f4staging/f4blk_140af0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140afa980
#pragma push_macro("SF_INLINE")
namespace f4m_140afa980 {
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

class Movie;

// A call from a movie into game code.  src: PC_PDB_2019 (class name and layout)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}  // namespace GFx
}  // namespace Scaleform

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
    kMessage_Hide = 3,
    kMessage_InventoryUpdate = 7,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
    kMessageResult_Ignore = 1,
    kMessageResult_PassOn = 2,
};

class IUIMessageData;

// A message to a menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 UIMessage)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString menu;           // +08
    UI_MESSAGE_TYPE type;         // +10
};

// The data of a UI message.  src: PC_PDB_2019 (class name)
class IUIMessageData : public UIMessage {
};

class BSString;

// A message that carries a string.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4
// BSUIMessageData)
class BSUIMessageData : public IUIMessageData {
public:
    BSString* string;              // +18
    BSFixedString fixedString;     // +20
    union {
        unsigned int u;
        bool b;
        float f;
        void* p;
    } data;                        // +28
};

// The handle bits of a reference.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int iHandle;
};

// A handle to one kind of object.  src: PC_PDB_2019 (class name)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
public:
    BSPointerHandle(const BSPointerHandle& other) { iHandle = other.iHandle; }
};

// A reference-counted object.  src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};

// A reference-counted object that handles can point to; the low 10 bits of the count are references.
// src: PC_PDB_2019 (class name)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~TESForm();
    uint8_t pad08[0x18];
};

// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: BSHandleRefObject at
// +20)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: PC_PDB_2019 (bound names)
    const char* GetDisplayFullName();
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class BGSLocation;
class BGSKeyword;

// A counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    NiPointer& operator=(const NiPointer& other)
    {
        if (pObject != other.pObject) {
            if (other.pObject) {
                other.pObject->IncRefCount();
            }
            if (pObject) {
                pObject->DecRefCount();
            }
            pObject = other.pObject;
        }
        return *this;
    }
    NiPointer& operator=(NiPointer&& other)
    {
        if (this != &other) {
            if (pObject) {
                pObject->DecRefCount();
            }
            pObject = other.pObject;
            other.pObject = 0;
        }
        return *this;
    }
    NiPointer(NiPointer&& other) : pObject(other.pObject) { other.pObject = 0; }
    ~NiPointer()
    {
        if (pObject) {
            pObject->DecRefCount();
        }
    }
    T* pObject;
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class HandleManager;
class Actor;

// Turns handles into pointers.  src: PC_PDB_2019 (class name)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // src: PC_PDB_2019 (bound names)
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

class TESBoundObject;
class TESNPC;
class AIProcess;

// A faction, with its vendor data.  src: PC_PDB_2019 (class name); layout src: reasoned
class TESFaction {
public:
    uint8_t pad00[0xd0];
    TESObjectREFR* merchantContainer;   // +D0  src: modding community (CommonLibF4 vendorData)
};

// A placed actor.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class Actor : public TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound names)
    TESNPC* GetNPC() const;
    void CalculateCurrentVendorFaction();

    uint8_t pad30[0x2d0];
    AIProcess* currentProcess;   // +300
    uint8_t pad308[0x28];
    TESFaction* vendorFaction;   // +330
};

// src: PC_PDB_2019 (class names and bound names)
class TESNPC {
public:
    const char* GetShortName() const;
};
class AIProcess {
public:
    unsigned short GetAll3DUpdateFlags() const;
    void Update3dModel(Actor* actor, bool resetGraph);
};

// The player and their handle.  src: reasoned
extern Actor* DAT_145aa4388;
extern BSPointerHandle<TESObjectREFR> DAT_145aa4390;
// The empty actor handle.  src: reasoned
extern const BSPointerHandle<Actor> DAT_1438cce04;

// The game's loaded data.  src: PC_PDB_2019 (class name)
class TESDataHandler {
public:
    // src: PC_PDB_2019 (bound name)
    BSPointerHandle<TESObjectREFR> CreateBarterContainer(TESObjectREFR* vendor);
};
// The data handler.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* DAT_1458cf080;

// The game's rules.  src: PC_PDB_2019 (namespace name)
namespace GamePlayFormulas {
    // src: PC_PDB_2019 (bound names)
    void SetBarterRef(BSPointerHandle<Actor> actor);
    void SetBarterSelling(bool selling);
}

// Doors and containers that open and close.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    // How far open a reference is.  src: PC_PDB_2019 (enum name)
    enum OPEN_STATE {
        kOpen = 1,  // src: reasoned
    };
    // src: PC_PDB_2019 (bound names)
    static OPEN_STATE GetOpenState(const TESObjectREFR* ref);
    static void HandleActivate(TESObjectREFR* ref, TESObjectREFR* activator);
};

// src: PC_PDB_2019 (bound names)
template <class T, class Allocator>
class BSTArray;
template <class T, class Allocator>
bool IsInSortedArray(const BSTArray<T, Allocator>& array, const T& item);
template <class T, class Allocator>
unsigned int SortedInsert(BSTArray<T, Allocator>& array, const T& item);

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase base;
};

// The data of an inventory update message.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4 InventoryUpdateData)
class InventoryUpdateData : public IUIMessageData {
public:
    BSPointerHandle<TESObjectREFR> inventoryRef;   // +18
    uint32_t pad1C;
    const TESBoundObject* baseObj;                // +20
};

// The data of a message that names a reference.  src: reasoned
class RefHandleUIData : public IUIMessageData {
public:
    BSPointerHandle<Actor> refHandle;   // +18
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: modding community (CommonLibF4 IMenu)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message);
    virtual void AdvanceMovie(float timeDelta, uint64_t time);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText();
    virtual void SetIsTopButtonBar(bool isTopButtonBar);
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool pauseMenuShowing);
    virtual bool CanHandleWhenDisabled();
    virtual bool OnButtonEventRelease();
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();

    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
};

// The menus that show two inventories.  src: PC_PDB_2019 (class name); virtual names src: PC_PDB_2019 (the
// BarterMenu vtable), the unnamed slots are placeholders
class ContainerMenuBase : public IMenu {
public:
    virtual void ConfirmInvestment();
    virtual void DoItemTransfer(unsigned int index, unsigned int count, bool fromContainer);
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual int GetItemValue(int index, bool fromContainer);
    virtual const void* GetInventoryItemByListIndex(bool fromContainer, unsigned int index);
    virtual void PopulateMenuObj();
    virtual void SetMenuSuppressed(bool suppressed);
    virtual void UpdateEncumbranceAndCaps(bool fromContainer, int value);
    virtual void VirtualSlot31();
    virtual void UpdateList(bool fromContainer);
protected:
    // src: PC_PDB_2019 (bound name)
    void SetContainerRef(BSPointerHandle<TESObjectREFR> ref);

    uint8_t pad40[0x3a0];
    BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> playerNewItems;      // +3E0  src: reasoned
    BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> containerNewItems;   // +3F8  src: reasoned
    uint8_t pad410[0x18];
    BSPointerHandle<TESObjectREFR> containerRef;   // +428  src: reasoned
    uint8_t pad42C;
    bool bMenuSuppressed;                          // +42D  src: reasoned
};

// The trading menu.  src: PC_PDB_2019 (class name and layout)
class BarterMenu : public ContainerMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message);
private:
    // src: PC_PDB_2019 (bound name)
    unsigned int GetInvestableCaps() const;

    uint8_t pad430[0x40];
    BSPointerHandle<TESObjectREFR> hVendorChestRef;   // +470
    BSPointerHandle<Actor> hVendorActor;               // +474
};

// Handles a message to the trading menu: opening it (the trader, their name, the container the trade uses, the
// lists), closing it (the container is closed again), and inventory updates (new items are marked, or the lists
// are rebuilt).
// src: PC_PDB_2019 0x140afa980
UI_MESSAGE_RESULTS BarterMenu::ProcessMessage(UIMessage& message)
{
    MemoryContextScope context(0x42);
    UI_MESSAGE_RESULTS result = kMessageResult_Handled;
    switch (message.type) {
    default:
        if (!bMenuSuppressed) {
            result = IMenu::ProcessMessage(message);
        }
        break;
    case kMessage_InventoryUpdate:
        if (message.QData()) {
            InventoryUpdateData* data = static_cast<InventoryUpdateData*>(message.QData());
            unsigned int handle = data->inventoryRef.iHandle;
            if (handle == DAT_145aa4390.iHandle || handle == containerRef.iHandle) {
                TESBoundObject* item = const_cast<TESBoundObject*>(data->baseObj);
                if (item) {
                    if (handle == DAT_145aa4390.iHandle && !IsInSortedArray<const TESBoundObject*, BSTArrayHeapAllocator>(playerNewItems, static_cast<const TESBoundObject*>(item))) {
                        SortedInsert<const TESBoundObject*, BSTArrayHeapAllocator>(playerNewItems, static_cast<const TESBoundObject*>(item));
                    } else if (handle == containerRef.iHandle && !IsInSortedArray<const TESBoundObject*, BSTArrayHeapAllocator>(containerNewItems, static_cast<const TESBoundObject*>(item))) {
                        SortedInsert<const TESBoundObject*, BSTArrayHeapAllocator>(containerNewItems, static_cast<const TESBoundObject*>(item));
                    }
                } else {
                    UpdateList(handle == containerRef.iHandle);
                    menuObj.Invoke("InvalidateLists", 0, 0, 0);
                    if (data->inventoryRef.iHandle == DAT_145aa4390.iHandle) {
                        AIProcess* process = DAT_145aa4388->currentProcess;
                        if (process->GetAll3DUpdateFlags()) {
                            DAT_145aa4388->currentProcess->Update3dModel(DAT_145aa4388, true);
                        }
                    }
                }
            }
        }
        break;
    case kMessage_Hide: {
        GamePlayFormulas::SetBarterRef(DAT_1438cce04);
        GamePlayFormulas::SetBarterSelling(false);
        NiPointer<TESObjectREFR> spcontainerRef;
        {
            NiPointer<TESObjectREFR> found;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                static_cast<const BSPointerHandle<TESObjectREFR>&>(containerRef), found);
            spcontainerRef = static_cast<NiPointer<TESObjectREFR>&&>(found);
        }
        if (spcontainerRef.pObject) {
            if (BGSOpenCloseForm::GetOpenState(spcontainerRef.pObject) == BGSOpenCloseForm::kOpen) {
                BGSOpenCloseForm::HandleActivate(spcontainerRef.pObject, DAT_145aa4388);
            }
        }
        break;
    }
    case kMessage_Show: {
        hVendorActor = static_cast<RefHandleUIData*>(message.QData())->refHandle;
        GamePlayFormulas::SetBarterRef(hVendorActor);
        NiPointer<Actor> spvendorActor;
        {
            NiPointer<Actor> found;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hVendorActor, found);
            spvendorActor = static_cast<NiPointer<Actor>&&>(found);
        }
        const char* name;
        TESNPC* npc;
        if (!spvendorActor.pObject || !(npc = spvendorActor.pObject->GetNPC()) || !(name = npc->GetShortName()) || !*name) {
            name = spvendorActor.pObject->GetDisplayFullName();
        }
        {
            Scaleform::GFx::Value params[2] = { Scaleform::GFx::Value(name), Scaleform::GFx::Value(0u) };
            menuObj.Invoke("SetContainerInfo", 0, params, 2);
            hVendorChestRef.iHandle = hVendorActor.iHandle;
            spvendorActor.pObject->CalculateCurrentVendorFaction();
            if (spvendorActor.pObject->vendorFaction && spvendorActor.pObject->vendorFaction->merchantContainer) {
                hVendorChestRef = spvendorActor.pObject->vendorFaction->merchantContainer->GetHandle();
            }
            BSPointerHandle<TESObjectREFR> hbarterContainer = DAT_1458cf080->CreateBarterContainer(spvendorActor.pObject);
            SetContainerRef(hbarterContainer);
            UpdateList(false);
            UpdateList(true);
            menuObj.Invoke("InvalidateLists", 0, 0, 0);
            Scaleform::GFx::Value containerList(false);
            menuObj.Invoke("SwitchToContainerList", 0, &containerList, 1);
            Scaleform::GFx::Value canInvest(GetInvestableCaps() != 0);
            menuObj.SetMember("canInvest", canInvest);
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_140afa980
#pragma pop_macro("SF_INLINE")
