// src: PC_PDB_2019 0x140218320
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSExtraData.h"
#include "ActorValue.h"
#include "TESObjectREFR.h"
#include "PowerUtils_GridConnection.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "types/BaseExtraList.h"
#include "types/ExtraDataList.h"
extern void* WorkshopStackedItemParentObject_pForm;
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Workshop_hCurrentWorkshop;
void BSReadWriteLock_LockForRead(BSReadWriteLock* apLock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* apLock);
struct ExtraDataReadLock
{
    ExtraDataReadLock(BSReadWriteLock* lock) : pLock(lock) { BSReadWriteLock_LockForRead(pLock); }
    ~ExtraDataReadLock()
    {
        if (pLock != nullptr)
            BSReadWriteLock_UnlockRead(pLock);
    }
    BSReadWriteLock* pLock;
};
// One slot of the handle table: in-use, age and index bits, and the object.
struct HandleEntry
{
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
struct WorkshopSmartPointer
{
    TESObjectREFR* m_pObject;
};
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
inline bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle, WorkshopSmartPointer& arSmartPointerOut)
{
    const unsigned int iBits = arHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        TESObjectREFR* pObject = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (pObject)
            pObject->IncRefCount();
        TESObjectREFR* pOld = arSmartPointerOut.m_pObject;
        arSmartPointerOut.m_pObject = pObject;
        if (pOld)
            pOld->DecRefCount();
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (pObject->m_uiRefCount >> 11) != iIndex)
        {
            arHandle.iBits = 0;
            pOld = arSmartPointerOut.m_pObject;
            arSmartPointerOut.m_pObject = 0;
            if (pOld)
                pOld->DecRefCount();
        }
    }
    else
    {
        TESObjectREFR* pOld = arSmartPointerOut.m_pObject;
        arSmartPointerOut.m_pObject = 0;
        if (pOld)
            pOld->DecRefCount();
    }
    return arSmartPointerOut.m_pObject != 0;
}
BSExtraData* BaseExtraList_GetExtraData(BaseExtraList* apList, unsigned char acType);
struct ScrapSetEntry
{
    TESObjectREFR* Elem;
};
struct ScrapSetNode
{
    ScrapSetEntry Entries[6];
    ScrapSetNode* pNodes[7];
    unsigned int uiUsedEntries;
};
void BSTObjectArenaScrapAllocBase_ctor(void* apAllocator);
void* BSTObjectArenaScrapAlloc_Allocate(void* apAllocator, unsigned int auiSize);
void BSTBTreePolicy_dtor_TESObjectREFR_BSTScrapSet(void* apSet);
struct ScrapSet
{
    ScrapSet()
    {
        BSTObjectArenaScrapAllocBase_ctor(this);
        uiActiveEntry = 0;
        uiAllocatedSize = 6;
        pRoot = nullptr;
        pAvailNodes = nullptr;
        ScrapSetNode* pNode = (ScrapSetNode*)BSTObjectArenaScrapAlloc_Allocate(this, 0x80);
        pNode->uiUsedEntries = 0;
        pNode->pNodes[0] = nullptr;
        pRoot = pNode;
    }
    ~ScrapSet() { BSTBTreePolicy_dtor_TESObjectREFR_BSTScrapSet(this); }
    void* pScrapHeap;
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    ScrapSetNode* pRoot;
    ScrapSetNode* pAvailNodes;
};
namespace PowerUtils
{
    class PowerGrid;
}
struct PowerGridArray : BSTArrayHeapAllocator, BSTArrayBase
{
    class iterator
    {
    public:
        iterator(PowerUtils::PowerGrid* const* apPtr) : ptr(apPtr) {}
        iterator(const iterator& arOther) : ptr(arOther.ptr) {}
        iterator& operator=(const iterator& arOther)
        {
            if (this != &arOther)
                ptr = arOther.ptr;
            return *this;
        }
        bool operator!=(PowerUtils::PowerGrid* const* apEnd) const { return ptr != apEnd; }
        PowerUtils::PowerGrid* operator*() const { return *ptr; }
        iterator& operator++()
        {
            ++ptr;
            return *this;
        }
        PowerUtils::PowerGrid* const* ptr;
    };
    iterator begin() const
    {
        iterator kIter(0);
        kIter = iterator(size == 0 ? 0 : static_cast<PowerUtils::PowerGrid* const*>(data));
        return kIter;
    }
    PowerUtils::PowerGrid* const* end() const
    {
        return !size ? 0 : static_cast<PowerUtils::PowerGrid* const*>(data) + size;
    }
};
// Workshop::ExtraData (extra data type 0xBF): the fields this function reads.
struct ExtraData : public BSExtraData
{
    PowerUtils::PowerGrid* pCurrentPowerGrid;   // 0x18
    PowerGridArray PowerGridA;   // 0x20
};
struct PowerGridVisitor
{
    ScrapSet* poweredSetBefore;
};
struct GridConnectionArray : BSScrapArrayAllocator, BSTArrayBase
{
    ~GridConnectionArray()
    {
        if (data != nullptr) {
            Deallocate();
            size = 0;
        }
    }
    class iterator
    {
    public:
        iterator(PowerUtils::GridConnection* apPtr) : ptr(apPtr) {}
        iterator(const iterator& arOther) : ptr(arOther.ptr) {}
        iterator& operator=(const iterator& arOther)
        {
            if (this != &arOther)
                ptr = arOther.ptr;
            return *this;
        }
        bool operator!=(const PowerUtils::GridConnection* apEnd) const { return ptr != apEnd; }
        PowerUtils::GridConnection& operator*() const { return *ptr; }
        iterator& operator++()
        {
            ++ptr;
            return *this;
        }
        PowerUtils::GridConnection* ptr;
    };
    iterator begin()
    {
        iterator kIter(0);
        kIter = iterator(size == 0 ? 0 : static_cast<PowerUtils::GridConnection*>(data));
        return kIter;
    }
    PowerUtils::GridConnection* end()
    {
        return !size ? 0 : static_cast<PowerUtils::GridConnection*>(data) + size;
    }
};
TESObjectREFR* TESForm_GetFormByNumericID(unsigned int auiFormID);
PowerUtils::PowerGrid* Workshop_ExtraData_GetPowerGrid(ExtraData* apExtraData, TESObjectREFR* apItem);
void Workshop_ExtraData_ForEachPowerGrid_lambda_de8d0b38(ExtraData* apExtraData, PowerGridVisitor* apVisitor);
void PowerUtils_PowerGrid_GatherDirectlyConnected(PowerUtils::PowerGrid* apGrid, unsigned int auiFormID, GridConnectionArray* apConnections);
void Workshop_ExtraData_RemoveConnection(ExtraData* apExtraData, TESObjectREFR* apItem, TESObjectREFR* apConnectedItem, TESObjectREFR* apConnectionItem, bool abUpdatePower);
void PowerUtils_UpdateMovingWirelessItem(TESObjectREFR* apItem, ExtraData* apExtraData);
TESObjectREFR* TESObjectREFR_GetLinkedRef(TESObjectREFR* apItem, void* apKeyword);
void PowerUtils_PowerGrid_GatherAndCachePowered(PowerUtils::PowerGrid* apGrid, ScrapSet* apSet);
void TerminalUtils_EstablishTerminalLinks(TESObjectREFR* apItem);
struct PoweredAfterLambda
{
    ScrapSet* poweredSetAfter;
    __int64* diffCount;
};
struct PoweredBeforeLambda
{
    ScrapSet* poweredSetBefore;
    __int64* diffCount;
};
struct PoweredAfterShim
{
    const PoweredAfterLambda* rFunctor;
};
struct PoweredBeforeShim
{
    const PoweredBeforeLambda* rFunctor;
};
void BSTBTreePolicy_IterateNode_lambda_da5f5823(ScrapSetNode* apNode, PoweredAfterShim* apShim);
void BSTBTreePolicy_IterateNode_lambda_7d192be0(ScrapSetNode* apNode, PoweredBeforeShim* apShim);
namespace Workshop
{
    void ClearSnappedPowerConnections(TESObjectREFR& arItem)
    {
        ActorValueInfo* pTransmitsPower = ActorValue::QInstance().pWORKSHOP_SNAP_TRANSMITS_POWER;
        if (arItem.GetActorValue(*pTransmitsPower) != 0.0f)
        {
            WorkshopSmartPointer spworkshop = {};
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hCurrentWorkshop, spworkshop);
            if (spworkshop.m_pObject != nullptr)
            {
                ExtraDataList* pExtraList = spworkshop.m_pObject->spExtraList.pPtr;
                ExtraData* pExtraData = nullptr;
                {
                    ExtraDataReadLock autoLock(&pExtraList->ExtraRWLock);
                    pExtraData = static_cast<ExtraData*>(BaseExtraList_GetExtraData(&pExtraList->ExtraData, 0xBF));
                }
                if (pExtraData != nullptr)
                {
                    PowerUtils::PowerGrid* pPowerGrid = Workshop_ExtraData_GetPowerGrid(pExtraData, &arItem);
                    if (pPowerGrid != nullptr)
                    {
                        ScrapSet poweredSetBefore;
                        PowerGridVisitor arVisitor;
                        arVisitor.poweredSetBefore = &poweredSetBefore;
                        Workshop_ExtraData_ForEachPowerGrid_lambda_de8d0b38(pExtraData, &arVisitor);
                        bool removedConnection = false;
                        GridConnectionArray connectionsA;
                        PowerUtils_PowerGrid_GatherDirectlyConnected(pPowerGrid, arItem.iFormID, &connectionsA);
                        GridConnectionArray::iterator iter = connectionsA.begin();
                        PowerUtils::GridConnection* const pConnectionsEnd = connectionsA.end();
                        for (; iter != pConnectionsEnd; ++iter)
                        {
                            PowerUtils::GridConnection& connection = *iter;
                            if (TESForm_GetFormByNumericID(connection.uiConnector) == nullptr)
                            {
                                TESObjectREFR* pConnectedItem = TESForm_GetFormByNumericID(connection.uiConnection);
                                if (pConnectedItem != nullptr)
                                {
                                    ActorValueInfo* pConnectedTransmitsPower = ActorValue::QInstance().pWORKSHOP_SNAP_TRANSMITS_POWER;
                                    if (pConnectedItem->GetActorValue(*pConnectedTransmitsPower) != 0.0f &&
                                        (WorkshopStackedItemParentObject_pForm == nullptr || TESObjectREFR_GetLinkedRef(pConnectedItem, WorkshopStackedItemParentObject_pForm) != &arItem))
                                    {
                                        Workshop_ExtraData_RemoveConnection(pExtraData, &arItem, pConnectedItem, nullptr, false);
                                        PowerUtils_UpdateMovingWirelessItem(pConnectedItem, pExtraData);
                                        removedConnection = true;
                                    }
                                }
                            }
                        }
                        if (removedConnection)
                        {
                            ScrapSet poweredSetAfter;
                            PowerGridArray::iterator gridIter = pExtraData->PowerGridA.begin();
                            PowerUtils::PowerGrid* const* const pGridsEnd = pExtraData->PowerGridA.end();
                            for (; gridIter != pGridsEnd; ++gridIter)
                            {
                                PowerUtils::PowerGrid* pGrid = *gridIter;
                                if (pGrid != nullptr)
                                    PowerUtils_PowerGrid_GatherAndCachePowered(pGrid, &poweredSetAfter);
                            }
                            __int64 diffCount = 0;
                            PoweredAfterLambda lambdaAfter;
                            lambdaAfter.poweredSetAfter = &poweredSetAfter;
                            lambdaAfter.diffCount = &diffCount;
                            PoweredAfterShim shimAfter;
                            shimAfter.rFunctor = &lambdaAfter;
                            if (poweredSetBefore.pRoot != nullptr)
                                BSTBTreePolicy_IterateNode_lambda_da5f5823(poweredSetBefore.pRoot, &shimAfter);
                            PoweredBeforeLambda lambdaBefore;
                            lambdaBefore.poweredSetBefore = &poweredSetBefore;
                            lambdaBefore.diffCount = &diffCount;
                            PoweredBeforeShim shimBefore;
                            shimBefore.rFunctor = &lambdaBefore;
                            if (poweredSetAfter.pRoot != nullptr)
                                BSTBTreePolicy_IterateNode_lambda_7d192be0(poweredSetAfter.pRoot, &shimBefore);
                            TerminalUtils_EstablishTerminalLinks(&arItem);
                        }
                    }
                }
                spworkshop.m_pObject->DecRefCount();
            }
        }
    }
}
