// Functions of game/interface/InventoryUserUIInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "types/ExtraDataList.h"
#include "types/ScrapHeap.h"

// @f4 0x140aecc40  game/interface/InventoryUserUIInterface.cpp:262
namespace ns_InventoryUserUIInterfaceEntry_DropItem {
class InventoryUserUIInterfaceEntry {
public:
    void InventoryUserUIInterfaceEntry_DropItem(unsigned int value);
};

// The entry found for a key; its first field is handed on.
struct BGSInventoryItem {
    uint64_t pObject;
};

class LocalUnknown;
extern LocalUnknown* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
BGSInventoryItem* BGSInventoryInterface_RequestInventoryItem(LocalUnknown* table, InventoryUserUIInterfaceEntry* key);

// A reference-counted object whose count sits at 0x08.
class TBO_InstanceData {
public:
    virtual void DeleteThis(uint32_t flags);

    int32_t uiRefCount;
};

// A value built from an entry; holds a reference at 0x08.
struct BGSObjectInstance {
    ~BGSObjectInstance()
    {
        TBO_InstanceData* held = unk08;
        if (held && !_InterlockedDecrement(reinterpret_cast<long*>(&held->uiRefCount))) {
            held->DeleteThis(1);
        }
    }

    uint64_t pObject;
    TBO_InstanceData* unk08;
};

void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* value, uint64_t source, int32_t flags);

// The heap block of a small array: kept inline while the local bit is set.
struct Unknown_Allocator {
    uint32_t capacity : 31;
    uint32_t local : 1;
    void* data;
    uint64_t unk10;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(Unknown_Allocator* allocator);

// A small array kept on the stack.
struct Unknown_Array {
    Unknown_Array()
    {
        allocator.capacity = 0;
        allocator.local = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_Array()
    {
        if (allocator.local || allocator.data) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// Points at the array being collected into.
struct Unknown_Collector {
    Unknown_Array* array;
};

// The arguments of the visit at 0x140af6c80.
struct Unknown_Visit {
    InventoryUserUIInterfaceEntry* key;
    int32_t* unk08;
    int32_t* unk10;
    Unknown_Collector* collector;
};

void BGSInventoryItem_ForEachStack_lambda_fcae2324(BGSInventoryItem* entry, Unknown_Visit* visit);

// The object at pPlayer_2; the class is not identified yet.
class PlayerCharacter {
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
    virtual void Unk460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk508();
    virtual void Unk510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk598();
    virtual void Unk5a0();
    virtual void Unk5a8();
    virtual void Unk5b0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject(uint32_t* result, BGSObjectInstance* value, Unknown_Array* array, int32_t unk20, void* unk28, void* unk30);
};

extern PlayerCharacter* pPlayer_2;

// Collects what the key's entry holds into a small array and hands it to the object at pPlayer_2.
void InventoryUserUIInterfaceEntry::InventoryUserUIInterfaceEntry_DropItem(unsigned int auiDropAmount)
{
    InventoryUserUIInterfaceEntry* key = this;
    int32_t first;
    int32_t second;
    BGSInventoryItem* entry = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, key);
    if (entry) {
        Unknown_Array stackDataA;
        Unknown_Collector collector;
        collector.array = &stackDataA;
        BGSInventoryItem* found = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, key);
        if (found) {
            first = 0;
            second = 0;
            Unknown_Visit visit;
            visit.key = key;
            visit.unk08 = &first;
            visit.unk10 = &second;
            visit.collector = &collector;
            BGSInventoryItem_ForEachStack_lambda_fcae2324(found, &visit);
        }
        BGSObjectInstance built;
        BGSObjectInstance_ctor_TESForm(&built, entry->pObject, 0);
        uint32_t result;
        pPlayer_2->DropObject(&result, &built, &stackDataA, auiDropAmount, nullptr, nullptr);
    }
}
}   // namespace ns_InventoryUserUIInterfaceEntry_DropItem

// @f4 0x140af4380  game/interface/InventoryUserUIInterface.h:311
namespace ns_InventoryUserUIInterface_lambda_35531029_operator_call {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// A BSTSmartPointer<ExtraDataList>.
class Unknown_ExtraPtr {
public:
    ExtraDataList& operator*() const { return *pObject; }
    ExtraDataList* operator->() const { return pObject; }

    ExtraDataList* pObject;
};

class TESBoundObject;

// An inventory item: the form and its stacks.  src: PC_PDB_2019 BGSInventoryItem
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 BGSInventoryItem::Stack
    class Stack {
    public:
        virtual ~Stack();

        uint32_t refCount;
        Stack* spNextStack;
        Unknown_ExtraPtr spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    const Stack* GetStackAt(uint32_t auiIndex) const;

    TESBoundObject* pObject;
    Stack* spStackData;
};

// src: f4decomp_symbols.json (InventoryUserUIUtils::IsValidItem)
namespace InventoryUserUIUtils {
bool IsValidItem(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack);
}
// The block of a BSTSmallArrayHeapAllocator<8>: kept in place while the local bit is set.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
struct Unknown_SmallAllocator {
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        uint16_t* heap;
        uint8_t localData[8];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown_SmallFunctor {
    const void* const* vtable;
    Unknown_SmallAllocator* allocator;
};

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

class Unknown_Indices;

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase,
// BSTSmallArrayHeapAllocatorCore::Deallocate, BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> > copy constructor)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTSmallArrayHeapAllocatorCore_Deallocate(Unknown_SmallAllocator* allocator) throw();
void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(Unknown_Indices* array, const Unknown_Indices* other) throw();

// A BSTSmallArray<unsigned short,4>: the indices of the stacks that share one entry.
// src: PC_PDB_2019 BSTSmallArray<unsigned short,4>
class Unknown_Indices {
public:
    Unknown_Indices()
    {
        allocator.capacity = 0;
        allocator.local = 1;
        BSTArrayBase_ctor(&base);
    }
    Unknown_Indices(const Unknown_Indices& other) { BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(this, &other); }
    ~Unknown_Indices()
    {
        if (allocator.local || allocator.heap) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    uint16_t* GetData()
    {
        uint16_t* pData;
        if (allocator.local) {
            pData = reinterpret_cast<uint16_t*>(allocator.localData);
        } else {
            pData = allocator.heap;
        }
        return pData;
    }

    void Add(const uint16_t& value)
    {
        Unknown_SmallFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        uint32_t at = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint16_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (at != 0xffffffff) {
            new (GetData() + at) uint16_t(value);
        }
    }

    Unknown_SmallAllocator allocator;
    BSTArrayBase base;
};

// A stack and the indices of the stacks that show as one entry.
// src: PC_PDB_2019 BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >
struct Unknown_Entry {
    Unknown_Entry() {}
    Unknown_Entry(const Unknown_Entry& other) : first(other.first), second(other.second) {}

    const BGSInventoryItem::Stack* first;
    Unknown_Indices second;
};

// A position in the entry array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Entry* item) : item(item) {}
    Unknown_Entry& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Entry* item;
};

// A BSScrapArray of entries.
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown_Entry* begin()
    {
        Unknown_Entry* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown_Entry*>(pBuffer);
        }
        return first;
    }
    Unknown_Entry* end()
    {
        Unknown_Entry* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Entry*>(pBuffer) + size;
        }
        return last;
    }

    void Add(const Unknown_Entry& item)
    {
        Unknown_ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t at = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), uiBufferSize, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (at != 0xffffffff) {
            new (static_cast<Unknown_Entry*>(pBuffer) + at) Unknown_Entry(item);
        }
    }
};

enum ForEachResult {
    FOR_EACH_STOP,
    FOR_EACH_CONTINUE
};

// Whether the item has a form and the stack at auiIndex is one the menu shows.
inline bool IsValidStack(const BGSInventoryItem& arItem, uint32_t auiIndex)
{
    return arItem.pObject && arItem.spStackData && InventoryUserUIUtils::IsValidItem(arItem, arItem.GetStackAt(auiIndex));
}

// The lambda: adds the stack's index to every entry that shows the same, or gives a valid stack an entry of its own.
struct Unknown {
    // src: PC_PDB_2019 0x140af4380 (a lambda's operator())
    ForEachResult InventoryUserUIInterface_lambda_35531029_operator_call(const BGSInventoryItem::Stack& arStack) const;

    Unknown_Array& entries;
    uint16_t& index;
    void* unk10;
    const BGSInventoryItem& item;
};

ForEachResult Unknown::InventoryUserUIInterface_lambda_35531029_operator_call(const BGSInventoryItem::Stack& arStack) const
{
    bool found = false;
    for (auto& entry : entries) {        if (!arStack.spExtra->CompareListForUI(*entry.first->spExtra)) {
            entry.second.Add(index);
            found = true;
        }
    }
    if (!found) {
        const BGSInventoryItem& rItem = item;
        if (IsValidStack(rItem, index)) {
            Unknown_Entry newEntryInfo;
            newEntryInfo.first = &arStack;
            newEntryInfo.second.Add(index);
            entries.Add(newEntryInfo);
        }
    }    ++index;
    return FOR_EACH_CONTINUE;
}
}   // namespace ns_InventoryUserUIInterface_lambda_35531029_operator_call

// @f4 0x140af4d80  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_af13aa08 {
class TESBoundObject {
public:
  char formHeader[0x1a];
  unsigned char formType;
};
class BGSInventoryInterface;
extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern TESBoundObject *BGSInventoryInterface_GetObjectA(const BGSInventoryInterface *,
                                     const unsigned &);
struct InvInterfaceStateChangeEvent {
  unsigned change, index;
};
extern void BSTEventSource_InvInterfaceStateChangeEvent_Notify(void *, const InvInterfaceStateChangeEvent &);
extern void BSTArrayBase_dtor(BSTArrayBase *);

template <class T, unsigned N> class BSTSmallArrayHeapAllocator {
protected:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    T stack[N];
    T *heap;
  };
  T *GetBuffer() { return local ? stack : heap; }
  void BSTSmallArrayHeapAllocatorCore_Deallocate();
};

template <class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>,
                      public BSTArrayBase {
public:
  ~BSTSmallArray() {
    if (this->GetBuffer()) {
      this->BSTSmallArrayHeapAllocatorCore_Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};

class InventoryInterface {
public:
  class Handle {
  public:
    unsigned uiID;
    void InventoryInterface_Handle_dtor();
    ~Handle() { InventoryInterface_Handle_dtor(); }
  };
};

class InventoryUserUIInterfaceEntry {
public:
  InventoryInterface::Handle hInvHandle;
  BSTSmallArray<unsigned short, 4> usStackIndexA;
};

struct ObjectList : BSTArrayHeapAllocator, BSTArrayBase {
  bool contains(const TESBoundObject *object) const {
    unsigned index = -1;
    unsigned count = size;
    for (unsigned i = 0; i < count && index == -1; ++i)
      if (static_cast<TESBoundObject **>(data)[i] == object)
        index = i;
    return index != -1;
  }
};
struct InventoryFilter {
  ObjectList *objects;
  bool *excludeWeapons;
  bool *excludeArmor;
};
enum VisitAction { Stop, Continue };
struct RemoveInventoryEntries {
  InventoryFilter *filter;
  unsigned *index;
  void *eventSource;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
  T *values() const { return static_cast<T *>(data); }
  struct Iterator {
    T *entry;
    Iterator(BSTArray &array, unsigned index) {
      entry = !array.size ? 0 : array.values() + index;
    }
    Iterator(const Iterator &other) : entry(other.entry) {}
    ~Iterator() {}
    Iterator &operator=(const Iterator &rhs) {
      if (this != &rhs)
        entry = rhs.entry;
      return *this;
    }
    bool operator!=(const Iterator &rhs) const { return entry != rhs.entry; }
  };

public:
  template <class F>
  void ConditionalRemove(const F &aFunctor, bool abRemoveFast);
  void Remove(unsigned index, unsigned count);
};

typedef BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>
    InventoryArray;
// src: PC_PDB_2019 0x140af4d80
template <>
template <>
void InventoryArray::ConditionalRemove<RemoveInventoryEntries>(
    const RemoveInventoryEntries &aFunctor, bool abRemoveFast) {
  Iterator it(*this, 0);
  VisitAction action = Continue;
  while (action == Continue && it != Iterator(*this, size)) {
    bool remove;
    {
      const InventoryUserUIInterfaceEntry &entry = *it.entry;
      InventoryFilter &filter = *aFunctor.filter;
      ObjectList &list = *filter.objects;
      bool skipArmor = *filter.excludeArmor,
           skipWeapons = *filter.excludeWeapons;
      TESBoundObject *object =
          BGSInventoryInterface_GetObjectA(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, entry.hInvHandle.uiID);
      bool valid = object && (!skipWeapons || object->formType != 0x2B) &&
                   (!skipArmor || object->formType != 0x1D) &&
                   list.contains(object);
      (void)valid;
      remove = list.contains(object);
      if (remove) {
        unsigned index = *aFunctor.index;
        InvInterfaceStateChangeEvent event = {1, index};
        BSTEventSource_InvInterfaceStateChangeEvent_Notify(aFunctor.eventSource, event);
      } else
        ++*aFunctor.index;
    }
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(it.entry - values());
        unsigned remaining = size - index - 1, moved = 1;
        if (remaining < moved)
          moved = remaining;
        values()[index].~InventoryUserUIInterfaceEntry();
        MoveItems(values(), index, size - moved, moved,
                  sizeof(InventoryUserUIInterfaceEntry));
        --size;
        it = Iterator(*this, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - values());
        Remove(index, 1);
        it = Iterator(*this, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_af13aa08

// @f4 0x140af80e0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Remove {
extern void BSTArrayBase_dtor(BSTArrayBase*);

template<class T, unsigned N>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        T stack[N];
        T* heap;
    };
    T* GetBuffer() { return local ? stack : heap; }
    void BSTSmallArrayHeapAllocatorCore_Deallocate();
};

template<class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase {
public:
    ~BSTSmallArray()
    {
        if (this->GetBuffer()) {
            this->BSTSmallArrayHeapAllocatorCore_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class InventoryInterface {
public:
    class Handle {
        unsigned uiID;
        void InventoryInterface_Handle_dtor();
    public:
        ~Handle() { InventoryInterface_Handle_dtor(); }
    };
};

class InventoryUserUIInterfaceEntry {
    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

extern void BSTArray_DestructItems_InventoryUserUIInterfaceEntry(void *self, unsigned int aiStartIndex, unsigned int aiCount);

template <>
// src: PC_PDB_2019 0x140af80e0
void BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        InventoryUserUIInterfaceEntry* item = static_cast<InventoryUserUIInterfaceEntry*>(data);
        if (item) {
            unsigned count = size;
            for (unsigned i = 0; i < count; ++i, ++item)
                item->~InventoryUserUIInterfaceEntry();
            size = 0;
        }
    } else {
        BSTArray_DestructItems_InventoryUserUIInterfaceEntry(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(InventoryUserUIInterfaceEntry));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Remove
