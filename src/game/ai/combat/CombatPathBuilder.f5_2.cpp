// Functions of game/ai/combat/CombatPathBuilder in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "types/BSNavmesh.h"
#include "types/BSPathingNode.h"
#include "types/CombatNavmeshSearchNode.h"

// @f4 0x1411e46b0  game/ai/combat/CombatPathBuilder.cpp:754
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatPathBuilder_ConstructPath {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern BSNavmeshInfo *BSNavmesh_QNavmeshInfo(const BSNavmesh *);
// The location constructors return their destination for the following copy and array insertion.
extern BSPathingLocation *BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo(BSPathingLocation *, const NiPoint3 &, const BSNavmeshInfo *);
extern BSPathingLocation *BSPathingLocation_ctor_2(BSPathingLocation *, const BSPathingLocation &);
extern void BSPathingLocation_dtor(BSPathingLocation *);
struct BSFastNavmeshTriHandle {
    BSNavmesh *mesh;
    unsigned short triangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 position;
};
struct BSFastNavmeshEdgeHandle {
    BSNavmesh *mesh;
    unsigned short triangle;
    char edgeData[14];
};
extern void BSTArrayBase_dtor(BSTArrayBase *);
typedef BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> SearchNodes;
typedef BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> SearchLinks;
typedef BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator> PathNodes;
typedef BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator> PathLinks;
extern void BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_ctor_CombatNavmeshSearchNode(PathNodes *, const SearchNodes &);
extern void BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_CombatPathBuilder(PathLinks *, const SearchLinks &);
template <class T, class Alloc> static inline T &At(const BSTArray<T, Alloc> &a, unsigned index) {
    return static_cast<T *>(a.data)[index];
}
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray(const SearchNodes &source) { BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_ctor_CombatNavmeshSearchNode(this, source); }
    BSScrapArray(const SearchLinks &source) { BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_CombatPathBuilder(this, source); }
    T &operator[](unsigned index) { return static_cast<T *>(this->data)[index]; }
    ~BSScrapArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};
class CombatNavmeshSearch {
public:
    char searchState[0x178];
    SearchNodes nodes;
    SearchLinks links;
    SearchNodes breakpoints;
};
extern float fCombatPathingTeleportNodeHeightOffset_uValue_str;
extern const NiPoint3 NiPoint3_ZERO;
struct MovementMessage;
struct MessageTable {
    void (*destroy)(MovementMessage *, unsigned);
};
extern MessageTable CombatPathMovementMessageEvent_CombatPathTeleportEvent_vftable;
struct MovementMessage {
    MessageTable *vtable;
    long refCount;
};
struct CombatPathTeleportEvent;
template <class Event> struct CombatPathMovementMessageEvent : MovementMessage {
    CombatPathMovementMessageEvent() {
        vtable = &CombatPathMovementMessageEvent_CombatPathTeleportEvent_vftable;
        refCount = 0;
    }
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
};
struct MessagePointer {
    MovementMessage *ptr;
    MessagePointer(MovementMessage *p) : ptr(p) {
        if (p)
            _InterlockedIncrement(&p->refCount);
    }
    ~MessagePointer() {
        MovementMessage *message = ptr;
        if (message && !_InterlockedDecrement(&message->refCount))
            message->vtable->destroy(message, 1);
    }
};
// The action is passed by reference to a single intrusive pointer.
extern void BSPathingNode_SetActionAtNode(BSPathingNode *, const MessagePointer &);
typedef BSTArray<BSPathingNode, BSTArrayHeapAllocator> SolutionNodes;
// The by-value location is copied into a separate argument object before Add.
extern unsigned BSTArray_Add_BSPathingNode(SolutionNodes *, BSPathingLocation *, NiPoint3);
class BSPathingSolution {
public:
    char virtualPath[0x90];
    SolutionNodes CurrentPathingNodes;
    BSPathingNode *back() {
        if (!CurrentPathingNodes.size)
            return 0;
        return &At(CurrentPathingNodes, CurrentPathingNodes.size - 1);
    }
    __forceinline void add(const BSPathingLocation &location) {
        BSPathingLocation copy;
        BSTArray_Add_BSPathingNode(&CurrentPathingNodes, BSPathingLocation_ctor_2(&copy, location), NiPoint3_ZERO);
    }
};
class CombatPathBuilder;
typedef BSScrapArray<BSFastNavmeshTriLocation> NodeArray;
typedef BSScrapArray<BSFastNavmeshEdgeHandle> LinkArray;
namespace CombatPathBuilderUtilities {
bool SmoothPath(CombatPathBuilder *, const NodeArray &, const NodeArray &, const LinkArray &);
bool SmoothPath(CombatPathBuilder *, const NodeArray &, const LinkArray &, unsigned, unsigned);
} // namespace CombatPathBuilderUtilities
template <class T, class U> struct ArrayEqualFunctor {
    ArrayEqualFunctor() {}
};
typedef ArrayEqualFunctor<CombatNavmeshSearchNode, CombatNavmeshSearchNode> EqualNode;
extern unsigned Find_CombatNavmeshSearchNode(const SearchNodes &, const CombatNavmeshSearchNode &, unsigned, const EqualNode &);
class CombatPathBuilder {
public:
    void *vtable;
    class CombatPathingRequest *spRequest;
    BSPathingSolution *spSolution;

protected:
    bool ConstructPath(const CombatNavmeshSearch *);
};
// src: PC_PDB_2019 0x1411e46b0
bool CombatPathBuilder::ConstructPath(const CombatNavmeshSearch *apSearch) {
    bool success = true;
    NodeArray pathNodeArray(apSearch->nodes);
    LinkArray pathLinkArray(apSearch->links);
    if (!apSearch->breakpoints.size) {
        success = CombatPathBuilderUtilities::SmoothPath(this, pathNodeArray, pathNodeArray, pathLinkArray);
    } else {
        const SearchNodes &breakpoints = apSearch->breakpoints;
        unsigned start = 0;
        for (unsigned i = 0; i < breakpoints.size + 1 && success; ++i) {
            unsigned end = i < breakpoints.size ? Find_CombatNavmeshSearchNode(apSearch->nodes, At(breakpoints, i), 0, EqualNode())
                                                : apSearch->nodes.size - 1;
            success = CombatPathBuilderUtilities::SmoothPath(this, pathNodeArray, pathLinkArray, start, end);
            if (success && i < breakpoints.size) {
                if (!At(apSearch->links, end).mesh) {
                    BSPathingNode_SetActionAtNode(spSolution->back(), new CombatPathMovementMessageEvent<CombatPathTeleportEvent>);
                    BSPathingSolution *solution = spSolution;
                    NiPoint3 raisedFrom = pathNodeArray[end].position + NiPoint3(0, 0, fCombatPathingTeleportNodeHeightOffset_uValue_str);
                    {
                        BSPathingLocation loc;
                        solution->add(*BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo(&loc, raisedFrom, BSNavmesh_QNavmeshInfo(pathNodeArray[end].mesh)));
                        BSPathingLocation_dtor(&loc);
                    }
                    ++end;
                    solution = spSolution;
                    NiPoint3 raisedTo = pathNodeArray[end].position + NiPoint3(0, 0, fCombatPathingTeleportNodeHeightOffset_uValue_str);
                    {
                        BSPathingLocation loc;
                        solution->add(*BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo(&loc, raisedTo, BSNavmesh_QNavmeshInfo(pathNodeArray[end].mesh)));
                        BSPathingLocation_dtor(&loc);
                    }
                    solution = spSolution;
                    {
                        BSPathingLocation loc;
                        solution->add(*BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo(&loc, pathNodeArray[end].position,
                                                     BSNavmesh_QNavmeshInfo(pathNodeArray[end].mesh)));
                        BSPathingLocation_dtor(&loc);
                    }
                } else if (At(apSearch->links, end).triangle == 0xffff)
                    ++end;
                At(spSolution->CurrentPathingNodes, spSolution->CurrentPathingNodes.size - 1)
                    .Location.uiClientData |= 8;
            }
            start = end;
        }
    }
    return success;
}
}   // namespace ns_CombatPathBuilder_ConstructPath
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
