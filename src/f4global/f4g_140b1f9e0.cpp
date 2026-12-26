#define NIPOINT3_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESForm.h"
#include <new>
#include <memory>

// src: PC_PDB_2019 0x140b1f9e0 (function name, parameter and the locals gfxMenuBase and itemLoc)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t uiSize)
{
    return MemoryManager::Instance().Allocate(uiSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                void ObjectAddRef(Value* apValue, void* apData);
                void ObjectRelease(Value* apValue, void* apData);
                bool GetMember(void* apData, const char* apName, Value* apValue, bool abDisplayObject) const;
                bool SetMember(void* apData, const char* apName, const Value& arValue, bool abDisplayObject);
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiArgCount,
                            bool abDisplayObject);
                unsigned int GetArraySize(void* apData) const;
                bool GetElement(void* apData, unsigned int auiIndex, Value* apValue) const;
                bool GotoAndPlay(void* apData, const char* apFrame, bool abStop);
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_Boolean = 0x02,
                VT_Int = 0x03,
                VT_Array = 0x09,
                VT_DisplayObject = 0x0a
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(bool abValue) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = abValue; }

            Value(const Value& arSource) : pObjectInterface(0), Type(arSource.Type)
            {
                mValue = arSource.mValue;
                DataAux = arSource.DataAux;
                if (arSource.IsManagedValue()) AcquireManagedValue(arSource);
            }

            ~Value()
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = VT_Undefined;
            }

            const Value& operator=(const Value& arSource);

            __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            __forceinline bool IsArray() const { return GetType() == VT_Array; }
            __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            __forceinline bool GetBool() const { return mValue.BValue; }

            __forceinline void SetInt(long aiValue)
            {
                ChangeType(VT_Int);
                mValue.IValue = aiValue;
            }

            __forceinline bool GetMember(const char* apName, Value* apValue) const
            {
                return pObjectInterface->GetMember(mValue.pData, apName, apValue, IsDisplayObject());
            }

            __forceinline bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

            __forceinline bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgCount)
            {
                return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgCount, IsDisplayObject());
            }

            __forceinline bool Invoke(const char* apName, Value* apResult = 0)
            {
                return Invoke(apName, apResult, 0, 0);
            }

            __forceinline unsigned int GetArraySize() const
            {
                return pObjectInterface->GetArraySize(mValue.pData);
            }

            __forceinline bool GetElement(unsigned int auiIndex, Value* apValue) const
            {
                return pObjectInterface->GetElement(mValue.pData, auiIndex, apValue);
            }

            __forceinline bool GotoAndPlay(const char* apFrame)
            {
                return pObjectInterface->GotoAndPlay(mValue.pData, apFrame, false);
            }

            __forceinline bool GotoAndStop(const char* apFrame)
            {
                return pObjectInterface->GotoAndPlay(mValue.pData, apFrame, true);
            }

        protected:
            ObjectInterface* pObjectInterface;

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            ValueType Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;

            __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            __forceinline void ChangeType(ValueType aeType)
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = aeType;
            }

            void AcquireManagedValue(const Value& arSource)
            {
                pObjectInterface = arSource.pObjectInterface;
                pObjectInterface->ObjectAddRef(this, mValue.pData);
            }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };

        class Movie;

        // src: PDB 1.10.155 (class FunctionHandler and its Params: the arguments of a call from the script)
        class FunctionHandler
        {
        public:
            struct Params
            {
                Value* pRetVal;
                Movie* pMovie;
                Value* pThis;
                Value* pArgsWithThisRef;
                Value* pArgs;
                unsigned int ArgCount;
                void* pUserData;
            };
        };
    }
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (enumeration HUDColorTypes, the enumerators up to the one the code passes)
enum HUDColorTypes
{
    NO_COLOR_MULTIPLIER = 0,
    MENU_NO_COLOR_BACKGROUND = 1,
    GAMEPLAY_HUD_COLOR = 2
};

// src: PDB 1.10.155 (class BSTArrayConstIterator: the member, the constructor, operator!=)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArrayIterator: the base, the constructor, operator* and operator++)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: begin, end, AddUninitialized and Add)
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer()) + size); }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), QAllocSize(), sizeof(T));
    }

    unsigned int Add(T&& amValue)
    {
        const unsigned int uiNewIndex = AddUninitialized();
        new (static_cast<T*>(QBuffer()) + uiNewIndex) T(amValue);
        return uiNewIndex;
    }
};

// src: PDB 1.10.155 (members, the copy constructor)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the copy constructor)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

// src: PDB 1.10.155 (member, the conversion)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESObjectREFR;
class BGSKeyword;

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x14204c330
namespace InterfaceStrings
{
    const BSFixedString& QSoundMenuCancel();
}

// src: PC_PDB_2019 0x141b42a90 (class BSFixedStringCS and QLength); src: PDB 1.10.155 (its member)
class BSFixedStringCS
{
public:
    unsigned int QLength() const;

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (base, size)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (the form components before the keyword form in TESObjectMISC: bases and sizes)
class TESFullName : public BaseFormComponent { public: uint8_t unknown008[0x8]; };
// src: PDB 1.10.155 (class, base, size)
class BGSModelMaterialSwap : public BaseFormComponent { public: uint8_t unknown008[0x38]; };
// src: PDB 1.10.155 (class, base, size)
class TESIcon : public BaseFormComponent { public: uint8_t unknown008[0x8]; };
// src: PDB 1.10.155 (class, base, size)
class TESValueForm : public BaseFormComponent { public: uint8_t unknown008[0x8]; };
// src: PDB 1.10.155 (class, base, size)
class TESWeightForm : public BaseFormComponent { public: uint8_t unknown008[0x8]; };
// src: PDB 1.10.155 (class, base, size)
class BGSDestructibleObjectForm : public BaseFormComponent { public: uint8_t unknown008[0x8]; };
// src: PDB 1.10.155 (class, base, size)
class BGSMessageIcon : public BaseFormComponent { public: uint8_t unknown008[0x10]; };
// src: PDB 1.10.155 (class, base, size)
class BGSPickupPutdownSounds : public BaseFormComponent { public: uint8_t unknown008[0x10]; };
// src: PDB 1.10.155 (class, base, size)
class TESDescription : public BaseFormComponent { public: uint8_t unknown008[0x30]; };

class TBO_InstanceData;

// src: PDB 1.10.155 (virtual slots 0 and 1)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

// src: PDB 1.10.155 (bases, members, the override of HasKeyword)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
};

class BGSMessage;

// src: PC_PDB_2019 0x140049c00 (GetFeaturedItemMessage); src: PDB 1.10.155 (base, size)
class BGSFeaturedItemMessage : public BaseFormComponent
{
public:
    static BGSMessage* GetFeaturedItemMessage(TESForm* apForm);

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (bases, members up to the keyword form)
class TESObjectMISC : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap, public TESIcon,
                      public TESValueForm, public TESWeightForm, public BGSDestructibleObjectForm, public BGSMessageIcon,
                      public BGSPickupPutdownSounds, public BGSKeywordForm, public BGSFeaturedItemMessage
{
public:
    uint8_t unknown158[0x10];
};

// src: PDB 1.10.155 (bases, member)
class BGSMessage : public TESForm, public TESFullName, public TESDescription
{
public:
    BSFixedStringCS SWFFile;  // 68
    uint8_t unknown070[0x10];
};

// src: PDB 1.10.155 (base)
class BGSKeyword : public TESForm
{
};

// src: PDB 1.10.155 (base, members, QForm)
class BGSDefaultObject : public TESForm
{
public:
    TESForm* QForm() const { return pForm; }

    TESForm* pForm;
    unsigned char eType;
    BSFixedString cFormEditorID;
};

// UltraLegendaryObject_DO (src: PDB 1.10.155), a default object the shared map does not name
extern BGSDefaultObject DAT_1459dc810;

// src: PDB 1.10.155 (member)
class BGSInventoryItem
{
public:
    TESBoundObject* pObject;
    uint8_t unknown008[0x8];
};

// src: PC_PDB_2019 (the shared map's names for the three settings)
extern SettingT<INISettingCollection> fInspect3DScreenPositionX;
extern SettingT<INISettingCollection> fInspect3DScreenPositionY;
extern SettingT<INISettingCollection> fInspectItemScreenScale;

namespace UIUtils
{
    // src: PC_PDB_2019 0x1412be320
    void PlayMenuSound(const char* apSoundName);
}

// src: PDB 1.10.155 (base, size, the virtual destructor)
class BSGFxDisplayObject
{
public:
    virtual ~BSGFxDisplayObject();

    uint8_t unknown008[0x48];
};

// src: PC_PDB_2019 0x1420f1d90 (CreateAndSetFiltersToHUD); src: PDB 1.10.155 (base, size, the virtual destructor)
class BSGFxShaderFXTarget : public BSGFxDisplayObject
{
public:
    virtual ~BSGFxShaderFXTarget();

    void CreateAndSetFiltersToHUD(HUDColorTypes aeColorType, float afBrightness);

    uint8_t unknown050[0x60];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    uint8_t unknown008[0x8];
};

// src: PC_PDB_2019 0x14128b630 (SetModelScreenPosition); src: PDB 1.10.155 (base, size)
class Inventory3DManager : public BSInputEventUser
{
public:
    void SetModelScreenPosition(const NiPoint3& arPosition, bool abImmediate);

    uint8_t unknown010[0x130];
};

// src: PC_PDB_2019 0x140aecaf0 (GetFilterFlag); src: PDB 1.10.155 (size)
class InventoryUserUIInterfaceEntry
{
public:
    int GetFilterFlag() const;

    uint8_t unknown000[0x20];
};

// src: PC_PDB_2019 0x140aed200, 0x140aed280 (SetInventoryRef, UpdateInventory_Full); src: PDB 1.10.155 (members, ForEachEntry)
class InventoryUserUIInterface
{
public:
    void SetInventoryRef(BSPointerHandle<TESObjectREFR> ahInventoryRef);
    void UpdateInventory_Full();

    template <class TFunc>
    void ForEachEntry(const TFunc& arForEachFunc)
    {
        for (BSTArrayIterator<InventoryUserUIInterfaceEntry> iter = StackedEntriesA.begin(), iterEnd = StackedEntriesA.end();
             iter != iterEnd && !bEntriesInvalid; ++iter)
        {
            if (arForEachFunc(*iter) == BSContainer::Stop)
                break;
        }
    }

    uint8_t unknown000[0x58];
    BSPointerHandle<TESObjectREFR> hInventoryRef;  // 58
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;  // 60
    bool bEntriesInvalid;  // 78
};

class ButtonEvent;
class UIMessage;
template <class T> class NiRect;
enum MENU_RENDER_CONTEXT
{
};
enum UI_MESSAGE_RESULTS
{
};

// src: PDB 1.10.155 (virtual slots 0 to 2; the size, 0x10)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& aParams);
    virtual void MapCodeObjectFunctions();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (bases, member, virtual slots 3 to 18)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT eContext, const BSFixedString& aText) const;
    virtual void SetIsTopButtonBar(bool abIsTop);
    virtual void OnMenuStackChanged(const BSFixedString& aTopMenuName, bool abPassesTopMenuTest);
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool abPauseMenuShowing) const;
    virtual bool CanHandleWhenDisabled(const ButtonEvent* apEvent);
    virtual bool OnButtonEventRelease(const BSFixedString& aEventName);
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString& aRendererName);
    virtual void SetViewportRect(const NiRect<float>& aViewportRect);

    Scaleform::GFx::Value MenuObj;  // 20
    uint8_t unknown040[0x30];
};

struct UIShaderFXInfo;
// src: PDB 1.10.155 (struct template, its nested allocator class)
template <unsigned int Alignment> struct BSTAlignedHeapArrayAllocator
{
    class Allocator;
};

// src: PC_PDB_2019 0x140b326d0 (SetUpButtonBar); src: PDB 1.10.155 (base, members, virtual slot 19; the size, 0xE0)
class GameMenuBase : public IMenu
{
private:
    virtual void AppendShaderFXInfos(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>& aColorFXInfos,
                                     BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>& aBackgroundFXInfos) const;

protected:
    void SetUpButtonBar(BSGFxShaderFXTarget& arParent, const char* apInstanceName, HUDColorTypes aeColorType);

public:
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjectsA;  // 70
    std::unique_ptr<BSGFxShaderFXTarget> pFilterHolder;  // 88
    uint8_t unknown090[0x50];
};

// src: PC_PDB_2019 0x140bebe50 (GetInventoryFilterFlag); src: PDB 1.10.155 (base, members, virtual slots 20 to 27)
class WorkbenchMenuBase : public GameMenuBase
{
public:
    struct ModChoiceData;

protected:
    virtual void OnHideMenu();
    virtual void UpdateMenu();
    virtual void BuildCanceled();

public:
    virtual void BuildConfirmed(bool abIsBuildingNewItem) = 0;

protected:
    virtual bool GetWorkbenchHasInventory() const;
    virtual const ModChoiceData* QCurrentModChoiceData() const;
    virtual void ShowBuildFailureMessage();
    virtual bool TryCreate() = 0;

    int GetInventoryFilterFlag() const;

public:
    uint8_t unknown0E0[0x30];
    Inventory3DManager _3DModelManager;  // 110
    uint8_t unknown250[0x80];
    BSTArray<ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;  // 2D0
    uint8_t unknown2E8[0x10];
    NiPointer<TESObjectREFR> spWorkbenchRef;  // 2F8
    uint8_t unknown300[0x40];
};

enum EQUIP_TYPE
{
};
class TESBoundObject;
class BGSObjectInstanceExtra;
class ExtraDataList;
class NiAVObject;

// src: PC_PDB_2019 0x140b1f9e0 and the callees' addresses; src: PDB 1.10.155 (base, members, enumeration, nested class,
// virtual slots 28 to 59)
class ExamineMenu : public WorkbenchMenuBase
{
public:
    enum INSPECT_MODE_STATE
    {
        IMS_MOD_SLOT_SELECT = 0,
        IMS_SELECT_NEW_MOD = 1,
        IMS_INV_COMPONENT_SELECT = 2,
        IMS_ITEM_SELECT = 3,
        IMS_CONFIRM = 4
    };

    // src: PC_PDB_2019 0x140b21c70, 0x140b22470; src: PDB 1.10.155 (base, size)
    class FXExamineMenu : public BSGFxShaderFXTarget
    {
    public:
        FXExamineMenu(const Scaleform::GFx::Value& arMenuBase);

        void ShowFeaturedItemVaultBoy(const BSFixedStringCS& arSWFFile);

        uint8_t unknown0B0[0x880];
    };

    virtual EQUIP_TYPE GetInventoryEntryEquipState(const InventoryUserUIInterfaceEntry& arEntry) const;

protected:
    virtual void ShowCurrent3D();
    virtual TESBoundObject* GetCurrentObj();
    virtual void FindWeaponMods(TESBoundObject* apObject, Scaleform::GFx::Value& arList);
    virtual void BuildPossibleModList(TESBoundObject* apObject);
    virtual void SwitchMod(int aiIndex, Scaleform::GFx::Value& arList);
    virtual void NextItemPart();
    virtual void PreviousItemPart();
    virtual void AttachModToPreview(bool abForce);
    virtual BGSObjectInstanceExtra* GetInitialObjectInstanceExtra();
    virtual BGSObjectInstanceExtra* GetObjectInstanceExtra();
    virtual const ExtraDataList* GetItemExtraDataList();
    virtual void HighlightWeaponPart();
    virtual void ResetHighlight();
    virtual void CreateModdedInventoryItem();
    virtual void RevertToInventoryItem();
    virtual const char* GetCurrentName();
    virtual void RenameCurrent(const char* apName);
    virtual void UpdateItemCard(bool abCompare);
    virtual void UpdateItemList(int aiIndexToSelect);
    virtual const char* GetBuildConfirmButtonLabel() const;
    virtual void GetBuildConfirmQuestion(char* apBuffer, unsigned int auiBufferSize) const;
    virtual bool GetCanRepairSelectedItem();
    virtual NiAVObject* GetCurrent3D() const;
    virtual bool GetCurrent3DLoaded() const;
    virtual bool GetIsValidInventoryItem(const BGSInventoryItem& arItem, unsigned int auiStackID) const;
    virtual const char* GetMenuName() const;
    virtual void OnSwitchBaseItem();
    virtual void PopulateInventoryItemObj(BSPointerHandle<TESObjectREFR> ahRef, const InventoryUserUIInterfaceEntry& arEntry,
                                          Scaleform::GFx::Value& arObject);
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& arParams);
    virtual void RepairSelectedItem();
    virtual void SetFilter();

    void SetInspectModeState(INSPECT_MODE_STATE aeState);
    void UpdateItemSelectList();

public:
    void UpdateRequiredPartsList();

    uint8_t unknown340[0x28];
    INSPECT_MODE_STATE eInspectModeState;  // 368
    BSPointerHandle<TESObjectREFR> InventorySource;  // 36C
    InventoryUserUIInterface InvInterface;  // 370
    uint8_t unknown3F0[0x78];
    Scaleform::GFx::Value ButtonAnimBase;  // 468
    Scaleform::GFx::Value ItemList;  // 488
    Scaleform::GFx::Value ItemNameTextField;  // 4A8
    Scaleform::GFx::Value ItemInfoList;  // 4C8
    Scaleform::GFx::Value ModChoiceList;  // 4E8
    Scaleform::GFx::Value ModSlotList;  // 508
    Scaleform::GFx::Value CurrentModsList;  // 528
    BGSInventoryItem ModdedInventoryItem;  // 548
    uint8_t unknown558[0x48];
    Scaleform::GFx::Value RequirementsList;  // 5A0
    Scaleform::GFx::Value ItemSelectList;  // 5C0
    uint8_t unknown5E0[0x8];
    bool bQueueChangeCameraPosition;  // 5E8
    bool bReturnToInspect;  // 5E9
    bool bHighlightStoredItem;  // 5EA
    bool bTextEntry;  // 5EB
    bool bVirtualKeyboardPendingEvt;  // 5EC
    bool InspectMode;  // 5ED
    bool InspectingSingleItem;  // 5EE
    bool InspectingFeaturedItem;  // 5EF
    bool ShowFeaturedItemMessage;  // 5F0
    uint8_t unknown5F1[0x21F];
};

void ExamineMenu::RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& arParams)
{
    if (!spWorkbenchRef)
    {
        MenuObj.SetMember("inspectMode", true);
        NiPoint3 itemLoc(fInspect3DScreenPositionX.uValue.f, fInspect3DScreenPositionY.uValue.f, 1.0f / fInspectItemScreenScale.uValue.f);
        _3DModelManager.SetModelScreenPosition(itemLoc, true);
    }

    Scaleform::GFx::Value gfxMenuBase(arParams.pArgs[0]);
    pFilterHolder.reset(new FXExamineMenu(gfxMenuBase));
    pFilterHolder->CreateAndSetFiltersToHUD(GAMEPLAY_HUD_COLOR, 1.0f);
    ShaderFXObjectsA.Add(pFilterHolder.get());

    SetUpButtonBar(*pFilterHolder, "ButtonHintBar_mc", GAMEPLAY_HUD_COLOR);

    ItemList = arParams.pArgs[1];
    ItemNameTextField = arParams.pArgs[2];
    ItemInfoList = arParams.pArgs[4];
    ModSlotList = arParams.pArgs[6];
    ModChoiceList = arParams.pArgs[7];
    ItemSelectList = arParams.pArgs[8];
    RequirementsList = arParams.pArgs[9];
    ButtonAnimBase = arParams.pArgs[10];
    CurrentModsList = arParams.pArgs[11];

    InvInterface.SetInventoryRef(InventorySource);
    InvInterface.UpdateInventory_Full();

    SetFilter();
    UpdateItemList(0);
    if (spWorkbenchRef)
    {
        int iSelectedIndex = -1;
        int iEntryIndex = 0;
        const int iFilterFlag = GetInventoryFilterFlag();
        InvInterface.ForEachEntry([&](const InventoryUserUIInterfaceEntry& arEntry) -> BSContainer::ForEachResult
        {
            if (arEntry.GetFilterFlag() == iFilterFlag)
                iSelectedIndex = iEntryIndex;
            ++iEntryIndex;
            return iSelectedIndex == -1 ? BSContainer::Continue : BSContainer::Stop;
        });
    }

    UpdateItemSelectList();
    UpdateRequiredPartsList();

    SetInspectModeState(IMS_MOD_SLOT_SELECT);

    if (InspectingFeaturedItem && ShowFeaturedItemMessage)
    {
        TESBoundObject* pItem = ModdedInventoryItem.pObject;
        if (pItem)
        {
            TESObjectMISC* pMiscItem = pItem->cFormType == 35 ? static_cast<TESObjectMISC*>(pItem) : 0;  // 35: the miscellaneous item form type

            UIUtils::PlayMenuSound(pMiscItem && pMiscItem->HasKeyword(static_cast<BGSKeyword*>(DAT_1459dc810.QForm()), 0) ? "UILegendaryUltraItem" : "UILegendaryItem");
            BGSMessage* pMessage = BGSFeaturedItemMessage::GetFeaturedItemMessage(pItem);
            if (pMessage && pMessage->SWFFile.QLength())
            {
                static_cast<FXExamineMenu*>(pFilterHolder.get())->ShowFeaturedItemVaultBoy(pMessage->SWFFile);
            }
        }

        MenuObj.SetMember("featuredItemMode", true);
    }
    else if (InspectingSingleItem)
    {
        MenuObj.SetMember("singleItemInspectMode", true);
    }
}

// src: PC_PDB_2019 0x140b1d110 (function name, parameter and the locals gfxselectedIndex, selectedIndex, entryList, modLists,
// val, tmp, element and bfilterEmpty)
// @f4-second-body 0x140b1d110
void ExamineMenu::SetInspectModeState(INSPECT_MODE_STATE aeState)
{
    if (aeState == IMS_MOD_SLOT_SELECT)
    {
        bReturnToInspect = true;
        ButtonAnimBase.GotoAndStop("InspectMode");
        bQueueChangeCameraPosition = true;
        UpdateItemCard(false);
    }
    else if (aeState == IMS_SELECT_NEW_MOD)
    {
        if (ModChoiceArray.size > 0)
        {
            bReturnToInspect = false;
            if (eInspectModeState != IMS_INV_COMPONENT_SELECT)
            {
                CreateModdedInventoryItem();
                MenuObj.Invoke("StartModSelect");
            }
            else
            {
                UpdateRequiredPartsList();
                Scaleform::GFx::Value gfxselectedIndex;
                gfxselectedIndex.SetInt(-1);
                RequirementsList.SetMember("selectedIndex", gfxselectedIndex);
            }
            bQueueChangeCameraPosition = true;
        }
        else
        {
            aeState = eInspectModeState;
            UIUtils::PlayMenuSound(InterfaceStrings::QSoundMenuCancel().QString());
        }

        UpdateItemCard(true);
    }
    else if (aeState == IMS_INV_COMPONENT_SELECT)
    {
        Scaleform::GFx::Value modLists;
        ButtonAnimBase.GetMember("ModLists", &modLists);
        if (modLists.IsDisplayObject())
            modLists.GotoAndPlay("StartItemSelect");
        RequirementsList.Invoke("GrabFocus");
        Scaleform::GFx::Value selectedIndex;
        selectedIndex.SetInt(0);
        RequirementsList.SetMember("selectedIndex", selectedIndex);
        UpdateItemSelectList();

        Scaleform::GFx::Value entryList;
        if (RequirementsList.GetMember("entryList", &entryList) && entryList.IsArray())
        {
            for (unsigned int uiEntry = 0; uiEntry < entryList.GetArraySize(); ++uiEntry)
            {
                Scaleform::GFx::Value element, val, tmp;
                val.SetInt(0);
                entryList.GetElement(uiEntry, &element);
                if (element.GetMember("accountedFor", &tmp))
                    element.SetMember("accountedFor", val);
            }
        }
    }
    else if (aeState == IMS_ITEM_SELECT)
    {
        Scaleform::GFx::Value bfilterEmpty;
        if (ItemSelectList.IsDisplayObject() && ItemSelectList.GetMember("filterEmpty", &bfilterEmpty) && !bfilterEmpty.GetBool())
            ItemSelectList.Invoke("GrabFocus");
        else
            UIUtils::PlayMenuSound(InterfaceStrings::QSoundMenuCancel().QString());
    }

    eInspectModeState = aeState;
}
