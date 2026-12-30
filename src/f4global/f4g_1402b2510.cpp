#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiAVObject.h"
#include <new>

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class NiNode;

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

struct CloneNodesVisitor;

namespace BSDismember
{
    // src: PC_PDB_2019 (BSDismember::CloneBoneFunctor::DoClone)
    class CloneBoneFunctor
    {
        friend struct ::CloneNodesVisitor;

    private:
        NiNode* DoClone(NiNode* apNode, bool abFlag, bool abOther);
    };
}

// The visitor that clones every node it is given and collects the clones.
struct CloneNodesVisitor
{
    BSContainer::ForEachResult FUN_1402b2510(NiAVObject* apObject);

    BSDismember::CloneBoneFunctor* pFunctor;
    const bool* pbFirst;
    const bool* pbSecond;
    const bool* pbThird;
    BSTArray<NiNode*, BSScrapArrayAllocator>* pClones;
};

// src: reasoned from the code (a visitor of BSDismember::CloneBoneFunctor)
BSContainer::ForEachResult CloneNodesVisitor::FUN_1402b2510(NiAVObject* apObject)
{
    NiNode* pNode = apObject->IsNode();
    if (pNode)
    {
        NiNode* pClone = pFunctor->DoClone(pNode, *pbFirst | *pbSecond, *pbThird);
        if (pClone)
        {
            BSTArray<NiNode*, BSScrapArrayAllocator>& rClones = *pClones;
            const uint32_t uiCapacity = rClones.capacity;
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kAllocFunctor(&rClones);
            const uint32_t uiIndex = rClones.AddUninitialized(kAllocFunctor, uiCapacity, sizeof(NiNode*));
            if (uiIndex != (uint32_t)-1)
                new (&static_cast<NiNode**>(rClones.data)[uiIndex]) NiNode*(pClone);
        }
    }
    return BSContainer::Continue;
}
