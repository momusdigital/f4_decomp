// Functions of game/interface/menus/CookingMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint2.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <memory>
#include <new>
#include "shared/SWFToCodeFunctionHandler.h"
#include "ENUM_FORM_ID.h"
#include "NiAVObject.h"
#include "TESObjectREFR.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "shared/BSInputEventUser.h"
#include "shared/NiQuaternion.h"
#include "shared/OwnedObject.h"
#include "types/BGSConstructibleObject.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSKeyword.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/ScrapHeap.h"
#include "types/BGSPerk.h"
#include "types/BGSInventoryItem.h"
#include "types/ExtraDataList.h"
#include "types/IMenu.h"
#include "types/TESConditionItem.h"
#include "shared/TESCondition.h"
#include "enums/BSContainer.h"

// @f4 0x140b10ce0  game/interface/menus/CookingMenu.cpp:43
namespace ns_CookingMenu_dtor {
extern "C" {
    void BSTArrayBase_dtor(BSTArrayBase* self);
    void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self);
}


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};


class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
};

class ExamineMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    virtual ~ExamineMenu();
    uint8_t pad18[0x810 - 0x18];
};

class CookingMenu : public ExamineMenu {
public:
    virtual ~CookingMenu();

    BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator> AvailableRecipes;
    bool bFilledModSlots;
    bool bSelectedValidRecipe;
};

// src: PC_PDB_2019 0x140b10ce0
CookingMenu::~CookingMenu() {
}
}   // namespace ns_CookingMenu_dtor

// @f4 0x140b10dc0  game/interface/menus/CookingMenu.cpp:83
namespace ns_CookingMenu_BuildConfirmed {
class ExtraDataList;
class TESFurniture : public TESForm {};
class TESBoundObject : public TESForm {};
class BGSConstructibleObject : public TESForm {
public:
    char recipeComponents[0x40];
    TESForm* pCreatedItem;
    BGSKeyword* pBenchKeyword;
    struct { unsigned short numConstructed; } Data;
};
extern TBO_InstanceData* ExtraDataList_GetInstanceData(const ExtraDataList*);
struct IKeywordFormBase {
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};
struct ReferenceEventBases { virtual ~ReferenceEventBases(); char events[0x28]; };
class TESObjectREFR : public TESForm, public ReferenceEventBases, public IKeywordFormBase {
public:
    char referenceState[0xe0-0x58];
    TESForm* objectReference;
    char loadedState[0x18];
    ExtraDataList* spExtraList;
    bool HasKeyword(const BGSKeyword* keyword) const {
        const IKeywordFormBase* keywordForm = this;
        TBO_InstanceData* data = ExtraDataList_GetInstanceData(spExtraList);
        return keywordForm->HasKeyword(keyword, data);
    }
    TESForm* GetObjectReference() const { return objectReference; }
};
class PlayerCharacter : public TESObjectREFR {
public:
    class ScopedInventoryChangeMessageContext {
        bool showAdd, showDrop;
    public:
        ScopedInventoryChangeMessageContext(bool, bool);
        ~ScopedInventoryChangeMessageContext();
    };
};
extern PlayerCharacter* pPlayer_2;
extern BGSKeyword* WorkbenchCookingKeyword_DO_pForm;
extern BGSSoundDescriptorForm* CookingMenuCraftingLoopSound_DO_pForm;
extern BGSSoundDescriptorForm* ChemlabMenuCraftingLoopSound_DO_pForm;
extern float fCookingExpBase_uValue_str, fCookingExpMult_uValue_str, fCookingExpMax_uValue_str;
extern TBO_InstanceData* ExtraDataList_GetInstanceData(const ExtraDataList*);
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(other.ptr) { if (ptr) ptr->IncRef(); }
    ~BSTSmartPointer() { if (ptr) ptr->DecRef(); }
};
class ExtraDataList { public: void IncRef(); void DecRef(); };
typedef BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> ExtraListPtr;
extern void TESObjectREFR_AddInventoryItem(TESObjectREFR*, TESBoundObject*, ExtraListPtr, unsigned, TESObjectREFR*, const void*, const TESObjectREFR*);
struct TutorialEvent { BSFixedString eventName; TESForm* associatedForm; };
struct TutorialEventSources { char otherSources[0x120]; char tutorialSource; };
extern TutorialEventSources* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString*, const char*);
extern BSFixedString* BSFixedString_ctor_2(BSFixedString*, const BSFixedString&);
extern void BSFixedString_dtor(BSFixedString*);
extern void BSTEventSource_TutorialEvent_Notify(void*, const TutorialEvent&);
extern void ItemCrafted_NotifyOfItemCrafted(const TESFurniture*, const BGSConstructibleObject*);

namespace Scaleform { namespace GFx {
class Value;
extern bool Scaleform_GFx_Value_ObjectInterface_GetMember(void*, void*, const char*, Value*, bool);
extern void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, Value*, void*);
class Value {
public:
    void* pObjectInterface;
    unsigned Type;
    union { bool BValue; void* pData; } mValue;
    unsigned __int64 DataAux;
    Value(): pObjectInterface(0), Type(0) {}
    ~Value() {
        if (IsManagedValue())
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    }
    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    bool GetMember(const char* name, Value* value) const {
        return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, mValue.pData, name, value, (Type & 0x8f) == 10);
    }
};
}}
struct ModChoiceData {
    TESForm* object;
    const BGSConstructibleObject* recipe;
    void* requiredItems;
    BSTArrayHeapAllocator requiredPerkStorage;
    BSTArrayBase requiredPerks;
    unsigned char rank, index;
    char choiceState[6];
};
class ExamineMenu {
public:
    struct Methods { void* menuFunctions[63]; void (*UpdateModChoiceList)(ExamineMenu*); }* methods;
    char inputState[0x18];
    Scaleform::GFx::Value MenuObj;
    char workbenchState[0x2d0-0x40];
    ModChoiceData* ModChoiceArray;
    char arrayState[0x10];
    unsigned uiModChoiceIndex;
    char selectionState[0xc];
    TESObjectREFR* spWorkbenchRef;
    char examineState[0x558-0x300];
    bool bQueueItemHighlight;
protected:
    void ConsumeSelectedItems(bool, const BGSSoundDescriptorForm*);
public:
    void RewardExperienceForBuildingConstructibleObject(const BGSConstructibleObject*, float, float, float);
    void UpdateRequiredPartsList();
};
class CookingMenu : public ExamineMenu {
protected:
    void BuildConfirmed(bool);
};

// src: PC_PDB_2019 0x140b10dc0
void CookingMenu::BuildConfirmed(bool)
{
    PlayerCharacter::ScopedInventoryChangeMessageContext suppressDropSounds(false, true);
    const BGSConstructibleObject* recipe = ModChoiceArray[uiModChoiceIndex].recipe;
    if (recipe) {
        TESForm* item = recipe->pCreatedItem;
        TESBoundObject* bound = item && item->IsBoundObject() ? static_cast<TESBoundObject*>(item) : 0;
        TESObjectREFR_AddInventoryItem(pPlayer_2, bound, ExtraListPtr(), recipe->Data.numConstructed, 0, 0, 0);

        Scaleform::GFx::Value autoBuild;
        MenuObj.GetMember("autoBuild", &autoBuild);
        TESObjectREFR* bench = spWorkbenchRef;
        BGSKeyword* keyword = WorkbenchCookingKeyword_DO_pForm;
        const BGSSoundDescriptorForm* sound = bench && keyword && bench->HasKeyword(keyword)
            ? CookingMenuCraftingLoopSound_DO_pForm : ChemlabMenuCraftingLoopSound_DO_pForm;
        ConsumeSelectedItems(autoBuild.mValue.BValue, sound);
        RewardExperienceForBuildingConstructibleObject(recipe, fCookingExpBase_uValue_str, fCookingExpMult_uValue_str, fCookingExpMax_uValue_str);
        bQueueItemHighlight = true;
        methods->UpdateModChoiceList(this);
        UpdateRequiredPartsList();
        {
            BSFixedString name;
            TutorialEvent event;
            BSFixedString_ctor_2(&event.eventName, *BSFixedString_ctor_char(&name, "CookingSuccess"));
            event.associatedForm = 0;
            BSTEventSource_TutorialEvent_Notify(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->tutorialSource, event);
            BSFixedString_dtor(&event.eventName);
            BSFixedString_dtor(&name);
        }
        TESFurniture* furniture = spWorkbenchRef && spWorkbenchRef->GetObjectReference()->cFormType == 0x2a
            ? static_cast<TESFurniture*>(spWorkbenchRef->GetObjectReference()) : 0;
        if (furniture != 0) ItemCrafted_NotifyOfItemCrafted(furniture, recipe);
    }
}
}   // namespace ns_CookingMenu_BuildConfirmed

// @f4 0x140b110b0  game/interface/menus/CookingMenu.cpp:194
namespace ns_CookingMenu_RegisterMenuComponents {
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
    uint8_t pad2F0[0x50];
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

// The menu that cooks food.  src: PC_PDB_2019 (class name)
class CookingMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& arParams);

private:
    void FindValidRecipesAndCategories();
};

// Registers the menu's parts: the examine menu's, then the recipes and their categories, the slot list, cooking
// mode, and the labels of the category and recipe lists, and the slot mode.
// src: PC_PDB_2019 0x140b110b0
void CookingMenu::RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& arParams)
{
    ExamineMenu::RegisterMenuComponents(arParams);
    FindValidRecipesAndCategories();
    UpdateModSlotList();
    menuObj.Invoke("CookingMode");
    Scaleform::GFx::Value gfxlabel("$CATEGORIES");
    menuObj.Invoke("SetModSlotsLabel", 0, &gfxlabel, 1);
    gfxlabel = "$RECIPES";
    menuObj.Invoke("SetModsLabel", 0, &gfxlabel, 1);
    menuObj.Invoke("InventoryModeToSlotsMode");
}
}   // namespace ns_CookingMenu_RegisterMenuComponents

// @f4 0x140b11330  game/interface/menus/CookingMenu.cpp:236
namespace ns_CookingMenu_UpdateItemCard {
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
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        bool BValue;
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
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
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

// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_dtor(BSTArrayBase* array);

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}


// A BSTArray in scrap memory.  src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    __forceinline ~BSScrapArray()
    {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    __forceinline void DestructItems(uint32_t start, uint32_t count)
    {
        T* item = static_cast<T*>(data) + start;
        for (uint32_t i = 0; i < count; ++i, ++item) {
            item->~T();
        }
    }
    T* GetData() const { return data; }
    T* begin() const { return size == 0 ? 0 : GetData(); }
    T* end() const { return size == 0 ? 0 : GetData() + size; }

    // Visits each element while the functor goes on.  src: PC_PDB_2019 (template name)
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        T* it = begin();
        T* last = end();
        for (; it != last; ++it) {
            BSContainer::ForEachResult result = functor(*it);
            if (result != BSContainer::kContinue) {
                return result;
            }
        }
        return BSContainer::kContinue;
    }
};


class TESBoundObject;

// An item in an inventory.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: the object
// and its stacks)
class BGSInventoryItem {
public:
    BGSInventoryItem() : object(0), stacks(0) {}
    // src: PC_PDB_2019 (bound name)
    ~BGSInventoryItem();
    TESBoundObject* object;
    void* stacks;
};

// A pair of values.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

// The item card helpers.  src: PC_PDB_2019 (namespace name)
namespace InventoryUserUIUtils {
    // src: PC_PDB_2019 (bound name)
    void PopulateItemCardInfo_Helper(Scaleform::GFx::Value& infoObj, const BGSInventoryItem& item, unsigned int stack,
        BSScrapArray<BSTTuple<const BGSInventoryItem*, unsigned int> >& compareItems, bool forceArmor);
}

// The movie's names ("InfoObj", "RefreshItemCard").  src: reasoned
extern const char str_InfoObj[];
extern const char str_RefreshItemCard[];

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and layout)
class ExamineMenu : public IMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    BGSInventoryItem* GetModdedInventoryItem();

public:
    uint8_t pad40[0x488];
    Scaleform::GFx::Value ItemInfoList;   // +4C8
    uint8_t pad4E8[0x328];
};

// The cooking menu.  src: PC_PDB_2019 (class name and layout)
class CookingMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    virtual void UpdateItemCard(bool abCompare);

public:
    uint8_t pad810[0x18];
    bool bFilledModSlots;         // +828
    bool bSelectedValidRecipe;   // +829
};

// Fills the item card with the selected recipe's item, or an empty card, and asks the movie to show it.
// src: PC_PDB_2019 0x140b11330
void CookingMenu::UpdateItemCard(bool abCompare)
{
    BSScrapArray<BSTTuple<const BGSInventoryItem*, unsigned int> > compareItems;
    if (bSelectedValidRecipe && GetModdedInventoryItem()) {
        Scaleform::GFx::Value infoObj;
        ItemInfoList.GetMember(str_InfoObj, &infoObj);
        BGSInventoryItem emptyItem;
        InventoryUserUIUtils::PopulateItemCardInfo_Helper(infoObj, *GetModdedInventoryItem(), 0, compareItems, false);
        menuObj.Invoke(str_RefreshItemCard);
    } else {
        Scaleform::GFx::Value infoObj;
        ItemInfoList.GetMember(str_InfoObj, &infoObj);
        BGSInventoryItem emptyItem;
        InventoryUserUIUtils::PopulateItemCardInfo_Helper(infoObj, emptyItem, 0, compareItems, false);
        menuObj.Invoke(str_RefreshItemCard);
    }
}
}   // namespace ns_CookingMenu_UpdateItemCard

// @f4 0x140b114b0  game/interface/menus/CookingMenu.cpp:259
namespace ns_CookingMenu_UpdateModChoiceList {
class BGSKeyword;
class TESBoundObject;

namespace Scaleform
{
namespace GFx
{
// A Scaleform value: an object interface, a type tag and the data.
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_Int = 0x03,
        VT_DisplayObject = 0x0a,
        VT_ManagedBit = 0x40,
        VT_TypeMask = 0x8f
    };

    class ObjectInterface
    {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
        bool RemoveElements(void* pdata, unsigned idx, int count);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    Value(int v) : pObjectInterface(nullptr), Type(VT_Int) { mValue.IValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    bool IsDisplayObject() const { return (Type & VT_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = nullptr;
    }
    void SetInt(int v)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Int;
        mValue.IValue = v;
    }
    void SetUndefined()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* presult = nullptr)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, nullptr, 0, IsDisplayObject());
    }
    bool ClearElements() { return pObjectInterface->RemoveElements(mValue.pData, 0, -1); }

    ObjectInterface* pObjectInterface;
    unsigned Type;
    union ValueUnion
    {
        int IValue;
        unsigned UIValue;
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};
}
}

// The filter keywords of a recipe.
class BGSTypedKeywordValueArray9
{
public:
    void* pArray;
    unsigned int uiSize;
};

// A cooking recipe: its created item and its filter keywords.
class BGSConstructibleObject : public TESForm
{
public:
    unsigned char formComponents[0x40];
    TESForm* pCreatedItem;   // 0x60
    BGSKeyword* pBenchKeyword;   // 0x68
    unsigned int uiData;   // 0x70
    BGSTypedKeywordValueArray9 FilterKeywords;   // 0x78
};

class WorkbenchMenuBase
{
public:
    // One entry of the mod list (0x38 bytes).
    struct ModChoiceData
    {
        ~ModChoiceData();

        unsigned char data[0x38];
    };

    virtual ~WorkbenchMenuBase();
};

class CookingMenu;

// Adds the mod choices of one recipe whose filter keyword matches the current slot.
struct AddRecipeModChoices
{
    const BGSKeyword** ppslot;
    BGSConstructibleObject** ppobj;
    TESBoundObject** ppcreated;
    CookingMenu* pmenu;
};

// Adds one mod choice to the menu's entry list.
struct AddModChoiceEntry
{
    CookingMenu* pmenu;
    Scaleform::GFx::Value* pentryList;
    TESBoundObject** pplastBuiltItem;
    unsigned int* puiindex;
};

// Orders the mod choices.
struct ModChoiceLess
{
};

// The out-of-line callees below are template instances over the original source's lambdas, which cannot be spelled
// here, so they keep their placeholder names; the real name of each is on the line above it.
// BGSTypedKeywordValueArray<9>::ForEachKeyword<lambda>
void BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_1a3c5b5d(BGSTypedKeywordValueArray9* pkeywords, AddRecipeModChoices& visitor);
// ArrayPartitionRecursive<WorkbenchMenuBase::ModChoiceData, lambda, BSTArrayHeapAllocator>
unsigned int ArrayPartitionRecursive_lambda_139aa64f(BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>& array, const ModChoiceLess& less, unsigned int uiLow, unsigned int uiHigh);
// ArrayQuickSortRecursive<WorkbenchMenuBase::ModChoiceData, lambda, BSTArrayHeapAllocator>
void ArrayQuickSortRecursive_lambda_139aa64f(BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>& array, const ModChoiceLess& less, unsigned int uiLow, unsigned int uiHigh);
// the entry-adding lambda's operator() of CookingMenu::UpdateModChoiceList
int CookingMenu_lambda_df302c8a_operator_call(AddModChoiceEntry* visitor, WorkbenchMenuBase::ModChoiceData& choice);

class ExamineMenu : public WorkbenchMenuBase
{
protected:
    const BGSKeyword* GetCurrentSlotKeyword();
    virtual void UpdateModChoiceList();

public:
    unsigned char menuData[0x2c8];
    BSTArray<ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;   // 0x2d0
    unsigned int uiModChoiceIndex;   // 0x2e8
    unsigned char examineData[0x1fc];
    Scaleform::GFx::Value MenuObj;   // 0x4e8
    unsigned char inventoryData[0x40];
    TESBoundObject* pLastBuiltItem;   // 0x548
    unsigned char lastBuiltData[0x8];
    bool bModChoicesUpdated;   // 0x558
    unsigned char extraData[0x2b7];
};

class CookingMenu : public ExamineMenu
{
protected:
    virtual void UpdateModChoiceList();

public:
    BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator> AvailableRecipes;   // 0x810
    bool bFilledModSlots;   // 0x828
    bool bSelectedValidRecipe;   // 0x829
};

// The bound object a recipe creates, if it creates one.
// Q14: takes the recipe pointer by const reference so the field is reloaded after the virtual call, as in the game.
inline TESBoundObject* GetCreatedBoundObject(BGSConstructibleObject* const& rpobj)
{
    if (rpobj->pCreatedItem && rpobj->pCreatedItem->IsBoundObject())
        // TESBoundObject is only forward-declared in the shared headers, so the downcast cannot be a static_cast yet.
        return reinterpret_cast<TESBoundObject*>(rpobj->pCreatedItem);
    return nullptr;
}

// Sorts the mod choices (the top level of the game's quick sort, inlined).
inline void SortModChoices(BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>& rArray, const ModChoiceLess& less)
{
    unsigned int uiCount = rArray.size;
    if (uiCount > 1)
    {
        unsigned int uiHigh = uiCount - 1;
        if (uiHigh != 0)
        {
            unsigned int uiPivot = ArrayPartitionRecursive_lambda_139aa64f(rArray, less, 0, uiHigh);
            if (uiPivot != 0)
                ArrayQuickSortRecursive_lambda_139aa64f(rArray, less, 0, uiPivot - 1);
            if (uiPivot < rArray.size - 1)
                ArrayQuickSortRecursive_lambda_139aa64f(rArray, less, uiPivot + 1, uiHigh);
        }
    }
}

// src: PC_PDB_2019 0x140b114b0
void CookingMenu::UpdateModChoiceList()
{
    TESBoundObject* plastBuiltItem = pLastBuiltItem;
    BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>& rModChoices = ModChoiceArray;  // Q14: one reference keeps the array base in a register

    if (rModChoices.data)
    {
        WorkbenchMenuBase::ModChoiceData* pchoice = static_cast<WorkbenchMenuBase::ModChoiceData*>(rModChoices.data);
        unsigned int uiCount = rModChoices.size;  // Q14: count cached before the destructor loop
        for (unsigned int i = 0; i < uiCount; ++i)
            pchoice[i].~ModChoiceData();
        rModChoices.Deallocate();
        rModChoices.size = 0;
    }

    const BGSKeyword* pslot = GetCurrentSlotKeyword();
    if (!pslot)
        return;

    // Q14: begin and end written as the array's inlined begin()/end() pair, which gives the game's out-of-line else blocks
    BGSConstructibleObject** pit = nullptr;
    if (AvailableRecipes.size)
        pit = static_cast<BGSConstructibleObject**>(AvailableRecipes.data);
    BGSConstructibleObject** pend = !AvailableRecipes.size ? nullptr : static_cast<BGSConstructibleObject**>(AvailableRecipes.data) + AvailableRecipes.size;
    for (; pit != pend; ++pit)
    {
        BGSConstructibleObject* apObj = *pit;
        TESBoundObject* pcreatedObj = GetCreatedBoundObject(apObj);
        if (pcreatedObj)
        {
            AddRecipeModChoices visitor = { &pslot, &apObj, &pcreatedObj, this };
            BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_1a3c5b5d(&apObj->FilterKeywords, visitor);
        }
    }

    SortModChoices(rModChoices, ModChoiceLess());  // Q14: comparator passed as a temporary (zeroed byte, shared stack slot)

    Scaleform::GFx::Value gfxselectedIndex(0);
    Scaleform::GFx::Value entryList;
    MenuObj.GetMember("entryList", &entryList);
    entryList.ClearElements();

    unsigned int uiindex = 0;
    uiModChoiceIndex = 0;
    if (pslot)  // Q14: repeated check, kept because the game's code tests pslot again here
    {
        AddModChoiceEntry visitor = { this, &entryList, &plastBuiltItem, &uiindex };
        // Q14: same inlined begin()/end() form as the recipe loop above
        WorkbenchMenuBase::ModChoiceData* pchoice = nullptr;
        if (rModChoices.size)
            pchoice = static_cast<WorkbenchMenuBase::ModChoiceData*>(rModChoices.data);
        WorkbenchMenuBase::ModChoiceData* pchoiceEnd = !rModChoices.size ? nullptr : static_cast<WorkbenchMenuBase::ModChoiceData*>(rModChoices.data) + rModChoices.size;
        for (; pchoice != pchoiceEnd; ++pchoice)
        {
            if (CookingMenu_lambda_df302c8a_operator_call(&visitor, *pchoice) != 1)
                break;
        }
    }

    MenuObj.SetMember("entryList", entryList);
    MenuObj.Invoke("InvalidateData");
    gfxselectedIndex.SetInt(uiModChoiceIndex);
    MenuObj.SetMember("selectedIndex", gfxselectedIndex);
    bModChoicesUpdated = true;
    entryList.SetUndefined();
}
}   // namespace ns_CookingMenu_UpdateModChoiceList

// @f4 0x140b11810  game/interface/menus/CookingMenu.cpp:367
namespace ns_CookingMenu_UpdateModSlotList {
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
        bool RemoveElements(void* data, unsigned int index, int count);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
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
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform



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
    T* begin() const { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() const { return size == 0 ? 0 : static_cast<T*>(data) + size; }
};

class BGSComponent;

// A form and a count.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
    A first;
    B second;
};


// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;                                     // +20
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and layout)
class ExamineMenu : public IMenu {
public:
    uint8_t pad40[0x400];
    BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*> > SlotObjects;   // +440
    uint8_t pad458[0xb0];
    Scaleform::GFx::Value ModSlotList;                                 // +508
    uint8_t pad528[0x2e8];
};

class CookingMenu;

// The lambda that adds one modification slot to the list, written as a class named after its type (lambda types
// cannot be named); it calls its out-of-line body.  src: PC_PDB_2019 (class name)
struct _lambda_a56343be926347fb7db98628a45fd6f6_ {
    CookingMenu* menu;
    Scaleform::GFx::Value& entryList;
    BSContainer::ForEachResult operator()(const BSTTuple<NiAVObject*, const BGSKeyword*>& slot)
    {
        return CookingMenu_lambda_a56343be_operator_call(slot);
    }
    // _lambda_a56343be926347fb7db98628a45fd6f6_::operator()  // src: PC_PDB_2019 0x140b125d0
    BSContainer::ForEachResult CookingMenu_lambda_a56343be_operator_call(BSTTuple<NiAVObject*, const BGSKeyword*> slot);
};

// The cooking station menu.  src: PC_PDB_2019 (class name)
class CookingMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    virtual void UpdateModSlotList();

public:
    uint8_t pad810[0x18];
    bool bFilledModSlots;                                              // +828  src: PC_PDB_2019 (field name)
};

// Fills the cooking station's slot list once: one entry for each slot object, then selects the first and redraws
// the list.
// src: PC_PDB_2019 0x140b11810
void CookingMenu::UpdateModSlotList()
{
    if (!bFilledModSlots) {
        Scaleform::GFx::Value entryList;
        if (ModSlotList.GetMember("entryList", &entryList)) {
            entryList.RemoveElements(0);
            {
                _lambda_a56343be926347fb7db98628a45fd6f6_ lambda = { this, entryList };
                BSContainer::ForEachResult result = BSContainer::kContinue;
                BSTTuple<NiAVObject*, const BGSKeyword*>* it = SlotObjects.begin();
                BSTTuple<NiAVObject*, const BGSKeyword*>* end = SlotObjects.end();
                for (; it != end; ++it) {
                    result = lambda(*it);
                    if (result != BSContainer::kContinue) {
                        break;
                    }
                }
            }
            ModSlotList.SetMember("entryList", entryList);
            ModSlotList.SetMember("selectedIndex", Scaleform::GFx::Value(0));
            ModSlotList.Invoke("InvalidateData");
        }
        bFilledModSlots = true;
    }
}
}   // namespace ns_CookingMenu_UpdateModSlotList

// @f4 0x140b11fb0  game/interface/menus/CookingMenu.cpp:273
namespace ns_CookingMenu_lambda_1a3c5b5d_operator_call {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESBoundObject;
class ButtonHintBar;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

namespace Scaleform {
namespace GFx {
class Movie;

// A value passed between the game and a Flash movie.  src: PC_PDB_2019 Scaleform::GFx::Value (layout)
class Value {
public:
    class ObjectInterface;

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    void* mValue;
    uint64_t DataAux;
};
}
}


// A BSTArray on the heap allocator whose items this function never reaches.
struct Unknown_HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};





// An optional HUD mode.  src: PC_PDB_2019 BSTOptional<HUDModeType> (layout)
struct Unknown_HUDMode {
    const char* Value;
    bool bHasValue;
};

// The base of the game's own menus.  src: PC_PDB_2019 GameMenuBase (layout)
class GameMenuBase : public IMenu {
public:
    Unknown_HeapArray ShaderFXObjectsA;
    std::unique_ptr<BSGFxShaderFXTarget> pFilterHolder;
    std::unique_ptr<ButtonHintBar> pButtonHintBar_mc;
    Unknown_HeapArray CachedColorFXInfosA;
    Unknown_HeapArray CachedBackgroundFXInfosA;
    BSReadWriteLock CachedQuadsLock;
    Unknown_HUDMode MenuHUDMode;
};





// A set of strings in a scatter table.  src: PC_PDB_2019 BSTSet<BSFixedString> (layout)
struct Unknown_StringSet {
    uint64_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiAllocSize;
    void* pEntries;
};

// Shows the 3D model of the selected item of a menu.  src: PC_PDB_2019 Inventory3DManager (layout)
class Inventory3DManager : public BSInputEventUser {
public:
    uint8_t bUseBoundForScale : 1;
    uint8_t bStartedZoomThisFrame : 1;
    uint8_t bUseStoredModelPosition : 1;
    uint8_t bRotating : 1;
    uint8_t bModelPositionInScreenCoords : 1;
    uint8_t bCenterOnBoundCenter : 1;
    NiPoint3 ModelPosition;
    float ModelScale;
    __declspec(align(16)) Unknown_HeapArray LoadedModelsA;
    NiPoint3 InitialPosition;
    NiPoint3 StoredPostion;
    NiMatrix3 InitialRotation;
    __declspec(align(16)) NiQuaternion StoredRotation;
    NiPoint2 PreviousInput;
    void* spLoadTask;
    TESObjectREFR* pTempRef;
    ExtraDataList* spOriginalExtra;
    const char* str3DRendererName;
    BGSInventoryItem QueuedDisplayItem;
    uint32_t uiItemExtraIndex;
    TESForm* pItemBase;
    uint8_t DisableInputUserCount;
    Unknown_StringSet DisableRendererUsers;
    float fStoredXRotation;
    float fZoomDirection;
    float fZoomProgress;
    float MinZoomModifier;
    float MaxZoomModifier;
    uint32_t uiHightlightedPart;
    bool bQueueShowItem;
    bool bMouseRotation;
    bool bPrevUsesCursorFlag;
    bool bPrevUpdateUsesCursorFlag;
    bool AddedLightsToScene;
};

// The event source of an inventory list.  src: PC_PDB_2019 BSTEventSource<BGSInventoryListEvent::Event> (layout)
struct Unknown_EventSource {
    BSSpinLock mLock;
    Unknown_HeapArray pSinksA;
    Unknown_HeapArray pPendingRegistersA;
    Unknown_HeapArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// A list of inventory items.  src: PC_PDB_2019 BGSInventoryList (layout)
class BGSInventoryList : public Unknown_EventSource {
public:
    Unknown_HeapArray DataA;
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;
};

// The base of the workbench menus.  src: PC_PDB_2019 WorkbenchMenuBase (layout)
class WorkbenchMenuBase : public GameMenuBase {
public:
    // One mod or object the menu offers.  src: PC_PDB_2019 WorkbenchMenuBase::ModChoiceData
    struct ModChoiceData {
        ModChoiceData(BGSConstructibleObject* apRecipe, TESBoundObject* apObj, uint8_t aucIndex);
        ModChoiceData(const ModChoiceData& aCopy);
        ~ModChoiceData();

        union {
            BGSMod::Attachment::Mod* pMod;
            TESBoundObject* pObj;
        };
        const BGSConstructibleObject* pRecipe;
        void* pRequiredItems;
        Unknown_HeapArray RequiredPerksA;
        uint8_t cRank;
        uint8_t Index;
    };

    // A BSTArray<ModChoiceData> on the heap allocator.
    struct ModChoiceDataArray {
        void Add(const ModChoiceData& item)
        {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &allocator;
            uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(ModChoiceData));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != 0xffffffff) {
                ModChoiceData* slot = static_cast<ModChoiceData*>(allocator.data) + index;
                if (slot) {
                    new (slot) ModChoiceData(item);
                }
            }
        }

        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    };

    TESObjectREFR* spSharedContainerRef;
    TESObjectREFR* spWorkbenchContainerRef;
    Unknown_HeapArray SharedContainersA;
    Inventory3DManager _3DModelManager;
    BGSInventoryList OptimizedAutoBuildInv;
    ModChoiceDataArray ModChoiceArray;
};

static_assert(sizeof(IMenu) == 112, "IMenu");
static_assert(sizeof(GameMenuBase) == 224, "GameMenuBase");
static_assert(sizeof(Inventory3DManager) == 320, "Inventory3DManager");
static_assert(sizeof(BGSInventoryList) == 128, "BGSInventoryList");
static_assert(sizeof(WorkbenchMenuBase::ModChoiceData) == 56, "ModChoiceData");
static_assert(offsetof(WorkbenchMenuBase, ModChoiceArray) == 720, "ModChoiceArray");


namespace BSContainer {
// What a ForEach callback asks for next.  src: PC_PDB_2019 BSContainer::ForEachResult
enum ForEachResult {
    kStop,
    kContinue
};
}

// The cooking menu's lambda: adds a mod choice for the object when the keyword is the one it looks for.
// src: PC_PDB_2019 0x140b11fb0
struct Unknown_Lambda {
    BSContainer::ForEachResult CookingMenu_lambda_1a3c5b5d_operator_call(BGSKeyword* apKeyword) const;

    BGSKeyword** ppKeyword;
    BGSConstructibleObject** ppRecipe;
    TESBoundObject** ppObject;
    WorkbenchMenuBase* pMenu;
};

BSContainer::ForEachResult Unknown_Lambda::CookingMenu_lambda_1a3c5b5d_operator_call(BGSKeyword* apKeyword) const
{
    bool added = false;
    if (apKeyword == *ppKeyword) {
        WorkbenchMenuBase::ModChoiceData kdata(*ppRecipe, *ppObject, 0);
        pMenu->ModChoiceArray.Add(kdata);
        added = true;
    }
    return added ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_CookingMenu_lambda_1a3c5b5d_operator_call

// @f4 0x140b121b0  game/interface/menus/CookingMenu.cpp:318
namespace ns_CookingMenu_lambda_df302c8a_operator_call {
// src: symbol map
class BSString;
// src: RTTI
struct Value;

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objectInterface, Value* value, uint64_t data);
void Scaleform_GFx_Value_ObjectInterface_SetMember(void* objectInterface, uint64_t data, const char* name, const Value* value, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_PushBack(void* objectInterface, uint64_t data, const Value* value);

// A Scaleform value: its object interface, type tag and payload.
struct Value
{
    void* objectInterface;           // 0x00
    uint32_t type;                   // 0x08
    union
    {
        uint64_t raw;
        bool boolean;
        const char* string;
    };                               // 0x10
    uint64_t unk18;

    Value() : objectInterface(0), type(0) {}
    explicit Value(bool value) : objectInterface(0), type(2) { boolean = value; }
    explicit Value(const char* value) : objectInterface(0), type(6) { string = value; }
    ~Value()
    {
        if (IsManaged())
        {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, raw);
            objectInterface = 0;
        }
        type = 0;
    }

    bool IsManaged() const { return (static_cast<uint8_t>(type >> 6) & 1) != 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0xa; }

    void SetBoolean(bool value)
    {
        if (IsManaged())
        {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, raw);
            objectInterface = 0;
        }
        type = 2;
        boolean = value;
    }

    void SetMember(const char* name, const Value& value)
    {
        Scaleform_GFx_Value_ObjectInterface_SetMember(objectInterface, raw, name, &value, IsDisplayObject());
    }

    void PushBack(const Value& value)
    {
        Scaleform_GFx_Value_ObjectInterface_PushBack(objectInterface, raw, &value);
    }
};


extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void MemoryManager_Deallocate(uint64_t* manager, OwnedObject* block, int aligned);

class StringBuffer
{
public:
    StringBuffer() : text(0), lengths(0) {}
    ~StringBuffer()
    {
        char* block = text;
        if (block)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(block), 0);
            text = 0;
        }
    }
    const char* c_str() const { return text ? text : ""; }

    char* text;                      // 0x00
    uint32_t lengths;                // 0x08
};

// src: RTTI TESBoundObject
class TESBoundObject
{
public:
    virtual ~TESBoundObject();
};

// src: RTTI TESDescription
class TESDescription
{
public:
    void Get(BSString* text, TESForm* owner);
};



struct ModChoiceData
{
    TESBoundObject* form;            // 0x00
    BGSConstructibleObject* instance;// 0x08
    void* requirement;               // 0x10
};

struct ExamineMenu
{
    uint8_t unk00[0x40];
    void* pUIMovie;                      // 0x40
    uint8_t unk48[0x250 - 0x48];
    uint8_t requirementContext[0x2e8 - 0x250]; // 0x250
    uint32_t uiModChoiceIndex;          // 0x2e8
};

struct AddPerkEntry
{
    ExamineMenu* menu;        // 0x00
    Value* list;       // 0x08
    TESBoundObject** selected;       // 0x10
    uint32_t* index;                 // 0x18
};

extern void* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

void Scaleform_GFx_Movie_CreateObject(void* view, Value* value, void* first, void* second, uint32_t count);
void Scaleform_GFx_Movie_CreateArray(void* view, Value* value);
const char* TESFullName_GetFullName_TESForm(TESBoundObject* form);
void UIUtils_CreateManagedString(void* view, Value* value, const char* text);
bool BGSConstructibleObject_ListHasRequiredItems(void* requirement, void* context, void* first, void* second);
bool TESCondition_IsTrue_TESObjectREFR(TESCondition* conditions, void* subject, void* target);
bool FavoritesManager_IsModFavorite(void* manager, BGSConstructibleObject* instance);
void ExamineMenu_FillPerkArrayForRecipe(ExamineMenu* menu, ModChoiceData* entry, Value* value);

static inline bool ConditionsPass(BGSConstructibleObject* instance)
{
    return !instance->Conditions.pHead || TESCondition_IsTrue_TESObjectREFR(&instance->Conditions, pPlayer_2, pPlayer_2);
}

// Builds one perk's display object and appends it to the menu's list.
int CookingMenu_lambda_df302c8a_operator_call(AddPerkEntry* context, ModChoiceData* arObj)
{
    Value tmpObj;
    Scaleform_GFx_Movie_CreateObject(context->menu->pUIMovie, &tmpObj, 0, 0, 0);

    Value str;
    void* view = context->menu->pUIMovie;
    UIUtils_CreateManagedString(view, &str, TESFullName_GetFullName_TESForm(arObj->form));
    tmpObj.SetMember("text", str);
    tmpObj.SetMember("noScroll", Value(true));

    TESDescription* source = dynamic_cast<TESDescription*>(arObj->form);
    StringBuffer cdescription;
    if (source)
        source->Get((BSString*)&cdescription, 0);
    tmpObj.SetMember("description", Value(cdescription.c_str()));

    const bool hasRequired = BGSConstructibleObject_ListHasRequiredItems(arObj->requirement, context->menu->requirementContext, 0, 0)
        && ConditionsPass(arObj->instance);
    tmpObj.SetMember("hasRequired", Value(hasRequired));

    Value tmpVal;
    tmpVal.SetBoolean(FavoritesManager_IsModFavorite(BSTSingletonSDMBase_pinstanceS_FavoritesManager, arObj->instance));
    tmpObj.SetMember("modTaggedForSearch", tmpVal);

    Value tmpArray;
    Scaleform_GFx_Movie_CreateArray(context->menu->pUIMovie, &tmpArray);
    ExamineMenu_FillPerkArrayForRecipe(context->menu, arObj, &tmpArray);
    tmpObj.SetMember("perkData", tmpArray);

    context->list->PushBack(tmpObj);
    if (arObj->form == *context->selected)
        context->menu->uiModChoiceIndex = *context->index;
    ++*context->index;
    return BSContainer::Continue;
}
}   // namespace ns_CookingMenu_lambda_df302c8a_operator_call

// @f4 0x140b125d0  game/interface/menus/CookingMenu.cpp:375
namespace ns_CookingMenu_lambda_a56343be_operator_call {
// src: PC_PDB_2019 0x140b125d0 (<lambda_a56343be926347fb7db98628a45fd6f6>::operator(), Game/Interface/Menus/CookingMenu.cpp)
// Builds a Scaleform object {text, slotName, enabled} for one keyword entry and appends it to the captured array.


namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 (Scaleform::GFx::Value, reduced)
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_String = 6,
        VT_DisplayObject = 0x0a,
        VTC_TypeMask = 0x8f
    };

    // src: PC_PDB_2019 (Scaleform::GFx::Value::ObjectInterface)
    class ObjectInterface
    {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool PushBack(void* pdata, const Value& value);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }
    bool SetMember(const char* name, const Value& val) { return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject()); }
    bool PushBack(const Value& val) { return pObjectInterface->PushBack(mValue.pData, val); }

    ObjectInterface* pObjectInterface;   // 00
    unsigned Type;                       // 08
    union
    {
        bool BValue;
        const char* pString;
        void* pData;
    } mValue;                            // 10
    unsigned __int64 DataAux;            // 18
};

// src: PC_PDB_2019 (Scaleform::GFx::Movie, the call used here)
class Movie
{
public:
    // Movie::CreateObject
    void Scaleform_GFx_Movie_CreateObject(Value* pvalue, const char* className = 0, const Value* pargs = 0, unsigned nargs = 0);
};

}   // namespace GFx
}   // namespace Scaleform

// src: PC_PDB_2019 (CookingMenu, the member used here)
class CookingMenu {
public:
    char unk00[0x40];
    Scaleform::GFx::Movie* uiMovie;   // 40
};

// src: PC_PDB_2019 (the member-name strings "text", "slotName" and "enabled" in .rdata)
extern const char str_text[];
extern const char str_slotName[];
extern const char str_enabled[];

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// The element visited: a keyword after its key.
struct CookingKeywordEntry {
    unsigned int uiKey;      // 00
    BGSKeyword* pKeyword;    // 08
};

// The lambda's captures: the menu and the array (by reference).
struct AddKeywordLambda
{
    BSContainer::ForEachResult CookingMenu_lambda_a56343be_operator_call(const CookingKeywordEntry& arEntry) const;

    CookingMenu* pMenu;                // 00
    Scaleform::GFx::Value* pArray;     // 08
};

BSContainer::ForEachResult AddKeywordLambda::CookingMenu_lambda_a56343be_operator_call(const CookingKeywordEntry& arTuple) const
{
    BGSKeyword* pKeyword = arTuple.pKeyword;
    Scaleform::GFx::Value tmpObj;
    pMenu->uiMovie->Scaleform_GFx_Movie_CreateObject(&tmpObj);
    tmpObj.SetMember(str_text, Scaleform::GFx::Value(pKeyword->GetDisplayName()));
    tmpObj.SetMember(str_slotName, Scaleform::GFx::Value(pKeyword->GetDisplayName()));
    tmpObj.SetMember(str_enabled, Scaleform::GFx::Value(true));
    pArray->PushBack(tmpObj);
    return BSContainer::kContinue;
}
}   // namespace ns_CookingMenu_lambda_a56343be_operator_call

// @f4 0x140b13630  shared/tesforms/character/BGSKeyword.h:463
namespace ns_BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_1a3c5b5d {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESBoundObject;
class ButtonHintBar;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

namespace Scaleform {
namespace GFx {
class Movie;

// A value passed between the game and a Flash movie.  src: PC_PDB_2019 Scaleform::GFx::Value (layout)
class Value {
public:
    class ObjectInterface;

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    void* mValue;
    uint64_t DataAux;
};
}
}

// A keyword form.  src: PC_PDB_2019 BGSKeyword
class BGSKeyword {
public:
    enum KeywordType {
        KT_NONE = 0
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, uint16_t ausIndex);
};

// A BSTArray on the heap allocator whose items this function never reaches.
struct Unknown_HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};





// An optional HUD mode.  src: PC_PDB_2019 BSTOptional<HUDModeType> (layout)
struct Unknown_HUDMode {
    const char* Value;
    bool bHasValue;
};

// The base of the game's own menus.  src: PC_PDB_2019 GameMenuBase (layout)
class GameMenuBase : public IMenu {
public:
    Unknown_HeapArray ShaderFXObjectsA;
    std::unique_ptr<BSGFxShaderFXTarget> pFilterHolder;
    std::unique_ptr<ButtonHintBar> pButtonHintBar_mc;
    Unknown_HeapArray CachedColorFXInfosA;
    Unknown_HeapArray CachedBackgroundFXInfosA;
    BSReadWriteLock CachedQuadsLock;
    Unknown_HUDMode MenuHUDMode;
};





// A set of strings in a scatter table.  src: PC_PDB_2019 BSTSet<BSFixedString> (layout)
struct Unknown_StringSet {
    uint64_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiAllocSize;
    void* pEntries;
};

// Shows the 3D model of the selected item of a menu.  src: PC_PDB_2019 Inventory3DManager (layout)
class Inventory3DManager : public BSInputEventUser {
public:
    uint8_t bUseBoundForScale : 1;
    uint8_t bStartedZoomThisFrame : 1;
    uint8_t bUseStoredModelPosition : 1;
    uint8_t bRotating : 1;
    uint8_t bModelPositionInScreenCoords : 1;
    uint8_t bCenterOnBoundCenter : 1;
    NiPoint3 ModelPosition;
    float ModelScale;
    __declspec(align(16)) Unknown_HeapArray LoadedModelsA;
    NiPoint3 InitialPosition;
    NiPoint3 StoredPostion;
    NiMatrix3 InitialRotation;
    __declspec(align(16)) NiQuaternion StoredRotation;
    NiPoint2 PreviousInput;
    void* spLoadTask;
    TESObjectREFR* pTempRef;
    ExtraDataList* spOriginalExtra;
    const char* str3DRendererName;
    BGSInventoryItem QueuedDisplayItem;
    uint32_t uiItemExtraIndex;
    TESForm* pItemBase;
    uint8_t DisableInputUserCount;
    Unknown_StringSet DisableRendererUsers;
    float fStoredXRotation;
    float fZoomDirection;
    float fZoomProgress;
    float MinZoomModifier;
    float MaxZoomModifier;
    uint32_t uiHightlightedPart;
    bool bQueueShowItem;
    bool bMouseRotation;
    bool bPrevUsesCursorFlag;
    bool bPrevUpdateUsesCursorFlag;
    bool AddedLightsToScene;
};

// The event source of an inventory list.  src: PC_PDB_2019 BSTEventSource<BGSInventoryListEvent::Event> (layout)
struct Unknown_EventSource {
    BSSpinLock mLock;
    Unknown_HeapArray pSinksA;
    Unknown_HeapArray pPendingRegistersA;
    Unknown_HeapArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// A list of inventory items.  src: PC_PDB_2019 BGSInventoryList (layout)
class BGSInventoryList : public Unknown_EventSource {
public:
    Unknown_HeapArray DataA;
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;
};

// The base of the workbench menus.  src: PC_PDB_2019 WorkbenchMenuBase (layout)
class WorkbenchMenuBase : public GameMenuBase {
public:
    // One mod or object the menu offers.  src: PC_PDB_2019 WorkbenchMenuBase::ModChoiceData
    struct ModChoiceData {
        ModChoiceData(BGSConstructibleObject* apRecipe, TESBoundObject* apObj, uint8_t aucIndex);
        ModChoiceData(const ModChoiceData& aCopy);
        ~ModChoiceData();

        union {
            BGSMod::Attachment::Mod* pMod;
            TESBoundObject* pObj;
        };
        const BGSConstructibleObject* pRecipe;
        void* pRequiredItems;
        Unknown_HeapArray RequiredPerksA;
        uint8_t cRank;
        uint8_t Index;
    };

    // A BSTArray<ModChoiceData> on the heap allocator.
    struct ModChoiceDataArray {
        void Add(const ModChoiceData& item)
        {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &allocator;
            uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(ModChoiceData));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != 0xffffffff) {
                ModChoiceData* slot = static_cast<ModChoiceData*>(allocator.data) + index;
                if (slot) {
                    new (slot) ModChoiceData(item);
                }
            }
        }

        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    };

    TESObjectREFR* spSharedContainerRef;
    TESObjectREFR* spWorkbenchContainerRef;
    Unknown_HeapArray SharedContainersA;
    Inventory3DManager _3DModelManager;
    BGSInventoryList OptimizedAutoBuildInv;
    ModChoiceDataArray ModChoiceArray;
};

static_assert(sizeof(IMenu) == 112, "IMenu");
static_assert(sizeof(GameMenuBase) == 224, "GameMenuBase");
static_assert(sizeof(Inventory3DManager) == 320, "Inventory3DManager");
static_assert(sizeof(BGSInventoryList) == 128, "BGSInventoryList");
static_assert(sizeof(WorkbenchMenuBase::ModChoiceData) == 56, "ModChoiceData");
static_assert(offsetof(WorkbenchMenuBase, ModChoiceArray) == 720, "ModChoiceArray");

namespace BSContainer {
// What a ForEach callback asks for next.  src: PC_PDB_2019 BSContainer::ForEachResult
enum ForEachResult {
    kStop,
    kContinue
};
}

// The cooking menu's lambda: adds a mod choice for the recipe when the keyword is the one it looks for.
struct Unknown_Lambda {
    BSContainer::ForEachResult operator()(BGSKeyword* apKeyword) const
    {
        if (apKeyword == *ppKeyword) {
            WorkbenchMenuBase::ModChoiceData data(*ppRecipe, *ppObject, 0);
            pMenu->ModChoiceArray.Add(data);
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }

    BGSKeyword** ppKeyword;
    BGSConstructibleObject** ppRecipe;
    TESBoundObject** ppObject;
    WorkbenchMenuBase* pMenu;
};

// One keyword of a typed keyword array.  src: PC_PDB_2019 BGSTypedKeywordValue<9>
struct Unknown_Value {
    uint16_t KeywordIndex;
};

// A BGSTypedKeywordValueArray<9>.  src: PC_PDB_2019 (layout)
class Unknown {
public:
    // ForEachKeyword with the cooking menu's lambda.  src: PC_PDB_2019 0x140b13630
    void BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_1a3c5b5d(const Unknown_Lambda& aFunc) const;

    Unknown_Value* pArray;
    uint32_t uiSize;
};

void Unknown::BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_1a3c5b5d(const Unknown_Lambda& aFunc) const
{
    for (uint32_t i = 0; i < uiSize; ++i) {
        if (aFunc(BGSKeyword::GetTypedKeywordByIndex(static_cast<BGSKeyword::KeywordType>(9), pArray[i].KeywordIndex)) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_1a3c5b5d

// @f4 0x140b14380  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_CookingMenu_g_pCookingMenuNameA_CreateMenu {
extern __declspec(thread) uint32_t etMemContextS;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }
    uint32_t saved;
};

class MemoryHeap
{
public:
    virtual void v0(); virtual void CreateArena(); virtual void DestroyArena(); virtual void ArenaIsEmpty(); virtual void CreateHeap();
    virtual void SetLimitHandler(); virtual void SetLimit(); virtual void AddRef(); virtual void Release(); virtual void v9();
    virtual void* Allocate(size_t size, uint32_t alignment) throw();
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;



class GameMenuBase_ExamineMenu_ctor_WorkbenchMenuBase : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    GameMenuBase_ExamineMenu_ctor_WorkbenchMenuBase(uint32_t flag) throw();
    uint8_t pad[0x810 - 0x20];
};

class BSTArrayHeapAllocator_ctor_
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
    void* data;
    uint32_t capacity;
};

class BSTArrayBase_ctor_
{
public:
    BSTArrayBase_ctor_() throw();
    uint32_t size;
};

template <class T>
class Array : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
};

class CookingMenu : public GameMenuBase_ExamineMenu_ctor_WorkbenchMenuBase
{
public:
    CookingMenu() throw() : GameMenuBase_ExamineMenu_ctor_WorkbenchMenuBase(1) { flags[0] = 0; flags[1] = 0; }
    static void* operator new(size_t size) throw() { return Scaleform_Memory_pGlobalHeap->Allocate(size, 0); }
    virtual void Dummy2();

    Array<void*> items;   // 0x810
    uint8_t flags[2];               // 0x828
};

CookingMenu* TMenuFactory_CookingMenu_g_pCookingMenuNameA_CreateMenu()
{
    ScopedMemoryContext scope(0x42);
    return new CookingMenu();
}
}   // namespace ns_TMenuFactory_CookingMenu_g_pCookingMenuNameA_CreateMenu
