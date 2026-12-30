// src/f4staging/f4blk_140ba0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x140bac040
namespace f4m_140bac040 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_UInt = 4,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        int IValue;
        unsigned int UIValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectAddRef(Value* value, void* data);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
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
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    int GetInt() const { return mValue.IValue; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The kinds of forms.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum ENUM_FORM_ID {
    kARMO = 0x1d,
    kMISC = 0x23,
    kWEAP = 0x2b,
};

// A record of the game's data.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x12];
    uint8_t formType;         // +1A
};

// An object that can be placed in the world.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Empties the array and frees its block.  src: reasoned
    void clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    // Empties the array and keeps its block.  src: reasoned
    void reset()
    {
        if (data) {
            size = 0;
        }
    }
};

class NiAVObject;
class BGSKeyword;
class BGSComponent;

// A form and a count.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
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

// The base of the crafting menus.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned
class WorkbenchMenuBase : public IMenu {
public:
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    // src: PC_PDB_2019 (vtable entry names)
    virtual TESBoundObject* GetCurrentObj();
    virtual void FindWeaponMods(TESBoundObject* object, Scaleform::GFx::Value& list);
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();

    uint8_t pad40[0x300];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and layout)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // Collects the components of a recipe.  src: PC_PDB_2019 (class name); layout src: reasoned (an array first)
    struct ComponentBuilderFunctor {
        BSTArray<BSTTuple<BGSComponent*, unsigned int> > components;
        uint8_t pad18[0x10];
    };

protected:
    // src: PC_PDB_2019 (bound names)
    virtual void UpdateModSlotList();
    void FindMiscItemComponents(TESBoundObject* object);

public:

    ComponentBuilderFunctor ComponentFunctor;                          // +340
    uint8_t pad368[0xd8];
    BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*> > SlotObjects;   // +440
    uint8_t pad458[8];
    unsigned int uiSlotObjectIndex;                                    // +460
    uint8_t pad464[0xa4];
    Scaleform::GFx::Value ModSlotList;                                 // +508
    Scaleform::GFx::Value CurrentModsList;                             // +528
    uint8_t pad548[0x10];
    bool bQueueItemHighlight;                                          // +558
    uint8_t pad559[0x94];
    bool InspectMode;                                                  // +5ED
};


// The handle of a pointer, split into an index and an age.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    unsigned int handle;
};
// A handle to an object of one type.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// The counted pointer the handle lookup fills.  src: PC_PDB_2019 (class name as the symbol map binds it)
struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : object(0) {}
    SmartPtr_14000ac90& operator=(SmartPtr_14000ac90&& other)
    {
        if (this != &other) {
            if (object) {
                object->DecRefCount();
            }
            object = other.object;
            other.object = 0;
        }
        return *this;
    }
    ~SmartPtr_14000ac90()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    TESObjectREFR* object;
};
// Finds the object of a handle (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer).
// src: PC_PDB_2019 0x14000ac90 (called by the name the symbol map binds)
bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90& object);
// The lookup, as the handle manager's template inlines it.  src: reasoned
inline SmartPtr_14000ac90 GetSmartPointer(const BSPointerHandle<TESObjectREFR>& handle)
{
    SmartPtr_14000ac90 object;
    ResolveHandle_14000ac90(&handle.handle, object);
    return object;
}

// The robot workbench.  src: PC_PDB_2019 (namespace name)
namespace BuildABot {
    // The robot being built.  src: PC_PDB_2019 (bound name)
    BSPointerHandle<TESObjectREFR> QBuildRobot();
}

// The menu that modifies a robot.  src: PC_PDB_2019 (class name)
class RobotModMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    virtual void UpdateModSlotList();
};

// The name the slot list uses for its selection, and its update call.  src: reasoned
extern const char DAT_142d1b7e0[];
extern const char DAT_142d1cc70[];

// Rebuilds the list of modification slots of the robot: the components of a misc item, or the mods of the robot's
// part, keeping the selection on the chosen slot.
// src: PC_PDB_2019 0x140bac040
void RobotModMenu::UpdateModSlotList()
{
    TESBoundObject* object = GetCurrentObj();
    SmartPtr_14000ac90 sprobot;
    sprobot = GetSmartPointer(BuildABot::QBuildRobot());
    if (object) {
        ComponentFunctor.components.clear();
        SlotObjects.reset();
        if (object->formType == kMISC) {
            FindMiscItemComponents(object);
        } else if (sprobot.object) {
            FindWeaponMods(object, ModSlotList);
            Scaleform::GFx::Value weapIndex;
            Scaleform::GFx::Value currentSlotObjectIndex(uiSlotObjectIndex);
            if (ModSlotList.GetMember(DAT_142d1b7e0, &weapIndex) && weapIndex.IsInt() && weapIndex.GetInt() == -1) {
                currentSlotObjectIndex = Scaleform::GFx::Value(0u);
                ModSlotList.SetMember(DAT_142d1b7e0, currentSlotObjectIndex);
            }
            ModSlotList.Invoke(DAT_142d1cc70, 0, &currentSlotObjectIndex, 1);
        }
        if (uiSlotObjectIndex > SlotObjects.size) {
            uiSlotObjectIndex = 0;
        }
        bQueueItemHighlight = false;
    }
}
}   // namespace f4m_140bac040

// @f4 0x140bac360
namespace f4m_140bac360 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        int IValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    int GetInt() const { return mValue.IValue; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // src: PC_PDB_2019 (bound name)
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: PC_PDB_2019 (cbuffer, uiinitFence)
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

// A record of the game's data.  src: PC_PDB_2019 (class name); size src: modding community (CommonLibF4)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x18];
};
class TESBoundObject;
class NiAVObject;

// The robot workbench.  src: PC_PDB_2019 (namespace name)
namespace BuildABot {
    // One node of the robot's tree of mod slots.  src: PC_PDB_2019 (class name)
    class ModTreeNode;
}

// The do-nothing visitor of a hash map's entries.  src: PC_PDB_2019 (bound name
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject*,BuildABot::ModTreeNode*,...>>::NoOpFunctor)
void FUN_140bb5eb0(NiAVObject*& key, BuildABot::ModTreeNode*& value);

// A hash map from slot objects to slot nodes.  src: PC_PDB_2019 (field type BSTHashMap<NiAVObject *,
// BuildABot::ModTreeNode *>); layout src: modding community (CommonLibF4)
struct SlotIndexHashMap {
    struct Entry {
        NiAVObject* key;
        BuildABot::ModTreeNode* value;
        Entry* next;
    };
    // Empties the map and frees its entries.  src: reasoned
    __forceinline void Free()
    {
        if (entries) {
            Entry* entry = entries;
            int i = capacity;
            while (i--) {
                if (entry->next) {
                    FUN_140bb5eb0(entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
            Deallocate(entries);
            capacity = 0;
            entries = 0;
        } else {
            capacity = 0;
        }
        free = 0;
        good = 0;
    }

    // Frees a block of entries.  src: reasoned (BSTScatterTableHeapAllocator)
    static void Deallocate(Entry* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

    uint8_t pad00[0xc];
    uint32_t capacity;     // +0C
    uint32_t free;         // +10
    uint32_t good;         // +14
    void* sentinel;        // +18
    uint64_t pad20;
    Entry* entries;        // +28
};

// A list of forms.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: the forms at +20)
class BGSListForm : public TESForm {
public:
    // src: PC_PDB_2019 (bound names)
    TESForm* GetItemAtIndex(unsigned int index);
    unsigned int QSizeOfArray() const;

    TESForm** begin() const { return formCount == 0 ? 0 : forms; }
    TESForm** end() const { return formCount == 0 ? 0 : forms + formCount; }

    TESForm** forms;          // +20
    uint32_t formCapacity;
    uint32_t pad2C;
    uint32_t formCount;       // +30
};
// The lists of the robot's mods for each category.  src: reasoned
extern BGSListForm* DAT_1459de158;

class RobotModMenu;

// The lambdas that find the slot of a mod and add the mods of one form, written as classes named after their types
// (lambda types cannot be named); the second calls its out-of-line body.  src: PC_PDB_2019 (class names)
struct _lambda_fcd8abc5d4fcaf03d6ce9a082a4c11df_ {
    RobotModMenu* menu;
    BuildABot::ModTreeNode*& pmodNode;
};
struct _lambda_6230ca1aedcd4913f47982be3879aa07_ {
    BuildABot::ModTreeNode*& pmodNode;
    _lambda_fcd8abc5d4fcaf03d6ce9a082a4c11df_& addSlot;
    BSContainer::ForEachResult operator()(TESForm* form) { return FUN_140baf510(form); }
    // _lambda_6230ca1aedcd4913f47982be3879aa07_::operator()  // src: PC_PDB_2019 0x140baf510
    BSContainer::ForEachResult FUN_140baf510(TESForm* form);
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x480];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public IMenu {
public:
    Scaleform::GFx::Value ItemList;           // +488  src: PC_PDB_2019 (field name)
    uint8_t pad4A8[0x368];
};

// The menu that modifies a robot.  src: PC_PDB_2019 (class name)
class RobotModMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    virtual void FindWeaponMods(TESBoundObject* apObject, Scaleform::GFx::Value& arModList);
    void FillModSlotList(Scaleform::GFx::Value& modSlots);
    void SetCurrentModTreeNode();

public:
    uint8_t pad810[8];
    SlotIndexHashMap SlotIndexMap;            // +818  src: PC_PDB_2019 (field name)
};

// Finds the robot's mods of the selected category: empties the slot map, adds the mods of each form in that
// category's list, then fills the slot list and selects the current slot.
// src: PC_PDB_2019 0x140bac360
void RobotModMenu::FindWeaponMods(TESBoundObject* apObject, Scaleform::GFx::Value& arModList)
{
    SlotIndexMap.Free();
    BuildABot::ModTreeNode* pmodNode = 0;
    _lambda_fcd8abc5d4fcaf03d6ce9a082a4c11df_ addSlot = { this, pmodNode };
    BGSListForm* categories = DAT_1459de158;
    Scaleform::GFx::Value selectedIndex;
    ItemList.GetMember("selectedIndex", &selectedIndex);
    unsigned int index = selectedIndex.IsInt() && selectedIndex.GetInt() >= 0 ? selectedIndex.GetInt() : 0;
    if (categories && index < categories->QSizeOfArray() && categories->GetItemAtIndex(index)) {
        _lambda_6230ca1aedcd4913f47982be3879aa07_ lambda = { pmodNode, addSlot };
        BGSListForm* forms = static_cast<BGSListForm*>(categories->GetItemAtIndex(index));
        TESForm** it = forms->begin();
        TESForm** end = forms->end();
        for (; it != end; ++it) {
            if (lambda(*it) == BSContainer::kStop) {
                break;
            }
        }
    }
    FillModSlotList(arModList);
    SetCurrentModTreeNode();
}
}   // namespace f4m_140bac360

// @f4 0x140bac560
namespace f4m_140bac560 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// A BSTArray of event sinks on the heap allocator.
struct Unknown140bac560SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
template <class T>
struct BSTEventSource {
    BSSpinLock lock;
    Unknown140bac560SinkArray sinks;
    Unknown140bac560SinkArray pendingRegisters;
    Unknown140bac560SinkArray pendingUnregisters;
    int8_t notifying;
};

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class TESBoundObject;

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};

// src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};
// src: f4decomp_symbols.json (BuildABot::QBuildRobot)
namespace BuildABot {
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QBuildRobot();
}

// The engine's reader/writer lock.  src: PC_PDB_2019 BSReadWriteLock, f4decomp_symbols.json
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// Locks a BSReadWriteLock for reading.  src: PC_PDB_2019 (BSAutoLockReadLockPolicy)
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// src: PC_PDB_2019 BGSObjectInstanceExtra
class BGSObjectInstanceExtra : public BSExtraData {
};

// src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// A list of extra data.  src: PC_PDB_2019 BaseExtraList
class BaseExtraList {
public:
    // src: f4decomp_symbols.json (BaseExtraList::GetExtraData)
    BSExtraData* GetExtraData(unsigned char aeType) const;

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// The extra data of a reference, with its lock.  src: PC_PDB_2019 ExtraDataList
class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* GetByType(unsigned char aeType)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ExtraRWLock);
        return ExtraData.GetExtraData(aeType);
    }

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// The robot workbench menu.  src: PC_PDB_2019 RobotModMenu
class RobotModMenu {
protected:
    virtual BGSObjectInstanceExtra* GetObjectInstanceExtra();
};

// The instance data (extra type 0x35) of the robot being built.
// src: PC_PDB_2019 0x140bac560
BGSObjectInstanceExtra* RobotModMenu::GetObjectInstanceExtra()
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprobot(BuildABot::QBuildRobot());
    return static_cast<BGSObjectInstanceExtra*>(sprobot->spExtraList->GetByType(0x35));
}
}   // namespace f4m_140bac560

// @f4 0x140bac660
namespace f4m_140bac660 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};
class NiAVObject;

// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();
    // vtable slots 0x008-0x458 are not used here
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual NiAVObject* Get3D() const;

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases; TESObjectREFR::Get3D at vtable slot 0x460)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A NiPointer that takes its object from a handle.
// src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

namespace BuildABot {
    // The robot being built at the workbench.  src: f4decomp_symbols.json (BuildABot::QBuildRobot)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QBuildRobot();
}

// The menu that modifies a robot at the robot workbench.  src: PC_PDB_2019 RobotModMenu
class RobotModMenu {
protected:
    virtual NiAVObject* GetCurrent3D() const;
};

// The 3D of the robot being built, if there is one.
// src: PC_PDB_2019 0x140bac660
NiAVObject* RobotModMenu::GetCurrent3D() const
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spRobot(BuildABot::QBuildRobot());
    if (spRobot) {
        return spRobot->Get3D();
    }
    return nullptr;
}
}   // namespace f4m_140bac660

// @f4 0x140bac740
namespace f4m_140bac740 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        int IValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        bool RemoveElements(void* data, unsigned int idx, int count);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }
    bool RemoveElements(unsigned int idx = 0, int count = -1) { return pObjectInterface->RemoveElements(mValue.pData, idx, count); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

class BGSKeyword;

// A list of forms.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: the forms at +20)
class BGSListForm {
public:
    BGSKeyword** begin() const { return formCount == 0 ? 0 : forms; }
    BGSKeyword** end() const { return formCount == 0 ? 0 : forms + formCount; }

    uint8_t pad00[0x20];
    BGSKeyword** forms;       // +20
    uint32_t formCapacity;
    uint32_t pad2C;
    uint32_t formCount;       // +30
};
// The list of the robot's mod categories.  src: reasoned
extern BGSListForm* DAT_1459de120;

class RobotModMenu;

// The lambda that adds one category to the item list, written as a class named after its type (lambda types cannot
// be named); it calls its out-of-line body.  src: PC_PDB_2019 (class name)
struct _lambda_ffce3b7b4b8639d53ede820ea6f38e1c_ {
    RobotModMenu* menu;
    Scaleform::GFx::Value& newItemObj;
    Scaleform::GFx::Value& itemListArray;
    BSContainer::ForEachResult operator()(BGSKeyword* keyword) { return FUN_140bb0420(keyword); }
    // _lambda_ffce3b7b4b8639d53ede820ea6f38e1c_::operator()  // src: PC_PDB_2019 0x140bb0420
    BSContainer::ForEachResult FUN_140bb0420(BGSKeyword* keyword);
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x480];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public IMenu {
public:
    Scaleform::GFx::Value ItemList;           // +488  src: PC_PDB_2019 (field name)
};

// The menu that modifies a robot.  src: PC_PDB_2019 (class name)
class RobotModMenu : public ExamineMenu {
public:
    // src: PC_PDB_2019 (bound name)
    virtual void UpdateItemList(int aiIndex);
};

// Rebuilds the item list from the robot's mod categories, shows every item and redraws the list.
// src: PC_PDB_2019 0x140bac740
void RobotModMenu::UpdateItemList(int aiIndex)
{
    BGSListForm* categories = DAT_1459de120;
    Scaleform::GFx::Value itemListArray;
    Scaleform::GFx::Value newItemObj;
    ItemList.GetMember("entryList", &itemListArray);
    itemListArray.RemoveElements();
    if (categories) {
        _lambda_ffce3b7b4b8639d53ede820ea6f38e1c_ lambda = { this, newItemObj, itemListArray };
        BGSKeyword** it = categories->begin();
        BGSKeyword** end = categories->end();
        for (; it != end; ++it) {
            if (lambda(*it) == BSContainer::kStop) {
                break;
            }
        }
    }
    Scaleform::GFx::Value filterer;
    ItemList.GetMember("filterer", &filterer);
    filterer.SetMember("itemFilter", Scaleform::GFx::Value(1));
    ItemList.Invoke("RefreshList");
}
}   // namespace f4m_140bac740

// @f4 0x140bac980
namespace f4m_140bac980 {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

class Actor;

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: f4decomp_symbols.json (TESObjectREFR::GetDisplayFullName)
    const char* GetDisplayFullName();

    Actor* AsActor();
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
};

// Form type 0x41 is an actor.
inline Actor* TESObjectREFR::AsActor()
{
    return formType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};
// src: f4decomp_symbols.json (BuildABot::QBuildRobot)
namespace BuildABot {
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QBuildRobot();
}

// The robot workbench menu.  src: PC_PDB_2019 RobotModMenu
class RobotModMenu {
protected:
    virtual const char* GetCurrentName();
};

// The name of the robot being built, or an empty string.
// src: PC_PDB_2019 0x140bac980
const char* RobotModMenu::GetCurrentName()
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprobot(BuildABot::QBuildRobot());
    Actor* pRobot = sprobot ? sprobot->AsActor() : nullptr;
    return pRobot ? pRobot->GetDisplayFullName() : "";
}
}   // namespace f4m_140bac980

// @f4 0x140baca10
namespace f4m_140baca10 {
class HandleManager;
class ActorValueInfo;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (ActorValueOwner)
// src: PC_PDB_2019 0x14042e840 (ActorValueOwner::SetActorValue, slot 9 of the Actor table for this base)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void SetActorValue(const ActorValueInfo& akInfo, float afValue);   // src: PC_PDB_2019 0x14042e840
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void SetOverrideName(const char* apName);   // src: PC_PDB_2019 0x140089440
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    ActorValueOwner actorValueOwner;        // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: PC_PDB_2019 (TESObjectREFR tail: parent cell, rotation, position, base object, loaded data,
    // inventory, extra data; 0x110 bytes)
    void* parentCell;                       // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    TESForm* data_objectReference;          // e0
    uint64_t unke8;                         // e8
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    ExtraDataList* spExtraList;             // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0; form type 41)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

namespace Scaleform
{
    namespace GFx
    {
        // src: PC_PDB_2019 (Scaleform::GFx::Value)
        // src: modding-community layout (object interface, type, value, extra data)
        class Value
        {
        public:
            void* pObjectInterface;     // 00
            uint32_t type;              // 08
            void* value;                // 10
            void* dataAux;              // 18
        };
    }
}

namespace UIUtils
{
    // src: PC_PDB_2019 0x1412c13d0
    void SetText(Scaleform::GFx::Value& arValue, const char* apText, bool abHTML, bool abUpperCase);
}

namespace BuildABot
{
    // src: PC_PDB_2019 0x1409e7980
    BSPointerHandle<TESObjectREFR> QBuildRobot();
}

// src: reasoned name (the actor value the robot menu sets on the renamed robot)
extern ActorValueInfo* DAT_145a68798;
// src: reasoned name (the value it is set to)
extern const float DAT_142c48d60;

// src: RTTI (RobotModMenu: ExamineMenu at 0, BSTEventSink<ActorCPMEvent> at 810; 0x870 bytes)
// src: PC_PDB_2019 (GetCurrentName in virtual slot 2c, RenameCurrent in slot 2d of the primary virtual table)
class RobotModMenu
{
public:
    virtual ~RobotModMenu();
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b();

protected:
    virtual const char* GetCurrentName();   // src: PC_PDB_2019 0x140bac980
    virtual void RenameCurrent(const char* apNewName);

public:
    uint64_t unk008;                        // 008
    uint64_t unk010;                        // 010
    uint64_t unk018;                        // 018
    uint64_t unk020;                        // 020
    uint64_t unk028;                        // 028
    uint64_t unk030;                        // 030
    uint64_t unk038;                        // 038
    uint64_t unk040;                        // 040
    uint64_t unk048;                        // 048
    uint64_t unk050;                        // 050
    uint64_t unk058;                        // 058
    uint64_t unk060;                        // 060
    uint64_t unk068;                        // 068
    uint64_t unk070;                        // 070
    uint64_t unk078;                        // 078
    uint64_t unk080;                        // 080
    uint64_t unk088;                        // 088
    uint64_t unk090;                        // 090
    uint64_t unk098;                        // 098
    uint64_t unk0a0;                        // 0a0
    uint64_t unk0a8;                        // 0a8
    uint64_t unk0b0;                        // 0b0
    uint64_t unk0b8;                        // 0b8
    uint64_t unk0c0;                        // 0c0
    uint64_t unk0c8;                        // 0c8
    uint64_t unk0d0;                        // 0d0
    uint64_t unk0d8;                        // 0d8
    uint64_t unk0e0;                        // 0e0
    uint64_t unk0e8;                        // 0e8
    uint64_t unk0f0;                        // 0f0
    uint64_t unk0f8;                        // 0f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
    uint64_t unk110;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint64_t unk130;                        // 130
    uint64_t unk138;                        // 138
    uint64_t unk140;                        // 140
    uint64_t unk148;                        // 148
    uint64_t unk150;                        // 150
    uint64_t unk158;                        // 158
    uint64_t unk160;                        // 160
    uint64_t unk168;                        // 168
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    uint64_t unk2d0;                        // 2d0
    uint64_t unk2d8;                        // 2d8
    uint64_t unk2e0;                        // 2e0
    uint64_t unk2e8;                        // 2e8
    uint64_t unk2f0;                        // 2f0
    uint64_t unk2f8;                        // 2f8
    uint64_t unk300;                        // 300
    uint64_t unk308;                        // 308
    uint64_t unk310;                        // 310
    uint64_t unk318;                        // 318
    uint64_t unk320;                        // 320
    uint64_t unk328;                        // 328
    uint64_t unk330;                        // 330
    uint64_t unk338;                        // 338
    uint64_t unk340;                        // 340
    uint64_t unk348;                        // 348
    uint64_t unk350;                        // 350
    uint64_t unk358;                        // 358
    uint64_t unk360;                        // 360
    uint64_t unk368;                        // 368
    uint64_t unk370;                        // 370
    uint64_t unk378;                        // 378
    uint64_t unk380;                        // 380
    uint64_t unk388;                        // 388
    uint64_t unk390;                        // 390
    uint64_t unk398;                        // 398
    uint64_t unk3a0;                        // 3a0
    uint64_t unk3a8;                        // 3a8
    uint64_t unk3b0;                        // 3b0
    uint64_t unk3b8;                        // 3b8
    uint64_t unk3c0;                        // 3c0
    uint64_t unk3c8;                        // 3c8
    uint64_t unk3d0;                        // 3d0
    uint64_t unk3d8;                        // 3d8
    uint64_t unk3e0;                        // 3e0
    uint64_t unk3e8;                        // 3e8
    uint64_t unk3f0;                        // 3f0
    uint64_t unk3f8;                        // 3f8
    uint64_t unk400;                        // 400
    uint64_t unk408;                        // 408
    uint64_t unk410;                        // 410
    uint64_t unk418;                        // 418
    uint64_t unk420;                        // 420
    uint64_t unk428;                        // 428
    uint64_t unk430;                        // 430
    uint64_t unk438;                        // 438
    uint64_t unk440;                        // 440
    uint64_t unk448;                        // 448
    uint64_t unk450;                        // 450
    uint64_t unk458;                        // 458
    uint64_t unk460;                        // 460
    uint64_t unk468;                        // 468
    uint64_t unk470;                        // 470
    uint64_t unk478;                        // 478
    uint64_t unk480;                        // 480
    uint64_t unk488;                        // 488
    uint64_t unk490;                        // 490
    uint64_t unk498;                        // 498
    uint64_t unk4a0;                        // 4a0
    // src: reasoned name (the menu's text field that shows the current name)
    Scaleform::GFx::Value CurrentNameText;  // 4a8
};

// src: PC_PDB_2019 0x140baca10
void RobotModMenu::RenameCurrent(const char* apNewName)
{
    // Look up the robot being built at the workbench.
    // Q14: the looked-up pointer is copied into a second holder that owns the release; one holder with a
    // destructor handed straight to the lookup compiles to different code (210 bytes, other saved registers).
    BSScopedHandleRef<TESObjectREFR> sprobot(LookupRefByHandle(BuildABot::QBuildRobot()));
    if (sprobot) {
        // Only an actor can be renamed.
        Actor* pRobot = (sprobot->cFormType == 0x41) ? static_cast<Actor*>(sprobot.m_pObject) : 0;
        if (pRobot) {
            // Store the new name on the robot's extra data, refresh the actor value, then show the name.
            pRobot->spExtraList->SetOverrideName(apNewName);
            if (DAT_145a68798)
                pRobot->actorValueOwner.SetActorValue(*DAT_145a68798, DAT_142c48d60);
            UIUtils::SetText(CurrentNameText, GetCurrentName(), false, false);
        }
    }
}
}   // namespace f4m_140baca10

// @f4 0x140baccc0
namespace f4m_140baccc0 {
// src: PC_PDB_2019 0x140baccc0

class TBO_InstanceData;

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    volatile long m_uiRefCount;
};

class TESObjectREFR
{
public:
    uint8_t pad00[0x20];
    BSHandleRefObject handleRef;
    uint8_t pad30[0xb0];
    uint64_t pObjectReference;
    uint8_t padE8[0x18];
    ExtraDataList* extraList;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->handleRef.DecRefCount();
    }

    void Reset(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->handleRef.IncRefCount();
            if (m_pObject)
                m_pObject->handleRef.DecRefCount();
            m_pObject = apObject;
        }
    }

    T* m_pObject;
};

template <unsigned int IDBits = 21, unsigned int AgeBits = 5>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : m_iBits(0) {}
    uint32_t m_iBits;
};

class HandleManager;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    NiPointer<T> get() const;

    Handle m_Handle;
};

struct HandleEntry
{
    uint32_t uiHandle;
    TESObjectREFR* pObject;
};

extern BSSpinLock g_HandleLock;
extern HandleEntry g_HandleTable[];

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiBits = arHandle.m_Handle.m_iBits;
        if (uiBits == 0)
        {
            arSmartPointer.Reset(0);
            return false;
        }
        BSAutoLock<BSSpinLock> kLock(g_HandleLock);
        uint32_t uiIndex = uiBits & 0xFFFFF;
        HandleEntry& entry = g_HandleTable[uiIndex];
        if (entry.uiHandle == uiBits && entry.pObject)
        {
            arSmartPointer.Reset(entry.pObject);
            return true;
        }
        arSmartPointer.Reset(0);
        return false;
    }
};

template <class T, class Handle>
inline NiPointer<T> BSPointerHandle<T, Handle>::get() const
{
    NiPointer<T> spObject;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, spObject);
    return spObject;
}

namespace BuildABot
{
    BSPointerHandle<TESObjectREFR> QBuildRobot();
}

extern uint64_t DAT_145adc630;
extern TBO_InstanceData* DAT_145adc638;

class RobotModMenu
{
protected:
    virtual void SetDataForConditionCheck();
};

// src: PC_PDB_2019 0x140baccc0
void RobotModMenu::SetDataForConditionCheck()
{
    NiPointer<TESObjectREFR> sprobot = BuildABot::QBuildRobot().get();
    DAT_145adc630 = sprobot.m_pObject->pObjectReference;
    DAT_145adc638 = sprobot.m_pObject->extraList->GetInstanceData();
}
}   // namespace f4m_140baccc0
