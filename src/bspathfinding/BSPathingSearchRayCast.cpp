// Functions of bspathfinding/BSPathingSearchRayCast in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <locale>
#include "shared/RefCounted.h"
#include "havok_base.h"
#include "shared/Alloc.h"
#include "types/BSPathingRequest.h"
#include "types/BSPathingSearchRayCast.h"

// @f4 0x142555620  bspathfinding/BSPathingSearchRayCast.cpp:53
namespace ns_BSPathingSearchRayCast_ctor {
extern const float BSPrecisionTimer_fFrequencyMS;

class BSPathingLocation
{
public:
    BSPathingLocation();
    char pad00[0x30];
};

class BSPrecisionTimer
{
public:
    BSPrecisionTimer()
        : iStart(0)
        , iLimit(0)
    {
    }

    static long long GetTimer();
    long long iStart;
    long long iLimit;
};

class bhkWorld;
class bhkPickData;
class BSPathingSearchRayCast
{
public:
    BSPathingSearchRayCast(float afUpdateTime);
    virtual ~BSPathingSearchRayCast();

    BSPathingLocation StartLocation;
    BSPathingLocation GoalLocation;
    BSPathingRequest* spRequest;
    char pad70[0x90 - 0x70];
    int iStackSize;
    int pad94;
    bhkWorld* pHavokWorld;
    bhkPickData* pPickData;
    BSPrecisionTimer UpdateTimer;
    float fMaxDrop;
    float fMaxStep;
    float fMaxJump;
};

// src: PC_PDB_2019 0x142555620
BSPathingSearchRayCast::BSPathingSearchRayCast(float afUpdateTime)
    : spRequest(0)
    , iStackSize(0)
    , pHavokWorld(0)
    , pPickData(0)
    , UpdateTimer()
    , fMaxDrop(256.0f)
    , fMaxStep(32.0f)
    , fMaxJump(0.0f)
{
    if (afUpdateTime >= 3.402823466e+38f)
    {
        return;
    }
    UpdateTimer.iStart = BSPrecisionTimer::GetTimer();
    UpdateTimer.iLimit = (long long)(BSPrecisionTimer_fFrequencyMS * afUpdateTime);
}
}   // namespace ns_BSPathingSearchRayCast_ctor

// @f4 0x1425556d0  bspathfinding/BSPathingSearchRayCast.cpp:61
namespace ns_BSPathingSearchRayCast_dtor {
uint64_t BSPathingLocation_dtor(uint64_t);
class BSPathingRequest {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char BSPathingSearchRayCast_vftable[];

uint64_t BSPathingSearchRayCast_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSPathingSearchRayCast_vftable);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x68);
    if (value2 == 0) {
        const uint64_t callResult1 = BSPathingLocation_dtor(self + 0x38);
        return BSPathingLocation_dtor(self + 0x8);
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        const uint64_t callResult1 = BSPathingLocation_dtor(self + 0x38);
        return BSPathingLocation_dtor(self + 0x8);
    }
    const uint64_t callResult1 = reinterpret_cast<BSPathingRequest*>(value2)->Invoke(1);
    BSPathingLocation_dtor(self + 0x38);
    return BSPathingLocation_dtor(self + 0x8);
}
}   // namespace ns_BSPathingSearchRayCast_dtor

// @f4 0x142555fb0  bspathfinding/BSPathingSearchRayCast.cpp:218
namespace ns_BSPathingSearchRayCast_InitRayCasts {
typedef void* (*ResolveInstanceMethod)(void* source);

extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void* MemoryManager_Allocate(void* allocator, size_t size, unsigned int alignment, bool aligned);
unsigned char* bhkPickData_ctor_BGSProcedureRange(void* storage);
void** BSPathingLocation_GetCell(void* component);

// src: REASONED resolves the source instance and initializes its companion configuration.
bool InitializeCompanionConfiguration(unsigned char* owner) {
    unsigned char* component = *reinterpret_cast<unsigned char**>(owner + 0x68);
    void* source = *BSPathingLocation_GetCell(component + 0x10);
    auto methods = *static_cast<ResolveInstanceMethod**>(source);
    void* instance = methods[7](source);
    *reinterpret_cast<void**>(owner + 0x98) = instance;
    if (!instance) {
        return false;
    }
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* storage = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xE0, 16, true);
    unsigned char* configuration = storage ? bhkPickData_ctor_BGSProcedureRange(storage) : nullptr;
    *reinterpret_cast<unsigned char**>(owner + 0xA0) = configuration;
    *reinterpret_cast<uint32_t*>(configuration + 0x0C) = 0x6002A;
    return true;
}
}   // namespace ns_BSPathingSearchRayCast_InitRayCasts

// @f4 0x142556040  bspathfinding/BSPathingSearchRayCast.cpp:241
namespace ns_BSPathingSearchRayCast_CleanUpRayCasts {
extern "C" void bhkPickData_dtor(void* ptr);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

class bhkPickData;

extern "C" void BSPathingSearchRayCast_CleanUpRayCasts(BSPathingSearchRayCast* self)
{
    void* ptr = self->pPickData;
    if (ptr == nullptr) {
        return;
    }
    bhkPickData_dtor(ptr);
    void* p = self->pPickData;
    if (p != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, true);
    }
    self->pPickData = nullptr;
}
}   // namespace ns_BSPathingSearchRayCast_CleanUpRayCasts

// @f4 0x1425566a0  bspathfinding/BSPathingSearchRayCast.cpp:296
namespace ns_BSPathingSearchRayCast_RayCast {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    NiPoint3 operator+(const NiPoint3& rhs) const
    {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3 operator*(float scale) const
    {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
};

extern const hkQuadFloat32 hkMath_hkSse_floatTwo; // Packed 2.0f for reciprocal refinement.
extern const hkSimdFloat32 g_vectorfConstants_3_m128_f32_0; // Unit maximum fraction.
extern const NiPoint3 NiPoint3_UNIT_Z; // Up axis.
extern float fBS2HkScaleSC_BSPathingSearchRayCast;         // Game units to Havok units.

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;

    void setEndPoints(const hkVector4f& start, const hkVector4f& end,
                      const hkSimdFloat32& maxFraction)
    {
        hkVector4f displacement;
        displacement.setSub(end, start);
        setDirection(displacement, maxFraction);
        m_origin = start;
    }

private:
    void setDirection(const hkVector4f& displacement, const hkSimdFloat32& maxFraction)
    {
        hkVector4f direction;
        direction.setXYZ_W(displacement, maxFraction);
        hkVector4f zero;
        zero.setZero();
        direction.zeroIfTrue(zero.equal(direction));
        hkVector4f inverse;
        SetSaturatedReciprocal(inverse.m_quad, direction);
        m_direction = direction;
        inverse.setInt24W(zero.lessEqual(direction).getMask<hkVector4ComparisonMask::MASK_XYZ>());
        m_invDirection = inverse;
    }

    static hkQuadFloat32 RefineReciprocal(const hkQuadFloat32& direction)
    {
        const hkQuadFloat32 estimate = _mm_rcp_ps(direction);
        const hkQuadFloat32 product = _mm_mul_ps(direction, estimate);
        const hkQuadFloat32 two = hkMath_hkSse_floatTwo;
        const hkQuadFloat32 correction = _mm_sub_ps(two, product);
        return _mm_mul_ps(estimate, correction);
    }

    template <hkMathAccuracyMode Accuracy>
    static void SetReciprocal(hkQuadFloat32& result, hkVector4fParameter direction)
    {
        switch (Accuracy) {
        case HK_ACC_23_BIT:
            result = RefineReciprocal(direction.m_quad);
            break;
        case HK_ACC_12_BIT:
            result = _mm_rcp_ps(direction.m_quad);
            break;
        default:
            result = _mm_div_ps(_mm_set1_ps(1.0f), direction.m_quad);
            break;
        }
    }

    static void SetSaturatedReciprocal(hkQuadFloat32& result, hkVector4fParameter direction)
    {
        const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(direction.m_quad, _mm_setzero_ps());
        hkQuadFloat32 reciprocal;
        SetReciprocal<HK_ACC_23_BIT>(reciprocal, direction);
        hkQuadFloat32 saturated = _mm_set_ps1(3.40282e+38f);
        const __m128i signs = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(direction.m_quad), 31), 31);
        saturated = _mm_xor_ps(saturated, _mm_castsi128_ps(signs));
        result = _mm_or_ps(_mm_and_ps(equalsZero, saturated), _mm_andnot_ps(equalsZero, reciprocal));
    }
};

class bhkPickData {
public:
    void Reset();
    float GetHitFraction() const;

    void SetStartEnd(const NiPoint3& start, const NiPoint3& end)
    {
        hkVector4f havokEnd;
        ToHavokPoint(end, havokEnd);
        hkVector4f havokStart;
        ToHavokPoint(start, havokStart);
        SetStartEnd(havokStart, havokEnd);
    }

    void SetStartEnd(const hkVector4f& start, const hkVector4f& end)
    {
        m_ray.setEndPoints(start, end, g_vectorfConstants_3_m128_f32_0);
    }

private:
    static void ToHavokPoint(const NiPoint3& point, hkVector4f& result)
    {
        result(0) = point.x * fBS2HkScaleSC_BSPathingSearchRayCast;
        result(1) = point.y * fBS2HkScaleSC_BSPathingSearchRayCast;
        result(2) = point.z * fBS2HkScaleSC_BSPathingSearchRayCast;
        result(3) = 0.0f;
    }

    unsigned char queryFilter[0x20];
    hkcdRay m_ray;
};

class bhkWorld {
public:
    bool PickObject(bhkPickData& pickData);
};

class BSPathingSearchRayCast {
public:
    bool RayCast(const NiPoint3& start, const NiPoint3& end, NiPoint3& hitPoint,
                 float heightOffset);

private:
    unsigned char searchState[0x98];
    bhkWorld* world;
    bhkPickData* pickData;
    int64_t startTime;
    int64_t timeout;
    float maxDropDistance;
};

// src: PC_PDB_2019 0x1425566a0
bool BSPathingSearchRayCast::RayCast(const NiPoint3& aStart, const NiPoint3& aGoal,
                                   NiPoint3& aRetLoc, float afStepHeight)
{
    const NiPoint3 offset = NiPoint3_UNIT_Z * afStepHeight;
    const NiPoint3 raisedStart = offset + aStart;
    const NiPoint3 raisedEnd = offset + aGoal;

    pickData->Reset();
    bool found = false;
    pickData->SetStartEnd(raisedStart, raisedEnd);
    if (!world->PickObject(*pickData)) {
        const NiPoint3 lowerEnd = raisedEnd - NiPoint3_UNIT_Z * (afStepHeight + maxDropDistance);
        pickData->Reset();
        pickData->SetStartEnd(raisedEnd, lowerEnd);
        if (world->PickObject(*pickData)) {
            aRetLoc = raisedEnd + (lowerEnd - raisedEnd) * pickData->GetHitFraction();
            found = true;
        }
    }
    pickData->Reset();
    return found;
}
}   // namespace ns_BSPathingSearchRayCast_RayCast

// @f4 0x142556a60  bspathfinding/BSPathingSearchRayCast.cpp:350
namespace ns_BSPathingSearchRayCast_UnderWaterRayCast {
extern "C" void bhkPickData_Reset(void* self);
extern "C" void bhkPickData_SetStartEnd(void* self, void* a, void* b);
extern "C" bool bhkWorld_PickObject(void* self, void* a);

class bhkWorld;
class bhkPickData;

extern "C" bool BSPathingSearchRayCast_UnderWaterRayCast(BSPathingSearchRayCast* self, void* aStart, void* aGoal)
{
    bhkPickData_Reset(self->pPickData);
    bhkPickData_SetStartEnd(self->pPickData, aStart, aGoal);
    bool result = !bhkWorld_PickObject(self->pHavokWorld, self->pPickData);
    bhkPickData_Reset(self->pPickData);
    return result;
}
}   // namespace ns_BSPathingSearchRayCast_UnderWaterRayCast

// @f4 0x142556ca0  bspathfinding/BSPathingSearchRayCast.cpp:412
namespace ns_BSPathingSearchRayCast_RemoveDebugGeometry {
extern "C" void* BSPathingSearchRayCast_spRootDrawNode;

struct Cls {
    void* vtable;
    volatile long refCount;
    uint8_t unk0c[0x1c];
    void* ptr28;
};

extern "C" void BSPathingSearchRayCast_RemoveDebugGeometry()
{
    Cls* obj = static_cast<Cls*>(BSPathingSearchRayCast_spRootDrawNode);
    if (obj != nullptr) {
        void* p = obj->ptr28;
        if (p != nullptr) {
            void** vt = *reinterpret_cast<void***>(p);
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vt[0x1e8 / 8]);
            fn(p, obj);
            obj = static_cast<Cls*>(BSPathingSearchRayCast_spRootDrawNode);
        }
        if (obj != nullptr) {
            BSPathingSearchRayCast_spRootDrawNode = nullptr;
            if (_InterlockedDecrement(&obj->refCount) == 0) {
                void** vt = *reinterpret_cast<void***>(obj);
                typedef void (*Dtor)(void*);
                Dtor dtor = reinterpret_cast<Dtor>(vt[1]);
                dtor(obj);
            }
        }
    }
}
}   // namespace ns_BSPathingSearchRayCast_RemoveDebugGeometry

// @f4 0x142556d00  bspathfinding/BSPathingSearchRayCast.cpp:392
namespace ns_BSPathingSearchRayCast_CreateDebugGeometryRoot {
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, uint8_t flag);
extern "C" void* NiNode_ctor(void* self, uint32_t arg);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);

extern "C" void* BSPathingSearchRayCast_spRootDrawNode;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Obj {
    uint8_t unk00[0x28];
    void* unk28;
};

extern "C" void BSPathingSearchRayCast_CreateDebugGeometryRoot()
{
    void* rcx = BSPathingSearchRayCast_spRootDrawNode;
    if (rcx != nullptr) {
        void* r8 = reinterpret_cast<Obj*>(rcx)->unk28;
        if (r8 != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(r8);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0x3d])(r8, rcx);
            rcx = BSPathingSearchRayCast_spRootDrawNode;
        }
        if (rcx != nullptr) {
            BSPathingSearchRayCast_spRootDrawNode = nullptr;
            RefCounted* rc = reinterpret_cast<RefCounted*>(rcx);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }

    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x140ULL, 0x10U, 1);
    void* node = nullptr;
    if (mem != nullptr) {
        node = NiNode_ctor(mem, 0);
    }

    void* old = BSPathingSearchRayCast_spRootDrawNode;
    if (old != node) {
        if (node != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(node)->refCount);
        }
        BSPathingSearchRayCast_spRootDrawNode = node;
        if (old != nullptr) {
            RefCounted* rc = reinterpret_cast<RefCounted*>(old);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
}
}   // namespace ns_BSPathingSearchRayCast_CreateDebugGeometryRoot

// @f4 0x142556de0  bspathfinding/BSPathingSearchRayCast.cpp:402
namespace ns_BSPathingSearchRayCast_UpdateAndAttachDebugGeometry {
extern "C" void* BSPathingSearchRayCast_spRootDrawNode;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSNavmeshRender;
extern "C" void NiAVObject_Update(void* a, void* b);

struct Cls {
    float x;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

extern "C" void BSPathingSearchRayCast_UpdateAndAttachDebugGeometry()
{
    Cls updata;
    updata.x = 0.0f;
    updata.unk08 = 0;
    updata.unk10 = 0;
    updata.unk18 = 0;
    NiAVObject_Update(BSPathingSearchRayCast_spRootDrawNode, &updata);
    void* obj = *reinterpret_cast<void**>(static_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_BSNavmeshRender) + 8);
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, void*, uint8_t)>(vtbl[0x1d0 / 8])(obj, BSPathingSearchRayCast_spRootDrawNode, 1);
}
}   // namespace ns_BSPathingSearchRayCast_UpdateAndAttachDebugGeometry

// @f4 0x142556e90  bspathfinding/BSPathingSearchRayCast.cpp:475
struct PairRecord {
    uint64_t low;
    uint64_t high;
};

struct SourceRecord {
    void* owner;
    uint16_t kind;
    uint16_t field_0a;
    uint32_t field_0c;
    uint32_t flags;
};

int BSNavmesh_GetEdgeVertices_NiPoint3(void* owner, uint16_t kind, uint32_t flags, PairRecord* first, PairRecord* second);

void BSPathingSearchRayCast_DrawEdge(void* context, SourceRecord* record)
{
    PairRecord first;
    PairRecord second;
    BSNavmesh_GetEdgeVertices_NiPoint3(record->owner, record->kind, record->flags, &second, &first);
}

// @f4 0x142557080  bscore/bstarrayalg.inl:404
namespace ns_ArrayReverse_BSPathingNode_BSTSmallArrayHeapAllocator_576 {
void* BSTArrayInternal_SwapElements(void*, void*, void*, int);

struct Node
{
    uint8_t data[0x48];
};

struct SmallAllocator
{
    uint32_t flags;
    uint32_t size;
    union
    {
        Node* data;
        Node buffer[8];
    };

    Node* GetData()
    {
        return (flags >> 31) ? buffer : data;
    }
};

struct Array
{
    SmallAllocator alloc;

    Node& operator[](uint32_t index)
    {
        return alloc.GetData()[index];
    }
};

void ArrayReverse_BSPathingNode_BSTSmallArrayHeapAllocator_576(Array& arArray, uint32_t auiStart, uint32_t auiEnd)
{
    if (auiStart >= auiEnd)
        return;

    uint32_t start = auiStart;
    uint32_t end = auiEnd;

    while (start < end)
    {
        Node temp;
        BSTArrayInternal_SwapElements(&arArray[start], &arArray[end], &temp, 0x48);
        ++start;
        --end;
    }
}
}   // namespace ns_ArrayReverse_BSPathingNode_BSTSmallArrayHeapAllocator_576

// @f4 0x142557120  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSPathingNode_576 {
// src: reasoned name (BSTSmallArray fill shape): copy-constructs count items from a value starting at index, in a
// small array of 0x48-byte items (top bit of the capacity word = inline storage); the by-value argument is then
// destroyed.

struct CopyContext;
extern CopyContext NiPoint3_ZERO;

struct Item48;
Item48* BSPathingNode_ctor_BSPathingLocation_NiPoint3(Item48* item, const Item48& source, CopyContext* context) throw();   // copy with context
void BSPathingLocation_dtor(Item48* item) throw();                                                  // ~Item48

struct Item48
{
    Item48(const Item48& rhs) { BSPathingNode_ctor_BSPathingLocation_NiPoint3(this, rhs, &NiPoint3_ZERO); }
    ~Item48() { BSPathingLocation_dtor(this); }

    char unk00[0x48];
};

struct Item48SmallArray
{
    Item48* GetData() { return (capacity & 0x80000000) ? (Item48*)&inlineData : heapData; }
    void FillItems(uint32_t index, uint32_t count, Item48 value);

    uint32_t capacity;           // 00
    union {
        Item48* heapData;        // 08
        char inlineData[0x48];   // 08
    };
};

void Item48SmallArray::FillItems(uint32_t aiStartIndex, uint32_t aiCount, Item48 aP0)
{
    Item48* item = GetData() + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        ::new (item) Item48(aP0);
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSPathingNode_576

// @f4 0x142557190  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_MovementMessage {
class BSPathingLocation;
class BSPathingNode;
class MovementMessage {
public:
    virtual ~MovementMessage();
    volatile long refCount;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    BSTSmartPointer(const BSTSmartPointer&);
    ~BSTSmartPointer() {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};
typedef BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> ActionPointer;

extern void BSPathingLocation_dtor(BSPathingLocation*) throw();
extern void BSPathingNode_ctor_MovementMessage(BSPathingNode*, const BSPathingLocation&, const ActionPointer&, const NiPoint3&) throw();

class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation&);
    ~BSPathingLocation() throw() { BSPathingLocation_dtor(this); }
private:
    NiPoint3 Location;
    const class BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    class BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
};

extern const NiPoint3 NiPoint3_ZERO;

class BSPathingNode {
public:
    BSPathingNode(const BSPathingLocation& location, const ActionPointer& action, const NiPoint3& point = NiPoint3_ZERO) throw()
    {
        BSPathingNode_ctor_MovementMessage(this, location, action, point);
    }
private:
    unsigned __int64 nodeData[9];
};

template <unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return (capacity & 0x80000000u) ? local : heap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class P0, class P1>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1);
};

template <> template <>
// src: PC_PDB_2019 0x142557190
void BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576> >::ConstructItems<BSPathingLocation, ActionPointer>(unsigned aiStartIndex, unsigned aiCount, BSPathingLocation aP0, ActionPointer aP1)
{
    BSPathingNode* next = static_cast<BSPathingNode*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSPathingNode(aP0, aP1);
}
}   // namespace ns_BSTArray_ConstructItems_MovementMessage

// @f4 0x142557240  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSPathingNode_576 {
template <uint32_t BufferSize>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;

    const void* GetBuffer() const
    {
        return uiUsingInternalBuffer ? static_cast<const void*>(Data.cBuffer) : Data.pHeap;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) { return GetData()[auiIndex]; }

    bool SetSize(uint32_t auiSize);
    uint32_t Add(const T& arItem);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

template <class T, uint32_t N>
class BSTArray<T, BSTSmallArrayHeapAllocator<N> > : public BSTSmallArrayHeapAllocator<N>, public BSTArrayBase {
public:
    struct const_iterator {
        explicit const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const
    {
        return const_iterator(size == 0 ? nullptr : static_cast<const T*>(this->GetBuffer()));
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? nullptr : static_cast<const T*>(this->GetBuffer()) + size);
    }

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation& arRHS);

private:
    char storage[0x30];
};

class MovementMessage {
public:
    virtual ~MovementMessage();

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            delete this;
    }

    volatile long iRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        Assign(arRHS.pObject);
        return *this;
    }

private:
    void Assign(T* const& arpSource)
    {
        T* const pNew = arpSource;
        T* const pOld = pObject;
        if (arpSource != pOld) {
            if (arpSource)
                pNew->IncRef();
            pObject = pNew;
            if (pOld)
                pOld->DecRef();
        }
    }

    T* pObject;
};

class BSPathingNode {
public:
    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage> spMessage;
    NiPoint3 Tangent;
};

// src: PC_PDB_2019 0x142557240
template <class T, uint32_t N>
template <class T2, class Allocator2>
bool BSTArray<T, BSTSmallArrayHeapAllocator<N> >::CopyTo(BSTArray<T2, Allocator2>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray[uiIndex++] = *it;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<Allocator2>(&arDestArray), uiCapacity, size, sizeof(T2))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = *it;
                else
                    arDestArray.Add(*it);
            }
            bResult = true;
        }
    }
    return bResult;
}
template bool BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576> >::CopyTo<BSPathingNode, BSTArrayHeapAllocator>(
    BSTArray<BSPathingNode, BSTArrayHeapAllocator>& arDestArray) const;
}   // namespace ns_BSTArray_CopyTo_BSPathingNode_576

// @f4 0x142557480  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPathingNode_BSTSmallArrayHeapAllocator_576_ctor {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x248.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x244];
    Member member;

    Holder* BSTArray_BSPathingNode_BSTSmallArrayHeapAllocator_576_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::BSTArray_BSPathingNode_BSTSmallArrayHeapAllocator_576_ctor()
{
    count = 2147483648;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSTArray_BSPathingNode_BSTSmallArrayHeapAllocator_576_ctor

// @f4 0x1425574d0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BSPathingNode_8_ctor {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x248.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x244];
    Member member;

    Holder* BSTSmallArray_BSPathingNode_8_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::BSTSmallArray_BSPathingNode_8_ctor()
{
    count = 2147483648;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSTSmallArray_BSPathingNode_8_ctor

// @f4 0x142557510  bscore/BSTArray.inl:155
extern "C" {
void BSPathingNode_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
void BSTArrayBase_dtor(void* member);
}

struct Elem {
    uint8_t bytes[72];
};

struct SmallArr {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[576];
    };
    uint32_t size;

    void* Data() { return local ? inlineBuf : buf; }
    void Clear();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void SmallArr::Clear() {
    if (Data()) {
        uint32_t n = size;
        Elem* p = (Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            BSPathingNode_dtor(&p[i]);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}

// @f4 0x1425575c0  bshavok/bhkWorld.h:668
namespace ns_bhkPickData_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void bhkPickData_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xe0);
    }
}
}   // namespace ns_bhkPickData_operator_delete

// @f4 0x142557610
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_576(void** self, uint32_t flags) {
    *self = BSTArrayBase_IAllocatorFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x142557660
namespace ns_BSPathingSearchRayCast_scalar_deleting_dtor {
struct BSPathingSearchRayCast;
struct BSPathingRequest;

struct BSPathingSearchRayCast
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x2f];
    unsigned char m38; // +0x38
    uint8_t pad39[0x2f];
    BSPathingRequest* spRequest; // +0x68
};

struct BSPathingRequest
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSPathingSearchRayCast_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSPathingLocation_dtor(void*);

void* BSPathingSearchRayCast_scalar_deleting_dtor(BSPathingSearchRayCast* apArg1, int apArg2)
{
    apArg1->m0 = BSPathingSearchRayCast_vftable;
    if (apArg1->spRequest != 0)
    {
        BSPathingRequest* value = apArg1->spRequest;
        if (_InterlockedDecrement((long*)&apArg1->spRequest->uiRefCount) == 0)
        {
            value->vf0(1);
        }
    }
    BSPathingLocation_dtor(&apArg1->m38);
    BSPathingLocation_dtor(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSPathingSearchRayCast_scalar_deleting_dtor

// @f4 0x1425576f0
namespace ns_bhkPickData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void bhkPickData_dtor(void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* bhkPickData_scalar_deleting_dtor(void* p, uint32_t flags) {
    bhkPickData_dtor(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0xe0);
    }
    return p;
}
}   // namespace ns_bhkPickData_scalar_deleting_dtor

// @f4 0x142557750  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSPathingNode_BSTSmallArrayHeapAllocator_576_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x240>, public BSTArrayBase {
public:
    uint32_t BSTArray_BSPathingNode_BSTSmallArrayHeapAllocator_576_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_BSPathingNode_BSTSmallArrayHeapAllocator_576_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x240> > functor(this);
    return AddUninitialized(functor, oldCapacity, 72);
}
}   // namespace ns_BSTArray_BSPathingNode_BSTSmallArrayHeapAllocator_576_AddUninitialized

// @f4 0x142557790  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_576_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_576_Allocate(Obj* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, auiSize, auiElemSize, 576); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_576_Allocate

// @f4 0x1425577a0  bscore/BSTSmallArray.inl:36
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_576_Allocate(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0x240);
}

// @f4 0x1425577b0  bspathfinding/BSPathingSearchRayCast.h:99
int64_t BSPrecisionTimer_GetTimer();  // the current tick count

// Answers whether the timer's limit (+0xB0) is set and has been exceeded since its start (+0xA8).
bool BSPathingSearchRayCast_CheckUpdateTime(char* object)
{
    int64_t limit = *reinterpret_cast<int64_t*>(object + 0xB0);
    if (limit && BSPrecisionTimer_GetTimer() - *reinterpret_cast<int64_t*>(object + 0xA8) > *reinterpret_cast<int64_t*>(object + 0xB0)) {
        return true;
    }
    return false;
}

// @f4 0x1425577f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPathingNode_BSTSmallArrayHeapAllocator_576_Clear {
struct LargeItem {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

void BSPathingNode_dtor(LargeItem* item);

// A small array keeping up to 8 items inline; bit 31 of the first word marks inline storage.
struct SmallItemArray {
    bool IsLocal() const { return (capacityAndFlag >> 31) != 0; }
    LargeItem* Data() {
        return IsLocal() ? reinterpret_cast<LargeItem*>(&heapItems) : heapItems;
    }
    uint32_t& Size() { return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(this) + 0x248); }

    uint32_t capacityAndFlag;
    uint32_t unk04;
    LargeItem* heapItems;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallItemArray* array);

// Destroys all items; frees the heap block too when release is set.
void BSTArray_BSPathingNode_BSTSmallArrayHeapAllocator_576_Clear(SmallItemArray* array, bool abFreeMemory) {
    if (array->Data()) {
        uint32_t count = array->Size();
        LargeItem* item = array->Data();
        for (uint32_t i = 0; i < count; ++i) {
            BSPathingNode_dtor(item);
            ++item;
        }
        if (abFreeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        }
        array->Size() = 0;
    }
}
}   // namespace ns_BSTArray_BSPathingNode_BSTSmallArrayHeapAllocator_576_Clear

// @f4 0x142557880  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_576_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_576_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_576_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_576_Deallocate

// @f4 0x142557890  bscore/BSTSmallArray.inl:59
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_576_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}

// @f4 0x1425578a0  bscore/BSTArray.inl:1452
struct ArrayElement48
{
	void BSPathingNode_dtor();  // destroy in place

	uint8_t storage[0x48];
};

// Small array: bit 31 of the header says the elements are stored inline.
struct SmallElementArray
{
	ArrayElement48* GetData()
	{
		return (header & 0x80000000) ? reinterpret_cast<ArrayElement48*>(&heapData) : heapData;
	}

	void BSTArray_BSPathingNode_BSTSmallArrayHeapAllocator_576_DestructItems(uint32_t a_start, uint32_t a_count);

	uint32_t        header;    // 00
	uint32_t        unk04;     // 04
	ArrayElement48* heapData;  // 08 (or the first inline element)
};

// src: reasoned - destroys a_count elements starting at a_start.
void SmallElementArray::BSTArray_BSPathingNode_BSTSmallArrayHeapAllocator_576_DestructItems(uint32_t a_start, uint32_t a_count)
{
	ArrayElement48* element = GetData() + a_start;
	for (uint32_t i = 0; i < a_count; ++i)
		element[i].BSPathingNode_dtor();
}

// @f4 0x142557910  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSNavmeshEdgeLocation_BSTArrayHeapAllocator_MoveItems {
struct BSNavmeshEdgeLocation;  // BSNavmeshEdgeLocation

// BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>
struct BSNavmeshEdgeLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSNavmeshEdgeLocationArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 40  /* sizeof(BSNavmeshEdgeLocation) */);
}
}   // namespace ns_BSTArray_BSNavmeshEdgeLocation_BSTArrayHeapAllocator_MoveItems

// @f4 0x142557990  bscore/BSTArray.h:844
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_576_Reallocate {
void BSTSmallArrayHeapAllocatorCore_Reallocate(void* heap, void* a, void* b, void* c, uint32_t d, uint32_t e, uint32_t f) throw();

struct Functor {
    char pad[8];
    void* heap;
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_576_Reallocate(void* a, void* b, void* c, uint32_t d, uint32_t e);
};

void Functor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_576_Reallocate(void* auiMinNewSizeInItems, void* auiFrontCopyCount, void* auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize) {
    BSTSmallArrayHeapAllocatorCore_Reallocate(heap, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize, 0x240);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_576_Reallocate

// @f4 0x1425579f0  bscore/BSTArray.inl:1040
void BSTArray_BSNavmeshEdgeLocation_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 40);
        array->elements.size -= count;
    }
}

// @f4 0x142557a50  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BSPathingNode_BSTSmallArrayHeapAllocator_576_Swap {
struct Entry
{
    uint8_t value[72];
};

void BSTArrayInternal_SwapElements(void* first, void* second, void* scratch, size_t size);

struct InlineEntryArray
{
    uint32_t capacityAndFlags;
    union
    {
        Entry* allocation;
        Entry inlineEntries[1];
    };

    Entry* Data()
    {
        const uint32_t inlineFlag = capacityAndFlags >> 31;
        return inlineFlag ? inlineEntries : allocation;
    }

    void BSTArray_BSPathingNode_BSTSmallArrayHeapAllocator_576_Swap(uint32_t first, uint32_t second);
};

void InlineEntryArray::BSTArray_BSPathingNode_BSTSmallArrayHeapAllocator_576_Swap(uint32_t aiIndex1, uint32_t aiIndex2)
{
    Entry scratch;
    BSTArrayInternal_SwapElements(&Data()[aiIndex1], &Data()[aiIndex2], &scratch, sizeof(scratch));
}
}   // namespace ns_BSTArray_BSPathingNode_BSTSmallArrayHeapAllocator_576_Swap

// @f4 0x142557aa0  bscore/BSTArray.inl:1231
void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Calls BSTArrayInternal_SwapElements for 0x48-byte items, giving it room for one item on the stack.
void BSTArrayInternal_SwapItems_BSPathingNode_72_Swap(void* target, void* source)
{
    char scratch[0x48];
    BSTArrayInternal_SwapElements(target, source, scratch, 0x48);
}

// @f4 0x142b3fc40  bspathfinding/BSPathingSearchRayCast.cpp:43
void atexit_BSPathingSearchRayCast_spRootDrawNode();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSPathingSearchRayCast_spRootDrawNode()
{
    atexit_atonexit(atexit_BSPathingSearchRayCast_spRootDrawNode);
}

// @f4 0x142b3fc50  bscore/bscoremath.h:47
extern float DEG_1_BSPathingSearchRayCast;
extern float real_41700000;
extern float DEG_15_BSPathingSearchRayCast;

void init_DEG_15_BSPathingSearchRayCast()
{
	DEG_15_BSPathingSearchRayCast = real_41700000 * DEG_1_BSPathingSearchRayCast;
}

// @f4 0x142b3fc70  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSPathingSearchRayCast;
extern float DEG_1_BSPathingSearchRayCast;

void init_DEG_1_BSPathingSearchRayCast()
{
    DEG_1_BSPathingSearchRayCast = DEG_TO_RAD_BSPathingSearchRayCast;
}

// @f4 0x142b3fc90  bshavok/bhkconvert.h:58
extern float real_3f800000;
extern float fHk2BSScaleSC_BSPathingSearchRayCast;
extern float fBS2HkScaleSC_BSPathingSearchRayCast;

void init_bhkConvert_fBS2HkScaleSC_BSPathingSearchRayCast()
{
	fBS2HkScaleSC_BSPathingSearchRayCast = real_3f800000 / fHk2BSScaleSC_BSPathingSearchRayCast;
}

// @f4 0x142b3fcb0  bspathfinding/MovementDefines.h:247
extern float DEG_15_BSPathingSearchRayCast;
extern float fMaxAngleToConsiderForwardC_BSPathingSearchRayCast;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathingSearchRayCast()
{
    fMaxAngleToConsiderForwardC_BSPathingSearchRayCast = DEG_15_BSPathingSearchRayCast;
}

// @f4 0x142b3fcd0  bspathfinding/MovementDefines.h:205
extern float DEG_1_BSPathingSearchRayCast;
extern float fSmallAngleS_BSPathingSearchRayCast;

void init_Movement_Constants_fSmallAngleS_BSPathingSearchRayCast()
{
    fSmallAngleS_BSPathingSearchRayCast = DEG_1_BSPathingSearchRayCast;
}

// @f4 0x142b3fcf0  bspathfinding/MovementDefines.h:208
extern float DEG_1_BSPathingSearchRayCast;
extern float fSmallAngleSpeedS_BSPathingSearchRayCast;

void init_Movement_Constants_fSmallAngleSpeedS_BSPathingSearchRayCast()
{
    fSmallAngleSpeedS_BSPathingSearchRayCast = DEG_1_BSPathingSearchRayCast;
}

// @f4 0x142b3fd10  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BSPathingSearchRayCast;
extern float vBS2HkScaleSC_BSPathingSearchRayCast;
extern float vBS2HkScaleSC_m128_f32_1_BSPathingSearchRayCast;
extern float vBS2HkScaleSC_m128_f32_2_BSPathingSearchRayCast;

void init_bhkConvert_vBS2HkScaleSC_BSPathingSearchRayCast()
{
	vBS2HkScaleSC_BSPathingSearchRayCast = fBS2HkScaleSC_BSPathingSearchRayCast;
	vBS2HkScaleSC_m128_f32_1_BSPathingSearchRayCast = fBS2HkScaleSC_BSPathingSearchRayCast;
	vBS2HkScaleSC_m128_f32_2_BSPathingSearchRayCast = fBS2HkScaleSC_BSPathingSearchRayCast;
}

// @f4 0x142b3fd40  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_BSPathingSearchRayCast;
extern float vHk2BSScaleSC_BSPathingSearchRayCast;
extern float vHk2BSScaleSC_m128_f32_1_BSPathingSearchRayCast;
extern float vHk2BSScaleSC_m128_f32_2_BSPathingSearchRayCast;

void init_bhkConvert_vHk2BSScaleSC_BSPathingSearchRayCast()
{
	vHk2BSScaleSC_BSPathingSearchRayCast = fHk2BSScaleSC_BSPathingSearchRayCast;
	vHk2BSScaleSC_m128_f32_1_BSPathingSearchRayCast = fHk2BSScaleSC_BSPathingSearchRayCast;
	vHk2BSScaleSC_m128_f32_2_BSPathingSearchRayCast = fHk2BSScaleSC_BSPathingSearchRayCast;
}

// @f4 0x142c03eb0
namespace ns_atexit_BSPathingSearchRayCast_spRootDrawNode {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* BSPathingSearchRayCast_spRootDrawNode;

void atexit_BSPathingSearchRayCast_spRootDrawNode()
{
    NiRefObject* object = BSPathingSearchRayCast_spRootDrawNode;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BSPathingSearchRayCast_spRootDrawNode
