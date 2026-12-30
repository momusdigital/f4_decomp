#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "IKeywordFormBase.h"
#include "BSFixedString.h"
#include "shared/SubgraphIdentifier.h"
#include "types/BGSKeyword.h"


// A BSTArray whose block comes from the thread's scrap heap (the allocator is in BSScrapArray.h).
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class T, int N> class BSTSmallArray;

// A keyword array with room for one keyword inline (0x18 bytes, PC_PDB_2019).
template <>
class BSTSmallArray<const BGSKeyword*, 1> : public BSTArray<const BGSKeyword*, BSTSmallArrayHeapAllocator<8> >
{
};

// The animation paths of a subgraph (0x18 bytes, PC_PDB_2019).
template <>
class BSTSmallArray<BSFixedString, 1> : public BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> >
{
};

class BGSAnimationSubGraphDataSingleton
{
public:
    // The role a subgraph plays (its values are not used here).
    enum Role
    {
    };
};


namespace BSContainer
{
    // What a for-each functor tells the container after one item (the values are reasoned from this functor, which
    // always asks for the next item).
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

// One subgraph record (layout from the 2019 PC symbols; only the keyword arrays are used here).
struct SubGraphData
{
    SubgraphIdentifier                  Identifier;       // 0x00
    BSTSmallArray<const BGSKeyword*, 1> ActorKeywordA;    // 0x08
    BSTSmallArray<const BGSKeyword*, 1> TargetKeywordA;   // 0x20
    BSTSmallArray<BSFixedString, 1>     AnimationPathA;   // 0x38
    BGSAnimationSubGraphDataSingleton::Role eRole;        // 0x50
    BSFixedString                       GraphName;        // 0x58
    unsigned int                        uiRank;           // 0x60
    unsigned int                        uiOrder;          // 0x64
    unsigned short                      OwnedRaceIndex;   // 0x68
    bool                                bFirst;           // 0x6A
};

// The best subgraph found so far for one set of actor keywords (0x30 bytes).
struct CollectQualifyingSubgraphsHelperData
{
    BSScrapArray<const BGSKeyword*> ActorKeywordA;        // 0x00
    SubgraphIdentifier              Identifier;           // 0x20
    unsigned int                    uiTargetKeywordCount; // 0x28
};

// The out-of-line members of the helper array used here.
template <>
class BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory);
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount);
    template <class A1, class A2, class A3>
    unsigned int Add(A1 aArg1, A2 aArg2, A3 aArg3);
};

namespace SubGraphDataUtils
{
    bool GetAllKeywordsMatch(const BSScrapArray<const BGSKeyword*>& arKeywords, const BSTSmallArray<const BGSKeyword*, 1>& arSubGraphKeywords);
    bool GetAllKeywordsMatch(const BSScrapArray<const IKeywordFormBase*>& arKeywordForms, const BSTSmallArray<const BGSKeyword*, 1>& arSubGraphKeywords);
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);

namespace
{
    // Tells whether this helper entry is for the same actor keywords.
    bool CollectEqualityCheckFunctor(const CollectQualifyingSubgraphsHelperData& arData, const BSTSmallArray<const BGSKeyword*, 1>& arKeywords);

    // Index of the first helper entry for these actor keywords, or -1 (the array's inline search).
    __forceinline unsigned int FindHelperData(BSScrapArray<CollectQualifyingSubgraphsHelperData>& arHelperData, const BSTSmallArray<const BGSKeyword*, 1>& arKeywords)
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        const unsigned int uiSize = arHelperData.size;
        for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (CollectEqualityCheckFunctor(static_cast<CollectQualifyingSubgraphsHelperData*>(arHelperData.QBuffer())[i], arKeywords))
                uiIndex = i;
        }
        return uiIndex;
    }

    // Collects the subgraphs whose keywords qualify for an actor and its targets.
    class CollectQualifyingSubgraphsFunctor
    {
    public:
        CollectQualifyingSubgraphsFunctor(const IKeywordFormBase* apActorForm, const BSScrapArray<const IKeywordFormBase*>& arTargetForms, BSScrapArray<SubgraphIdentifier>& arQualifyingSubgraphs);
        ~CollectQualifyingSubgraphsFunctor();

    private:
        virtual BSContainer::ForEachResult ForEachOperator(const SubGraphData& arSubGraphData);

        const IKeywordFormBase*                           pActorForm;            // 0x08
        BSScrapArray<const BGSKeyword*>                   ActorKeywordA;         // 0x10
        const BSScrapArray<const IKeywordFormBase*>*      pTargetFormA;          // 0x30
        BSScrapArray<SubgraphIdentifier>*                 pQualifyingSubgraphA;  // 0x38
        BSScrapArray<CollectQualifyingSubgraphsHelperData> HelperDataA;          // 0x40
        unsigned int                                      uiActorKeywordCount;   // 0x60
        bool                                              bFoundSubgraph;        // 0x64
    };

    // src: PC_PDB_2019 0x1401a1fb0
    BSContainer::ForEachResult CollectQualifyingSubgraphsFunctor::ForEachOperator(const SubGraphData& arSubGraphData)
    {
        if (!pActorForm && !pTargetFormA->size)
        {
            AddUnique(*pQualifyingSubgraphA, arSubGraphData.Identifier);
            bFoundSubgraph = true;
            return BSContainer::FER_CONTINUE;
        }
        if (pTargetFormA->size
            && (!pActorForm || (SubGraphDataUtils::GetAllKeywordsMatch(ActorKeywordA, arSubGraphData.ActorKeywordA) && arSubGraphData.ActorKeywordA.size >= uiActorKeywordCount))
            && SubGraphDataUtils::GetAllKeywordsMatch(*pTargetFormA, arSubGraphData.TargetKeywordA))
        {
            if (pActorForm && arSubGraphData.ActorKeywordA.size > uiActorKeywordCount)
                HelperDataA.Clear(false);
            const unsigned int uiIndex = FindHelperData(HelperDataA, arSubGraphData.ActorKeywordA);
            if (uiIndex == 0xFFFFFFFF || static_cast<CollectQualifyingSubgraphsHelperData*>(HelperDataA.QBuffer())[uiIndex].uiTargetKeywordCount < arSubGraphData.TargetKeywordA.size)
            {
                if (uiIndex != 0xFFFFFFFF)
                    HelperDataA.RemoveFast(uiIndex, 1);
                HelperDataA.Add<const SubgraphIdentifier&, const BSTSmallArray<const BGSKeyword*, 1>&, unsigned int>(arSubGraphData.Identifier, arSubGraphData.ActorKeywordA, arSubGraphData.TargetKeywordA.size);
            }
            uiActorKeywordCount = pActorForm ? arSubGraphData.ActorKeywordA.size : 0;
            bFoundSubgraph = true;
        }
        return BSContainer::FER_CONTINUE;
    }
}
