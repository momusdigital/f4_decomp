// Functions of game/magic/MagicTarget in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include <new>
#include "Actor.h"
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/BSTIteratorBase.h"
#include "TESObjectREFR.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/HandleManager.h"
#include "types/ActiveEffect.h"
#include "types/NiNode.h"
#include "types/EffectItem.h"
#include "types/TESObjectCELL.h"
#include "types/ScrapHeap.h"
#include "enums/MagicSystem.h"
#include "types/BGSEntryPoint.h"

// @f4 0x140c6ac60  game/magic/MagicTarget.cpp:1884
namespace ns_ActiveEffectList_Insert {
// src: PC_PDB_2019 0x140c6ac60
class ActiveEffect
{
public:
    virtual void* Fn00(unsigned int auiFlags);
    virtual void AdjustForPerks(); virtual void OnAdd(); virtual void OnRemove(); virtual void GetVisualsTarget();
    virtual void Update(); virtual void EvaluateConditions(); virtual void EvaluateActiveStatus(); virtual void IsCausingHealthDamage();
    virtual void IsCausingRadDamage(); virtual void SetLocation(); virtual void SaveGame(); virtual void LoadGame();
    virtual void FinishLoadGame(); virtual void Revert();
    virtual int Compare(const ActiveEffect* apOther) const; // slot 15
    volatile long iRefCount;   // +0x08
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer(T* p) : pPtr(p) { if (pPtr) _InterlockedIncrement(&pPtr->iRefCount); }
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr) { if (pPtr) _InterlockedIncrement(&pPtr->iRefCount); }
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->iRefCount) == 0)
            pPtr->Fn00(1);
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

struct EffectArrayBase
{
    bool BSTArrayBase_InsertUninitialized(const BSTArrayBase::IAllocatorFunctor& arAllocator, void* apData, uint32_t auiCapacity, uint32_t auiIndex, uint32_t auiItemSize); // BSTArrayBase::InsertUninitialized
    uint32_t size;
};

template <class T> class EffectArray : public BSTArrayHeapAllocator, public EffectArrayBase
{
public:
    T* Data() const { return (T*)data; }
};

static inline int CompareEffects(const BSTSmartPointer<ActiveEffect>& arA, const BSTSmartPointer<ActiveEffect>& arB)
{
    if (arA.pPtr && arB.pPtr)
        return arA->Compare(arB.pPtr);
    return 0;
}

class ActiveEffectList
{
public:
    void Insert(ActiveEffect& arEffect);
    EffectArray<BSTSmartPointer<ActiveEffect> > DataA;   // +0x00
    unsigned char ucIterating;                                      // +0x18
};

void ActiveEffectList::Insert(ActiveEffect& arEffect)
{
    BSTSmartPointer<ActiveEffect> spEffect(&arEffect);
    unsigned int uiSize = DataA.size;
    unsigned int uiIndex = 0xFFFFFFFF;
    if (uiSize == 0)
        uiIndex = 0;
    else
    {
        int iLow = 0;
        int iHigh = uiSize - 1;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            unsigned int uiMid = ((iHigh - iLow) >> 1) + iLow;
            int iCompare = CompareEffects(spEffect, DataA.Data()[uiMid]);
            if (iCompare > 0)
                iLow = uiMid + 1;
            else if (iCompare < 0)
                iHigh = uiMid - 1;
            else
                uiIndex = uiMid;
        }
        if (uiIndex == 0xFFFFFFFF)
            uiIndex = iLow;
    }
    if (uiIndex != 0xFFFFFFFF)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kAllocator(&DataA);
        if (DataA.BSTArrayBase_InsertUninitialized(kAllocator, DataA.data, DataA.capacity, uiIndex, sizeof(BSTSmartPointer<ActiveEffect>)))
        {
            BSTSmartPointer<ActiveEffect>* pSlot = &DataA.Data()[uiIndex];
            if (pSlot)
                new (pSlot) BSTSmartPointer<ActiveEffect>(spEffect);
        }
    }
}
}   // namespace ns_ActiveEffectList_Insert

// @f4 0x140c6bdd0  game/magic/MagicTarget.cpp:456
namespace ns_MagicTarget_HasEffectWithKeyword {
class BGSKeyword;
class MagicItem;
class ActiveEffect;
struct Effect;
class EffectItem;

namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

class MagicItemTraversalFunctor {
public:
    MagicItemTraversalFunctor() : result() {}
    virtual ~MagicItemTraversalFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem* effect) = 0;
    union Result {
        void* pointer;
        uint32_t index;
    } result;
};

class MagicItemFindFunctor : public MagicItemTraversalFunctor {
public:
    MagicItemFindFunctor() : currentIndex(0) { result.index = UINT32_MAX; }
    virtual BSContainer::ForEachResult operator()(EffectItem* effect);
    virtual bool Matches(const Effect* effect) const = 0;
private:
    uint32_t currentIndex;
};

class MagicItemFindKeywordFunctor : public MagicItemFindFunctor {
public:
    explicit MagicItemFindKeywordFunctor(const BGSKeyword* keyword) : keyword(keyword) {}
    virtual bool Matches(const Effect* effect) const;
private:
    const BGSKeyword* keyword;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer { T* ptr; };

class FindEffectKeywordOnTargetFunctor : public MagicItemFindKeywordFunctor {
public:
    explicit FindEffectKeywordOnTargetFunctor(const BGSKeyword* keyword)
        : MagicItemFindKeywordFunctor(keyword), magicItem(0) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& activeEffect);
    MagicItem* magicItem;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class Functor> BSContainer::ForEachResult ForEach(Functor& functor);
};

class ActiveEffectList {
public:
    template <class Functor> void ForEach(Functor& functor)
    {
        ++iterationDepth;
        effects.ForEach(functor);
        --iterationDepth;
    }
private:
    BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> effects;
    uint8_t iterationDepth;
};

class MagicTarget {
public:
    struct AddTargetData;
    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData& data);
    virtual TESObjectREFR* GetTargetStatsObject();
    virtual bool MagicTargetIsActor() const;
    virtual bool IsInvulnerable() const;
    virtual void InvalidateCommandedActorEffect(ActiveEffect* effect);
    virtual bool CanAddActiveEffect() = 0;
    virtual ActiveEffectList* GetActiveEffectList() = 0;
    bool HasEffectWithKeyword(const BGSKeyword* keyword, MagicItem** item);
};

// src: PC_PDB_2019 0x140c6bdd0
bool MagicTarget::HasEffectWithKeyword(const BGSKeyword* apKeyword, MagicItem** apSpellOUT)
{
    FindEffectKeywordOnTargetFunctor checkKeyword(apKeyword);
    ActiveEffectList* list = GetActiveEffectList();
    if (list)
        list->ForEach(checkKeyword);
    if (apSpellOUT)
        *apSpellOUT = checkKeyword.magicItem;
    return checkKeyword.result.index < UINT32_MAX;
}
}   // namespace ns_MagicTarget_HasEffectWithKeyword

// @f4 0x140c6c7d0  game/magic/MagicTarget.cpp:891
namespace ns_MagicTarget_UpdateTarget {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable.
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

class BSScrapArrayAllocator {
public:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

extern void BSTArrayBase_ctor(BSTArrayBase* self) throw();
extern void BSTArrayBase_dtor(BSTArrayBase* self) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* self) throw();


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() const throw() {
        T* first;
        if (!size)
            first = 0;
        else
            first = static_cast<T*>(this->data);
        return Iterator(first);
    }
    Iterator end() const throw() {
        T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<T*>(this->data) + size;
        return Iterator(last);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() throw() {
        this->allocator = 0;
        this->data = 0;
        this->capacity = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSScrapArray() throw() {
        if (this->data) {
            BSScrapArrayAllocator_Deallocate(this);
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    void Reserve(uint32_t count) throw() {
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), count, sizeof(T));
    }
};

class TESObjectREFR;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& h) { this->value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

class TESObjectREFR {
public:
    RefHandle GetHandle() throw();
};

class TaskQueueInterface {
public:
    void QueueRemoveActiveEffect(RefHandle ahTarget, ActiveEffect& arEffect) throw();
};
extern TaskQueueInterface* TaskQueueInterface_pInstance;

struct ActiveEffectList {
    BSTArray<ActiveEffect*, BSTArrayHeapAllocator> array;
    unsigned char visitors;
};

class MagicTarget;
struct UpdateTargetFunctor {
    float* pfSecondsElapsed;
    BSScrapArray<ActiveEffect*>* pRemoveEffects;
};
extern int MagicTarget_lambda_52cab948_operator_call(UpdateTargetFunctor* self, ActiveEffect** arpEffect) throw();

class MagicTarget {
public:
    struct SpellDispelData;
    virtual ~MagicTarget();
    virtual void AddTarget();
    virtual TESObjectREFR* GetTargetStatsObject();
    virtual bool IsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual bool CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList();
    SpellDispelData* pPostUpdateDispelList;
    unsigned char ucFlags;
    bool IsActorNoThrow() throw() { return IsActor(); }
    TESObjectREFR* GetTargetStatsObjectNoThrow() throw() { return GetTargetStatsObject(); }
    ActiveEffectList* GetActiveEffectListNoThrow() throw() { return GetActiveEffectList(); }
    void UpdateTarget(float afSecondsElapsed);
private:
    void DispelQueuedSpells() throw();
};

// src: PC_PDB_2019 0x140c6c7d0
void MagicTarget::UpdateTarget(float afSecondsElapsed) {
    if (IsActorNoThrow()) {
        Actor* actor = (Actor*)((char*)this - 0x110);
        if (!actor || !actor->pCurrentProcess)
            return;
    }
    ucFlags |= 1;
    BSScrapArray<ActiveEffect*> removeeffectA;
    removeeffectA.Reserve(32);
    {
        UpdateTargetFunctor functor = {&afSecondsElapsed, &removeeffectA};
        ActiveEffectList* list = GetActiveEffectListNoThrow();
        if (list) {
            ++list->visitors;
            for (BSTArrayIterator<ActiveEffect*> it = list->array.begin(), end = list->array.end(); it != end; ++it)
                if (MagicTarget_lambda_52cab948_operator_call(&functor, &*it) != 1)
                    break;
            --list->visitors;
        }
    }
    for (BSTArrayIterator<ActiveEffect*> it = removeeffectA.begin(), end = removeeffectA.end(); it != end; ++it) {
        ActiveEffect* effect = *it;
        TESObjectREFR* ref = IsActorNoThrow() ? (TESObjectREFR*)((char*)this - 0x110) : 0;
        if (!ref)
            ref = GetTargetStatsObjectNoThrow();
        if (ref) {
            TaskQueueInterface* queue = TaskQueueInterface_pInstance;
            queue->QueueRemoveActiveEffect(ref->GetHandle(), *effect);
        }
    }
    ucFlags &= ~1;
    DispelQueuedSpells();
}
}   // namespace ns_MagicTarget_UpdateTarget

// @f4 0x140c6c9c0  game/magic/MagicTarget.cpp:1013
namespace ns_MagicTarget_StartSpell {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class MagicTarget;
class MagicItem;

// ActiveEffectReferenceEffectController: the hit effects of an active effect.  src: PC_PDB_2019 (32 bytes)
struct ActiveEffectReferenceEffectController {
    void* vtable;
    ActiveEffect* pEffect;
    void* unk10;
    void* unk18;
};

// A magic effect active on a target.  src: PC_PDB_2019 (class ActiveEffect: BSIntrusiveRefCounted at 0x08, uiFlags at 0x84)
class TESBoundObject;
class ActiveEffect {
    friend class MagicTarget;

public:
    virtual ~ActiveEffect();
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    bool IsInactive() const { return ((uiFlags >> 16) & 1) != 0; }

    uint32_t uiRefCount;
    ActiveEffectReferenceEffectController HitEffectController;
    void* PersistentSound;
    uint32_t hCaster;
    NiNode* spSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
    void* pHitEffects;
    MagicItem* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;

protected:
    void UpdateEffect(float afElapsedTimeDelta);
};

// BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>.
class Unknown_EffectPtr {
public:
    Unknown_EffectPtr(const Unknown_EffectPtr& aRhs) : pObject(aRhs.pObject)
    {
        if (aRhs.pObject) {
            aRhs.pObject->IncRefCount();
        }
    }

    ActiveEffect* operator->() const { return pObject; }

    ActiveEffect* pObject;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_EffectPtr* item) : item(item) {}
    Unknown_EffectPtr*& Get() { return item; }
    Unknown_EffectPtr& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_EffectPtr* item;
};

// BSContainer::ForEachResult
enum Unknown_Result {
    kStop = 0,
    kContinue = 1
};

class Unknown_DoneEffectGatherFunctor;

// BSTArrayHeapAllocator and BSTArrayBase constructors.  src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

class Unknown_Array;

// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator> destructor.
// src: f4decomp_symbols.json
void BSTArray_dtor_ActiveEffect(Unknown_Array* array) throw();

// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Array()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
    ~Unknown_Array() { BSTArray_dtor_ActiveEffect(this); }

    Unknown_EffectPtr* Data() const { return static_cast<Unknown_EffectPtr*>(data); }

    Unknown_Iterator begin()
    {
        Unknown_EffectPtr* first = nullptr;
        if (size) {
            first = static_cast<Unknown_EffectPtr*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_EffectPtr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_EffectPtr*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    // BSTArray<BSTSmartPointer<ActiveEffect>>::ForEach<StartSpellHelpers::DoneEffectGatherFunctor>.  src: PC_PDB_2019 0x140c70eb0
    Unknown_Result BSTArray_ForEach_DoneEffectGatherFunctor(Unknown_DoneEffectGatherFunctor& functor);
};

// Gathers effects.  src: PC_PDB_2019 (StartSpellHelpers::EffectGatherFunctor, 24 bytes)
class Unknown_EffectGatherFunctor {
public:
    Unknown_Array Effects;
};

// Gathers the effects that are done.  src: PC_PDB_2019 (StartSpellHelpers::DoneEffectGatherFunctor)
class Unknown_DoneEffectGatherFunctor : public Unknown_EffectGatherFunctor {
};

// Gathers the active effects of one spell.  src: PC_PDB_2019 (StartSpellHelpers::SpellEffectGatherFunctor)
class Unknown_SpellEffectGatherFunctor : public Unknown_EffectGatherFunctor {
public:
    explicit Unknown_SpellEffectGatherFunctor(MagicItem* apSpell) { pSpell = apSpell; }

    MagicItem* pSpell;
};

// The active effects on a target.  src: PC_PDB_2019 ActiveEffectList
class ActiveEffectList {
public:
    void Remove(ActiveEffect& arEffect);

    Unknown_Array DataA;
    uint8_t ucIterating;
};


// src: PC_PDB_2019 TESObjectREFR (formType at 0x1a, parentCell at 0xb8; Actor currentProcess at 0x300)
class Unknown_Ref {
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
    virtual NiNode* Unk460() const;

    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t formType;
    uint8_t unk1b;
    uint32_t unk1c;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    TESObjectCELL* parentCell;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t data_pObjectReference;
    uint64_t unk0e8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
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
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    void* currentProcess;
};

// src: PC_PDB_2019 MagicTarget
class MagicTarget {
public:
    virtual ~MagicTarget();
    virtual void AddTarget();
    virtual Unknown_Ref* GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList();
    virtual void CheckResistance();
    virtual void EffectAdded();
    virtual void EffectRemoved(ActiveEffect* apEffect);

    void StartSpell(MagicItem* apSpell);

    void* pPostUpdateDispelList;
    uint8_t ucFlags;
};

// The player.
extern Unknown_Ref* TESObjectREFR_pPlayerRefr;

struct Unknown_Settings;
extern Unknown_Settings* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

// The value the player check reads at 0x1e0 of the object above.
struct Unknown_Settings {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint32_t unk1e0;
};

// Updates the effects the spell already has on the target once its 3D is loaded; on the player, also removes the
// effects that are done.
// src: PC_PDB_2019 0x140c6c9c0
void MagicTarget::StartSpell(MagicItem* apSpell)
{
    Unknown_Ref* pTarget = GetTargetStatsObject();
    if (pTarget) {
        Unknown_Ref* pActor = pTarget->formType == 0x41 ? pTarget : nullptr;
        if ((!pActor || pActor->currentProcess) && pTarget->Unk460() && pTarget->parentCell && pTarget->parentCell->Get3D()) {
            Unknown_SpellEffectGatherFunctor gatherSpellEffects(apSpell);
            ActiveEffectList* pList = GetActiveEffectList();
            if (pList) {
                ++pList->ucIterating;
                for (auto& effect : pList->DataA) {
                    if (effect.pObject && effect->pSpell == gatherSpellEffects.pSpell && !effect->IsInactive()) {
                        Unknown_Functor functor;
                        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                        functor.allocator = &gatherSpellEffects.Effects;
                        uint32_t index = gatherSpellEffects.Effects.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), gatherSpellEffects.Effects.capacity, sizeof(Unknown_EffectPtr));
                        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                        if (index != (uint32_t)-1) {
                            new (gatherSpellEffects.Effects.Data() + index) Unknown_EffectPtr(effect);
                        }
                    }
                }
                --pList->ucIterating;
            }
            for (uint32_t i = 0; i < gatherSpellEffects.Effects.size; ++i) {
                gatherSpellEffects.Effects.Data()[i]->UpdateEffect(0.0f);
            }
            if (pTarget == TESObjectREFR_pPlayerRefr && BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->unk1e0 > 0) {
                Unknown_DoneEffectGatherFunctor gatherDoneEffects;
                ActiveEffectList* pDoneList = GetActiveEffectList();
                if (pDoneList) {
                    ++pDoneList->ucIterating;
                    pDoneList->DataA.BSTArray_ForEach_DoneEffectGatherFunctor(gatherDoneEffects);
                    --pDoneList->ucIterating;
                }
                for (uint32_t i = 0; i < gatherDoneEffects.Effects.size; ++i) {
                    ActiveEffect* pEffect = gatherDoneEffects.Effects.Data()[i].pObject;
                    if (pEffect) {
                        ActiveEffectList* pEffectList = GetActiveEffectList();
                        if (pEffectList) {
                            EffectRemoved(pEffect);
                            pEffect->OnRemove();
                            pEffectList->Remove(*pEffect);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_MagicTarget_StartSpell

// @f4 0x140c6d2f0  game/magic/MagicTarget.cpp:1704
namespace ns_MagicTarget_FindActiveEffectByID {
template <class T0, class T1> class BSTArray;

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// An active magic effect: its reference count and unique ID only.  src: PC_PDB_2019 (layout)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    void DecRef()
    {
        if (!_InterlockedDecrement(&iRefCount))
            delete this;
    }

    volatile long iRefCount;     // 0x08
    char cPad0C[0x8C - 0x0C];
    unsigned short usUniqueID;   // 0x8C
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A reference to an object that counts its own references; assigning adds the new reference before it lets go of
// the old one.
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRef();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pOld = pPtr;
        T* pNew = arOther.pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }

    T* pPtr;
};

// Keeps the active effect whose unique ID matches and stops the walk there.
class FindActiveEffectByIDFunctor
{
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect>& arspEffect)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (arspEffect.pPtr && arspEffect.pPtr->usUniqueID == usID)
        {
            spEffect = arspEffect;
            eResult = BSContainer::kStop;
        }
        return eResult;
    }

    explicit FindActiveEffectByIDFunctor(unsigned short ausID) : usID(ausID) {}

    unsigned short usID;
    BSTSmartPointer<ActiveEffect> spEffect;
};


template <>
class BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<BSTSmartPointer<ActiveEffect> > iterator;

    iterator begin() { return iterator(size == 0 ? 0 : (BSTSmartPointer<ActiveEffect>*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (BSTSmartPointer<ActiveEffect>*)data + size); }

    // Hands each element to the functor until it stops. The game compiles this template member out of line in the
    // file and the caller's code depends on its body being visible.
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// The list of a magic target's active effects, with a count of the walks in progress.  src: PC_PDB_2019 (layout)
class ActiveEffectList : public BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>
{
public:
    unsigned char ucIterating;   // 0x18
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList();   // +0x38

    ActiveEffect* FindActiveEffectByID(unsigned short ausID);
};

// src: PC_PDB_2019 0x140c6d2f0
// The active effect with a unique ID, or null.
ActiveEffect* MagicTarget::FindActiveEffectByID(unsigned short ausID)
{
    FindActiveEffectByIDFunctor findEffect(ausID);
    ActiveEffectList* pList = GetActiveEffectList();
    if (pList)
    {
        ++pList->ucIterating;
        pList->ForEach(findEffect);
        --pList->ucIterating;
    }
    return findEffect.spEffect.pPtr;
}
}   // namespace ns_MagicTarget_FindActiveEffectByID

// @f4 0x140c6d4f0  game/magic/MagicTarget.cpp:714
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
namespace ns_MagicTarget_CheckAddEffect {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

class Actor;
class TESBoundObject;
class EffectItem;
class EffectSetting;
class MagicItem;
class ActiveEffect;
class ActiveEffectList;
class AlchemyItem;
class BGSKeywordForm;
class TaskQueueInterface;
class TESObjectREFR;

namespace MagicSystem {
    enum CastingSource { };
    enum CastingType { };
    enum SpellType { };
}

namespace EffectArchetypes {
    enum ArchetypeID { };
    bool IsFlagSet(ArchetypeID archetype, unsigned int flag);
}

namespace BSContainer {
    enum ForEachResult { FOREACH_STOP = 0, FOREACH_CONTINUE = 1 };
}

class BGSEntryPoint {
public:
    enum ENTRY_POINT { };
    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* actor, ...);
};

template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy> class BSTSmartPointer;

template<int Bits, int Shift> class BSUntypedPointerHandle;

template<> class BSUntypedPointerHandle<21, 5> {
public:
    unsigned int iBits;
};



template<class T, class H> class BSPointerHandle {
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) { }
    ~BSPointerHandle() { }
    H handle;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESObjectREFRHandle;

template<> class BSPointerHandleManagerInterface<Actor, HandleManager> {
public:
    static ActorHandle GetHandle(Actor* actor);
};

class BGSKeyword {
public:
    enum KeywordType { };
    bool IsType(KeywordType type) const;
};

class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual void vfunc_slot008();
    virtual void vfunc_slot010();
    virtual void vfunc_slot018();
    virtual void vfunc_slot020();
    virtual void vfunc_slot028();
    virtual void vfunc_slot030();
    virtual BGSKeyword* GetDefaultKeyword() const;
    template<class Functor> void ForEachKeyword(Functor& functor) const;
    unsigned __int64 unknown008;
    BGSKeyword** pKeywords;
    unsigned int uiNumKeywords;
    unsigned int unknown01c;
    unsigned __int64 unknown020;
    unsigned __int64 unknown028;
};

class EffectSetting {
public:
    unsigned __int64 unknown000;
    unsigned __int64 SourceFiles_pArray;
    unsigned __int64 unknown010;
    unsigned __int64 unknown018;
    unsigned __int64 unknown020;
    unsigned __int64 strFullName_StringData_pData;
    unsigned __int64 unknown030;
    unsigned __int64 pMenuDispObject;
    BGSKeywordForm unknown040;
    unsigned int data_iFlags;
    unsigned int data_fBaseCost;
    unsigned __int64 data_pAssociatedForm;
    unsigned __int64 data_pAssociatedSkill;
    unsigned __int64 data_pResistVariable;
    unsigned __int64 unknown090;
    unsigned __int64 data_pLight;
    unsigned __int64 unknown0a0;
    unsigned __int64 data_pEffectShader;
    unsigned __int64 data_pEnchantEffect;
    unsigned __int64 unknown0b8;
    unsigned __int64 unknown0c0;
    unsigned __int64 unknown0c8;
    EffectArchetypes::ArchetypeID unknown0d0;
    unsigned int unknown0d4;
    unsigned __int64 data_pPrimaryAV;
    unsigned __int64 data_pProjectileBase;
    unsigned __int64 data_pExplosion;
    unsigned int data_eCastingType;
    unsigned int data_eDelivery;
};

class EffectItem {
public:
    unsigned __int64 unknown000;
    unsigned __int64 unknown008;
    EffectSetting* pEffectSetting;
    // Q14: invented accessors (tested pointer, then field), giving the repeated null test of the setting pointer
    bool Check0f0() const { return pEffectSetting && pEffectSetting->data_eCastingType == 0; }
    bool Check0f4() const { return pEffectSetting && pEffectSetting->data_eDelivery == 0; }
    unsigned __int64 unknown018;
    unsigned __int64 Conditions_pHead;
    float GetFullDuration() const;
    bool Compare(const EffectItem* other) const;
    bool IsHostile();
};

class MagicItem {
public:
    struct Data {
        unsigned int unknown000;
        unsigned char unknown004;
        unsigned char unknown005;
        unsigned short unknown006;
    };
    virtual ~MagicItem();
    virtual void vfunc_slot008();
    virtual void vfunc_slot010();
    virtual void vfunc_slot018();
    virtual void vfunc_slot020();
    virtual void vfunc_slot028();
    virtual void vfunc_slot030();
    virtual void vfunc_slot038();
    virtual void vfunc_slot040();
    virtual void vfunc_slot048();
    virtual void vfunc_slot050();
    virtual void vfunc_slot058();
    virtual void vfunc_slot060();
    virtual void vfunc_slot068();
    virtual void vfunc_slot070();
    virtual void vfunc_slot078();
    virtual void vfunc_slot080();
    virtual void vfunc_slot088();
    virtual void vfunc_slot090();
    virtual void vfunc_slot098();
    virtual void vfunc_slot0a0();
    virtual void vfunc_slot0a8();
    virtual void vfunc_slot0b0();
    virtual void vfunc_slot0b8();
    virtual void vfunc_slot0c0();
    virtual void vfunc_slot0c8();
    virtual void vfunc_slot0d0();
    virtual void vfunc_slot0d8();
    virtual void vfunc_slot0e0();
    virtual void vfunc_slot0e8();
    virtual void vfunc_slot0f0();
    virtual void vfunc_slot0f8();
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
    virtual void unknown190();
    virtual void unknown198();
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
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void unknown270();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void unknown290();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual MagicSystem::SpellType GetSpellType() const;
    virtual void SetCastingType(MagicSystem::CastingType castingType);
    virtual MagicSystem::CastingType GetCastingType() const;
    virtual void SetDelivery();
    virtual void GetDelivery();
    virtual void IsValidDelivery();
    virtual void GetFixedCastDuration();
    virtual void GetRange();
    virtual void IgnoreResistance();
    virtual void IgnoreLOS();
    virtual void IsFood();
    virtual void GetNoAbsorb();
    virtual void GetNoDualCastModifications();
    virtual void GetSkillUsageData();
    virtual void IsPoison();
    virtual void IsMedicine();
    virtual void AdjustCost();
    virtual void GetChargeTime();
    virtual void GetMaxEffectCount();
    virtual void GetAssociatedSkill();
    virtual void IsTwoHanded();
    virtual void GetChunkID();
    virtual void CopyMagicItemData();
    virtual void LoadMagicItemChunk();
    virtual void LoadChunkDataPostProcess();
    virtual const Data* GetData() const;
    virtual Data* GetData();
    virtual unsigned __int64 GetDataSize();
    bool ShouldAdjustEffects() const;
    EffectItem* GetUsageMonitorEffect();
};

class AlchemyItem : public MagicItem {
};

class TESBoundObject {
public:
    unsigned __int64 unknown000;
    unsigned __int64 SourceFiles_pArray;
    unsigned __int64 unknown010;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char unknown01b;
    unsigned int unknown01c;
    unsigned __int64 unknown020;
    unsigned __int64 unknown028;
    unsigned __int64 unknown030;
    unsigned __int64 ObjectTemplate_ItemA_pBuffer;
    unsigned __int64 unknown040;
    unsigned __int64 unknown048;
    unsigned __int64 unknown050;
    unsigned __int64 PreviewTransform_pTransform;
    unsigned __int64 SoundTagComponent;
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    bool WearingObject(TESBoundObject* boundObject, unsigned int* flags) const;
    TESObjectREFRHandle GetHandle();
    unsigned __int64 SourceFiles_pArray;
    unsigned __int64 unknown010;
    unsigned __int64 unknown018;
    unsigned __int64 unknown020;
    unsigned __int64 unknown028;
    unsigned __int64 unknown030;
    unsigned __int64 unknown038;
    unsigned __int64 unknown040;
    unsigned __int64 unknown048;
    unsigned __int64 unknown050;
    unsigned __int64 unknown058;
    unsigned __int64 unknown060;
    unsigned __int64 pSinksA_pBuffer;
    unsigned __int64 unknown070;
    unsigned __int64 unknown078;
    unsigned __int64 pPendingRegistersA_pBuffer;
    unsigned __int64 unknown088;
    unsigned __int64 unknown090;
    unsigned __int64 pPendingUnregistersA_pBuffer;
    unsigned __int64 unknown0a0;
    unsigned __int64 unknown0a8;
    unsigned __int64 unknown0b0;
    unsigned __int64 pParentCell;
    unsigned __int64 unknown0c0;
    unsigned __int64 unknown0c8;
    unsigned __int64 unknown0d0;
    unsigned __int64 unknown0d8;
    unsigned __int64 data_pObjectReference;
    unsigned __int64 unknown0e8;
    unsigned __int64 pLoadedData;
    unsigned __int64 pInventoryList;
    unsigned __int64 spExtraList_pPtr;
    unsigned __int64 unknown108;
};


class MagicTarget {
public:
    struct AddTargetData;
    struct SpellDispelData;
    struct IPostCreationModification {
        virtual ~IPostCreationModification();
        virtual void unknown008(ActiveEffect* effect);
    };
    struct ResultsCollector;
    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData& data);
    virtual TESObjectREFR* GetTargetStatsObject();
    virtual bool MagicTargetIsActor();
    virtual bool IsInvulnerable() const;
    virtual void InvalidateCommandedActorEffect(ActiveEffect* effect);
    virtual bool CanAddActiveEffect() const;
    virtual ActiveEffectList* GetActiveEffectList();
    virtual float CheckResistance(const MagicItem* spell, EffectItem* effectItem, TESBoundObject* source) const;
    virtual void EffectAdded(ActiveEffect* effect);
    virtual void EffectRemoved(ActiveEffect* effect);
    virtual void EffectActiveStatusChanged(ActiveEffect* effect);
    virtual bool CheckAbsorb(Actor* actor, MagicItem* spell, const EffectItem* effectItem);
    bool CheckAddEffect(const AddTargetData& data);
    bool IsAddicted(AlchemyItem* item);
    void Dispel(const MagicItem* spell, ActorHandle caster, const TESBoundObject* source, const EffectItem* effectItem, MagicSystem::CastingSource castingSource);
    SpellDispelData* pPostUpdateDispelList;
    unsigned char ucFlags;
    unsigned char unknown011;
    unsigned short unknown012;
    unsigned int unknown014;
};

class Actor : public TESObjectREFR, public MagicTarget {
};

namespace ActiveEffectFactory {
    struct CheckTargetArgs {
        MagicTarget* pTarget;
        Actor* pCaster;
        float fMagnitude;
        EffectSetting* pEffectSetting;
        MagicItem* pSpell;
        bool bDualCast;
        unsigned char unknown029;
        unsigned short unknown02a;
        int eFailReason;
        CheckTargetArgs() : pTarget(0), pCaster(0), fMagnitude(1.0f), pEffectSetting(0), pSpell(0), bDualCast(false), eFailReason(0)
        {
        }
        CheckTargetArgs(MagicTarget* target, Actor* caster, float magnitude, EffectSetting* setting, MagicItem* spell)
            : pTarget(target), pCaster(caster), fMagnitude(magnitude), pEffectSetting(setting), pSpell(spell), bDualCast(false), eFailReason(0)
        {
        }
    };
    ActiveEffect* Activate(Actor* caster, MagicSystem::CastingSource castingSource, MagicItem* spell, EffectItem* effectItem, TESBoundObject* source, bool flag);
    void ReportAddTargetFailure(const CheckTargetArgs& args);
}

struct MagicTarget::AddTargetData {
    Actor* pCaster;
    MagicItem* pSpell;
    EffectItem* pEffectItem;
    TESBoundObject* pSource;
    IPostCreationModification* pCallback;
    ResultsCollector* pResultsCollector;
    NiPoint3 ExplosionLocation;
    float fMagnitude;
    MagicSystem::CastingSource eCastingSource;
    bool bAreaTarget;
    bool bDualCast;
    bool CheckAddEffect(ActiveEffectFactory::CheckTargetArgs& args, float magnitude) const;
};

class ActiveEffect : public BSIntrusiveRefCounted {
public:
    virtual ~ActiveEffect();
    virtual void AdjustForPerks(Actor* caster, MagicTarget* target);
    virtual void vfunc_slot010();
    virtual void vfunc_slot018();
    virtual void vfunc_slot020();
    virtual void vfunc_slot028();
    virtual void vfunc_slot030();
    virtual void vfunc_slot038();
    virtual void vfunc_slot040();
    virtual void vfunc_slot048();
    virtual void vfunc_slot050();
    virtual void vfunc_slot058();
    virtual void vfunc_slot060();
    virtual void vfunc_slot068();
    virtual void vfunc_slot070();
    virtual void vfunc_slot078();
    virtual void vfunc_slot080();
    virtual void vfunc_slot088();
    virtual void vfunc_slot090();
    virtual void vfunc_slot098();
    virtual bool vfunc_slot0a0();
    unsigned int unknown00c;
    unsigned __int64 unknown010;
    unsigned __int64 HitEffectController_pEffect;
    unsigned __int64 unknown020;
    unsigned __int64 unknown028;
    unsigned __int64 unknown030;
    unsigned __int64 unknown038;
    unsigned __int64 spSourceNode_m_pObject;
    const MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
    unsigned __int64 pHitEffects;
    unsigned __int64 pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    unsigned int uiFlags;
    unsigned __int64 unknown088;
    MagicSystem::CastingSource eCastingSource;
    float GetMagnitude() const;
    EffectSetting* QEffectSetting() const;
    void SetExplosionLocation(const NiPoint3& location);
    void Adjust(float magnitude, bool flag);
    bool IsCaster(const Actor* actor) const;
    void Restart();
    bool HasKeyword(const BGSKeyword* keyword) const;
    void Dispel(bool force);
    template<class T> void ResetMagnitude(float magnitude, Actor* caster, T* callback);
};

template<> class BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer() : pPtr(0) { }
    BSTSmartPointer(ActiveEffect* ptr) : pPtr(ptr) { if (pPtr) Acquire(pPtr); }
    ~BSTSmartPointer() { if (pPtr) Release(pPtr); }
    static void Acquire(ActiveEffect* apPtr) { _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount)); }
    static void Release(ActiveEffect* apPtr) { if (apPtr->DecRef() == 0) delete apPtr; }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        ActiveEffect* pNew = arOther.pPtr;
        if (pNew != pPtr) {
            ActiveEffect* pOld = pPtr;
            if (pNew)
                Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                Release(pOld);
        }
        return *this;
    }
    ActiveEffect* operator->() const { return pPtr; }
    operator ActiveEffect*() const { return pPtr; }
    ActiveEffect* pPtr;
};

typedef BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> ActiveEffectPtr;

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator : public BSTArrayIteratorBase {
        T* p;
        iterator(T* ap) : p(ap) {}
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
        T& operator*() const { return *p; }
    };
    iterator begin() { return iterator(size == 0 ? 0 : reinterpret_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : reinterpret_cast<T*>(data) + size); }
    // Q14: the container walk's body, visible in the unit so the functor's address is seen not to escape
    template<class Functor> BSContainer::ForEachResult ForEach(Functor& functor)
    {
        for (iterator it = begin(), last = end(); it != last; ++it) {
            BSContainer::ForEachResult eResult = functor(*it);
            if (eResult != BSContainer::FOREACH_CONTINUE)
                return eResult;
        }
        return BSContainer::FOREACH_CONTINUE;
    }
};

class ActiveEffectList : public BSTArray<ActiveEffectPtr, BSTArrayHeapAllocator> {
public:
    unsigned char ucIterating;
};

class TaskQueueInterface {
public:
    void QueueAddActiveEffect(TESObjectREFRHandle handle, ActiveEffect& effect);
    unsigned __int64 pQueue;
    unsigned __int64 pSecondaryQueue;
    unsigned __int64 pActiveQueue;
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;

class KeywordDispelFunctor {
public:
    KeywordDispelFunctor(ActiveEffect* effect) : spEffect(effect), pKeyword(0) { }
    // Q14: stand-in for the functor's own bodies (same unit), reading what the real ones read
    void operator()(BGSKeyword* apKeyword)
    {
        if (spEffect->pTarget) {
            pKeyword = apKeyword;
            ActiveEffectList* pList = spEffect->pTarget->GetActiveEffectList();
            if (pList) {
                ++pList->ucIterating;
                pList->ForEach(*this);
                --pList->ucIterating;
            }
        }
    }
    BSContainer::ForEachResult operator()(const ActiveEffectPtr& arEffect)
    {
        if (arEffect.pPtr != spEffect.pPtr && arEffect->HasKeyword(pKeyword))
            arEffect->Dispel(true);
        return BSContainer::FOREACH_CONTINUE;
    }
    ActiveEffectPtr spEffect;
    BGSKeyword* pKeyword;
};

// Q14: stand-in for the keyword walk (same unit), reading what the real one reads
template<class Functor> inline void BGSKeywordForm::ForEachKeyword(Functor& functor) const
{
    for (unsigned int i = 0; i < uiNumKeywords; ++i) {
        BGSKeyword* pKeyword = pKeywords[i];
        if (pKeyword && pKeyword->IsType((BGSKeyword::KeywordType)0x12))
            functor(pKeyword);
    }
    BGSKeyword* pDefault = GetDefaultKeyword();
    if (pDefault && pDefault->IsType((BGSKeyword::KeywordType)0x12))
        functor(pDefault);
}

namespace {
    struct HasSameUsageEffect {
        // Q14: stand-in for the functor's own body (same unit), reading what the real one reads
        HasSameUsageEffect(EffectItem* apEntry) : entry(apEntry), found() { }
        BSContainer::ForEachResult operator()(const ActiveEffectPtr& arEffect)
        {
            if (arEffect && arEffect->pEffect == entry) {
                found = arEffect;
                return BSContainer::FOREACH_STOP;
            }
            return BSContainer::FOREACH_CONTINUE;
        }
        EffectItem* entry;
        ActiveEffectPtr found;
    };
    struct ResetElapsedTimeMatchingEffects {
        const MagicTarget::AddTargetData* pData;
        float fMagnitude;
        bool bFound;
        BSContainer::ForEachResult operator()(const ActiveEffectPtr& arEffect);
    };

    // Q14: stand-in for the functor's own body (same unit), reading what the real one reads
    inline BSContainer::ForEachResult ResetElapsedTimeMatchingEffects::operator()(const ActiveEffectPtr& arEffect)
    {
        if (arEffect && ((arEffect->uiFlags >> 18) & 1) == 0 && arEffect->pSpell == pData->pSpell) {
            if (!arEffect->vfunc_slot0a0() || (pData->eCastingSource == arEffect->eCastingSource && pData->pSource == arEffect->pSource)) {
                if (!pData->pCaster || arEffect->IsCaster(pData->pCaster)) {
                    if (!pData->pEffectItem->Compare(arEffect->pEffect)) {
                        arEffect->Restart();
                        bFound = true;
                        if ((arEffect->QEffectSetting()->data_iFlags >> 5) & 1)
                            arEffect->ResetMagnitude(fMagnitude, pData->pCaster, pData->pCallback);
                    }
                }
            }
        }
        return BSContainer::FOREACH_CONTINUE;
    }

    float CalcEffectiveMagnitude(EffectItem* effectItem);
}

// src: PC_PDB_2019 0x140c6d4f0
bool MagicTarget::CheckAddEffect(const AddTargetData& arData)
{
    bool bResult = false;
    float fMagnitude;
    if (arData.pSpell->ShouldAdjustEffects())
        fMagnitude = CheckResistance(arData.pSpell, arData.pEffectItem, arData.pSource);
    else
        fMagnitude = 1.0f;

    ActiveEffectFactory::CheckTargetArgs args;
    args.pTarget = this;
    args.pCaster = arData.pCaster;
    EffectSetting* pSetting = arData.pEffectItem ? arData.pEffectItem->pEffectSetting : 0;
    args.pEffectSetting = pSetting;
    args.pSpell = arData.pSpell;
    args.fMagnitude = arData.fMagnitude;
    args.bDualCast = arData.bDualCast;

    if (!arData.CheckAddEffect(args, fMagnitude))
        goto fail;

    EffectItem* pUsageEffect = arData.pSpell->GetUsageMonitorEffect();
    if (arData.pEffectItem == pUsageEffect) {
        if (arData.pSpell->GetSpellType() == ::MagicSystem::POTION && IsAddicted(static_cast<AlchemyItem*>(arData.pSpell)))
            goto fail;
        HasSameUsageEffect visitor(pUsageEffect);
        ActiveEffectList* pList = GetActiveEffectList();
        if (pList) {
            ++pList->ucIterating;
            pList->ForEach(visitor);
            --pList->ucIterating;
            if (visitor.found) {
                visitor.found->fMagnitude = visitor.found->GetMagnitude() + CalcEffectiveMagnitude(arData.pEffectItem);
                visitor.found->fElapsedSeconds = 0.0f;
                bResult = true;
                goto done;
            }
        }
    }

    float fnewduration = 0.0f;
    MagicSystem::SpellType eSpellType = arData.pSpell->GetSpellType();
    if ((eSpellType == ::MagicSystem::ADDICTION || eSpellType == ::MagicSystem::POTION) && MagicTargetIsActor()) {
        Actor* pActor = static_cast<Actor*>(this);
        if (pActor && arData.pEffectItem) {
            fnewduration = arData.pEffectItem->GetFullDuration();
            BGSEntryPoint::ENTRY_POINT eEntryPoint = eSpellType != (MagicSystem::SpellType)10 ? (BGSEntryPoint::ENTRY_POINT)13 : (BGSEntryPoint::ENTRY_POINT)12;
            if (eEntryPoint == ::BGSEntryPoint::MODIFY_ADDICTION_DURATION || !arData.pEffectItem->IsHostile())
                BGSEntryPoint::HandleEntryPoint(eEntryPoint, pActor, &fnewduration);
        }
    }

    bool bDispel = arData.pEffectItem ? !EffectArchetypes::IsFlagSet(arData.pEffectItem->pEffectSetting->unknown0d0, 0x10) : false;

    bool bWorn;
    if (arData.pSource && arData.pEffectItem && eSpellType == ::MagicSystem::ENCHANTMENT && arData.pEffectItem->Check0f0() && arData.pEffectItem->Check0f4() && (arData.pSource->cFormType == 0x2d || GetTargetStatsObject()->WearingObject(arData.pSource, 0)))
        bWorn = true;
    else
        bWorn = false;

    if (!bWorn && (arData.pSpell->GetCastingType() == ::MagicSystem::CONCENTRATION || (arData.pSpell->GetSpellType() == ::MagicSystem::ENCHANTMENT && (arData.pSpell->GetData()->unknown004 & 4)))) {
        ResetElapsedTimeMatchingEffects visitor;
        visitor.pData = &arData;
        visitor.fMagnitude = fMagnitude;
        visitor.bFound = false;
        ActiveEffectList* pList = GetActiveEffectList();
        if (pList) {
            ++pList->ucIterating;
            pList->ForEach(visitor);
            --pList->ucIterating;
        }
        if (visitor.bFound) {
            bResult = true;
            goto done;
        }
    } else if (bDispel) {
        Dispel(arData.pSpell, BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(arData.pCaster), arData.pSource, arData.pEffectItem, (MagicSystem::CastingSource)4);
    }

    if (!CanAddActiveEffect())
        goto fail;

    MagicTarget* pTarget = this;
    if (arData.pEffectItem && EffectArchetypes::IsFlagSet(arData.pEffectItem->pEffectSetting->unknown0d0, 0x200)) {
        if (arData.pCaster)
            pTarget = arData.pCaster;
    }

    ActiveEffect* pEffect = ActiveEffectFactory::Activate(arData.pCaster, arData.eCastingSource, arData.pSpell, arData.pEffectItem, arData.pSource, bWorn);
    if (!pEffect)
        goto fail;
    {
    ActiveEffectPtr spEffect = pEffect;
    pEffect->SetExplosionLocation(arData.ExplosionLocation);
    if (arData.pCallback)
        arData.pCallback->unknown008(pEffect);
    pEffect->pTarget = pTarget;
    pEffect->Adjust(fMagnitude, false);
    pEffect->AdjustForPerks(arData.pCaster, this);

    EffectSetting* pEffectSetting = pEffect->QEffectSetting();
    bool bFlag = ((pEffectSetting->data_iFlags >> 8) & 1) != 0;
    if (bFlag) {
        KeywordDispelFunctor dispelEffects(pEffect);
        pEffect->QEffectSetting()->unknown040.ForEachKeyword(dispelEffects);
    }

    TESObjectREFR* pRef = 0;
    if (MagicTargetIsActor())
        pRef = static_cast<Actor*>(this);
    if (!pRef)
        pRef = GetTargetStatsObject();
    if (pRef) {
        TaskQueueInterface* pQueue = TaskQueueInterface_pInstance;
        pQueue->QueueAddActiveEffect(pRef->GetHandle(), *pEffect);
    }
    bResult = true;
    goto done;
    }
fail:
    ActiveEffectFactory::ReportAddTargetFailure(args);
done:
    return bResult;
}
}   // namespace ns_MagicTarget_CheckAddEffect
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
