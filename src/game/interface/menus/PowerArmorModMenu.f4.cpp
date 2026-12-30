// Functions of game/interface/menus/PowerArmorModMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "types/ScrapHeap.h"

// @f4 0x140ba35b0  game/interface/menus/PowerArmorModMenu.cpp:210
namespace ns_PowerArmorModMenu_HighlightWeaponPart {
void BSTArrayBase_ctor(BSTArrayBase* apArray);     // BSTArrayBase::BSTArrayBase
void BSTArrayBase_dtor(BSTArrayBase* apArray);     // BSTArrayBase::~BSTArrayBase

class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pHeap;
    void* pData;
    uint32_t uiCapacity;
};

// BSScrapArray<BGSMod::Attachment::Mod*>
struct ObjectModArray {
    ObjectModArray()
    {
        allocator.pHeap = 0;
        allocator.pData = 0;
        allocator.uiCapacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~ObjectModArray()
    {
        if (allocator.pData) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Captures the array that collects the possible object mods.
struct CollectModsFunctor {
    ObjectModArray* pArray;
};

class TemplateItem {
public:
    void BGSMod_Template_Item_ForEachUniqueAttachmentInHierarchy_lambda_cf9576ac(CollectModsFunctor& arFunctor);   // ForEachUniqueAttachmentInHierarchy
};

struct TemplateItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    TemplateItem** begin() { return size == 0 ? 0 : static_cast<TemplateItem**>(data); }
    TemplateItem** end() { return size == 0 ? 0 : static_cast<TemplateItem**>(data) + size; }
};

class TemplateItems {
public:
    virtual ~TemplateItems();

    TemplateItemArray Items;    // 0x08
};

class TESBoundObject {
public:
    virtual ~TESBoundObject();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual void Unk32();
    virtual void Unk33();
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
    virtual TemplateItems* GetObjectTemplate();
};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
};

class NiNode {
public:
    void ForEachChild(CollectModsFunctor& arFunctor);   // ForEachChild
};

class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual NiNode* GetRootNode();
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual void Unk32();
    virtual void Unk33();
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
    virtual void Unk4C();
    virtual void Unk4D();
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
    virtual void Unk70();
    virtual void Unk71();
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
    virtual void Unk8B();
    virtual NiObject* GetPreviewModel();
};

class ExamineMenu {
public:
    virtual ~ExamineMenu();

protected:
    BGSInventoryItem* GetModdedInventoryItem();

public:
    uint8_t unk008[0x2f0];
    TESObjectREFR* pPreview;                // 0x2f8
    uint8_t unk300[0x258];
    bool bHighlightDirty;                   // 0x558
};

class PowerArmorModMenu : public ExamineMenu {
protected:
    virtual void HighlightWeaponPart();
};

// src: PC_PDB_2019 0x140ba35b0
void PowerArmorModMenu::HighlightWeaponPart()
{
    ObjectModArray possibleObjectModsA;
    TemplateItems* items = GetModdedInventoryItem()->pObject->GetObjectTemplate();
    for (TemplateItem* item : items->Items) {
        CollectModsFunctor functor = { &possibleObjectModsA };
        item->BGSMod_Template_Item_ForEachUniqueAttachmentInHierarchy_lambda_cf9576ac(functor);
    }
    NiObject* model = pPreview->GetPreviewModel();
    if (model) {
        NiNode* root = model->GetRootNode();
        if (root) {
            CollectModsFunctor functor = { &possibleObjectModsA };
            root->ForEachChild(functor);
        }
    }
    bHighlightDirty = true;
}
}   // namespace ns_PowerArmorModMenu_HighlightWeaponPart

// @f4 0x140ba3920  game/interface/menus/PowerArmorModMenu.cpp:321
namespace ns_PowerArmorModMenu_RegisterMenuComponents {
namespace Scaleform {
namespace GFx {
class Movie;
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        bool BValue;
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

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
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
    // src: PC_PDB_2019 (vtable entry name)
    virtual void UpdateItemList(int aiIndex);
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
    // src: PC_PDB_2019 (vtable entry name)
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& params);

public:
    uint8_t pad340[0x4d0];
};

// The power armor station menu.  src: PC_PDB_2019 (class name)
class PowerArmorModMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& params);
    void AddTemporaryItemsToPlayer();
};

// Registers the menu's parts: the examine menu's, then gives the player the station's armor pieces for the list,
// fills the item list, and lets the movie offer equip and repair but not rename.  src: PC_PDB_2019 0x140ba3920
void PowerArmorModMenu::RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& arParams)
{
    ExamineMenu::RegisterMenuComponents(arParams);
    AddTemporaryItemsToPlayer();
    UpdateItemList(0);
    Scaleform::GFx::Value allowEquip(true);
    menuObj.SetMember("allowEquip", allowEquip);
    Scaleform::GFx::Value allowRepair(true);
    menuObj.SetMember("allowRepair", allowRepair);
    Scaleform::GFx::Value allowRename(false);
    menuObj.SetMember("allowRename", allowRename);
}
}   // namespace ns_PowerArmorModMenu_RegisterMenuComponents

// @f4 0x140ba3b40  game/interface/menus/PowerArmorModMenu.cpp:348
namespace ns_PowerArmorModMenu_SetFilter {
// src: PC_PDB_2019 0x140ba3b40

namespace Scaleform { namespace GFx {

class Value
{
public:
    enum ValueTypeControl
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask   = VTC_ConvertBit | 0x0F
    };

    enum ValueType
    {
        VT_Undefined     = 0x00,
        VT_Null          = 0x01,
        VT_Boolean       = 0x02,
        VT_Int           = 0x03,
        VT_UInt          = 0x04,
        VT_Number        = 0x05,
        VT_String        = 0x06,
        VT_StringW       = 0x07,
        VT_Object        = 0x08,
        VT_Array         = 0x09,
        VT_DisplayObject = 0x0A
    };

    union ValueUnion
    {
        int          IValue;
        unsigned int UIValue;
        double       NValue;
        bool         BValue;
        void*        pData;
    };

    class ObjectInterface
    {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    Value(int v) : pObjectInterface(nullptr), Type(VT_Int) { mValue.IValue = v; }
    ~Value() { if (IsManagedValue()) ReleaseManagedValue(); }

    ValueType GetType() const      { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const   { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const    { return (Type & VTC_ManagedBit) != 0; }

    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

private:
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = nullptr;
    }

    ObjectInterface* pObjectInterface;  // 0x00
    ValueType        Type;              // 0x08
    ValueUnion       mValue;            // 0x10
    void*            DataAux;           // 0x18
};

}} // namespace Scaleform::GFx

// Base menus: only the members this function touches are named.
class BSGFxShaderFXTarget;
class ButtonHintBar;
class TESObjectREFR;
class ExtraDataList;
class TESBoundObject;
class TESForm;
class NiNode;
class WorkbenchMenuBase
{
public:
    virtual ~WorkbenchMenuBase();
    unsigned int GetInventoryFilterFlag();

protected:
    virtual void SetFilter();

public:
    void* pUnknown008;  // 0x008
    void* pUnknown010;  // 0x010
    void* pUnknown018;  // 0x018
    void* pUnknown020;  // 0x020
    void* pUnknown028;  // 0x028
    void* pUnknown030;  // 0x030
    void* pUnknown038;  // 0x038
    void* pUnknown040;  // 0x040
    void* pUnknown048;  // 0x048
    void* pUnknown050;  // 0x050
    void* pUnknown058;  // 0x058
    void* pUnknown060;  // 0x060
    void* pUnknown068;  // 0x068
    void* pUnknown070;  // 0x070
    void* pUnknown078;  // 0x078
    void* pUnknown080;  // 0x080
    BSGFxShaderFXTarget* pUnknown088;  // 0x088
    ButtonHintBar* pUnknown090;  // 0x090
    void* pUnknown098;  // 0x098
    void* pUnknown0A0;  // 0x0A0
    void* pUnknown0A8;  // 0x0A8
    void* pUnknown0B0;  // 0x0B0
    void* pUnknown0B8;  // 0x0B8
    void* pUnknown0C0;  // 0x0C0
    void* pUnknown0C8;  // 0x0C8
    void* pUnknown0D0;  // 0x0D0
    void* pUnknown0D8;  // 0x0D8
    TESObjectREFR* pUnknown0E0;  // 0x0E0
    TESObjectREFR* pUnknown0E8;  // 0x0E8
    void* pUnknown0F0;  // 0x0F0
    void* pUnknown0F8;  // 0x0F8
    void* pUnknown100;  // 0x100
    void* pUnknown108;  // 0x108
    void* pUnknown110;  // 0x110
    void* pUnknown118;  // 0x118
    void* pUnknown120;  // 0x120
    void* pUnknown128;  // 0x128
    void* pUnknown130;  // 0x130
    void* pUnknown138;  // 0x138
    void* pUnknown140;  // 0x140
    void* pUnknown148;  // 0x148
    void* pUnknown150;  // 0x150
    void* pUnknown158;  // 0x158
    void* pUnknown160;  // 0x160
    void* pUnknown168;  // 0x168
    void* pUnknown170;  // 0x170
    void* pUnknown178;  // 0x178
    void* pUnknown180;  // 0x180
    void* pUnknown188;  // 0x188
    void* pUnknown190;  // 0x190
    void* pUnknown198;  // 0x198
    void* pUnknown1A0;  // 0x1A0
    void* pUnknown1A8;  // 0x1A8
    void* pUnknown1B0;  // 0x1B0
    void* pUnknown1B8;  // 0x1B8
    TESObjectREFR* pUnknown1C0;  // 0x1C0
    ExtraDataList* pUnknown1C8;  // 0x1C8
    void* pUnknown1D0;  // 0x1D0
    TESBoundObject* pUnknown1D8;  // 0x1D8
    void* pUnknown1E0;  // 0x1E0
    void* pUnknown1E8;  // 0x1E8
    TESForm* pUnknown1F0;  // 0x1F0
    void* pUnknown1F8;  // 0x1F8
    void* pUnknown200;  // 0x200
    void* pUnknown208;  // 0x208
    void* pUnknown210;  // 0x210
    void* pUnknown218;  // 0x218
    void* pUnknown220;  // 0x220
    void* pUnknown228;  // 0x228
    void* pUnknown230;  // 0x230
    void* pUnknown238;  // 0x238
    void* pUnknown240;  // 0x240
    void* pUnknown248;  // 0x248
    void* pUnknown250;  // 0x250
    void* pUnknown258;  // 0x258
    void* pUnknown260;  // 0x260
    void* pUnknown268;  // 0x268
    void* pUnknown270;  // 0x270
    void* pUnknown278;  // 0x278
    void* pUnknown280;  // 0x280
    void* pUnknown288;  // 0x288
    void* pUnknown290;  // 0x290
    void* pUnknown298;  // 0x298
    void* pUnknown2A0;  // 0x2A0
    void* pUnknown2A8;  // 0x2A8
    void* pUnknown2B0;  // 0x2B0
    void* pUnknown2B8;  // 0x2B8
    void* pUnknown2C0;  // 0x2C0
    void* pUnknown2C8;  // 0x2C8
    void* pUnknown2D0;  // 0x2D0
    void* pUnknown2D8;  // 0x2D8
    void* pUnknown2E0;  // 0x2E0
    void* pUnknown2E8;  // 0x2E8
    void* pUnknown2F0;  // 0x2F0
    TESObjectREFR* pUnknown2F8;  // 0x2F8
    ExtraDataList* pUnknown300;  // 0x300
    NiNode* pUnknown308;  // 0x308
    void* pUnknown310;  // 0x310
    void* pUnknown318;  // 0x318
    void* pUnknown320;  // 0x320
    void* pUnknown328;  // 0x328
    void* pUnknown330;  // 0x330
    void* pUnknown338;  // 0x338
    void* pUnknown340;  // 0x340
    void* pUnknown348;  // 0x348
    void* pUnknown350;  // 0x350
    void* pUnknown358;  // 0x358
    void* pUnknown360;  // 0x360
    void* pUnknown368;  // 0x368
    void* pUnknown370;  // 0x370
    void* pUnknown378;  // 0x378
    void* pUnknown380;  // 0x380
    void* pUnknown388;  // 0x388
    void* pUnknown390;  // 0x390
    void* pUnknown398;  // 0x398
    void* pUnknown3A0;  // 0x3A0
    void* pUnknown3A8;  // 0x3A8
    void* pUnknown3B0;  // 0x3B0
    void* pUnknown3B8;  // 0x3B8
    void* pUnknown3C0;  // 0x3C0
    void* pUnknown3C8;  // 0x3C8
    void* pUnknown3D0;  // 0x3D0
    void* pUnknown3D8;  // 0x3D8
    void* pUnknown3E0;  // 0x3E0
    void* pUnknown3E8;  // 0x3E8
    void* pUnknown3F0;  // 0x3F0
    void* pUnknown3F8;  // 0x3F8
    void* pUnknown400;  // 0x400
    void* pUnknown408;  // 0x408
    void* pUnknown410;  // 0x410
    void* pUnknown418;  // 0x418
    void* pUnknown420;  // 0x420
    void* pUnknown428;  // 0x428
    void* pUnknown430;  // 0x430
    void* pUnknown438;  // 0x438
    void* pUnknown440;  // 0x440
    void* pUnknown448;  // 0x448
    void* pUnknown450;  // 0x450
    void* pUnknown458;  // 0x458
    void* pUnknown460;  // 0x460
    void* pUnknown468;  // 0x468
    void* pUnknown470;  // 0x470
    void* pUnknown478;  // 0x478
    void* pUnknown480;  // 0x480
    Scaleform::GFx::Value kUnknownValue488;  // 0x488
};

class ExamineMenu : public WorkbenchMenuBase
{
};

class PowerArmorModMenu : public ExamineMenu
{
protected:
    virtual void SetFilter();
};

void PowerArmorModMenu::SetFilter()
{
    Scaleform::GFx::Value filterer;
    kUnknownValue488.GetMember("filterer", &filterer);
    GetInventoryFilterFlag();
    filterer.SetMember("itemFilter", Scaleform::GFx::Value(4));
}
}   // namespace ns_PowerArmorModMenu_SetFilter

// @f4 0x140ba4040  game/interface/menus/PowerArmorModMenu.cpp:482
namespace ns_PowerArmorModMenu_AddTemporaryItemsToPlayer {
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
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

class TESContainer;

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESBoundObject
{
public:
    enum
    {
        FORM_TYPE_ARMO = 0x1d,
    };

    char cTESForm[0x1a];
    unsigned char eFormType;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    BGSInventoryItem(BGSInventoryItem& arItem);
    ~BGSInventoryItem();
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

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    void AddTemporaryInventoryItem(BGSInventoryItem& arItem);

    char cTESForm[0xf8];
    BGSInventoryList* pInventoryList;
};

extern TESObjectREFR* pPlayer_2;   // the player

TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* apRef);   // TESObjectREFR::HasContainer
void TESObjectREFR_RemoveTemporaryInventoryItems(TESObjectREFR* apRef);              // TESObjectREFR::RemoveTemporaryInventoryItems

// Gives the player a temporary copy of each armor piece in the inventory.
struct AddTemporaryArmorFunctor
{
    BSContainer::ForEachResult operator()(BGSInventoryItem& arItem) const
    {
        if (arItem.pObject->eFormType == TESBoundObject::FORM_TYPE_ARMO)
        {
            BGSInventoryItem kItem(arItem);
            pPlayer_2->AddTemporaryInventoryItem(kItem);
        }
        return BSContainer::Continue;
    }
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    AddTemporaryArmorFunctor& rFunctor;
};

void TESContainer_ForEachContainerObject_lambda_ba7a0f48(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// src: PC_PDB_2019 (PowerArmorModMenu, 2128 bytes: the power armor reference at 0x2f8)
class PowerArmorModMenu
{
protected:
    void AddTemporaryItemsToPlayer();

public:
    char cExamineMenu[0x2f8];
    TESObjectREFR* pPowerArmorRef;
};

// Replaces the player's temporary items with the power armor's armor pieces.
// src: PC_PDB_2019 0x140ba4040
void PowerArmorModMenu::AddTemporaryItemsToPlayer()
{
    TESObjectREFR_RemoveTemporaryInventoryItems(pPlayer_2);
    TESObjectREFR* pRef = pPowerArmorRef;
    if (pRef)
    {
        AddTemporaryArmorFunctor kAddArmor = {};
        BGSInventoryList* pList = pRef->pInventoryList;
        if (pList)
        {
            BSAutoReadLock kLock(pList->rwLock);
            for (BSTArray<BGSInventoryItem>::iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
            {
                if (kAddArmor(*it) != BSContainer::Continue)
                    break;
            }
        }
        else
        {
            TESContainer* pContainer = TESObjectREFR_HasContainer(pRef);
            if (pContainer)
            {
                ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), kAddArmor };
                TESContainer_ForEachContainerObject_lambda_ba7a0f48(pContainer, kVisitor);
            }
        }
    }
}
}   // namespace ns_PowerArmorModMenu_AddTemporaryItemsToPlayer

// @f4 0x140ba4af0  game/interface/menus/PowerArmorModMenu.cpp:229
struct NiExtraData {
    uint64_t pad0[5];
    uint32_t id;
};

struct NiAVObject2 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8();
    uint8_t pad8[0x100];
    uint8_t flags;
};

struct LookupForm {
    uint64_t dummy;
};

struct ModArray {
    uint64_t pad0;
    LookupForm** data;
    uint64_t pad10;
    uint32_t size;
};

struct LambdaCtx {
    ModArray* arr;
};

struct VatsEffectTarget {
    volatile long refCount;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int64_t BSConnectPoint_ChildOrigin_TagS;

void* NiObjectNET_GetExtraData(void*, void*);
LookupForm* BGSObjectInstanceExtra_GetModFromID(uint32_t);
extern "C" void* operator_new(int);
VatsEffectTarget* VatsEffectTarget_ctor(VatsEffectTarget*, void*);
void VatsEffectControl_AddTarget(void*);
void* VatsEffectControl_Enable(int, int);
void VatsEffectTarget_dtor(VatsEffectTarget*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

struct SmartPtr {
    VatsEffectTarget* ptr;
    SmartPtr(VatsEffectTarget* p) {
        ptr = p;
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    ~SmartPtr() {
        VatsEffectTarget* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            VatsEffectTarget_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, 0);
        }
    }
};

int PowerArmorModMenu_lambda_c0906444_operator_call(LambdaCtx* ctx, NiAVObject2* obj) {
    if (obj && obj->vf8()) {
        if ((obj->flags & 1) == 0) {
            NiExtraData* extra = (NiExtraData*)NiObjectNET_GetExtraData(obj, &BSConnectPoint_ChildOrigin_TagS);
            if (extra) {
                uint32_t id = extra->id;
                if (id != 0) {
                    LookupForm* mod = BGSObjectInstanceExtra_GetModFromID(id);
                    ModArray* arr = ctx->arr;
                    uint32_t idx = (uint32_t)-1;
                    for (uint32_t i = 0; i < arr->size; i++) {
                        if (idx != (uint32_t)-1) {
                            break;
                        }
                        if (arr->data[i] == mod) {
                            idx = i;
                        }
                    }
                    if (idx < (uint32_t)-1) {
                        void* mem = operator_new(0xa8);
                        VatsEffectTarget* target = mem ? VatsEffectTarget_ctor((VatsEffectTarget*)mem, obj) : 0;
                        SmartPtr sptarget(target);
                        VatsEffectControl_AddTarget(&sptarget);
                        VatsEffectControl_Enable(0, 0);
                    }
                }
            }
        }
    }
    return 1;
}

// @f4 0x140ba6c00  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_765d97b0 {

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
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_765d97b0(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_ba7a0f48(Manager* manager, Pair* pair);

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
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_765d97b0(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_ba7a0f48(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_765d97b0

// @f4 0x140ba6d00  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_e5813745 {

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
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e5813745(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_73d632c2(Manager* manager, Pair* pair);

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
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e5813745(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_73d632c2(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_e5813745

// @f4 0x140ba7f10  bsmenu/tmenufactory.h:49
struct Object;
struct Object2;

struct Object
{
    virtual void vf0() throw();
    virtual void vf1() throw();
    virtual void vf2() throw();
    virtual void vf3() throw();
    virtual void vf4() throw();
    virtual void vf5() throw();
    virtual void vf6() throw();
    virtual void vf7() throw();
    virtual void vf8() throw();
    virtual void vf9() throw();
    virtual Object2* vf10(size_t, uint32_t) throw();
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    uint8_t pad18[0x7f8];
    uint8_t m810;
    uint8_t pad811[0x37];
    uint8_t m848;
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern __declspec(thread) int etMemContextS;
extern char PowerArmorModMenu_vftable_SWFToCodeFunctionHandler[];
extern char PowerArmorModMenu_vftable_BSInputEventUser[];
void ExamineMenu_ctor_WorkbenchMenuBase(Object2*, int) throw();
void WorkbenchMenuBase_ModChoiceData_ctor_TESBoundObject(void*, void*, void*, uint8_t) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

Object2* TMenuFactory_PowerArmorModMenu_g_pPowerArmorModMenuNameA_CreateMenu()
{
    ContextGuard guard(0x42);
    Object2* result = Scaleform_Memory_pGlobalHeap->vf10(0x850, 0);
    if (result)
    {
        ExamineMenu_ctor_WorkbenchMenuBase(result, 2);
        result->m0 = PowerArmorModMenu_vftable_SWFToCodeFunctionHandler;
        result->m10 = PowerArmorModMenu_vftable_BSInputEventUser;
        WorkbenchMenuBase_ModChoiceData_ctor_TESBoundObject(&result->m810, 0, 0, 0);
        result->m848 = 0;
        return result;
    }
    return result;
}
