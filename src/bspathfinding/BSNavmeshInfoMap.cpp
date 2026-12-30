// Functions of bspathfinding/BSNavmeshInfoMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <new>
#include "types/ScrapHeap.h"
#include "types/BSNavmeshInfo.h"

// @f4 0x142514040  bspathfinding/BSNavmeshInfoMap.cpp:29
namespace ns_BSNavmeshInfoMap_ctor {
extern "C" void* BSNavmeshInfoMap_vftable;
extern "C" void* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

struct BSNavmeshInfoMap {
    void* vtable;
};

extern "C" BSNavmeshInfoMap* BSNavmeshInfoMap_ctor(BSNavmeshInfoMap* self)
{
    void* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS = reinterpret_cast<uint8_t*>(p) - 8;
    } else {
        BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS = nullptr;
    }
    self->vtable = &BSNavmeshInfoMap_vftable;
    return self;
}
}   // namespace ns_BSNavmeshInfoMap_ctor

// @f4 0x142514090  bspathfinding/BSNavmeshInfoMap.cpp:35
namespace ns_BSNavmeshInfoMap_dtor {
struct BSNavmeshInfoMap;

struct BSNavmeshInfoMap
{
	void** pVtable;
};

extern unsigned __int64 BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
extern void* BSNavmeshInfoMap_vftable[];

void BSNavmeshInfoMap_dtor(BSNavmeshInfoMap* apThis)
{
	apThis->pVtable = BSNavmeshInfoMap_vftable;
	BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS = 0;
}
}   // namespace ns_BSNavmeshInfoMap_dtor

// @f4 0x1425147a0  bspathfinding/BSNavmeshInfoMap.cpp:215
namespace ns_BSNavmeshInfoMap_FindPreferredConnectedNavmeshInfosFromPoint {
struct NavMeshInfo;
struct NavMeshInfoMap;
struct NavMeshInfoList;
struct SearchOrigin;

// The virtual function table of the visitor below. The visitor is a class in an unnamed namespace
// (FindPreferredConnectedNavmeshInfosWithinRadiusVisitor), so its table is referred to by address here.
extern const void* const FindPreferredConnectedNavmeshInfosWithinRadiusVisitor_vftable[];

// Collects the navmesh infos connected to a starting one that lie within a radius of the origin.
struct FindWithinRadiusVisitor {
    FindWithinRadiusVisitor(NavMeshInfoList* results, const SearchOrigin* origin, float radiusSquared)
        : vtable(FindPreferredConnectedNavmeshInfosWithinRadiusVisitor_vftable), results(results), origin(origin), radiusSquared(radiusSquared)
    {
    }

    const void* const* vtable;
    NavMeshInfoList* results;
    const SearchOrigin* origin;
    float radiusSquared;
};

void AddUnique_BSNavmeshInfo_BSScrapArrayAllocator(NavMeshInfoList* list, NavMeshInfo** info);
void BSNavmeshInfoMap_TraverseConnectedNavmeshInfos(NavMeshInfoMap* map, NavMeshInfo* start, FindWithinRadiusVisitor* visitor);

// Puts the starting navmesh info into the results and then adds every connected one within the radius.
void BSNavmeshInfoMap_FindPreferredConnectedNavmeshInfosFromPoint(NavMeshInfoMap* map, NavMeshInfo* arStartInfo, const SearchOrigin* arCenter, float afRadius,
                   NavMeshInfoList* arOutInfos)
{
    // The value is kept aside because the first call is given the parameter itself.
    NavMeshInfo* first = arStartInfo;
    AddUnique_BSNavmeshInfo_BSScrapArrayAllocator(arOutInfos, &arStartInfo);
    FindWithinRadiusVisitor visitor(arOutInfos, arCenter, afRadius * afRadius);
    BSNavmeshInfoMap_TraverseConnectedNavmeshInfos(map, first, &visitor);
}
}   // namespace ns_BSNavmeshInfoMap_FindPreferredConnectedNavmeshInfosFromPoint

// @f4 0x142514830  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BSNavmeshInfo_BSScrapArrayAllocator {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_BSNavmeshInfo_BSScrapArrayAllocator(FunctorArray* arArray, ScriptFunctor* const& arValue)
{
    uint32_t found = arArray->Find(arValue);
    if (found == UINT32_MAX)
        found = arArray->Append(arValue);
    return found;
}
}   // namespace ns_AddUnique_BSNavmeshInfo_BSScrapArrayAllocator

// @f4 0x142514970
namespace ns_BSScrapList_BSNavmeshInfo_dtor {
extern "C" void BSTList_BSNavmeshInfo_BSTListScrapAllocator_Clear(void* self);
extern "C" void MemoryManager_UpdateInitState(void* lock, void* owner);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* heap, void* ptr);
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void BSScrapList_BSNavmeshInfo_dtor(void* self)
{
    BSTList_BSNavmeshInfo_BSTListScrapAllocator_Clear(self);
    void* ptr = *reinterpret_cast<void**>(self);
    if (ptr != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        ScrapHeap_Deallocate(heap, ptr);
        *reinterpret_cast<void**>(self) = nullptr;
    }
}
}   // namespace ns_BSScrapList_BSNavmeshInfo_dtor

// @f4 0x1425149d0  bscore/bstlist.inl:138
namespace ns_BSTList_BSNavmeshInfo_BSTListScrapAllocator_dtor {
extern "C" void BSTList_BSNavmeshInfo_BSTListScrapAllocator_Clear(void* self);
extern "C" void MemoryManager_UpdateInitState(void* lock, void* owner);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* heap, void* ptr);
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void BSTList_BSNavmeshInfo_BSTListScrapAllocator_dtor(void* self)
{
    BSTList_BSNavmeshInfo_BSTListScrapAllocator_Clear(self);
    void* ptr = *reinterpret_cast<void**>(self);
    if (ptr != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        ScrapHeap_Deallocate(heap, ptr);
        *reinterpret_cast<void**>(self) = nullptr;
    }
}
}   // namespace ns_BSTList_BSNavmeshInfo_BSTListScrapAllocator_dtor

// @f4 0x142514a70
namespace ns_BSNavmeshInfoMap_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

extern char BSNavmeshInfoMap_vftable[];
extern char* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSNavmeshInfoMap_scalar_deleting_dtor(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<char**>(arg0) = BSNavmeshInfoMap_vftable;
    BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS = 0;
    if ((arg1 & 1) != 0) {
        int value1 = MemoryManager_Instance_uiinitFence;
        if (value1 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(arg0, false);
    }
    return arg0;
}
}   // namespace ns_BSNavmeshInfoMap_scalar_deleting_dtor

// @f4 0x142514ad0
namespace ns_FindPreferredConnectedNavmeshInfosWithinRadiusVisitor_scalar_deleting_dtor {
// The event sink's virtual table.
extern const void* const BSNavmeshInfoMap_IRecursiveVisitor_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct FindPreferredConnectedNavmeshInfosWithinRadiusVisitor
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, FindPreferredConnectedNavmeshInfosWithinRadiusVisitor* object, int mode);

void* FindPreferredConnectedNavmeshInfosWithinRadiusVisitor_scalar_deleting_dtor(FindPreferredConnectedNavmeshInfosWithinRadiusVisitor* sink, uint32_t flags)
{
    sink->vtable = BSNavmeshInfoMap_IRecursiveVisitor_vftable;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, 0);
    }
    return sink;
}
}   // namespace ns_FindPreferredConnectedNavmeshInfosWithinRadiusVisitor_scalar_deleting_dtor

// @f4 0x142514b20
namespace ns_BSNavmeshInfoMap_IRecursiveVisitor_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSNavmeshInfoMap_IRecursiveVisitor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSNavmeshInfoMap_IRecursiveVisitor_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSNavmeshInfoMap_IRecursiveVisitor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSNavmeshInfoMap_IRecursiveVisitor_scalar_deleting_dtor

// @f4 0x142514ba0  bscore/bstlist.inl:311
namespace ns_BSTList_BSNavmeshInfo_BSTListScrapAllocator_AddBack {
// A list node is carved out of one scrap-heap block: the two link fields come
// first, the value the caller hands in goes at +0x10.
struct ListNode
{
    ListNode* next;
    ListNode* prev;
    void*     value;
};


struct MemoryManager
{
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int  MemoryManager_Instance_uiinitFence;

extern void  MemoryManager_UpdateInitState(MemoryManager* manager, unsigned int* state);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, unsigned __int64 size, unsigned __int64 alignment);
extern bool  BSTList_BSNavmeshInfo_BSTListScrapAllocator_CreateList(ListNode** slot);

// src: unnamed in the executable's symbol table, it reads no string, and its only
// cross-reference is the game's own function table, so it keeps its address name.
bool BSTList_BSNavmeshInfo_BSTListScrapAllocator_AddBack(ListNode** slot, void* const* aValue)
{
    if (*slot == 0 && !BSTList_BSNavmeshInfo_BSTListScrapAllocator_CreateList(slot))
        return false;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* block = ScrapHeap_Allocate(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), sizeof(ListNode), __alignof(ListNode));
    if (block != 0)
    {
        unsigned char* bytes = static_cast<unsigned char*>(block);
        bytes += 0x10;
        if (bytes != 0)
            *reinterpret_cast<void**>(bytes) = *aValue;

        ListNode* node = static_cast<ListNode*>(block);
        node->next = *slot;
        node->prev = (*slot)->prev;
        (*slot)->prev->next = node;
        (*slot)->prev = node;

        return true;
    }

    return false;
}
}   // namespace ns_BSTList_BSNavmeshInfo_BSTListScrapAllocator_AddBack

// @f4 0x142514c50  bscore/bsscraplist.h:51
namespace ns_BSTListScrapAllocator_BSNavmeshInfo_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTListScrapAllocator_BSNavmeshInfo_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, 24, 8);
}
}   // namespace ns_BSTListScrapAllocator_BSNavmeshInfo_Allocate

// @f4 0x142514ca0  bscore/bstlist.inl:970
namespace ns_BSTList_BSNavmeshInfo_BSTListScrapAllocator_Clear {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* heap, void* node);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct List {
    void* head;
};

struct Node {
    Node* next;
    Node* prev;
};

extern "C" void BSTList_BSNavmeshInfo_BSTListScrapAllocator_Clear(List* self)
{
    Node* node = static_cast<Node*>(self->head);
    if (node == nullptr) {
        return;
    }
    Node* cur = node->next;
    if (cur != node) {
        do {
            Node* next = cur->next;
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
            ScrapHeap_Deallocate(heap, cur);
            cur = next;
        } while (cur != self->head);
    }
    Node* head = static_cast<Node*>(self->head);
    head->prev = head;
    Node* head2 = static_cast<Node*>(self->head);
    head2->next = head2;
}
}   // namespace ns_BSTList_BSNavmeshInfo_BSTListScrapAllocator_Clear

// @f4 0x142514d30  bscore/bstlist.inl:1057
namespace ns_BSTList_BSNavmeshInfo_BSTListScrapAllocator_CreateList {
extern "C" void MemoryManager_UpdateInitState(void* self, void* name);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, uint32_t size, uint32_t align);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct List {
    void* head;
};

extern "C" bool BSTList_BSNavmeshInfo_BSTListScrapAllocator_CreateList(List* self)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* node = ScrapHeap_Allocate(heap, 0x18, 8);
    self->head = node;
    if (node != nullptr) {
        *(void**)node = node;
        void* head = self->head;
        *(void**)((uint8_t*)head + 8) = head;
    }
    return self->head != nullptr;
}
}   // namespace ns_BSTList_BSNavmeshInfo_BSTListScrapAllocator_CreateList

// @f4 0x142514da0  bscore/bstlist.inl:1095
namespace ns_BSTList_BSNavmeshInfo_BSTListScrapAllocator_CreateNode {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);
void* ScrapHeap_Allocate(void*, int, int);

void* BSTList_BSNavmeshInfo_BSTListScrapAllocator_CreateNode(void* apArg1, void* aP0)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    void* result = ScrapHeap_Allocate(heap, 0x18, 0x8);
    if (result != 0)
    {
        void* ptr = (char*)result + 0x10;
        if (ptr != 0)
        {
            void* value = *reinterpret_cast<void**>(aP0);
            *reinterpret_cast<void**>(ptr) = value;
        }
    }
    return result;
}
}   // namespace ns_BSTList_BSNavmeshInfo_BSTListScrapAllocator_CreateNode

// @f4 0x142514e00  bscore/bsscraplist.h:58
namespace ns_BSTListScrapAllocator_BSNavmeshInfo_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTListScrapAllocator_BSNavmeshInfo_Deallocate(ScrapAllocator*, void* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apNode);
}
}   // namespace ns_BSTListScrapAllocator_BSNavmeshInfo_Deallocate

// @f4 0x142514e50  bscore/bstlist.inl:1077
extern "C" void MemoryManager_UpdateInitState(void* lock, void* name);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* memoryManager);
extern "C" void ScrapHeap_Deallocate(void* scrapHeap, void* ptr);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

extern "C" void BSTList_BSNavmeshInfo_BSTListScrapAllocator_DestroyList(void** self)
{
    void* ptr = *self;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* scrapHeap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(scrapHeap, ptr);
    *self = nullptr;
}

// @f4 0x142514f10  bscore/bstlist.inl:921
namespace ns_BSTList_BSNavmeshInfo_BSTListScrapAllocator_RemoveFirst {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* heap, void* ptr);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Node {
    Node* next;
    Node* prev;
};

struct List {
    Node* head;
};

extern "C" void BSTList_BSNavmeshInfo_BSTListScrapAllocator_RemoveFirst(List* self)
{
    Node* node = self->head->next;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = nullptr;
    node->next = nullptr;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, node);
}
}   // namespace ns_BSTList_BSNavmeshInfo_BSTListScrapAllocator_RemoveFirst

// @f4 0x142514f80  bspathfinding/BSNavmeshInfoMap.cpp:193
// Returns a null value for this interface slot.
int FindPreferredConnectedNavmeshInfosWithinRadiusVisitor_TraverseDoor()
{
    return 0;
}

// @f4 0x142514f90  bspathfinding/BSNavmeshInfoMap.cpp:173
namespace ns_FindPreferredConnectedNavmeshInfosWithinRadiusVisitor_TraversePortal {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}


template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t Find(const T& arValue) const {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiFound == 0xFFFFFFFF; ++i) {
            if (static_cast<const T*>(data)[i] == arValue) {
                uiFound = i;
            }
        }
        return uiFound;
    }

    void Add(const T& arValue) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        T* pSlot = static_cast<T*>(data) + uiIndex;
        if (pSlot) {
            new (pSlot) T(arValue);
        }
    }
};

static inline float SqrDistance(const NiPoint3& a, const NiPoint3& b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float fDist2D = dy * dy + dx * dx;
    float dz = a.z - b.z;
    return fDist2D + dz * dz;
}

namespace {

class FindPreferredConnectedNavmeshInfosWithinRadiusVisitor {
public:
    virtual ~FindPreferredConnectedNavmeshInfosWithinRadiusVisitor();
    virtual BSContainer::ForEachResult TraversePortal(const BSNavmeshInfo& arSourceInfo, const BSNavmeshInfo& arDestInfo, bool abIsPreferred);

    BSScrapArray<const BSNavmeshInfo*>* pResults;
    const NiPoint3* pCenter;
    float fRadiusSquared;
};

// src: PC_PDB_2019 0x142514f90
BSContainer::ForEachResult FindPreferredConnectedNavmeshInfosWithinRadiusVisitor::TraversePortal(const BSNavmeshInfo& arSourceInfo, const BSNavmeshInfo& arDestInfo, bool abIsPreferred)
{
    BSContainer::ForEachResult eResult = BSContainer::kStop;
    if (abIsPreferred) {
        if (pResults->Find(&arDestInfo) == 0xFFFFFFFF) {
            if (!(SqrDistance(arDestInfo.ApproxLocation, *pCenter) > fRadiusSquared)) {
                pResults->Add(&arDestInfo);
                eResult = BSContainer::kContinue;
            }
        }
    }
    return eResult;
}

} // namespace
}   // namespace ns_FindPreferredConnectedNavmeshInfosWithinRadiusVisitor_TraversePortal
