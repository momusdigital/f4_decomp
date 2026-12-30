// Workshop::ExtraData::AddItem: if the reference's radiation power value is positive, gathers the
// potential power connections around it and makes them.

#include "f4_common.h"
#include "BSExtraData.h"
#include "TESObjectREFR.h"

namespace Workshop
{
class ExtraData;
}

namespace PowerUtils
{
void ConnectToRadiator(TESObjectREFR& arPowerRadiator, TESObjectREFR& arReceiver, Workshop::ExtraData& arExtra);
}

namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

class ActorValueInfo;

// src: PDB 1.10.155 (class template BSTSingletonImplicit and its QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PDB 1.10.155 (base and the member at its offset)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    uint8_t unknown000[0x348];
    ActorValueInfo* pPOWER_RADIATION;   // 0x348
    uint8_t unknown350[0x128];
};

class ScrapHeap;

// src: PDB 1.10.155 (class and member)
struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase();

    ScrapHeap* pScrapHeap;
};

// src: PDB 1.10.155 (base, Allocate and its parameter)
struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiSize) const;
};

// src: PDB 1.10.155 (members, the node layout of a 128-byte page: 6 entries and 7 child nodes)
template <class KeyType, class StoredType, class EntryType, class NodeAllocator, unsigned int PageBytes, unsigned int Option>
class BSTBTreePolicy : protected NodeAllocator
{
public:
    struct Node
    {
        EntryType Entries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };

    BSTBTreePolicy() : uiActiveEntry(0), uiAllocatedSize(6), pRoot(0), pAvailNodes(0)
    {
        Node* pNewRoot = static_cast<Node*>(this->Allocate(PageBytes));
        pNewRoot->uiUsedEntries = 0;
        pNewRoot->pNodes[0] = 0;
        pRoot = pNewRoot;
    }

    ~BSTBTreePolicy();

    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

// The lambda of PowerUtils::MakeConnectionsForRadiator, written out as the closure the compiler generates (its captures and
// its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (captures of <lambda_9c9d2e4e0aa3ff3385a9a846778dc85b> and its call operator)
class lambda_9c9d2e4e0aa3ff3385a9a846778dc85b
{
public:
    BSContainer::ForEachResult operator()(TESObjectREFR* prefr) const
    {
        PowerUtils::ConnectToRadiator(arPowerRadiator, *prefr, arExtra);
        return BSContainer::Continue;
    }

    TESObjectREFR& arPowerRadiator;
    Workshop::ExtraData& arExtra;
};

// src: PDB 1.10.155 (members)
template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T Elem;
    };

    template <class TVisitor>
    class SetForEachConstShimFunctor
    {
    public:
        SetForEachConstShimFunctor(const TVisitor& arFunctor) : rFunctor(arFunctor) {}

        BSContainer::ForEachResult operator()(T const& akKey, T const&) const
        {
            return rFunctor(akKey);
        }

    private:
        const TVisitor& rFunctor;
    };

    template <class TVisitor>
    BSContainer::ForEachResult ForEach(const TVisitor& arFunctor) const;

    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Map;
};

// src: PDB 1.10.155 (BSTBTreePolicy<...>::IterateNode<BSTScrapSet<TESObjectREFR*>::SetForEachConstShimFunctor<<lambda_9c9d2e4e0aa3ff3385a9a846778dc85b> > >; the instance has no shared-map name)
BSContainer::ForEachResult FUN_140229630(
    const BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node* apNode,
    const BSTScrapSet<TESObjectREFR*>::SetForEachConstShimFunctor<lambda_9c9d2e4e0aa3ff3385a9a846778dc85b>& arFunctor);

template <class T>
template <class TVisitor>
BSContainer::ForEachResult BSTScrapSet<T>::ForEach(const TVisitor& arFunctor) const
{
    SetForEachConstShimFunctor<TVisitor> kShim(arFunctor);
    const BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node* pNode = Map.pRoot;
    if (!pNode || !pNode->uiUsedEntries)
        return BSContainer::Continue;
    unsigned int uiUsedEntries = pNode->uiUsedEntries;
    const Entry* pEntry = pNode->Entries;
    const BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node* const* ppChild = pNode->pNodes;
    do
    {
        if (*ppChild && FUN_140229630(*ppChild, kShim) != BSContainer::Continue)
            return BSContainer::Stop;
        kShim(pEntry->Elem, pEntry->Elem);
        ++pEntry;
        ++ppChild;
    } while (--uiUsedEntries);
    if (*ppChild)
        FUN_140229630(*ppChild, kShim);
    return BSContainer::Continue;
}

namespace PowerUtils
{
void GatherPotentialConnectionsAroundRadiator(TESObjectREFR& arRadiator, BSTScrapSet<TESObjectREFR*>& arPotentialPoweredSet);
}

namespace Workshop
{
// src: PDB 1.10.155 (class Workshop::ExtraData: the base and the two member functions)
class ExtraData : public BSExtraData
{
public:
    bool UpdateWirelessConnection(TESObjectREFR& arRefr);
    void AddItem(TESObjectREFR& arRefr);
};

// src: PC_PDB_2019 0x1401f6890
void ExtraData::AddItem(TESObjectREFR& arRefr)
{
    UpdateWirelessConnection(arRefr);
    // Q14: the actor-value pointer the radiation power value is read through, kept for the bytes (the PDB lists no such local)
    ActorValueInfo* pPowerRadiation = ActorValue::QInstance().pPOWER_RADIATION;
    if (arRefr.GetBaseActorValue(*pPowerRadiation) > 0.0f)
    {
        BSTScrapSet<TESObjectREFR*> potentiallyPoweredSet;
        PowerUtils::GatherPotentialConnectionsAroundRadiator(arRefr, potentiallyPoweredSet);

        // The inlined PowerUtils::MakeConnectionsForRadiator: its set's ForEach with its lambda.
        lambda_9c9d2e4e0aa3ff3385a9a846778dc85b makeConnections = {arRefr, *this};
        potentiallyPoweredSet.ForEach(makeConnections);
    }
}
}
