#include "f4_common.h"

#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "BaseFormComponent.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "TESForm.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <math.h>
#include <string.h>
#include <emmintrin.h>
#include <DirectXMath.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "types/BGSLightingTemplate.h"

class ScrapHeap {
public:
    void* Allocate(size_t bytes, size_t alignment);
    void Deallocate(void* ptr);
};

class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();
    ScrapHeap* heap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void* Allocate(size_t size, size_t alignment) { return heap->Allocate(size, alignment); }
};
template<class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        unsigned char storage[sizeof(T) * N];
        Page* next;
        T* items() { return reinterpret_cast<T*>(storage); }
    };
    Page* head;
    Page** tailLink;
    Page* current;
    Page* spare;
    T* nextFree;
    T* first;
    unsigned count;

    BSTObjectArena() : head(0), tailLink(&head), current(0), spare(0), nextFree(0), first(0), count(0) {}
    ~BSTObjectArena();
    struct Iterator {
        T* item;
        Page* page;
        Iterator(T* address, Page* owner) : item(address), page(owner) {}
        static Iterator AtStart(Page* owner, T* start) {
            Iterator position(nullptr, owner);
            if (owner) position.item = start;
            return position;
        }
        T& operator*() const { return *item; }
        bool operator!=(const Iterator& rhs) const { return item != rhs.item; }
        Iterator& operator++() {
            ++item;
            if (item >= page->items() + N) {
                page = page->next;
                if (page) item = page->items();
            }
            return *this;
        }
    };
    Iterator end() const {
        T* address = nextFree;
        if (current && address >= current->items() + N && current->next)
            address = current->next->items();
        return Iterator(address, nullptr);
    }
    Iterator begin() const {
        return first == nextFree ? end() : Iterator::AtStart(head, first);
    }
    T* allocate() {
        if (!current || nextFree == current->items() + N) {
            Page* page = spare;
            if (page) spare = page->next;
            else page = static_cast<Page*>(this->Allocate(sizeof(Page), __alignof(T)));
            if (page) {
                page->next = 0;
                *tailLink = page;
                tailLink = &page->next;
            }
            current = page;
            nextFree = reinterpret_cast<T*>(page);
            if (!first) first = nextFree;
        }
        ++count;
        return nextFree++;
    }
    T* New() { return new (allocate()) T; }
};

namespace BSCoreArray {
// The engine's array with the members this function inlines: the destructor clears the items and frees the block.
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    explicit BSTArray(unsigned auiCount) {
        size = 0;
        if (InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiCount, sizeof(T))) {
            if (auiCount) size = auiCount;
        }
    }
    ~BSTArray() { Clear(); }
    T* begin() { return static_cast<T*>(this->QBuffer()); }
    T& operator[](unsigned auiIndex) { return begin()[auiIndex]; }
    void Clear() {
        T* item = begin();
        if (item) {
            const unsigned count = size;
            for (unsigned i = 0; i < count; ++i, ++item) item->~T();
            this->Deallocate();
            size = 0;
        }
    }
};
}
using BSCoreArray::BSTArray;

class NiNode;
class BSGeometry;
class BSTriShape;
class bhkNPCollisionObject;
class NiAVObject;
class NiObjectNET;
extern "C" void NiObjectNET_SetName_2(NiObjectNET*, const BSFixedString&);
extern "C" void NiObjectNET_SetName(NiObjectNET*, const BSFixedString&);

class NiObject : public NiRefObject {
public:
    virtual void* GetRTTI() const;
    virtual NiNode* AsNodeConst() const;
    virtual NiNode* AsNode();
    virtual void* AsSwitchNode();
    virtual void* AsFadeNode();
    virtual void* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
    virtual void* AsTriStrips();
    virtual BSTriShape* AsTriShape();
    virtual void* AsDynamicTriShape();
    virtual void* AsSegmentedTriShape();
    virtual void* AsSubIndexTriShape();
    virtual void* AsLODTriShape();
    virtual void* AsMeshLODTriShape();
    virtual void* AsMultiIndexTriShape();
    virtual void* AsGeometryGroup();
    virtual void* AsParticleSystem();
    virtual void* AsLines();
    virtual void* AsCollisionObject();
    virtual void* AsBhkNiCollisionObject();
    virtual void* AsBhkCollisionObject();
    virtual void* AsBhkBlendCollisionObject();
    virtual void* AsBhkAttachmentCollisionObject();
    virtual bhkNPCollisionObject* AsNPCollisionObject();
    virtual void* AsPhysicsSystem();
    virtual void* CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual bool IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
};

class bhkPhysicsSystem;
class NiCollisionObject : public NiObject {
public:
    virtual void SetSceneObject(NiAVObject* node);
    NiAVObject* target;
};
class bhkNPCollisionObject : public NiCollisionObject {
public:
    unsigned collisionFlags;
    NiPointer<bhkPhysicsSystem> system;
    unsigned bodyIndex;
    bhkNPCollisionObject(unsigned index, bhkPhysicsSystem& physics);
    static void* operator new(size_t bytes) throw() { return MemoryManager::Instance().Allocate(bytes, 0, false); }
    static void operator delete(void* memory) throw() { MemoryManager::Instance().Deallocate(memory, false); }
};

class NiTimeController;
class NiObjectNET : public NiObject {
public:
    BSFixedString name;
    NiTimeController* extraData;
    BSSimpleList<void*> controllers;
    void SetName(BSFixedString&& newName) { NiObjectNET_SetName_2(this, newName); }
    void SetName(const BSFixedString& newName) { NiObjectNET_SetName(this, newName); }
};
class NiCamera;
struct NiUpdateData {
    float time;
    NiCamera* camera;
    unsigned uflags;
    unsigned ufade;
    unsigned flags;
    NiUpdateData() : time(0.0f), camera(0), uflags(0), ufade(0), flags(0) {}
};
extern "C" void NiAVObject_Update(NiAVObject*, NiUpdateData&);
class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdate();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void OnCameraVisible();
    virtual void PurgeRendererData();
    NiTransform local, world, previousWorld;
    NiNode* parent;
    void* userData;
    NiPointer<NiCollisionObject> collision;
    uint64_t flags;
    NiPoint3 boundCenter;
    float boundRadius;
    bool HasAlwaysDrawFlag() const { return ((flags >> 12) & 1) != 0; }
    void Update(NiUpdateData& data) { NiAVObject_Update(this, data); }
    void SetCollision(NiCollisionObject* object) {
        collision = object;
        // Q14: the member is read back once into a local; this spelling was chosen among equivalent ones.
        NiCollisionObject* current = collision;
        if (current && current->target != this) current->SetSceneObject(this);
    }
    void SetLocalTransform(const NiTransform& source) {
        local.m_Translate = source.m_Translate;
        local.m_Rotate = source.m_Rotate;
        local.m_fScale = fabsf(source.m_fScale);
    }
};

class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject*, bool);
    struct ChildArray {
        virtual ~ChildArray();
        NiAVObject** data;
        unsigned short capacity, freeIndex, size, growBy;
        NiAVObject* operator[](unsigned i) const { return data[i]; }
    } children;
    NiNode(unsigned childCapacity);
    static void* operator new(size_t bytes) throw() { return MemoryManager::Instance().Allocate(bytes, 16, true); }
    static void operator delete(void* memory) throw() { MemoryManager::Instance().Deallocate(memory, true); }
};
class BSFadeNode : public NiNode {
public:
    BSFadeNode();
    NiPoint4 fadeState[8];
};
class BSGeometry : public NiAVObject {
public:
    NiPoint4 modelBound;
    void* skinInstance;
    void* properties[2];
    void* rendererData;
    uint64_t vertexDesc;
    enum Type : unsigned char { MeshLOD = 5 };
    Type geometryType;
};
class BSTriShape : public BSGeometry {
public:
    unsigned triangleCount;
    unsigned GetTriangleCount() const { return triangleCount; }
};

class BSLeafAnimNode;
struct BSMeshCombiner {
    struct ShapeEntry {
        NiPointer<BSTriShape> shape;
        unsigned firstTriangle, numTriangles;
    };
    struct DescEntry {
        void* material;
        BSCoreArray::BSTArray<ShapeEntry> shapes[3];
        uint64_t vertexDesc;
        uint32_t totalVertices, totalTriangles;
        ~DescEntry() {}
    };
    BSCoreArray::BSTArray<DescEntry> descs;
    BSCoreArray::BSTArray<NiPointer<BSLeafAnimNode> > animNodes;
    bool combined;
    BSMeshCombiner() : combined(false) {}
    ~BSMeshCombiner() {}
    void AddTriShape(BSTriShape*, bool, unsigned short, unsigned, unsigned, class BSLeafAnimNode*, unsigned*);
    void AddLODTriShape(class BSMeshLODTriShape*, bool, BSLeafAnimNode*);
    NiNode* DoCombine(const char*);
};
class BSMeshLODTriShape : public BSTriShape {};
class BSLeafAnimNode : public NiNode {};
// Q14: stand-in for the per-shape body the game inlines (BSMeshCombiner::AddLODTriShape or AddTriShape).
static inline void AddGeometry(BSMeshCombiner& combiner, BSTriShape* shape) {
    if (shape->geometryType == BSGeometry::MeshLOD) combiner.AddLODTriShape(static_cast<BSMeshLODTriShape*>(shape), false, 0);
    else {
        const unsigned count = shape->GetTriangleCount();
        combiner.AddTriShape(shape, false, 0, count, 0, 0, 0);
    }
}
enum VisitControl { VisitContinue, VisitStop, VisitSkipChildren };
struct GeometryVisitor {
    BSMeshCombiner& meshcombiner;
    BSLeafAnimNode*& animNode;
    VisitControl operator()(BSGeometry* geometry) const {
        if (BSTriShape* shape = geometry->AsTriShape()) {
            if (shape->geometryType == BSGeometry::MeshLOD) meshcombiner.AddLODTriShape(static_cast<BSMeshLODTriShape*>(shape), false, animNode);
            else {
                BSLeafAnimNode* anim = animNode;
                unsigned count = shape->GetTriangleCount();
                meshcombiner.AddTriShape(shape, false, 0, count, 0, anim, 0);
            }
        }
        return VisitContinue;
    }
};
extern "C" VisitControl BSVisit_TraverseScenegraphGeometries_lambda_9ff6a16c(NiAVObject*, const GeometryVisitor&);
// Q14: first level of BSVisit::TraverseScenegraphGeometries<lambda>, inlined in the game; deeper levels call its copy.
static inline VisitControl VisitGeometries(NiAVObject* object, const GeometryVisitor& visit) {
    VisitControl result = VisitContinue;
    if (object) {
        if (BSGeometry* geometry = object->AsGeometry()) result = visit(geometry);
        else if (NiNode* node = object->AsNode()) {
            const unsigned count = node->children.freeIndex;
            for (unsigned i = 0; i < count && result != VisitStop; ++i)
                result = BSVisit_TraverseScenegraphGeometries_lambda_9ff6a16c(node->children[i], visit);
        }
    }
    return result;
}

struct hknpBodyCinfo {
    const hkReferencedObject* shape;
    uint32_t reservedBodyId, motionId;
    uint64_t bodyFlags, materialAndFilter, userData, name;
    hkVector4f position;
    hkQuaternionf orientation;
    hkVector4f massSettings;
    hknpBodyCinfo();
    hknpBodyCinfo& operator=(const hknpBodyCinfo&);
};
struct hknpMotionCinfo;
namespace hkTrait {
    template<> struct IsPodType<hknpMotionCinfo> : TypeIsPod {};
}
class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hkArray<class hknpMaterial> materials;
    hkArray<class hknpMotionProperties> motionProperties;
    hkArray<hknpMotionCinfo> motions;
    hkArray<hknpBodyCinfo> bodies;
};
class bhkPhysicsSystem : public NiObject {
public:
    virtual bhkPhysicsSystem* CloneSubset(const BSTArray<unsigned, BSScrapArrayAllocator>& indices);
    unsigned GetNumMotionCinfo() const;
    hknpPhysicsSystemData* AccessSystemData();
};
extern "C" const hknpBodyCinfo& bhkPhysicsSystem_GetBodyCinfo(const bhkPhysicsSystem*, unsigned);
extern "C" unsigned bhkPhysicsSystem_GetNumBodies(bhkPhysicsSystem*);
extern __m128 vBS2HkScaleSC_TESObjectCELL;
// Q14: one rotation row as a Havok column (mask of the w lane), as the inlined conversion does.
static inline __m128 RotationColumn(const NiPoint4& row) {
    return DirectX::XMVectorAndInt(_mm_load_ps(row.m_pt), DirectX::g_XMMask3);
}
// Q14: the inlined NiTransform to hkTransformf conversion (rotation rows, translation scaled to Havok units).
static inline void ToHavokTransform(const NiTransform& world, hkTransformf& converted) {
    hkRotationf& rotation = converted.getRotation();
    rotation.getColumn<0>().m_quad = RotationColumn(world.m_Rotate.m_pEntry[0]);
    rotation.getColumn<1>().m_quad = RotationColumn(world.m_Rotate.m_pEntry[1]);
    rotation.getColumn<2>().m_quad = RotationColumn(world.m_Rotate.m_pEntry[2]);
    const __m128 translation = _mm_mul_ps(_mm_load_ps(&world.m_Translate.x), vBS2HkScaleSC_TESObjectCELL);
    converted.getTranslation().m_quad = DirectX::XMVectorOrInt(translation, DirectX::g_XMIdentityR3);
}

typedef BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 64> CollisionArena;
extern "C" void BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_dtor(CollisionArena*);
template<> inline BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 64>::~BSTObjectArena() { BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_dtor(this); }
struct CollisionVisitor { bool& combine; CollisionArena& objects; void* context; };
extern "C" VisitControl TESObjectCELL_lambda_afb79482_operator_call(const CollisionVisitor&, bhkNPCollisionObject*);
extern "C" VisitControl BSVisit_TraverseScenegraphNPCollision_lambda_afb79482(NiAVObject*, const CollisionVisitor&);
// Q14: first level of BSVisit::TraverseScenegraphNPCollision<lambda>, inlined in the game; deeper levels call its copy.
static inline VisitControl VisitCollision(NiAVObject* source, const CollisionVisitor& visit) {
    VisitControl result = VisitContinue;
    if (source) {
        NiCollisionObject* object = source->collision;
        if (object && object->AsNPCollisionObject()) result = TESObjectCELL_lambda_afb79482_operator_call(visit, static_cast<bhkNPCollisionObject*>(object));
        if (result != VisitSkipChildren) {
            if (NiNode* node = source->AsNode()) {
                const unsigned count = node->children.freeIndex;
                for (unsigned i = 0; i < count && result != VisitStop; ++i)
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_afb79482(node->children[i], visit);
            }
        }
    }
    return result;
}
template<class Key> struct BSTScatterTableDefaultHashPolicy {};
template<class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};
template<class Entry>
class BSTScatterTableScrapAllocator {
public:
    BSTScatterTableScrapAllocator() : heap(MemoryManager::Instance().GetThreadScrapHeap()), entries(0) {}
    ScrapHeap* heap;
    Entry* entries;
};
template<class Key, class Value, class Storage, class Hash, class Alloc, unsigned MinSize>
struct BSTScatterTableTraits {
    typedef Alloc Allocator;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
    typedef Key KeyType;
    typedef Value ValueType;
};
typedef BSTScatterTableEntry<bhkPhysicsSystem*, bhkPhysicsSystem*, BSTScatterTableDefaultKVStorage> SystemEntry;
typedef BSTScatterTableTraits<bhkPhysicsSystem*, bhkPhysicsSystem*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem*>, BSTScatterTableScrapAllocator<SystemEntry>, 8> SystemTraits;
extern unsigned BSTScatterTableKernel_deadbeef_bhkPhysicsSystem_BSTScatterTableScrapAllocator;
namespace BSCRC32 { void GenerateCRC(unsigned&, uintptr_t, unsigned); }
extern "C" void BSTScatterTableKernel_NoOpFunctor_bhkPhysicsSystem_BSTScatterTableScrapAllocator(bhkPhysicsSystem* const&, bhkPhysicsSystem* const&);
template<class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    struct NoOpPreviousValueFunctor { void operator()(const Value&) const {} };
    template<class Previous> bool SetAt(Entry*, unsigned, const Key&, const Value&, Previous&);
    BSTScatterTableKernel() : capacity(0), freeCount(0), freeIndex(0), sentinel(reinterpret_cast<Entry*>(&BSTScatterTableKernel_deadbeef_bhkPhysicsSystem_BSTScatterTableScrapAllocator)) {}
    unsigned allocatorState, capacity, freeCount, freeIndex;
    Entry* sentinel;
    bool GetAt(Entry* entries, unsigned hash, const Key& key, Value& result) const {
        Entry* found = 0;
        if (entries) {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) { found = entry; break; }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        const bool present = found != 0;
        if (present) result = found->value;
        return present;
    }
};
// Q14: the game keeps this table at a 16-byte aligned frame slot with the next record 0x30 bytes on, so the stand-in
// table type is declared 16-byte aligned (its real declaration is not in the kit).
template<class Traits>
class __declspec(align(16)) BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typename Traits::Allocator allocator;
    void Rehash();
public:
    ~BSTScatterTableBase() {
        Entry* const entries = allocator.entries;
        ScrapHeap* const heap = allocator.heap;
        // Q14: the slot count is taken into a counter before the entries test.
        unsigned left = capacity;
        if (entries) {
            Entry* entry = entries;
            for (; left--; ++entry) {
                if (entry->next) {
                    BSTScatterTableKernel_NoOpFunctor_bhkPhysicsSystem_BSTScatterTableScrapAllocator(entry->key, entry->value);
                    entry->next = 0;
                }
            }
            heap->Deallocate(entries);
        }
    }
    bool lookup(const Key& key, Value& result) const {
        return GetAt(allocator.entries, Hash(key), key, result);
    }
    void insert(const Key& key, const Value& value) {
        NoOpPreviousValueFunctor previous;
        const unsigned hash = Hash(key);
        while (!SetAt(allocator.entries, hash, key, value, previous)) Rehash();
    }
    static unsigned Hash(const Key& key) {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(key), 0);
        return hash;
    }
};
// Q14: simplified stand-in body for SetAt, not verified: it shows the caller that the table address is not kept. The
// free slot search is written in place, where the real member calls GetFreeEntry.
template<class Traits>
template<class Previous>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* entries, unsigned hash, const Key& key, const Value& value, Previous& prev) {
    if (!entries) return false;
    const unsigned mask = capacity - 1;
    Entry* slot = &entries[hash & mask];
    if (!slot->next) {
        slot->key = key;
        slot->value = value;
        slot->next = sentinel;
        --freeCount;
        return true;
    }
    Entry* cur = slot;
    do {
        if (cur->key == key) {
            prev(cur->value);
            cur->value = value;
            return true;
        }
        cur = cur->next;
    } while (cur && cur != sentinel);
    if (!freeCount) return false;
    // Free slot search below the last free index, then above it.
    unsigned idx = freeIndex;
    Entry* freeEntry = 0;
    while (idx > 0) {
        --idx;
        if (!entries[idx].next) { freeEntry = &entries[idx]; break; }
    }
    if (!freeEntry) {
        idx = capacity;
        while (idx > freeIndex) {
            --idx;
            if (!entries[idx].next) { freeEntry = &entries[idx]; break; }
        }
    }
    if (!freeEntry) return false;
    freeIndex = idx;
    --freeCount;
    unsigned otherHash;
    BSCRC32::GenerateCRC(otherHash, reinterpret_cast<uintptr_t>(slot->key), 0);
    Entry* home = &entries[otherHash & mask];
    if (home == slot) {
        freeEntry->key = key;
        freeEntry->value = value;
        freeEntry->next = slot->next;
        slot->next = freeEntry;
    } else {
        Entry* p = home;
        while (p && p->next != slot) p = p->next;
        if (p) {
            memcpy_s(freeEntry, sizeof(Entry), slot, sizeof(Entry));
            p->next = freeEntry;
            slot->key = key;
            slot->value = value;
            slot->next = sentinel;
        }
    }
    return true;
}
// Q14: simplified stand-in body for Rehash, not verified: entries are re-added through SetAt.
template<class Traits>
void BSTScatterTableBase<Traits>::Rehash() {
    unsigned oldCap = capacity;
    Entry* oldEntries = allocator.entries;
    unsigned newCap = oldCap ? (oldCap * 2) : 8;
    Entry* newEntries = static_cast<Entry*>(allocator.heap->Allocate(sizeof(Entry) * newCap, 16));
    capacity = newCap;
    freeCount = newCap;
    allocator.entries = newEntries;
    freeIndex = newCap;
    if (newEntries) {
        for (unsigned i = 0; i < newCap; ++i) newEntries[i].next = 0;
    }
    if (oldEntries) {
        NoOpPreviousValueFunctor prev;
        for (unsigned i = 0; i < oldCap; ++i) {
            if (oldEntries[i].next) {
                unsigned h;
                BSCRC32::GenerateCRC(h, reinterpret_cast<uintptr_t>(oldEntries[i].key), 0);
                SetAt(newEntries, h, oldEntries[i].key, oldEntries[i].value, prev);
            }
        }
        allocator.heap->Deallocate(oldEntries);
    }
}
typedef BSTScatterTableBase<SystemTraits> SystemMap;

// Q14: stand-in for the per-key build data (three object arenas) the lambda receives.
struct MeshBuildData {
    BSTObjectArena<BSTriShape*, BSTObjectArenaScrapAlloc, 32> shapes;
    BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32> collisionNodes;
    BSTObjectArena<BSLeafAnimNode*, BSTObjectArenaScrapAlloc, 32> animNodes;
};
class BSPortalGraph {
public:
    void AttachAlwaysRenderChild(NiAVObject*);
};
class TESWorldSpace {
public:
    BSPortalGraph* GetPortalGraph();
};
class bhkWorld {
public:
    bool AddObjects(NiAVObject*, bool, bool, unsigned, bool, const struct bhkIAddToWorld*);
};
class ExtraDataList {
public:
    bhkWorld* GetbhkWorld() const;
};
extern bhkWorld** BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
class QueuedFile;
struct EXTERIOR_DATA;
class TESObjectLAND;
namespace BGSCombinedCellGeometryDB {
struct Entry;
struct Handle { Entry* pEntry; };
}
// The data a cell keeps while it is loaded; members whose meaning is not known are named by offset.
struct LOADED_CELL_DATA {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t EmittanceSourceRefMap_pTerminator;
    uint64_t unk020;
    uint64_t EmittanceSourceRefMap_pTable;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t EmittanceLightRefMap_pTerminator;
    uint64_t unk050;
    uint64_t EmittanceLightRefMap_pTable;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t MultiboundRefMap_pTerminator;
    uint64_t unk080;
    uint64_t MultiboundRefMap_pTable;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t RefMultiboundMap_pTerminator;
    uint64_t unk0B0;
    uint64_t RefMultiboundMap_pTable;
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> CombinedGeometryA;   // 0C0
    uint64_t AttachedTransitionCellA_pBuffer;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t AnimatedRefA_pBuffer;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t FlickeringLightA_pBuffer;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t MovingRefs_pBuffer;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t DecalRefsA_pBuffer;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t SkyActorsA_pBuffer;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t FlightAvoidAreasA_pBuffer;
    uint64_t unk170;
    uint64_t unk178;
    BSReadWriteLock kWaterLock;                                             // 180
    BGSCombinedCellGeometryDB::Handle hCombinedGeometry;                    // 188
    NiPointer<QueuedFile> spCombinedGeometryFile;                           // 190
    uint64_t unk198;
    uint64_t ActivatingRefs_m_pkNext;
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > WaterRefs;   // 1A8
    BSPortalGraph* pPortalGraph;                                            // 1B8
};
class TESFullName : public BaseFormComponent {
public:
    BSFixedString sFullName;
};
class NavMeshArray;
class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;             // 30
    BSSpinLock GrassTaskLock;               // 38
    unsigned short sCellFlags;              // 40
    unsigned short sCellGameFlags;          // 42
    unsigned char cCellState;               // 44
    bool bAutoWaterLoaded;                  // 45
    bool bCellDetached;                     // 46
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;   // 48
    EXTERIOR_DATA* pCellDataExterior;       // 50
    TESObjectLAND* pCellLand;               // 58
    float fWaterHeight;                     // 60
    NavMeshArray* pNavMeshes;                       // 68
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;   // 70
    void* spAutoWater;                      // 88
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t WaterSet_pTerminator;
    uint64_t unkB0;
    uint64_t WaterSet_pTable;
    BSSpinLock kSpinLock;                   // C0
    TESWorldSpace* pWorldSpace;             // C8
    LOADED_CELL_DATA* pLoadedData;          // D0
    BGSLightingTemplate* pLightingTemplate; // D8
    void* hVisibilityData;                  // E0
    unsigned RootVisibilityCellID;          // E8
    unsigned short usVisCalcDate;           // EC
    unsigned short usPreCombineDate;        // EE
    BSPortalGraph* GetPortalGraph() const {
        if (pLoadedData && pLoadedData->pPortalGraph) return pLoadedData->pPortalGraph;
        if (!(sCellFlags & 1) && pWorldSpace) return pWorldSpace->GetPortalGraph();
        return 0;
    }
    bhkWorld* GetPhysicsWorld() const {
        return (sCellFlags & 1) ? spExtraList.pPtr->GetbhkWorld() : *BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
    }
};
// Q14: stand-in for the cell data that keeps the combined keys; Append is the inlined BSTArray<unsigned>::Add.
struct CombinedKeyList {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    BSTArray<unsigned, BSTArrayHeapAllocator> keys;
    static void Append(BSTArray<unsigned, BSTArrayHeapAllocator>& keys, const unsigned& key) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&keys);
        unsigned index = keys.AddUninitialized(allocator, keys.QAllocSize(), sizeof(unsigned));
        if (index != ~0u) new (static_cast<unsigned*>(keys.QBuffer()) + index) unsigned(key);
    }
};
class lambda_d9f67374fabd858d6f53c7d65ae3d1a3 {
public:
    TESObjectCELL* cell;
    void* meshContext;
    void* collisionContext;
    BSTObjectArena<hknpBodyCinfo, BSTObjectArenaScrapAlloc, 32>& bodyInfos;
    CombinedKeyList*& combined;
    int operator()(unsigned auiKey, MeshBuildData& arData, NiNode* apAttach) const;
};
struct ChildVisitor {
    const lambda_d9f67374fabd858d6f53c7d65ae3d1a3* build;
    const unsigned& key;
    unsigned& child;
    const NiPointer<BSFadeNode>& root;
    NiNode* const& attach;
    ChildVisitor(const lambda_d9f67374fabd858d6f53c7d65ae3d1a3* owner, const unsigned& meshKey,
                 unsigned& childIndex, const NiPointer<BSFadeNode>& topRoot, NiNode* const& attachment)
        : build(owner), key(meshKey), child(childIndex), root(topRoot), attach(attachment) {}
};
struct BSXFlags : NiObject { BSFixedString name; unsigned flags; };
struct CreateCollisionFlags {};
extern "C" int BSsprintf_char_uint64(char*, size_t, const char*, ...);
extern "C" BSXFlags* NiObjectNET_GetOrCreateExtraData_lambda_d3d174a3(NiAVObject*, const BSFixedString&, const CreateCollisionFlags&);
extern BSFixedString BSXFlags_TagS;
extern "C" void NiNode_ForEachChild_lambda_0693e0c7(NiNode*, const ChildVisitor&);
// Q14: element construction step of the array's Add below: a const reference in, one new reference taken.
static inline void ConstructNode(NiPointer<NiNode>* slot, const NiPointer<NiNode>& item) {
    new (slot) NiPointer<NiNode>(item);
}
// BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::Add<NiPointer<BSFadeNode> >, a template member of this unit.
// @f4-second-body 0x1403cd3c0
extern "C" unsigned BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add_NiPointer_BSFadeNode(BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>* nodes, NiPointer<BSFadeNode> node) {
    const unsigned index = nodes->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(nodes), nodes->QAllocSize(), sizeof(NiPointer<NiNode>));
    if (index != ~0u) ConstructNode(nodes->begin() + index, NiPointer<NiNode>(node));
    return index;
}

// src: PC_PDB_2019 0x1403cae20
int lambda_d9f67374fabd858d6f53c7d65ae3d1a3::operator()(unsigned auiKey, MeshBuildData& arData, NiNode* apAttach) const
{
    if (!arData.shapes.count && !arData.animNodes.count) return 1;
    NiPointer<BSFadeNode> ptoproot = new BSFadeNode;
    char pname[260];
    BSsprintf_char_uint64(pname, sizeof(pname), "%08X_%08X_OC", cell->GetFormID() & 0xffffff, auiKey);
    ptoproot->SetName(BSFixedString(pname));
    BSMeshCombiner meshcombiner;
    for (auto shape : arData.shapes) AddGeometry(meshcombiner, shape);
    for (auto pAnimNode : arData.animNodes) {
        if (pAnimNode) {
            GeometryVisitor visitor = {meshcombiner, pAnimNode};
            VisitGeometries(pAnimNode, visitor);
        }
    }
    NiPointer<NiNode> combinedMesh = meshcombiner.DoCombine(0);
    ptoproot->AttachChild(combinedMesh, true);
    if (combinedMesh->HasAlwaysDrawFlag()) ptoproot->flags |= 0x1000;
    if (arData.collisionNodes.count) {
        unsigned attached = 0;
        NiPointer<NiNode> physicsRoot = new NiNode(0);
        physicsRoot->SetName(BSFixedString("HavokRoot"));
        for (NiPointer<NiAVObject> source : arData.collisionNodes) {
            bool combine = true;
            CollisionArena combineColObjA;
            CollisionVisitor visitor = {combine, combineColObjA, collisionContext};
            VisitCollision(source, visitor);
            if (combine) {
                // Q14: the explicit-iterator form of this loop was chosen among equivalent spellings.
                for (auto it = combineColObjA.begin(), stop = combineColObjA.end(); it != stop; ++it) {
                    bhkNPCollisionObject* object = *it;
                    hknpBodyCinfo* body = bodyInfos.New();
                    *body = bhkPhysicsSystem_GetBodyCinfo(object->system, object->bodyIndex);
                    hkTransformf bodyTransfWS;
                    ToHavokTransform(object->target->world, bodyTransfWS);
                    body->position = bodyTransfWS.getTranslation();
                    body->orientation.set(bodyTransfWS.getRotation());
                    body->shape->addReference();
                }
            } else {
                SystemMap oldDynamicNewStaticSystemMap;
                // Q14: the explicit-iterator form of this loop was chosen among equivalent spellings.
                for (auto it = combineColObjA.begin(), stop = combineColObjA.end(); it != stop; ++it) {
                    // Q14: the object kept for its data and the object to attach are both taken from the iterator.
                    bhkNPCollisionObject* object = *it;
                    bhkNPCollisionObject* collision = *it;
                    if (object->system && object->system->GetNumMotionCinfo()) {
                        bhkPhysicsSystem* poldSystem = object->system;
                        bhkPhysicsSystem* pnewSystem;
                        if (!oldDynamicNewStaticSystemMap.lookup(poldSystem, pnewSystem)) {
                            unsigned count = bhkPhysicsSystem_GetNumBodies(poldSystem);
                            BSTArray<unsigned, BSScrapArrayAllocator> bodyIdxA(count);
                            for (unsigned i = 0; i < count; ++i) bodyIdxA[i] = i;
                            pnewSystem = object->system->CloneSubset(bodyIdxA);
                            for (unsigned i = 0; i < count; ++i) pnewSystem->AccessSystemData()->bodies.begin()[i].motionId = 0x7fffffff;
                            pnewSystem->AccessSystemData()->motions.clear();
                            oldDynamicNewStaticSystemMap.insert(poldSystem, pnewSystem);
                        }
                        collision = new bhkNPCollisionObject(object->bodyIndex, *pnewSystem);
                    }
                    NiAVObject* owner = object->target;
                    NiPointer<NiNode> child = new NiNode(0);
                    child->SetName(owner->name);
                    child->SetCollision(collision);
                    child->SetLocalTransform(owner->world);
                    physicsRoot->AttachChild(child, true);
                    owner->SetCollision(0);
                    ++attached;
                }
            }
        }
        if (attached) {
            ptoproot->AttachChild(physicsRoot, true);
            CreateCollisionFlags createFlags;
            NiObjectNET_GetOrCreateExtraData_lambda_d3d174a3(ptoproot, BSXFlags_TagS, createFlags)->flags |= 2;
        }
    }
    unsigned uichild = 0;
    NiNode_ForEachChild_lambda_0693e0c7(combinedMesh, ChildVisitor(this, auiKey, uichild, ptoproot, apAttach));
    if (apAttach) apAttach->AttachChild(ptoproot, true);
    else cell->GetPortalGraph()->AttachAlwaysRenderChild(ptoproot);
    BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add_NiPointer_BSFadeNode(&cell->pLoadedData->CombinedGeometryA, ptoproot);
    NiUpdateData ud;
    ptoproot->Update(ud);
    CombinedKeyList::Append(combined->keys, auiKey);
    cell->GetPhysicsWorld()->AddObjects(ptoproot, true, false, 7, false, 0);
    return 1;
}
