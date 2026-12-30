#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "NiTransform.h"
#include "Actor.h"
#include "Workshop_ContextData.h"
#include "Workshop_PlacementItemData.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include <intrin.h>
#include <math.h>
#include <windows.h>
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/HandleManager.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/ExtraDataList.h"

extern uint8_t Workshop_ExpandActiveEditRequested;
extern uint8_t Workshop_MultiSelect;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > WorkshopRefHandle;
extern WorkshopRefHandle Workshop_hPlacementItem;
extern BGSKeyword* WorkshopStackedItemParentObject_pForm;
extern BGSKeyword* Workshop_WorkshopItemKeyword_pForm;
extern BGSKeyword* Workshop_WorkshopKeyword_pForm;
extern Workshop::PlacementItemData Workshop_CurrentPlacementItemData;
extern float real_3f000000;
extern float real_7f7fffff;

struct ScrapSetNode {
    TESObjectREFR* items[6];
    ScrapSetNode* links[7];
    uint32_t count;
};
static_assert(offsetof(ScrapSetNode, count) == 0x68, "scrap set node entry count");

struct ScrapArena {
    void* vtable;
    uint32_t entryCount;
    uint32_t nodeCapacity;
    ScrapSetNode* root;
    void* reserved;
};

typedef BSTArray<TESObjectREFR*, BSScrapArrayAllocator> RefArray;
static_assert(sizeof(RefArray) == 0x20, "scrap array layout");

struct QueryContext {
    void* mem;
    int32_t count;
    uint32_t flags;
    void* memCopy;
    uint32_t batch;
};

struct QueryWrapper {
    void* ptr;
};

struct Collector {
    Collector(ScrapArena** apSet, int* apCount) : setPtr(apSet), countPtr(apCount) {}
    ScrapArena** setPtr;
    int* countPtr;
};

struct TransformObject {
    uint8_t unk00[0x70];
    NiTransform worldTransform;
};

static_assert(offsetof(TransformObject, worldTransform) == 0x70, "world transform offset");

// src: PC_PDB_2019 TESObjectREFR::Get3D, GetBoundMin, GetBoundMax and IsDead
struct WorkshopReferenceQueries {
    void* beforeGet3D[0x460 / 8];
    const TransformObject* (*get3D)(const TESObjectREFR*);
    void* beforeGetBoundMin[(0x498 - 0x468) / 8];
    const NiPoint3* (*getBoundMin)(const TESObjectREFR*, NiPoint3*);
    const NiPoint3* (*getBoundMax)(const TESObjectREFR*, NiPoint3*);
    void* beforeIsDead[(0x600 - 0x4a8) / 8];
    bool (*isDead)(const TESObjectREFR*, bool);
};

static_assert(offsetof(WorkshopReferenceQueries, getBoundMin) == 0x498, "GetBoundMin slot");
static_assert(offsetof(WorkshopReferenceQueries, getBoundMax) == 0x4a0, "GetBoundMax slot");
static_assert(offsetof(WorkshopReferenceQueries, isDead) == 0x600, "IsDead slot");

static inline const WorkshopReferenceQueries* ReferenceQueries(const TESObjectREFR* ref)
{
    return *reinterpret_cast<const WorkshopReferenceQueries* const*>(ref);
}

class hknpCollisionFilter;
struct hknpAabbQuery {
    explicit hknpAabbQuery(const hkAabb& queryBounds)
    {
        collisionFilterInfo = 0;
        userData = 0;
        filter = nullptr;
        modifier = 0;
        material = 0xffff;
        bounds = queryBounds;
    }

    void* filter;
    uint16_t material;
    uint32_t collisionFilterInfo;
    uint64_t userData;
    uint8_t modifier;
    uint8_t padding[7];
    hkAabb bounds;
};


struct hknpCollisionResult {
    uint8_t unk00[0x40];
    hknpBodyId bodyId;
    uint8_t unk44[0x1c];
};

class hknpCollisionQueryCollector {
public:
    virtual ~hknpCollisionQueryCollector();
    uint8_t collectorBase[0x18];
};

class __declspec(align(16)) hknpUniqueBodyIdHitCollector : public hknpCollisionQueryCollector {
public:
    hknpUniqueBodyIdHitCollector();
    virtual ~hknpUniqueBodyIdHitCollector();

    hknpCollisionResult* data;
    int32_t size;
    uint32_t capacityAndFlags;
    hknpCollisionResult inlineHits[10];
    void* spLatentWorld;
};
static_assert(sizeof(hknpCollisionResult) == 0x60, "collision result stride");
static_assert(offsetof(hknpUniqueBodyIdHitCollector, inlineHits) == 0x30, "collector inline capacity");
static_assert(offsetof(hknpUniqueBodyIdHitCollector, spLatentWorld) == 0x3f0, "collector world member");
static_assert(sizeof(hknpUniqueBodyIdHitCollector) == 0x400, "collector object extent");


// src: PC_PDB_2019 hknpModifierManager, hknpWorld, bhkWorld
struct WorkshopModifiers {
    uint8_t pad[0x5e8];
    void* m_collisionFilter;
};

class hknpWorld {
public:
    void queryAabb(const hknpAabbQuery& query, hknpCollisionQueryCollector* results) const;
    uint8_t unk00[0x150];
    WorkshopModifiers* m_modifierManager;
    uint8_t unk158[0x538];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};
static_assert(offsetof(hknpWorld, m_threadSafetyCheck) == 0x690, "world thread-safety offset");

class hknpBSWorld : public hknpWorld {};

class bhkWorld {
public:
    uint8_t unk00[0x60];
    hknpBSWorld* spWorldNP;
};

class TESObjectCELL {
public:
    bhkWorld* GetbhkWorld() const;
};
extern "C" TESObjectREFR* TESObjectREFR_GetLinkedRef(const TESObjectREFR*, BGSKeyword*);

namespace Workshop {
    bool IsValidMultiSelectItem(TESObjectREFR* refr);
    bool IsMannequin(const TESObjectREFR* refr);
    void PrepareMovingStackedWires();
    bool WorkshopCanCreateRef(const TESObjectREFR* templateReference, const TESObjectREFR& refr);
    void ProcessExpandActiveEdit(const ContextData& arContext);
}

static_assert(sizeof(Workshop::ContextData) == 0x30, "Workshop context layout");
static_assert(offsetof(Workshop::ContextData, pParentCell) == 0x20, "parent cell offset");

// src: PDB 1.10.155 (BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry, size 0x10)
template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ab60
// @f4-second-body 0x14000ab60
template <class T, class TManager>
bool BSPointerHandleManagerInterface<T, TManager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    if (aHandle.iBits)
    {
        const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
        const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
        const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
        spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
        {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> WorkshopRefInterface;

template <class TInterface>
class BSPointerHandleSmartPointer
{
public:
    TESObjectREFR* m_pObject;
    static TESObjectREFR* Acquire(TESObjectREFR* p) { if (p) p->IncRefCount(); return p; }
    BSPointerHandleSmartPointer() : m_pObject(nullptr) {}
    BSPointerHandleSmartPointer(const NiPointer<TESObjectREFR>& r) : m_pObject(Acquire(static_cast<TESObjectREFR*>(r))) {}
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer& r) : m_pObject(Acquire(r.m_pObject)) {}
};
typedef BSPointerHandleSmartPointer<WorkshopRefInterface> WorkshopRefSmartPointer;
void BSTObjectArenaScrapAllocBase_ctor(ScrapArena* arena);
void* BSTObjectArenaScrapAlloc_Allocate(ScrapArena* arena, uint32_t size);
bool BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(ScrapArena* arena, TESObjectREFR* const& key, TESObjectREFR* const& value);
void ExtraDataList_ForEachLinkedRefChild_lambda_7ea01dca(const ExtraDataList* list, const Collector& collector, BGSKeyword* keyword);
// Q14: NiTransform::operator* with explicit return storage for each bound.
NiPoint3A* NiTransform_operator_mul_NiPoint3(const NiTransform* transform, NiPoint3A* result, const NiPoint3* point);
uint32_t BSTArray_Add_TESObjectREFR(RefArray* array, WorkshopRefSmartPointer aItem);
void BSTBTreePolicy_IterateNode_lambda_0dd64cbf(ScrapSetNode* node, QueryWrapper** wrapper);
namespace TESHavokUtilities { TESObjectREFR* FindBodyIdRef(const hknpBSWorld& world, hknpBodyId bodyId); }
bool TESObjectREFR_IsSpline(TESObjectREFR* refr);
bool Actor_IsImmobile(const Actor* refr);
void BSTBTreePolicy_dtor_TESObjectREFR_BSTScrapSet(ScrapArena* arena);
struct PlacementVisit {
    const NiPoint3* location;
    const float* zAngle;
};

struct PlacementVisitShim {
    PlacementVisit* functor;
};

uint32_t BSTBTreePolicy_IterateNode_lambda_e48c2df3(ScrapSetNode* link, PlacementVisitShim* context);
uint32_t Workshop_lambda_e48c2df3_operator_call(PlacementVisit* context, TESObjectREFR* item);

struct ExpansionRefSet : ScrapArena {
    ExpansionRefSet()
    {
        BSTObjectArenaScrapAllocBase_ctor(this);
        entryCount = 0;
        nodeCapacity = 6;
        root = nullptr;
        reserved = nullptr;
        auto* node = static_cast<ScrapSetNode*>(BSTObjectArenaScrapAlloc_Allocate(this, 0x80));
        node->count = 0;
        node->links[0] = nullptr;
        root = node;
    }

    ~ExpansionRefSet()
    {
        BSTBTreePolicy_dtor_TESObjectREFR_BSTScrapSet(this);
    }
};



struct ExpansionRefs : RefArray {
    BSTArrayIterator<TESObjectREFR*> begin()
    {
        return BSTArrayIterator<TESObjectREFR*>(size == 0 ? nullptr : static_cast<TESObjectREFR**>(data));
    }

    BSTArrayIterator<TESObjectREFR*> end()
    {
        return BSTArrayIterator<TESObjectREFR*>(size == 0 ? nullptr : static_cast<TESObjectREFR**>(data) + size);
    }

    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    ~ExpansionRefs()
    {
        Clear();
    }
};


// Q14: the inline body of NiTransform::operator*(const NiPoint3&) (kept out of line at 0x14000a540), with its scaled and summed
// temporaries written to a caller scratch block
static inline void TransformBound(const NiTransform& transform, const NiPoint3& point,
                                                    float* scaled, float* sum, NiPoint3A& out)
{
    __declspec(align(16)) NiPoint3A translationPoint;
    translationPoint.x = transform.m_Translate.x;
    translationPoint.y = transform.m_Translate.y;
    translationPoint.z = transform.m_Translate.z;
    const __m128 translation = _mm_load_ps(&translationPoint.x);
    const NiMatrix3& matrix = transform.m_Rotate;
    __declspec(align(16)) NiPoint3A rotated;
    rotated.x = (matrix.m_pEntry[1].v.x * point.y + matrix.m_pEntry[0].v.x * point.x) + matrix.m_pEntry[2].v.x * point.z;
    rotated.y = (matrix.m_pEntry[0].v.y * point.x + matrix.m_pEntry[1].v.y * point.y) + matrix.m_pEntry[2].v.y * point.z;
    rotated.z = (matrix.m_pEntry[0].v.z * point.x + matrix.m_pEntry[1].v.z * point.y) + matrix.m_pEntry[2].v.z * point.z;
    const __m128 scaledPoint = _mm_mul_ps(_mm_set1_ps(transform.m_fScale), rotated);
    const __m128 sumPoint = _mm_add_ps(translation, scaledPoint);
    _mm_store_ps(scaled, scaledPoint);
    _mm_store_ps(sum, sumPoint);
    out = sumPoint;
}

// Q14: the inline lookup of the scrap set (binary search per node, then the child link)
static inline bool SetContains(ScrapSetNode* node, TESObjectREFR* ref)
{
    while (node) {
        uint32_t n = node->count;
        uint32_t low = 0;
        uint32_t high = n;
        while (low < high) {
            uint32_t mid = (low + high) >> 1;
            if ((uintptr_t)ref <= (uintptr_t)node->items[mid])
                high = mid;
            else
                low = mid + 1;
        }
        if (high < n && node->items[high] == ref)
            return true;
        node = node->links[high];
    }
    return false;
}

// src: PC_PDB_2019 0x140219d00
void Workshop::ProcessExpandActiveEdit(const ContextData& arContext)
{
    if (!Workshop_ExpandActiveEditRequested)
        return;
    const bool alreadyExpanded = Workshop_MultiSelect != 0;
    Workshop_ExpandActiveEditRequested = 0;
    if (alreadyExpanded)
        return;

    NiPointer<TESObjectREFR> sprefr;
    WorkshopRefInterface::GetSmartPointer(Workshop_hPlacementItem, sprefr);
    if (!sprefr)
        return;
    if (!IsValidMultiSelectItem(sprefr))
        return;

    ExpansionRefSet foundExpansionRefrSet;
    TESObjectREFR* setKey = sprefr;
    BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(&foundExpansionRefrSet, setKey, setKey);

    ScrapArena* expansionSet = &foundExpansionRefrSet;
    int foundCount = 0;
    if (WorkshopStackedItemParentObject_pForm) {
        const ExtraDataList* linkedRefList = sprefr->spExtraList.pPtr;  // Q14: the list is read before the collector is built
        ExtraDataList_ForEachLinkedRefChild_lambda_7ea01dca(linkedRefList, Collector(&expansionSet, &foundCount), WorkshopStackedItemParentObject_pForm);
    }

    const TransformObject* transform = ReferenceQueries(sprefr)->get3D(sprefr);
    __declspec(align(4)) NiPoint3 localMin;
    const NiPoint3* boundMin = ReferenceQueries(sprefr)->getBoundMin(sprefr, &localMin);
    __declspec(align(16)) NiPoint3A basisStorage;
    const NiPoint3A& basisResult = *NiTransform_operator_mul_NiPoint3(&transform->worldTransform, &basisStorage, boundMin);
    float lowerX = basisResult.x;
    float lowerY = basisResult.y;
    float lowestA = basisResult.z;

    const TransformObject* transform2 = ReferenceQueries(sprefr)->get3D(sprefr);
    __declspec(align(4)) NiPoint3 localMax;
    const NiPoint3* boundMax = ReferenceQueries(sprefr)->getBoundMax(sprefr, &localMax);
    __declspec(align(16)) NiPoint3A secondStorage;
    const NiPoint3A& secondResult = *NiTransform_operator_mul_NiPoint3(&transform2->worldTransform, &secondStorage, boundMax);
    float upperX = secondResult.x;
    float upperY = secondResult.y;

    ExpansionRefs refs;
    BSTArray_Add_TESObjectREFR(&refs, sprefr);

    const float heightTolerance = 5.0f;
    bool found = false;

    do {
        found = false;
        QueryContext sgAABBA;
        sgAABBA.mem = 0;
        sgAABBA.count = 0;
        sgAABBA.flags = 0x80000000;
        sgAABBA.batch = 10;

        const int32_t byteCount = (sgAABBA.batch * static_cast<int32_t>(sizeof(hkAabb)) + 0x7f) & ~0x7f;
        void* mem = hkMemoryRouter::getInstance().stack().fastBlockAlloc(byteCount);

        sgAABBA.mem = mem;
        sgAABBA.memCopy = mem;
        sgAABBA.flags = 0x8000000a;
        void* querySlot = &sgAABBA;
        QueryWrapper wrapper;
        wrapper.ptr = querySlot;
        QueryWrapper* wrapperPtr = &wrapper;
        if (foundExpansionRefrSet.root)
            BSTBTreePolicy_IterateNode_lambda_0dd64cbf(foundExpansionRefrSet.root, &wrapperPtr);

        TESObjectCELL* cell = arContext.pParentCell;
        bhkWorld* wrapperWorld = cell ? cell->GetbhkWorld() : nullptr;
        hknpBSWorld* world = wrapperWorld ? wrapperWorld->spWorldNP : nullptr;
        if (world) {
            const uint8_t actorReferenceForm = 0x41;
            for (int32_t outerIndex = 0; outerIndex < sgAABBA.count; ++outerIndex) {
                hknpAabbQuery aabbQuery(static_cast<const hkAabb*>(sgAABBA.mem)[outerIndex]);
                struct ReadAccess {
                    hknpThreadSafetyCheck& check;

                    explicit ReadAccess(hknpThreadSafetyCheck& owner) : check(owner)
                    {
                        check.acquireReadAccess();
                    }

                    ~ReadAccess()
                    {
                        check.releaseReadAccess();
                    }
                };
                void* filter;
                {
                    ReadAccess access(world->m_threadSafetyCheck);
                    filter = world->m_modifierManager->m_collisionFilter;
                }
                aabbQuery.filter = filter;
                hknpUniqueBodyIdHitCollector collector;
                world->queryAabb(aabbQuery, &collector);

                // Q14: Track the byte position separately from the hit count.
                int32_t i = 0;
                if (i < collector.size) {
                    int32_t byteOffset = 0;
                    do {
                        const hknpCollisionResult* hit = reinterpret_cast<const hknpCollisionResult*>(
                            reinterpret_cast<const char*>(collector.data) + byteOffset);
                        // Q14: Copy the body ID by value and keep the set key separate from the current reference.
                        TESObjectREFR* prefr = TESHavokUtilities::FindBodyIdRef(*world, hknpBodyId(hit->bodyId));
                        TESObjectREFR* curRef = prefr;
                        if (!curRef)
                            continue;
                        Actor* candidate = curRef->cFormType == actorReferenceForm ? static_cast<Actor*>(curRef) : nullptr;
                        // Q14: Preserve the positive liveness result for both kinds of reference.
                        bool alive = true;
                        if (candidate)
                            alive = !ReferenceQueries(curRef)->isDead(curRef, true);
                        if (!alive)
                            continue;
                        TESObjectREFR* linked = curRef->spExtraList.pPtr->GetLinkedRef(Workshop_WorkshopItemKeyword_pForm, true);
                        if (!linked)
                            continue;
                        const BGSKeyword* keyword = Workshop_WorkshopKeyword_pForm;
                        if (!keyword)
                            continue;
                        const IKeywordFormBase* keywordForm = linked;
                        typedef bool (*HasKeyword)(const IKeywordFormBase*, const BGSKeyword*, const TBO_InstanceData*);
                        const auto* linkedVtable = *reinterpret_cast<const HasKeyword* const*>(keywordForm);
                        if (!linkedVtable[1](keywordForm, keyword, nullptr))
                            continue;
                        if (TESObjectREFR_IsSpline(curRef))
                            continue;
                        // Q14: Keep the optional link test as a positive predicate.
                        const auto isUnlinked = [](const TESObjectREFR* item) -> bool {
                            return WorkshopStackedItemParentObject_pForm ? !TESObjectREFR_GetLinkedRef(item, WorkshopStackedItemParentObject_pForm) : true;
                        };
                        if (!isUnlinked(curRef))
                            continue;
                        Actor* actor = curRef->cFormType == actorReferenceForm ? static_cast<Actor*>(curRef) : nullptr;
                        if (actor) {
                            if (!Actor_IsImmobile(actor) || IsMannequin(curRef))
                                continue;
                        }
                        if (!WorkshopCanCreateRef(nullptr, *curRef))
                            continue;
                        if (SetContains(foundExpansionRefrSet.root, prefr))
                            continue;

                        BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(&foundExpansionRefrSet, prefr, prefr);
                        found = true;

                        const TransformObject* refTransform = ReferenceQueries(prefr)->get3D(prefr);
                        __declspec(align(4)) NiPoint3 localRefBound;
                        const NiPoint3* refBoundMin = ReferenceQueries(prefr)->getBoundMin(prefr, &localRefBound);
                        __declspec(align(16)) NiPoint3A candPos;
                        __declspec(align(16)) float lowScaled[4];
                        __declspec(align(16)) float lowSum[4];
                        TransformBound(refTransform->worldTransform, *refBoundMin, lowScaled, lowSum, candPos);

                        const TransformObject* refTransform2 = ReferenceQueries(prefr)->get3D(prefr);
                        __declspec(align(4)) NiPoint3 localRefUpperBound;
                        const NiPoint3* refBoundMax = ReferenceQueries(prefr)->getBoundMax(prefr, &localRefUpperBound);
                        __declspec(align(16)) NiPoint3A candRot;
                        __declspec(align(16)) float highScaled[4];
                        __declspec(align(16)) float highSum[4];
                        TransformBound(refTransform2->worldTransform, *refBoundMax, highScaled, highSum, candRot);

                        const float cz = _mm_cvtss_f32(_mm_shuffle_ps(candPos, candPos, _MM_SHUFFLE(2, 2, 2, 2)));
                        const float absdz = fabsf(lowestA - cz);
                        uint32_t index = 0xffffffff;
                        if (absdz > heightTolerance && cz < lowestA) {
                            lowestA = cz;
                            refs.Clear();
                            const BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&refs);
                            index = refs.AddUninitialized(functor, refs.capacity, sizeof(prefr));
                        } else if (!(absdz > heightTolerance) || cz == lowestA) {
                            const BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&refs);
                            index = refs.AddUninitialized(functor, refs.capacity, sizeof(prefr));
                        }
                        if (index != 0xffffffff) {
                            TESObjectREFR** slot = static_cast<TESObjectREFR**>(refs.data) + index;
                            if (slot)
                                *slot = prefr;
                        }

                        if (lowerX >= candPos.x) lowerX = candPos.x;
                        if (lowerY >= candPos.y) lowerY = candPos.y;
                        if (!(upperX > candRot.x)) upperX = candRot.x;
                        if (!(upperY > candRot.y)) upperY = candRot.y;
                    } while (++i, byteOffset += sizeof(hknpCollisionResult), i < collector.size);
                }
            }
        }

        void* memPtr = sgAABBA.memCopy;
        uint32_t batchSize = sgAABBA.batch;
        if (memPtr == sgAABBA.mem)
            sgAABBA.count = 0;
        const int32_t size = (batchSize * static_cast<int>(sizeof(hkAabb)) + 0x7f) & ~0x7f;
        hkMemoryRouter::getInstance().stack().fastBlockFree(memPtr, size);
        sgAABBA.count = 0;
        if (static_cast<int32_t>(sgAABBA.flags) >= 0) {
            auto& allocator = hkContainerHeapAllocator().get(&sgAABBA);
            allocator.bufFree(sgAABBA.mem, (sgAABBA.flags & 0x3fffffff) * sizeof(hkAabb));
        }
    } while (found);

    if (foundExpansionRefrSet.entryCount > 1 && refs.size > 0) {
        float centerX = lowerX + (upperX - lowerX) * real_3f000000;
        float centerY = lowerY + (upperY - lowerY) * real_3f000000;
        TESObjectREFR* closest = refs.size == 1 ? *static_cast<TESObjectREFR**>(refs.data) : nullptr;
        if (!closest) {
            float best = real_7f7fffff;
            auto it = refs.begin();
            const auto end = refs.end();
            __declspec(align(16)) float center[4];
            __declspec(align(16)) float delta[4];
            for (; it != end; ++it) {
                center[0] = centerX;
                center[1] = centerY;
                center[2] = lowestA;
                _mm_store_ps(delta, _mm_sub_ps((*it)->data.Location, _mm_load_ps(center)));
                const __m128 packedDelta = _mm_load_ps(delta);
                const __m128 dy = _mm_shuffle_ps(packedDelta, packedDelta, _MM_SHUFFLE(1, 1, 1, 1));
                const float dist2 = _mm_cvtss_f32(_mm_add_ss(_mm_mul_ss(dy, dy), _mm_mul_ss(packedDelta, packedDelta)));
                if (dist2 < best) {
                    best = dist2;
                    closest = (*it);
                }
            }
        }

        __declspec(align(4)) NiPoint3 basisLoc = sprefr->data.Location;
        float basisZAngle = sprefr->data.Angle.z;
        Workshop_CurrentPlacementItemData.Set(*closest);
        PlacementVisit context = {&basisLoc, &basisZAngle};
        PlacementVisitShim visitor = {&context};
        ScrapSetNode* node = foundExpansionRefrSet.root;
        if (node && node->count) {
            uint32_t remaining = node->count;
            TESObjectREFR** item = node->items;
            ScrapSetNode** link = node->links;
            while ((!*link || BSTBTreePolicy_IterateNode_lambda_e48c2df3(*link, &visitor) == 1) &&
                   Workshop_lambda_e48c2df3_operator_call(visitor.functor, *item) == 1) {
                ++item;
                ++link;
                if (--remaining == 0) {
                    if (*link)
                        BSTBTreePolicy_IterateNode_lambda_e48c2df3(*link, &visitor);
                    break;
                }
            }
        }
        PrepareMovingStackedWires();
        Workshop_MultiSelect = 1;
    }
}
