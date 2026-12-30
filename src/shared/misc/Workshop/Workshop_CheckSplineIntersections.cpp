#include "f4_common.h"
#include "Workshop_ContextData.h"
#include "TESObjectREFR.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include "NiAVObject.h"
#include "hknpCollisionTypes.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/bhkNPCollisionObject.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"

class TESObjectCELL;
class TESWorldSpace;



template <class T, class Allocator, unsigned PageSize>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        T buffer[PageSize];
        Page* next;
    };

    struct Iterator {
        T* position;
        Page* page;

        Iterator(T* pos, Page* current) : position(pos), page(current) {}

        T& operator*() const { return *position; }
        bool operator!=(Iterator rhs) const { return position != rhs.position; }

        Iterator& operator++()
        {
            T* pageEnd = page->buffer + PageSize;
            ++position;
            if (position >= pageEnd) {
                page = page->next;
                if (page)
                    position = page->buffer;
            }
            return *this;
        }
    };

    Page* head;
    Page** tail;
    Page* current;
    Page* available;
    T* cursor;
    T* first;
    unsigned count;

    BSTObjectArena()
        : head(0), tail(&head), current(0), available(0), cursor(0), first(0), count(0) {}

    ~BSTObjectArena();

    unsigned Add(const T& value)
    {
        T* slot = Reserve();
        if (slot)
            new (slot) T(value);
        return count - 1;
    }

    Iterator begin() const
    {
        return first == cursor ? end() : Iterator(head ? first : 0, head);
    }

    Iterator end() const
    {
        T* position = cursor;
        if (current && position >= current->buffer + PageSize && current->next)
            position = current->next->buffer;
        return Iterator(position, 0);
    }

    // Balance the temporary handle reference after inserting the non-owning pointer.
    struct AddedReference {
        T pointer;
        explicit AddedReference(T value) : pointer(value) {}
        ~AddedReference() { pointer->BSHandleRefObject::DecRefCount(); }
    };

    void AddAndRelease(const T& value)
    {
        T* slot = Reserve();
        AddedReference ref(value);
        if (slot)
            new (slot) T(ref.pointer);
    }

private:
    Page* AppendPage()
    {
        Page* page = available;
        if (page)
            available = page->next;
        else
            page = static_cast<Page*>(this->Allocate(sizeof(Page)));
        if (page) {
            page->next = 0;
            *tail = page;
            tail = &page->next;
            current = page;
        } else {
            current = 0;
        }
        return current;
    }

    T* Reserve()
    {
        if (!current || cursor == current->buffer + PageSize) {
            T* start = reinterpret_cast<T*>(AppendPage());
            first = first ? first : start;
            cursor = start;
        }
        ++count;
        T* slot = cursor;
        cursor = slot + 1;
        return slot;
    }
};

typedef BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> ReferenceArena;
typedef BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32> BodyArena;
typedef BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32> BodyIdArena;

// Shared TESObjectREFR has no declarations for IsSpline or the primary Get3D slot.
bool TESObjectREFR_IsSpline(const TESObjectREFR*);
static NiAVObject* Get3D(TESObjectREFR& ref)
{
    typedef NiAVObject* (*GetObject)(TESObjectREFR*);
    return (*reinterpret_cast<GetObject**>(&ref))[140](&ref);
}

struct ReferencePtr {
    TESObjectREFR* pointer;

    ReferencePtr() : pointer(0) {}

    ~ReferencePtr()
    {
        if (pointer)
            pointer->BSHandleRefObject::DecRefCount();
    }
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(unsigned* handle, TESObjectREFR** out);
extern unsigned Workshop_hCurrentPowerConnection;


struct hknpCollisionFilter;
struct hknpClosestPointsQuery {
    hknpCollisionFilter* filter;
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
    uint8_t levelOfDetail;
    const hknpShape* shape;
    float maxDistance;
    const hknpBody* body;

    explicit hknpClosestPointsQuery(const hknpShape* value)
    {
        shape = value;
        materialId = 0xffff;
        collisionFilterInfo = 0;
        userData = 0;
        filter = 0;
        levelOfDetail = 0;
        maxDistance = 0.0f;
        body = 0;
    }
};

extern const unsigned char hknpBSCustomCollisionFilter_vftable[];
struct hknpCollisionFilter {
    const void* vtable;
    uint32_t sizeAndRefCount;
    uint32_t reserved;
    uint8_t type;
};

struct hknpBSCustomCollisionFilter : hknpCollisionFilter {
    uint64_t collideAgainstLayers;
    uint32_t customFilter;
    bool ignoreNoCollisionFlag;

    hknpBSCustomCollisionFilter(uint64_t layers, uint32_t filter, bool ignore)
    {
        ignoreNoCollisionFlag = ignore;
        sizeAndRefCount = (0xffffu << 16) | 1;
        type = 4;
        vtable = hknpBSCustomCollisionFilter_vftable;
        collideAgainstLayers = layers;
        customFilter = filter;
    }
};

extern const unsigned char hkBaseObject_vftable[];
extern const __m128 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector {
public:
    const void* vtable;
    unsigned hints;
    __m128 earlyOutThreshold;

    ~hknpCollisionQueryCollector() { vtable = hkBaseObject_vftable; }
};

struct hknpCollisionResult {
    struct BodyInfo {
        unsigned bodyId;
        uint16_t materialId;
        unsigned shapeKey;
        unsigned collisionFilterInfo;
        uint64_t userData;

        void Reset()
        {
            bodyId = 0x7fffffff;
            shapeKey = 0xffffffff;
            materialId = 0xffff;
            collisionFilterInfo = 0;
            userData = 0;
        }
    };

    __m128 position;
    __m128 normal;
    float fraction;
    BodyInfo queryBody;
    BodyInfo hitBody;
    unsigned queryType;
    unsigned hitResult;
};

struct hknpAnyHitCollector : hknpCollisionQueryCollector {
    hknpCollisionResult hit;
    uint8_t hasHit;

    void Reset()
    {
        earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
        hit.position = _mm_setzero_ps();
        hit.normal = _mm_setzero_ps();
        hit.queryType = 0;
        hit.hitResult = 0;
        hit.fraction = 3.40282002e38f;
        hit.queryBody.Reset();
        hit.hitBody.Reset();
        hasHit = false;
    }
};

class hknpWorld {
public:
    void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& transform,
                          hknpCollisionQueryCollector* collector) const;
};

class hknpBSWorld : public hknpWorld {};
void hknpBSWorld_markForRead(const hknpBSWorld* world);
void hknpBSWorld_unmarkForRead(const hknpBSWorld* world);
void hknpBSWorld_unmarkForWrite(const hknpBSWorld* world);
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

struct bhkAutoWorldMark {
    enum MarkType { Read, Write, Empty };
    const hknpBSWorld* world;
    MarkType mark;

    explicit bhkAutoWorldMark(const hknpBSWorld& target) : world(&target), mark(Read)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            hknpBSWorld_markForRead(&target);
        } else {
            world = 0;
            mark = Empty;
        }
    }

    ~bhkAutoWorldMark()
    {
        if (world) {
            if (mark == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

class bhkWorld {
public:
    unsigned char worldData[0x60];
    const hknpBSWorld* world;
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

void bhkUtilFunctions_GatherNPCollisionObjects(NiAVObject* root, BodyArena* bodies);
extern const unsigned hknpBSCustomCollisionFilter_QueryFilterValueSC;

namespace Workshop {

struct hknpWorkshopIntersectCollector : hknpAnyHitCollector {
    hknpWorkshopIntersectCollector(const hknpBSWorld& world, ReferenceArena& ignoreRefs,
                                   bool sinkable, BodyIdArena* ignoreBodies);

    BodyIdArena ignoreBodies;
    const hknpBSWorld* physicsWorld;
    bool sinkable;
    bool ignoreSplineIntersections;
};

static_assert(sizeof(hknpWorkshopIntersectCollector)==224 && sizeof(BodyArena)==64, "collector");
static_assert(sizeof(hknpClosestPointsQuery)==56 && sizeof(hknpBSCustomCollisionFilter)==40, "query");
// src: PC_PDB_2019 0x1401fb870
bool CheckSplineIntersections(const ContextData& arContext, TESObjectREFR& arSpline,
                              TESObjectREFR* apEndpoint1, TESObjectREFR* apEndpoint2)
{
    bool hit = false;
    NiAVObject* root = TESObjectREFR_IsSpline(&arSpline) ? Get3D(arSpline) : 0;
    if (root) {
        BodyArena bodyA;
        bhkUtilFunctions_GatherNPCollisionObjects(root, &bodyA);
        bhkWorld* parentWorld = arContext.pParentCell ? arContext.pParentCell->GetHavokWorld() : 0;
        if (parentWorld) {
            const hknpBSWorld* physicsWorld = parentWorld->world;
            if (physicsWorld && bodyA.count) {
                const hknpBSWorld& world = *physicsWorld;
                ReferenceArena ignoreIntersectRefsA;
                ignoreIntersectRefsA.Add(&arSpline);
                if (apEndpoint1)
                    ignoreIntersectRefsA.Add(apEndpoint1);
                if (apEndpoint2)
                    ignoreIntersectRefsA.Add(apEndpoint2);

                ReferencePtr powerConnection;
                TESObjectREFR* spcurrent = 0;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&Workshop_hCurrentPowerConnection, &spcurrent);
                powerConnection.pointer = spcurrent;
                if (spcurrent) {
                    spcurrent->BSHandleRefObject::IncRefCount();
                    ignoreIntersectRefsA.AddAndRelease(spcurrent);
                    powerConnection.pointer = spcurrent;
                }

                hknpWorkshopIntersectCollector collector(world, ignoreIntersectRefsA, false, 0);
                BodyArena::Iterator body = bodyA.begin();
                while (body != bodyA.end() && !hit) {
                    collector.Reset();
                    const hknpShape* shape = (*body)->GetShape();
                    bhkNPCollisionObject* active = *body;
                    hknpClosestPointsQuery query(shape);
                    hkTransformf bodyTransf;
                    if (active->GetTransform(bodyTransf)) {
                        query.collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
                        hknpBSCustomCollisionFilter customFilter(0x20000616, 0x60000, false);
                        query.filter = &customFilter;
                        bhkAutoWorldMark readMark(world);
                        world.getClosestPoints(query, bodyTransf, &collector);
                    }
                    hit = collector.hasHit != 0;
                    ++body;
                }
            }
        }
    }
    return hit;
}
}


