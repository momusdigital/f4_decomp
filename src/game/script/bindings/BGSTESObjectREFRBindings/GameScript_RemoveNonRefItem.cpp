#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include <math.h>
#include <new>
#include "AIProcess.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSAutoLockReadLockPolicy.h"

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }
namespace BSScript
{
class IVirtualMachine;
class ErrorLogger
{
public:
    enum Severity { ERR_ERROR = 2 };
};
}

class TESForm;
class TESBoundObject;
class TESObjectREFR;
class Actor;
class BGSKeyword;
class BGSComponent;
class TESContainer;
class NiPoint3;

// enumerator names not in the PDB facts used here; the values are the game's
enum ITEM_REMOVE_REASON {};

enum ENUM_FORM_ID
{
    kAnyForm = 0,
    kKeyword = 4,
    kComponent = 8,
    kMisc = 0x23,
    kLeveledItem = 0x38,
    kActorReference = 0x41,
    kFormList = 0x5e
};

template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};


// src: PC_PDB_2019 BSTArrayIterator<T> (bscore/bstarray.h:963)
// proven body, kept copy 0x1400ad540 / 0x1400ad600
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    explicit BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return const_cast<T&>(BSTArrayConstIterator<T>::operator*()); }
    BSTArrayIterator& operator++() { BSTArrayConstIterator<T>::operator++(); return *this; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    typedef BSTArrayConstIterator<T> const_iterator;

#if defined(BSTARRAY_SPECIAL_MEMBERS)
    BSTArray() {}                                                           // 0x1400a7da0
    explicit BSTArray(uint32_t aiReserveSize) { InitialReserve(aiReserveSize); }   // 0x1400a7ca0
    ~BSTArray() { Clear(true); }                                            // 0x1400aaba0, 0x1400aaea0
#endif

    T& operator[](uint32_t aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }               // 0x1400ad280
    const T& operator[](uint32_t aiIndex) const { return this->QBuffer()[aiIndex]; }   // 0x1400ad290

    bool empty() const { return size == 0; }   // unproven name; begin / end need the test
    iterator begin() { return iterator(empty() ? 0 : static_cast<T*>(this->QBuffer())); }             // 0x14007c720
    iterator end() { return iterator(empty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }        // 0x14007c740
    const_iterator begin() const { return const_iterator(empty() ? 0 : this->QBuffer()); }
    const_iterator end() const { return const_iterator(empty() ? 0 : this->QBuffer() + size); }

    T& GetLast() { return (*this)[size - 1]; }                                                          // 0x14028a240

    uint32_t Add(const T& aValue)                                                                       // 0x1400b09c0
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (&(*this)[uiIndex]) T(aValue);
        return uiIndex;
    }

    uint32_t Add(T&& amValue)                                                                           // 0x140126580
    {
        uint32_t uiIndex = AddUninitialized();
        new (&(*this)[uiIndex]) T(static_cast<T&&>(amValue));   // no test of the index in this overload
        return uiIndex;
    }

    template <class A0>
    uint32_t Add(A0 aP0)                                                                                // 0x14005cea0
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (&(*this)[uiIndex]) T(aP0);
        return uiIndex;
    }

    template <class A0, class A1>
    uint32_t Add(A0 aP0, A1 aP1)                                                                        // 0x140047b10
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (&(*this)[uiIndex]) T(aP0, aP1);
        return uiIndex;
    }

    uint32_t AddN(const T& aValue, uint32_t aiHowMany)                                                  // 0x1400357e0
    {
        uint32_t uiFirst = size;
        if (!SetAllocSize(size + aiHowMany))
            return 0xFFFFFFFF;
        ConstructItems<const T&>(size, aiHowMany, aValue);
        size += aiHowMany;
        return uiFirst;
    }

    bool Insert(uint32_t aiIndex, const T& aValue)                                                      // 0x140024230
    {
        bool bResult = InsertUninitialized(aiIndex);
        if (bResult)
            new (&(*this)[aiIndex]) T(aValue);
        return bResult;
    }

    void Remove(uint32_t aiIndex, uint32_t aiHowMany)                                                   // 0x140074e10
    {
        if (aiHowMany == size) {
            Clear(false);
        } else {
            DestructItems(aiIndex, aiHowMany);
            MoveItems(aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany);
            size -= aiHowMany;
        }
    }

    iterator RemoveAt(iterator aWhere)                                                                  // 0x140074e70
    {
        uint32_t uiIndex = GetIndex(aWhere);
        Remove(uiIndex, 1);
        return iterator(empty() ? 0 : &(*this)[uiIndex]);
    }

    void RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)                                               // 0x1400b4f40
    {
        uint32_t uiAfter = size - aiIndex - aiHowMany;
        uint32_t uiMove = uiAfter < aiHowMany ? uiAfter : aiHowMany;
        DestructItems(aiIndex, aiHowMany);   // after the count is taken: 0x14003af80 (BSFixedString) needs this order
        MoveItems(aiIndex, size - uiMove, uiMove);
        size -= aiHowMany;
    }

    iterator RemoveFast(iterator aWhere)                                                                // 0x1400b50f0
    {
        uint32_t uiIndex = GetIndex(aWhere);
        RemoveFast(uiIndex, 1);
        return iterator(empty() ? 0 : &(*this)[uiIndex]);
    }

    // unproven: kept copies 0x14015f8e0 / 0x140845e60 not checked (their element types are not modelled)
    void RemoveLast()
    {
        DestructItems(size - 1, 1);
        --size;
    }

    void Swap(uint32_t aiIndex1, uint32_t aiIndex2)                                                     // 0x140014970
    {
        T& rItem1 = (*this)[aiIndex1];
        T& rItem2 = (*this)[aiIndex2];
        T temp(rItem1);
        rItem1 = rItem2;
        rItem2 = temp;
    }

    void Clear(bool abFreeMemory)                                                                       // 0x1400b17b0
    {
        if (this->QBuffer()) {
            DestructItems(0, size);
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    bool SetSize(uint32_t aiNewSize)                                                                    // 0x1400b6140, 0x14002aa30
    {
        bool bResult = true;
        if (aiNewSize == 0) {
            Clear(false);
        } else if (aiNewSize == size) {
            bResult = true;   // fitted: without this assignment the equal-size path is merged differently
        } else if (aiNewSize > this->QAllocSize()) {
            if (this->QAllocSize() == 0)
                bResult = this->Allocate(aiNewSize, sizeof(T));
            else
                bResult = this->Reallocate(aiNewSize, size, 0, 0, sizeof(T));
            if (bResult)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            DestructItems(aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
        if (bResult)
            size = aiNewSize;
        return bResult;
    }

    uint32_t QAllocSize() const { return Allocator::QAllocSize(); }                                     // 0x1400b3830

    bool SetAllocSize(uint32_t aiNewSize)                                                               // 0x1400b5920
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), aiNewSize, sizeof(T));
    }


// The members below are private in the game (their decorated names say so): callers use Add / Insert / SetSize /
// Clear / Remove..., never these.  A probe that has to reach one defines BSTARRAY_PROVEN_ACCESS as public.
#if !defined(BSTARRAY_PROVEN_ACCESS)
#define BSTARRAY_PROVEN_ACCESS private
#endif
BSTARRAY_PROVEN_ACCESS:
    uint32_t AddUninitialized()                                                                         // 0x1400b1470
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
    }

    bool InsertUninitialized(uint32_t aiIndex)                                                          // 0x1400242e0
    {
        return BSTArrayBase::InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QBuffer(), this->QAllocSize(), aiIndex, sizeof(T));
    }

    bool InitialReserve(uint32_t aiReserveSize)                                                         // 0x1400b3270
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), aiReserveSize, sizeof(T));
    }

    bool InitialSetup(uint32_t aiReserveSize, uint32_t aiInitialSize)                                  // 0x140014770
    {
        size = 0;
        bool bResult = InitialReserve(aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize);
        if (bResult && aiInitialSize != 0) {
            ConstructDefaultItems(0, aiInitialSize);
            size = aiInitialSize;
        }
        return bResult;
    }

    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)                         // 0x140024550
    {
        BSTArrayBase::MoveItems(this->QBuffer(), aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }

    uint32_t GetIndex(iterator aWhere) { return static_cast<uint32_t>(&*aWhere - static_cast<T*>(this->QBuffer())); }   // 0x140074b70

    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)                                         // 0x1400b2c20
    {
        T* pItem = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            pItem->~T();
            ++pItem;
        }
    }

    void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)                                 // 0x1400b24f0
    {
        T* pItem = this->QBuffer() + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            new (pItem) T;
            ++pItem;
        }
    }

    template <class A0>
    void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, A0 aP0)                                // 0x1400a4820 (A0 = const float&)
    {
        T* pItem = this->QBuffer() + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            new (pItem) T(aP0);
            ++pItem;
        }
    }
};


template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
};

template <int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator() : uiAllocSize(0), bLocal(1) {}
    ~BSTSmallArrayHeapAllocator() {}

    void* QBuffer() { return bLocal ? cLocalBuffer : pBuffer; }
    const void* QBuffer() const { return bLocal ? cLocalBuffer : pBuffer; }
    uint32_t QAllocSize() const { return uiAllocSize; }

    bool Allocate(uint32_t count, uint32_t itemSize);
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

    uint32_t uiAllocSize : 31;
    uint32_t bLocal : 1;
    union
    {
        void* pBuffer;
        char cLocalBuffer[N];
    };
};

template <class T, int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase
{
public:
    typedef BSTSmallArrayHeapAllocator<N * sizeof(T)> Allocator;
    BSTSmallArray() {}
    // body as the kept copies 0x140515730 / 0x140516970 (Clear(true): buffer test, Deallocate, size = 0)
    ~BSTSmallArray()
    {
        if (this->QBuffer())
        {
            BSTSmallArrayHeapAllocatorCore::Deallocate();
            this->size = 0;
        }
    }

    T* data_ptr() { return static_cast<T*>(this->QBuffer()); }

    uint32_t AddInline(const T& arItem)
    {
        uint32_t idx;
        {
            BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
            idx = this->AddUninitialized(kFunctor, this->QAllocSize(), sizeof(T));
        }
        if (idx != 0xFFFFFFFFu)
        {
            T* pSlot = data_ptr() + idx;
            if (pSlot)
                *pSlot = arItem;
        }
        return idx;
    }
};

struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf05();
    virtual void vf06();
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
    virtual bool IsBoundObject() const; // slot 46 (+0x170)

    char pad08[0x0c];
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    char pad1B[5];
};

class TESBoundObject : public TESForm {};
class BGSKeyword : public TESForm {};
class BGSComponent : public TESForm {};

class BGSListForm : public TESForm
{
public:
    // proven body, kept copy 0x140225750
    template <class Func>
    void ForEachInList(const Func& arFunc)
    {
        for (BSTArray<TESForm*, BSTArrayHeapAllocator>::iterator it = arrayOfForms.begin(), itEnd = arrayOfForms.end(); it != itEnd; ++it)
        {
            if (arFunc(*it) == BSContainer::kStop)
                break;
        }
    }

    BSTArray<TESForm*, BSTArrayHeapAllocator> arrayOfForms; // +0x20: data(+0x20), cap(+0x28), size(+0x30)
};

namespace BGSTypedFormValuePair
{
union SharedVal
{
    unsigned int i;
    float f;
};
typedef BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator> FormValues;
unsigned int GetFormValue(FormValues*, const TESForm*);
}

class TESObjectMISC : public TESBoundObject
{
public:
    char pad20[0x138];
    BGSTypedFormValuePair::FormValues* components;
};

class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();
    TESBoundObject* object;
    void* stacks;
};

class BGSInventoryList
{
public:
    char pad00[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> data; // +0x58: items(+0x58), cap(+0x60), size(+0x68)
    char pad70[0x08];
    BSReadWriteLock lock;
};

class TESObjectREFR : public TESForm
{
public:
    struct RemoveItemData
    {
        // proven body, kept copy 0x140236510 (destructor 0x14023aac0)
        RemoveItemData(TESBoundObject* apObject, int aiNumber, ITEM_REMOVE_REASON aeReason, unsigned int auiStackID,
                       TESObjectREFR* apOtherCont, const NiPoint3* apDropLoc, const NiPoint3* apRotate)
            : pObject(apObject)
            , iCount(aiNumber)
            , eReason(aeReason)
            , pMoveToRef(apOtherCont)
            , pDropLoc(apDropLoc)
            , pRotate(apRotate)
        {
            if (auiStackID != 0xFFFFFFFFu)
            {
                StackDataA.AddInline(auiStackID);
            }
        }

        BSTSmallArray<unsigned int, 4> StackDataA; // +0x00 (size 0x20)
        TESBoundObject* pObject;                   // +0x20
        int iCount;                                // +0x28
        ITEM_REMOVE_REASON eReason;                // +0x2c
        TESObjectREFR* pMoveToRef;                 // +0x30
        const NiPoint3* pDropLoc;                  // +0x38
        const NiPoint3* pRotate;                   // +0x40
    };

    struct FindLeveledItemObjectFunctor
    {

        BSContainer::ForEachResult operator()(const BGSInventoryItem&);

        unsigned int iLevItemFormID;
        TESBoundObject* pFoundObj;
        const BGSInventoryItem* pCurrentItem;
        unsigned int uiStackID;
        unsigned int uiCount;
    };

    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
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
    virtual void vf76();
    virtual void vf77();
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
    virtual ObjectRefHandle RemoveItem(RemoveItemData& arData); // slot 109 (+0x368)
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void RemoveEquipmentEffects(TESBoundObject* apObj, bool abFlag); // slot 114 (+0x390)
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
    virtual void vf139();
    virtual void* Get3D(); // slot 140 (+0x460)

    void GetComponentItems(BGSComponent*, BSScrapArray<TESForm*>&) const;
    unsigned int GetKeywordItemCount(const BGSKeyword*, ENUM_FORM_ID, bool, BSScrapArray<TESForm*>*) const;
    bool WearingObject(TESBoundObject*, unsigned int*) const;

    char pad20[0xd8];
    BGSInventoryList* pInventoryList; // +0xf8
    char pad100[0x10];
};

class MagicTarget
{
public:
    void Dispel(TESBoundObject*, bool);
    char pad00[0x18];
};

class Actor : public TESObjectREFR, public MagicTarget
{
public:
    void ReDressIfNeeded(bool abForce);
    char pad128[0x1d8];
    AIProcess* pCurrentProcess; // +0x300
};

namespace ActorUtils
{
bool ShouldRedressForObject(const Actor&, const TESBoundObject&);
}

class PlayerCharacter
{
public:
    class ScopedInventoryChangeMessageContext
    {
    public:
        ScopedInventoryChangeMessageContext(bool, bool);
        ~ScopedInventoryChangeMessageContext();
    private:
        bool previousContext[2];
    };
};

// Closure layout of the same-unit lambda passed to TESContainer::ForEachContainerObject (PC_PDB_2019 0x14141d440,
// parameter type is a lambda): the scratch item and the functor, both captured by reference.
struct LeveledItemVisitor
{
    BGSInventoryItem* scratchItem;
    TESObjectREFR::FindLeveledItemObjectFunctor* visitor;
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);

// TESObjectREFR::HasContainer (PC_PDB_2019 0x1404011f0); the shared map does not bind the member name
TESContainer* TESObjectREFR_HasContainer(TESObjectREFR*);
void TESContainer_ForEachContainerObject_lambda_d20464cd(TESContainer*, const LeveledItemVisitor&);
bool TESObjectREFR_IsCellLoaded(TESObjectREFR*);
extern Actor* TESObjectREFR_pPlayerRefr;
extern const char str_does_not_contain_valid_inventory_objects[];

namespace GameScript
{
void LogFormError(const TESForm*, const char*, BSScript::IVirtualMachine*,
                  unsigned int, BSScript::ErrorLogger::Severity);

namespace
{
unsigned int GetItemCount(TESObjectREFR*, TESForm*, bool,
                          BSScript::IVirtualMachine*, unsigned int);

// src: PC_PDB_2019 0x1413fcb30
void RemoveNonRefItem(TESObjectREFR* apContainer, TESForm* apItem,
                      unsigned int auiCount, bool abSilent,
                      TESObjectREFR* apDestContainer, bool abRemoveByComponent,
                      unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
{
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(abSilent, false);
    BSScrapArray<TESForm*> scrapRemoveA;
    BSScrapArray<const BGSComponent*> scrapComponents;

    TESBoundObject* pBoundObj = 0;
    if (apItem->IsBoundObject())
    {
        pBoundObj = static_cast<TESBoundObject*>(apItem);
    }
    else if (apItem->cFormType == kLeveledItem && apContainer)
    {
        TESObjectREFR::FindLeveledItemObjectFunctor findIt;
        findIt.pFoundObj = 0;
        findIt.pCurrentItem = 0;
        findIt.uiStackID = 0xFFFFFFFFu;
        findIt.uiCount = 0;
        findIt.iLevItemFormID = apItem->iFormID;

        BGSInventoryList* pInv = apContainer->pInventoryList;
        if (pInv)
        {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(pInv->lock);
            for (BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::iterator pCur = pInv->data.begin(), pEnd = pInv->data.end(); pCur != pEnd; ++pCur)
            {
                if (findIt(*pCur) != static_cast<BSContainer::ForEachResult>(1))
                    break;
            }
        }
        else
        {
            TESContainer* pCont = TESObjectREFR_HasContainer(apContainer);
            if (pCont)
            {
                LeveledItemVisitor kVisitor = { &BGSInventoryItem::GetScratchItem(), &findIt };
                TESContainer_ForEachContainerObject_lambda_d20464cd(pCont, kVisitor);
            }
        }
        pBoundObj = findIt.pFoundObj;
    }

    if (apItem->cFormType == kComponent)
    {
        if (apContainer)
        {
            BGSComponent* pComp = static_cast<BGSComponent*>(apItem);
            apContainer->GetComponentItems(pComp, scrapRemoveA);
            scrapComponents.Add(pComp);
        }
    }
    else if (pBoundObj)
    {
        scrapRemoveA.Add(pBoundObj);
    }
    else if (apItem->cFormType == kKeyword)
    {
        if (apContainer)
            apContainer->GetKeywordItemCount(static_cast<const BGSKeyword*>(apItem), kAnyForm, false, &scrapRemoveA);
    }
    else if (apItem->cFormType == kFormList)
    {
        BGSListForm* pList = static_cast<BGSListForm*>(apItem);
        bool bFound = false;
        pList->ForEachInList([&](TESForm* apForm) -> BSContainer::ForEachResult
        {
            if (apForm)
            {
                if (apForm->cFormType == kKeyword)
                {
                    if (apContainer)
                        apContainer->GetKeywordItemCount(static_cast<const BGSKeyword*>(apForm), kAnyForm, false, &scrapRemoveA);
                    bFound = true;
                }
                else if (apForm->cFormType == kComponent)
                {
                    if (apContainer)
                    {
                        BGSComponent* pComp = static_cast<BGSComponent*>(apForm);
                        apContainer->GetComponentItems(pComp, scrapRemoveA);
                        scrapComponents.Add(pComp);
                    }
                    bFound = true;
                }
                else if (apForm->IsBoundObject())
                {
                    AddUnique<TESForm*, BSScrapArrayAllocator>(scrapRemoveA, apForm);
                    bFound = true;
                }
            }
            return BSContainer::kContinue;
        });
        if (!bFound)
            LogFormError(apItem, str_does_not_contain_valid_inventory_objects, apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
    else
    {
        LogFormError(apItem, "is not a valid inventory item", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }

    unsigned int uiRemaining = auiCount;
    BSScrapArray<TESForm*>::iterator it = scrapRemoveA.begin();
    Actor* pActor = apContainer ? ((apContainer->cFormType == kActorReference) ? static_cast<Actor*>(apContainer) : 0) : 0;

    while (it != scrapRemoveA.end() && uiRemaining)
    {
        TESBoundObject* pItem = static_cast<TESBoundObject*>(*it);
        it = scrapRemoveA.RemoveAt(it);
        if (!pItem)
            continue;

        unsigned int uiToRemove = auiCount;
        if (apContainer)
        {
            if (abRemoveByComponent)
            {
                TESObjectMISC* pMisc = (pItem->cFormType == kMisc) ? static_cast<TESObjectMISC*>(pItem) : 0;
                if (pMisc)
                {
                    int iYield = 0;
                    BGSTypedFormValuePair::FormValues* pVals = pMisc->components;
                    for (const BGSComponent* pComp : scrapComponents)
                    {
                        iYield += static_cast<int>(BGSTypedFormValuePair::GetFormValue(pVals, pComp));
                    }
                    unsigned int uiAvail = GetItemCount(apContainer, pItem, false, apVM, auiStackID) * static_cast<unsigned int>(iYield);
                    unsigned int uiConsume = uiRemaining < uiAvail ? uiRemaining : uiAvail;
                    uiRemaining -= uiConsume;
                    uiToRemove = static_cast<unsigned int>(ceilf(static_cast<float>(uiConsume) / static_cast<float>(iYield)));
                }
                else
                {
                    unsigned int uiAvail = GetItemCount(apContainer, pItem, false, apVM, auiStackID);
                    uiToRemove = uiRemaining < uiAvail ? uiRemaining : uiAvail;
                    uiRemaining -= uiToRemove;
                }
            }
            else
            {
                unsigned int uiAvail = GetItemCount(apContainer, pItem, false, apVM, auiStackID);
                uiToRemove = uiRemaining < uiAvail ? uiRemaining : uiAvail;
                uiRemaining -= uiToRemove;
            }
        }

        if (pActor)
        {
            unsigned int uiequippedStackIdx = 0xFFFFFFFFu;
            bool bWearing = pActor->WearingObject(pItem, &uiequippedStackIdx);
            if (bWearing)
            {
                if (apContainer)
                    apContainer->RemoveEquipmentEffects(pItem, false);
                pActor->Dispel(pItem, true);
            }
            if (uiToRemove)
            {
                TESObjectREFR::RemoveItemData data(pItem, uiToRemove, static_cast<ITEM_REMOVE_REASON>(apDestContainer ? 4 : 0), uiequippedStackIdx, apDestContainer, 0, 0);
                pActor->RemoveItem(data);
                if (pActor != TESObjectREFR_pPlayerRefr && bWearing && pActor->Get3D() && TESObjectREFR_IsCellLoaded(pActor) && pActor->pCurrentProcess && ActorUtils::ShouldRedressForObject(*pActor, *pItem))
                {
                    pActor->ReDressIfNeeded(false);
                }
            }
        }
        else if (uiToRemove && apContainer)
        {
            TESObjectREFR::RemoveItemData data(pItem, uiToRemove, static_cast<ITEM_REMOVE_REASON>(apDestContainer ? 4 : 0), 0xFFFFFFFFu, apDestContainer, 0, 0);
            apContainer->RemoveItem(data);
        }
    }
}
}
}
