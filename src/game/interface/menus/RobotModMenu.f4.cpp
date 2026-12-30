// Functions of game/interface/menus/RobotModMenu in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "BSScrapArray.h"
#include <new>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSReadWriteLock.h"
#include "BSPointerHandle.h"
#include "BSExtraData.h"
#include "shared/IMenu.h"
#include "shared/MemberValue.h"
#include "Actor.h"
#include "shared/HandleManager.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "NiAVObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "ActorValueOwner.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/TESObjectWEAP.h"
#include "BSTSingletonImplicit.h"
#include "NiPointer.h"
#include "types/EffectItem.h"
#include "types/BGSKeyword.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/TBO_InstanceData.h"
#include "types/ExtraDataList.h"
#include "types/BaseExtraList.h"
#include "enums/BSContainer.h"

// @f4 0x140baad50  game/interface/menus/RobotModMenu.cpp:893
namespace ns_RobotModMenu_FillModSlotList {
// Refills a menu's Scaleform entry list: clears the "entryList" array of the
// given object, converts every stored entry into it, resets the item filter
// and stores the list and its count back on the object.

struct Value;
bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* objInterface, void* data, const char* name, Value* val, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* objInterface, void* data, const char* name, const Value* val, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objInterface, Value* val, void* data);
bool Scaleform_GFx_Value_ObjectInterface_RemoveElements(void* objInterface, void* data, uint32_t index, int32_t count);
uint32_t Scaleform_GFx_Value_ObjectInterface_GetArraySize(void* objInterface, void* data);

struct Value
{
    void*    pObjectInterface;
    uint32_t type;
    union {
        int32_t iValue;
        void*   pData;
    } value;
    uint64_t dataAux;            // 18

    Value() : pObjectInterface(0), type(0) {}
    Value(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, value.pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    bool IsManagedValue() const { return (bool)((type >> 6) & 1); }
    bool IsUndefined() const { return (type & 0x8f) == 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0x0a; }

    bool GetMember(const char* name, Value* val)
    {
        return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, value.pData, name, val, IsDisplayObject());
    }

    bool SetMember(const char* name, const Value& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }

    bool ClearElements()
    {
        return Scaleform_GFx_Value_ObjectInterface_RemoveElements(pObjectInterface, value.pData, 0, -1);
    }

    uint32_t GetArraySize()
    {
        return Scaleform_GFx_Value_ObjectInterface_GetArraySize(pObjectInterface, value.pData);
    }
};

struct MenuEntry
{
    void* object;
    void* owner;

    MenuEntry(const MenuEntry& source) : object(source.object), owner(source.owner) {}
};

struct MenuEntryArray
{
    MenuEntry* data;             // 00
    uint64_t   capacity;         // 08
    uint32_t   size;             // 10

    MenuEntry* begin() { return size == 0 ? 0 : data; }
    MenuEntry* end() { return size == 0 ? 0 : data + size; }
};

struct RobotModMenu
{
    uint8_t        pad000[0x440];
    MenuEntryArray SlotObjects;      // 440
};

struct EntryVisitor
{
    RobotModMenu* menu;
    Value*  list;
};

int RobotModMenu_lambda_b2d2a9ef_operator_call(EntryVisitor* visitor, MenuEntry entry);

void RobotModMenu_FillModSlotList(RobotModMenu* menu, Value* arModList)
{
    Value entryList;
    if (!arModList->IsUndefined() && arModList->GetMember("entryList", &entryList)) {
        entryList.ClearElements();
        {
            EntryVisitor visitor;
            visitor.menu = menu;
            visitor.list = &entryList;
            MenuEntry* it = menu->SlotObjects.begin();
            MenuEntry* end = menu->SlotObjects.end();
            for (; it != end; ++it) {
                if (RobotModMenu_lambda_b2d2a9ef_operator_call(&visitor, *it) != 1)
                    break;
            }
        }
        Value filterer;
        arModList->GetMember("filterer", &filterer);
        filterer.SetMember("itemFilter", 1);
        arModList->SetMember("entryList", entryList);
        arModList->SetMember("entryListCount", (int32_t)entryList.GetArraySize());
    }
}
}   // namespace ns_RobotModMenu_FillModSlotList

// @f4 0x140baafc0  game/interface/menus/RobotModMenu.cpp:363
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_RobotModMenu_ShouldShowModSlot_uchar {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS


namespace BSContainer {
enum ForEachResult { STOP, CONTINUE };
}



template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}

    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
};

template <class T>
class NiPointer;

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& handle, NiPointer<TESObjectREFR>& smartPointer);

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const BSPointerHandle<T>& handle) : m_pObject(0) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this); }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)   // Q14: the pointer is stored before and after counting
    {
        T* object = other.m_pObject;
        if (object)
            object->IncRefCount();
        m_pObject = object;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    explicit BSTArray(uint32_t capacity) { InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), capacity, sizeof(T)); }
    ~BSTArray()
    {
        if (this->data) {
            DestroyItems(static_cast<T*>(this->data), size);
            this->Deallocate();
            size = 0;
        }
    }

    static void DestroyItems(T* items, uint32_t count)
    {
        for (uint32_t i = 0; i < count; ++i)
            items[i].~T();
    }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    uint32_t QSize() const { return size; }
    T* begin()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->data);
    }
    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->data) + size;
    }
    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (&(*this)[index]) T(item);
        return index;
    }
    template <class F>
    void ForEach(F& function)
    {
                T* position = begin();
        T*& it = position;   // Q14: the walk goes through a reference
        for (T* last = end(); it != last; ++it) {
            if (function(*it) != BSContainer::CONTINUE)
                break;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
    explicit BSScrapArray(uint32_t capacity) : BSTArray<T, BSScrapArrayAllocator>(capacity) {}
};

namespace BuildABot {
struct ModChoice;

struct ModTreeNode {
    uint64_t unk00[4];
    BSTArray<ModChoice*> choices;
    uint64_t unk38[2];
    uint32_t selected;
};

BSPointerHandle<TESObjectREFR> QBuildRobot();
}

class RobotModMenu;

// The functions below take the variables of ShouldShowModSlot they work on.
struct FindNode {
    const BGSKeyword*& keyword;
    unsigned char& index;
    BuildABot::ModTreeNode*& node;
    FindNode(const BGSKeyword*& a, unsigned char& b, BuildABot::ModTreeNode*& c) : keyword(a), index(b), node(c) {}
};

struct EvalContainer;
struct AddModChoices;
BSContainer::ForEachResult RobotModMenu_lambda_5eb30346_operator_call(const EvalContainer* function, NiPointer<TESObjectREFR>& container);
void RobotModMenu_lambda_7a8aad27_operator_call(const AddModChoices* function, BuildABot::ModChoice* choice);

struct EvalContainer {
    RobotModMenu* menu;
    NiPointer<TESObjectREFR>& robot;
    bool& result;
    const BGSKeyword*& keyword;
    BuildABot::ModTreeNode*& node;
    EvalContainer(RobotModMenu* a, NiPointer<TESObjectREFR>& b, bool& c, const BGSKeyword*& d, BuildABot::ModTreeNode*& e)
        : menu(a), robot(b), result(c), keyword(d), node(e) {}
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR>& container) const { return RobotModMenu_lambda_5eb30346_operator_call(this, container); }
};

struct AddModChoices {
    RobotModMenu* menu;
    NiPointer<TESObjectREFR>& robot;
    BuildABot::ModChoice*& currentSelectedMod;
    bool& result;
    AddModChoices(RobotModMenu* a, NiPointer<TESObjectREFR>& b, BuildABot::ModChoice*& c, bool& d)
        : menu(a), robot(b), currentSelectedMod(c), result(d) {}
    void operator()(BuildABot::ModChoice* choice) const { RobotModMenu_lambda_7a8aad27_operator_call(this, choice); }
};

class BuildABotManager;
extern BuildABotManager* BuildABot_pModRootNode;
void BuildABot_ForEachModSlot_lambda_7eea1bc8(BuildABotManager* manager, const FindNode& function);

class RobotModMenu {
protected:
    bool ShouldShowModSlot(const BGSKeyword* apKeyword, unsigned char aIndex);

    uint64_t unk000[28];
    NiPointer<TESObjectREFR> spInventoryRef;
};

// src: PC_PDB_2019 0x140baafc0
bool RobotModMenu::ShouldShowModSlot(const BGSKeyword* apKeyword, unsigned char aIndex)
{
    NiPointer<TESObjectREFR> sprobot(BuildABot::QBuildRobot());
    bool bretVal = false;
    BSScrapArray<NiPointer<TESObjectREFR> > containerToEvalA(1);
    containerToEvalA.Add(spInventoryRef);

    BuildABot::ModTreeNode* pnode = 0;
    FindNode findNode(apKeyword, aIndex, pnode);
    BuildABot_ForEachModSlot_lambda_7eea1bc8(BuildABot_pModRootNode, findNode);

    BuildABot::ModChoice* pcurrentSelectedMod = pnode && pnode->selected < pnode->choices.QSize() ? pnode->choices[pnode->selected] : 0;
    EvalContainer evalContainer(this, sprobot, bretVal, apKeyword, pnode);
    containerToEvalA.ForEach(evalContainer);

    if (!bretVal && pnode) {
        AddModChoices addModChoices(this, sprobot, pcurrentSelectedMod, bretVal);
        for (BuildABot::ModChoice* choice : pnode->choices) {
            if (choice)
                addModChoices(choice);
        }
    }
    return bretVal;
}
}   // namespace ns_RobotModMenu_ShouldShowModSlot_uchar
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140bab280  game/interface/menus/RobotModMenu.cpp:1004
namespace ns_RobotModMenu_SwitchMod {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_Array = 9,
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
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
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
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    int GetInt() const { return mValue.IValue; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }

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

// A pair of values.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

// A form with a typed value, as kept in a recipe.  src: PC_PDB_2019 (class name)
class BGSTypedFormValuePair {
public:
    // The value of a pair.  src: PC_PDB_2019 (class name)
    union SharedVal {
        unsigned int i;
        float f;
    };
};

// A list of recipe parts.  src: reasoned (a BSTArray: data +0, capacity +8, size +10)
struct RecipeArray {
    typedef BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> value_type;
    value_type* begin() const { return size == 0 ? 0 : data; }
    value_type* end() const { return size == 0 ? 0 : data + size; }
    value_type* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
};

// Object modifications.  src: PC_PDB_2019 (namespace names)
namespace BGSMod {
    namespace Attachment {
        class Mod;
    }
}

// The robot workbench.  src: PC_PDB_2019 (namespace name)
namespace BuildABot {
    // src: PC_PDB_2019 (bound name)
    void QueuePreviewMod(const BGSMod::Attachment::Mod* newMod, const BGSMod::Attachment::Mod* oldMod);
}

// The robot workbench's tree of mod slots.  src: reasoned (a list of nodes +20, size +30, the current index +48)
class ModTree {
public:
    // The node being shown, if any.  src: reasoned
    void* GetCurrentNode() const { return currentIndex < nodeCount ? nodes[currentIndex] : 0; }

    uint8_t pad00[0x20];
    void** nodes;              // +20
    uint32_t nodeCapacity;
    uint32_t pad2C;
    uint32_t nodeCount;        // +30
    uint8_t pad34[0x14];
    uint32_t currentIndex;     // +48
};
// The mod slot tree.  src: reasoned
extern ModTree* BuildABot_pCurrentModNode;

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;               // +20
    void* uiMovie;                               // +40
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name); layout src: reasoned
class WorkbenchMenuBase : public IMenu {
public:
    // One possible modification.  src: PC_PDB_2019 (class name); layout src: reasoned (0x38 bytes)
    struct ModChoiceData {
        const BGSMod::Attachment::Mod* mod;      // +00
        void* recipe;                            // +08
        RecipeArray* requiredItems;              // +10
        uint8_t pad18[0x20];
    };

    uint8_t pad48[0x288];
    struct {
        ModChoiceData* data;
        uint32_t capacity;
        uint32_t pad0C;
        uint32_t size;
    } modChoiceArray;                            // +2D0
    uint32_t modChoiceIndex;                     // +2E8
    uint32_t lastModChoiceIndex;                 // +2EC
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and layout)
class ExamineMenu : public WorkbenchMenuBase {
public:
    uint8_t pad2F0[0x1f8];
    Scaleform::GFx::Value ModChoiceList;         // +4E8
};

class RobotModMenu;

// The lambda that adds one recipe part to the robot's preview, written as a class named after its type (lambda
// types cannot be named); it calls its out-of-line body.  src: PC_PDB_2019 (class name)
struct _lambda_4b98dd3bcad6846856d46cea22ab982b_ {
    Scaleform::GFx::Value& aEntryList;
    RobotModMenu* menu;
    BSContainer::ForEachResult operator()(TESForm* form, BGSTypedFormValuePair::SharedVal value)
    {
        return RobotModMenu_lambda_4b98dd3b_operator_call(form, value);
    }
    // _lambda_4b98dd3bcad6846856d46cea22ab982b_::operator()  // src: PC_PDB_2019 0x140bb0180
    BSContainer::ForEachResult RobotModMenu_lambda_4b98dd3b_operator_call(TESForm* form, BGSTypedFormValuePair::SharedVal value);
};

// The menu that modifies a robot.  src: PC_PDB_2019 (class name)
class RobotModMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    virtual void SwitchMod(int aiIndex, Scaleform::GFx::Value& aEntryList);
    void SetCurrentModTreeNode();
};

// Switches the robot's selected modification: remembers the one now equipped, selects the one at the index (or the
// first), queues the robot's preview of the change and goes through the new one's recipe parts.
// src: PC_PDB_2019 0x140bab280
void RobotModMenu::SwitchMod(int aiIndex, Scaleform::GFx::Value& aEntryList)
{
    SetCurrentModTreeNode();
    Scaleform::GFx::Value entryList;
    ModChoiceList.GetMember("entryList", &entryList);
    unsigned int equipped = unsigned int(-1);
    if (entryList.IsArray()) {
        for (unsigned int i = 0; equipped == unsigned int(-1) && i < entryList.GetArraySize(); ++i) {
            Scaleform::GFx::Value element;
            Scaleform::GFx::Value equipState;
            entryList.GetElement(i, &element);
            element.GetMember("equipState", &equipState);
            if (equipState.IsInt() && equipState.GetInt() > 0) {
                equipped = i;
            }
        }
    }
    if (equipped == unsigned int(-1)) {
        equipped = modChoiceIndex;
    }
    lastModChoiceIndex = equipped;
    if (aiIndex >= 0 && aiIndex < int(modChoiceArray.size)) {
        modChoiceIndex = aiIndex;
    } else {
        modChoiceIndex = 0;
    }
    if (modChoiceIndex < modChoiceArray.size) {
        const BGSMod::Attachment::Mod* oldMod =
            BuildABot_pCurrentModNode && !BuildABot_pCurrentModNode->GetCurrentNode() ? 0 : modChoiceArray.data[equipped].mod;
        BuildABot::QueuePreviewMod(modChoiceArray.data[modChoiceIndex].mod, oldMod);
        _lambda_4b98dd3bcad6846856d46cea22ab982b_ lambda = { aEntryList, this };
        if (modChoiceArray.data[modChoiceIndex].recipe) {
            RecipeArray* items = modChoiceArray.data[modChoiceIndex].requiredItems;
            if (items) {
                RecipeArray::value_type* it = items->begin();
                RecipeArray::value_type* end = items->end();
                for (; it != end; ++it) {
                    if (lambda(it->first, it->second) == BSContainer::kStop) {
                        break;
                    }
                }
            }
        }
    }
}
}   // namespace ns_RobotModMenu_SwitchMod

// @f4 0x140babbd0  game/interface/menus/RobotModMenu.cpp:480
namespace ns_RobotModMenu_BuildPossibleModList {

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle;
template <class T> class NiPointer;
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) throw();
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  template <class H> explicit NiPointer(const H &h) : m_pObject(0) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(h, *this); }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern ObjectRefHandle BuildABot_QBuildRobot() throw();

extern void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator *self) throw();

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *pbegin() {
    T *p = 0;
    if (size != 0)
      p = static_cast<T *>(data);
    return p;
  }
  T *pend() { return size == 0 ? 0 : static_cast<T *>(data) + size; }
  typedef BSTArrayIterator<T> iterator;
  iterator begin() throw() {
    T *first = 0;
    if (size)
      first = static_cast<T *>(data);
    return iterator(first);
  }
  iterator end() throw() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(data) + size;
    return iterator(last);
  }
  void range(T *&b, T *&e) {
    b = pbegin();
    e = pend();
  }
  void clear() {
    T *items = static_cast<T *>(data);
    if (items) {
      unsigned count = size;
      if (count != 0) {
        unsigned long long n = count;
        do {
          items->~T();
          ++items;
          --n;
        } while (n != 0);
      }
      BSTArrayHeapAllocator_Deallocate(this);
      size = 0;
    }
  }
};

namespace BuildABot {
class ModTreeNode {
public:
  char pad[0x20];
  BSTArray<ModTreeNode *> children; // 0x20
  char pad38[0x48 - 0x38];
  unsigned uiCurrentChild; // 0x48
  ModTreeNode *GetCurrentChild() {
    return uiCurrentChild < children.size ? static_cast<ModTreeNode **>(children.data)[uiCurrentChild] : 0;
  }
};
} // namespace BuildABot
using BuildABot::ModTreeNode;
extern bool BuildABot_ModTreeNode_RemoveModsWithoutRecipes(ModTreeNode *self) throw();
extern ModTreeNode *BuildABot_pCurrentModNode;

class WorkbenchMenuBase {
public:
  struct ModChoiceData {
    ~ModChoiceData() throw();
    char raw[0x38];
  };
};

class BGSConstructibleObject;
struct DataHandler {
  char pad[0xdd0];
  BSTArray<BGSConstructibleObject *> recipes;
};
extern DataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class RobotModMenu;
struct AddModChoices {
  RobotModMenu *self;
  NiPointer<TESObjectREFR> *sprobot;
  ModTreeNode **pcurrentSelectedMod;
  TESBoundObject **apObj;
};
struct ForEachRecipe {
  RobotModMenu *self;
  NiPointer<TESObjectREFR> *sprobot;
  ModTreeNode **pcurrentSelectedMod;
  TESBoundObject **apObj;
};
extern void RobotModMenu_lambda_6541e57d_operator_call(AddModChoices *self, ModTreeNode *apNode) throw();
extern int RobotModMenu_lambda_c1e4ca27_operator_call(ForEachRecipe *self, BGSConstructibleObject *apRecipe) throw();

class ExamineMenu {
public:
  virtual ~ExamineMenu();

protected:
  void SortModChoiceArray() throw();

public:
  char pad08[0x2d0 - 8];
  BSTArray<WorkbenchMenuBase::ModChoiceData> ModChoiceArray; // 0x2d0
};

class RobotModMenu : public ExamineMenu {
public:
  virtual void BuildPossibleModList(TESBoundObject *apObj);
};

// src: PC_PDB_2019 0x140babbd0
void RobotModMenu::BuildPossibleModList(TESBoundObject *apObj) {
  NiPointer<TESObjectREFR> sprobot(BuildABot_QBuildRobot());
  ModChoiceArray.clear();
  if (BuildABot_pCurrentModNode)
    BuildABot_ModTreeNode_RemoveModsWithoutRecipes(BuildABot_pCurrentModNode);
  ModTreeNode *pcurrentSelectedMod = BuildABot_pCurrentModNode ? BuildABot_pCurrentModNode->GetCurrentChild() : 0;
  if (BuildABot_pCurrentModNode) {
    AddModChoices addModChoices = {this, &sprobot, &pcurrentSelectedMod, &apObj};
    ModTreeNode **it;
    ModTreeNode **e;
    BuildABot_pCurrentModNode->children.range(it, e);
    for (; it != e; ++it)
      if (*it)
        RobotModMenu_lambda_6541e57d_operator_call(&addModChoices, *it);
  } else {
    ForEachRecipe forEachRecipe = {this, &sprobot, &pcurrentSelectedMod, &apObj};
    for (BGSConstructibleObject *pRecipe : BSTSingletonSDMBase_pinstanceS_TESDataHandler->recipes)
      if (pRecipe && !RobotModMenu_lambda_c1e4ca27_operator_call(&forEachRecipe, pRecipe))
        break;
  }
  SortModChoiceArray();
}
}   // namespace ns_RobotModMenu_BuildPossibleModList

// @f4 0x140babe10  game/interface/menus/RobotModMenu.cpp:272
namespace ns_RobotModMenu_RegisterMenuComponents {
namespace Scaleform {
namespace GFx {
class Movie;
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectAddRef(Value* value, void* data);
        void ObjectRelease(Value* value, void* data);
    };

    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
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
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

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

// The movie's calls into the game.  src: PC_PDB_2019 (class name)
class FunctionHandler {
public:
    // The arguments of one call.  src: PC_PDB_2019 (class name)
    struct Params;
};
}  // namespace GFx
}  // namespace Scaleform

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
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
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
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
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();

    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;                    // +20
    uint8_t pad40[0x2b0];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    bool bRepairing;                                  // +2F0
    bool bQueueHide;                                  // +2F1
    bool bHiding;                                     // +2F2
    uint8_t pad2F3[0x4d];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (vtable entry names)
    virtual void UpdateModSlotList();
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& params);

public:
    uint8_t pad340[0x4d0];
};

// The menu that modifies a robot.  src: PC_PDB_2019 (class name)
class RobotModMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& params);
    void ShowBaseBotConfirm(bool abShow);

public:
    uint8_t pad810[0x58];
    bool bHeadTracking;                               // +868  src: PC_PDB_2019 (field names)
    bool bBotInitialized;                             // +869
    bool bBaseBotBuilt;                               // +86A  src: PC_PDB_2019 (field name)
    uint8_t pad86B[5];
};

// Registers the menu's parts: the examine menu's, then the robot's mod slots, the labels of the build button, the
// slot list and the mod list, and the slot mode; asks for a base robot when none is being made yet.
// src: PC_PDB_2019 0x140babe10
void RobotModMenu::RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& arParams)
{
    ExamineMenu::RegisterMenuComponents(arParams);
    UpdateModSlotList();
    Scaleform::GFx::Value str("$BUILD");
    menuObj.SetMember("BuildOverrideText", str);
    Scaleform::GFx::Value gfxlabel("$MOD SLOTS");
    menuObj.Invoke("SetModSlotsLabel", 0, &gfxlabel, 1);
    gfxlabel = "$InventoryCategoryMods";
    menuObj.Invoke("SetModsLabel", 0, &gfxlabel, 1);
    menuObj.Invoke("InventoryModeToSlotsMode");
    if (!bBaseBotBuilt && !bQueueHide && !bHiding) {
        ShowBaseBotConfirm(false);
    }
}
}   // namespace ns_RobotModMenu_RegisterMenuComponents

// @f4 0x140bac040  game/interface/menus/RobotModMenu.cpp:300
namespace ns_RobotModMenu_UpdateModSlotList {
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
struct SmartPtr {
    SmartPtr() : object(0) {}
    SmartPtr& operator=(SmartPtr&& other)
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
    ~SmartPtr()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    TESObjectREFR* object;
};
// Finds the object of a handle (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer).
// src: PC_PDB_2019 0x14000ac90 (called by the name the symbol map binds)
bool ResolveHandle(const unsigned int* handle, SmartPtr& object);
// The lookup, as the handle manager's template inlines it.  src: reasoned
inline SmartPtr GetSmartPointer(const BSPointerHandle<TESObjectREFR>& handle)
{
    SmartPtr object;
    ResolveHandle(&handle.handle, object);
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
extern const char str_selectedIndex[];
extern const char str_RequestUpdate[];

// Rebuilds the list of modification slots of the robot: the components of a misc item, or the mods of the robot's
// part, keeping the selection on the chosen slot.
// src: PC_PDB_2019 0x140bac040
void RobotModMenu::UpdateModSlotList()
{
    TESBoundObject* object = GetCurrentObj();
    SmartPtr sprobot;
    sprobot = GetSmartPointer(BuildABot::QBuildRobot());
    if (object) {
        ComponentFunctor.components.clear();
        SlotObjects.reset();
        if (object->formType == kMISC) {
            FindMiscItemComponents(object);
        } else if (sprobot.object) {
            FindWeaponMods(object, ModSlotList);
            Scaleform::GFx::Value currentSlotObjectIndex;
            Scaleform::GFx::Value weapIndex(uiSlotObjectIndex);
            if (ModSlotList.GetMember(str_selectedIndex, &currentSlotObjectIndex) && currentSlotObjectIndex.IsInt() && currentSlotObjectIndex.GetInt() == -1) {
                weapIndex = Scaleform::GFx::Value(0u);
                ModSlotList.SetMember(str_selectedIndex, weapIndex);
            }
            ModSlotList.Invoke(str_RequestUpdate, 0, &weapIndex, 1);
        }
        if (uiSlotObjectIndex > SlotObjects.size) {
            uiSlotObjectIndex = 0;
        }
        bQueueItemHighlight = false;
    }
}
}   // namespace ns_RobotModMenu_UpdateModSlotList

// @f4 0x140bac360  game/interface/menus/RobotModMenu.cpp:758
namespace ns_RobotModMenu_FindWeaponMods {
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
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // src: PC_PDB_2019 (bound name)
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: PC_PDB_2019 (cbuffer, uiinitFence)
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

class TESBoundObject;

// The robot workbench.  src: PC_PDB_2019 (namespace name)
namespace BuildABot {
    // One node of the robot's tree of mod slots.  src: PC_PDB_2019 (class name)
    class ModTreeNode;
}

// The do-nothing visitor of a hash map's entries.  src: PC_PDB_2019 (bound name
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject*,BuildABot::ModTreeNode*,...>>::NoOpFunctor)
void BSTScatterTableKernel_NoOpFunctor_BuildABot(NiAVObject*& key, BuildABot::ModTreeNode*& value);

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
                    BSTScatterTableKernel_NoOpFunctor_BuildABot(entry->key, entry->value);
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
extern BGSListForm* RobotWorkBench_SlotSubLists_pForm;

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
    BSContainer::ForEachResult operator()(TESForm* form) { return RobotModMenu_lambda_6230ca1a_operator_call(form); }
    // _lambda_6230ca1aedcd4913f47982be3879aa07_::operator()  // src: PC_PDB_2019 0x140baf510
    BSContainer::ForEachResult RobotModMenu_lambda_6230ca1a_operator_call(TESForm* form);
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
    BGSListForm* categories = RobotWorkBench_SlotSubLists_pForm;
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
}   // namespace ns_RobotModMenu_FindWeaponMods

// @f4 0x140bac560  game/interface/menus/RobotModMenu.cpp:602
namespace ns_RobotModMenu_GetObjectInstanceExtra {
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



// A BSTArray of event sinks on the heap allocator.
struct Unknown_SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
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
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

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
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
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
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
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
}   // namespace ns_RobotModMenu_GetObjectInstanceExtra

// @f4 0x140bac660  game/interface/menus/RobotModMenu.cpp:342
namespace ns_RobotModMenu_GetCurrent3D {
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

// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    // vtable slots 0x008-0x458 are not used here
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk190();
    virtual void Unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk260();
    virtual void Unk268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk380();
    virtual void Unk388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk458();
    virtual NiAVObject* Get3D() const;

    TESFileArray* sourceFiles;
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


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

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
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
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
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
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
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprobot(BuildABot::QBuildRobot());
    if (sprobot) {
        return sprobot->Get3D();
    }
    return nullptr;
}
}   // namespace ns_RobotModMenu_GetCurrent3D

// @f4 0x140bac740  game/interface/menus/RobotModMenu.cpp:1264
namespace ns_RobotModMenu_UpdateItemList {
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
extern BGSListForm* RobotWorkBench_TopSlotList_pForm;

class RobotModMenu;

// The lambda that adds one category to the item list, written as a class named after its type (lambda types cannot
// be named); it calls its out-of-line body.  src: PC_PDB_2019 (class name)
struct _lambda_ffce3b7b4b8639d53ede820ea6f38e1c_ {
    RobotModMenu* menu;
    Scaleform::GFx::Value& newItemObj;
    Scaleform::GFx::Value& itemListArray;
    BSContainer::ForEachResult operator()(BGSKeyword* keyword) { return RobotModMenu_lambda_ffce3b7b_operator_call(keyword); }
    // _lambda_ffce3b7b4b8639d53ede820ea6f38e1c_::operator()  // src: PC_PDB_2019 0x140bb0420
    BSContainer::ForEachResult RobotModMenu_lambda_ffce3b7b_operator_call(BGSKeyword* keyword);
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
    BGSListForm* categories = RobotWorkBench_TopSlotList_pForm;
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
}   // namespace ns_RobotModMenu_UpdateItemList

// @f4 0x140bac980  game/interface/menus/RobotModMenu.cpp:1298
namespace ns_RobotModMenu_GetCurrentName {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    TESFileArray* sourceFiles;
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


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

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
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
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
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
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
}   // namespace ns_RobotModMenu_GetCurrentName

// @f4 0x140baca10  game/interface/menus/RobotModMenu.cpp:1309
namespace ns_RobotModMenu_RenameCurrent {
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


// src: RTTI (ActorValueOwner)
// src: PC_PDB_2019 0x14042e840 (ActorValueOwner::SetActorValue, slot 9 of the Actor table for this base)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual void GetActorValue(); virtual void GetPermanentActorValue(); virtual void GetBaseActorValue(); virtual void SetBaseActorValue();
    virtual void ModBaseActorValue(); virtual void ModActorValue(); virtual void GetModifier(); virtual void RestoreActorValue();
    virtual void SetActorValue(const ActorValueInfo& akInfo, float afValue);   // src: PC_PDB_2019 0x14042e840
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class BGSInventoryList;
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
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: PC_PDB_2019 (TESObjectREFR tail: parent cell, rotation, position, base object, loaded data,
    // inventory, extra data; 0x110 bytes)
    TESObjectCELL* parentCell;                       // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    TESForm* data_objectReference;          // e0
    uint64_t unke8;                         // e8
    LOADED_REF_DATA* pLoadedData;                      // f0
    BGSInventoryList* pInventoryList;                   // f8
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
extern ActorValueInfo* RobotRenamed_AV_pForm;
// src: reasoned name (the value it is set to)
extern const float real_3f800000;

// src: RTTI (RobotModMenu: ExamineMenu at 0, BSTEventSink<ActorCPMEvent> at 810; 0x870 bytes)
// src: PC_PDB_2019 (GetCurrentName in virtual slot 2c, RenameCurrent in slot 2d of the primary virtual table)
class RobotModMenu
{
public:
    virtual ~RobotModMenu();
    virtual void Call(); virtual void MapCodeObjectFunctions(); virtual void ProcessMessage(); virtual void AdvanceMovie();
    virtual void PreDisplay(); virtual void PostDisplay(); virtual void PassesRenderConditionText(); virtual void SetIsTopButtonBar();
    virtual void OnMenuStackChanged(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer(); virtual void SetViewportRect(); virtual void AppendShaderFXInfos(); virtual void OnHideMenu();
    virtual void UpdateMenu(); virtual void BuildCanceled(); virtual void BuildConfirmed(); virtual void GetWorkbenchHasInventory();
    virtual void QCurrentModChoiceData(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void BuildPossibleModList();
    virtual void SwitchMod(); virtual void NextItemPart(); virtual void PreviousItemPart(); virtual void AttachModToPreview();
    virtual void GetInitialObjectInstanceExtra(); virtual void GetObjectInstanceExtra(); virtual void GetItemExtraDataList(); virtual void HighlightWeaponPart();
    virtual void ResetHighlight(); virtual void Virtual2a(); virtual void Virtual2b();

protected:
    virtual const char* GetCurrentName();   // src: PC_PDB_2019 0x140bac980
    virtual void RenameCurrent(const char* apNewName);

public:
    uint64_t unk008;                        // 008
    uint64_t unk010;                        // 010
    uint64_t unk018;                        // 018
    uint64_t MenuObj_pObjectInterface;                        // 020
    uint64_t unk028;                        // 028
    uint64_t MenuObj_mValue;                        // 030
    uint64_t MenuObj_DataAux;                        // 038
    uint64_t pUIMovie_pObject;                        // 040
    uint64_t CustomRendererName_pData;                        // 048
    uint64_t MenuName_pData;                        // 050
    uint64_t unk058;                        // 058
    uint64_t unk060;                        // 060
    uint64_t unk068;                        // 068
    uint64_t ShaderFXObjectsA_pBuffer;                        // 070
    uint64_t unk078;                        // 078
    uint64_t unk080;                        // 080
    uint64_t pFilterHolder__Myptr;                        // 088
    uint64_t pButtonHintBar_mc__Myptr;                        // 090
    uint64_t CachedColorFXInfosA_pBuffer;                        // 098
    uint64_t unk0a0;                        // 0a0
    uint64_t unk0a8;                        // 0a8
    uint64_t CachedBackgroundFXInfosA_pBuffer;                        // 0b0
    uint64_t unk0b8;                        // 0b8
    uint64_t unk0c0;                        // 0c0
    uint64_t unk0c8;                        // 0c8
    uint64_t MenuHUDMode_AlignedBuffer;                        // 0d0
    uint64_t unk0d8;                        // 0d8
    uint64_t spSharedContainerRef_m_pObject;                        // 0e0
    uint64_t spWorkbenchContainerRef_m_pObject;                        // 0e8
    uint64_t SharedContainersA_pBuffer;                        // 0f0
    uint64_t unk0f8;                        // 0f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
    uint64_t unk110;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint64_t unk130;                        // 130
    uint64_t unk138;                        // 138
    uint64_t _3DModelManager_LoadedModelsA_pBuffer;                        // 140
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
    uint64_t _3DModelManager_spLoadTask_m_pObject;                        // 1b8
    uint64_t _3DModelManager_pTempRef;                        // 1c0
    uint64_t _3DModelManager_spOriginalExtra_pPtr;                        // 1c8
    uint64_t _3DModelManager_str3DRendererName_pData;                        // 1d0
    uint64_t _3DModelManager_QueuedDisplayItem_pObject;                        // 1d8
    uint64_t _3DModelManager_QueuedDisplayItem_spStackData_pPtr;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t _3DModelManager_pItemBase;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t _3DModelManager_DisableRendererUsers_pTerminator;                        // 218
    uint64_t unk220;                        // 220
    uint64_t _3DModelManager_DisableRendererUsers_pTable;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t OptimizedAutoBuildInv_pSinksA_pBuffer;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t OptimizedAutoBuildInv_pPendingRegistersA_pBuffer;                        // 270
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t OptimizedAutoBuildInv_pPendingUnregistersA_pBuffer;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t OptimizedAutoBuildInv_DataA_pBuffer;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    uint64_t ModChoiceArray_pBuffer;                        // 2d0
    uint64_t unk2d8;                        // 2d8
    uint64_t unk2e0;                        // 2e0
    uint64_t unk2e8;                        // 2e8
    uint64_t unk2f0;                        // 2f0
    uint64_t spWorkbenchRef_m_pObject;                        // 2f8
    uint64_t spRecipeExtraDataList_pPtr;                        // 300
    uint64_t spdbItem3DGeometry_m_pObject;                        // 308
    uint64_t QueuedCraftingComponentsA_pBuffer;                        // 310
    uint64_t unk318;                        // 318
    uint64_t unk320;                        // 320
    uint64_t uiSoundTimer;                        // 328
    uint64_t unk330;                        // 330
    uint64_t unk338;                        // 338
    uint64_t ComponentFunctor_Components_pBuffer;                        // 340
    uint64_t unk348;                        // 348
    uint64_t unk350;                        // 350
    uint64_t ComponentFunctor_pObject;                        // 358
    uint64_t unk360;                        // 360
    uint64_t unk368;                        // 368
    uint64_t unk370;                        // 370
    uint64_t InvInterface_pSinksA_pBuffer;                        // 378
    uint64_t unk380;                        // 380
    uint64_t unk388;                        // 388
    uint64_t InvInterface_pPendingRegistersA_pBuffer;                        // 390
    uint64_t unk398;                        // 398
    uint64_t unk3a0;                        // 3a0
    uint64_t InvInterface_pPendingUnregistersA_pBuffer;                        // 3a8
    uint64_t unk3b0;                        // 3b0
    uint64_t unk3b8;                        // 3b8
    uint64_t unk3c0;                        // 3c0
    uint64_t unk3c8;                        // 3c8
    uint64_t InvInterface_StackedEntriesA_pBuffer;                        // 3d0
    uint64_t unk3d8;                        // 3d8
    uint64_t unk3e0;                        // 3e0
    uint64_t unk3e8;                        // 3e8
    uint64_t unk3f0;                        // 3f0
    uint64_t unk3f8;                        // 3f8
    uint64_t unk400;                        // 400
    uint64_t unk408;                        // 408
    uint64_t ScrappableItemsMap_pTerminator;                        // 410
    uint64_t unk418;                        // 418
    uint64_t ScrappableItemsMap_pTable;                        // 420
    uint64_t ScrappingArrayA_pBuffer;                        // 428
    uint64_t unk430;                        // 430
    uint64_t unk438;                        // 438
    uint64_t SlotObjects_pBuffer;                        // 440
    uint64_t unk448;                        // 448
    uint64_t unk450;                        // 450
    uint64_t spExtraDataList_pPtr;                        // 458
    uint64_t unk460;                        // 460
    uint64_t ButtonAnimBase_pObjectInterface;                        // 468
    uint64_t unk470;                        // 470
    uint64_t ButtonAnimBase_mValue;                        // 478
    uint64_t ButtonAnimBase_DataAux;                        // 480
    uint64_t ItemList_pObjectInterface;                        // 488
    uint64_t unk490;                        // 490
    uint64_t ItemList_mValue;                        // 498
    uint64_t ItemList_DataAux;                        // 4a0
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
            if (RobotRenamed_AV_pForm)
                pRobot->actorValueOwner.SetActorValue(*RobotRenamed_AV_pForm, real_3f800000);
            UIUtils::SetText(CurrentNameText, GetCurrentName(), false, false);
        }
    }
}
}   // namespace ns_RobotModMenu_RenameCurrent

// @f4 0x140baccc0  game/interface/menus/RobotModMenu.cpp:1720
namespace ns_RobotModMenu_SetDataForConditionCheck {
// src: PC_PDB_2019 0x140baccc0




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

extern uint64_t nsUIUtils_pModdedObject;
extern TBO_InstanceData* nsUIUtils_pModdedInstanceData;

class RobotModMenu
{
protected:
    virtual void SetDataForConditionCheck();
};

// src: PC_PDB_2019 0x140baccc0
void RobotModMenu::SetDataForConditionCheck()
{
    NiPointer<TESObjectREFR> sprobot = BuildABot::QBuildRobot().get();
    nsUIUtils_pModdedObject = sprobot.m_pObject->pObjectReference;
    nsUIUtils_pModdedInstanceData = sprobot.m_pObject->extraList->GetInstanceData();
}
}   // namespace ns_RobotModMenu_SetDataForConditionCheck

// @f4 0x140bacd80  game/interface/menus/RobotModMenu.cpp:1340
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_RobotModMenu_onUpdateItemCard {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSFixedStringCS : public BSFixedString {
public:
    explicit BSFixedStringCS(const char* text);
};

namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void*, const char*, Value*, bool) const;
        bool RemoveElements(void*, unsigned, int);
        bool SetMember(void*, const char*, const Value&, bool);
        bool Invoke(void*, Value*, const char*, const Value*, uint64_t, bool);
        void ObjectRelease(Value*, void*);
    };

    enum ValueType {
        Undefined = 0, Null = 1, UInt = 4, Number = 5, Array = 9,
        DisplayObject = 10, Managed = 0x40, TypeMask = 0x8f
    };

    Value() : pObjectInterface(nullptr), Type(Undefined) {}
    explicit Value(unsigned value) : pObjectInterface(nullptr), Type(UInt) {
        mValue.UIValue = value;
    }
    ~Value() {
        ReleaseManaged();
        Type = Undefined;
    }

    unsigned GetType() const { return Type & TypeMask; }
    bool IsDisplayObject() const { return GetType() == DisplayObject; }
    bool IsManaged() const { return (Type & Managed) != 0; }
    bool GetMember(const char* key, Value* value) const {
        return pObjectInterface->GetMember(mValue.pData, key, value, IsDisplayObject());
    }
    void SetMember(const char* key, const Value& value) {
        pObjectInterface->SetMember(mValue.pData, key, value, IsDisplayObject());
    }
    void Invoke(const char* method) {
        pObjectInterface->Invoke(mValue.pData, nullptr, method, nullptr, 0, IsDisplayObject());
    }
    void SetNumber(double value) {
        ReleaseManaged();
        Type = Number;
        mValue.NValue = value;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union {
        void* pData;
        unsigned UIValue;
        double NValue;
    } mValue;
    uint64_t DataAux;

private:
    void ReleaseManaged() {
        if (IsManaged()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = nullptr;
        }
    }
};

class Movie {
public:
    void CreateArray(Value*);
};
}
}



template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    typedef BSTArrayIterator<T> iterator;

    BSTArray() {}
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }

    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](unsigned index) const { return this->data[index]; }
    iterator begin() { return iterator(FirstElement()); }
    iterator end() { return iterator(PastLastElement()); }
    const_iterator begin() const { return const_iterator(FirstElement()); }
    const_iterator end() const { return const_iterator(PastLastElement()); }

private:
    T* FirstElement() const {
        T* first = nullptr;
        if (size)
            first = static_cast<T*>(this->data);
        return first;
    }
    T* PastLastElement() const {
        T* last;
        if (!size)
            last = nullptr;
        else
            last = static_cast<T*>(this->data) + size;
        return last;
    }

public:
    __forceinline T* AppendUninitialized() {
        unsigned index;
        {
            BSTArrayAllocatorFunctor<Allocator> allocator(this);
            index = AddUninitialized(allocator, this->capacity, sizeof(T));
        }
        return &(*this)[index];
    }

    __forceinline T* InsertAt(unsigned index) {
        bool inserted;
        {
            BSTArrayAllocatorFunctor<Allocator> allocator(this);
            inserted = InsertUninitialized(allocator, this->data, this->capacity, index, sizeof(T));
        }
        return inserted ? &(*this)[index] : nullptr;
    }
};

struct ResistValue {
    ResistValue(unsigned type, float amount) : First(type), Second(amount) {}
    unsigned CompareDamageSet() const {
        if (First > 0)
            return 1;
        return 0;
    }
    unsigned First;
    float Second;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

typedef BSScrapArray<ResistValue> ResistArray;

static __forceinline ResistValue* InsertDamagePosition(ResistArray& values, unsigned type)
{
    unsigned found = UINT32_MAX;
    if (!values.size) {
        found = 0;
    } else {
        int lower = 0;
        int upper = values.size - 1;
        while (lower <= upper && found == UINT32_MAX) {
            int middle = lower + ((upper - lower) >> 1);
            unsigned current = values[static_cast<unsigned>(middle)].First;
            if (type <= current) {
                if (current > type)
                    upper = middle - 1;
                else
                    found = static_cast<unsigned>(middle);
            } else {
                lower = middle + 1;
            }
        }
        if (found == UINT32_MAX) {
            found = static_cast<unsigned>(lower);
            if (lower == -1)
                return nullptr;
        }
    }
    return values.InsertAt(found);
}

class ActorValueInfo : public TESForm {
public:
    bool IsHidden() const { return (uFlags & 2) != 0; }

    unsigned char actorValueData[0x14c];
    unsigned uFlags;
    unsigned eAVType;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo*);
};



class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    const ExtraDataList& GetExtraList() const { return *spExtraList; }

    unsigned char referenceInterfaces[0x28];
    ActorValueOwner actorValueOwner;
    unsigned char referenceData[0xa0];
    ExtraDataList* spExtraList;
    float GetCarryWeight();
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {};
template <class T, class Handle> class BSPointerHandle {
public:
    unsigned value;
    ~BSPointerHandle() {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RobotHandle;
struct RobotPointer;
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RobotHandle&, RobotPointer&);

struct RobotPointer {
    explicit RobotPointer(const RobotHandle& handle) : pointer(nullptr) {
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this);
    }
    ~RobotPointer() {
        if (pointer)
            pointer->BSHandleRefObject::DecRefCount();
    }
    TESObjectREFR* operator->() const { return pointer; }
    TESObjectREFR* pointer;
};

namespace BuildABot {
    RobotHandle QBuildRobot();
    bool QModPreviewQueued();
}

namespace InventoryUserUIUtils {
    unsigned GetNumDamagePositions();
}

namespace IUUIIUtils {
    void AddItemCardInfoEntry(Scaleform::GFx::Value&, Scaleform::GFx::Value&,
                              const BSFixedStringCS&, Scaleform::GFx::Value&, float, float, float);
}

class TESBoundObject : public TESForm {};

struct RobotInstanceData {
    BSTArray<TESBoundObject*>* GetForcedInventory() const { return pForcedInventory; }

    unsigned char instanceHeader[0x10];
    BSTArray<TESBoundObject*>* pForcedInventory;
};

struct WeaponCount {
    TESObjectWEAP* First;
    unsigned Second;
};

typedef BSTArray<WeaponCount> WeaponArray;

struct CollectWeapons {
    WeaponArray (*weapons)[2];
    unsigned* compareIdx;
    unsigned* weaponCount;
    ResistArray (*damageValuesPerType)[2];
};

struct CollectResistance {
    RobotPointer* sprobot;
    ResistArray* compareResistInfo;
};

int RobotModMenu_lambda_69949924_operator_call(const CollectWeapons*, TESForm*);
int RobotModMenu_lambda_544ecaf4_operator_call(const CollectResistance*, ActorValueInfo*);

class TESDataHandler {
public:
    unsigned char precedingFormArrays[0x998];
    BSTArray<ActorValueInfo*> actorValues;
};

class ActorValue {
public:
    unsigned char precedingActorValues[0xd8];
    ActorValueInfo* pCARRY_WEIGHT;
};


extern unsigned S3_RobotModMenu;
extern bool BuildABot_ItemCardUpdateQueued;
extern const RobotInstanceData* BuildABot_spOriginalInstanceData;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern float BuildABot_OriginalCarryWeight;
extern float BuildABot_OriginalHealth;
extern BSFixedStringCS strCarryWeightCS;
extern const char* sItemCardCarryWt_uValue_str;
extern BSFixedStringCS PipboyInventoryData_ItemCardDamageKeySC;
extern BSFixedStringCS PipboyInventoryData_ItemCardDefenseRatingKeySC;
extern BSFixedStringCS PipboyInventoryData_ItemCardHealthKeySC;
extern BSFixedStringCS PipboyInventoryData_DamageTypeKeySC;
extern const char str_InfoObj[];
extern const char str_RefreshItemCard[];

const char* BSFixedString_QString(const BSFixedString*);
void atexit_RobotModMenu_onUpdateItemCard_strCarryWeightCS();
int atexit_atonexit(void (*)());

class RobotModMenu {
protected:
    void onUpdateItemCard();

    unsigned char menuInterfaces[0x20];
    Scaleform::GFx::Value MenuObj;
    Scaleform::GFx::Movie* pUIMovie;
    unsigned char examineMenuData[0x480];
    Scaleform::GFx::Value ItemInfoList;
    unsigned char robotMenuData[0x360];
    BSTArray<ResistValue> CachedResistInfo;
};

// src: PC_PDB_2019 0x140bacd80
void RobotModMenu::onUpdateItemCard()
{
    using Scaleform::GFx::Value;
    using InventoryUserUIUtils::GetNumDamagePositions;
    using IUUIIUtils::AddItemCardInfoEntry;

    RobotPointer sprobot(BuildABot::QBuildRobot());
    const unsigned actorReferenceForm = 0x41;
    TESObjectREFR* robot = sprobot.pointer->cFormType == actorReferenceForm ? sprobot.pointer : nullptr;

    if (!(S3_RobotModMenu & 1))
        S3_RobotModMenu |= 1;

    if (BuildABot::QModPreviewQueued() || ItemInfoList.GetType() == Value::Undefined) {
        BuildABot_ItemCardUpdateQueued = true;
    } else {
        Value infoObj;
        Value entryVal;
        Value newEntryParam;
        ItemInfoList.GetMember(str_InfoObj, &infoObj);
        if (infoObj.GetType() == Value::Array)
            infoObj.pObjectInterface->RemoveElements(infoObj.mValue.pData, 0, -1);
        else
            pUIMovie->CreateArray(&infoObj);

        if (infoObj.GetType() != Value::Null) {
            const RobotInstanceData* pcurrentData[2];
            const RobotInstanceData* installed =
                reinterpret_cast<const RobotInstanceData*>(sprobot->GetExtraList().GetInstanceData());
            pcurrentData[1] = BuildABot_spOriginalInstanceData;
            pcurrentData[0] = installed;
            WeaponArray weapons[2];
            ResistArray damageValuesPerType[2];
            ResistArray compareResistInfo;

            for (unsigned set = 0; set < 2; ++set) {
                ResistArray& damage = damageValuesPerType[set];
                if (GetNumDamagePositions() + 1 != 0) {
                    unsigned type = 1;
                    do {
                        if (type - 1 < GetNumDamagePositions()) {
                            if (ResistValue* value = InsertDamagePosition(damage, type))
                                new (value) ResistValue(type, 0.0f);
                        } else {
                            if (ResistValue* value = damage.AppendUninitialized())
                                new (value) ResistValue(1, 0.0f);
                        }
                        ++type;
                    } while (type - 1 < GetNumDamagePositions() + 1);
                }
            }

            if (GetNumDamagePositions() != 0) {
                unsigned type = 1;
                do {
                    if (ResistValue* value = InsertDamagePosition(compareResistInfo, type))
                        new (value) ResistValue(type, 0.0f);
                    ++type;
                } while (type - 1 < GetNumDamagePositions());
            }

            for (unsigned compareIdx = 0; compareIdx < 2; ++compareIdx) {
                unsigned weaponCount;
                if (pcurrentData[compareIdx]) {
                    weaponCount = 0;
                    if (BSTArray<TESBoundObject*>* inventory = pcurrentData[compareIdx]->GetForcedInventory()) {
                        const CollectWeapons collect = {&weapons, &compareIdx, &weaponCount, &damageValuesPerType};
                        for (TESBoundObject* item : *inventory)
                            if (RobotModMenu_lambda_69949924_operator_call(&collect, item) != 1)
                                break;
                    }
                }
            }

            const CollectResistance collect = {&sprobot, &compareResistInfo};
            const unsigned resistanceValueType = 4;
            for (ActorValueInfo* actorValue : BSTSingletonSDMBase_pinstanceS_TESDataHandler->actorValues) {
                if (actorValue && actorValue->eAVType == resistanceValueType && !actorValue->IsHidden())
                    if (!RobotModMenu_lambda_544ecaf4_operator_call(&collect, actorValue))
                        break;
            }

            // Q14: Keep buffer selection separate from iterator construction.
            float damageTotal = 0.0f;
            float comparisonDamage = 0.0f;
            ResistValue* damageBuffer = static_cast<ResistValue*>(damageValuesPerType[0].QBuffer());
            const unsigned damageCount = damageValuesPerType[0].size;
            {
                ResistValue* damageStart = damageBuffer;
                if (!damageCount)
                    damageStart = nullptr;
                ResistArray::iterator damage(damageStart);
                const ResistArray::iterator end = damageValuesPerType[0].end();
                for (; damage != end; ++damage)
                    damageTotal += (*damage).Second;
            }
            for (const ResistValue& damage : damageValuesPerType[pcurrentData[1] != nullptr])
                comparisonDamage += damage.Second;

            for (unsigned index = 0; index < damageValuesPerType[0].size; ++index) {
                const bool sameWeapon = weapons[0].size > 0 && weapons[1].size > 0 &&
                    weapons[0][0].First == weapons[1][0].First;
                if (index == 0 && !sameWeapon) {
                    const unsigned damageSet = damageValuesPerType[0][0].CompareDamageSet();
                    ResistArray& damage = damageValuesPerType[damageSet];
                    const unsigned firstType = damage[0].First;
                    const float firstDamage = damage[0].Second;
                    damage[0].First = damage[GetNumDamagePositions()].First;
                    damage[0].Second = damage[GetNumDamagePositions()].Second;
                    damage[GetNumDamagePositions()].First = firstType;
                    damage[GetNumDamagePositions()].Second = firstDamage;
                }
                entryVal.SetNumber(damageValuesPerType[0][index].Second);
                AddItemCardInfoEntry(infoObj, newEntryParam, PipboyInventoryData_ItemCardDamageKeySC, entryVal,
                                     damageValuesPerType[0][index].Second - damageValuesPerType[1][index].Second,
                                     damageTotal, comparisonDamage);
                newEntryParam.SetMember(BSFixedString_QString(&PipboyInventoryData_DamageTypeKeySC), Value(damageValuesPerType[0][index].First));
            }

            float cachedResistanceTotal = 0.0f;
            for (const ResistValue& resistance : CachedResistInfo)
                cachedResistanceTotal += resistance.Second;

            float resistanceTotal = 0.0f;
            const unsigned resistanceCount = compareResistInfo.size;
            ResistValue* resistanceBuffer = static_cast<ResistValue*>(compareResistInfo.QBuffer());
            if (pcurrentData[1]) {
                ResistValue* resistanceStart = resistanceBuffer;
                if (!resistanceCount)
                    resistanceStart = nullptr;
                ResistArray::iterator resistance(resistanceStart);
                const ResistArray::iterator end = compareResistInfo.end();
                for (; resistance != end; ++resistance)
                    resistanceTotal += (*resistance).Second;
            } else {
                for (const ResistValue& resistance : CachedResistInfo)
                    resistanceTotal += resistance.Second;
            }

            ResistValue* resistanceStart = resistanceBuffer;
            if (!resistanceCount)
                resistanceStart = nullptr;
            ResistArray::iterator position(resistanceStart);
            const ResistArray::iterator end = compareResistInfo.end();
            for (; position != end; ++position) {
                const ResistValue& resistance = *position;
                const unsigned type = resistance.First;
                float difference = resistance.Second;
                for (const ResistValue& cached : CachedResistInfo)
                    if (cached.First == type)
                        difference -= cached.Second;
                entryVal.SetNumber(resistance.Second);
                AddItemCardInfoEntry(infoObj, newEntryParam, PipboyInventoryData_ItemCardDefenseRatingKeySC, entryVal,
                                     difference, resistanceTotal, cachedResistanceTotal);
                newEntryParam.SetMember(BSFixedString_QString(&PipboyInventoryData_DamageTypeKeySC), Value(type));
            }

            const float carryWeight = robot->GetCarryWeight();
            const float comparisonCarryWeight = BuildABot_spOriginalInstanceData ? BuildABot_OriginalCarryWeight : carryWeight;
            entryVal.SetNumber(carryWeight);
            if (!(S3_RobotModMenu & 2)) {
                S3_RobotModMenu |= 2;
                new (&strCarryWeightCS) BSFixedStringCS(sItemCardCarryWt_uValue_str);
                atexit_atonexit(atexit_RobotModMenu_onUpdateItemCard_strCarryWeightCS);
            }
            AddItemCardInfoEntry(infoObj, newEntryParam, strCarryWeightCS, entryVal,
                                 carryWeight - comparisonCarryWeight, carryWeight, comparisonCarryWeight);

            const ActorValueInfo* carryWeightValue = BSTSingletonImplicit<ActorValue>::QInstance().pCARRY_WEIGHT;
            const float maxCarryWeight = robot->actorValueOwner.GetActorValue(carryWeightValue);
            const float comparisonMaxCarryWeight = BuildABot_spOriginalInstanceData ? BuildABot_OriginalHealth : maxCarryWeight;
            entryVal.SetNumber(maxCarryWeight);
            AddItemCardInfoEntry(infoObj, newEntryParam, PipboyInventoryData_ItemCardHealthKeySC, entryVal,
                                 maxCarryWeight - comparisonMaxCarryWeight, maxCarryWeight, comparisonMaxCarryWeight);
        }

        MenuObj.Invoke(str_RefreshItemCard);
    }
}
}   // namespace ns_RobotModMenu_onUpdateItemCard
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140badc10  game/interface/menus/RobotModMenu.cpp:1728
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_RobotModMenu_CacheResistInfo {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& a, const T2& b) : first(a), second(b) {}
    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}

    T1 first;
    T2 second;
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* p) : pItem(p) {}

    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return pItem != other.pItem; }

    T* pItem;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    uint32_t QSize() const { return size; }
    iterator begin()
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(this->data);
        return p;
    }
    iterator end()
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(this->data) + size;
        return p;
    }
    void Clear()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    __forceinline bool Insert(uint32_t index, const T& item)
    {
        bool inserted = InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->data, this->capacity, index, sizeof(T));
        if (inserted)
            new (&(*this)[index]) T(item);
        return inserted;
    }
    static __forceinline int Compare(const T& a, const T& b)
    {
        if (a.first > b.first)
            return 1;
        if (b.first > a.first)
            return -1;
        return 0;
    }
    __forceinline bool InsertSorted(const T& item)
    {
        uint32_t index = 0xffffffff;
        if (size == 0) {
            index = 0;
        } else {
            int low = 0;
            int high = size - 1;
            while (low <= high && index == 0xffffffff) {
                int mid = low + ((high - low) >> 1);
                int order = Compare(item, (*this)[mid]);
                if (order < 0)
                    high = mid - 1;
                else if (order > 0)
                    low = mid + 1;
                else
                    index = mid;
            }
            if (index == 0xffffffff)
                index = low;
        }
        if (index != 0xffffffff)
            return Insert(index, item);
        return false;
    }
};

class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};


template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}

    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
};

template <class T>
class NiPointer;

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& handle, NiPointer<TESObjectREFR>& smartPointer);

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const BSPointerHandle<T>& handle) : m_pObject(0) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this); }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator bool() const { return m_pObject != 0; }

    T* m_pObject;
};

class ActorValueInfo {
public:
    bool unk16cBit1() const { return (flags >> 1) & 1; }

    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t strFullName_StringData_pData;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t pModifiedCallback__Impl;
    uint64_t cFormEditorID_pString;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t pDerivationFunction__Impl;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t strAbbreviation_StringData_pData;
    uint32_t iOldActorValue;
    uint32_t flags;
    uint32_t type;
};

class TESDataHandler {
public:
    uint64_t unk000;
    uint64_t pSinksA_pBuffer;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t pObjectList;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    BSTArray<ActorValueInfo*, BSTArrayHeapAllocator> actorValues;
};

class RobotModMenu {
protected:
    void CacheResistInfo();

public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk028;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie_pObject;
    uint64_t CustomRendererName_pData;
    uint64_t MenuName_pData;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t ShaderFXObjectsA_pBuffer;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t pFilterHolder__Myptr;
    uint64_t pButtonHintBar_mc__Myptr;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unk0D8;
    uint64_t spSharedContainerRef_m_pObject;
    uint64_t spWorkbenchContainerRef_m_pObject;
    uint64_t SharedContainersA_pBuffer;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t _3DModelManager_LoadedModelsA_pBuffer;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t _3DModelManager_spLoadTask_m_pObject;
    uint64_t _3DModelManager_pTempRef;
    uint64_t _3DModelManager_spOriginalExtra_pPtr;
    uint64_t _3DModelManager_str3DRendererName_pData;
    uint64_t _3DModelManager_QueuedDisplayItem_pObject;
    uint64_t _3DModelManager_QueuedDisplayItem_spStackData_pPtr;
    uint64_t unk1E8;
    uint64_t _3DModelManager_pItemBase;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t _3DModelManager_DisableRendererUsers_pTerminator;
    uint64_t unk220;
    uint64_t _3DModelManager_DisableRendererUsers_pTable;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t OptimizedAutoBuildInv_pSinksA_pBuffer;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t OptimizedAutoBuildInv_pPendingRegistersA_pBuffer;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t OptimizedAutoBuildInv_pPendingUnregistersA_pBuffer;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t OptimizedAutoBuildInv_DataA_pBuffer;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t ModChoiceArray_pBuffer;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t spWorkbenchRef_m_pObject;
    uint64_t spRecipeExtraDataList_pPtr;
    uint64_t spdbItem3DGeometry_m_pObject;
    uint64_t QueuedCraftingComponentsA_pBuffer;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t uiSoundTimer;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t ComponentFunctor_Components_pBuffer;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t ComponentFunctor_pObject;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t InvInterface_pSinksA_pBuffer;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t InvInterface_pPendingRegistersA_pBuffer;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t InvInterface_pPendingUnregistersA_pBuffer;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t InvInterface_StackedEntriesA_pBuffer;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t ScrappableItemsMap_pTerminator;
    uint64_t unk418;
    uint64_t ScrappableItemsMap_pTable;
    uint64_t ScrappingArrayA_pBuffer;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t SlotObjects_pBuffer;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t spExtraDataList_pPtr;
    uint64_t unk460;
    uint64_t ButtonAnimBase_pObjectInterface;
    uint64_t unk470;
    uint64_t ButtonAnimBase_mValue;
    uint64_t ButtonAnimBase_DataAux;
    uint64_t ItemList_pObjectInterface;
    uint64_t unk490;
    uint64_t ItemList_mValue;
    uint64_t ItemList_DataAux;
    uint64_t ItemNameTextField_pObjectInterface;
    uint64_t unk4B0;
    uint64_t ItemNameTextField_mValue;
    uint64_t ItemNameTextField_DataAux;
    uint64_t ItemInfoList_pObjectInterface;
    uint64_t unk4D0;
    uint64_t ItemInfoList_mValue;
    uint64_t ItemInfoList_DataAux;
    uint64_t ModChoiceList_pObjectInterface;
    uint64_t unk4F0;
    uint64_t ModChoiceList_mValue;
    uint64_t ModChoiceList_DataAux;
    uint64_t ModSlotList_pObjectInterface;
    uint64_t unk510;
    uint64_t ModSlotList_mValue;
    uint64_t ModSlotList_DataAux;
    uint64_t CurrentModsList_pObjectInterface;
    uint64_t unk530;
    uint64_t CurrentModsList_mValue;
    uint64_t CurrentModsList_DataAux;
    uint64_t ModdedInventoryItem_pObject;
    uint64_t ModdedInventoryItem_spStackData_pPtr;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t QueuedSoundArray_pBuffer;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t hattachPointSource3D_pEntry;
    uint64_t pNullMod;
    uint64_t RequirementsList_pObjectInterface;
    uint64_t unk5A8;
    uint64_t RequirementsList_mValue;
    uint64_t RequirementsList_DataAux;
    uint64_t ItemSelectList_pObjectInterface;
    uint64_t unk5C8;
    uint64_t ItemSelectList_mValue;
    uint64_t ItemSelectList_DataAux;
    uint64_t pKeyword;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t spInputLayer_pPtr;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t SlotIndexMap_pTerminator;
    uint64_t unk838;
    uint64_t SlotIndexMap_pTable;
    BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator> CachedResistInfo;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

namespace InventoryUserUIUtils {
unsigned int GetNumDamagePositions();
}

namespace BuildABot {
BSPointerHandle<TESObjectREFR> QBuildRobot();
}

namespace BSContainer {
enum ForEachResult {
    ForEachResult_Stop = 0,
    ForEachResult_Continue = 1
};
}

// Adds the robot's value of one resistance to the cached list.
struct CacheResistFunctor {
    NiPointer<TESObjectREFR>* robot;
    RobotModMenu* menu;
};

BSContainer::ForEachResult RobotModMenu_lambda_5d7d6ba5_operator_call(CacheResistFunctor* functor, ActorValueInfo* info);

// src: PC_PDB_2019 0x140badc10
void RobotModMenu::CacheResistInfo()
{
    CachedResistInfo.Clear();
    for (unsigned int i = 0; i < InventoryUserUIUtils::GetNumDamagePositions(); i++)
        CachedResistInfo.InsertSorted(BSTTuple<unsigned int, float>(i + 1, 0.0f));

    NiPointer<TESObjectREFR> sprobot(BuildABot::QBuildRobot());
    if (sprobot) {
        CacheResistFunctor functor = { &sprobot, this };
        BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>& values = BSTSingletonSDMBase_pinstanceS_TESDataHandler->actorValues;
        BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>::iterator it = values.begin();
        BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>::iterator end = values.end();
        BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>::iterator& cur = it;   // Q14: the walk goes through a reference
        for (; cur != end; ++cur) {
            ActorValueInfo* info = *cur;
            if (info && info->type == 4 && !info->unk16cBit1()) {
                if (RobotModMenu_lambda_5d7d6ba5_operator_call(&functor, info) == BSContainer::ForEachResult_Stop)
                    break;
            }
        }
    }
}
}   // namespace ns_RobotModMenu_CacheResistInfo
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140bade50  game/interface/menus/RobotModMenu.cpp:1615
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_RobotModMenu_ShowBaseBotConfirm {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESBoundObject;
class BGSInventoryList;

class BGSTypedFormValuePair {
public:
    union SharedVal {
        uint32_t i;
        float f;
    };
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        T* pItems = static_cast<T*>(this->data);
        if (pItems) {
            uint32_t uiCount = this->size;
            if (uiCount) {
                size_t ulCount = uiCount;
                T* pIter = pItems;
                do {
                    pIter->~T();
                    ++pIter;
                    --ulCount;
                } while (ulCount);
            }
            this->Deallocate();
            this->size = 0;
        }
    }
    BSTArray() {}
    BSTArray(const BSTArray& arOther);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObj) {
        if (m_pObject != apObj) {
            if (apObj) {
                apObj->IncRefCount();
            }
            if (m_pObject) {
                m_pObject->DecRefCount();
            }
            m_pObject = apObj;
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T** operator&() { return &m_pObject; }

    T* m_pObject;
};


class BGSInventoryList {
public:
    uint8_t pad00[0x08];
    BaseExtraList Extra;     // 0x08
    BSReadWriteLock Lock;    // 0x20
};

class TESObjectREFR {
public:
    void IncRefCount() { Ref.IncRefCount(); }
    void DecRefCount() {
        Ref.DecRefCount();
    }
    uint8_t pad00[0x20];
    BSHandleRefObject Ref;               // 0x20
    uint8_t pad30[0xd0];
    BGSInventoryList* pInventoryList;    // 0x100
};


struct HandleTableEntry {
    NiPointer<TESObjectREFR> spPointer;
    uint32_t iHandleEntryBits;
    uint32_t pad0c;
};
extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut) {
    uint32_t iBits = arHandle.iBits;
    if (iBits != 0) {
        uint32_t iIndex = iBits & 0x1fffff;
        HandleTableEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        arOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) ||
            (rEntry.iHandleEntryBits & 0x3e00000) != (iBits & 0x3e00000) ||
            !arOut.m_pObject ||
            (arOut.m_pObject->Ref.m_uiRefCount >> 11) != iIndex) {
            arOut = 0;
        }
    } else {
        arOut = 0;
    }
    return arOut.m_pObject != 0;
}

template <class Mgr>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle) {
        Mgr::GetSmartPointer(arHandle, *this);
    }
};
struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) {
        pLock->LockForRead();
    }
    ~BSAutoReadLock() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
    BSReadWriteLock* pLock;
};

namespace BuildABot {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QBuildRobot();
}

struct ModIndexChain {
    bool** ppFlag;
    void* pMods;
    bool* pFlag;
    void** ppMods;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_c3fe7db8(BSExtraData* apExtra, void* apFunctor);
void BGSTypedFormValuePair_ForEachPair_lambda_e45f1b26(void* apFunctor, void* apPairList);

struct GlobalFormData {
    uint8_t pad00[0x50];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequired;
};
extern GlobalFormData* RobotWorkBench_DefaultBotRecipe_pForm;
extern const char* sMustBuildBaseBot_uValue_str;
extern const char* sBuildBaseBot_uValue_str;
extern const char* sCannotBuildBaseBot_uValue_str;
extern const char* sFavoriteComponents_uValue_str;
extern const char* sRequiredComponents_uValue_str;
extern const char str_OK[];

namespace UIUtils {
    void PlayMenuSound(const char* apSound);
}

class ExamineMenu;
namespace ExamineConfirmMenu {
    class ICallback {
    public:
        ICallback(ExamineMenu* apMenu) : pThisMenu(apMenu) {}
        virtual ~ICallback() {}
        ExamineMenu* pThisMenu;
    };
    struct InitData {
        InitData(const char* apTitle, const char* apBody, bool abFlag);
        uint8_t pad[0x20];
    };
    struct InitDataBuild {
        InitDataBuild(
            const char* apTitle,
            const char* apItemName,
            const BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>& arReq,
            const BSScrapArray<BSTTuple<TESBoundObject*, uint32_t> >& arConsumed);
        uint8_t pad[0x40];
    };
    struct InitDataScrap {
        InitDataScrap(
            const char* apTitle,
            const char* apBody,
            const char* apBtn,
            const BSTArray<BSTTuple<TESBoundObject*, uint32_t>, BSTArrayHeapAllocator>& arReq);
        uint8_t pad[0x40];
    };
}

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        ~ModChoiceData();
        uint8_t pad[0x38];
    };
    virtual void v00();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual void CanAdvanceMovie();
    virtual void CanHandleWhenDisabled();
    virtual void OnButtonEventRelease();
    virtual void CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();
    virtual void OnHideMenu();
    virtual void UpdateMenu();
    virtual void BuildCanceled();
    virtual void BuildConfirmed();
    virtual void GetWorkbenchHasInventory();
    virtual void QCurrentModChoiceData();
    virtual void ShowBuildFailureMessage();
    virtual void TryCreate();
    virtual void GetInventoryEntryEquipState();
    virtual void ShowCurrent3D();
    virtual void GetCurrentObj();
    virtual void FindWeaponMods();
    virtual void BuildPossibleModList();
    virtual void SwitchMod();
    virtual void NextItemPart();
    virtual void PreviousItemPart();
    virtual void AttachModToPreview();
    virtual void GetInitialObjectInstanceExtra();
    virtual void GetObjectInstanceExtra();
    virtual void GetItemExtraDataList();
    virtual void HighlightWeaponPart();
    virtual void ResetHighlight();
    virtual void CreateModdedInventoryItem();
    virtual void RevertToInventoryItem();
    virtual void GetCurrentName();
    virtual void RenameCurrent();
    virtual void UpdateItemCard();
    virtual void UpdateItemList();
    virtual const char* GetBuildName();

    bool GenerateBestRecipe(
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* apRequired,
        const BGSInventoryList& arInv,
        BSScrapArray<BSTTuple<TESBoundObject*, uint32_t> >& arConsumed);
    uint8_t pad08[0x248];
    uint8_t Inventory[0x40]; // 0x250
};

class RobotModMenu;

class ExamineMenu : public WorkbenchMenuBase {
protected:
    void ShowConfirmMenu(ExamineConfirmMenu::InitData* apData, ExamineConfirmMenu::ICallback* apCallback);
};

namespace {
class BaseBotConfirmCallback : public ExamineConfirmMenu::ICallback {
public:
    BaseBotConfirmCallback(ExamineMenu* apMenu) : ICallback(apMenu) {}
};

class FavoriteMissingComponentsConfirmCallback : public ExamineConfirmMenu::ICallback {
public:
    FavoriteMissingComponentsConfirmCallback(ExamineMenu* apMenu, const BSTArray<BSTTuple<TESBoundObject*, uint32_t>, BSTArrayHeapAllocator>& arMissing)
        : ICallback(apMenu), MissingItems(arMissing) {}
    BSTArray<BSTTuple<TESBoundObject*, uint32_t>, BSTArrayHeapAllocator> MissingItems;
};
}

class RobotModMenu : public ExamineMenu {
public:
    void ShowBaseBotConfirm(bool ModBuildConfirm);
};

__forceinline ExamineConfirmMenu::InitData* MakeBuildData(
    void* apMem,
    RobotModMenu* apMenu,
    GlobalFormData* apGlobal,
    const BSScrapArray<BSTTuple<TESBoundObject*, uint32_t> >& arConsumed)
{
    const BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>& rReq = *apGlobal->pRequired;
    const char* pTitle = sBuildBaseBot_uValue_str;
    return reinterpret_cast<ExamineConfirmMenu::InitData*>(
        new (apMem) ExamineConfirmMenu::InitDataBuild(pTitle, apMenu->GetBuildName(), rReq, arConsumed));
}

// src: PC_PDB_2019 0x140bade50
void RobotModMenu::ShowBaseBotConfirm(bool ModBuildConfirm) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprobot(BuildABot::QBuildRobot());

    BGSInventoryList* pInv = sprobot->pInventoryList;
    BSExtraData* pExtra = 0;
    {
        BSAutoReadLock lock(pInv->Lock);
        pExtra = pInv->Extra.GetExtraData(0x35);
    }

    BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator> Mods;
    bool bFound = false;
    ModIndexChain chain;
    chain.pMods = &Mods;
    chain.pFlag = &bFound;
    chain.ppMods = &chain.pMods;
    chain.ppFlag = &chain.pFlag;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_c3fe7db8(pExtra, &chain);

    BSScrapArray<BSTTuple<TESBoundObject*, uint32_t> > totalConsumedItems;
    GlobalFormData* pGlobal = RobotWorkBench_DefaultBotRecipe_pForm;
    bool bRecipeOk = false;
    BSTArray<BSTTuple<TESBoundObject*, uint32_t>, BSTArrayHeapAllocator> requiredCopy;

    if (pGlobal) {
        bRecipeOk = GenerateBestRecipe(pGlobal->pRequired, *reinterpret_cast<const BGSInventoryList*>(&this->Inventory), totalConsumedItems);
        void* pRequiredCopyPtr = &requiredCopy;
        BGSTypedFormValuePair_ForEachPair_lambda_e45f1b26(&pRequiredCopyPtr, pGlobal->pRequired);
    }

    if (ModBuildConfirm) {
        if (bRecipeOk) {
            UIUtils::PlayMenuSound("UIMenuCancel");
            void* pMem = MemoryManager::Instance().Allocate(0x20, 0, false);
            ExamineConfirmMenu::InitData* pData = pMem ? new (pMem) ExamineConfirmMenu::InitData(sMustBuildBaseBot_uValue_str, str_OK, false) : 0;
            ShowConfirmMenu(pData, 0);
        } else {
            void* pCbMem = MemoryManager::Instance().Allocate(0x28, 0, false);
            FavoriteMissingComponentsConfirmCallback* pFavCb = pCbMem ? new (pCbMem) FavoriteMissingComponentsConfirmCallback(this, requiredCopy) : 0;
            void* pDataMem = MemoryManager::Instance().Allocate(0x40, 0, false);
            ExamineConfirmMenu::InitData* pScrap = pDataMem ? reinterpret_cast<ExamineConfirmMenu::InitData*>(
                new (pDataMem) ExamineConfirmMenu::InitDataScrap(sCannotBuildBaseBot_uValue_str, sFavoriteComponents_uValue_str, sRequiredComponents_uValue_str, requiredCopy)) : 0;
            ShowConfirmMenu(pScrap, pFavCb);
        }
    } else if (bRecipeOk) {
        void* pCbMem = MemoryManager::Instance().Allocate(0x10, 0, false);
        BaseBotConfirmCallback* pBotCb = pCbMem ? new (pCbMem) BaseBotConfirmCallback(this) : 0;
        void* pDataMem = MemoryManager::Instance().Allocate(0x40, 0, false);
        ExamineConfirmMenu::InitData* pBuild = pDataMem ? MakeBuildData(pDataMem, this, pGlobal, totalConsumedItems) : 0;
        ShowConfirmMenu(pBuild, pBotCb);
    } else {
        void* pCbMem = MemoryManager::Instance().Allocate(0x28, 0, false);
        FavoriteMissingComponentsConfirmCallback* pFavCb = pCbMem ? new (pCbMem) FavoriteMissingComponentsConfirmCallback(this, requiredCopy) : 0;
        void* pDataMem = MemoryManager::Instance().Allocate(0x40, 0, false);
        ExamineConfirmMenu::InitData* pScrap = pDataMem ? reinterpret_cast<ExamineConfirmMenu::InitData*>(
            new (pDataMem) ExamineConfirmMenu::InitDataScrap(sCannotBuildBaseBot_uValue_str, sFavoriteComponents_uValue_str, sRequiredComponents_uValue_str, requiredCopy)) : 0;
        ShowConfirmMenu(pScrap, pFavCb);
    }

    UIUtils::PlayMenuSound("UIMenuPopUpGeneric");
}
}   // namespace ns_RobotModMenu_ShowBaseBotConfirm
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140bae510  game/interface/menus/RobotModMenu.cpp:383
namespace ns_RobotModMenu_lambda_5eb30346_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}


// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

class TESContainer;

// src: PC_PDB_2019 (TESObjectREFR::pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    char cTESForm[0xf8];
    BGSInventoryList* pInventoryList;
};


TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* apRef);   // TESObjectREFR::HasContainer

class BGSMod;

// The inner lambda in RobotModMenu.cpp that checks one inventory item: what it captures, in order.
class lambda_1b9e47868052b9c79feb97a6bc126f1e
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const { return RobotModMenu_lambda_1b9e4786_operator_call(arItem); }
    BSContainer::ForEachResult RobotModMenu_lambda_1b9e4786_operator_call(const BGSInventoryItem& arItem) const;   // operator(), out of line

    const BGSMod* const& rpMod;
    const TESForm*& rpForm;
    bool& rbFound;
    unsigned int& ruiCount;
    unsigned int& ruiIndex;
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    lambda_1b9e47868052b9c79feb97a6bc126f1e& rFunctor;
};

void TESContainer_ForEachContainerObject_lambda_dc8f9f4f(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// The lambda in RobotModMenu.cpp that searches one container reference: what it captures, in order.
class lambda_5eb303462f2007a2af374d606f1108ad
{
public:
    BSContainer::ForEachResult operator()(const NiPointer<TESObjectREFR>& arspContainerRef) const;

    const BGSMod* pMod;
    const TESForm*& rpForm;
    bool& rbFound;
    unsigned int& ruiCount;
    unsigned int& ruiIndex;
};

// src: PC_PDB_2019 0x140bae510
BSContainer::ForEachResult lambda_5eb303462f2007a2af374d606f1108ad::operator()(const NiPointer<TESObjectREFR>& arspContainerRef) const
{
    if (arspContainerRef)
    {
        TESObjectREFR* pRef = arspContainerRef;
        lambda_1b9e47868052b9c79feb97a6bc126f1e func = { pMod, rpForm, rbFound, ruiCount, ruiIndex };
        BGSInventoryList* pList = pRef->pInventoryList;
        if (pList)
        {
            BSAutoReadLock kLock(pList->rwLock);
            for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
            {
                if (func(*it) != BSContainer::Continue)
                    break;
            }
        }
        else
        {
            TESContainer* pContainer = TESObjectREFR_HasContainer(pRef);
            if (pContainer)
            {
                ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), func };
                TESContainer_ForEachContainerObject_lambda_dc8f9f4f(pContainer, kVisitor);
            }
        }
    }
    return rbFound ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_5eb30346_operator_call

// @f4 0x140baf800  game/interface/menus/RobotModMenu.cpp:901
namespace ns_RobotModMenu_lambda_b2d2a9ef_operator_call {
// Builds a Scaleform object (slotName, enabled, filterFlag, text) for one
// equipment slot entry unless a visitor already handled it, and appends it
// to a Scaleform array.

struct Value;
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);

struct FixedText
{
    const char* data;
};

struct MemberEntry
{
    const char*  key;
    MemberValue* value;
    MemberEntry* next;
};

struct PipboyObject
{
    uint8_t      pad00[0x24];
    uint32_t     capacity;       // 24
    uint64_t     unk28;
    MemberEntry* sentinel;       // 30
    uint64_t     unk38;
    MemberEntry* entries;        // 40

    MemberEntry* FindEntry(const char* key, uint32_t hash)
    {
        MemberEntry* result = 0;
        MemberEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return result;
    }
};

void Scaleform_GFx_Movie_CreateObject(void* movie, Value* out, const char* className, const Value* args, uint32_t argCount);
void Scaleform_GFx_Movie_CreateArray(void* movie, Value* out);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* objInterface, void* data, const char* name, const Value* val, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objInterface, Value* val, void* data);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(void* objInterface, void* data, const Value* val);
struct Value
{
    void*    pObjectInterface;
    uint32_t type;
    union {
        bool        bValue;
        int32_t     iValue;
        uint32_t    uValue;
        double      nValue;
        const char* pString;
        void*       pData;
    } value;
    uint64_t DataAux;            // 18

    Value() : pObjectInterface(0), type(0) {}
    Value(bool b) : pObjectInterface(0), type(2) { value.bValue = b; }
    Value(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }
    Value(uint32_t v) : pObjectInterface(0), type(4) { value.uValue = v; }
    Value(double v) : pObjectInterface(0), type(5) { value.nValue = v; }
    Value(const char* s) : pObjectInterface(0), type(6) { value.pString = s; }

    ~Value()
    {
        if (IsManagedValue()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, value.pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    bool IsManagedValue() const { return (type & 0x40) != 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0x0a; }

    bool SetMember(const char* name, const Value& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }

    bool PushBack(const Value& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_PushBack(pObjectInterface, value.pData, &val);
    }
};

struct TextBase_BSFixedString_dtor
{
    void* data;

    ~TextBase_BSFixedString_dtor();
};

struct EmptyText_BSFixedString_ctor : TextBase_BSFixedString_dtor
{
    EmptyText_BSFixedString_ctor();
};

struct BGSKeyword;

struct SlotObjectVtbl
{
    void*       unk000[58];
    const char* (*GetTypeName)(BGSKeyword* self);    // 1D0
};

struct BGSKeyword
{
    SlotObjectVtbl* vtbl;
};

struct SlotInfo
{
    uint8_t pad00[0x4c];
    uint8_t group;               // 4C
};

struct SlotOwner;

struct SlotOwnerVtbl
{
    void* unk000[38];
    void* (*GetSource)(SlotOwner* self);              // 130
};

struct SlotOwner
{
    SlotOwnerVtbl* vtbl;         // 000
    uint8_t        pad008[0x38];
    void*          movie;        // 040
    uint8_t        pad048[0x7b8];
    PipboyObject   slots;        // 800
};

struct SlotItem
{
    FixedText   key;             // 00
    BGSKeyword* object;          // 08
};

struct SlotContext
{
    SlotOwner* owner;            // 00
    Value*  list;             // 08
};

struct SlotVisit
{
    SlotItem*    item;
    uint8_t*     group;
    SlotContext* ctx;
    Value*    entry;
    Value*    list;
    bool*        handled;
};

struct SlotVisitRef
{
    bool*      stop;
    SlotVisit* visit;
};

const char* BGSKeyword_GetDisplayName(BGSKeyword* object);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_42dfe06b(void* source, SlotVisitRef** visitor);
void GetPrefixForKeywordAndIndex(BGSKeyword* object, uint8_t group, EmptyText_BSFixedString_ctor* out, bool flag);
uint32_t BSFixedString_QLength(const TextBase_BSFixedString_dtor* text);
const char* BSFixedString_QString(const TextBase_BSFixedString_dtor* text);
bool RobotModMenu_ShouldShowModSlot_uchar(SlotOwner* owner, BGSKeyword* object, uint8_t group);
int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);
extern "C" const char str_empty[];
extern "C" const char str_empty_11[];

inline const char* DisplayName(SlotItem* item)
{
    const char* name = BGSKeyword_GetDisplayName(item->object);
    return (name && *name) ? BGSKeyword_GetDisplayName(item->object) : item->object->vtbl->GetTypeName(item->object);
}

int RobotModMenu_lambda_b2d2a9ef_operator_call(SlotContext* ctx, SlotItem* item)
{
    Value obj;
    Scaleform_GFx_Movie_CreateObject(ctx->owner->movie, &obj, 0, 0, 0);
    bool handled = false;
    Value slotName(BGSKeyword_GetDisplayName(item->object));
    obj.SetMember("slotName", slotName);
    obj.SetMember("enabled", true);
    uint8_t group;
    {
        PipboyObject* slots = &ctx->owner->slots;
        SlotInfo* info = 0;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, item->key.data, 0);
        if (slots->entries) {
            MemberEntry* found = slots->FindEntry(item->key.data, hash);
            if (found)
                info = (SlotInfo*)found->value;
        }
        group = info ? info->group : 0;
    }
    void* source = ctx->owner->vtbl->GetSource(ctx->owner);
    if (source) {
        SlotVisit visit = { item, &group, ctx, &obj, ctx->list, &handled };
        bool stop = false;
        SlotVisitRef ref = { &stop, &visit };
        SlotVisitRef* visitor = &ref;
        BGSObjectInstanceExtra_ForEachModIndexData_lambda_42dfe06b(source, &visitor);
    }
    if (!handled && BGSKeyword_GetDisplayName(item->object)) {
        EmptyText_BSFixedString_ctor text;
        GetPrefixForKeywordAndIndex(item->object, group, &text, true);
        char ptemp[0x104];
        memset(ptemp, 0, 0x104);
        FormatTextBuffer(ptemp, 0x104, "%s%s%s", BSFixedString_QString(&text), BSFixedString_QLength(&text) == 0 ? str_empty : str_empty_11, DisplayName(item));
        obj.SetMember("filterFlag", RobotModMenu_ShouldShowModSlot_uchar(ctx->owner, item->object, group) ? 1 : 2);
        obj.SetMember("text", ptemp);
        ctx->list->PushBack(obj);
    }
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_b2d2a9ef_operator_call

// @f4 0x140bafc90  game/interface/menus/RobotModMenu.cpp:918
namespace ns_RobotModMenu_lambda_3e9a314c_operator_call {
// Perk list visitor for the Pipboy perks page: for a perk of the wanted
// kind it builds the display text (name plus rank), fills the Scaleform
// entry (text, noScroll, rank, filterFlag) and appends it to the list.

struct GFxValue;

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

void        BSFixedString_ctor(BSFixedString* text);
int32_t     BSFixedString_QLength(BSFixedString* text);
const char* BSFixedString_QString(BSFixedString* text);
const char* BGSMod_Attachment_Mod_GetRankSuffix(uint32_t rank);
int         FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);
void*       BGSKeyword_GetTypedKeywordByIndex(int kind, uint16_t id);
void        GetPrefixForKeywordAndIndex(void* owner, uint8_t filter, BSFixedString* out, void* extra);
bool        Scaleform_GFx_Value_ObjectInterface_SetMember(void* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
void        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objInterface, GFxValue* val, void* data);
bool        Scaleform_GFx_Value_ObjectInterface_PushBack(void* objInterface, void* data, const GFxValue* val);
extern const char str_empty[];
extern const char str_empty_11[];

struct GFxValue
{
    void*    pObjectInterface;
    uint32_t type;
    union {
        bool        bValue;
        int32_t     iValue;
        uint32_t    uValue;
        double      nValue;
        const char* pString;
        void*       pData;
    } value;
    uint64_t dataAux;            // 18

    GFxValue() : pObjectInterface(0), type(0) {}
    GFxValue(bool b) : pObjectInterface(0), type(2) { value.bValue = b; }
    GFxValue(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }
    GFxValue(uint32_t v) : pObjectInterface(0), type(4) { value.uValue = v; }

    ~GFxValue()
    {
        if (IsManagedValue()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, value.pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    void SetUndefined()
    {
        if (IsManagedValue()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, value.pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    bool IsManagedValue() const { return (type & 0x40) != 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0x0a; }

    bool SetMember(const char* name, const GFxValue& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }

    bool PushBack(const GFxValue& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_PushBack(pObjectInterface, value.pData, &val);
    }
};

struct Movie
{
    void UIUtils_CreateManagedString(GFxValue* out, const char* text);
};

struct TESFullName
{
    virtual void        Unk00();
    virtual void        GetFormComponentType();
    virtual void        InitializeDataComponent();
    virtual void        ClearDataComponent();
    virtual void        InitComponent();
    virtual void        Unk05();
    virtual void        Unk06();
    virtual void        GetFullNameLength();
    virtual const char* GetName();
};

struct Perk
{
    void*         vtable;        // 00
    uint64_t      unk08;
    uint32_t      flags;         // 10
    uint32_t      unk14;
    uint64_t      unk18;
    TESFullName fullName;      // 20
    uint8_t       padA8[0x98];
    uint16_t      kindId;        // C0
};

struct LinkedForm
{
    void*    vtable;             // 00
    uint64_t unk08;
    uint32_t flags;              // 10
    uint32_t unk14;
    uint16_t unk18;
    uint8_t  formType;           // 1A
    uint8_t  pad1B[0x35];
    void*    next;               // 50
    uint64_t unk58;
    Perk*    perk;               // 60
};

struct FormIterator
{
    LinkedForm** current;

    FormIterator(LinkedForm** start) : current(start) {}
    bool operator!=(const FormIterator& other) const { return current != other.current; }
    FormIterator& operator++() { ++current; return *this; }
    LinkedForm* operator*() const { return *current; }
};

struct FormArray
{
    LinkedForm** data;           // 00
    uint64_t     capacity;       // 08
    uint32_t     size;           // 10

    FormIterator begin() { return FormIterator(size == 0 ? 0 : data); }
    FormIterator end() { return FormIterator(size == 0 ? 0 : data + size); }
};

struct DataStore
{
    uint8_t   pad000[0xdd0];
    FormArray forms;             // DD0
};

extern DataStore* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct Owner
{
    uint64_t unk00;
    void*    kind;               // 08
};

struct Menu
{
    uint8_t pad00[0x40];
    Movie*  movie;               // 40
};

bool RobotModMenu_ShouldShowModSlot_uchar(Menu* menu, void* kind, uint8_t filter);

struct PerkVisitor
{
    Owner*    owner;             // 00
    uint8_t*  filter;            // 08
    Menu**    menu;              // 10
    GFxValue* entry;             // 18
    GFxValue* list;              // 20
    bool*     added;             // 28

    int RobotModMenu_lambda_3e9a314c_operator_call(Perk* perk, uint8_t filterKind, uint8_t rank);
};

int PerkVisitor::RobotModMenu_lambda_3e9a314c_operator_call(Perk* arMod, uint8_t aIdx, uint8_t acRank)
{
    if (BGSKeyword_GetTypedKeywordByIndex(2, arMod->kindId) == owner->kind && !(bool)((arMod->flags >> 7) & 1)) {
        TESFullName* fullName = &arMod->fullName;
        const char* name = fullName->GetName();
        if (name && *name && *filter == aIdx) {
            bool last = true;
            FormArray* forms = &BSTSingletonSDMBase_pinstanceS_TESDataHandler->forms;
            for (LinkedForm* form : *forms) {
                if (form && form->formType == 0x8f && !(bool)((form->flags >> 5) & 1) && form->perk == arMod)
                    last = form->next != 0;
            }

            BSFixedString keyIdxPrefix;
            BSFixedString_ctor(&keyIdxPrefix);
            GetPrefixForKeywordAndIndex(BGSKeyword_GetTypedKeywordByIndex(2, arMod->kindId), aIdx, &keyIdxPrefix, 0);
            char ptemp[0x104];
            memset(ptemp, 0, sizeof(ptemp));
            if (last && acRank > 1) {
                bool empty = BSFixedString_QLength(&keyIdxPrefix) == 0;
                const char* prefix = BSFixedString_QString(&keyIdxPrefix);
                const char* rankText = BGSMod_Attachment_Mod_GetRankSuffix(acRank);
                FormatTextBuffer(ptemp, 0x104, "%s%s%s %s", prefix, empty ? str_empty : str_empty_11, fullName->GetName(), rankText);
            } else {
                bool empty = BSFixedString_QLength(&keyIdxPrefix) == 0;
                const char* prefix = BSFixedString_QString(&keyIdxPrefix);
                FormatTextBuffer(ptemp, 0x104, "%s%s%s", prefix, empty ? str_empty : str_empty_11, fullName->GetName());
            }

            GFxValue str;
            (*menu)->movie->UIUtils_CreateManagedString(&str, ptemp);
            entry->SetMember("text", str);
            entry->SetMember("noScroll", GFxValue(true));
            entry->SetMember("rank", GFxValue((uint32_t)acRank));
            str.SetUndefined();
            entry->SetMember("filterFlag", GFxValue(RobotModMenu_ShouldShowModSlot_uchar(*menu, owner->kind, *filter) ? 1 : 2));
            list->PushBack(*entry);
            *added = true;
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_3e9a314c_operator_call

// @f4 0x140bb05d0  game/interface/menus/RobotModMenu.cpp:1392
namespace ns_RobotModMenu_lambda_69949924_operator_call {
class TESAmmo;
class EnchantmentItem;
class ActorValueInfo;
class TESObjectWEAP;
class TESForm {
public:
  virtual ~TESForm();
  char pad[0x12];
  unsigned char formType;
};
class TESEnchantableForm {
public:
  virtual ~TESEnchantableForm();
  EnchantmentItem *pEnchantment;
};
struct EnchTuple {
  EnchantmentItem *item;
  unsigned value;
};
struct TupleArray : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  EnchTuple *begin() const {
    return empty() ? 0 : static_cast<EnchTuple *>(data);
  }
  EnchTuple *end() const {
    return empty() ? 0 : static_cast<EnchTuple *>(data) + size;
  }
};
struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  EnchantmentItem **begin() const {
    return empty() ? 0 : static_cast<EnchantmentItem **>(data);
  }
  EnchantmentItem **end() const {
    return empty() ? 0 : static_cast<EnchantmentItem **>(data) + size;
  }
};
struct RangedData;
class TBO_InstanceData {
public:
  struct Methods {
    void (*destroy)(TBO_InstanceData *, unsigned);
    void *other[6];
    PtrArray *(*enchantments)(TBO_InstanceData *);
  } *methods;
  long refs;
  char pad[0x5c];
  TESAmmo *ammo;
  char pad2[0x28];
  RangedData *ppHolder;
  char pad3[0x10];
  TupleArray *damageTypes;
  void release() {
    if (!_InterlockedDecrement(&refs))
      methods->destroy(this, 1);
  }
};
struct BGSProjectile {
  char pad[0xe8];
  TESForm *Data_pExplosionType;
  TESForm *QForm() const { return Data_pExplosionType; }
};
struct RangedData {
  BGSProjectile *pOverrideProjectile;
  BGSProjectile *Get() const { return pOverrideProjectile; }
};
class TESObjectWEAP : public TESForm {
public:
  char pad1[0x1e0];
  TESAmmo *ammo;
  char pad2[0x28];
  RangedData *ppHolder;
  TBO_InstanceData *instance() {
    struct Methods {
      void *formMethods[87];
      TBO_InstanceData *(*get)(TESObjectWEAP *);
    };
    return (*reinterpret_cast<Methods **>(this))->get(this);
  }
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    if (spInstanceData)
      spInstanceData->release();
  }
};
struct WeapArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct DmgEntry {
  unsigned key;
  float value;
};
struct DmgArray {
  void *heap;
  DmgEntry *buffer;
  unsigned allocSize;
  unsigned pad;
  unsigned size;
};
extern float CombatFormulas_GetWeaponDisplayDamage(void *, const TESAmmo *, float);
extern unsigned BSTArray_Add_TESObjectWEAP(void *self, TESObjectWEAP *, unsigned);
struct ActorValue {
  char pad[0xa8];
  ActorValueInfo *info;
};
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
extern unsigned InventoryUserUIUtils_GetDamageTypePosition_ActorValueInfo(const ActorValueInfo &);
extern unsigned InventoryUserUIUtils_GetNumDamagePositions();
extern bool BGSEntryPoint_HandleEntryPoint(int, Actor *, ...);
extern Actor *pPlayer_2;
extern const float real_38d1b717;

struct EnchLambda {
  BGSObjectInstance &inst;
  float &mult;
  float &fdamage;
  DmgArray (&damages)[4];
  unsigned &idx;
};
struct EnchLambda2 {
  DmgArray (&damages)[4];
  unsigned &idx;
};
extern int RobotModMenu_lambda_8f600430_operator_call(EnchLambda *, EnchantmentItem *, unsigned);
extern int RobotModMenu_lambda_8dff298f_operator_call(EnchLambda2 *, EnchantmentItem *);

struct lambda_699499244ecfb084a60abfa49fb3b0d2 {
  WeapArray (&weapons)[4];
  unsigned &idx;
  unsigned &counter;
  DmgArray (&damages)[4];
  int operator()(TESForm *apObj) const;
};
// src: PC_PDB_2019 0x140bb05d0
int lambda_699499244ecfb084a60abfa49fb3b0d2::operator()(TESForm *apObj) const {
  if (apObj->formType == 0x2b) {
    TBO_InstanceData *data = static_cast<TESObjectWEAP *>(apObj)->instance();
    BGSObjectInstance weapInstance(apObj, data);
    float generalDamageMult = 1.0f;
    float fdamage = CombatFormulas_GetWeaponDisplayDamage(
        &weapInstance,
        weapInstance.spInstanceData
            ? weapInstance.spInstanceData->ammo
            : static_cast<TESObjectWEAP *>(weapInstance.pObject)->ammo,
        1.0f);
    BSTArray_Add_TESObjectWEAP(&weapons[idx], static_cast<TESObjectWEAP *>(apObj), counter);
    float adamage = fdamage < 0.0f ? -fdamage : fdamage;
    if (adamage > real_38d1b717) {
      unsigned pos = InventoryUserUIUtils_GetDamageTypePosition_ActorValueInfo(*BSTSingletonImplicit_ActorValue_QInstance().info);
      DmgArray &arr = damages[idx];
      unsigned found = ~0u;
      for (unsigned i = 0; i < arr.size && found == ~0u; ++i)
        if (pos == arr.buffer[i].key)
          found = i;
      if (counter++ != 0) {
        unsigned n = InventoryUserUIUtils_GetNumDamagePositions();
        damages[idx].buffer[n].value += fdamage;
      } else if (found != ~0u) {
        damages[idx].buffer[found].value += fdamage;
      }
    }
    BGSEntryPoint_HandleEntryPoint(0x23, pPlayer_2, &weapInstance, 0, &generalDamageMult);
    TupleArray *damageList = data->damageTypes;
    EnchLambda forEachEnchantment = {weapInstance, generalDamageMult, fdamage,
                                     damages, idx};
    if (damageList) {
      for (EnchTuple &t : *damageList)
        if (!RobotModMenu_lambda_8f600430_operator_call(&forEachEnchantment, t.item, t.value))
          break;
    }
    EnchLambda2 forEachEnchant2 = {damages, idx};
    TESEnchantableForm *ench = dynamic_cast<TESEnchantableForm *>(weapInstance.pObject);
    if (ench) {
      PtrArray *list = data->methods->enchantments(data);
      if (list) {
        for (EnchantmentItem *item : *list)
          if (RobotModMenu_lambda_8dff298f_operator_call(&forEachEnchant2, item) != 1)
            break;
      }
      RobotModMenu_lambda_8dff298f_operator_call(&forEachEnchant2, ench->pEnchantment);
    }
    TESObjectWEAP *weap = static_cast<TESObjectWEAP *>(apObj);
    BGSProjectile *h;
    if (data->ppHolder)
      h = data->ppHolder->Get();
    else if (weap->ppHolder)
      h = weap->ppHolder->Get();
    else
      h = 0;
    TESForm *f = h ? h->QForm() : 0;
    if (f) {
      TESEnchantableForm *e2 = dynamic_cast<TESEnchantableForm *>(f);
      if (e2)
        RobotModMenu_lambda_8dff298f_operator_call(&forEachEnchant2, e2->pEnchantment);
    }
  }
  return 1;
}
}   // namespace ns_RobotModMenu_lambda_69949924_operator_call

// @f4 0x140bb0bc0  game/interface/menus/RobotModMenu.cpp:1440
namespace ns_RobotModMenu_lambda_8dff298f_operator_call {

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;   // 08
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance() {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
            delete pData;
    }
    TESForm* pObject;                    // 00
    TBO_InstanceData* spInstanceData;    // 08
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator() : pPosition(0) {}
    T& operator*() const { return *pPosition; }
    BSTArrayIterator& operator++() { ++pPosition; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pPosition != arOther.pPosition; }
    T* pPosition;
};

template <class T>
class EffectArray {   // BSTArray<EffectItem*, BSTArrayHeapAllocator>
public:
    BSTArrayIterator<T> begin() const { BSTArrayIterator<T> kIt; if (uiSize) kIt.pPosition = pData; return kIt; }
    BSTArrayIterator<T> end() const { BSTArrayIterator<T> kIt; if (uiSize) kIt.pPosition = pData + uiSize; return kIt; }
    T* pData;           // 00
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;    // 10
};

class MagicItem {
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk68;
    uint64_t strFullName_StringData_pData;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t pKeywordsA;
    uint64_t unk90;
    EffectArray<EffectItem*> listOfEffects;   // 98
};

struct EffectVisitor {
    uint32_t RobotModMenu_lambda_d99ea263_operator_call(EffectItem* apEffect);   // per-effect visit
    BGSObjectInstance* pInstance;   // 00
    BGSObjectInstance* pNone;       // 08
    uint64_t uiData0;               // 10
    uint64_t uiData8;               // 18
};

class MagicItemVisitor {
public:
    uint32_t RobotModMenu_lambda_8dff298f_operator_call(MagicItem* apItem);
    uint64_t uiData0;   // 00
    uint64_t uiData8;   // 08
};

// Visits every effect of a magic item with an object instance of the item.
uint32_t MagicItemVisitor::RobotModMenu_lambda_8dff298f_operator_call(MagicItem* apEnch) {
    BGSObjectInstance enchantment(reinterpret_cast<TESForm*>(apEnch), 0);
    BGSObjectInstance unknownTarget(0, 0);
    if (apEnch) {
        EffectVisitor kVisitor = { &enchantment, &unknownTarget, uiData0, uiData8 };
        for (EffectItem* pEffect : apEnch->listOfEffects) {
            if (kVisitor.RobotModMenu_lambda_d99ea263_operator_call(pEffect) != 1)
                break;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_8dff298f_operator_call

// @f4 0x140bb3450  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_8feaaf77 {

struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8feaaf77(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_95d881d9(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8feaaf77(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_95d881d9(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_8feaaf77

// @f4 0x140bb43e0  bscore/BSTArray.inl:102
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_ctor_RobotModMenu {
// src: PC_PDB_2019 0x140bb43e0
#define BSTARRAY_SPECIAL_MEMBERS

class TESBoundObject;

template <class A, class B>
struct BSTTuple {
    BSTTuple() {}
    BSTTuple(const A& a, const B& b) : first(a), second(b) {}
    BSTTuple(const BSTTuple& r) : first(r.first), second(r.second) {}

    A first;
    B second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    BSTArray(const BSTArray& aCopy);
    ~BSTArray() {}

    const T* begin() const {
        const T* p = 0;
        if (this->size) {
            p = static_cast<const T*>(this->data);
        }
        return p;
    }

    const T* end() const {
        const T* p = 0;
        if (this->size) {
            p = static_cast<const T*>(this->data) + this->size;
        }
        return p;
    }

    void push_back(const T& arValue) {
        uint32_t uiIndex = this->AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this),
            this->capacity,
            sizeof(T));
        if (uiIndex != 0xFFFFFFFFu) {
            T* pSlot = static_cast<T*>(this->data) + uiIndex;
            if (pSlot) {
                ::new (pSlot) T(arValue);
            }
        }
    }
};

template <class T, class Allocator>
BSTArray<T, Allocator>::BSTArray(const BSTArray& aCopy) {
    this->InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), aCopy.size, sizeof(T));
    const T* pBegin = aCopy.begin();
    const T* pEnd = aCopy.end();
    for (const T* it = pBegin; it != pEnd; ++it) {
        this->push_back(*it);
    }
}

template BSTArray<BSTTuple<TESBoundObject*, unsigned int>, BSTArrayHeapAllocator>::BSTArray(
    const BSTArray<BSTTuple<TESBoundObject*, unsigned int>, BSTArrayHeapAllocator>& aCopy);
}   // namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_ctor_RobotModMenu
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140bb5780  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_RobotModMenu_g_pRobotModMenuNameA_CreateMenu {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// src: RTTI (class key)
class RobotModMenu : public IMenu {
public:
    // RobotModMenu::RobotModMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    RobotModMenu* RobotModMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pRobotModMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a RobotModMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<RobotModMenu, &g_pRobotModMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x870);  // sizeof(RobotModMenu)
    if (memory) {
        return static_cast<RobotModMenu*>(memory)->RobotModMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_RobotModMenu_g_pRobotModMenuNameA_CreateMenu
