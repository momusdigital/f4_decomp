#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "shared/BSInputEventUser.h"

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

extern unsigned char BSTScatterTableKernel_deadbeef_BuildABot;

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<T*> {
    static bool Equal(T* const& left, T* const& right) { return left == right; }
    static unsigned int Hash(T* const& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        return hash;
    }
};


template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    // Q14: really an unsigned index; declared float because this function only stores 0 to it and that reproduces the original's register choice
    float lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140bb4080
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : Kernel(reinterpret_cast<typename Kernel::Entry*>(&BSTScatterTableKernel_deadbeef_BuildABot)) { this->entries = 0; }
    bool QEmpty() const { return this->size - this->freeCount == 0; }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    bool empty() const { return table.QEmpty(); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace Scaleform {
namespace GFx {

class Value {
public:
    enum ValueTypeControl {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    enum ValueType {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_StringW = 0x07,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* data);
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isDisplayObj);
    };

    union ValueUnion {
        int IValue;
        unsigned int UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char* const* pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(unsigned int value) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = value; }
    Value(bool value) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = value; }
    Value(const char* text) : pObjectInterface(0), Type(VT_String) { mValue.pString = text; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return ((static_cast<unsigned int>(Type) >> 6) & 0x01) != 0; }

    void SetUndefined() { ChangeType(VT_Undefined); }
    void SetUInt(unsigned int value)
    {
        ChangeType(VT_UInt);
        mValue.UIValue = value;
    }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }
    bool operator==(const Value& other) const;
    void SetString(const char* text)
    {
        ChangeType(VT_String);
        mValue.pString = text;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* presult, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* presult = 0) { return Invoke(name, presult, 0, 0); }

private:
    void ChangeType(ValueType type)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = type;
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

}  // namespace GFx
}  // namespace Scaleform

template <class T0, class T1>
struct BSTTuple {
    T0 first;
    T1 second;
};

class TESForm;
class BGSKeyword;
class TBO_InstanceData;
class NiAVObject;
namespace BuildABot {
struct ModTreeNode;
}

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    uint32_t QHandleIndex() const { return static_cast<uint32_t>(refCount) >> 11; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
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
    virtual void Unk032();
    virtual void Unk033();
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
    virtual void Unk04C();
    virtual void Unk04D();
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
    virtual void Unk070();
    virtual void Unk071();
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
    virtual void Unk08B();
    virtual void Unk08C();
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
    virtual void Unk0A1();
    virtual void Unk0A2();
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
    virtual void Unk0B3();
    virtual void Unk0B4();
    virtual void Unk0B5();
    virtual void Unk0B6();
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
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual void IsInCombat();
    virtual void UpdateCombat();
    virtual void StopCombat();

    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t formType;
};

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BSTEventSink_BSActiveGraphIfInactiveEvent {
public:
    virtual ~BSTEventSink_BSActiveGraphIfInactiveEvent();
};
class BSTEventSink_BSAnimationGraphEvent {
public:
    virtual ~BSTEventSink_BSAnimationGraphEvent();
};
class BSTEventSink_InventoryListEvent {
public:
    virtual ~BSTEventSink_InventoryListEvent();
};
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

struct ActorCPMEvent;

template <>
class BSTEventSource<ActorCPMEvent> {
public:
    void RegisterSink(BSTEventSink<ActorCPMEvent>* apSink);

    BSSpinLock mLock;
    BSTArray<BSTEventSink<ActorCPMEvent>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<ActorCPMEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<ActorCPMEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink_BSActiveGraphIfInactiveEvent,
    public BSTEventSink_BSAnimationGraphEvent, public BSTEventSink_InventoryListEvent, public IAnimationGraphManagerHolder,
    public IKeywordFormBase {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() { BSHandleRefObject::DecRefCount(); }

    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t pParentCell;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t data_pObjectReference;
    uint64_t unk0E8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    ExtraDataList* extraList;  // 0x100
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
};

class Actor : public TESObjectREFR {
public:
    void UpdateCombatData();
    void SetProcessMe(bool abProcessMe, bool abForce);
    void SetGhost(bool abGhost);

    uint32_t unk130 : 31;
    uint32_t bUnk130 : 1;
    uint32_t unk134;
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
    uint64_t pPendingRegistersA_pBuffer;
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
    uint64_t pSinksA_pBuffer;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    BSTEventSource<ActorCPMEvent> ActorCPMEventSource;  // 0x278
};

template <class T>
class NiPointer;

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
};

struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.handle;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || smartPointer->QHandleIndex() != index)
            smartPointer = 0;
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
}

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

inline NiPointer<TESObjectREFR> GetRefSmartPointer(const BSPointerHandle<TESObjectREFR>& ahRef)
{
    NiPointer<TESObjectREFR> spref;
    RefHandleManager::GetSmartPointer(ahRef, spref);
    return spref;
}

class BGSListForm : public TESForm {
public:
    unsigned int QSizeOfArray() const;
    const TESForm* GetItemAtIndex(unsigned int auiIndex) const;
};

namespace BuildABot {
void SetBuildRobot(BSPointerHandle<TESObjectREFR> ahRobot);
BSPointerHandle<TESObjectREFR> QBuildRobot();
void SetEnable(bool abEnable);
void Update();
}

namespace UserEvents {
enum INPUT_CONTEXT_ID {
    ICID_31 = 31
};
}

class ControlMap {
public:
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID aeContext);
};

extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern BGSKeyword* NoWorkbenchRename_DO_pForm;
extern BGSListForm* RobotWorkBench_ModIndexPrefixLists_pForm;

// What the workbench passes in the menu's message.
struct WorkbenchMenuInfo {
    BSPointerHandle<TESObjectREFR> hWorkbench;
    uint32_t unk04;
    uint64_t unk08;
    Actor* pRef;
    uint64_t unk18;
    bool bBaseBotBuilt;
};

class IUIMessageData {
public:
    virtual ~IUIMessageData();

    uint64_t Menu_pData;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    WorkbenchMenuInfo* pInfo;  // 0x28
};

enum UI_MESSAGE_TYPE {};

class UIMessage {
public:
    virtual ~UIMessage();
    virtual IUIMessageData* QData() const;

    BSFixedString Menu;
    UI_MESSAGE_TYPE eType;
};

// Scaleform's function handler (a reference-counted base).
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();

    volatile int RefCount;
};


class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value menuObj;  // 0x20
    uint64_t pUIMovie_pObject;
};

class GameMenuBase : public IMenu {
public:
};

class ExamineMenu : public GameMenuBase {
public:
    ExamineMenu(const UIMessage& arMessage);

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
};

// A value that clears itself when it goes out of scope.
class ScopedValue : public Scaleform::GFx::Value {
public:
    ~ScopedValue() { SetUndefined(); }
};

extern BSTHashMap<const BGSKeyword*, unsigned int, BSTDefaultScatterTable> KeywordAndIndexIntoDefaultObj;

class RobotModMenu : public ExamineMenu, public BSTEventSink<ActorCPMEvent> {
public:
    RobotModMenu(const UIMessage& arMessage);

protected:
    void CacheResistInfo();

    BSTHashMap<NiAVObject*, BuildABot::ModTreeNode*, BSTDefaultScatterTable> SlotIndexMap;  // 0x818
    BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator> CachedResistInfo;        // 0x848
    NiPointer<TESObjectREFR> spWorkbenchRef;                                                // 0x860
    bool bHeadTracking;                                                                     // 0x868
    bool bBotInitialized;                                                                   // 0x869
    bool bBaseBotBuilt;                                                                     // 0x86a
};

// src: PC_PDB_2019 0x140baa030
RobotModMenu::RobotModMenu(const UIMessage& arMessage)
    : ExamineMenu(arMessage), bHeadTracking(false), bBotInitialized(false), bBaseBotBuilt(false)
{
    BSTSingletonSDMBase_pinstanceS_ControlMap->PushInputContext(UserEvents::ICID_31);
    WorkbenchMenuInfo* pinfo = arMessage.QData()->pInfo;
    RefHandleManager::GetSmartPointer(pinfo->hWorkbench, spWorkbenchRef);
    BuildABot::SetBuildRobot(pinfo->pRef->GetHandle());
    NiPointer<TESObjectREFR> sprobot = GetRefSmartPointer(BuildABot::QBuildRobot());
    pinfo->pRef->ActorCPMEventSource.RegisterSink(this);
    if (sprobot) {
        Actor* probot = sprobot->formType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(sprobot)) : 0;
        probot->StopCombat();
        probot->UpdateCombatData();
        probot->SetProcessMe(false, false);
        BuildABot::SetEnable(true);
        BuildABot::Update();
        bHeadTracking = probot->bUnk130;
        probot->bUnk130 = 0;
        bBaseBotBuilt = pinfo->bBaseBotBuilt;
        if (!bBaseBotBuilt)
            menuObj.SetMember("alternateButtonText", Scaleform::GFx::Value("$BuildBaseBot"));
        menuObj.SetMember("showScrapButton", Scaleform::GFx::Value(false));
        BGSKeyword* pkeyword = NoWorkbenchRename_DO_pForm;
        if (pkeyword) {
            TBO_InstanceData* pdata = probot->extraList->GetInstanceData();
            if (probot->HasKeyword(pkeyword, pdata))
                menuObj.SetMember("allowRename", Scaleform::GFx::Value(false));
        }
        Scaleform::GFx::Value name("$CATEGORIES");
        menuObj.Invoke("SetInventoryLabel", 0, &name, 1);
        ScopedValue member;
        menuObj.SetMember("itemNameManagedByCode", Scaleform::GFx::Value(true));
        menuObj.Invoke("AddRotateButtons");
        menuObj.Invoke("UpdateButtons");
        probot->SetGhost(true);
        CacheResistInfo();
    }
    BGSListForm* plist = RobotWorkBench_ModIndexPrefixLists_pForm;
    if (plist && KeywordAndIndexIntoDefaultObj.empty()) {
        for (unsigned int ui = 0; ui < plist->QSizeOfArray(); ++ui) {
            const TESForm* pform = plist->GetItemAtIndex(ui);
            if (pform && pform->formType == 0x5e && static_cast<const BGSListForm*>(pform)->QSizeOfArray()) {
                const TESForm* pfirst = static_cast<const BGSListForm*>(pform)->GetItemAtIndex(0);
                if (pfirst->formType == 4)
                    KeywordAndIndexIntoDefaultObj.SetAt(reinterpret_cast<const BGSKeyword*>(pfirst), ui);
            }
        }
    }
}
