// Functions of shared/pathfinding/searches/NavMeshSearchFitSphere in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include <new>
#include "shared/BSTObjectArenaHeapAlloc.h"

// @f4 0x140785bb0  shared/pathfinding/searches/NavMeshSearchFitSphere.cpp:116
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

template<class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p) { _InterlockedIncrement(reinterpret_cast<long*>(&p->uiRefCount)); }
    static void Release(T* p) {
        if (p && !p->DecRef())
            delete p;
    }
};

template<class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(other.ptr) {
        if (other.ptr)
            Policy<T>::Acquire(other.ptr);
    }
    ~BSTSmartPointer() {
        Policy<T>::Release(ptr);
    }
    T* ptr;
};

// The shared allocator stores the tagged capacity and the buffer union in ExtendedBuffer.
template<class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {
    typedef BSTSmallArrayHeapAllocator<N * sizeof(T)> Allocator;
    struct Buffer {
        uint32_t capacity;
        union {
            T items[N];
            T* data;
        };
    };
    static_assert(sizeof(Buffer) == sizeof(Allocator), "small array storage");
    Buffer& Storage() { return *reinterpret_cast<Buffer*>(Allocator::ExtendedBuffer); }
    T* Data() { return Storage().capacity & 0x80000000u ? Storage().items : Storage().data; }
public:
    void Clear() {
        if (Data())
            this->size = 0;
    }
    void Add(const T& item) {
        uint32_t index = this->AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this),
                                                Storage().capacity & 0x7fffffffu, sizeof(T));
        if (index != UINT32_MAX)
            new (Data() + index) T(item);
    }
};

class BSNavmesh;
typedef BSTSmartPointer<BSNavmesh> NavmeshPtr;

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbors[3];
    float fHeight;
    uint32_t uiTriangleFlags;
    uint8_t ucTraversalFlags;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const = 0;
    bool GetMatchingTri(uint16_t triangle, int edge, NavmeshPtr& mesh, uint16_t& nextTriangle);
    const BSNavmeshTriangle& Triangle(uint16_t index) const {
        return static_cast<const BSNavmeshTriangle*>(triangles.QBuffer())[index];
    }
    NiPoint3 GetTriangleCenter(uint16_t index) const {
        const BSNavmeshTriangle& triangle = Triangle(index);
        const NiPoint3* p = static_cast<const NiPoint3*>(vertices.QBuffer());
        NiPoint3 center = p[triangle.vertices[0]];
        center += p[triangle.vertices[1]];
        center += p[triangle.vertices[2]];
        center *= 0.333333f;
        return center;
    }
private:
    BSTArray<NiPoint3, BSTArrayHeapAllocator> vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> triangles;
};

struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(BSNavmesh* mesh, uint16_t triangle) : mesh(mesh), triangle(triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other) {
        mesh = other.mesh;
        triangle = other.triangle;
        return *this;
    }
    BSNavmesh* mesh;
    uint16_t triangle;
};

struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(BSNavmesh* mesh, uint16_t triangle, const NiPoint3& position)
        : handle(mesh, triangle), point(position) {}
    BSFastNavmeshTriHandle handle;
    NiPoint3 point;
};

template<class Location, class Edge>
class AStarNode {
public:
    AStarNode() : cost(0), heuristic(0), key(0), parent(nullptr), incoming(nullptr), next(nullptr) {}

    void Unlink() {
        if (incoming)
            *incoming = next;
        if (next)
            next->incoming = incoming;
        incoming = nullptr;
        next = nullptr;
    }

    float cost;
    float heuristic;
    Location location;
    Edge via;
    uint64_t key;
    AStarNode* parent;
    AStarNode** incoming;
    AStarNode* next;
};


template<class T, class Allocator, unsigned Count>
class BSTObjectArena {
public:
    T* Create() { return new (Reserve()) T; }
private:
    void* Reserve();
    struct Page;
    Page* pages;
    Page** tail;
    Page* activePage;
    Page* freePages;
    T* nextSlot;
    T* firstSlot;
    uint32_t count;
};

template<class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool AllowDuplicates>
class BSTBTreePolicy {
    enum { kEntries = (PageBytes - sizeof(void*) - sizeof(uint32_t)) / (sizeof(Entry) + sizeof(void*)) };
    struct Page {
        Entry entries[kEntries];
        Page* children[kEntries + 1];
        uint32_t count;
    };
public:
    bool SetAtImpl(const Key& key, const Value& value);

    bool Find(const Key& key, Value& value) const {
        for (const Page* page = root; page;) {
            uint32_t first = 0;
            uint32_t last = page->count;
            if (last) {
                while (first < last) {
                    uint32_t middle = (first + last) / 2;
                    if (key <= page->entries[middle].key)
                        last = middle;
                    else
                        first = middle + 1;
                }
                if (last < page->count && page->entries[last].key == key) {
                    value = page->entries[last].value;
                    return true;
                }
            }
            page = page->children[last];
        }
        return false;
    }
private:
    uint32_t size;
    uint32_t capacity;
    Page* root;
    Page* freePages;
};

enum CREATE_ASTARNODE_RESULT {
    CreatedNode,
    UpdatedNode,
    UnchangedNode
};

template<class Location, class Edge, unsigned MaxConnections>
class AStarSearch {
public:
    typedef AStarNode<Location, Edge> Node;
    typedef BSTSmallArray<Node*, MaxConnections> Connections;
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const Node* node, Connections& connections) = 0;

protected:
    struct MapEntry {
        uint64_t key;
        Node* value;
    };

    typedef BSTBTreePolicy<uint64_t, Node*, MapEntry, BSTObjectArenaHeapAlloc, 2048, false> NodeMap;
    typedef BSTObjectArena<Node, BSTObjectArenaHeapAlloc, 512> NodeArena;
    struct Creator {
        NodeArena& pool;
        Node* operator()() const { return pool.Create(); }
    };
    // Q14: Keep the map and the arena creator as separate arguments to the inline search.
    static __forceinline CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(NodeMap& nodes, uint64_t key,
                                                                    float cost, const Creator& create, Node*& node) {
        if (!nodes.Find(key, node)) {
            node = create();
            node->key = key;
            node->cost = cost;
            nodes.SetAtImpl(key, node);
            return CreatedNode;
        }
        if (cost >= node->cost)
            return UnchangedNode;
        node->Unlink();
        node->cost = cost;
        return UpdatedNode;
    }

    uint32_t searchState;
    NodeArena arena;
    uint64_t uiUnknown48;
    NodeMap nodes;
    uint64_t uiSearchQueue[21];
    Node* pBestNodeSoFar;
    Node* pLastSearchedNode;
    Node* pStartAStarNode;
    uint64_t uiSearchTimerStart;
    uint64_t uiSearchTimerFreq;
    Connections ConnectedNodes;
    bool bIsRunningInTasklet;
};

class BSPathingAvoidNodeArray;

class NavMeshSearchFitSphere : public AStarSearch<BSFastNavmeshTriLocation, void*, 3> {
public:
    virtual bool GetNodeConnections(const Node* apNode, Connections& arRetNodes);
private:
    NiPoint3 SearchCenter;
    float fSearchRadius;
    float fSphereRadius;
    BSTArray<NavmeshPtr, BSTArrayHeapAllocator> keepMeshesAround;
    BSPathingAvoidNodeArray* pAvoidNodeArray;
    bool bAllowWaterTriangles;
    uint8_t ucActorTraversalFlags;

    static __forceinline void RememberMesh(BSTArray<NavmeshPtr, BSTArrayHeapAllocator>& keepMeshesAround,
                                           const NavmeshPtr& mesh) {
        uint32_t found = UINT32_MAX;
        for (uint32_t i = 0; i < keepMeshesAround.size && found == UINT32_MAX; ++i) {
            if (static_cast<NavmeshPtr*>(keepMeshesAround.QBuffer())[i].ptr == mesh.ptr)
                found = i;
        }
        if (found == UINT32_MAX) {
            uint32_t index = keepMeshesAround.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&keepMeshesAround),
                                                      keepMeshesAround.QAllocSize(), sizeof(NavmeshPtr));
            if (index != UINT32_MAX)
                new (static_cast<NavmeshPtr*>(keepMeshesAround.QBuffer()) + index) NavmeshPtr(mesh);
        }
    }
};

static_assert(sizeof(NavMeshSearchFitSphere) == 424, "search layout");

static inline uint32_t MakeUniqueID(const BSNavmesh* apMesh, uint16_t ausTri)
{
    return (apMesh->GetNavmeshID() << 16) | ausTri;
}

// src: PC_PDB_2019 0x140785bb0
bool NavMeshSearchFitSphere::GetNodeConnections(const Node* apNode, Connections& arRetNodes)
{
    arRetNodes.Clear();
    for (int edge = 0; edge < 3; ++edge) {
        NavmeshPtr spotherMesh;
        uint16_t usotherTri;
        if (apNode->location.handle.mesh->GetMatchingTri(apNode->location.handle.triangle, edge, spotherMesh, usotherTri)) {
            BSNavmesh* mesh = spotherMesh.ptr;
            uint64_t key = MakeUniqueID(mesh, usotherTri);
            if (!apNode->parent || apNode->parent->key != key) {
                const uint8_t options = ucActorTraversalFlags;
                const uint8_t flags = mesh->Triangle(usotherTri).ucTraversalFlags;
                const bool allowRestricted = (options & 8) != 0;
                const bool ground = (flags & 1) != 0;
                const bool allowGround = (options & 16) == 0;
                const bool allowWater = (options & 2) != 0;
                const bool water = (flags & 4) != 0;
                if (!(((flags & 16) && !allowRestricted) || (ground && !allowGround) ||
                    (water && !allowWater && !allowRestricted))) {
                    if (mesh != apNode->location.handle.mesh)
                        RememberMesh(keepMeshesAround, spotherMesh);

                    NiPoint3 point = mesh->GetTriangleCenter(usotherTri);
                    float distance = (point - SearchCenter).Length();
                    if (distance < fSearchRadius) {
                        float cost = apNode->cost + (point - apNode->location.point).Length();
                        Node* pnewNode = nullptr;
                        Creator create = { arena };
                        switch (GetOrCreateAStarNode(nodes, key, cost, create, pnewNode)) {
                        case CreatedNode:
                            pnewNode->location = BSFastNavmeshTriLocation(mesh, usotherTri, point);
                            pnewNode->heuristic = distance;
                            // fall through
                        case UpdatedNode:
                            arRetNodes.Add(pnewNode);
                            break;
                        }
                    }
                }
            }
        }
    }
    return arRetNodes.size != 0;
}
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
