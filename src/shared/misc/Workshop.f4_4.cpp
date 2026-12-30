// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESObjectREFR.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "types/BGSKeyword.h"
#include "types/BGSConstructibleObject.h"

// @f4 0x140229980  bscore/bstbtree.h:1018
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTBTreePolicy_IterateNode_lambda_e509066e {
#define BSTARRAY_SPECIAL_MEMBERS


namespace PowerUtils {
// Private layout of the power grid: only the node list at 0x50 is known.  src: reasoned name
class NodeIDArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t* Begin() { return static_cast<uint32_t*>(data); }
};

class PowerGrid {
public:
    bool ContainsNode(TESObjectREFR* node);

    uint64_t field00, field08, field10, field18, field20, field28, field30, field38, field40, field48;
    NodeIDArray nodeIDs;   // 0x50
};
}

namespace BSContainer {
enum ForEachResult : int { Stop, Continue };
}

struct GridLambda {
    PowerUtils::PowerGrid* grid;

    __forceinline BSContainer::ForEachResult operator()(TESObjectREFR* key) const
    {
        if (!key || !grid->ContainsNode(key))
            return BSContainer::Continue;

        uint32_t id = key->iFormID;
        PowerUtils::NodeIDArray& ids = grid->nodeIDs;
        uint32_t at = 0xFFFFFFFF;
        for (uint32_t j = 0; j < ids.size && at == 0xFFFFFFFF; ++j) {
            if (ids.Begin()[j] == id)
                at = j;
        }
        if (at == 0xFFFFFFFF) {
            uint32_t slot;
            {
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&ids);
                slot = ids.AddUninitialized(functor, ids.capacity, sizeof(uint32_t));
            }
            if (slot != 0xFFFFFFFF)
                new (&ids.Begin()[slot]) uint32_t(id);
        }
        return BSContainer::Continue;
    }
};

struct ConstShimFunctor {
    GridLambda* lambda;

    __forceinline BSContainer::ForEachResult operator()(TESObjectREFR* key) const
    {
        return (*lambda)(key);
    }
};

struct ScrapNode {
    TESObjectREFR* keys[6];
    ScrapNode* children[7];   // 0x30
    uint32_t count;           // 0x68
};

// Use a shared traversal result so each child and key can stop the walk.
// src: PC_PDB_2019 0x140229980
template<class Visitor>
BSContainer::ForEachResult IterateNode(const ScrapNode* apNode, const Visitor& arFunctor)
{
    BSContainer::ForEachResult state = BSContainer::Continue;
    uint32_t remaining = apNode->count;
    switch (remaining) {
    case 0:
        return state;
    default: {
        ScrapNode* const* child = apNode->children;
        TESObjectREFR* const* keyCursor = apNode->keys;
        do {
            if (*child) {
                state = IterateNode(*child, arFunctor);
                if (state != BSContainer::Continue)
                    return state;
            }
            state = arFunctor(*keyCursor);
            if (state != BSContainer::Continue)
                return state;
            ++child;
            ++keyCursor;
        } while (--remaining);
        if (*child)
            state = IterateNode(*child, arFunctor);
    }
    }
    return state;
}

template BSContainer::ForEachResult IterateNode<ConstShimFunctor>(const ScrapNode*, const ConstShimFunctor&);
}   // namespace ns_BSTBTreePolicy_IterateNode_lambda_e509066e
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14022af40  shared/misc/Workshop.cpp:3059
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PowerUtils_PowerGrid_TraverseConnectionsRecursive_lambda_7cd65340 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct BSScrapArrayAllocatorInit : public BSScrapArrayAllocator
{
    BSScrapArrayAllocatorInit()
    {
        heap = 0;
        data = 0;
        capacity = 0;
    }
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocatorInit, public BSTArrayBase
{
public:
    BSScrapArray() {}

    ~BSScrapArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    T* QData() { return static_cast<T*>(data); }
    const T* QData() const { return static_cast<const T*>(data); }

    T* begin() { return size == 0 ? 0 : QData(); }
    T* end() { return size == 0 ? 0 : (QData() + size); }

    uint32_t Add(const T& arValue)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != ~0u)
        {
            T* pSlot = &QData()[uiIndex];
            if (pSlot)
                new (pSlot) T(arValue);
        }
        return uiIndex;
    }

    uint32_t Find(const T& arValue) const
    {
        uint32_t uiResult = ~0u;
        for (uint32_t i = 0; i < size && uiResult == ~0u; ++i)
        {
            if (QData()[i] == arValue)
                uiResult = i;
        }
        return uiResult;
    }
};

struct TESForm
{
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t formID;
};

struct FindNodeLambda
{
    BSContainer::ForEachResult operator()(unsigned int aNode) const
    {
        *pbFound = (aNode == (*ppTargetForm)->formID);
        return (*pbFound == false) ? BSContainer::kContinue : BSContainer::kStop;
    }

    bool* pbFound;
    TESForm** ppTargetForm;
};

namespace PowerUtils
{
    struct GridConnection
    {
        unsigned int uiNode;
        unsigned int uiConnector;
    };

    struct TraverseConnectionsOptions
    {
        bool CheckConnection(unsigned int aFrom, const GridConnection& arConnection) const;

        unsigned int IgnoreNode;
        bool WiredOnly;
        bool InputsOnly;
    };

    class PowerGrid
    {
    public:
        bool GatherDirectlyConnected(unsigned int aNode, BSScrapArray<GridConnection>& arOut) const;

        BSContainer::ForEachResult TraverseConnectionsRecursive(
            unsigned int aRoot,
            const TraverseConnectionsOptions& arOptions,
            BSScrapArray<unsigned int>& arProcessedNodes,
            const FindNodeLambda& arFunc);
    };
}

// src: PC_PDB_2019 0x14022af40
BSContainer::ForEachResult PowerUtils::PowerGrid::TraverseConnectionsRecursive(
    unsigned int aRoot,
    const TraverseConnectionsOptions& arOptions,
    BSScrapArray<unsigned int>& arProcessedNodes,
    const FindNodeLambda& arFunc)
{
    BSContainer::ForEachResult eResult = arFunc(aRoot);
    arProcessedNodes.Add(aRoot);

    if (eResult == BSContainer::kContinue)
    {
        BSScrapArray<GridConnection> adjacentAndConnectionA;
        GatherDirectlyConnected(aRoot, adjacentAndConnectionA);

        GridConnection* pIter = adjacentAndConnectionA.begin();
        GridConnection* pEnd = adjacentAndConnectionA.end();
        for (; pIter != pEnd; ++pIter)
        {
            if (arOptions.CheckConnection(aRoot, *pIter)
                && pIter->uiNode != 0
                && arProcessedNodes.Find(pIter->uiNode) == ~0u)
            {
                eResult = TraverseConnectionsRecursive(pIter->uiNode, arOptions, arProcessedNodes, arFunc);
            }
            if (eResult == BSContainer::kStop)
                break;
        }
    }

    return eResult;
}
}   // namespace ns_PowerUtils_PowerGrid_TraverseConnectionsRecursive_lambda_7cd65340
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142b5ed40
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_atexit_Workshop_RootNode {
// The destructor of a static object, written out as the function the compiler generates, because the checker binds only placeholders.
// The object is Workshop's RootNode, the root of the workshop menu's node tree.
// The shared header's own switch: it declares the array base's and the heap allocator's destructors, which the game's
// code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types; its destructor destroys the items and frees the
// block); DestructItems' instance has no map name of its own and is declared under its placeholder
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }

private:
    // BSTArray::DestructItems (src: PDB 1.10.155)
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PDB 1.10.155 (ClearArray and its parameters)
template <class T, class BlockAllocator>
void ClearArray(BSTArray<T*, BlockAllocator>& arArray, bool abFreeMemory);


namespace Workshop
{
// src: PDB 1.10.155 (members, the destructor, Clear); a private stand-in until include/ has it
class WorkshopMenuNode
{
public:
    ~WorkshopMenuNode() { Clear(); }

    // Empties the node: its keyword, parent, recipe, place and selection, and its children, which are deleted.
    void Clear()
    {
        pFilterKeyword = 0;
        pParent = 0;
        pRecipe = 0;
        uiRow = 0;
        uiColumn = 0;
        bSelected = false;
        if (ChildA.size > 0)
            ClearArray(ChildA, true);
    }

    BGSKeyword* pFilterKeyword;
    WorkshopMenuNode* pParent;
    BSTArray<WorkshopMenuNode*, BSTArrayHeapAllocator> ChildA;
    BGSConstructibleObject* pRecipe;
    BGSConstructibleObject* pSourceFormListRecipe;
    TESForm* pForm;
    unsigned int uiUniqueID;
    unsigned short uiRow;
    unsigned short uiColumn;
    bool bSelected;
};
}

// RootNode (src: PDB 1.10.155), Workshop's static root of the menu tree: the shared map does not name it. The file that
// defines the object places it on a 16-byte boundary (the compiler's placement of a static object of 80 bytes), which
// its own destructor relies on; the declaration states that alignment.
extern __declspec(align(16)) Workshop::WorkshopMenuNode Workshop_RootNode;

// Workshop's dynamic atexit destructor for RootNode (src: PDB 1.10.155): it destroys the object.
void atexit_Workshop_RootNode()
{
    Workshop_RootNode.~WorkshopMenuNode();
}
}   // namespace ns_atexit_Workshop_RootNode
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142b5ef00
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_atexit_Workshop_WireNode {
// The destructor of a static object, written out as the function the compiler generates, because the checker binds only placeholders.
// The object is Workshop's RootNode, the root of the workshop menu's node tree.
// The shared header's own switch: it declares the array base's and the heap allocator's destructors, which the game's
// code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types; its destructor destroys the items and frees the
// block); DestructItems' instance has no map name of its own and is declared under its placeholder
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }

private:
    // BSTArray::DestructItems (src: PDB 1.10.155)
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PDB 1.10.155 (ClearArray and its parameters)
template <class T, class BlockAllocator>
void ClearArray(BSTArray<T*, BlockAllocator>& arArray, bool abFreeMemory);


namespace Workshop
{
// src: PDB 1.10.155 (members, the destructor, Clear); a private stand-in until include/ has it
class WorkshopMenuNode
{
public:
    ~WorkshopMenuNode() { Clear(); }

    // Empties the node: its keyword, parent, recipe, place and selection, and its children, which are deleted.
    void Clear()
    {
        pFilterKeyword = 0;
        pParent = 0;
        pRecipe = 0;
        uiRow = 0;
        uiColumn = 0;
        bSelected = false;
        if (ChildA.size > 0)
            ClearArray(ChildA, true);
    }

    BGSKeyword* pFilterKeyword;
    WorkshopMenuNode* pParent;
    BSTArray<WorkshopMenuNode*, BSTArrayHeapAllocator> ChildA;
    BGSConstructibleObject* pRecipe;
    BGSConstructibleObject* pSourceFormListRecipe;
    TESForm* pForm;
    unsigned int uiUniqueID;
    unsigned short uiRow;
    unsigned short uiColumn;
    bool bSelected;
};
}

// RootNode (src: PDB 1.10.155), Workshop's static root of the menu tree: the shared map does not name it. The file that
// defines the object places it on a 16-byte boundary (the compiler's placement of a static object of 80 bytes), which
// its own destructor relies on; the declaration states that alignment.
extern __declspec(align(16)) Workshop::WorkshopMenuNode Workshop_WireNode;

// Workshop's dynamic atexit destructor for RootNode (src: PDB 1.10.155): it destroys the object.
void atexit_Workshop_WireNode()
{
    Workshop_WireNode.~WorkshopMenuNode();
}
}   // namespace ns_atexit_Workshop_WireNode
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
