// Functions of game/script/bindings/BGSTESObjectREFRBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include <string.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "types/ScrapHeap.h"
#include "types/ExtraDataList.h"
#include "types/TESContainer.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BSAnimationGraphEvent.h"
#include "BSTArray_inst.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/BGSKeyword.h"
#include "NiPointer.h"

// @f4 0x1413fbbe0  game/script/bindings/BGSTESObjectREFRBindings.cpp:357
namespace ns_GameScript_AddNonRefItem {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class TESGlobal;
class TESBoundObject;
struct DoorOwner;

namespace BSScript {
    class IVirtualMachine;

    namespace ErrorLogger {
        // How bad a logged script error is.  src: PC_PDB_2019 BSScript::ErrorLogger::Severity
        enum Severity {
            Info = 0,
            Warning = 1,
            Error = 2,
            Fatal = 3
        };
    }
}

namespace BSContainer {
    // What a ForEach functor tells the loop.  src: PC_PDB_2019 BSContainer::ForEachResult
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray on the scrap allocator.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
    }
    explicit BSScrapArray(uint32_t count)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            T* item = Data();
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T* Data() const { return static_cast<T*>(pBuffer); }

    T* begin() const
    {
        T* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return first;
    }
    T* end() const
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = Data() + size;
        }
        return last;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (T* it = begin(), *last = end(); it != last; ++it) {
            result = functor(*it);
            if (result != BSContainer::Continue) {
                break;
            }
        }
        return result;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (Data() + index) T(item);
        }
    }
};

// The form types.  src: PC_PDB_2019 ENUM_FORM_ID
enum ENUM_FORM_ID {
    LVLI_ID = 56,
    ACHR_ID = 65,
    FLST_ID = 94
};

// The base of every form.  src: PC_PDB_2019 TESForm (layout)
class TESFileArray;
class TESForm {
public:
    virtual void Unk000();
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
    virtual bool IsBoundObject() const;

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    TESFileArray* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// Who owns an item and its condition.  src: PC_PDB_2019 ContainerItemExtra
class ContainerItemExtra {
public:
    ContainerItemExtra();
    ~ContainerItemExtra();

    TESForm* pOwnerForm;
    void* pUnion;
    float fHealthMult;
};

// A BSTTuple<BGSKeyword*, unsigned int>.  src: PC_PDB_2019 (element type)
struct Unknown_KeywordChance {
    void* first;
    uint32_t second;
};

// The level and keyword chances an instance is made for.  src: PC_PDB_2019 INSTANCE_FILTER
struct INSTANCE_FILTER {
    INSTANCE_FILTER() : uiLevelOverride(0), cTierStartLevel(0), cAltLevelsPerTier(0), bEpic(false) {}

    uint32_t uiLevelOverride;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<Unknown_KeywordChance> KeywordChanceA;
};

// An object a leveled list or a script hands out.  src: PC_PDB_2019 CALCED_OBJECT
struct CALCED_OBJECT {
    CALCED_OBJECT() : pObject(nullptr), pOverrideName(nullptr), iCount(0) {}
    CALCED_OBJECT(const CALCED_OBJECT& arOther) { *this = arOther; }

    const CALCED_OBJECT& operator=(const CALCED_OBJECT& arOther);

    TESForm* pObject;
    const char* pOverrideName;
    int iCount;
    ContainerItemExtra ItemExtra;
    INSTANCE_FILTER InstanceFilter;
};

// The leveled list types.  src: PC_PDB_2019 LeveledListAllBelowForce
enum LeveledListAllBelowForce {
    LLABF_NONE = 0
};

// A leveled list.  src: PC_PDB_2019 TESLeveledList
class TESLeveledList {
public:
    void CalculateCurrentFormList(uint16_t ausLevel, uint16_t ausCount, BSScrapArray<CALCED_OBJECT>& arOutA, LeveledListAllBelowForce aeForce, bool abCalcAllLevels, INSTANCE_FILTER* apFilter, const char* apOverrideName);
};

// A leveled item.  src: PC_PDB_2019 TESLevItem (layout)
class TESLevItem : public TESForm {
public:
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    TESLeveledList leveledList;
};

class BGSListForm;

// Adds every form of a list.  src: PC_PDB_2019 (lambda of AddNonRefItem)
struct Unknown_AddListItem {
    Unknown_AddListItem(BSScrapArray<CALCED_OBJECT>& arCalcobjA, uint32_t& aruiCount) : rCalcobjA(arCalcobjA), ruiCount(aruiCount) {}

    BSScrapArray<CALCED_OBJECT>& rCalcobjA;
    uint32_t& ruiCount;
};

// A list of forms.  src: PC_PDB_2019 BGSListForm
class BGSListForm : public TESForm {
public:
    // BGSListForm::ForEachInList.  src: PC_PDB_2019 0x14141daf0
    void ForEachInList(const Unknown_AddListItem& arFunctor);
};

// A handle.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int A, int B>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { this->iHandle = 0; }
    BSPointerHandle(const BSPointerHandle& other) { this->iHandle = other.iHandle; }
};

// A reference in the world.  src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm {
public:
    int16_t GetCalcLevel() const;
    void AddCalcedObjectsToInventory(const BSScrapArray<CALCED_OBJECT>& arCalcedObjectsA, bool abSilent, TESForm* apContainer);
    BSPointerHandle<TESObjectREFR> GetHandle();
};

// An actor.  src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
};

namespace ActorUtils {
    bool ShouldRedressForObject(const Actor& arActor, const TESBoundObject& arObject);
}

namespace SendUIMessage {
    void SendInventoryUpdateMessage(const BSPointerHandle<TESObjectREFR>& arRef, const TESBoundObject* apObject);
}

void SetDoorMode(DoorOwner* apOwner, bool abMode);

namespace GameScript {
    void LogFormError(const TESForm* apForm, const char* apError, BSScript::IVirtualMachine* apVM, uint32_t auiStackID, BSScript::ErrorLogger::Severity aeSeverity);
}

// The player.  src: f4decomp_symbols.json
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

// Asks whether the actor has to dress again for an object.  src: PC_PDB_2019 (lambda of AddNonRefItem)
struct Unknown_CheckRedress {
    explicit Unknown_CheckRedress(Actor*& arpActor) : rpActor(arpActor) {}

    BSContainer::ForEachResult operator()(const CALCED_OBJECT& arObject) const
    {
        return ActorUtils::ShouldRedressForObject(*rpActor, *reinterpret_cast<const TESBoundObject*>(arObject.pObject)) ? BSContainer::Stop : BSContainer::Continue;
    }

    Actor*& rpActor;
};

// Adds an item that is not a reference to the target's inventory.  src: PC_PDB_2019 0x1413fbbe0
void GameScript_AddNonRefItem(TESObjectREFR* apTarget, TESForm* apItem, uint32_t auiCount, bool abSilent, uint32_t auiStackID, BSScript::IVirtualMachine* apVM)
{
    int16_t level = apTarget->GetCalcLevel();
    BSScrapArray<CALCED_OBJECT> calcobjA(16);
    switch (apItem->GetFormType()) {
    case LVLI_ID:
        static_cast<TESLevItem*>(apItem)->leveledList.CalculateCurrentFormList(level, static_cast<uint16_t>(auiCount), calcobjA, LLABF_NONE, true, nullptr, nullptr);
        break;
    case FLST_ID:
        if (auiCount > 0) {
            Unknown_AddListItem addItem(calcobjA, auiCount);
            static_cast<BGSListForm*>(apItem)->ForEachInList(addItem);
        } else {
            return;
        }
        break;
    default:
        if (!apItem->IsBoundObject()) {
            GameScript::LogFormError(apItem, "cannot be added to an object's inventory", apVM, auiStackID, BSScript::ErrorLogger::Error);
            return;
        }
        if (auiCount > 0) {
            CALCED_OBJECT temp;
            temp.pObject = apItem;
            temp.iCount = auiCount;
            calcobjA.Add(temp);
        } else {
            return;
        }
        break;
    }
    apTarget->AddCalcedObjectsToInventory(calcobjA, abSilent, nullptr);
    Actor* actor = apTarget->GetFormType() == ACHR_ID ? static_cast<Actor*>(apTarget) : nullptr;
    if (actor && apTarget != TESObjectREFR_pPlayerRefr) {
        if (calcobjA.ForEach(Unknown_CheckRedress(actor)) == BSContainer::Stop) {
            SetDoorMode(reinterpret_cast<DoorOwner*>(actor), false);
        }
    }
    SendUIMessage::SendInventoryUpdateMessage(apTarget->GetHandle(), nullptr);
}
}   // namespace ns_GameScript_AddNonRefItem

// @f4 0x1413fc1e0  game/script/bindings/BGSTESObjectREFRBindings.cpp:505
namespace ns_GameScript_AddInventoryRefItem {
// Moves an item out of another reference into this container reference, or reports that this reference is not a
// container.

// src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

// src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}

    Handle handle;
};

// src: PC_PDB_2019 (class name)
class BSTSmallArrayHeapAllocatorCore
{
public:
    // src: PC_PDB_2019 0x141b11be0
    void Deallocate();

    uint32_t capacity : 31;
    uint32_t local : 1;
};

// src: PC_PDB_2019 (class name)
template <uint32_t LOCAL_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetData() { return local ? localData : heapData; }

    union {
        void* heapData;
        char localData[LOCAL_SIZE];
    };
};

void BSTArrayBase_dtor(BSTArrayBase* array);

// src: PC_PDB_2019 (class name)
template <class T, uint32_t LOCAL_COUNT>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * LOCAL_COUNT>, public BSTArrayBase
{
public:
    ~BSTSmallArray()
    {
        if (this->GetData()) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class TESBoundObject;

// src: PC_PDB_2019 (class name)
class TESForm
{
public:
    virtual ~TESForm();
};

// src: PC_PDB_2019 (class name)
enum ITEM_REMOVE_REASON
{
    kItemRemoveReason_Unk4 = 4
};

// src: PC_PDB_2019 (class name)
class TESObjectREFR : public TESForm
{
public:
    // src: PC_PDB_2019 (class name)
    struct RemoveItemData
    {
        // src: PC_PDB_2019 0x140236510
        RemoveItemData(TESBoundObject* object, int count, ITEM_REMOVE_REASON reason, uint32_t stackCount,
            TESObjectREFR* otherContainer, const NiPoint3* dropLocation, const NiPoint3* rotation);

        BSTSmallArray<ExtraDataList*, 2> extraLists;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
    };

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
    // Removes an item from this reference; Actor overrides it (0x140dadd90).  src: reasoned name
    virtual BSPointerHandle<TESObjectREFR> RemoveItem(RemoveItemData& data);

    // src: PC_PDB_2019 0x140411410
    BSPointerHandle<TESObjectREFR> GetHandle();
};

// src: PC_PDB_2019 (class name)
class PlayerCharacter
{
public:
    // src: PC_PDB_2019 (class name)
    class ScopedInventoryChangeMessageContext
    {
    public:
        // src: PC_PDB_2019 0x140ec2130
        ScopedInventoryChangeMessageContext(bool unk00, bool unk01);
        // src: PC_PDB_2019 0x140ec2180
        ~ScopedInventoryChangeMessageContext();

        bool unk00;
        bool unk01;
    };
};

namespace SendUIMessage
{
    // src: PC_PDB_2019 0x1412b9820
    void SendInventoryUpdateMessage(const BSPointerHandle<TESObjectREFR>& handle, const TESBoundObject* object);
}

namespace BSScript
{
    class IVirtualMachine;
}

namespace BSScript
{
    namespace ErrorLogger
    {
        // src: PC_PDB_2019 (enum name)
        enum Severity
        {
            kInfo,
            kWarning,
            kError
        };
    }
}

namespace GameScript
{
    // src: PC_PDB_2019 0x141359110
    void LogFormError(const TESForm* form, const char* message, BSScript::IVirtualMachine* vm, uint32_t stackID,
        BSScript::ErrorLogger::Severity severity);
}

TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* ref);
bool GameScript_FindInventoryObj(TESObjectREFR* ref, uint16_t itemIndex, TESBoundObject** object, uint32_t* count);

void GameScript_AddInventoryRefItem(TESObjectREFR* apTarget, TESObjectREFR* apSourceContainer, uint16_t ausSourceUniqueID, bool abSilent, uint32_t auiStackID,
    BSScript::IVirtualMachine* apVM)
{
    if (TESObjectREFR_HasContainer(apTarget)) {
        PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(abSilent, false);
        if (apSourceContainer != apTarget) {
            TESBoundObject* pboundObj = 0;
            uint32_t uistackID = 0;
            if (GameScript_FindInventoryObj(apSourceContainer, ausSourceUniqueID, &pboundObj, &uistackID)) {
                TESObjectREFR::RemoveItemData data(pboundObj, 1, kItemRemoveReason_Unk4, uistackID, apTarget, 0, 0);
                apSourceContainer->RemoveItem(data);
                SendUIMessage::SendInventoryUpdateMessage(apTarget->GetHandle(), 0);
            }
        }
    } else {
        GameScript::LogFormError(apTarget, "is not a container", apVM, auiStackID, BSScript::ErrorLogger::kError);
    }
}
}   // namespace ns_GameScript_AddInventoryRefItem

// @f4 0x1413fc950  game/script/bindings/BGSTESObjectREFRBindings.cpp:707
namespace ns_GameScript_RemoveRefItem {
class TESBoundObject;
class TESFile;
class TESObjectREFR;

// src: PC_PDB_2019 0x140411410
template <unsigned int IndexBits, unsigned int AgeShift>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// src: PC_PDB_2019 0x140236510
enum ITEM_REMOVE_REASON {
    kRemove = 0,
    kTransfer = 4
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate(); // src: PC_PDB_2019 0x141b11be0
};

void BSTArrayBase_dtor(BSTArrayBase* array);

// src: reasoned from the inline stack ID storage and array cleanup.
class RemoveItemStackAllocator : public BSTSmallArrayHeapAllocatorCore {
protected:
    enum { kInlineStorage = 0x80000000u };
    unsigned int capacityAndFlags;
    union {
        unsigned int* allocatedStackIDs;
        unsigned int inlineStackIDs[4];
    };
};

class RemoveItemStackIDs : private RemoveItemStackAllocator, public BSTArrayBase {
public:
    ~RemoveItemStackIDs()
    {
        if ((capacityAndFlags & kInlineStorage) || allocatedStackIDs) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};


// src: PC_PDB_2019 0x140153690
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    // Unidentified virtual slots preceding SetDelete.
    virtual void ReservedVirtual1();
    virtual void ReservedVirtual2();
    virtual void ReservedVirtual3();
    virtual void ReservedVirtual4();
    virtual void ReservedVirtual5();
    virtual void ReservedVirtual6();
    virtual void ReservedVirtual7();
    virtual void ReservedVirtual8();
    virtual void ReservedVirtual9();
    virtual void ReservedVirtual10();
    virtual void ReservedVirtual11();
    virtual void ReservedVirtual12();
    virtual void ReservedVirtual13();
    virtual void ReservedVirtual14();
    virtual void ReservedVirtual15();
    virtual void ReservedVirtual16();
    virtual void ReservedVirtual17();
    virtual void ReservedVirtual18();
    virtual void ReservedVirtual19();
    virtual void ReservedVirtual20();
    virtual void ReservedVirtual21();
    virtual void ReservedVirtual22();
    virtual void ReservedVirtual23();
    virtual void ReservedVirtual24();
    virtual void ReservedVirtual25();
    virtual void ReservedVirtual26();
    virtual void ReservedVirtual27();
    virtual void ReservedVirtual28();
    virtual void ReservedVirtual29();
    virtual void ReservedVirtual30();
    virtual void ReservedVirtual31();
    virtual void ReservedVirtual32();
    virtual void ReservedVirtual33();
    virtual void ReservedVirtual34();
    virtual void ReservedVirtual35();
    virtual void ReservedVirtual36();
    virtual void ReservedVirtual37();
    virtual void ReservedVirtual38();
    virtual void ReservedVirtual39();

    virtual void SetDelete(bool deleted);
    TESFile* GetFile(int index);

    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }

private:
    TESFileArray* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

// src: PC_PDB_2019 0x1413fc950
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    struct RemoveItemData {
        RemoveItemData(TESBoundObject* object, int count, ITEM_REMOVE_REASON reason, unsigned int stackID,
            TESObjectREFR* destination, const NiPoint3* dropLocation, const NiPoint3* rotation);

        RemoveItemStackIDs stackIDs;
        TESBoundObject* object;
        int count;
        ITEM_REMOVE_REASON reason;
        TESObjectREFR* destination;
        const NiPoint3* dropLocation;
        const NiPoint3* rotation;
    };

    // Unidentified virtual slots preceding RemoveItem.
    virtual void ReservedVirtual41();
    virtual void ReservedVirtual42();
    virtual void ReservedVirtual43();
    virtual void ReservedVirtual44();
    virtual void ReservedVirtual45();
    virtual void ReservedVirtual46();
    virtual void ReservedVirtual47();
    virtual void ReservedVirtual48();
    virtual void ReservedVirtual49();
    virtual void ReservedVirtual50();
    virtual void ReservedVirtual51();
    virtual void ReservedVirtual52();
    virtual void ReservedVirtual53();
    virtual void ReservedVirtual54();
    virtual void ReservedVirtual55();
    virtual void ReservedVirtual56();
    virtual void ReservedVirtual57();
    virtual void ReservedVirtual58();
    virtual void ReservedVirtual59();
    virtual void ReservedVirtual60();
    virtual void ReservedVirtual61();
    virtual void ReservedVirtual62();
    virtual void ReservedVirtual63();
    virtual void ReservedVirtual64();
    virtual void ReservedVirtual65();
    virtual void ReservedVirtual66();
    virtual void ReservedVirtual67();
    virtual void ReservedVirtual68();
    virtual void ReservedVirtual69();
    virtual void ReservedVirtual70();
    virtual void ReservedVirtual71();
    virtual void ReservedVirtual72();
    virtual void ReservedVirtual73();
    virtual void ReservedVirtual74();
    virtual void ReservedVirtual75();
    virtual void ReservedVirtual76();
    virtual void ReservedVirtual77();
    virtual void ReservedVirtual78();
    virtual void ReservedVirtual79();
    virtual void ReservedVirtual80();
    virtual void ReservedVirtual81();
    virtual void ReservedVirtual82();
    virtual void ReservedVirtual83();
    virtual void ReservedVirtual84();
    virtual void ReservedVirtual85();
    virtual void ReservedVirtual86();
    virtual void ReservedVirtual87();
    virtual void ReservedVirtual88();
    virtual void ReservedVirtual89();
    virtual void ReservedVirtual90();
    virtual void ReservedVirtual91();
    virtual void ReservedVirtual92();
    virtual void ReservedVirtual93();
    virtual void ReservedVirtual94();
    virtual void ReservedVirtual95();
    virtual void ReservedVirtual96();
    virtual void ReservedVirtual97();
    virtual void ReservedVirtual98();
    virtual void ReservedVirtual99();
    virtual void ReservedVirtual100();
    virtual void ReservedVirtual101();
    virtual void ReservedVirtual102();
    virtual void ReservedVirtual103();
    virtual void ReservedVirtual104();
    virtual void ReservedVirtual105();
    virtual void ReservedVirtual106();
    virtual void ReservedVirtual107();
    virtual void ReservedVirtual108();

    virtual ObjectRefHandle RemoveItem(RemoveItemData& data);
    bool RemoveInventoryRef(TESObjectREFR* item, TESObjectREFR* destination, bool deleteItem);
    ObjectRefHandle GetHandle();
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& handle, TESObjectREFR*& result);

// src: PC_PDB_2019 0x140ec2130
class PlayerCharacter {
public:
    class ScopedInventoryChangeMessageContext {
    public:
        ScopedInventoryChangeMessageContext(bool silent, bool suppressSound);
        ~ScopedInventoryChangeMessageContext();

    private:
        bool previousSilent;
        bool previousSuppressSound;
    };
};

namespace BSScript {
    // src: PC_PDB_2019 0x141394560
    class ErrorLogger {
    public:
        enum Severity { kError = 2 };
    };

    class IVirtualMachine {
    public:
        template <class T>
        void PostErrorToLogger(T& message, unsigned int stackID, ErrorLogger::Severity severity) const;
    };
}

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
bool GameScript_FindInventoryObj(TESObjectREFR* container, unsigned short uniqueID, TESBoundObject*& object,
    unsigned int& stackID);
void GameScript_DeleteRefr(TESObjectREFR* item);

namespace GameScript {
    // src: PC_PDB_2019 0x1413fc950
    void RemoveRefItem(TESObjectREFR* apContainer, TESObjectREFR* apItem, unsigned short ausUniqueID,
        bool abSilent, TESObjectREFR* apDestContainer, unsigned int auiStackID,
        BSScript::IVirtualMachine* apVM)
    {
        PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(abSilent, false);
        ObjectRefHandle removedHandle;
        if (ausUniqueID) {
            TESBoundObject* pboundObj = 0;
            unsigned int uifoundStackID = 0;
            if (!GameScript_FindInventoryObj(apContainer, ausUniqueID, pboundObj, uifoundStackID)) {
                return;
            }
            TESObjectREFR::RemoveItemData removeData(pboundObj, 1, apDestContainer ? kTransfer : kRemove,
                uifoundStackID, apDestContainer, 0, 0);
            removedHandle = apContainer->RemoveItem(removeData);
        } else {
            bool removed = apContainer->RemoveInventoryRef(apItem, apDestContainer, false);
            removedHandle = apItem->GetHandle();
            if (!removed) {
                return;
            }
        }
        const ObjectRefHandle handle = removedHandle;
        TESObjectREFR* premovedItemPtr = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, premovedItemPtr);
        TESObjectREFR* const removedItem = premovedItemPtr;
        if (!removedItem) {
            return;
        }
        if (!removedItem->IsDeleted()) {
            if (removedItem != TESObjectREFR_pPlayerRefr) {
                removedItem->SetDelete(true);
                if (!removedItem->GetFile(0)) {
                    GameScript_DeleteRefr(removedItem);
                }
            } else {
                apVM->PostErrorToLogger("Cannot remove and delete the player", auiStackID,
                    BSScript::ErrorLogger::kError);
            }
        }
        removedItem->DecRefCount();
    }
}
}   // namespace ns_GameScript_RemoveRefItem

// @f4 0x1413fe100  game/script/bindings/BGSTESObjectREFRBindings.cpp:1276
namespace ns_GameScript_DropRefIfNecessary {
class TESBoundObject;
class ExtraDataList;
class TESObjectREFR;

void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);




template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iHandle(other.iHandle) {}

    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

// One slot of the reference handle table.
struct HandleEntry {
    uint32_t iBits;
    BSHandleRefObject* pPointer;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& arSmartPointer) {
        uint32_t handle = aHandle.iHandle;
        if (handle) {
            uint32_t index = handle & 0x1fffff;
            uint32_t age = handle & 0x3e00000;
            HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            arSmartPointer = entry.pPointer ? static_cast<T*>(entry.pPointer) : nullptr;
            uint32_t bits = entry.iBits;
            if (!(bits & 0x4000000) || (bits & 0x3e00000) != age || (arSmartPointer->m_uiRefCount >> 11) != index) {
                arSmartPointer = nullptr;
            }
        } else {
            arSmartPointer = nullptr;
        }
        return arSmartPointer != nullptr;
    }
};

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR> aHandle) { Interface::GetSmartPointer(aHandle, *this); }
};

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t iCapacity : 31;
    uint32_t bLocal : 1;
};

template <uint32_t BUFFER_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator() {
        iCapacity = 0;
        bLocal = 1;
    }
    uint32_t GetCapacity() const { return iCapacity; }
    void* GetBuffer() { return bLocal ? cLocalBuffer : pHeapBuffer; }
    bool IsAllocated() const { return bLocal || pHeapBuffer; }

    union {
        void* pHeapBuffer;
        char cLocalBuffer[BUFFER_SIZE];
    };
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

    BSTSmallArray() { BSTArrayBase_ctor(this); }
    ~BSTSmallArray() {
        if (Allocator::IsAllocated()) {
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    uint32_t Add(const T& aItem) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, Allocator::GetCapacity(), sizeof(T));
        if (index != 0xffffffff) {
            new (static_cast<T*>(Allocator::GetBuffer()) + index) T(aItem);
        }
        return index;
    }
};

class TESObjectCELL;
class BGSInventoryList;
class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
class Event;
}
namespace ActorValueEvents {
class ActorValueChangedEvent;
}

// The 0x10-byte vector of the engine, padded for SSE loads.
struct __declspec(align(16)) NiPoint3A {
    float x;
    float y;
    float z;
};







struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSTSmartPointerIntrusiveRefCount;

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    // Virtual functions 0x01-0x6c of the form and reference classes, not used here.
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unknown05();
    virtual void Unknown06();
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
    virtual void Unknown32();
    virtual void Unknown33();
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
    virtual void Unknown4A();
    virtual void Unknown4B();
    virtual void Unknown4C();
    virtual void Unknown4D();
    virtual void Unknown4E();
    virtual void Unknown4F();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown5A();
    virtual void Unknown5B();
    virtual void Unknown5C();
    virtual void Unknown5D();
    virtual void Unknown5E();
    virtual void Unknown5F();
    virtual void Unknown60();
    virtual void Unknown61();
    virtual void Unknown62();
    virtual void Unknown63();
    virtual void Unknown64();
    virtual void Unknown65();
    virtual void Unknown66();
    virtual void Unknown67();
    virtual void Unknown68();
    virtual void Unknown69();
    virtual void Unknown6A();
    virtual void Unknown6B();
    virtual void Unknown6C();

    TESFileArray* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    struct RemoveItemData {
        __forceinline RemoveItemData(TESBoundObject* apObject, int32_t aiCount, uint32_t auiStackID)
            : pObject(apObject), iCount(aiCount), eReason(3), pOtherContainer(nullptr), pDropLoc(nullptr),
              pRotate(nullptr) {
            if (auiStackID != 0xffffffff) {
                StackData.Add(auiStackID);
            }
        }

        BSTSmallArray<uint32_t, 4> StackData;
        TESBoundObject* pObject;
        int32_t iCount;
        int32_t eReason;
        TESObjectREFR* pOtherContainer;
        const NiPoint3A* pDropLoc;
        const NiPoint3A* pRotate;
    };

    virtual BSPointerHandle<TESObjectREFR> RemoveItem(RemoveItemData& arData);
    bool RemoveInventoryRef(TESObjectREFR* apRef, TESObjectREFR* apOtherContainer, bool abSendEvent);
    BSPointerHandle<TESObjectREFR> GetHandle();

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

static_assert(sizeof(TESObjectREFR) == 0x110, "TESObjectREFR size");

class ExtraDataList {
public:
    BSPointerHandle<TESObjectREFR> GetContainerReferenceHandle() const;
};

namespace SendUIMessage {
void SendInventoryUpdateMessage(const BSPointerHandle<TESObjectREFR>& aRefHandle, const TESBoundObject* apObject);
}

bool GameScript_FindInventoryObj(TESObjectREFR& aObj, unsigned short aUniqueID, TESBoundObject*& apBoundObj, uint32_t& auiStackID);

namespace GameScript {
namespace {

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

// src: PC_PDB_2019 0x1413fe100
void DropRefIfNecessary(TESObjectREFR& aObjOrContainer, unsigned short aUniqueID,
                        BSPointerHandleSmartPointer<RefHandleManager>& arspObjInWorld) {
    arspObjInWorld = BSPointerHandleSmartPointer<RefHandleManager>(BSUntypedPointerHandle_21_5_hNull);
    if (aUniqueID) {
        TESBoundObject* pboundObj = nullptr;
        uint32_t inventoryStackID = 0;
        if (GameScript_FindInventoryObj(aObjOrContainer, aUniqueID, pboundObj, inventoryStackID)) {
            TESObjectREFR::RemoveItemData removeData(pboundObj, 1, inventoryStackID);
            arspObjInWorld = BSPointerHandleSmartPointer<RefHandleManager>(aObjOrContainer.RemoveItem(removeData));
        }
    } else {
        BSPointerHandleSmartPointer<RefHandleManager> spcurrentContainer(
            aObjOrContainer.spExtraList->GetContainerReferenceHandle());
        TESObjectREFR* pcurrentContainer = spcurrentContainer;
        if (pcurrentContainer) {
            pcurrentContainer->RemoveInventoryRef(&aObjOrContainer, nullptr, true);
            SendUIMessage::SendInventoryUpdateMessage(pcurrentContainer->GetHandle(), nullptr);
        }
        arspObjInWorld = BSPointerHandleSmartPointer<RefHandleManager>(aObjOrContainer.GetHandle());
    }
}

}  // namespace
}  // namespace GameScript
}   // namespace ns_GameScript_DropRefIfNecessary

// @f4 0x1414070f0  game/script/bindings/BGSTESObjectREFRBindings.cpp:5387
namespace ns_GameScript_mem_ObjectReference_GetLocRefTypes {
void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);
bool BSTArrayBase_InitialReserve(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCapacity, uint32_t auiItemSize);

// The thread scrap-heap block of a BSTArray.  src: PC_PDB_2019 (BSScrapArrayAllocator)
class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiBufferSize(0) {}
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray(uint32_t auiReserve)
    {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        BSTArrayBase_InitialReserve(this, kFunctor, auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->pBuffer)
        {
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    void push_back(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->uiBufferSize, sizeof(T));
        if (uiIndex != 0xffffffff)
        {
            T* pItem = static_cast<T*>(this->pBuffer) + uiIndex;
            if (pItem)
                *pItem = arItem;
        }
    }
};

class BGSLocationRefType;

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    const BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>* GetLocRefTypeArray() const;
    BGSLocationRefType* GetBaseLocationRefType() const;
};

namespace BSScript
{
class IVirtualMachine;

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    TypeInfo() : uiData(0) {}
    TypeInfo(const TypeInfo& arType) : uiData(arType.uiData) {}

    union
    {
        uint32_t eRawType;
        uintptr_t uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    Variable() : varType()
    {
        varType.eRawType = 0;
        value.p = 0;
    }

    void ChangeType(const TypeInfo& arType)
    {
        Variable kOld;
        kOld.varType = varType;
        varType = arType;
        kOld.value = value;
        value.p = 0;
        kOld.Cleanup();
    }

    TypeInfo varType;
    union
    {
        int i;
        void* p;
    } value;

private:
    void Cleanup();
};

// src: PC_PDB_2019 (BSScript::ArrayWrapper)
template <class T> class ArrayWrapper
{
public:
    ArrayWrapper(IVirtualMachine& arVM) { kWrappedVar.ChangeType(QTypeInfo(arVM)); }

    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
    template <class Allocator> void ReplaceArray(const BSTArray<T, Allocator>& arArray, IVirtualMachine& arVM);

    Variable kWrappedVar;
};
} // namespace BSScript

namespace GameScript
{
// src: PC_PDB_2019 0x1414070f0
BSScript::ArrayWrapper<BGSLocationRefType*> mem_ObjectReference_GetLocRefTypes(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf)
{
    BSScript::ArrayWrapper<BGSLocationRefType*> kResult(*apVM);
    const BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>* pArray = apSelf->GetLocRefTypeArray();
    if (pArray)
    {
        kResult.ReplaceArray(*pArray, *apVM);
    }
    else
    {
        BGSLocationRefType* pBaseType = apSelf->GetBaseLocationRefType();
        if (pBaseType)
        {
            BSTArray<BGSLocationRefType*, BSScrapArrayAllocator> tempA(1);
            tempA.push_back(pBaseType);
            kResult.ReplaceArray(tempA, *apVM);
        }
    }
    return kResult;
}
} // namespace GameScript
}   // namespace ns_GameScript_mem_ObjectReference_GetLocRefTypes

// @f4 0x141407dd0  game/script/bindings/BGSTESObjectREFRBindings.cpp:5808
namespace ns_GameScript_mem_ObjectReference_GetWorkshopResourceObjects {
class ActorValueInfo;
class BGSInventoryList;
class ExtraDataList;
class ScrapHeap;
class TESBoundObject;
class TESFile;
class TESObjectCELL;
struct LOADED_REF_DATA;

void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);

// src: reasoned name from the scrap heap allocator layout
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

// src: PC_PDB_2019 0x14141ff50
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};


// src: PC_PDB_2019 0x141407dd0
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};



// src: modding community
template <class Event>
class BSTEventSource {
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegistrations;
    BSTArray<BSTEventSink<Event>*> pendingUnregistrations;
    BSSpinLock lock;
    bool notifying;
};

// src: modding community
struct __declspec(align(16)) NiPoint3A {
    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 0x141407dd0
struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};

// src: PC_PDB_2019 0x141407dd0
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

namespace BSScript {

// src: PC_PDB_2019 0x14270a120
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual const BSFixedString& GetErrorMessage() const = 0;
};

namespace Internal {

// src: RTTI
template <class Message>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(Message message) : message(message) {}
    virtual const BSFixedString& GetErrorMessage() const;

private:
    Message message;
    BSFixedString cachedMessage;
};

}  // namespace Internal

// src: PC_PDB_2019 0x14273fc70
class ErrorLogger {
public:
    enum Severity {
        kWarning = 2
    };
};

// src: PC_PDB_2019 0x141407dd0
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void UnidentifiedVirtual01() = 0;
    virtual void UnidentifiedVirtual02() = 0;
    virtual void UnidentifiedVirtual03() = 0;
    virtual void UnidentifiedVirtual04() = 0;
    virtual void UnidentifiedVirtual05() = 0;
    virtual void UnidentifiedVirtual06() = 0;
    virtual void UnidentifiedVirtual07() = 0;
    virtual void UnidentifiedVirtual08() = 0;
    virtual void UnidentifiedVirtual09() = 0;
    virtual void UnidentifiedVirtual0A() = 0;
    virtual void UnidentifiedVirtual0B() = 0;
    virtual void UnidentifiedVirtual0C() = 0;
    virtual void UnidentifiedVirtual0D() = 0;
    virtual void UnidentifiedVirtual0E() = 0;
    virtual void UnidentifiedVirtual0F() = 0;
    virtual void UnidentifiedVirtual10() = 0;
    virtual void UnidentifiedVirtual11() = 0;
    virtual void UnidentifiedVirtual12() = 0;
    virtual void UnidentifiedVirtual13() = 0;
    virtual void UnidentifiedVirtual14() = 0;
    virtual void UnidentifiedVirtual15() = 0;
    virtual void UnidentifiedVirtual16() = 0;
    virtual void UnidentifiedVirtual17() = 0;
    virtual void UnidentifiedVirtual18() = 0;
    virtual void UnidentifiedVirtual19() = 0;
    virtual void UnidentifiedVirtual1A() = 0;
    virtual void UnidentifiedVirtual1B() = 0;
    virtual void UnidentifiedVirtual1C() = 0;
    virtual void UnidentifiedVirtual1D() = 0;
    virtual void UnidentifiedVirtual1E() = 0;
    virtual void UnidentifiedVirtual1F() = 0;
    virtual void UnidentifiedVirtual20() = 0;
    virtual void UnidentifiedVirtual21() = 0;
    virtual void UnidentifiedVirtual22() = 0;
    virtual void UnidentifiedVirtual23() = 0;
    virtual void UnidentifiedVirtual24() = 0;
    virtual void UnidentifiedVirtual25() = 0;
    virtual void UnidentifiedVirtual26() = 0;
    virtual void UnidentifiedVirtual27() = 0;
    virtual void UnidentifiedVirtual28() = 0;
    virtual void UnidentifiedVirtual29() = 0;
    virtual void UnidentifiedVirtual2A() = 0;
    virtual void UnidentifiedVirtual2B() = 0;
    virtual void UnidentifiedVirtual2C() = 0;
    virtual void UnidentifiedVirtual2D() = 0;
    virtual void UnidentifiedVirtual2E() = 0;
    virtual void UnidentifiedVirtual2F() = 0;
    virtual void UnidentifiedVirtual30() = 0;
    virtual void UnidentifiedVirtual31() = 0;
    virtual void UnidentifiedVirtual32() = 0;
    virtual void UnidentifiedVirtual33() = 0;
    virtual void UnidentifiedVirtual34() = 0;
    virtual void UnidentifiedVirtual35() = 0;
    virtual void UnidentifiedVirtual36() = 0;
    virtual void UnidentifiedVirtual37() = 0;
    virtual void UnidentifiedVirtual38() = 0;
    virtual void UnidentifiedVirtual39() = 0;
    virtual void UnidentifiedVirtual3A() = 0;
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage&, unsigned int, ErrorLogger::Severity) const = 0;
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage&, ErrorLogger::Severity) const = 0;
};

// src: PC_PDB_2019 0x141444030
class TypeInfo {
public:
    enum RawType { kNone };

    TypeInfo() : bits(0) {}
    void SetRawType(RawType type) { rawType = type; }

private:
    union {
        uintptr_t bits;
        RawType rawType;
    };
};

// src: PC_PDB_2019 0x1426f0960
class Variable {
public:
    Variable() { type.SetRawType(TypeInfo::kNone); value = 0; }
    ~Variable() { Cleanup(); }

    void SetType(const TypeInfo& newType)
    {
        Variable replacement(newType);
        Swap(replacement);
    }

private:
    explicit Variable(const TypeInfo& initialType) : type(initialType), value(0) {}

    void Swap(Variable& other)
    {
        TypeInfo previousType = type;
        type = other.type;
        other.type = previousType;

        uintptr_t previousValue = value;
        value = other.value;
        other.value = previousValue;
    }

    void Cleanup();

    TypeInfo type;
    uintptr_t value;
};

// src: PC_PDB_2019 0x141444030
template <class T>
class ArrayWrapper {
public:
    explicit ArrayWrapper(IVirtualMachine& vm) { array.SetType(QTypeInfo(vm)); }
    static TypeInfo QTypeInfo(IVirtualMachine& vm);

    template <class Allocator>
    void ReplaceArray(const BSTArray<T, Allocator>& values, IVirtualMachine& vm);

private:
    Variable array;
};

}  // namespace BSScript

// src: PC_PDB_2019 0x1401f2ce0
namespace Workshop {
bool IsWorkshopActi(const TESObjectREFR&);
BGSKeyword* GetWorkshopLinkedRefKeyword();
}

extern const char str_Only_Workshop_references_can_contain_Wor_2[];

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x14141e140
struct GetWorkshopResourceObjectsLinkedRefChildVisitor {
    BSTArray<TESObjectREFR*, BSScrapArrayAllocator>* objects;
    const ActorValueInfo* resource;
    unsigned int count;
};

}  // namespace
}  // namespace GameScript

void ExtraDataList_ForEachLinkedRefChild_GetWorkshopResourceObjectsLinkedRefChildVisitor(ExtraDataList*, GameScript::GetWorkshopResourceObjectsLinkedRefChildVisitor&, BGSKeyword*);

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x141407dd0
BSScript::ArrayWrapper<TESObjectREFR*> mem_ObjectReference_GetWorkshopResourceObjects(
    BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf,
    const ActorValueInfo* arg1, unsigned int arg2)
{
    BSScript::ArrayWrapper<TESObjectREFR*> result(*apVM);
    if (Workshop::IsWorkshopActi(*apSelf)) {
        BSTArray<TESObjectREFR*, BSScrapArrayAllocator> temparray;
        ExtraDataList* extraList = apSelf->spExtraList;
        GetWorkshopResourceObjectsLinkedRefChildVisitor visitor = { &temparray, arg1, arg2 };
        ExtraDataList_ForEachLinkedRefChild_GetWorkshopResourceObjectsLinkedRefChildVisitor(extraList, visitor, Workshop::GetWorkshopLinkedRefKeyword());
        result.ReplaceArray(temparray, *apVM);
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> message(str_Only_Workshop_references_can_contain_Wor_2);
        apVM->PostCachedErrorToLogger(message, auiStackID, BSScript::ErrorLogger::kWarning);
    }
    return result;
}

}  // namespace
}  // namespace GameScript
}   // namespace ns_GameScript_mem_ObjectReference_GetWorkshopResourceObjects
