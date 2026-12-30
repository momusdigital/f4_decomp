#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSReadWriteLock.h"
#include "BSExtraData.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include <new>
#include <intrin.h>
#include "shared/BSTArrayIterator.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocation.h"
#include "types/BGSQuestInstanceText.h"
#include "types/TESContainer.h"
#include "types/TESObjectCELL.h"
#include "types/ExtraTextDisplayData.h"
#include "types/BaseExtraList.h"
#include "types/BGSPrimitive.h"
#include "types/INSTANCE_FILTER.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BGSStoryEvent.h"

class TESBoundObject : public TESForm {};
class TESWorldSpace;

// Memory context for the current thread.
extern __declspec(thread) unsigned int etMemContextS;
struct BSMemoryContextScope {
    explicit BSMemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~BSMemoryContextScope() { etMemContextS = uiPrevious; }
    unsigned int uiPrevious;
};

struct BSAutoWriteLock {
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }
    BSReadWriteLock* pLock;
};

// The by-value arguments use separate four-byte copies passed by address.
struct RefHandle : BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > {
    RefHandle() {}
    RefHandle(const RefHandle& arHandle) { iBits = arHandle.iBits; }
};
extern RefHandle BSUntypedPointerHandle_21_5_hNull; // the null handle
extern RefHandle hPlayer_2; // the player's handle

struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        BSHandleRefObject* pObject = rEntry.spPointer;
        spSmartPointerOut = static_cast<TESObjectREFR*>(pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        BSHandleRefObject* pObject = rEntry.spPointer;
        spSmartPointerOut = static_cast<TESObjectREFR*>(pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}
extern void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESQuest(RefHandle& aHandle);

// GetHandle takes the reference first and constructs the return value in the second argument.
extern RefHandle* TESObjectREFR_GetHandle(TESObjectREFR* self, RefHandle& result);                                   // GetHandle
extern void TESObjectREFR_SetLinkedRef(TESObjectREFR* self, TESObjectREFR* apRef, BGSKeyword* apKeyword); // SetLinkedRef
extern TESWorldSpace* TESObjectREFR_GetWorldSpace(const TESObjectREFR* self);                        // GetWorldSpace
extern bool TESObjectREFR_IsLeveledCreature(const TESObjectREFR* self);                                  // IsLeveledCreature
extern TESContainer* TESObjectREFR_HasContainer(const TESObjectREFR* self);                         // HasContainer
extern void TESObjectREFR_AddReferenceItem(TESObjectREFR* self, TESObjectREFR* apObject, int aiNumber); // AddReferenceItem
extern void TESObjectREFR_MarkAsPickedUp(TESObjectREFR* self);                                        // MarkAsPickedUp
extern void TESObjectREFR_SetWantsDelete(TESObjectREFR* self, bool abVal);                            // SetWantsDelete
extern void TESForm_SetInGameFormFlags(TESForm* self, unsigned short ausFlags, bool abBool);        // TESForm::SetInGameFormFlags
extern TESForm* TESForm_GetFormByNumericID(unsigned int aiSearchID);                                // TESForm::GetFormByNumericID
extern bool Actor_RecalcLeveledActor(Actor* self, unsigned int auiCurrentTime);                   // Actor::RecalcLeveledActor

// form flag 14: the reference was created at run time
static inline bool IsTemporary(const TESForm* apForm) { return (apForm->iFormFlags >> 14) & 1; }

extern void ExtraTextDisplayData_SetCustomName_ExtraDataObjects(ExtraTextDisplayData* self, ExtraTextDisplayData& arDisplayData); // SetCustomName

extern bool BaseExtraList_HasExtra(const BaseExtraList* self, unsigned char acType);       // HasExtra
extern BSExtraData* BaseExtraList_UnlinkExtra(BaseExtraList* self, unsigned char acType);     // UnlinkExtra
extern BSExtraData* BaseExtraList_AddExtra(BaseExtraList* self, BSExtraData* apExtra);     // AddExtra

class ExtraDataList;
extern void ExtraDataList_dtor(ExtraDataList* self);
extern BGSLocation* ExtraDataList_GetLocation(const ExtraDataList* self);              // GetLocation
extern void ExtraDataList_SetLevCreaModifier(ExtraDataList* self, int aiVal);                  // SetLevCreaModifier
extern ExtraTextDisplayData* ExtraDataList_UnlinkTextData(ExtraDataList* self);           // UnlinkTextData
extern ExtraTextDisplayData* ExtraDataList_GetTextData(const ExtraDataList* self);     // GetTextData
class ExtraDataList {
public:
    ~ExtraDataList() { ExtraDataList_dtor(this); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    __forceinline BSExtraData* UnlinkExtra(unsigned char acType)
    {
        BSAutoWriteLock kLock(ExtraRWLock);
        return BaseExtraList_HasExtra(&ExtraData, acType) ? BaseExtraList_UnlinkExtra(&ExtraData, acType) : 0;
    }
    BSExtraData* AddExtra(BSExtraData* apExtra)
    {
        BSAutoWriteLock kLock(ExtraRWLock);
        return BaseExtraList_AddExtra(&ExtraData, apExtra);
    }
    long uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};
static inline ExtraDataList* GetExtraList(const TESObjectREFR* apRef) { return apRef->spExtraList.pPtr; }

struct ExtraListPointer : BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> {
    ExtraListPointer() { pPtr = 0; }

    __forceinline ~ExtraListPointer()
    {
        ExtraDataList* pList = pPtr;
        if (pList && _InterlockedDecrement(&pList->uiRefCount) == 0)
            delete pList;
    }
};
struct NEW_REFR_DATA {
    NEW_REFR_DATA(const NiPoint3& arLocation, const NiPoint3& arDirection, TESBoundObject* apObject, TESObjectCELL* apInterior,
                  TESWorldSpace* apWorld)
        : kLocation(arLocation), kDirection(arDirection), pObject(apObject), pInterior(apInterior), pWorld(apWorld),
          pReference(0), pAddPrimitive(0), pAdditionalData(0), pInstanceFilter(0), pModExtra(0), uiMaxLevel(0),
          bForcePersist(false), bClearStillLoadingFlag(true), bInitializeScripts(true), bInitiallyDisabled(false)
    {
    }
    virtual void HandlePre3D(TESObjectREFR*) {}
    NiPoint3 kLocation;
    NiPoint3 kDirection;
    TESBoundObject* pObject;
    TESObjectCELL* pInterior;
    TESWorldSpace* pWorld;
    TESObjectREFR* pReference;
    BGSPrimitive* pAddPrimitive;
    void* pAdditionalData;
    ExtraListPointer spExtra;
    INSTANCE_FILTER* pInstanceFilter;
    BGSObjectInstanceExtra* pModExtra;
    unsigned short uiMaxLevel;
    bool bForcePersist;
    bool bClearStillLoadingFlag;
    bool bInitializeScripts;
    bool bInitiallyDisabled;
};
class TESDataHandler {
public:
    // CreateReferenceAtLocation returns the handle through a slot after the object pointer.
    RefHandle CreateReferenceAtLocation(NEW_REFR_DATA& arData);
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class TES;
extern TES* tes_2;
extern bool TES_IsCellLoaded(TES* self, TESObjectCELL* apCell, bool abIgnorebuffered);          // IsCellLoaded
extern int TES_GetCellPriority(TES* self, const TESObjectCELL* apCell, NiPoint3* apPos);          // GetCellPriority
extern bool TESObjectCELL_CheckRefWants3D(const TESObjectCELL* apCell, const TESObjectREFR* apRef);         // CheckRefWants3D
class ModelLoader;
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern void ModelLoader_QueueReference(ModelLoader* self, TESObjectREFR* apRef, int aePriority, bool abAllowQueueReferenceQueuing);
static inline ModelLoader* GetModelLoader() { return BSTSingletonSDMBase_pinstanceS_ModelLoader; }

class BGSDynamicPersistenceManager;
extern BGSDynamicPersistenceManager* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
extern bool BGSDynamicPersistenceManager_PromoteReference(BGSDynamicPersistenceManager* self, TESObjectREFR* apRef, TESForm* apOwner); // PromoteReference

extern void BGSDynamicPersistenceManager_RefPromoteAutoLock_ctor(void* self);
extern void BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(void* self);
struct RefPromoteAutoLock {
    RefPromoteAutoLock() { BGSDynamicPersistenceManager_RefPromoteAutoLock_ctor(this); }
    ~RefPromoteAutoLock() { BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(this); }
    char cPad;
};

extern BSFixedString BGSRefAlias_Type, BGSRefAlias_CollType; // the alias type names (reference, ref collection)

class TESQuest;
class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual bool Load();
    virtual void InitItem();
    virtual const BSFixedString& QType() const;
    virtual TESQuest* QExternalQuest() const;
    virtual void ClearExternalQuest();
    virtual void UpdateFromExternalAlias() const;
    virtual BGSBaseAlias* GetLinkedAlias() const;
    bool IsRefType() const { return QType().pData == BGSRefAlias_Type.pData || QType().pData == BGSRefAlias_CollType.pData; }
    // uiFlags bits read here (names by use)
    bool IsForcedRefs() const { return (uiFlags >> 11) & 1; }
    bool IsInitiallyDisabled() const { return (uiFlags >> 15) & 1; }
    bool IsCreateDeleteWhenDone() const { return (uiFlags >> 19) & 1; }
    bool HasExternalLink() const { return (uiFlags >> 20) & 1; }
    BSFixedString AliasName;
    TESQuest* pOwningQuest;
    unsigned int uiAliasID;
    unsigned int uiFlags;
    unsigned short eFillType;
};
extern unsigned int BGSBaseAlias_QForceToAlias(const BGSBaseAlias* self);                // QForceToAlias
extern void BGSBaseAlias_LinkToAlias(BGSBaseAlias* self, BGSBaseAlias* apAlias);       // LinkToAlias
extern void BGSBaseAlias_UpdateLinkedAliases(const BGSBaseAlias* self);                        // UpdateLinkedAliases
class BGSRefAlias : public BGSBaseAlias {};
extern void BGSRefAlias_ApplyToRef(const BGSRefAlias* self, RefHandle ahRef, bool abRecalc); // ApplyToRef
// The map names this address BGSRefAlias::QCreatedFillData; the listing reads a form type straight from the result
extern TESBoundObject* BGSRefAlias_QCreateObject(const BGSRefAlias* self);
// The map names this address TESTopic::QDialogueType; its code returns the created-at alias id of a created fill
extern unsigned int BGSRefAlias_QCreateAtAlias(const BGSRefAlias* self);
extern unsigned int BGSRefAlias_QCreateLevelMod(const BGSRefAlias* self);  // QCreateLevelMod
extern bool BGSRefAlias_QCreateInFlag(const BGSRefAlias* self);          // QCreateInFlag

// BGSBaseAlias::AllForceIntoMap
struct ForceEntry {
    const BGSBaseAlias* pKey;
    unsigned int uiValue;
    ForceEntry* pNext;
};
extern void BSCRC32_GenerateCRC_uint64(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
struct ForceMap {
    unsigned __int64 uiPad;
    unsigned int uiState, uiCapacity, uiFree, uiLastFree;
    ForceEntry* pSentinel;
    void* pAllocator;
    ForceEntry* pEntries;
    struct iterator { ForceEntry* entry; iterator(ForceEntry* p) : entry(p) {} };
    __forceinline iterator Find(const BGSBaseAlias* apKey) const
    {
        unsigned int uiHash;
        BSCRC32_GenerateCRC_uint64(uiHash, reinterpret_cast<unsigned __int64>(apKey), 0);
        if (pEntries) {
            ForceEntry* pEntry = pEntries + (size_t(uiCapacity - 1) & uiHash);
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->pKey == apKey)
                        return pEntry;
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return 0;
    }
    __forceinline bool GetAt(const BGSBaseAlias* apKey, unsigned int& arValue) const
    {
        ForceEntry* pFound = Find(apKey).entry;
        if (pFound) {
            arValue = pFound->uiValue;
            return true;
        }
        return false;
    }
};
extern ForceMap BGSBaseAlias_AllForceIntoMap;
// BGSBaseAlias::QForceToAlias as the game inlines it at its first site here (the second site calls it)
static __forceinline unsigned int ForceToAliasOf(const BGSBaseAlias* apAlias)
{
    unsigned int uiResult = 0xffffffff;
    BGSBaseAlias_AllForceIntoMap.GetAt(apAlias, uiResult);
    return uiResult;
}

// BSTSmallArray<BSPointerHandle<TESObjectREFR>,1>
struct HandleSmallArray {
    unsigned int uiAllocSize; // high bit: the local buffer is in use
    union {
        RefHandle* pHeap;
        unsigned int LocalBuffer[2];
    };
    unsigned int uiSize;
    RefHandle* QBuffer() { return (uiAllocSize & 0x80000000) ? reinterpret_cast<RefHandle*>(LocalBuffer) : pHeap; }
    const RefHandle& GetAt(unsigned int auiIndex)
    {
        if (uiSize > auiIndex)
            return QBuffer()[auiIndex];
        return BSUntypedPointerHandle_21_5_hNull;
    }
};
extern void BSTArray_Remove_BSPointerHandle_4(HandleSmallArray* self, unsigned int aiIndex, unsigned int aiHowMany); // Remove

template <class T> static inline BSTArrayIterator<T> begin(BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    T* first = 0;
    if (arArray.size) first = static_cast<T*>(arArray.data);
    return BSTArrayIterator<T>(first);
}
template <class T> static inline BSTArrayIterator<T> end(BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    T* last;
    if (!arArray.size) last = 0;
    else last = static_cast<T*>(arArray.data) + arArray.size;
    return BSTArrayIterator<T>(last);
}
template <class T> static inline T& ArrayAt(BSTArray<T, BSTArrayHeapAllocator>& arArray, unsigned int auiIndex)
{
    return static_cast<T*>(arArray.data)[auiIndex];
}
template <class T> static inline void ArrayPush(BSTArray<T, BSTArrayHeapAllocator>& arArray, const T& arValue)
{
    unsigned int uiIndex;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&arArray);
        uiIndex = arArray.AddUninitialized(kFunctor, arArray.capacity, sizeof(T));
    }
    if (uiIndex != 0xffffffff) {
        T* pItem = static_cast<T*>(arArray.data) + uiIndex;
        if (pItem)
            *pItem = arValue;
    }
}
extern unsigned int AddUnique_BSPointerHandle_TESObjectREFR(BSTArray<RefHandle, BSTArrayHeapAllocator>& arArray, const RefHandle& arValue); // AddUnique

template <class T, class Alloc, unsigned int N> class BSTObjectArena : public Alloc {
public:
    struct Page {
        T Items[N];
        Page* pNext;
    };
    struct iterator {
        iterator(T* apCur, Page* apPage) : pCur(apCur), pPage(apPage) {}
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
        T& operator*() const { return *pCur; }
        void operator++()
        {
            ++pCur;
            if (pCur >= pPage->Items + N) {
                pPage = pPage->pNext;
                if (pPage)
                    pCur = pPage->Items;
            }
        }
        T* pCur;
        Page* pPage;
    };
    BSTObjectArena() : pHead(0), ppTailNext(&pHead), pTail(0), pFreePages(0), pEnd(0), pBegin(0), uiSize(0) {}
    ~BSTObjectArena();
    T* EndCursor() const
    {
        T* pCursor = pEnd;
        if (pTail && pCursor >= pTail->Items + N) {
            Page* pNextPage = pTail->pNext;
            if (pNextPage)
                pCursor = pNextPage->Items;
        }
        return pCursor;
    }
    iterator end() const { return iterator(EndCursor(), 0); }
    iterator begin() const { return pBegin == pEnd ? iterator(EndCursor(), 0) : iterator(pHead ? pBegin : 0, pHead); }
    void Push(const T& arValue)
    {
        if (!pTail || pEnd == pTail->Items + N) {
            Page* pPage = pFreePages;
            if (pPage)
                pFreePages = pPage->pNext;
            else
                pPage = static_cast<Page*>(this->Allocate(sizeof(Page)));
            if (pPage) {
                pPage->pNext = 0;
                *ppTailNext = pPage;
                ppTailNext = &pPage->pNext;
                pTail = pPage;
            } else {
                pTail = 0;
            }
            pEnd = reinterpret_cast<T*>(pTail);
            if (!pBegin)
                pBegin = pEnd;
        }
        T* pSlot = pEnd++;
        ++uiSize;
        new (pSlot) T(arValue);
    }
    Page* pHead;
    Page** ppTailNext;
    Page* pTail;
    Page* pFreePages;
    T* pEnd;
    T* pBegin;
    unsigned int uiSize;
};

class QueuedPromoteQuestTask {
public:
    virtual ~QueuedPromoteQuestTask();
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() { if (!_InterlockedDecrement(&uiRefCount)) delete this; }
    char TaskData[0x28];
    long uiRefCount; // 0x30
};
extern BGSQuestInstanceText* BGSQuestInstanceText_CreateInstanceData(const TESQuest* apQuest, unsigned int auiInstanceID); // CreateInstanceData

class TESQuest : public TESForm {
public:
    void FinishedLoadingQuestReferences();
    RefHandle GetAliasedRefHandle(unsigned int auiAliasID) const;

    char pad_0020[0x18];
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA; // 0x38
    unsigned int uiCurrentInstanceID;                                    // 0x50
    BSTArray<void*, BSTArrayHeapAllocator> FileOffsetA;                  // 0x58
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;            // 0x70
    char pAliasedLocMap[0x30];                                           // 0x88
    BSTArray<HandleSmallArray, BSTArrayHeapAllocator> hAliasedHandlesA;  // 0xb8
    BSReadWriteLock AliasAccessLock;                                     // 0xd0
    char pad_00d8[0x1d8];
    unsigned int uiTotalRefsAliased;                                     // 0x2b0
    char pad_02b4[0x14];
    const BGSStoryEvent* pStartEventData;                                         // 0x2c8
    NiPointer<QueuedPromoteQuestTask> spPromoteTask;                     // 0x2d0
    BSTArray<RefHandle, BSTArrayHeapAllocator> PromotedRefsArray;        // 0x2d8
};
extern void TESQuest_ReserveAliasedForms(const TESQuest* self, bool abReserve);                   // ReserveAliasedForms
extern unsigned int TESQuest_GetAliasIndex_uint(const TESQuest* self, unsigned int auiAliasID); // GetAliasIndex
extern void TESQuest_StoreRefHandleInAlias(TESQuest* self, unsigned int auiAliasID, RefHandle ahRef); // StoreRefHandleInAlias
extern void TESQuest_SwapAliasedRefsAt(TESQuest* self, unsigned int auiAliasIndex, RefHandle ahOldRef, RefHandle ahNewRef); // SwapAliasedRefsAt

__forceinline RefHandle TESQuest::GetAliasedRefHandle(unsigned int auiAliasID) const
{
    RefHandle hRef = BSUntypedPointerHandle_21_5_hNull;
    if (auiAliasID == 0xfffffffe) {
        hRef = hPlayer_2;
    } else {
        unsigned int uiIndex = TESQuest_GetAliasIndex_uint(this, auiAliasID);
        if (uiIndex != 0xffffffff)
            hRef = ArrayAt(const_cast<TESQuest*>(this)->hAliasedHandlesA, uiIndex).GetAt(0);
    }
    return hRef;
}

// src: PC_PDB_2019 0x1405de950
void TESQuest::FinishedLoadingQuestReferences()
{
    BSMemoryContextScope kMemoryContext(0x6c);
    if (spPromoteTask) {
        RefPromoteAutoLock promotelocker;
        BSAutoWriteLock kLock(AliasAccessLock);
        bool bcreate = false;
        BSTObjectArena<BGSRefAlias*, BSTObjectArenaScrapAlloc, 128> forcedrefsA;
        TESQuest_ReserveAliasedForms(this, false);
        for (unsigned int i = 0; i < pAliasesA.size; ++i) {
            BGSBaseAlias* palias = ArrayAt(pAliasesA, i);
            if (palias && palias->IsRefType()) {
                BGSRefAlias* prefalias = static_cast<BGSRefAlias*>(palias);
                for (unsigned int j = 0; j < ArrayAt(hAliasedHandlesA, i).uiSize;) {
                    bool bremoved = false;
                    if (palias->IsForcedRefs()) {
                        forcedrefsA.Push(prefalias);
                    } else {
                        RefHandle href = ArrayAt(hAliasedHandlesA, i).QBuffer()[j];
                        NiPointer<TESObjectREFR> spref;
                        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(href, spref);
                        if (spref) {
                            unsigned int uiforceto = ForceToAliasOf(palias);
                            if (IsTemporary(spref)) {
                                if (palias->eFillType != 4) {
                                    TESForm* pform = TESForm_GetFormByNumericID(spref->iFormID);
                                    if (pform && pform->IsReference()) {
                                        RefHandle hgoodref;
                                        TESObjectREFR_GetHandle(static_cast<TESObjectREFR*>(pform), hgoodref);
                                        ArrayAt(hAliasedHandlesA, i).QBuffer()[j] = hgoodref;
                                        AddUnique_BSPointerHandle_TESObjectREFR(PromotedRefsArray, hgoodref);
                                        TESQuest_StoreRefHandleInAlias(this, uiforceto, hgoodref);
                                        BGSRefAlias_ApplyToRef(prefalias, hgoodref, true);
                                    } else {
                                        BSTArray_Remove_BSPointerHandle_4(&ArrayAt(hAliasedHandlesA, i), j, 1);
                                        --uiTotalRefsAliased;
                                        // Both alias types query the location after removal. The type comparison survives.
                                        if (palias->QType().pData == BGSRefAlias_CollType.pData)
                                            ExtraDataList_GetLocation(GetExtraList(spref));
                                        else
                                            ExtraDataList_GetLocation(GetExtraList(spref));
                                        bremoved = true;
                                    }
                                    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESQuest(href);
                                } else {
                                    bcreate = true;
                                }
                            } else {
                                BGSRefAlias_ApplyToRef(prefalias, href, true);
                            }
                        }
                    }
                    j += bremoved ? 0 : 1;
                }
            }
        }
        if (bcreate) {
            for (unsigned int i = 0; i < pAliasesA.size; ++i) {
                BGSBaseAlias* palias = ArrayAt(pAliasesA, i);
                if (palias && palias->IsRefType() && palias->eFillType == 4) {
                    BGSRefAlias* prefalias = static_cast<BGSRefAlias*>(palias);
                    for (unsigned int j = 0; j < ArrayAt(hAliasedHandlesA, i).uiSize;) {
                        RefHandle href = ArrayAt(hAliasedHandlesA, i).GetAt(j++);
                        NiPointer<TESObjectREFR> spref;
                        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(href, spref);
                        if (spref && IsTemporary(spref)) {
                            TESObjectREFR_SetLinkedRef(spref, 0, 0);
                            const RefHandle& hcreateat = GetAliasedRefHandle(BGSRefAlias_QCreateAtAlias(prefalias));
                            NiPointer<TESObjectREFR> spcreateat;
                            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hcreateat, spcreateat);
                            RefHandle hnewref = BSUntypedPointerHandle_21_5_hNull;
                            if (spcreateat && !IsTemporary(spcreateat)) {
                                TESBoundObject* pobject = BGSRefAlias_QCreateObject(prefalias);
                                if (pobject->cFormType == 0x38 ||
                                    pobject->cFormType == 0x2e)
                                    pobject = spref->data.pObjectReference;
                                if (pobject) {
                                    BSExtraData* pmodextra = GetExtraList(spref)->UnlinkExtra(0x35);
                                    bool bdisabled = palias->IsInitiallyDisabled();
                                    TESObjectCELL* pcell = spcreateat->pParentCell;
                                    TESWorldSpace* pworld = TESObjectREFR_GetWorldSpace(spcreateat);
                                    NEW_REFR_DATA refData(spcreateat->data.Location, spcreateat->data.Angle, pobject, pcell, pworld);
                                    refData.bClearStillLoadingFlag = false;
                                    refData.bInitiallyDisabled = bdisabled;
                                    refData.pModExtra = static_cast<BGSObjectInstanceExtra*>(pmodextra);
                                    hnewref = BSTSingletonSDMBase_pinstanceS_TESDataHandler->CreateReferenceAtLocation(refData);
                                }
                            }
                            NiPointer<TESObjectREFR> spnewref;
                            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hnewref, spnewref);
                            if (spnewref) {
                                TESQuest_SwapAliasedRefsAt(this, i, href, hnewref);
                                BGSDynamicPersistenceManager_PromoteReference(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager, spnewref, this);
                                ArrayPush(PromotedRefsArray, hnewref);
                                TESForm_SetInGameFormFlags(spnewref, 0x40, false);
                                TESQuest_StoreRefHandleInAlias(this, BGSBaseAlias_QForceToAlias(prefalias), hnewref);
                                if (TESObjectREFR_IsLeveledCreature(spnewref)) {
                                    unsigned int levelMod = BGSRefAlias_QCreateLevelMod(prefalias);
                                    ExtraDataList_SetLevCreaModifier(GetExtraList(spnewref), levelMod);
                                    Actor_RecalcLeveledActor(spnewref->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spnewref)) : 0,
                                                  0xffffffff);
                                    if (spnewref->pParentCell && TES_IsCellLoaded(tes_2, spnewref->pParentCell, false) &&
                                        TESObjectCELL_CheckRefWants3D(spnewref->pParentCell, spnewref))
                                        ModelLoader_QueueReference(GetModelLoader(), spnewref,
                                                      TES_GetCellPriority(tes_2, spnewref->pParentCell, 0), false);
                                }
                                ExtraTextDisplayData* ptextdata = ExtraDataList_UnlinkTextData(GetExtraList(spref));
                                if (ptextdata) {
                                    ExtraTextDisplayData* pnewtextdata = ExtraDataList_GetTextData(GetExtraList(spnewref));
                                    if (!pnewtextdata) {
                                        GetExtraList(spnewref)->AddExtra(ptextdata);
                                    } else {
                                        ExtraTextDisplayData_SetCustomName_ExtraDataObjects(pnewtextdata, *ptextdata);
                                        delete ptextdata;
                                    }
                                }
                                BGSRefAlias_ApplyToRef(prefalias, hnewref, true);
                                if (BGSRefAlias_QCreateInFlag(prefalias) && spcreateat && TESObjectREFR_HasContainer(spcreateat)) {
                                    TESObjectREFR_AddReferenceItem(spcreateat, spnewref, 1);
                                    TESObjectREFR_MarkAsPickedUp(spnewref);
                                }
                                if (palias->IsCreateDeleteWhenDone())
                                    TESObjectREFR_SetWantsDelete(spnewref, true);
                                spnewref->iFormFlags &= ~0x200000u;
                            }
                            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESQuest(href);
                        }
                    }
                }
            }
        }
        for (BGSRefAlias* palias : forcedrefsA)
            BGSRefAlias_ApplyToRef(palias, palias ? RefHandle(GetAliasedRefHandle(palias->uiAliasID)) : RefHandle(BSUntypedPointerHandle_21_5_hNull), true);
        TESQuest_ReserveAliasedForms(this, true);
        BGSQuestInstanceText* pinstance = BGSQuestInstanceText_CreateInstanceData(this, uiCurrentInstanceID + 1);
        if (pinstance) {
            ++uiCurrentInstanceID;
            ArrayPush(InstanceDataA, pinstance);
            AddChange(0x8000000);
        }
        spPromoteTask = 0;
        for (BGSBaseAlias* palias : pAliasesA) {
            if (palias) {
                if (palias->HasExternalLink()) {
                    BGSBaseAlias* plinked = palias->GetLinkedAlias();
                    if (plinked)
                        BGSBaseAlias_LinkToAlias(palias, plinked);
                }
                BGSBaseAlias_UpdateLinkedAliases(palias);
            }
        }
    }
}
