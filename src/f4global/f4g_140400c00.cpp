// src: PC_PDB_2019 0x140400c00
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "CHUNK_ID.h"
#include "OBJ_REFR.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}
class BGSKeyword;
class BGSOutfit;
class BGSInventoryItem;
class ContainerItemExtra;
class ContainerObject;
class ExtraDataList;
class ExtraOutfitItem;
class TESBoundObject;
class TESContainer;
class TESLevItem;
class TESLeveledList;
class TESGlobal;
class TESObjectREFR;
class TBO_InstanceData;
struct FORM;
struct FORM_GROUP;
struct INSTANCE_FILTER;
struct LOADED_REF_DATA;
struct TESObjectCELL;
template <class TPairFirst, class TPairSecond> struct BSTTuple;
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}
enum EXTRA_DATA_TYPE
{
    EXTRA_OUTFIT_ITEM = 0x8e
};
enum ENUM_FORM_ID
{
    LVLI_ID = 0x38
};
enum LeveledListAllBelowForce
{
    NEVER = -1,
    DEFAULT = 0,
    ALWAYS = 1,
    SHIFT_UP = 2
};
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int uiRefCount;
};
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }
    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr)
        {
            T* pOld = pPtr;
            pPtr = apPtr;
            RefCountPolicy<T>::Acquire(pPtr);
            RefCountPolicy<T>::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    T* pPtr;
};
template <class T>
class BSTArrayConstIterator;
template <class T, class TAllocator>
class BSTArray;
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;
public:
    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    const T* pCurrent;
};
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    BSTArray(unsigned int aiReserveSize) { InitialReserve(aiReserveSize); }
    ~BSTArray() { Clear(true); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* pSlot = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int uiDone = 0; uiDone < aiCount; ++uiDone, ++pSlot)
            pSlot->~T();
    }
    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), aiReserveSize, sizeof(T));
    }
    template <class TFunctor>
    BSContainer::ForEachResult ForEach(TFunctor& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayConstIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = functor(*iter);
            if (eResult != BSContainer::Continue) break;
        }
        return eResult;
    }
};
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    BSScrapArray(unsigned int aiReserveSize) : BSTArray<T, BSScrapArrayAllocator>(aiReserveSize) {}
};
template <class TPairFirst, class TPairSecond>
struct BSTTuple
{
    TPairFirst First;
    TPairSecond Second;
};
class ContainerItemExtra
{
public:
    ContainerItemExtra();
    ~ContainerItemExtra();
    TESForm* pOwnerForm;
    union
    {
        TESGlobal* pOwnerGlobal;
        int iOwnerRank;
        void* pUnion;
    };
    float fHealthMult;
};
struct INSTANCE_FILTER
{
    INSTANCE_FILTER();
    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    uint8_t unknown007;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int> > KeywordChanceA;
};
struct CALCED_OBJECT
{
    CALCED_OBJECT();
    TESBoundObject* pObject;
    const char* pOverrideName;
    int iCount;
    ContainerItemExtra ItemExtra;
    INSTANCE_FILTER InstanceFilter;
};
class BGSLoadFormBuffer;
class BGSPreviewTransform;
class BGSSaveFormBuffer;
class BGSSoundTagComponent;
class BSFixedString;
class TESFile;
namespace BGSMod
{
    namespace Template
    {
        class Items;
    }
}
template <class TScatterKey, class TScatterValue> struct BSTDefaultScatterTable;
template <class TMapKey, class TMapValue, template <class TScatterTableKey, class TScatterTableValue> class TScatterTable> class BSTHashMap;
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* apFile);
    virtual bool LoadPartial(TESFile* apFile);
    virtual bool LoadEdit(TESFile* apFile);
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool FindInFileFast(TESFile* apFile);
    virtual bool CheckSaveGame(BGSSaveFormBuffer* apBuffer) const;
    virtual void SaveGame(BGSSaveFormBuffer* apBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void Revert(BGSLoadFormBuffer* apBuffer);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(TBO_InstanceData* apPlayable) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool abVal);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abAltered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile* apFile);
    virtual void SavePreviewTransform(CHUNK_ID aChunk);
    virtual void LoadPreviewTransform(TESFile* apFile);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR* IsReference();
    virtual const TESObjectREFR* IsReference() const;
    virtual unsigned int GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const BSFixedString& aSubTag) const;
    virtual void Copy(TESForm* apCopy);
    virtual bool BelongsInGroup(FORM* apGroup, bool abBelong);
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;
    virtual bool SetFormEditorID(const char* apEditorID);
    virtual bool IsParentForm();
    virtual bool IsParentFormTree();
    virtual bool IsFormTypeChild(unsigned char acFormType);
    virtual bool LoopingActivate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
    virtual bool Activate(TESObjectREFR* apActivator, TESObjectREFR* apTarget, TESBoundObject* apObject, int aiArg);
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);
    virtual const char* GetObjectTypeName() const;
    virtual bool QAvailableInGame() const;
    virtual BGSMod::Template::Items* GetObjectTemplate();
    virtual BGSPreviewTransform* GetPreviewTransform();
    virtual BGSSoundTagComponent* GetSoundTagComponent();
    virtual unsigned int GetFilledSlots() const;
    virtual unsigned int GetFilledSlotsImpl() const;
    virtual float GetDesirability(TBO_InstanceData* apData, const TESForm* apForm) const;
    BaseFormComponent* FUN_140154b60(unsigned int auiComponentType);
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    uint8_t unknown01b[0x5];
};
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};
class TESLeveledList : public BaseFormComponent
{
public:
    void CalculateCurrentFormList(unsigned short asLevel, unsigned short asCount, BSScrapArray<CALCED_OBJECT>& arOutCont,
                                  LeveledListAllBelowForce aeAllBelowForce, bool abClampToPlayer, INSTANCE_FILTER* apInstanceFilter,
                                  const char* apOverrideName);
    uint8_t unknown008[0x28];
};
class TESLevItem : public TESBoundObject, public TESLeveledList
{
};
class ExtraOutfitItem : public BSExtraData
{
public:
    unsigned int iID;
};
class BaseExtraList
{
public:
    bool HasExtra(unsigned char acType) const;
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ExtraDataList();
    ~ExtraDataList();
    ExtraOutfitItem* GetOutfitItem() const;
    bool IsOutfitItem(unsigned int auiFormID) const { return GetOutfitItem()->iID == auiFormID; }
    void SetOutfitItemExtra(BGSOutfit* apOutfit);
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};
class BGSOutfit : public TESForm
{
public:
    BSTArray<TESForm*, BSTArrayHeapAllocator> OutfitItemA;
};
class BGSInventoryItem
{
public:
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
        uint8_t unknown026[0x2];
    };
    static BGSInventoryItem& GetScratchItem();
    template <class TFunctor>
    void ForEachExtraList(TFunctor& arFunctor) const
    {
        bool bCont = true;
        for (Stack* pStack = spStackData; bCont && pStack; pStack = pStack->spNextStack)
        {
            bCont = (arFunctor(*pStack->spExtra) == BSContainer::Continue);
        }
    }
    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};
class FindOutfitFunctor
{
public:
    FindOutfitFunctor(const BGSOutfit& arOutfit, TESBoundObject* apTargetObj) : rOutfit(arOutfit), pTargetObj(apTargetObj), bFound(false) {}
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        if (!pTargetObj || pTargetObj == arItem.pObject) arItem.ForEachExtraList(*this);
        return bFound ? BSContainer::Stop : BSContainer::Continue;
    }
    BSContainer::ForEachResult operator()(const ExtraDataList& arList)
    {
        bool bHasOutfitItem;
        {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(arList.ExtraRWLock);
            bHasOutfitItem = arList.ExtraData.HasExtra(EXTRA_OUTFIT_ITEM);
        }
        bFound = bHasOutfitItem && arList.IsOutfitItem(rOutfit.iFormID);
        return bFound ? BSContainer::Stop : BSContainer::Continue;
    }
    bool QFound() const { return bFound; }
    const BGSOutfit& rOutfit;
    TESBoundObject* pTargetObj;
    bool bFound;
};
struct lambda_78193e8b5be37364e6f477ea2835835e
{
    BGSInventoryItem& ritem;
    FindOutfitFunctor& arFunctor;
    BSContainer::ForEachResult operator()(ContainerObject* apContObj) const;
};
class TESContainer : public BaseFormComponent
{
public:
    template <class TFunctor>
    BSContainer::ForEachResult ForEachContainerObject(const TFunctor& arFunc);
    static const unsigned int uiComponentType = 0x544e4343;
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
    uint8_t unknown014[0x4];
};
class BGSInventoryList
{
public:
    template <class TFunctor>
    void ForEach(TFunctor& arFunctor) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(RWLock);
        DataA.ForEach(arFunctor);
    }
    uint8_t unknown000[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
    float fCachedWeight;
    uint8_t unknown074[0x4];
    mutable BSReadWriteLock RWLock;
};
class TESObjectREFR : public TESForm
{
public:
    class AddOutfitFunctor
    {
    public:
        BSContainer::ForEachResult operator()(TESForm* apForm);
        TESObjectREFR* pRef;
        BGSOutfit* pOutfit;
        unsigned short usLevel;
        uint8_t unknown012[0x6];
    };
    void AddObjectsAsLeveledItem(const BSScrapArray<CALCED_OBJECT>& arObjects, int aiLevItemFormID, BGSOutfit* apOutfit);
    void AddInventoryItem(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra,
                          unsigned int auiCount, TESObjectREFR* apOldContainer, const INSTANCE_FILTER* apInstanceFilter,
                          const TESObjectREFR* apOverrideRef);
    TESContainer* HasContainer() const
    {
        return data.pObjectReference ? static_cast<TESContainer*>(data.pObjectReference->FUN_140154b60(TESContainer::uiComponentType)) : 0;
    }
    template <class TFunctor>
    void ForEachInventoryItem(TFunctor& arFunctor, bool abSkipIfOriginalContainer) const
    {
        if (pInventoryList)
        {
            pInventoryList->ForEach(arFunctor);
        }
        else if (!abSkipIfOriginalContainer)
        {
            TESContainer* pContainer = HasContainer();
            if (pContainer)
            {
                BGSInventoryItem& ritem = BGSInventoryItem::GetScratchItem();
                const lambda_78193e8b5be37364e6f477ea2835835e itemVisit = { ritem, arFunctor };
                pContainer->ForEachContainerObject(itemVisit);
            }
        }
    }
    uint8_t unknown020[0x98];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
    uint8_t unknown10c[0x4];
};
template const BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>&
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>::operator=(ExtraDataList* apPtr);
BSContainer::ForEachResult TESObjectREFR::AddOutfitFunctor::operator()(TESForm* apForm)
{
    if (pRef && apForm && apForm->IsBoundObject())
    {
        if (apForm->cFormType == LVLI_ID)
        {
            BSScrapArray<CALCED_OBJECT> calcobjA(16);
            static_cast<TESLevItem*>(apForm)->CalculateCurrentFormList(usLevel, 1, calcobjA, DEFAULT, true, 0, 0);
            pRef->AddObjectsAsLeveledItem(calcobjA, usLevel, pOutfit);
        }
        else if (pOutfit)
        {
            FindOutfitFunctor findOutfit(*pOutfit, static_cast<TESBoundObject*>(apForm));
            pRef->ForEachInventoryItem(findOutfit, false);
            if (!findOutfit.QFound())
            {
                BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spnewExtra;
                spnewExtra = new ExtraDataList;
                spnewExtra->SetOutfitItemExtra(pOutfit);
                pRef->AddInventoryItem(static_cast<TESBoundObject*>(apForm), spnewExtra, 1, 0, 0, 0);
            }
        }
    }
    return BSContainer::Continue;
}
