// Functions of shared/tesforms/character/TESIdleManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <new>
#include "shared/NiTMapItem.h"
#include "shared/DFALL.h"
#include "TESObjectREFR.h"
#include "types/IDLE_ANIM_ROOT.h"
#include "types/ScrapHeap.h"
#include "types/BGSKeyword.h"
#include "types/BGSAction.h"

// @f4 0x1405aa120  shared/tesforms/character/TESIdleManager.cpp:77
namespace ns_TESIdleManager_ctor {
class TESIdleManager;
extern TESIdleManager* BSTSingletonSDMBase_pinstanceS_TESIdleManager;
struct IdleSingletonTraits {};
struct IdleSingletonStaticBuffer {};
class IdleManagerSingleton : public IdleSingletonTraits, public IdleSingletonStaticBuffer {
public:
    IdleManagerSingleton() { BSTSingletonSDMBase_pinstanceS_TESIdleManager = reinterpret_cast<TESIdleManager*>(this); }
};
void* NiMalloc(unsigned __int64);
template<class Allocator, class K, class V> class NiTMapBase {
public:
    virtual ~NiTMapBase();
    unsigned int m_uiHashSize;
    NiTMapItem<K,V>** m_ppkHashTable;
    struct AntiBloatAllocator : Allocator {
        unsigned int m_uiCount;

    } m_kAllocator;
    NiTMapBase(unsigned int hashSize) {
        m_uiHashSize = hashSize;
        m_kAllocator.m_uiCount = 0;
        m_ppkHashTable = static_cast<NiTMapItem<K,V>**>(NiMalloc(hashSize * sizeof(NiTMapItem<K,V>*)));
        memset(m_ppkHashTable, 0, m_uiHashSize * sizeof(NiTMapItem<K,V>*));
    }
};
template<class K,class V> class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K,V> >,K,V> {
public:
    NiTMap(unsigned int hashSize) : NiTMapBase<DFALL<NiTMapItem<K,V> >,K,V>(hashSize) {}
};
template<class Map,class V> class NiTStringTemplateMap : public Map {
public:
    bool m_bCopy;
    NiTStringTemplateMap(unsigned int hashSize, bool copy) : Map(hashSize), m_bCopy(copy) {}
};
template<class V> class NiTStringMap : public NiTStringTemplateMap<NiTMap<const char*,V>,V> {
public:
    NiTStringMap(unsigned int hashSize, bool copy) : NiTStringTemplateMap<NiTMap<const char*,V>,V>(hashSize,copy) {}
};
template<class V> class BSTCaseInsensitiveStringMap : public NiTStringMap<V> {
public:
    BSTCaseInsensitiveStringMap(unsigned int hashSize=37, bool copy=true) : NiTStringMap<V>(hashSize,copy) {}
    virtual ~BSTCaseInsensitiveStringMap();
};
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
template<class T> class IdleArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    IdleArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};
class IDLE_ANIM_ROOT;
class TESIdleForm;
class TESIdleManager : public IdleManagerSingleton {
public:
    BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT*> IdleArrayMap;
    IdleArray<TESIdleForm*> LoadedIdleArray;
    TESIdleManager();
};
// src: PC_PDB_2019 0x1405aa120
TESIdleManager::TESIdleManager() {}
}   // namespace ns_TESIdleManager_ctor

// @f4 0x1405aa1b0  shared/tesforms/character/TESIdleManager.cpp:83
namespace ns_TESIdleManager_dtor {
// src: PC_PDB_2019 0x1405aa1b0
// TESIdleManager::~TESIdleManager


extern "C" void* BSTSingletonSDMBase_pinstanceS_TESIdleManager;

// The shared header does not declare the array destructors yet; they are
// called through their placeholders, as the header says to.
void BSTArrayBase_dtor(BSTArrayBase* self);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self);

// ---- engine map types -------------------------------------------------

template <class Key, class T>
class NiTMap
{
public:
    virtual ~NiTMap();

protected:
    void* m_lists;        // +0x08
    uint32_t m_hashSize;  // +0x10
    uint32_t m_numItems;  // +0x14
    void* m_freeList;     // +0x18
    uint32_t m_numFree;   // +0x20
    uint32_t m_pad;       // +0x24
};

template <class Parent, class T>
class NiTStringTemplateMap : public Parent
{
public:
    virtual ~NiTStringTemplateMap();
};

template <class T>
class BSTCaseInsensitiveStringMap
    : public NiTStringTemplateMap<NiTMap<const char*, T>, T>
{
public:
    ~BSTCaseInsensitiveStringMap() {}
};

// ---- engine array type ------------------------------------------------

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    T* m_items;
};

// ---- the manager ------------------------------------------------------

template <class T>
class BSTSingletonSDM
{
public:
    ~BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_TESIdleManager = 0; }
};

class TESIdleManager : public BSTSingletonSDM<TESIdleManager>
{
public:
    ~TESIdleManager();

    void DestroyRootIdleArrays();

    uint64_t unk00;                                                // +0x00
    BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT*> idleAnimRootMap;  // +0x08
    BSTArray<IDLE_ANIM_ROOT*> idleAnimRoots;                       // +0x30
};

TESIdleManager::~TESIdleManager()
{
    DestroyRootIdleArrays();
}
}   // namespace ns_TESIdleManager_dtor

// @f4 0x1405aad20  shared/tesforms/character/TESIdleManager.cpp:480
namespace ns_TESIdleManager_GetIdleAnimRootOverrides {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    ~BSFixedString();
    const char* QString() const;

    const char* data;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x1405aad20 (parameter type)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:

    explicit BSScrapArray(uint32_t count)
    {
        heap = nullptr;
        data = nullptr;
        capacity = 0;
        BSTArrayBase_ctor(this);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(T));
    }
    ~BSScrapArray()
    {
        T* items = static_cast<T*>(data);
        if (items) {
            DestroyItems(items, size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    static void DestroyItems(T* items, uint32_t count)
    {
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
    }

    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = 0xffffffff;
        for (int i = 0; static_cast<uint32_t>(i) < size; ++i) {
            if (index != 0xffffffff) {
                break;
            }
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }


    uint32_t Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(item);
        }
        return index;
    }
};


// A placed reference.  src: RTTI
class TESObjectREFR {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk28();
    virtual void Unk30();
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

    // Fills overrides with the names of the reference's idle overrides.
    virtual bool GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString>& overrides) const;
};

// The idle animation trees.  src: PC_PDB_2019 0x1405aad20
class TESIdleManager {
public:
    IDLE_ANIM_ROOT* GetIdleAnimRoot(const char* name) const;
    bool GetIdleAnimRootOverrides(const TESObjectREFR& arRefr, BSScrapArray<IDLE_ANIM_ROOT*>& arOverrideA) const;
};

// Collects the idle trees named by the reference's overrides into arOverrideA (each once); true when any was found.
// src: PC_PDB_2019 0x1405aad20
bool TESIdleManager::GetIdleAnimRootOverrides(const TESObjectREFR& arRefr, BSScrapArray<IDLE_ANIM_ROOT*>& arOverrideA) const
{
    BSScrapArray<BSFixedString> idleOverrideA(16);
    bool result = false;
    if (arRefr.GetBehaviorRootNameOverrides(idleOverrideA)) {
        for (uint32_t i = 0; i < idleOverrideA.size; ++i) {
            IDLE_ANIM_ROOT* root = GetIdleAnimRoot(idleOverrideA[i].QString());
            if (root) {
                result = arOverrideA.GetItemIndex(root) != 0xffffffff || arOverrideA.Add(root) != 0xffffffff || result;
            }
        }
    }
    return result;
}
}   // namespace ns_TESIdleManager_GetIdleAnimRootOverrides

// @f4 0x1405ab380  shared/tesforms/character/TESIdleManager.cpp:767
namespace ns_TESIdleManager_HasAction {

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable`  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// BSScrapArrayAllocator: the heap block of an array taken from the thread's scrap heap.  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;  // +0x00
    void* pBuffer;          // +0x08
    uint32_t uiAllocSize;   // +0x10
};

// NiFormArray: a growing array of form pointers.  // src: PDB 1.10.155
class NiFormArray
{
public:
    void* __vftable;     // +0x00
    TESForm** pBase;     // +0x08
    uint32_t uiMaxSize;  // +0x10
    uint32_t uiSize;     // +0x14
    uint32_t uiElemSize; // +0x18
    uint32_t uiGrowBy;   // +0x1c
};

// IDLE_ANIM_ROOT: the animation roots that belong to one idle.  // src: PDB 1.10.155
struct IDLE_ANIM_ROOT
{
    NiFormArray ActionAnimA; // +0x00
    NiFormArray LooseAnimA;  // +0x20
    void* BehaviorGraphName; // +0x40
};



// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* vftable;               // +0x00
    BSScrapArrayAllocator* pAllocator; // +0x08

    explicit ScrapAllocatorFunctor(BSScrapArrayAllocator* apAllocator)
        : vftable(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), pAllocator(apAllocator)
    {
    }
};

// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* apBase);
// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
bool BSTArrayBase_InitialReserve(BSTArrayBase* apBase, ScrapAllocatorFunctor* arFunctor, uint32_t auiReserveSize, uint32_t auiElemSize);
// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_dtor(BSTArrayBase* apBase);
// BSScrapArrayAllocator::Deallocate  // src: PDB 1.10.155
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* apAllocator);
// NiFormArray::GetFormAt  // src: PDB 1.10.155
TESForm* NiFormArray_GetFormAt(NiFormArray* apForms, uint32_t auiIndex);

// BSTArray<IDLE_ANIM_ROOT*, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct IdleAnimRootArray : BSScrapArrayAllocator, BSTArrayBase
{
    explicit IdleAnimRootArray(uint32_t auiReserve)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);

        ScrapAllocatorFunctor functor(this);
        BSTArrayBase_InitialReserve(this, &functor, auiReserve, sizeof(IDLE_ANIM_ROOT*));
    }

    ~IdleAnimRootArray()
    {
        if (pBuffer != nullptr)
        {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    IDLE_ANIM_ROOT*& operator[](uint32_t auiIndex)
    {
        return static_cast<IDLE_ANIM_ROOT**>(pBuffer)[auiIndex];
    }
};

class TESIdleManager;

// TESIdleManager::GetIdleAnimRoot  // src: PDB 1.10.155
IDLE_ANIM_ROOT* TESIdleManager_GetIdleAnimRoot_TESObjectREFR(TESIdleManager* apManager, const TESObjectREFR* apActionRef);
// TESIdleManager::GetIdleAnimRootOverrides  // src: PDB 1.10.155
void TESIdleManager_GetIdleAnimRootOverrides(TESIdleManager* apManager, const TESObjectREFR* apActionRef, IdleAnimRootArray* apRoots);

class TESIdleManager
{
public:
    bool HasAction(const TESObjectREFR* apActionRef, const BGSAction* apAction); // src: PC_PDB_2019 0x1405ab380

private:
    char idleArrayMap[0x40];   // IdleArrayMap
    char loadedIdleArray[0x18]; // LoadedIdleArray
};

// Whether the action has an animation root on the reference or on one of its override roots.
bool TESIdleManager::HasAction(const TESObjectREFR* apActionRef, const BGSAction* apAction)
{
    if (apActionRef == nullptr || apAction == nullptr)
        return false;

    IDLE_ANIM_ROOT* pIdleAnimRoot = TESIdleManager_GetIdleAnimRoot_TESObjectREFR(this, apActionRef);
    if (pIdleAnimRoot != nullptr && NiFormArray_GetFormAt(&pIdleAnimRoot->ActionAnimA, apAction->uiIndex) != nullptr)
        return true;

    bool hasAction = false;
    IdleAnimRootArray overrideA(0x10);
    TESIdleManager_GetIdleAnimRootOverrides(this, apActionRef, &overrideA);
    for (uint32_t i = 0; i < overrideA.size; ++i)
    {
        if (hasAction)
            break;

        IDLE_ANIM_ROOT* pRoot = overrideA[i];
        hasAction = pRoot != nullptr && NiFormArray_GetFormAt(&pRoot->ActionAnimA, apAction->uiIndex) != nullptr;
    }
    return hasAction;
}
}   // namespace ns_TESIdleManager_HasAction
