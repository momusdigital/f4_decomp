#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include <new>
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "TESObjectREFR.h"



#include "BSTArray_inst.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "BSExtraData.h"
#include "types/BGSKeyword.h"
#include "types/BaseExtraList.h"
#include "types/TBO_InstanceData.h"

template <class TElement>
class BSTArray<TElement, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<TElement> begin()
    {
        TElement* pfirst;
        if (!size)
            pfirst = 0;
        else
            pfirst = static_cast<TElement*>(QBuffer());
        return BSTArrayIterator<TElement>(pfirst);
    }

    BSTArrayIterator<TElement> end()
    {
        TElement* plast;
        if (!size)
            plast = 0;
        else
            plast = static_cast<TElement*>(QBuffer()) + size;
        return BSTArrayIterator<TElement>(plast);
    }
};

#include "Workshop_ExtraData.h"


// The scrap-allocated array over pointer and index elements: its destructor frees the buffer.
template <class TElement>
class BSTArray<TElement, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    void DestructItems(unsigned int auiStartIndex, unsigned int auiCount)
    {
        TElement* pItems = static_cast<TElement*>(QBuffer()) + auiStartIndex;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItems[i].~TElement();
    }

    void Clear(bool abFreeMemory)
    {
        if (QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }

    template <class Arg>
    unsigned int Add(Arg aArg)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), QAllocSize(), sizeof(TElement));
        if (uiIndex != (unsigned int)-1)
            new (static_cast<TElement*>(QBuffer()) + uiIndex) TElement(aArg);
        return uiIndex;
    }

    BSTArrayIterator<TElement> begin()
    {
        TElement* pitem = static_cast<TElement*>(QBuffer());
        if (!size)
            pitem = 0;
        return BSTArrayIterator<TElement>(pitem);
    }

    BSTArrayIterator<TElement> end()
    {
        TElement* pend;
        if (!size)
            pend = 0;
        else
            pend = static_cast<TElement*>(QBuffer()) + size;
        return BSTArrayIterator<TElement>(pend);
    }
};

template <class TElement>
class BSScrapArray : public BSTArray<TElement, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

// A scoped read lock: locks on construction, unlocks on destruction.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};


class ExtraDataList
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword, bool abCheckBase) const;

    BSExtraData* GetByType(unsigned char aucType) const
    {
        BSAutoReadLock lock(const_cast<BSReadWriteLock*>(&ExtraRWLock));
        return BaseExtraData.GetExtraData(aucType);
    }

    unsigned int uiRefCount;
    BaseExtraList BaseExtraData;
    BSReadWriteLock ExtraRWLock;
};


// The keyword interface of a form as its table holds it: slot 1 tests for a keyword.
class KeywordFormBase
{
public:
    virtual ~KeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// The reference's bases up to its keyword interface, in the reference's order, so the keyword test is a member call.
class KeywordRefView : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public KeywordFormBase
{
};

class TESBoundObject : public TESForm
{
};

namespace PowerUtils
{
    struct TraverseConnectionsOptions
    {
        unsigned int uiExcludedFormID;
        bool bFollowWires;
        bool bFollowAll;
    };

    class PowerGrid
    {
    public:
        bool ContainsNode(TESObjectREFR* apRef);

        template <class TFunctor>
        void TraverseConnections(TESObjectREFR* apStart, const TraverseConnectionsOptions& arOptions, const TFunctor& arFunctor);
    };
}

extern BGSKeyword* Workshop_WorkshopKeyword_pForm;
extern BGSKeyword* Workshop_WorkshopItemKeyword_pForm;

struct GatherTerminalsLambda
{
    GatherTerminalsLambda(Workshop::ExtraData*& arpExtra, BSScrapArray<TESObjectREFR*>& arTerminalsA, BSScrapArray<TESObjectREFR*>& arTerminalLinksA)
        : pworkbenchExtra(arpExtra), terminalsA(arTerminalsA), terminalLinksA(arTerminalLinksA) {}

    Workshop::ExtraData*& pworkbenchExtra;
    BSScrapArray<TESObjectREFR*>& terminalsA;
    BSScrapArray<TESObjectREFR*>& terminalLinksA;
};

struct GatherLinkPairsLambda
{
    GatherLinkPairsLambda(Workshop::ExtraData*& arpExtra, PowerUtils::PowerGrid*& arpGrid, BSScrapArray<TESObjectREFR*>& arTerminalLinksA, BSScrapArray<TESObjectREFR*>& arRefsToUnlinkA)
        : pworkbenchExtra(arpExtra), pterminalGrid(arpGrid), terminalLinksA(arTerminalLinksA), refsToUnlinkA(arRefsToUnlinkA) {}

    Workshop::ExtraData*& pworkbenchExtra;
    PowerUtils::PowerGrid*& pterminalGrid;
    BSScrapArray<TESObjectREFR*>& terminalLinksA;
    BSScrapArray<TESObjectREFR*>& refsToUnlinkA;
};

struct FindNodeLambda
{
    FindNodeLambda(bool& arbConnected, TESObjectREFR*& arpTerminal) : bconnected(arbConnected), pterminal(arpTerminal) {}

    bool& bconnected;
    TESObjectREFR*& pterminal;
};

void ExtraDataList_ForEachLinkedRefChild_lambda_f54552cd(ExtraDataList* apList, const GatherTerminalsLambda& arFunctor, BGSKeyword* apKeyword);
void ExtraDataList_ForEachLinkedRefChildPair_lambda_6a510735(ExtraDataList* apList, const GatherLinkPairsLambda& arFunctor);
int PowerUtils_PowerGrid_TraverseConnectionsRecursive_lambda_7cd65340(PowerUtils::PowerGrid* apGrid, unsigned int auiFormID, const PowerUtils::TraverseConnectionsOptions& arOptions, BSScrapArray<unsigned int>& arVisitedA, const FindNodeLambda& arFunctor);
void TESObjectREFR_SetLinkedRef(TESObjectREFR* apRef, TESObjectREFR* apLinkedRef, BGSKeyword* apKeyword);

template <class TFunctor>
void PowerUtils::PowerGrid::TraverseConnections(TESObjectREFR* apStart, const TraverseConnectionsOptions& arOptions, const TFunctor& arFunctor)
{
    if (ContainsNode(apStart))
    {
        BSScrapArray<unsigned int> visitedA;
        if (arOptions.uiExcludedFormID)
            visitedA.Add<const unsigned int&>(arOptions.uiExcludedFormID);
        PowerUtils_PowerGrid_TraverseConnectionsRecursive_lambda_7cd65340(this, apStart->GetFormID(), arOptions, visitedA, arFunctor);
    }
}

// Q14: Workshop::ExtraData::ForEachPowerGrid / GetPowerGrid are omitted from Workshop_ExtraData.h, so the inlined grid walk is written here.
template <class TFunctor>
__forceinline void ForEachPowerGrid(Workshop::ExtraData& arExtra, const TFunctor& arFunctor)
{
    for (PowerUtils::PowerGrid* pgrid : arExtra.PowerGridA)
    {
        if (pgrid && !arFunctor(*pgrid))
            break;
    }
}

struct FindGridFunctor
{
    FindGridFunctor(TESObjectREFR* apRef, PowerUtils::PowerGrid*& arpGrid) : pRef(apRef), pGrid(arpGrid) {}

    bool operator()(PowerUtils::PowerGrid& arGrid) const
    {
        if (arGrid.ContainsNode(pRef))
        {
            pGrid = &arGrid;
            return false;
        }
        return true;
    }

    TESObjectREFR* pRef;
    PowerUtils::PowerGrid*& pGrid;
};

__forceinline PowerUtils::PowerGrid* GetPowerGrid(Workshop::ExtraData& arExtra, TESObjectREFR* apRef)
{
    PowerUtils::PowerGrid* pgrid = 0;
    ForEachPowerGrid(arExtra, FindGridFunctor(apRef, pgrid));
    return pgrid;
}

namespace TerminalUtils
{
    BGSKeyword* GetTerminalLinkKeyword(const TESObjectREFR& arReference);
    void EstablishTerminalLinks(TESObjectREFR& arReference);
}

// src: PC_PDB_2019 0x140204610
void TerminalUtils::EstablishTerminalLinks(TESObjectREFR& arReference)
{
    TESObjectREFR* pworkshop;
    if (Workshop_WorkshopKeyword_pForm && reinterpret_cast<const KeywordRefView&>(arReference).HasKeyword(Workshop_WorkshopKeyword_pForm, 0))
        pworkshop = &arReference;
    else
        pworkshop = arReference.spExtraList.pPtr->GetLinkedRef(Workshop_WorkshopItemKeyword_pForm, true);

    if (!pworkshop)
        return;

    Workshop::ExtraData* pworkbenchExtra = static_cast<Workshop::ExtraData*>(pworkshop->spExtraList.pPtr->GetByType(0xbf));
    if (!pworkbenchExtra)
        return;

    BSScrapArray<TESObjectREFR*> terminalsA;
    BSScrapArray<TESObjectREFR*> terminalLinksA;
    ExtraDataList_ForEachLinkedRefChild_lambda_f54552cd(pworkshop->spExtraList.pPtr, GatherTerminalsLambda(pworkbenchExtra, terminalsA, terminalLinksA), Workshop_WorkshopItemKeyword_pForm);

    for (TESObjectREFR* pterminal : terminalsA)
    {
        PowerUtils::PowerGrid* pterminalGrid = GetPowerGrid(*pworkbenchExtra, pterminal);

        BSScrapArray<TESObjectREFR*> refsToUnlinkA;
        ExtraDataList* ptermExtra = pterminal->spExtraList.pPtr;
        ExtraDataList_ForEachLinkedRefChildPair_lambda_6a510735(ptermExtra, GatherLinkPairsLambda(pworkbenchExtra, pterminalGrid, terminalLinksA, refsToUnlinkA));

        for (TESObjectREFR* punlink : refsToUnlinkA)
        {
            BGSKeyword* pkeyword = GetTerminalLinkKeyword(*punlink);
            if (pkeyword)
                TESObjectREFR_SetLinkedRef(punlink, 0, pkeyword);
        }

        if (pterminalGrid)
        {
            for (TESObjectREFR* plink : terminalLinksA)
            {
                PowerUtils::PowerGrid* plinkGrid = GetPowerGrid(*pworkbenchExtra, plink);
                if (plinkGrid && plinkGrid == pterminalGrid)
                {
                    bool bconnected = false;
                    PowerUtils::TraverseConnectionsOptions options;
                    options.uiExcludedFormID = 0;
                    options.bFollowWires = true;
                    options.bFollowAll = false;
                    plinkGrid->TraverseConnections(plink, options, FindNodeLambda(bconnected, pterminal));
                    if (bconnected)
                    {
                        // Q14: the terminal is read before the keyword lookup
                        TESObjectREFR* plinkTarget = pterminal;
                        BGSKeyword* pkeyword = GetTerminalLinkKeyword(*plink);
                        if (plinkTarget->data.pObjectReference->cFormType == 0x37 && pkeyword)
                            TESObjectREFR_SetLinkedRef(plink, plinkTarget, pkeyword);
                    }
                }
            }
        }
    }

    if (!terminalsA.size && terminalLinksA.size)
    {
        for (TESObjectREFR* plink : terminalLinksA)
            TESObjectREFR_SetLinkedRef(plink, 0, GetTerminalLinkKeyword(*plink));
    }
}
