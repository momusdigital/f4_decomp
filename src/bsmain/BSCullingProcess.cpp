// Functions of bsmain/BSCullingProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <emmintrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include "Setting.h"
#include "shared/CullState.h"
#include "shared/HashMap.h"
#include "shared/OwnedRef.h"
#include "shared/Position.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "NiBound.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/RefCounted.h"
#include "shared/NiFrustum.h"
#include "fields/BSCullingGroup.h"
#include "fields/NiCullingProcess.h"
#include "types/ScrapHeap.h"
#include "types/BSCuller.h"
#include "types/BSCompoundFrustum.h"
#include "types/NiCamera.h"
#include "types/BSPortalGraphEntry.h"
#include "types/NiCollisionObject.h"
#include "types/NiFrustumPlanes.h"
#include "types/NiVisibleArray.h"
#include "types/BSCullingProcess.h"

// @f4 0x141ccb850  bsmain/BSCullingProcess.cpp:1119
namespace ns_CullingJob_QBatchEnabled {
extern uint8_t CullingJob_INI_bBatchEnabled_uValue_str;

uint32_t CullingJob_QBatchEnabled()
{
    return CullingJob_INI_bBatchEnabled_uValue_str;
}
}   // namespace ns_CullingJob_QBatchEnabled

// @f4 0x141ccb860  bsmain/BSCullingProcess.cpp:1123
namespace ns_CullingJob_BeginBatch {
struct Manager { char pad[0x40]; char sub[8]; };

extern Manager* BSTSingletonSDMBase_pinstanceS_BatchCull;

void BSJobs_JobList_Wait(void* sub);

void CullingJob_BeginBatch()
{
    BSJobs_JobList_Wait(BSTSingletonSDMBase_pinstanceS_BatchCull->sub);
}
}   // namespace ns_CullingJob_BeginBatch

// @f4 0x141ccb880  bsmain/BSCullingProcess.cpp:1134
namespace ns_CullingJob_EndBatch {
extern void* BSTSingletonSDMBase_pinstanceS_BatchCull;
void CullingJob_BatchCull_EndBatch(void*);

void CullingJob_EndBatch()
{
    CullingJob_BatchCull_EndBatch(BSTSingletonSDMBase_pinstanceS_BatchCull);
}
}   // namespace ns_CullingJob_EndBatch

// @f4 0x141ccb8a0  bsmain/BSCullingProcess.cpp:1138
namespace ns_CullingJob_WaitBatch {
extern void* BSTSingletonSDMBase_pinstanceS_BatchCull;
void CullingJob_BatchCull_WaitBatch(void*);

void CullingJob_WaitBatch()
{
    CullingJob_BatchCull_WaitBatch(BSTSingletonSDMBase_pinstanceS_BatchCull);
}
}   // namespace ns_CullingJob_WaitBatch

// @f4 0x141ccb8c0  bsmain/BSCullingProcess.cpp:1130
namespace ns_CullingJob_AddGroupToBatch {
class BSCullingGroup;
class BSShaderAccumulator;
class NiCamera;
class NiFrustumPlanes;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BatchCull;
extern "C" void CullingJob_BatchCull_AddGroupToBatch(void* self, void* a2, uint8_t a3, uint8_t a4, void* a5, void* a6, void* a7);

extern "C" void CullingJob_AddGroupToBatch(void* apGroup, bool abFirstStageOnly, bool abUseExistingVis, void* apAccumulator, void* apCustomCamera, void* apCustomPlanes)
{
    CullingJob_BatchCull_AddGroupToBatch(BSTSingletonSDMBase_pinstanceS_BatchCull, apGroup, abFirstStageOnly, abUseExistingVis, apAccumulator, apCustomCamera, apCustomPlanes);
}
}   // namespace ns_CullingJob_AddGroupToBatch

// @f4 0x141ccb900  bsmain/BSCullingProcess.cpp:114
namespace ns_BSCuller_dtor {
// Does nothing (an empty override or callback).
void BSCuller_dtor()
{
}
}   // namespace ns_BSCuller_dtor

// @f4 0x141ccb910  bsmain/BSCullingProcess.cpp:132
namespace ns_BSCuller_SetClipPlanes {
// BSCuller_SetClipPlanes copies a fixed 96-byte block as six 16-byte chunks.
// Source may be unaligned; the destination is 16-byte aligned.
void BSCuller_SetClipPlanes(__m128* dst, const __m128* apPlanes) {
    // Byte distance from the advancing source pointer to the destination block.
    ptrdiff_t dstOffset = (char*)dst - (const char*)apPlanes;
    size_t remaining = 6;

    while (remaining--) {
        __m128 chunk = _mm_loadu_ps((const float*)apPlanes);
        ++apPlanes;
        *(__m128*)((char*)apPlanes + dstOffset - 16) = chunk;
    }
}
}   // namespace ns_BSCuller_SetClipPlanes

// @f4 0x141ccb940  bsmain/BSCullingProcess.cpp:145
namespace ns_BSCuller_Add {
struct NiBound {
  float x, y, z, radius;
};
struct BSGeometry;
struct NiAVObject {
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual const void *IsNode() const;
  virtual void *IsNode();
  virtual void *IsSwitchNode();
  virtual void *IsFadeNode();
  virtual void *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  unsigned char sceneState[0x100];
  unsigned __int64 flags;
  bool flagged() const { return ((flags >> 11) & 1) != 0; }
};
struct BSGeometry : NiAVObject {
  unsigned char geometryData[0x158 - 0x110];
  unsigned char type;
};
struct BoundInstance {
  unsigned char transforms[0xc0];
  NiBound bound;
  unsigned char instanceState[0x20];
};
struct InstancedGeometry : BSGeometry {
  unsigned char instanceState[0x1c0 - 0x160];
  BoundInstance *instances;
  unsigned char storage[8];
  unsigned instanceCount;
};
struct GeometryFlags {
  unsigned char result, flagged, first, second, third;
};
struct BSCuller {
  unsigned char state[0x60];
  float bounds[2048];
  NiAVObject *objects[512];
  GeometryFlags entries[512];
  unsigned char batchState[8];
  unsigned count;
  unsigned char first, second, third;
  bool bIgnorePrecull;
  void putBound(const NiBound &bound) {
    unsigned group = count / 4;
    unsigned lane = count - group * 4;
    float *row = bounds + static_cast<size_t>(group * 4) * 4 + lane;
    row[0] = bound.x;
    row[4] = bound.y;
    row[8] = bound.z;
    row[12] = bound.radius;
  }
  void finish(unsigned flagged) {
    entries[count].flagged = static_cast<unsigned char>(flagged);
    entries[count].first = first;
    entries[count].second = second;
    entries[count].third = third;
    ++count;
    first = 0;
    second = 0;
    third = 0;
  }
    int Add(NiAVObject *object, const NiBound &bound, int start);
};
bool BSPreCulledObjects_QEnabled();
int BSCuller::Add(NiAVObject *apObj, const NiBound &aBound,
                  int aiCombinedStart) {
  int next = -1;
  bool skip = BSPreCulledObjects_QEnabled() && !bIgnorePrecull;
  if (aiCombinedStart < 0) {
    objects[count] = apObj;
    putBound(aBound);
    finish(apObj->flagged() || skip);
  }
  if (!skip && apObj->IsGeometry() && apObj->IsGeometry()->type == 15) {
    InstancedGeometry *geometry = static_cast<InstancedGeometry *>(apObj);
    unsigned i = aiCombinedStart > 0 ? aiCombinedStart : 0;
    for (; i < geometry->instanceCount; ++i) {
      if (count >= 512)
        break;
      const NiBound &instance = geometry->instances[i].bound;
      objects[count] = 0;
      putBound(instance);
      finish(apObj->flagged());
    }
    if (i < geometry->instanceCount)
      next = i;
  }
  return next;
}
}   // namespace ns_BSCuller_Add

// @f4 0x141ccbbf0  bsmain/BSCullingProcess.cpp:248
namespace ns_BSCuller_Process {
struct BSCuller;

struct BSCuller
{
	char pad00[0x3a60];
	BSCompoundFrustum* pCompoundFrustum;
	unsigned int uiSize;
	char pad3a6c[0x3];
	unsigned char bIgnorePrecull;
    void Process(bool auiArg1);
};


unsigned char BSPreCulledObjects_QEnabled();
void BSCuller_ProcessCompoundFrustum(BSCuller*, unsigned int);
void BSCuller_ProcessVectorFrustum(BSCuller*, unsigned int);

void BSCuller::Process(bool abUsePreviousResults)
{
	if (uiSize > 0)
	{
	unsigned char enabled = BSPreCulledObjects_QEnabled();
	if (!(unsigned char)enabled || bIgnorePrecull)
	{
	BSCompoundFrustum* p3a602 = pCompoundFrustum;
	if (p3a602)
	{
	if (p3a602->iFreeOp)
	{
	BSCuller_ProcessCompoundFrustum(this, (unsigned char)((unsigned char)abUsePreviousResults));
	return;
	}
	}
	BSCuller_ProcessVectorFrustum(this, (unsigned char)((unsigned char)abUsePreviousResults));
	}
	}
}
}   // namespace ns_BSCuller_Process

// @f4 0x141ccbc70  bsmain/BSCullingProcess.cpp:267
namespace ns_BSCuller_TestSingle {
// src: PC_PDB_2019 0x141ccbc70
// BSCuller::TestSingle (BSMain/BSCullingProcess.cpp): tests one object's world bound against the culler's six frustum
// planes, then against the compound frustum when one is set.


// src: PC_PDB_2019 (DirectX::XMFLOAT4A)
namespace DirectX
{
struct __declspec(align(16)) XMFLOAT4A
{
    float x;
    float y;
    float z;
    float w;
};
}


// src: PC_PDB_2019 (BSCompoundFrustum, the fields this function reads; reasoned field names)
class BSCompoundFrustum
{
public:
    bool Process(NiAVObject* apObject);

    char frustumData[0xc4];   // 00
    unsigned int uiNumOps;    // c4
    char pad[0xcc - 0xc8];    // c8
    bool bSkipViewFrustum;    // cc
};

// src: PC_PDB_2019 (BSCuller, the fields this function uses)
class BSCuller
{
public:
    bool TestSingle(NiAVObject& aObject);

    bool TestSphere(const DirectX::XMFLOAT4A& arSphere) const
    {
        bool bInside = true;
        for (unsigned int i = 0; i < 6 && bInside; ++i)
        {
            const DirectX::XMFLOAT4A& kPlane = kPlanes[i];
            bInside = kPlane.x * arSphere.x + kPlane.y * arSphere.y + kPlane.z * arSphere.z - kPlane.w + arSphere.w > 0.0f;
        }
        return bInside;
    }

    DirectX::XMFLOAT4A kPlanes[6];          // 0000
    char cullData[0x3a60 - 0x60];           // 0060 sphere bounds, objects, flags
    BSCompoundFrustum* pCompoundFrustum;    // 3a60
};

// src: PC_PDB_2019 0x141ccbc70
bool BSCuller::TestSingle(NiAVObject& aObject)
{
    DirectX::XMFLOAT4A kbound = reinterpret_cast<const DirectX::XMFLOAT4A&>(aObject.m_kWorldBound);
    if (pCompoundFrustum && pCompoundFrustum->uiNumOps)
    {
        if ((pCompoundFrustum->bSkipViewFrustum || TestSphere(kbound)) && pCompoundFrustum->Process(&aObject))
            return true;
        return false;
    }
    return TestSphere(kbound);
}
}   // namespace ns_BSCuller_TestSingle

// @f4 0x141ccc190  bsmain/BSCullingProcess.cpp:356
namespace ns_BSCuller_ProcessCompoundFrustum {
extern const __m128 DirectX_g_XMZero, DirectX_g_XMOne, DirectX_PackedVector_XMStoreUByteN4_ScaleUByteN4;
extern const __m128i DirectX_PackedVector_XMStoreUByteN4_MaskUByteN4;
struct WidePlane {
    __m128 x, y, z, w;
};
struct Bounds4 {
    __m128 x, y, z, radius;

    explicit Bounds4(const __m128 *rows)
        : x(rows[0]), y(rows[1]), z(rows[2]), radius(rows[3]) {}
    Bounds4(__m128 a, __m128 b, __m128 c, __m128 d) : x(a), y(b), z(c), radius(d) {}
    void UnpackTo(NiBound (&bounds)[4]) const {
        __m128 xyLow = _mm_shuffle_ps(x, y, 0x44);
        __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
        __m128 zwLow = _mm_shuffle_ps(z, radius, 0x44);
        __m128 zwHigh = _mm_shuffle_ps(z, radius, 0xee);
        _mm_store_ps(&bounds[0].m_kCenter.x, _mm_shuffle_ps(xyLow, zwLow, 0x88));
        _mm_store_ps(&bounds[1].m_kCenter.x, _mm_shuffle_ps(xyLow, zwLow, 0xdd));
        _mm_store_ps(&bounds[2].m_kCenter.x, _mm_shuffle_ps(xyHigh, zwHigh, 0x88));
        _mm_store_ps(&bounds[3].m_kCenter.x, _mm_shuffle_ps(xyHigh, zwHigh, 0xdd));
    }
    void Store(NiBound (&out)[4]) const {
        _mm_store_ps(&out[0].m_kCenter.x, x);
        _mm_store_ps(&out[1].m_kCenter.x, y);
        _mm_store_ps(&out[2].m_kCenter.x, z);
        _mm_store_ps(&out[3].m_kCenter.x, radius);
    }
    Bounds4 Unpack() const {
        __m128 xyLow = _mm_shuffle_ps(x, y, 0x44);
        __m128 zwLow = _mm_shuffle_ps(z, radius, 0x44);
        __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
        __m128 zwHigh = _mm_shuffle_ps(z, radius, 0xee);
        __m128 first = _mm_shuffle_ps(xyLow, zwLow, 0x88);
        __m128 second = _mm_shuffle_ps(xyLow, zwLow, 0xdd);
        __m128 third = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
        __m128 fourth = _mm_shuffle_ps(xyHigh, zwHigh, 0xdd);
        return Bounds4(first, second, third, fourth);
    }
};
struct Visibility4 {
    union {
        float packedVisibility;
        unsigned char lane[4];
    };
    void Store(__m128 v) {
        v = _mm_min_ps(_mm_max_ps(v, DirectX_g_XMZero), DirectX_g_XMOne);
        __m128i bits =
            _mm_and_si128(_mm_cvttps_epi32(_mm_mul_ps(v, DirectX_PackedVector_XMStoreUByteN4_ScaleUByteN4)), DirectX_PackedVector_XMStoreUByteN4_MaskUByteN4);
        __m128i pairs = _mm_or_si128(_mm_shuffle_epi32(bits, 0xee), bits);
        __m128i odds = _mm_shuffle_epi32(pairs, 0x55);
        __m128i packed = _mm_or_si128(_mm_add_epi32(odds, odds), pairs);
        _mm_store_ss(&packedVisibility, _mm_castsi128_ps(packed));
    }
};
class BSCuller {
    struct GeometryFlags {
        // Keep the full packed visibility byte when merging the previous result.
        unsigned char bCullResults;
        bool bAlwaysRender, bBeginGroupingAlphas, bEndGroupingAlphas, bNoSortGroupedAlphas;
    };
    // Each aligned plane or sphere row contains four floats loaded together.
    __m128 kPlanes[6], fpSphereBounds[512];
    NiAVObject *pObject[512];
    GeometryFlags pFlags[512];
    BSCompoundFrustum *pCompoundFrustum;
    unsigned uiSize;
    bool bBeginGroupingAlphas, bEndGroupingAlphas, bNoSortGroupedAlphas, bIgnorePrecull;

    unsigned NeedsTest(unsigned i) const {
        return !(pFlags[i].bCullResults | static_cast<unsigned char>(pFlags[i].bAlwaysRender));
    }
    // The low bit forces evaluation. The next four bits select individual bounds.
    __forceinline unsigned BatchMask(unsigned i, bool usePrevious) const {
        unsigned mask = NeedsTest(i + 3);
        mask = (mask << 1) | NeedsTest(i + 2);
        mask = (mask << 1) | NeedsTest(i + 1);
        mask = (mask << 1) | NeedsTest(i);
        return (mask << 1) | !usePrevious;
    }
    void ProcessCompoundFrustum(bool abUsePreviousResults);
};

// src: PC_PDB_2019 0x141ccc190
void BSCuller::ProcessCompoundFrustum(bool abUsePreviousResults) {
    if (pCompoundFrustum->bSkipViewFrustum) {
        for (unsigned i = 0; i < uiSize; i += 4) {
            unsigned mask = BatchMask(i, abUsePreviousResults);
            if (mask) {
                __declspec(align(16)) NiBound kbounds[4];
                Bounds4(fpSphereBounds + i).UnpackTo(kbounds);
                mask >>= 1;
                for (unsigned j = 0; j < 4; ++j, mask >>= 1) {
                    if (mask & 1)
                        pFlags[i + j].bCullResults = pCompoundFrustum->Process(kbounds[j]);
                    else
                        pFlags[i + j].bCullResults |=
                            static_cast<unsigned char>(pFlags[i + j].bAlwaysRender);
                }
            }
        }
    } else {
        const __m128 zero = DirectX_g_XMZero, one = DirectX_g_XMOne;
        __m128 planes[6];
        for (unsigned p = 0; p < 6; ++p)
            planes[p] = kPlanes[p];
        WidePlane wideplanes[6];
        for (unsigned p = 0; p < 6; ++p) {
            __m128 plane = planes[p];
            wideplanes[p].x = _mm_shuffle_ps(plane, plane, 0x00);
            wideplanes[p].y = _mm_shuffle_ps(plane, plane, 0x55);
            wideplanes[p].z = _mm_shuffle_ps(plane, plane, 0xaa);
            wideplanes[p].w = _mm_shuffle_ps(plane, plane, 0xff);
        }
        for (unsigned i = 0; i < uiSize; i += 4) {
            unsigned mask = BatchMask(i, abUsePreviousResults);
            if (mask) {
                const Bounds4 group(fpSphereBounds + i);
                __m128 visible = one;
                for (unsigned p = 0; p < 6; ++p) {
                    __m128 x = wideplanes[p].x;
                    __m128 y = wideplanes[p].y;
                    __m128 z = wideplanes[p].z;
                    __m128 dist = _mm_mul_ps(group.y, y);
                    dist = _mm_add_ps(_mm_mul_ps(group.x, x), dist);
                    dist = _mm_add_ps(_mm_mul_ps(group.z, z), dist);
                    dist = _mm_add_ps(_mm_sub_ps(dist, wideplanes[p].w), group.radius);
                    __m128 inside = _mm_cmpge_ps(dist, zero);
                    visible = _mm_mul_ps(visible, _mm_or_ps(_mm_and_ps(inside, one),
                                                            _mm_andnot_ps(inside, zero)));
                }
                __declspec(align(16)) NiBound kbounds[4];
                group.Unpack().Store(kbounds);
                Visibility4 btempresult;
                btempresult.Store(visible);
                mask >>= 1;
                for (unsigned j = 0; j < 4; ++j, mask >>= 1) {
                    if ((mask & 1) && btempresult.lane[j])
                        pFlags[i + j].bCullResults = pCompoundFrustum->Process(kbounds[j]);
                    else
                        pFlags[i + j].bCullResults =
                            btempresult.lane[j] |
                            static_cast<unsigned char>(pFlags[i + j].bAlwaysRender);
                }
            }
        }
    }
}
}   // namespace ns_BSCuller_ProcessCompoundFrustum

// @f4 0x141ccc7d0  bsmain/BSCullingProcess.cpp:1095
namespace ns_CullingJob_SubGroup_dtor {
void BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Clear(void*, unsigned char);

void CullingJob_SubGroup_dtor(void* first)
{
    BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Clear(first, 1);
}
}   // namespace ns_CullingJob_SubGroup_dtor

// @f4 0x141ccc7e0  bsmain/BSCullingProcess.cpp:487
namespace ns_BSCullingGroup_SetClipPlanes {
struct NiFrustumPlanes {
    float planes[6][4];
};

struct XMFLOAT4A {
    __m128 planes[6];
};

__declspec(align(16)) struct RenderBatch {
    XMFLOAT4A frustum;
    uint8_t batchData[0x3a70 - sizeof(XMFLOAT4A)];
};

template <class T, size_t ChunkCapacity>
struct ChunkedList {
    struct Chunk {
        T items[ChunkCapacity];
        Chunk* next;
    };

    struct Iterator {
        T* cur;
        Chunk* chunk;

        Iterator() : cur(0), chunk(0) {}
        Iterator(Chunk* c, T* p) : cur(c ? p : 0), chunk(c) {}

        T* operator->() const { return cur; }

        Iterator& operator++() {
            ++cur;
            if (cur >= chunk->items + ChunkCapacity) {
                chunk = chunk->next;
                if (chunk) {
                    cur = chunk->items;
                }
            }
            return *this;
        }

        bool operator!=(const Iterator& rhs) const {
            return cur != rhs.cur;
        }
    };

    Chunk* firstChunk;
    uint64_t chunkCount;
    Chunk* lastChunk;
    uint64_t capacity;
    T* endPtr;
    T* beginPtr;
    uint64_t count;

    Iterator End() const {
        T* p = endPtr;
        if (lastChunk && p >= lastChunk->items + ChunkCapacity) {
            Chunk* next = lastChunk->next;
            if (next) {
                p = next->items;
            }
        }
        Iterator it;
        it.cur = p;
        it.chunk = 0;
        return it;
    }

    Iterator Begin() const {
        return (beginPtr == endPtr) ? End() : Iterator(firstChunk, beginPtr);
    }
};

struct BatchGroup {
    ChunkedList<RenderBatch, 1> batches;
    uint64_t userData;
};

struct BSCullingGroup {
    XMFLOAT4A frustum;
    ChunkedList<BatchGroup, 16> groups;
    BatchGroup primaryBatches;
    BatchGroup secondaryBatches;
    ChunkedList<RenderBatch, 1> tertiaryBatches;

    void BSCullingGroup_SetClipPlanes(const NiFrustumPlanes& src);
};

void BSCullingGroup::BSCullingGroup_SetClipPlanes(const NiFrustumPlanes& apPlanes) {
    const float (*s)[4] = apPlanes.planes;
    __m128* d = frustum.planes;
    size_t n = 6;
    do {
        *d = _mm_loadu_ps(*s);
        ++s;
        ++d;
    } while (--n != 0);

    for (ChunkedList<RenderBatch, 1>::Iterator it = primaryBatches.batches.Begin(), end = primaryBatches.batches.End();
         it != end; ++it) {
        const __m128* ps = frustum.planes;
        __m128* pd = it->frustum.planes;
        size_t count = 6;
        do {
            *pd = *ps;
            ++ps;
            ++pd;
        } while (--count != 0);
    }

    for (ChunkedList<RenderBatch, 1>::Iterator it = secondaryBatches.batches.Begin(), end = secondaryBatches.batches.End();
         it != end; ++it) {
        const __m128* ps = frustum.planes;
        __m128* pd = it->frustum.planes;
        size_t count = 6;
        do {
            *pd = *ps;
            ++ps;
            ++pd;
        } while (--count != 0);
    }

    for (ChunkedList<BatchGroup, 16>::Iterator group = groups.Begin(), groupEnd = groups.End();
         group != groupEnd; ++group) {
        for (ChunkedList<RenderBatch, 1>::Iterator it = group->batches.Begin(), end = group->batches.End();
             it != end; ++it) {
            const __m128* ps = frustum.planes;
            __m128* pd = it->frustum.planes;
            size_t count = 6;
            do {
                *pd = *ps;
                ++ps;
                ++pd;
            } while (--count != 0);
        }
    }

    for (ChunkedList<RenderBatch, 1>::Iterator it = tertiaryBatches.Begin(), end = tertiaryBatches.End();
         it != end; ++it) {
        const __m128* ps = frustum.planes;
        __m128* pd = it->frustum.planes;
        size_t count = 6;
        do {
            *pd = *ps;
            ++ps;
            ++pd;
        } while (--count != 0);
    }
}
}   // namespace ns_BSCullingGroup_SetClipPlanes

// @f4 0x141cccc30  bsmain/BSCullingProcess.cpp:565
namespace ns_BSCullingGroup_Add {
struct BSGeometry;
struct NiAVObject {
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual const void *IsNode() const;
  virtual void *IsNode();
  virtual void *IsSwitchNode();
  virtual void *IsFadeNode();
  virtual void *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  unsigned char sceneState[0x100];
  unsigned __int64 flags;
};
struct BSGeometry : NiAVObject {
  unsigned char geometryData[0x138 - 0x110];
  void *geometry;
  unsigned char renderState[0x18];
  unsigned char type;
};
struct CullFlags {
  unsigned char result, flagged, first, second, third;
};
struct __declspec(align(16)) Plane {
  float cells[4];
  Plane &operator=(const Plane &p) {
    _mm_store_ps(cells, _mm_load_ps(p.cells));
    return *this;
  }
};
struct XMFLOAT4A {
  Plane data[6];
};
struct CullingWork {
  XMFLOAT4A planes;
  float bounds[2048];
  NiAVObject *objects[512];
  CullFlags entries[512];
  void *context;
  unsigned count;
  unsigned char first, second, third;
  bool skipOverride;
  void beginGroup(bool marked) {
    first = 1;
    third = marked;
  }
};

extern int BSCuller_Add(CullingWork *, NiAVObject *, const NiBound &, int);
struct BatchPool {
  char state[0x38];
};
extern CullingWork *BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Allocate(BatchPool *);
struct WorkQueue {
  BatchPool pool;
  CullingWork *current;
};
struct BSCullingGroup {
  XMFLOAT4A planes;
  unsigned char state[0x38];
  WorkQueue objects;
  unsigned char queueState[0x40];
  WorkQueue geometry;
  BSCompoundFrustum* context;
  unsigned char options[10];
  bool skipOverride;
    void Add(NiAVObject *object, const NiBound &bound, unsigned flags);
};

void BSCullingGroup::Add(NiAVObject *apObj,
                   const NiBound &aBound, unsigned aFlags) {
  BSGeometry *geometry = apObj->IsGeometry();
  if (geometry) {
    bool start = (aFlags & 4) != 0;
    bool end = (aFlags & 8) != 0;
    bool marked = (aFlags & 16) != 0;
    if (!(aFlags & 1) && geometry->geometry) {
      if (this->geometry.current->count >= 512) {
        this->geometry.current = BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Allocate(&this->geometry.pool);
        this->geometry.current->skipOverride = skipOverride;
        this->geometry.current->planes = planes;
        this->geometry.current->context = context;
      }
      if (start) {
        this->geometry.current->beginGroup(marked);
      }
      BSCuller_Add(this->geometry.current, apObj, aBound, -1);
    } else if (start) {
      this->geometry.current->beginGroup(marked);
    }
    if (end) {
      CullingWork *work = this->geometry.current;
      if (work->first) {
        work->first = 0;
        work->third = 0;
      } else {
        work->second = 1;
      }
    }
  } else {
    if (objects.current->count >= 512) {
      objects.current = BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Allocate(&objects.pool);
      objects.current->skipOverride = skipOverride;
      objects.current->planes = planes;
      objects.current->context = context;
    }
    BSCuller_Add(objects.current, apObj, aBound, -1);
  }
}
}   // namespace ns_BSCullingGroup_Add

// @f4 0x141ccce70  bsmain/BSCullingProcess.cpp:1262
namespace ns_BSCullingGroup_Process {
struct __declspec(align(16)) XMFLOAT4A {
  float x, y, z, w;
};
struct CullingPlanes {
  XMFLOAT4A planes[6];
};
class BSCompoundFrustum {
public:
  char pad[0xc4];
  uint32_t uiPlaneCount;
};
class BSCuller {
public:
  CullingPlanes kPlanes;
  char pad[0x3a60 - sizeof(CullingPlanes)];
  BSCompoundFrustum *pCompoundFrustum;
  uint32_t uiCount;
  char pad2[3];
  bool bIgnorePrecull;
};
class BSCullingGroup;

struct CullerArenaAlloc {};
struct SubGroupAlloc {};

extern void BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Clear(void *self, bool abFreeMemory);
inline void Destroy(BSCuller *) {}
struct SubGroup;
inline void Destroy(SubGroup *);

template <class T, class Alloc, unsigned N> class BSTObjectArena {
public:
  struct Page {
    T items[N];
    Page *next;
  };
  struct iterator {
    T *cur;
    Page *page;
    iterator() {}
    iterator(T *c, Page *p) : cur(c), page(p) {}
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    T &operator*() const { return *cur; }
    void operator++() {
      ++cur;
      if (cur >= page->items + N) {
        page = page->next;
        if (page)
          cur = page->items;
      }
    }
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  T *pEnd;
  T *pBegin;
  uint32_t size;

  void PopPage() {
    Page *n = head->next;
    if (head == tail) {
      pEnd = 0;
      pBegin = 0;
      next = &head;
      tail = 0;
    } else {
      pBegin = n->items;
    }
    head->next = freePages;
    freePages = head;
    head = n;
  }
  T *EndCursor() {
    T *e = pEnd;
    if (tail && e >= tail->items + N) {
      Page *n = tail->next;
      if (n)
        e = n->items;
    }
    return e;
  }
  iterator end() { return iterator(EndCursor(), 0); }
  iterator begin() {
    return pBegin == pEnd ? iterator(EndCursor(), 0) : iterator(head ? pBegin : 0, head);
  }
  __forceinline void Clear() {
    for (; size; --size) {
      Destroy(pBegin);
      ++pBegin;
      if (pBegin >= head->items + N)
        PopPage();
    }
    while (head)
      PopPage();
    next = &head;
    tail = 0;
    pEnd = 0;
    pBegin = 0;
  }
};

struct SubGroup {
  BSTObjectArena<BSCuller, SubGroupAlloc, 1> kCullers;
  char pad[8];
};

inline void Destroy(SubGroup *g) { BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Clear(&g->kCullers, true); }
extern BSCuller *BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Allocate(void *self);
extern bool BSPreCulledObjects_QEnabled();
extern void BSCuller_ProcessCompoundFrustum(BSCuller *self, bool abUsePreviousResults);
extern void BSCuller_ProcessVectorFrustum(BSCuller *self, bool abUsePreviousResults);
extern void BSCullingGroup_ProcessNodeCuller(BSCullingGroup *self, BSCuller &arNodeCuller,
                          void *apSubGroup);

class BSCullingGroup {
public:
  CullingPlanes pCullingPlanes;
  BSTObjectArena<SubGroup, CullerArenaAlloc, 16> kP1SubGroupA;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kNodeCuller;
  BSCuller *pCurN;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP1GeomCuller;
  BSCuller *pCurP1;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP2GeomCuller;
  BSCuller *pCurP2;
  BSCompoundFrustum *pCompoundFrustum;
  const NiCamera* pCamera;
  bool bUseExistingVis;
  bool bCallFadeNodeOnVisible;
  bool bIgnorePrecull;

  void Process(bool abFirstStageOnly);
};

inline void ProcessCuller(BSCuller &c) {
  if (c.uiCount > 0) {
    if (!BSPreCulledObjects_QEnabled() || c.bIgnorePrecull) {
      if (c.pCompoundFrustum && c.pCompoundFrustum->uiPlaneCount)
        BSCuller_ProcessCompoundFrustum(&c, false);
      else
        BSCuller_ProcessVectorFrustum(&c, false);
    }
  }
}

// src: PC_PDB_2019 0x141ccce70
void BSCullingGroup::Process(bool abFirstStageOnly) {
  if (!bUseExistingVis) {
    if (kP1GeomCuller.size) {
      kP1GeomCuller.Clear();
      pCurP1 = BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Allocate(&kP1GeomCuller);
      pCurP1->bIgnorePrecull = bIgnorePrecull;
      XMFLOAT4A *dst = pCurP1->kPlanes.planes;
      for (int i = 0; i < 6; i++)
        _mm_store_ps(&dst[i].x, _mm_load_ps(&pCullingPlanes.planes[i].x));
      pCurP1->pCompoundFrustum = pCompoundFrustum;
    }
    kP1SubGroupA.Clear();
    for (BSCuller &c : kNodeCuller) {
      ProcessCuller(c);
      BSCullingGroup_ProcessNodeCuller(this, c, 0);
    }
  }
  if (!abFirstStageOnly) {
    for (BSCuller &c : kP2GeomCuller)
      ProcessCuller(c);
    for (BSCuller &c : kP1GeomCuller)
      ProcessCuller(c);
    for (SubGroup &g : kP1SubGroupA)
      for (BSCuller &c : g.kCullers)
        ProcessCuller(c);
  }
}
}   // namespace ns_BSCullingGroup_Process

// @f4 0x141ccd520  bsmain/BSCullingProcess.cpp:1565
namespace ns_BSCullingGroup_AccumulatePasses {
class BSShaderAccumulator {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual void Unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void StartAccumulating();
    virtual void FinishAccumulating();
    virtual void RegisterObjectArray();
    virtual void StartGroupingAlphas();
    virtual void StopGroupingAlphas();
};

bool BSMTAManager_QEnabled();
void BSMTAManager_BeginAccumulation(BSShaderAccumulator* context);
void BSMTAManager_EndAccumulation();
void BSRenderPass_EnableBatchAllocMode(bool enable);
bool BSShaderAccumulator_IsGroupingAlphas(BSShaderAccumulator* context);

// One 0x40-byte entry of the block list.
class Unknown_Item {
public:
    void AccumulatePassesFromArena_CullingJob(BSShaderAccumulator* context);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

// Sixteen entries followed by the link to the next block.
struct Unknown_Block {
    Unknown_Item items[16];
    Unknown_Block* next;
};

struct Unknown_Iterator {
    Unknown_Iterator(Unknown_Item* item, Unknown_Block* block) : item(item), block(block) {}
    Unknown_Iterator(const Unknown_Iterator& other) : item(other.item), block(other.block) {}

    Unknown_Iterator& operator++()
    {
        ++item;
        if (item >= block->items + 16) {
            block = block->next;
            if (block) {
                item = block->items;
            }
        }
        return *this;
    }

    Unknown_Item* item;
    Unknown_Block* block;
};

// A queue of entries kept in linked blocks.
struct Unknown_Queue {
    Unknown_Iterator begin() const
    {
        return head == tail ? end() : Unknown_Iterator(firstBlock ? head : nullptr, firstBlock);
    }

    Unknown_Iterator end() const
    {
        Unknown_Item* item = tail;
        if (lastBlock && item >= lastBlock->items + 16 && lastBlock->next) {
            item = lastBlock->next->items;
        }
        return Unknown_Iterator(item, nullptr);
    }

    Unknown_Block* firstBlock;
    uint64_t unk08;
    Unknown_Block* lastBlock;
    uint64_t unk18;
    Unknown_Item* tail;
    Unknown_Item* head;
};

class Unknown_List {
public:
    void AccumulatePassesFromArena_BSCullingGroup(BSShaderAccumulator* context);

    uint64_t unk00;
};

class BSCullingGroup {
public:
    void BSCullingGroup_AccumulatePasses(BSShaderAccumulator* context);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    Unknown_Queue unk60;
    uint64_t unk90;
    uint64_t kNodeCuller_pHead;
    uint64_t kNodeCuller_ppTail;
    uint64_t kNodeCuller_pCurr;
    uint64_t kNodeCuller_pAvail;
    uint64_t kNodeCuller_pCurrAddPos;
    uint64_t kNodeCuller_pCurrHeadPos;
    uint64_t unkC8;
    uint64_t pCurN;
    Unknown_List unkD8;
    uint64_t kP1GeomCuller_ppTail;
    uint64_t kP1GeomCuller_pCurr;
    uint64_t kP1GeomCuller_pAvail;
    uint64_t kP1GeomCuller_pCurrAddPos;
    uint64_t kP1GeomCuller_pCurrHeadPos;
    uint64_t unk108;
    uint64_t pCurP1;
    Unknown_List unk118;
};

static inline void Flush(BSShaderAccumulator* context)
{
    if (BSShaderAccumulator_IsGroupingAlphas(context)) {
        context->StopGroupingAlphas();
    }
}

void BSCullingGroup::BSCullingGroup_AccumulatePasses(BSShaderAccumulator* apAccumulator)
{
    if (BSMTAManager_QEnabled()) {
        BSMTAManager_BeginAccumulation(apAccumulator);
    }
    BSRenderPass_EnableBatchAllocMode(true);
    unk118.AccumulatePassesFromArena_BSCullingGroup(apAccumulator);
    Flush(apAccumulator);
    unkD8.AccumulatePassesFromArena_BSCullingGroup(apAccumulator);
    Flush(apAccumulator);
    Unknown_Iterator it = unk60.begin();
    Unknown_Iterator last = unk60.end();
    for (; it.item != last.item; ++it) {
        it.item->AccumulatePassesFromArena_CullingJob(apAccumulator);
    }
    Flush(apAccumulator);
    BSRenderPass_EnableBatchAllocMode(false);
    if (BSMTAManager_QEnabled()) {
        BSMTAManager_EndAccumulation();
    }
}
}   // namespace ns_BSCullingGroup_AccumulatePasses

// @f4 0x141ccd6b0  bsmain/BSCullingProcess.cpp:1607
namespace ns_BSCullingGroup_Cleanup {
struct BSCullingGroup;

struct Member60_Object
{
	char data[0x38];
};

struct Member98_Object
{
	char data[0x38];
};

struct Memberd8_Object
{
	char data[0x38];
};

struct Member118_Object
{
	char data[0x38];
};

struct BSCullingGroup
{
	char pad00[0x60];
	Member60_Object kP1SubGroupA;
	Member98_Object kNodeCuller;
	unsigned __int64 pCurN;
	Memberd8_Object kP1GeomCuller;
	unsigned __int64 pCurP1;
	Member118_Object kP2GeomCuller;
	unsigned __int64 pCurP2;
    void Cleanup(bool auiArg1, bool auiArg2);
};

void BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Clear(void*, unsigned char);
void BSTObjectArena_Clear_CullingJob(void*, unsigned char);

void BSCullingGroup::Cleanup(bool abCleanP1, bool abCleanP2)
{
	if ((unsigned char)abCleanP1)
	{
	BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Clear(&kNodeCuller, 1);
	BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Clear(&kP1GeomCuller, 1);
	pCurP1 = 0;
	pCurN = 0;
	BSTObjectArena_Clear_CullingJob(&kP1SubGroupA, 1);
	}
	if ((unsigned char)((unsigned char)abCleanP2))
	{
	BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Clear(&kP2GeomCuller, 1);
	pCurP2 = 0;
	}
}
}   // namespace ns_BSCullingGroup_Cleanup

// @f4 0x141ccd740  bsmain/BSCullingProcess.cpp:1623
namespace ns_BSCullingGroup_Reset {
struct CullingWork {
    unsigned char data[0x3a70];
};
struct CullingBatch {
    unsigned char data[0x40];
    void BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Clear(bool);
    ~CullingBatch() { BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Clear(true); }
};
template<class T, unsigned Capacity>
struct BlockQueue {
    struct Block { T items[Capacity]; Block* next; };
    Block* first;
    Block** appendLink;
    Block* last;
    Block* freeBlocks;
    T* write;
    T* read;
    unsigned count;

    void recycle() {
        Block* next = first->next;
        if (first == last) {
            write = 0;
            read = 0;
            appendLink = &first;
            last = 0;
        } else {
            read = reinterpret_cast<T*>(next);
        }
        first->next = freeBlocks;
        freeBlocks = first;
        first = next;
    }

    void pop() {
        read->~T();
        if (++read >= first->items + Capacity)
            recycle();
        --count;
    }

    void reset() {
        appendLink = &first;
        last = 0;
        write = 0;
        read = 0;
    }

};

struct WorkList {
    BlockQueue<CullingWork, 1> blocks;
    unsigned __int64 total;
};
struct BSCullingGroup {
    unsigned char state[0x60];
    BlockQueue<CullingBatch, 16> batches;
    WorkList lists[3];
    void Reset();
};

void BSCullingGroup::Reset() {
    {
        BlockQueue<CullingWork, 1>& queue = lists[0].blocks;
        while (queue.count)
            queue.pop();
        while (queue.first)
            queue.recycle();
        queue.reset();
    }
    {
        BlockQueue<CullingWork, 1>& queue = lists[1].blocks;
        while (queue.count)
            queue.pop();
        while (queue.first)
            queue.recycle();
        queue.reset();
    }
    {
        BlockQueue<CullingWork, 1>& queue = lists[2].blocks;
        while (queue.count)
            queue.pop();
        while (queue.first)
            queue.recycle();
        queue.reset();
    }
    {
        BlockQueue<CullingBatch, 16>& queue = batches;
        while (queue.count)
            queue.pop();
        while (queue.first)
            queue.recycle();
        queue.reset();
    }
    lists[0].total = 0;
    lists[1].total = 0;
    lists[2].total = 0;
}
}   // namespace ns_BSCullingGroup_Reset

// @f4 0x141ccda60  bsmain/BSCullingProcess.cpp:1634
void CullingJob_InitSDM();

void BSCullingGroup_InitSDM(void)
{
    CullingJob_InitSDM();
    return;
}

// @f4 0x141ccda70  bsmain/BSCullingProcess.cpp:1644
namespace ns_BSCullingGroup_KillSDM {
void CullingJob_KillSDM();

void BSCullingGroup_KillSDM(void)
{
    CullingJob_KillSDM();
    return;
}
}   // namespace ns_BSCullingGroup_KillSDM

// @f4 0x141ccda80  bsmain/BSCullingProcess.cpp:1656
namespace ns_BSCullingGroup_CullerArenaAlloc_Allocate {
extern void* BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;
void CullerArenaScrapHeap_Allocate(void*, int);

void BSCullingGroup_CullerArenaAlloc_Allocate(unsigned int aSize)
{
    CullerArenaScrapHeap_Allocate(BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap, aSize);
}
}   // namespace ns_BSCullingGroup_CullerArenaAlloc_Allocate

// @f4 0x141ccdaa0  bsmain/BSCullingProcess.cpp:1665
namespace ns_BSCullingGroup_CullerArenaAlloc_Deallocate {
extern void* BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;
void CullerArenaScrapHeap_Deallocate(void*, void*);

void BSCullingGroup_CullerArenaAlloc_Deallocate(void* apBlock)
{
    CullerArenaScrapHeap_Deallocate(BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap, apBlock);
}
}   // namespace ns_BSCullingGroup_CullerArenaAlloc_Deallocate

// @f4 0x141ccdcc0  bsmain/BSCullingProcess.cpp:521
namespace ns_BSCullingGroup_AddP1 {
struct __declspec(align(16)) XMFLOAT4A {
  float x, y, z, w;
};
struct CullingPlanes {
  XMFLOAT4A planes[6];
};

class BSCompoundFrustum;
class BSGeometry;
class NiBound;
class NiAVObject;

class BSCuller {
public:
  CullingPlanes kPlanes;
  unsigned char frustumState[0x3060 - sizeof(CullingPlanes)];
  CullState states[512];
  BSCompoundFrustum *pCompoundFrustum;
  uint32_t uiCount;
  bool bAlphaStarted;
  bool bAlphaStopped;
  bool bNoSortAlpha;
  bool bIgnorePrecull;

  BSCuller()
      : pCompoundFrustum(0), uiCount(0), bAlphaStarted(false),
        bAlphaStopped(false), bNoSortAlpha(false), bIgnorePrecull(false) {}
};

extern int BSCuller_Add(BSCuller *self, NiAVObject *apObj, NiBound const &aBound, int aiCombinedStart);
extern void *BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Reserve(void *self);
extern void *BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Reserve(void *self);

struct CullerArenaAlloc {};

template <class T, class Alloc, unsigned N> class BSTObjectArena {
public:
  void *head;
  void *next;
  void *tail;
  void *freePages;
  T *pEnd;
  T *pBegin;
  uint32_t size;
};

class CullingJob {
public:
  struct SubGroupAlloc {};
  struct SubGroup {
    BSTObjectArena<BSCuller, SubGroupAlloc, 1> kCullers;
    BSCuller *pCurrent;
  };
};

class NiCamera;
class BSCullingGroup {
public:
  CullingPlanes pCullingPlanes;
  BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kP1SubGroupA;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kNodeCuller;
  BSCuller *pCurN;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP1GeomCuller;
  BSCuller *pCurP1;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP2GeomCuller;
  BSCuller *pCurP2;
  BSCompoundFrustum *pCompoundFrustum;
  const NiCamera* pCamera;
  bool bUseExistingVis;
  bool bCallFadeNodeOnVisible;
  bool bIgnorePrecull;

  void AddP1(BSGeometry *apGeom, const NiBound &aBound, bool abStartAlpha,
             bool abNoSortAlpha, bool abStopAlpha, CullingJob::SubGroup *apSubGroup);
};

__forceinline BSCuller *AllocateCuller(void *apStorage) {
  return apStorage ? new (apStorage) BSCuller : nullptr;
}

// src: PC_PDB_2019 0x141ccdcc0
void BSCullingGroup::AddP1(BSGeometry *apGeom, const NiBound &aBound, bool abStartAlpha,
                           bool abNoSortAlpha, bool abStopAlpha, CullingJob::SubGroup *apSubGroup) {
  int iStart = -1;
  BSCuller *pCuller = apSubGroup ? apSubGroup->pCurrent : pCurP1;
  do {
    if (pCuller->uiCount >= 512) {
      if (apSubGroup) {
        pCuller = AllocateCuller(BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Reserve(&apSubGroup->kCullers));
        apSubGroup->pCurrent = pCuller;
      } else {
        pCuller = AllocateCuller(BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Reserve(&kP1GeomCuller));
        pCurP1 = pCuller;
      }
      pCuller->bIgnorePrecull = bIgnorePrecull;
      XMFLOAT4A *dst = pCuller->kPlanes.planes;
      for (int i = 0; i < 6; i++)
        _mm_store_ps(&dst[i].x, _mm_load_ps(&pCullingPlanes.planes[i].x));
      pCuller->pCompoundFrustum = pCompoundFrustum;
    }
    if (abStartAlpha) {
      pCuller->bAlphaStarted = true;
      pCuller->bNoSortAlpha = abNoSortAlpha;
    }
    iStart = BSCuller_Add(pCuller, (NiAVObject *)apGeom, aBound, iStart);
    if (abStopAlpha) {
      if (pCuller->bAlphaStarted) {
        pCuller->bAlphaStarted = false;
        pCuller->bNoSortAlpha = false;
      } else {
        pCuller->bAlphaStopped = true;
      }
    }
  } while (iStart >= 0);
}
}   // namespace ns_BSCullingGroup_AddP1

// @f4 0x141ccde90  bsmain/BSCullingProcess.cpp:1674
namespace ns_BSCullingProcess_ctor {
// src: PC_PDB_2019 0x141ccde90 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


extern char BSTScatterTableKernel_deadbeef_NiAVObject_bool[];

class NiCullingProcess
{
public:
    NiCullingProcess(NiVisibleArray*);
    virtual ~NiCullingProcess();
    uint8_t pad08[0x118];
};

struct BSTHashMap_NiAVObject_bool_BSTDefaultScatterTabl_8c41
{
    BSTHashMap_NiAVObject_bool_BSTDefaultScatterTabl_8c41(void* aunk18) : unk0C(0), unk10(0), unk14(0), unk18(aunk18), unk28(0) {}

    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    void* unk18;   // 18
    uint8_t pad20[0x8];
    uint64_t unk28;   // 28
};

struct BSCullingProcess_BSCPCullingType
{
    BSCullingProcess_BSCPCullingType() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct NiPointer_NiAccumulator
{
    NiPointer_NiAccumulator() : unk00(0) {}

    uint64_t unk00;   // 00
};

class BSCullingProcess : public NiCullingProcess
{
public:
    BSCullingProcess(NiVisibleArray*);

    BSTHashMap_NiAVObject_bool_BSTDefaultScatterTabl_8c41 kRoomSharedMap;   // 120 BSTHashMap<NiAVObject *,bool,BSTDefaultScatterTable>
    BSPortalGraphEntry* pPortalGraphEntry;   // 150
    BSCullingProcess_BSCPCullingType kCullMode;   // 158 BSCullingProcess::BSCPCullingType
    uint8_t eTypeStackA[0x28];   // 15C BSCullingProcess::BSCPCullingType[40B]
    unsigned int iCTStackIndex;   // 184
    BSCompoundFrustum* pCompoundFrustum;   // 188
    NiPointer_NiAccumulator spAccumulator;   // 190 NiPointer<NiAccumulator>
    bool bRecurseToGeometry;   // 198
};

BSCullingProcess::BSCullingProcess(NiVisibleArray* apVisibleSet)
    : NiCullingProcess(apVisibleSet), kRoomSharedMap(BSTScatterTableKernel_deadbeef_NiAVObject_bool), pPortalGraphEntry(0), kCullMode(), iCTStackIndex(0), pCompoundFrustum(0), spAccumulator(), bRecurseToGeometry(true)
{
}
}   // namespace ns_BSCullingProcess_ctor

// @f4 0x141ccdf10  bsmain/BSCullingProcess.cpp:1680
namespace ns_BSCullingProcess_dtor {
// A polymorphic object owned by the culling process: the first virtual slot
// destroys it, the second releases the last reference.  src: reasoned name
class BSPortalGraphEntry {
public:
    virtual void DeleteThis(int flag);      // vtable +0x00
    virtual void Release();                 // vtable +0x08
    volatile long m_lRefCount;              // +0x08
};

// BSCullingProcess: the tracked frame is destroyed ahead of the base class.
// src: RTTI (??_7BSCullingProcess@@6B@)
struct BSCullingProcess {
    void* m_pVtable;            // 0x000
    uint8_t pad008[0x120];      // 0x008
    uint8_t m_member128[0x28];  // 0x128
    BSPortalGraphEntry* m_p150;   // 0x150
    uint8_t pad158[0x38];       // 0x158
    BSPortalGraphEntry* m_p190;   // 0x190
};

// Vtable of the class.  src: RTTI
extern "C" char BSCullingProcess_vftable[];

// Culling-process frame destructor and base-class destructor.  src: reasoned name
extern "C" void BSTScatterTableBase_dtor_NiAVObject_bool(void* frame);
extern "C" void NiCullingProcess_dtor(void* self);

// Destroys the culling process: releases the tracked frame, both owned
// objects, then runs the base destructor.  src: RTTI
void BSCullingProcess_dtor(BSCullingProcess* self)
{
    self->m_pVtable = BSCullingProcess_vftable;

    BSPortalGraphEntry* tracked = self->m_p150;
    if (tracked)
        tracked->DeleteThis(1);

    BSPortalGraphEntry* shared = self->m_p190;
    if (shared && _InterlockedDecrement(&shared->m_lRefCount) == 0)
        shared->Release();

    BSTScatterTableBase_dtor_NiAVObject_bool(self->m_member128);
    return NiCullingProcess_dtor(self);
}
}   // namespace ns_BSCullingProcess_dtor

// @f4 0x141ccdf70  bsmain/BSCullingProcess.cpp:1686
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x190.  src: reasoned name
struct Holder {
    char unknown000[0x190];
    RefObject* object;

    void BSCullingProcess_SetAccumulator(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::BSCullingProcess_SetAccumulator(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}

// @f4 0x141ccdfb0  bsmain/BSCullingProcess.cpp:1693
namespace ns_BSCullingProcess_Process {
struct NiBound {
  float center[3];
  union {
    float radius;
    unsigned radiusBits;
  };
};
class BSCullingProcess;
class NiAVObject {
public:
  struct Methods {
    void *baseMethods[57];
    void (*OnVisible)(NiAVObject *, BSCullingProcess *);
  } *methods;
  char objectAndTransforms[168];
  NiBound m_kWorldBound;
  char m_kPreviousWorld[64];
  NiCollisionObject* m_spCollisionObject;
  uint64_t m_uFlags;

  bool flag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
  void accumulated(bool value) {
    if (value)
      m_uFlags |= uint64_t(1) << 42;
    else
      m_uFlags &= ~(uint64_t(1) << 42);
  }
};
class NiCullingProcess {
public:
  struct Methods {
    void *baseMethods[31];
    bool (*TestBaseVisibility)(NiCullingProcess *, const NiBound &);
  };
  virtual void Process(NiAVObject *);
  const Methods *dispatchTable() const {
    return *reinterpret_cast<const Methods *const *>(this);
  }
  bool m_bUseVirtualAppend;
  NiVisibleArray* m_pkVisibleSet;
  const NiCamera* m_pkCamera;
  float m_kFrustum[7];
  NiFrustumPlanes m_kPlanes, kCustomCullPlanes;
  bool m_bCameraRelatedUpdates, bUpdateAccumulateFlag, bIgnorePreprocess,
      bCustomCullPlanes;

protected:
  void DoCulling(NiAVObject *);
};
extern void BSCompoundFrustum_GetActivePlaneState(BSCompoundFrustum *, int *__restrict, unsigned);
extern bool BSCompoundFrustum_Process_NiAVObject(BSCompoundFrustum *, NiAVObject *);
extern void BSCompoundFrustum_SetActivePlaneState(BSCompoundFrustum *, int *, unsigned);
class BSCullingProcess : public NiCullingProcess {
  char kRoomSharedMap[48];
  BSPortalGraphEntry* pPortalGraphEntry;
  unsigned kCullMode, eTypeStackA[10], iCTStackIndex;
  BSCompoundFrustum *pCompoundFrustum;

public:
  virtual void Process(NiAVObject *);
};

// src: PC_PDB_2019 0x141ccdfb0
void BSCullingProcess::Process(NiAVObject *apObject) {
  if (!apObject->m_kWorldBound.radiusBits && !apObject->flag(11))
    return;
  if (kCullMode == 1 || kCullMode == 2) {
    if (kCullMode == 1) {
      apObject->methods->OnVisible(apObject, this);
      if (bUpdateAccumulateFlag)
        apObject->accumulated(true);
    } else if (bUpdateAccumulateFlag)
      apObject->accumulated(false);
  } else if (apObject->flag(26) && !bIgnorePreprocess && kCullMode != 4) {
    if (!apObject->flag(39)) {
      apObject->methods->OnVisible(apObject, this);
      if (bUpdateAccumulateFlag)
        apObject->accumulated(true);
    } else if (bUpdateAccumulateFlag)
      apObject->accumulated(false);
  } else if (pCompoundFrustum && pCompoundFrustum->iFreeOp && kCullMode != 3) {
    if (!apObject->flag(11)) {
      int puisaveActive[256];
      BSCompoundFrustum_GetActivePlaneState(pCompoundFrustum, puisaveActive, 256);
      unsigned active = m_kPlanes.m_uiActivePlanes;
      if ((pCompoundFrustum->bSkipViewFrustum ||
           dispatchTable()->TestBaseVisibility(this,
                                               apObject->m_kWorldBound)) &&
          BSCompoundFrustum_Process_NiAVObject(pCompoundFrustum, apObject)) {
        apObject->methods->OnVisible(apObject, this);
        if (bUpdateAccumulateFlag)
          apObject->accumulated(true);
      } else if (bUpdateAccumulateFlag) {
        apObject->accumulated(false);
      }
      BSCompoundFrustum_SetActivePlaneState(pCompoundFrustum, puisaveActive, 256);
      m_kPlanes.m_uiActivePlanes = active;
    } else {
      apObject->methods->OnVisible(apObject, this);
      if (bUpdateAccumulateFlag)
        apObject->accumulated(true);
    }
  } else if (apObject->flag(11) || !m_kPlanes.m_uiActivePlanes) {
    apObject->methods->OnVisible(apObject, this);
    if (bUpdateAccumulateFlag)
      apObject->accumulated(true);
  } else {
    DoCulling(apObject);
  }
}
}   // namespace ns_BSCullingProcess_Process

// @f4 0x141cce2e0  bsmain/BSCullingProcess.cpp:1850
namespace ns_BSCullingProcess_ProcessNonRecurse {
struct NiAVObject
{
    char pad000[0xb0];
    char key[0x0c];             // 0xb0
    uint32_t m_kWorldBound_m_fRadius;           // 0xbc
    char pad0c0[0x108 - 0xc0];
    uint64_t m_uFlags;             // 0x108

    bool IsForced() const { return (m_uFlags >> 11) & 1; }
    bool IsPriority() const { return (m_uFlags >> 26) & 1; }
    bool IsSuppressed() const { return (m_uFlags >> 39) & 1; }
};

struct BSCompoundFrustum
{
    char pad000[0xc4];
    uint32_t active;            // 0xc4
    char pad0c8[0xcc - 0xc8];
    uint8_t passAll;            // 0xcc
};

bool BSCompoundFrustum_Process_NiAVObject(BSCompoundFrustum* filter, NiAVObject* evt);
void BSCompoundFrustum_GetActivePlaneState(BSCompoundFrustum* filter, uint32_t* state, uint32_t count);
void BSCompoundFrustum_SetActivePlaneState(BSCompoundFrustum* filter, uint32_t* state, uint32_t count);

class BSCullingProcess
{
public:
    virtual void GetRTTI();
    virtual void v01();
    virtual void v02();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void AppendVirtual();
    virtual void AppendNonAccum(NiAVObject* evt);    // 0xe0
    virtual void v29();
    virtual void v30();
    virtual bool Accepts(char* key);                // 0xf8

    void BSCullingProcess_ProcessNonRecurse(NiAVObject* evt);

    char pad008[0x9c - 0x08];
    uint32_t m_kPlanes_m_uiActivePlanes;              // 0x9c
    char pad0a0[0x11e - 0xa0];
    uint8_t bIgnorePreprocess;             // 0x11e
    char pad11f[0x158 - 0x11f];
    uint32_t kCullMode;             // 0x158
    char pad15c[0x188 - 0x15c];
    BSCompoundFrustum* filter;   // 0x188
};

void BSCullingProcess::BSCullingProcess_ProcessNonRecurse(NiAVObject* apObject)
{
    if (apObject->m_kWorldBound_m_fRadius == 0 && !apObject->IsForced())
        return;
    uint32_t current = kCullMode;
    if (current - 1 > 1)
    {
        if (apObject->IsPriority() && !bIgnorePreprocess && current != 4)
        {
            if (!apObject->IsSuppressed())
                AppendNonAccum(apObject);
        }
        else if (filter && filter->active && current != 3)
        {
            if (apObject->IsForced())
            {
                AppendNonAccum(apObject);
                return;
            }
            uint32_t puisaveActive[0x100];
            BSCompoundFrustum_GetActivePlaneState(filter, puisaveActive, 0x100);
            uint32_t savedMode = m_kPlanes_m_uiActivePlanes;
            if ((filter->passAll || Accepts(apObject->key)) && BSCompoundFrustum_Process_NiAVObject(filter, apObject))
                AppendNonAccum(apObject);
            BSCompoundFrustum_SetActivePlaneState(filter, puisaveActive, 0x100);
            m_kPlanes_m_uiActivePlanes = savedMode;
        }
        else if (apObject->IsForced() || m_kPlanes_m_uiActivePlanes == 0 || Accepts(apObject->key))
        {
            AppendNonAccum(apObject);
        }
    }
    else if (current == 1)
    {
        AppendNonAccum(apObject);
    }
}
}   // namespace ns_BSCullingProcess_ProcessNonRecurse

// @f4 0x141cce490  bsmain/BSCullingProcess.cpp:1932
namespace ns_BSCullingProcess_ProcessNonRecurse_NiCamera {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct NiCamera {
    unsigned char pad[0x160];
    unsigned char bounds[0x20];     // 0x160
};

class NiAccumulator {
public:
    virtual void slot0();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void StartAccumulating(NiCamera* node);
};

void NiCullingProcess_SetFrustum(void* self, void* bounds);
void NiFrustumPlanes_operator_assign(void* dest, void* src);

class NiVisibleArray;
class BSCullingProcess {
public:
    virtual void c0();
    virtual void c1();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual void c5();
    virtual void c6();
    virtual void c7();
    virtual void c8();
    virtual void c9();
    virtual void c10();
    virtual void c11();
    virtual void c12();
    virtual void c13();
    virtual void c14();
    virtual void c15();
    virtual void c16();
    virtual void c17();
    virtual void c18();
    virtual void c19();
    virtual void c20();
    virtual void c21();
    virtual void c22();
    virtual void c23();
    virtual void c24();
    virtual void c25();
    void ProcessNonRecurse(const NiCamera* apCamera, NiAVObject* apScene);
    void ProcessNonRecurse(NiAVObject* apScene);

    unsigned char pad08[8];
    NiVisibleArray* current;                  // 0x10
    NiCamera* node;       // 0x18
    unsigned char pad20[0x3c - 0x20];
    unsigned char block3c[0x70];    // 0x3c
    unsigned char blockac[0x11f - 0xac];
    unsigned char flag11f;          // 0x11f
    unsigned char pad120[0x190 - 0x120];
    NiAccumulator* notified;   // 0x190
};

// src: PC_PDB_2019 0x141cce490
void BSCullingProcess::ProcessNonRecurse(const NiCamera* apCamera, NiAVObject* apScene)
{
    if (apCamera && apScene) {
        node = const_cast<NiCamera*>(apCamera);
        NiCullingProcess_SetFrustum(this, const_cast<unsigned char*>(apCamera->bounds));
        if (flag11f)
            NiFrustumPlanes_operator_assign(block3c, blockac);
        NiAccumulator* ref = notified;
        if (ref) {
            _InterlockedIncrement(&ref->refCount);
            ref->StartAccumulating(const_cast<NiCamera*>(apCamera));
        }
        ProcessNonRecurse(apScene);
        if (ref && AtomicDecrement(&ref->refCount) == 0)
            ref->DeleteThis();
    }
}
}   // namespace ns_BSCullingProcess_ProcessNonRecurse_NiCamera

// @f4 0x141cce540  bsmain/BSCullingProcess.cpp:1965
namespace ns_BSCullingProcess_AppendVirtual {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct NiAccumulator {
    virtual void Unknown00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void StartAccumulating();
    virtual void FinishAccumulating();
    virtual void RegisterObjectArray();
    virtual void StartGroupingAlphas();
    virtual void StopGroupingAlphas();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x168
};

// An object with an optional part at +0x190.  src: reasoned name
struct BSCullingProcess {
    char unknown000[0x190];
    NiAccumulator* part;

    void BSCullingProcess_AppendVirtual(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void BSCullingProcess::BSCullingProcess_AppendVirtual(Arg* kVisible)
{
    if (part)
        part->Handle(kVisible);
}
}   // namespace ns_BSCullingProcess_AppendVirtual

// @f4 0x141cce560  bsmain/BSCullingProcess.cpp:1983
namespace ns_BSCullingProcess_AppendNonAccum {
class BSCullingProcess;

void BSCullingProcess_AppendNonAccum(BSCullingProcess*)
{
}
}   // namespace ns_BSCullingProcess_AppendNonAccum

// @f4 0x141cce570  bsmain/BSCullingProcess.cpp:1992
namespace ns_BSCullingProcess_PushCullMode {
uint32_t BSCullingProcess_PushCullMode(BSCullingProcess* self, uint64_t aeType)
{
    const uint32_t value1 = self->iCTStackIndex;
    const uint32_t value2 = self->kCullMode;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint64_t>(self) + (static_cast<uint64_t>(value1) * 4) + 0x15c) = value2;
    self->iCTStackIndex = (self->iCTStackIndex + 1);
    self->kCullMode = static_cast<uint32_t>(aeType);
    return value2;
}
}   // namespace ns_BSCullingProcess_PushCullMode

// @f4 0x141cce5a0  bsmain/BSCullingProcess.cpp:2006
namespace ns_BSCullingProcess_PopCullMode {
struct BSCullingProcess {
    char unk000[0x158];
    unsigned int kCullMode;     // 158
    unsigned int saved[10];   // 15c
    unsigned int iCTStackIndex;       // 184
    void PopCullMode();
};

// src: reasoned; pops one level and restores the saved value of the level below. Name unknown.
void BSCullingProcess::PopCullMode()
{
    --iCTStackIndex;
    kCullMode = saved[iCTStackIndex];
}
}   // namespace ns_BSCullingProcess_PopCullMode

// @f4 0x141cce710  bsmain/BSCullingProcess.cpp:2038
namespace ns_BSCullingProcess_ClearSharedMap {
struct ClearEntry {
    void* key;
    void* value;
    void* next;
};

struct BSCullingProcess {
    uint8_t unk000[0x12c];
    uint32_t kRoomSharedMap_uiSize;
    uint32_t kRoomSharedMap_uiFree;
    uint32_t kRoomSharedMap_uiLastFree;
    uint8_t unk138[0x10];
    ClearEntry* kRoomSharedMap_pTable;
    void ClearSharedMap();
};

void BSTScatterTableKernel_NoOpFunctor_NiAVObject_bool(ClearEntry* entry, void** value);

void BSCullingProcess::ClearSharedMap()
{
    ClearEntry* entry = kRoomSharedMap_pTable;
    uint32_t remaining;
    if (entry != 0) {
        remaining = kRoomSharedMap_uiSize;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_NiAVObject_bool(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
    } else {
        remaining = 0;
        kRoomSharedMap_uiSize = 0;
    }
    kRoomSharedMap_uiFree = kRoomSharedMap_uiSize;
    kRoomSharedMap_uiLastFree = kRoomSharedMap_uiSize;
}
}   // namespace ns_BSCullingProcess_ClearSharedMap

// @f4 0x141cce850  bsmain/BSCullingProcess.cpp:2136
namespace ns_BSCullingProcess_TestBaseVisibility_BSOcclusionPlane {
struct BSCullingProcess;


struct BSCullingProcess
{
	char pad00[0x18];
	unsigned __int64 m_pkCamera;
	char pad20[0x1c];
	NiFrustumPlanes m_kPlanes;
};

void BSOcclusionPlane_WithinFrustumDistFirst(unsigned __int64, void*, unsigned __int64);

void BSCullingProcess_TestBaseVisibility_BSOcclusionPlane(BSCullingProcess* apThis, unsigned __int64 aPlane)
{
	BSOcclusionPlane_WithinFrustumDistFirst(aPlane, &apThis->m_kPlanes, apThis->m_pkCamera + 0xa0);
}
}   // namespace ns_BSCullingProcess_TestBaseVisibility_BSOcclusionPlane

// @f4 0x141cce870  bsmain/BSCullingProcess.cpp:2147
namespace ns_BSCullingProcess_TestBaseVisibility_BSMultiBound {
struct BSMultiBound;
class BSMultiBoundShape;

struct BSMultiBound
{
	char pad00[0x18];
	BSMultiBoundShape* spShape;
};

class BSMultiBoundShape
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual void IsGeometry();
	virtual void IsTriStrips();
	virtual void IsTriShape();
	virtual void IsDynamicTriShape();
	virtual void IsSegmentedTriShape();
	virtual void IsSubIndexTriShape();
	virtual void IsNiGeometry();
	virtual void IsNiTriBasedGeom();
	virtual void IsNiTriShape();
	virtual void IsParticlesGeom();
	virtual void IsParticleSystem();
	virtual void IsLinesGeom();
	virtual void IsLight();
	virtual void IsBhkNiCollisionObject();
	virtual void IsBhkBlendCollisionObject();
	virtual void IsBhkRigidBody();
	virtual void IsBhkLimitedHingeConstraint();
	virtual void IsbhkNPCollisionObject();
	virtual void CreateClone();
	virtual void LoadBinary();
	virtual void LinkObject();
	virtual void RegisterStreamables();
	virtual void SaveBinary();
	virtual void IsEqual();
	virtual void ProcessClone();
	virtual void PostLinkObject();
	virtual void StreamCanSkip();
	virtual void GetStreamableRTTI();
	virtual void GetBlockAllocationSize();
	virtual void GetGroup();
	virtual void SetGroup();
	virtual void IsNiControllerManager();
	virtual void QType();
	virtual void QMultiBoundRadius();
	virtual void V42();
	virtual void V43();
	virtual void WithinFrustum(void*, BSCullingProcess*);
};


void BSCullingProcess_TestBaseVisibility_BSMultiBound(BSCullingProcess* apThis, BSMultiBound& aBound)
{
	aBound.spShape->WithinFrustum(&apThis->m_kPlanes, apThis);
}
}   // namespace ns_BSCullingProcess_TestBaseVisibility_BSMultiBound

// @f4 0x141cce890  bsmain/BSCullingProcess.cpp:2157
namespace ns_BSCullingProcess_TestBaseVisibility_BSMultiBoundShape {
struct BSCullingProcess {
    char unk00[0x3c];
    char part[4];  // 3c
};

class BSMultiBoundShape {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void QType();
    virtual void QMultiBoundRadius();
    virtual void Slot42();
    virtual void Slot43();
    virtual void* WithinFrustum(void* part);
};

// src: reasoned; slot 44 of the target with this object +0x3c part. Name unknown.
void* BSCullingProcess_TestBaseVisibility_BSMultiBoundShape(BSCullingProcess* object, BSMultiBoundShape& aBoundShape)
{
    return aBoundShape.WithinFrustum(object->part);
}
}   // namespace ns_BSCullingProcess_TestBaseVisibility_BSMultiBoundShape

// @f4 0x141cce8b0  bsmain/BSCullingProcess.cpp:659
namespace ns_BSCullingProcess_lambda_b7c0f22d_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSCullingProcess_lambda_b7c0f22d_ctor(PairB220* self, void* _This, void* _ApSubGroup)
{
    self->first = _This;
    self->second = _ApSubGroup;
    return self;
}
}   // namespace ns_BSCullingProcess_lambda_b7c0f22d_ctor

// @f4 0x141cce8d0  bsmain/BSCullingProcess.cpp:631
namespace ns_BSCullingProcess_lambda_b7c0f22d_operator_call {
uint64_t BSCullingGroup_AddP1(uint64_t, uint64_t, uint64_t, uint8_t, uint8_t, uint8_t, uint64_t);

uint8_t BSCullingProcess_lambda_b7c0f22d_operator_call(uint64_t self, uint64_t arData)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arData + 0x18);
    if (!((value1 & 1) != 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arData + 0x18);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arData + 0x10);
        BSCullingGroup_AddP1(value4, value6, arData, (static_cast<uint8_t>((value2 >> 2)) & 1), (static_cast<uint8_t>((value2 >> 4)) & 1), (static_cast<uint8_t>((value2 >> 3)) & 1), value5);
        return 1;
    }
    return 1;
}
}   // namespace ns_BSCullingProcess_lambda_b7c0f22d_operator_call

// @f4 0x141cce930  bsmain/BSCullingProcess.cpp:1100
namespace ns_CullingJob_InitSDM {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

extern void* BSTSingletonSDMBase_pinstanceS_BatchCull;
extern void* BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;
extern void* BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;
extern char BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer_cBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_CullingJob;
extern char cBuffer_8_BSCullingProcess_2;
extern uint32_t cBuffer_152_BSCullingProcess_2;
extern char BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;
extern char cBuffer_8_BSCullingProcess;
extern uint32_t cBuffer_152_BSCullingProcess;

void* CullingJob_BatchCull_ctor(void* arg) throw();
uint32_t ScrapHeap_QMaxMemory() throw();
void ScrapHeap_ctor(void* self, uint32_t a, uint32_t b) throw();

struct Scoped
{
    explicit Scoped(uint32_t c) throw() : saved(etMemContextS) { etMemContextS = c; }
    ~Scoped() throw() { etMemContextS = saved; }
    uint32_t saved;
};

void CullingJob_InitSDM()
{
    Scoped scope(0x18);
    if (!BSTSingletonSDMBase_pinstanceS_BatchCull)
        BSTSingletonSDMBase_pinstanceS_BatchCull = CullingJob_BatchCull_ctor(&BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap)
    {
        BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap = &BSTSingletonSDMOpStaticBuffer_cBuffer_CullingJob;
        ScrapHeap_ctor(&cBuffer_8_BSCullingProcess_2, ScrapHeap_QMaxMemory(), 0x10000);
        cBuffer_152_BSCullingProcess_2 = 0;
        BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap = &BSTSingletonSDMOpStaticBuffer_cBuffer_CullingJob;
    }
    if (!BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap)
    {
        BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap = &BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;
        ScrapHeap_ctor(&cBuffer_8_BSCullingProcess, ScrapHeap_QMaxMemory(), 0x40000);
        cBuffer_152_BSCullingProcess = 0;
        BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap = &BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;
    }
}
}   // namespace ns_CullingJob_InitSDM

// @f4 0x141ccea20  bsmain/BSCullingProcess.cpp:1111
namespace ns_CullingJob_KillSDM {
uint64_t ScrapHeap_dtor(uint64_t);
uint64_t CullingJob_BatchCull_dtor(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_BatchCull;
extern uint64_t BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;
extern uint64_t BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;

void CullingJob_KillSDM()
{
    const uint64_t value41 = BSTSingletonSDMBase_pinstanceS_BatchCull;
    if (!(value41 == 0)) {
        CullingJob_BatchCull_dtor(value41);
        BSTSingletonSDMBase_pinstanceS_BatchCull = 0;
    }
    const uint64_t value321 = BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;
    if (!(value321 == 0)) {
        ScrapHeap_dtor((value321 + 8));
        BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap = 0;
    }
    const uint64_t value641 = BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;
    if (!(value641 == 0)) {
        ScrapHeap_dtor((value641 + 8));
        BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap = 0;
    }
}
}   // namespace ns_CullingJob_KillSDM

// @f4 0x141ccebf0  bsmain/BSCullingProcess.cpp:1310
namespace ns_AccumulatePassesFromArena_BSCullingGroup {
struct RenderObject;
struct Visibility {
  unsigned char result, flagged, start, finish, marked;
};
struct PlaneSet {
  float planes[6][4];
};
struct CullingWork {
  PlaneSet frustum;
  float bounds[2048];
  RenderObject *objects[512];
  Visibility visible[512];
  void *context;
  unsigned count;
  unsigned char mode[3];
  bool skipOverride;
};
struct Bound {
  float center[3], radius;
};
struct SceneParent {
  unsigned char transform[0xb0];
  Bound worldBound;
};
struct RenderObject {
  virtual ~RenderObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  unsigned char niObject[0x20];
  SceneParent *parent;
  unsigned char geometryState[0x128];
  unsigned char kind;
  unsigned char groupState[0x77];
  unsigned instanceCount;
};
struct CullingProcess;
struct CullingMethods {
  void *operations[43];
  void (*setBound)(CullingProcess *, const Bound *, bool);
  void (*resetBound)(CullingProcess *);
  void (*append)(CullingProcess *, RenderObject *);
};
struct CullingProcess {
  CullingMethods *methods;
  void *camera;
  void *test;
};
template <class T, unsigned Capacity> struct BlockQueue {
  struct Block {
    T items[Capacity];
    Block *next;
  };
  struct Iterator {
    T *item;
    Block *block;
    Iterator(const Iterator &source) : item(source.item), block(source.block) {}
    Iterator(T *value, Block *owner) : item(value), block(owner) {}
    Iterator &operator++() {
      ++item;
      if (item >= block->items + Capacity) {
        block = block->next;
        if (block)
          item = block->items;
      }
      return *this;
    }
    T &operator*() const { return *item; }
    bool operator!=(const Iterator &other) const { return item != other.item; }
  };
  Block *first;
  Block **appendLink;
  Block *last;
  Block *freeBlocks;
  T *write;
  T *read;
  unsigned count;

  Iterator end() const {
    T *value = write;
    if (last && value >= last->items + Capacity && last->next)
      value = last->next->items;
    return Iterator(value, nullptr);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(first ? read : nullptr, first);
  }
};

typedef BlockQueue<CullingWork, 1> WorkQueue;
extern bool BSShaderAccumulator_IsGroupingAlphas(CullingProcess *);
extern bool BSPreCulledObjects_QEnabled();
extern int anonymous_namespace_AccumulatePassesFromArena_idothis_BSCullingGroup;
extern char NVFlex_DebrisInstanceGroup_ms_RTTI;
extern bool BSMultiStreamInstanceTriShape_CullGroups(RenderObject *, CullingWork *, void *);
extern bool NVFlex_DebrisInstanceGroup_CullInstances_BSCuller(RenderObject *, CullingWork *);
extern bool BSInstanceGroup_CullInstances(RenderObject *, CullingWork *);

void AccumulatePassesFromArena_BSCullingGroup(WorkQueue *arArena, CullingProcess *apAccumulator) {
  int instanceIndex = -1;
  RenderObject *group = nullptr;
  bool appended = true;
  for (CullingWork &item : *arArena) {
    CullingWork *work = &item;
    for (unsigned i = 0; i < work->count; ++i) {
      RenderObject *object = work->objects[i];

      if (work->visible[i].finish)
        apAccumulator->methods->resetBound(apAccumulator);
      if (work->visible[i].start) {
        if (BSShaderAccumulator_IsGroupingAlphas(apAccumulator))
          apAccumulator->methods->resetBound(apAccumulator);
        if (object->parent)
          apAccumulator->methods->setBound(apAccumulator, &object->parent->worldBound,
                                     false);
      }
      if ((!BSPreCulledObjects_QEnabled() || work->skipOverride) &&
          (group || object->kind == 15)) {
        unsigned scanIndex = 0;
        if (!group) {
          group = object;
          appended = false;
          scanIndex = 1;
        } else if (appended) {
          const unsigned remaining = group->instanceCount - instanceIndex;
          if (i + remaining > work->count) {
            instanceIndex += work->count - i;
            i = work->count;
          } else {
            i = i + remaining - 1;
            appended = false;
            instanceIndex = -1;
            group = nullptr;
          }
        }
        if (group && !appended) {
          unsigned count = group->instanceCount;
          unsigned start = instanceIndex < 0 ? 0 : instanceIndex;
          unsigned remaining = count - start;
          unsigned char visible = 0;
          scanIndex += i;
          unsigned instance = start;
          while (!visible && instance < count && scanIndex < work->count) {
            visible = work->visible[scanIndex].result |
                      work->visible[scanIndex].flagged;
            ++instance;
            ++scanIndex;
          }
          if (visible) {
            appended = true;
            apAccumulator->methods->append(apAccumulator, group);
          }
          if (i + remaining + (instanceIndex < 0) <= work->count) {
            i += group->instanceCount -
                 (instanceIndex + 1 < 0 ? 0 : instanceIndex + 1);
            instanceIndex = -1;
            appended = false;
            group = nullptr;
          } else {
            instanceIndex += work->count - i;
            i = work->count - 1;
          }
        }
      } else if (work->visible[i].result | work->visible[i].flagged) {
        if (anonymous_namespace_AccumulatePassesFromArena_idothis_BSCullingGroup && object->kind == 10) {
          if (!apAccumulator->test || BSMultiStreamInstanceTriShape_CullGroups(object, work, apAccumulator->test)) {
            apAccumulator->methods->append(apAccumulator, object);
          }
        } else if (object->kind == 14) {
          if (object->GetRTTI() == &NVFlex_DebrisInstanceGroup_ms_RTTI) {
            if (NVFlex_DebrisInstanceGroup_CullInstances_BSCuller(object, work)) {
              apAccumulator->methods->append(apAccumulator, object);
            }
          } else if (object->kind == 14) {
            if (BSInstanceGroup_CullInstances(object, work)) {
              apAccumulator->methods->append(apAccumulator, object);
            }
          } else {
            apAccumulator->methods->append(apAccumulator, object);
          }
        } else {
          apAccumulator->methods->append(apAccumulator, object);
        }
      }
    }
  }
}
}   // namespace ns_AccumulatePassesFromArena_BSCullingGroup

// @f4 0x141ccefb0  bsmain/BSCullingProcess.cpp:1310
namespace ns_AccumulatePassesFromArena_CullingJob {
struct RenderObject;
struct Visibility {
  unsigned char result, flagged, start, finish, marked;
};
struct PlaneSet {
  float planes[6][4];
};
struct CullingWork {
  PlaneSet frustum;
  float bounds[2048];
  RenderObject *objects[512];
  Visibility visible[512];
  void *context;
  unsigned count;
  unsigned char mode[3];
  bool skipOverride;
};
struct Bound {
  float center[3], radius;
};
struct SceneParent {
  unsigned char transform[0xb0];
  Bound worldBound;
};
struct RenderObject {
  virtual ~RenderObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  unsigned char niObject[0x20];
  SceneParent *parent;
  unsigned char geometryState[0x128];
  unsigned char kind;
  unsigned char groupState[0x77];
  unsigned instanceCount;
};
struct CullingProcess;
struct CullingMethods {
  void *operations[43];
  void (*setBound)(CullingProcess *, const Bound *, bool);
  void (*resetBound)(CullingProcess *);
  void (*append)(CullingProcess *, RenderObject *);
};
struct CullingProcess {
  CullingMethods *methods;
  void *camera;
  void *test;
};
template <class T, unsigned Capacity> struct BlockQueue {
  struct Block {
    T items[Capacity];
    Block *next;
  };
  struct Iterator {
    T *item;
    Block *block;
    Iterator(const Iterator &source) : item(source.item), block(source.block) {}
    Iterator(T *value, Block *owner) : item(value), block(owner) {}
    Iterator &operator++() {
      ++item;
      if (item >= block->items + Capacity) {
        block = block->next;
        if (block)
          item = block->items;
      }
      return *this;
    }
    T &operator*() const { return *item; }
    bool operator!=(const Iterator &other) const { return item != other.item; }
  };
  Block *first;
  Block **appendLink;
  Block *last;
  Block *freeBlocks;
  T *write;
  T *read;
  unsigned count;

  Iterator end() const {
    T *value = write;
    if (last && value >= last->items + Capacity && last->next)
      value = last->next->items;
    return Iterator(value, nullptr);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(first ? read : nullptr, first);
  }
};

typedef BlockQueue<CullingWork, 1> WorkQueue;
extern bool BSShaderAccumulator_IsGroupingAlphas(CullingProcess *);
extern bool BSPreCulledObjects_QEnabled();
extern int anonymous_namespace_AccumulatePassesFromArena_idothis_CullingJob;
extern char NVFlex_DebrisInstanceGroup_ms_RTTI;
extern bool BSMultiStreamInstanceTriShape_CullGroups(RenderObject *, CullingWork *, void *);
extern bool NVFlex_DebrisInstanceGroup_CullInstances_BSCuller(RenderObject *, CullingWork *);
extern bool BSInstanceGroup_CullInstances(RenderObject *, CullingWork *);

void AccumulatePassesFromArena_CullingJob(WorkQueue *arArena, CullingProcess *apAccumulator) {
  int instanceIndex = -1;
  RenderObject *group = nullptr;
  bool appended = true;
  for (CullingWork &item : *arArena) {
    CullingWork *work = &item;
    for (unsigned i = 0; i < work->count; ++i) {
      RenderObject *object = work->objects[i];

      if (work->visible[i].finish)
        apAccumulator->methods->resetBound(apAccumulator);
      if (work->visible[i].start) {
        if (BSShaderAccumulator_IsGroupingAlphas(apAccumulator))
          apAccumulator->methods->resetBound(apAccumulator);
        if (object->parent)
          apAccumulator->methods->setBound(apAccumulator, &object->parent->worldBound,
                                     false);
      }
      if ((!BSPreCulledObjects_QEnabled() || work->skipOverride) &&
          (group || object->kind == 15)) {
        unsigned scanIndex = 0;
        if (!group) {
          group = object;
          appended = false;
          scanIndex = 1;
        } else if (appended) {
          const unsigned remaining = group->instanceCount - instanceIndex;
          if (i + remaining > work->count) {
            instanceIndex += work->count - i;
            i = work->count;
          } else {
            i = i + remaining - 1;
            appended = false;
            instanceIndex = -1;
            group = nullptr;
          }
        }
        if (group && !appended) {
          unsigned count = group->instanceCount;
          unsigned start = instanceIndex < 0 ? 0 : instanceIndex;
          unsigned remaining = count - start;
          unsigned char visible = 0;
          scanIndex += i;
          unsigned instance = start;
          while (!visible && instance < count && scanIndex < work->count) {
            visible = work->visible[scanIndex].result |
                      work->visible[scanIndex].flagged;
            ++instance;
            ++scanIndex;
          }
          if (visible) {
            appended = true;
            apAccumulator->methods->append(apAccumulator, group);
          }
          if (i + remaining + (instanceIndex < 0) <= work->count) {
            i += group->instanceCount -
                 (instanceIndex + 1 < 0 ? 0 : instanceIndex + 1);
            instanceIndex = -1;
            appended = false;
            group = nullptr;
          } else {
            instanceIndex += work->count - i;
            i = work->count - 1;
          }
        }
      } else if (work->visible[i].result | work->visible[i].flagged) {
        if (anonymous_namespace_AccumulatePassesFromArena_idothis_CullingJob && object->kind == 10) {
          if (!apAccumulator->test || BSMultiStreamInstanceTriShape_CullGroups(object, work, apAccumulator->test)) {
            apAccumulator->methods->append(apAccumulator, object);
          }
        } else if (object->kind == 14) {
          if (object->GetRTTI() == &NVFlex_DebrisInstanceGroup_ms_RTTI) {
            if (NVFlex_DebrisInstanceGroup_CullInstances_BSCuller(object, work)) {
              apAccumulator->methods->append(apAccumulator, object);
            }
          } else if (object->kind == 14) {
            if (BSInstanceGroup_CullInstances(object, work)) {
              apAccumulator->methods->append(apAccumulator, object);
            }
          } else {
            apAccumulator->methods->append(apAccumulator, object);
          }
        } else {
          apAccumulator->methods->append(apAccumulator, object);
        }
      }
    }
  }
}
}   // namespace ns_AccumulatePassesFromArena_CullingJob

// @f4 0x141ccf510  bsshader/BSFadeNode.h:327
namespace ns_BSFadeNode_ForEachGeomArrayItem_lambda_b7c0f22d {
struct Entry
{
    char data[0x10];        // 0x00
    void* value;            // 0x10
    uint32_t flags;         // 0x18
    char pad1c[4];

    bool IsSkipped() const { return (flags & 1) != 0; }
    bool Bit2() const { return (flags >> 2) & 1; }
    bool Bit3() const { return (flags >> 3) & 1; }
    bool Bit4() const { return (flags >> 4) & 1; }
};

struct BSFadeNode
{
    char pad[0x168];
    Entry* kGeomArray_pBuffer;   // 0x168
    char pad170[8];
    uint32_t kGeomArray_iSize;             // 0x178

    Entry* begin() { return kGeomArray_iSize == 0 ? 0 : kGeomArray_pBuffer; }
    Entry* end() { return kGeomArray_iSize == 0 ? 0 : kGeomArray_pBuffer + kGeomArray_iSize; }
};

struct Context
{
    void* first;
    void** second;
};

void BSCullingGroup_AddP1(void* first, void* value, Entry* entry, bool bit2, bool bit4, bool bit3, void* extra);

void BSFadeNode_ForEachGeomArrayItem_lambda_b7c0f22d(BSFadeNode* owner, Context* aFunc)
{
    Entry* it = owner->begin();
    Entry* last = owner->end();
    for (; it != last; ++it)
    {
        if (!it->IsSkipped())
            BSCullingGroup_AddP1(aFunc->first, it->value, it, it->Bit2(), it->Bit4(), it->Bit3(), *aFunc->second);
    }
}
}   // namespace ns_BSFadeNode_ForEachGeomArrayItem_lambda_b7c0f22d

// @f4 0x141ccf5c0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_bool_BSCullingProcess {
// Scatter-table lookup: finds the entry for a key in a bucket chain and copies out its byte value.


struct ScatterTable
{
    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int unk0C;
    ScatterEntry* sentinel;

    ScatterEntry* FindEntry(ScatterEntry* entries, unsigned int hash, const unsigned long long& key) const
    {
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return result;
    }
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_bool_BSCullingProcess(ScatterTable* table, ScatterEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey, unsigned char* aValue)
{
    ScatterEntry* entry = table->FindEntry(apTable, auiHashValue, *aKey);
    bool found = entry != 0;
    if (found)
        *aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_bool_BSCullingProcess

// @f4 0x141ccf630  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_NiAVObject_BSTScatterTableHeapAllocator {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* a, void* b, int c);

// One 0x18-byte entry in the owner's array.
struct Entry {
    uint64_t unk00;
    void* unk08;
    void* handle;   // +0x10
};

// The owning container.
struct Owner {
    uint32_t unk00;
    int count;      // +4
    int lastA;      // +8
    int lastB;      // +0xc
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries; // +0x20
};

typedef void (*EntryCallback)(Entry*, void*);

void BSTScatterTableBase_KillTable_NiAVObject_BSTScatterTableHeapAllocator(Owner* self, EntryCallback aFunctor, bool abFreeMemory)
{
    Entry* e = self->entries;
    if (e)
    {
        int n = self->count;
        while (n--)
        {
            if (e->handle)
            {
                aFunctor(e, &e->unk08);
                e->handle = 0;
            }
            ++e;
        }
        if (abFreeMemory)
        {
            Entry* pending = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pending, 0);
            self->count = 0;
            self->entries = 0;
        }
    }
    else
    {
        self->count = 0;
    }
    int v = self->count;
    self->lastA = v;
    self->lastB = v;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NiAVObject_BSTScatterTableHeapAllocator

// @f4 0x141ccf6f0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_bool_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint8_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_NiAVObject_bool(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uint8_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_NiAVObject_bool_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint8_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NiAVObject_bool(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_bool_NoOpPreviousValueFunctor

// @f4 0x141ccf860  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_NiAVObject_bool(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_NiAVObject_bool_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_NiAVObject_bool_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_NiAVObject_bool_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_NiAVObject_bool(table);
    }
}

// @f4 0x141ccf8f0  bscore/BSTArray.inl:56
namespace ns_BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor68ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, aiReserveSize, 0x68);
    return fields;
}
}   // namespace ns_BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_ctor

// @f4 0x141ccf950  bscore/BSTArray.inl:56
namespace ns_BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor28ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, aiReserveSize, 0x28);
    return fields;
}
}   // namespace ns_BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_ctor

// @f4 0x141ccfbe0  bsmain/BSCullingProcess.cpp:864
namespace ns_CullingJob_BatchCull_ctor {
struct BatchCull;
struct Object2;
struct Object3;
struct Object4;

struct BatchCull
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x17];
    unsigned char m20; // +0x20
    uint8_t pad21[0x17];
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    int m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object4
{
    void* m0; // +0x0
};

struct StackObj50
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BatchCull;
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(int, int, int, int);
void* BSTArrayBase_ctor(void*);
void* BSTArrayBase_InitialReserve(void*, void*, int, int);
void* BSTArrayHeapAllocator_ctor(void*);
void* BSFixedString_ctor_char(void*, const char*);
void* BSFixedString_dtor(void*);
void* BSJobs_JobList_ctor(void*, void*, int, int, int, int, unsigned char, Object4*, unsigned char);

BatchCull* CullingJob_BatchCull_ctor(BatchCull* apArg1)
{
    StackObj50 tmp;
    __int64 tmp2;
    BSTSingletonSDMBase_pinstanceS_BatchCull = apArg1;
    BSTArrayHeapAllocator_ctor(&apArg1->m8);
    Object2* sub = (Object2*)&apArg1->m8;
    BSTArrayBase_ctor(&sub->m10);
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    tmp.m8 = sub;
    BSTArrayBase_InitialReserve(&sub->m10, &tmp, 0x100, 0x68);
    BSTArrayHeapAllocator_ctor(&apArg1->m20);
    Object3* sub2 = (Object3*)&apArg1->m20;
    BSTArrayBase_ctor(&sub2->m10);
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    tmp.m8 = sub2;
    BSTArrayBase_InitialReserve(&sub2->m10, &tmp, 0x100, 0x28);
    void* result7 = CreateEventA(0, 0 + 1, 0, 0);
    Object4* sub3 = (Object4*)&apArg1->m38;
    sub3->m0 = result7;
    void* result8 = BSFixedString_ctor_char(&tmp2, "BatchCull");
    BSJobs_JobList_ctor(&apArg1->m40, result8, 0, 4, 0x4000, 0x800, 0, sub3, 1);
    BSFixedString_dtor(&tmp2);
    apArg1->m48 = 0;
    return apArg1;
}
}   // namespace ns_CullingJob_BatchCull_ctor

// @f4 0x141ccfd40  bsmain/BSCullingProcess.cpp:84
namespace ns_CullerArenaScrapHeap_ctor {
extern "C" void* BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;
extern "C" uint32_t ScrapHeap_QMaxMemory(void);
extern "C" void ScrapHeap_ctor(void* self, uint32_t count, uint32_t size);

struct CullerArenaScrapHeap {
    uint64_t unk00;
    uint8_t unk08[0x90];
    uint32_t Lock;
};

extern "C" CullerArenaScrapHeap* CullerArenaScrapHeap_ctor(CullerArenaScrapHeap* self)
{
    BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap = self;
    uint32_t count = ScrapHeap_QMaxMemory();
    ScrapHeap_ctor(reinterpret_cast<uint8_t*>(self) + 8, count, 0x40000);
    self->Lock = 0;
    return self;
}
}   // namespace ns_CullerArenaScrapHeap_ctor

// @f4 0x141ccfe70  bsmain/BSCullingProcess.cpp:1052
namespace ns_CullingJob_SubGroupScrapHeap_ctor {
extern "C" void* BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;
extern "C" uint32_t ScrapHeap_QMaxMemory(void* self);
extern "C" void ScrapHeap_ctor(void* self, uint32_t count, uint32_t itemSize);

struct SubGroupScrapHeap {
    uint8_t unk00[8];
    uint8_t unk08[0x90];
    uint32_t unk98;
};

extern "C" SubGroupScrapHeap* CullingJob_SubGroupScrapHeap_ctor(SubGroupScrapHeap* self)
{
    BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap = self;
    uint32_t count = ScrapHeap_QMaxMemory(self);
    ScrapHeap_ctor(&self->unk08, count, 0x10000);
    self->unk98 = 0;
    return self;
}
}   // namespace ns_CullingJob_SubGroupScrapHeap_ctor

// @f4 0x141ccfeb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_dtor {


class CullingJob
{
public:
    class BatchCull
    {
    public:
        // An element of the array; its fields are not identified yet.
        struct BatchParam
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            NiPointer<NiRefObject> unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
            uint64_t unk58;
            uint64_t unk60;
        };
    };
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x141ccfeb0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace ns_BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_dtor

// @f4 0x141ccff30  bscore/BSTArray.inl:155
namespace ns_BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_dtor {
struct CullingJob_BatchCull_CullParam;  // CullingJob::BatchCull::CullParam
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>
struct CullingJob_BatchCull_CullParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CullingJob_BatchCull_CullParamArray::BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_dtor

// @f4 0x141ccffe0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_NiAVObject_bool {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_NiAVObject_bool(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_NiAVObject_bool(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_NiAVObject_bool(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_NiAVObject_bool

// @f4 0x141cd0180  bsmain/BSCullingProcess.cpp:873
namespace ns_CullingJob_BatchCull_dtor {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

extern void* BSTSingletonSDMBase_pinstanceS_BatchCull;   // singleton instance

void BSJobs_JobList_dtor(void* worker);
void BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_dtor(void* member);
void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase destructor (BSTArray.h)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator destructor (BSTArray.h)

struct Array
{
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10
};

class Service
{
public:
    ~Service();

    void* vtable00;                    // 0x00
    char member08[0x18];               // 0x08
    Array items;             // 0x20
    void* handle;                      // 0x38
    char worker40[0x8];                // 0x40
};

// Stops the worker, closes the handle, tears down the item array and the member at 0x08, and clears the singleton.
Service::~Service()
{
    BSJobs_JobList_dtor(worker40);
    CloseHandle(handle);
    Array* array = &items;
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
    BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_dtor(member08);
    BSTSingletonSDMBase_pinstanceS_BatchCull = 0;
}
}   // namespace ns_CullingJob_BatchCull_dtor

// @f4 0x141cd0210
namespace ns_CullerArenaScrapHeap_dtor {
extern "C" void ScrapHeap_dtor(void* arg1);

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;
}

extern "C" void CullerArenaScrapHeap_dtor(void* self)
{

    ScrapHeap_dtor((uint8_t*)self + 8);
    BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap = 0;
}
}   // namespace ns_CullerArenaScrapHeap_dtor

// @f4 0x141cd0230  bsmain/BSCullingProcess.cpp:1054
namespace ns_CullingJob_SubGroupScrapHeap_dtor {
extern "C" void ScrapHeap_dtor(void* arg1);

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;
}

extern "C" void CullingJob_SubGroupScrapHeap_dtor(void* self)
{

    ScrapHeap_dtor((uint8_t*)self + 8);
    BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap = 0;
}
}   // namespace ns_CullingJob_SubGroupScrapHeap_dtor

// @f4 0x141cd0250  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiAccumulator_operator_assign_BSCullingProcess(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x141cd0290  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_NiAccumulator_operator_assign_BSCullingProcess_2 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiAccumulator_operator_assign_BSCullingProcess_2(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiAccumulator_operator_assign_BSCullingProcess_2

// @f4 0x141cd0500
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiAVObject_bool {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_NiAVObject_bool(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiAVObject_bool

// @f4 0x141cd0550
namespace ns_BSCullingProcess_scalar_deleting_dtor {
// The culling process's virtual table.
extern const void* const BSCullingProcess_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct CullingSubobject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};


struct NiAccumulator;

// A culling process: holds the scene culler state and releases it when destroyed.
struct BSCullingProcess
{
    const void* const* vtable; // 0x000
    uint64_t unk008;
    uint64_t m_pkVisibleSet;
    uint64_t m_pkCamera;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    CullingSubobject unk128;   // 0x128
    BSPortalGraphEntry* pPortalGraphEntry;    // 0x150
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t pCompoundFrustum;
    NiAccumulator* spAccumulator_m_pObject;  // 0x190
};

struct NiAccumulator
{
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;             // 0x08
};

void BSTScatterTableBase_dtor_NiAVObject_bool(CullingSubobject* subobject);
void NiCullingProcess_dtor(BSCullingProcess* object);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, BSCullingProcess* object, int mode);

void* BSCullingProcess_scalar_deleting_dtor(BSCullingProcess* object, uint32_t flags)
{
    object->vtable = BSCullingProcess_vftable;

    if (object->pPortalGraphEntry)
        delete object->pPortalGraphEntry;

    NiAccumulator* handle = object->spAccumulator_m_pObject;
    if (handle && _InterlockedDecrement(&handle->m_uiRefCount) == 0)
        handle->DeleteThis();

    BSTScatterTableBase_dtor_NiAVObject_bool(&object->unk128);
    NiCullingProcess_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSCullingProcess_scalar_deleting_dtor

// @f4 0x141cd05f0
namespace ns_CullingJob_BatchCull_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void CullingJob_BatchCull_dtor(void*, int);

void* CullingJob_BatchCull_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CullingJob_BatchCull_dtor(apArg1, apArg2);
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
}   // namespace ns_CullingJob_BatchCull_scalar_deleting_dtor

// @f4 0x141cd0650
namespace ns_CullingJob_BatchCull_BatchParam_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct BatchParam
{
	char pad00[0x18];
	NiRefObject* p18;
};


BatchParam* CullingJob_BatchCull_BatchParam_scalar_deleting_dtor(BatchParam* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CullingJob_BatchCull_BatchParam_scalar_deleting_dtor

// @f4 0x141cd06c0
namespace ns_CullerArenaScrapHeap_scalar_deleting_dtor {
// Deleting destructor of a singleton: destroys the member at +0x08, clears the singleton pointer and, when bit 0 of
// the flags is set, frees the object to the game heap; returns the object.

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct ScrapHeap
{
	void ScrapHeap_dtor();
};

struct CullerArenaScrapHeap
{
	CullerArenaScrapHeap* CullerArenaScrapHeap_scalar_deleting_dtor(uint32_t a_flags);

	uint64_t unk00;   // 00
	ScrapHeap unk08;   // 08
};

extern CullerArenaScrapHeap* BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;

CullerArenaScrapHeap* CullerArenaScrapHeap::CullerArenaScrapHeap_scalar_deleting_dtor(uint32_t a_flags)
{
	unk08.ScrapHeap_dtor();
	BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap = 0;
	if (a_flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_CullerArenaScrapHeap_scalar_deleting_dtor

// @f4 0x141cd0730
extern "C" void ScrapHeap_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;

extern "C" void* CullingJob_SubGroupScrapHeap_scalar_deleting_dtor(void* self, uint32_t flags)
{
    ScrapHeap_dtor(static_cast<uint8_t*>(self) + 8);
    BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap = 0;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}

// @f4 0x141cd07b0  bscore/BSTArray.inl:616
namespace ns_BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_Add {
// Two flags that start as set and clear.  src: reasoned (stored as one 16-bit 1)
struct BatchFlags {
    BatchFlags() : enabled(true), flag2(false) {}

    bool enabled;
    bool flag2;
};

// CullingJob::BatchCull::BatchParam  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct BatchParam {
    BatchParam() : object0(0), object1(0), object2(0), object3(0), object4(0), object5(0), object6(0), object7(0), object8(0), object9(0), object10(0), object11(0),
        count(0) {}

    void* object0;  // src: reasoned (cleared)
    void* object1;  // src: reasoned (cleared)
    void* object2;  // src: reasoned (cleared)
    void* object3;  // src: reasoned (cleared)
    void* object4;  // src: reasoned (cleared)
    void* object5;  // src: reasoned (cleared)
    void* object6;  // src: reasoned (cleared)
    void* object7;  // src: reasoned (cleared)
    void* object8;  // src: reasoned (cleared)
    void* object9;  // src: reasoned (cleared)
    void* object10;  // src: reasoned (cleared)
    void* object11;  // src: reasoned (cleared)
    uint32_t count;  // src: reasoned (0)
    BatchFlags flags;  // src: reasoned
};

// BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>
struct BatchParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t BatchParamArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BatchParam));
    if (index != (uint32_t)-1) {
        new (&static_cast<BatchParam*>(data)[index]) BatchParam;
    }
    return index;
}
}   // namespace ns_BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_Add

// @f4 0x141cd0840  bscore/BSTArray.inl:616
namespace ns_BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_Add {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_Add();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_Add()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 40);
}
}   // namespace ns_BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_Add

// @f4 0x141cd0880  bsmain/BSCullingProcess.cpp:883
namespace ns_CullingJob_BatchCull_AddGroupToBatch {
typedef uint64_t code_t(...);

extern "C" uint64_t BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_Add(int64_t *a1);

void CullingJob_BatchCull_AddGroupToBatch(int64_t self, uint64_t apGroup, bool abFirstStageOnly, bool abUseExistingVis,
                   int64_t *apAccumulator, uint64_t apCustomCamera, uint64_t apCustomPlanes)
{
    uint32_t u3;
    uint64_t *pu4;
    int64_t *pl2;

    if (*(uint32_t *)(self + 0x18) < *(uint32_t *)(self + 0x10)) {
        u3 = (uint32_t)BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_Add((int64_t *)(self + 8));
        pu4 = (uint64_t *)((uint64_t)u3 * 0x68 + *(int64_t *)(self + 8));
        *(pu4 + 1) = apCustomCamera;
        *pu4 = apGroup;
        *(pu4 + 2) = apCustomPlanes;
        pl2 = (int64_t *)pu4[3];
        if (pl2 != apAccumulator) {
            if (apAccumulator != (int64_t *)0) {
                _InterlockedIncrement((long *)((uint8_t *)apAccumulator + 8));
            }
            pu4[3] = (uint64_t)apAccumulator;
            if (pl2 != (int64_t *)0) {
                long refCount = _InterlockedDecrement((long *)((uint8_t *)pl2 + 8));
                if (refCount == 0) {
                    (**(code_t **)(*pl2 + 8))();
                }
            }
        }
        *(uint8_t *)((uint8_t *)pu4 + 0x65) = abFirstStageOnly;
        *(uint8_t *)((uint8_t *)pu4 + 0x64) = abUseExistingVis;
    }
}
}   // namespace ns_CullingJob_BatchCull_AddGroupToBatch

// @f4 0x141cd0920  bsmain/BSCullingProcess.cpp:624
namespace ns_BSCullingGroup_AddP1FadeNode {
struct Entry
{
    char pad00[0x10];
    void* target;               // 0x10
    uint32_t flags;             // 0x18
    uint32_t pad1c;

    bool Skip() const { return (flags & 1) != 0; }
    bool Bit2() const { return (flags >> 2) & 1; }
    bool Bit3() const { return (flags >> 3) & 1; }
    bool Bit4() const { return (flags >> 4) & 1; }
};

struct BSFadeNode
{
    char pad00[0x168];
    Entry* kGeomArray_pBuffer;   // 0x168
    uint32_t pad170[2];
    uint32_t kGeomArray_iSize;             // 0x178

    Entry* begin() { return kGeomArray_iSize == 0 ? 0 : kGeomArray_pBuffer; }
    Entry* end() { return kGeomArray_iSize == 0 ? 0 : kGeomArray_pBuffer + kGeomArray_iSize; }
};

void BSFadeNode_AtomicUpdateGeomArray(BSFadeNode* source, bool flag) throw();

struct BSCullingGroup
{
    void BSCullingGroup_AddP1FadeNode(BSFadeNode* source, void* extra);
    void BSCullingGroup_AddP1(void* target, Entry* entry, bool a, bool b, bool c, void* extra);
};

void BSCullingGroup::BSCullingGroup_AddP1FadeNode(BSFadeNode* apFadeNode, void* apSubGroup)
{
    BSFadeNode_AtomicUpdateGeomArray(apFadeNode, true);
    Entry* it = apFadeNode->begin();
    Entry* last = apFadeNode->end();
    for (; it != last; ++it)
    {
        if (!it->Skip())
            BSCullingGroup_AddP1(it->target, it, it->Bit2(), it->Bit4(), it->Bit3(), apSubGroup);
    }
}
}   // namespace ns_BSCullingGroup_AddP1FadeNode

// @f4 0x141cd09e0  bsmain/BSCullingProcess.cpp:1147
namespace ns_BSCullingGroup_AddP1Node {
class BSCullingGroup;
class NiNode;
extern "C" void NiNode_ForEachChild_lambda_e672c220(void* arg2, void* context, void* arg3);

// src: reasoned name
struct Context
{
    void* m_pSelf;  // 0x00
    void* m_pArgs;  // 0x08
};

// src: reasoned name
void BSCullingGroup_AddP1Node(BSCullingGroup* self, NiNode* apNode, void* apSubGroup)
{
    Context context;
    context.m_pSelf = self;
    context.m_pArgs = &apSubGroup;
    NiNode_ForEachChild_lambda_e672c220(apNode, &context, apSubGroup);
}
}   // namespace ns_BSCullingGroup_AddP1Node

// @f4 0x141cd0a10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BatchParam {
struct CullingJob_BatchCull_BatchParam;  // CullingJob::BatchCull::BatchParam

// BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>
struct CullingJob_BatchCull_BatchParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CullingJob_BatchCull_BatchParamArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 104  /* sizeof(CullingJob::BatchCull::BatchParam) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BatchParam

// @f4 0x141cd0a50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CullParam {
struct CullingJob_BatchCull_CullParam;  // CullingJob::BatchCull::CullParam

// BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>
struct CullingJob_BatchCull_CullParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CullingJob_BatchCull_CullParamArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(CullingJob::BatchCull::CullParam) */);
}
}   // namespace ns_BSTArray_AddUninitialized_CullParam

// @f4 0x141cd0a90  bscore/BSTObjectArena.h:160
namespace ns_BSTObjectArena_Allocate_CullingJob {
extern "C" void* BSTObjectArena_Reserve_CullingJob();

struct SubGroup {
    uint64_t unk00;
    SubGroup* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t pad34;
    uint64_t unk38;
};

extern "C" SubGroup* BSTObjectArena_Allocate_CullingJob()
{
    SubGroup* node = static_cast<SubGroup*>(BSTObjectArena_Reserve_CullingJob());
    uint64_t zero = 0;
    if (node != nullptr) {
        node->unk00 = zero;
        node->unk08 = node;
        node->unk10 = zero;
        node->unk18 = zero;
        node->unk20 = zero;
        node->unk28 = zero;
        node->unk30 = static_cast<uint32_t>(zero);
        node->unk38 = zero;
    } else {
        node = nullptr;
    }
    return node;
}
}   // namespace ns_BSTObjectArena_Allocate_CullingJob

// @f4 0x141cd0ad0  bscore/BSTObjectArena.h:160
namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Allocate {
class CullingJob {
public:
    struct SubGroupAlloc;
};

class BSCuller {
    unsigned char frustumState[0x3060];
    CullState states[512];
    BSCompoundFrustum* visibleSet;
    void* cullingGroup;

public:
    BSCuller() : visibleSet(nullptr), cullingGroup(nullptr) {}
};

template <class T, class Allocator, unsigned PageSize> class BSTObjectArena {
    void* Reserve();

public:
    T* Allocate();
};

// src: PC_PDB_2019 0x141cd0ad0
template <> BSCuller* BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Allocate()
{
    void* storage = Reserve();
    return storage ? new (storage) BSCuller : nullptr;
}
}   // namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Allocate

// @f4 0x141cd0b30  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_NiAVObject_bool {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_NiAVObject_bool(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_NiAVObject_bool

// @f4 0x141cd0b80  bsmain/BSCullingProcess.cpp:92
namespace ns_CullerArenaScrapHeap_Allocate {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" void ScrapHeap_Allocate(void* a, uint64_t b, uint32_t c);

class Container {
public:
    uint8_t pad0[0x8];
    uint8_t items;
    uint8_t pad9[0x8f];
    long lock;

    void Process(uint32_t value);
};

void Container::Process(uint32_t aSize)
{
    long* lockPtr = &lock;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(lockPtr, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    ScrapHeap_Allocate(&items, (uint64_t)aSize, 0x10);
    if (lockPtr) {
        _mm_mfence();
        _InterlockedExchange(lockPtr, 0);
    }
}
}   // namespace ns_CullerArenaScrapHeap_Allocate

// @f4 0x141cd0c10  bsmain/BSCullingProcess.cpp:1059
namespace ns_CullingJob_SubGroupScrapHeap_Allocate {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" void ScrapHeap_Allocate(void* a, uint64_t b, uint32_t c);

class Container {
public:
    uint8_t pad0[0x8];
    uint8_t body;
    uint8_t pad9[0x8f];
    long lockWord;

    void Run(uint32_t value);
};

void Container::Run(uint32_t auiSize)
{
    long* lock = &lockWord;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    ScrapHeap_Allocate(&body, (uint64_t)auiSize, 0x10);
    if (lock) {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
}
}   // namespace ns_CullingJob_SubGroupScrapHeap_Allocate

// @f4 0x141cd0ca0  bsmain/BSCullingProcess.cpp:849
namespace ns_CullingJob_BatchCull_BatchAccum {
extern "C" void BSCullingGroup_AccumulatePasses(void* a, void* b);


struct Obj {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted* unk18;
};

extern "C" void CullingJob_BatchCull_BatchAccum(Obj* apData)
{
    BSCullingGroup_AccumulatePasses(apData->unk00, apData->unk18);
    RefCounted* p = apData->unk18;
    if (p != nullptr) {
        apData->unk18 = nullptr;
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(RefCounted*)>(vt[1])(p);
        }
    }
}
}   // namespace ns_CullingJob_BatchCull_BatchAccum

// @f4 0x141cd0ce0  bsmain/BSCullingProcess.cpp:774
#pragma push_macro("NDEBUG")
namespace ns_CullingJob_BatchCull_BatchCullP1Arena {
#ifndef NDEBUG
#define NDEBUG
#endif

class NiPlane
{
public:
    NiPlane();
    NiPoint3 m_kNormal;
    float m_fConstant;
};


class NiFrustumPlanes
{
public:
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBasePlaneStates(0x3f) {}
    void Set(const NiFrustum& akFrustum, const NiTransform& akTransform);
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlaneStates;
    unsigned int m_Pad[2];
};


namespace BSPreCulledObjects
{
    bool QEnabled();
}

struct BSCompoundFrustum;

class CullingJob
{
public:
    class BatchCull
    {
    public:
        static void BatchCullP1Arena(void* apData);
    };
};

class BSCuller
{
    friend class CullingJob::BatchCull;

private:
    void ProcessCompoundFrustum(bool abFlag);
    void ProcessVectorFrustum(bool abFlag);

public:
    DirectX::XMFLOAT4A kPlanes[6];
    uint8_t unknown060[0x3A00];
    BSCompoundFrustum* pCompoundFrustum;
    unsigned int uiSize;
    uint8_t unknown3A6C[3];
    bool bIgnorePrecull;
};

struct BSCompoundFrustum
{
    uint8_t unknown000[0xC4];
    unsigned int uiNumOps;
};

struct SubGroupAlloc {};

template <class T, class Alloc, unsigned N>
struct BSTObjectArena : Alloc
{
    struct Page
    {
        T items[N];
        Page* next;
    };

    struct Iterator
    {
        Iterator(T* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}
        Iterator(const Iterator& aRhs) : pPos(aRhs.pPos), pPage(aRhs.pPage) {}
        Iterator& operator=(const Iterator& aRhs)
        {
            pPos = aRhs.pPos;
            pPage = aRhs.pPage;
            return *this;
        }

        T* pPos;
        Page* pPage;

        bool operator==(const Iterator& aRhs) const { return pPos == aRhs.pPos; }
        bool operator!=(const Iterator& aRhs) const { return pPos != aRhs.pPos; }

        Iterator& operator++()
        {
            ++pPos;
            if (pPos >= pPage->items + N) {
                pPage = pPage->next;
                if (pPage)
                    pPos = pPage->items;
            }
            return *this;
        }
    };

    Iterator End() const
    {
        T* pos = reinterpret_cast<T*>(pCurrAddPos);
        if (pCurr && pos >= pCurr->items + N && pCurr->next)
            pos = pCurr->next->items;
        return Iterator(pos, 0);
    }

    Iterator Begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? End() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<BSCuller, SubGroupAlloc, 1> SubGroupArena;

// Partial layout: one sub group's cullers.
struct SubGroup
{
    SubGroupArena kCullers;
    uint8_t unknown038[8];
};

typedef BSTObjectArena<SubGroup, SubGroupAlloc, 16> GroupArena;

// Partial layout.
struct ArenaOwner
{
    uint8_t unknown000[0x60];
    GroupArena kArena;
};

// Partial layout: the job data shared by the arena cull jobs.
struct ArenaCullData
{
    ArenaOwner* pOwner;
    const NiCamera* pCamera;
    const NiPlane* pPlanes;
    void* unknown018;
    GroupArena::Iterator kGroupIter;
    GroupArena::Iterator kGroupEnd;
    SubGroupArena::Iterator kCullerIter;
    SubGroupArena::Iterator kCullerEnd;
    long lLock;
};

// src: PC_PDB_2019 0x141cd0ce0
void CullingJob::BatchCull::BatchCullP1Arena(void* apData)
{
    ArenaCullData* pData = static_cast<ArenaCullData*>(apData);
    DirectX::XMFLOAT4A f4planes[6];
    bool bPlanes = false;

    if (pData->pCamera) {
        NiFrustumPlanes kcamplanes;
        kcamplanes.Set(pData->pCamera->m_kViewFrustum, pData->pCamera->m_kWorld);
        bPlanes = true;
        for (int i = 0; i < 6; ++i)
            f4planes[i] = reinterpret_cast<const DirectX::XMFLOAT4A&>(kcamplanes.m_akCullingPlanes[i]);
    }

    if (pData->pPlanes) {
        for (int i = 0; i < 6; ++i)
            _mm_store_ps(&f4planes[i].x, _mm_loadu_ps(&pData->pPlanes[i].m_kNormal.x));
        bPlanes = true;
    }

    for (;;) {
        if (_InterlockedIncrement(&pData->lLock) == 1) {

        if (!pData->kGroupIter.pPos) {
            pData->kGroupIter = pData->pOwner->kArena.Begin();
            pData->kGroupEnd = pData->pOwner->kArena.End();
            pData->kCullerIter = pData->kGroupIter.pPos->kCullers.Begin();
            pData->kCullerEnd = pData->kGroupIter.pPos->kCullers.End();
        } else if (pData->kCullerIter == pData->kCullerEnd && pData->kGroupIter != pData->kGroupEnd) {
            if (++pData->kGroupIter != pData->kGroupEnd) {
                pData->kCullerIter = pData->kGroupIter.pPos->kCullers.Begin();
                pData->kCullerEnd = pData->kGroupIter.pPos->kCullers.End();
            }
        }

        BSCuller* pCuller = pData->kCullerIter.pPos;
        if (pCuller == pData->kCullerEnd.pPos) {
            _InterlockedDecrement(&pData->lLock);
            return;
        }
        ++pData->kCullerIter;
        _InterlockedDecrement(&pData->lLock);

        if (bPlanes) {
            for (int i = 0; i < 6; ++i)
                _mm_store_ps(&pCuller->kPlanes[i].x, _mm_load_ps(&f4planes[i].x));
        }

        if (pCuller->uiSize > 0 && (!BSPreCulledObjects::QEnabled() || pCuller->bIgnorePrecull)) {
            if (pCuller->pCompoundFrustum && pCuller->pCompoundFrustum->uiNumOps != 0)
                pCuller->ProcessCompoundFrustum(false);
            else
                pCuller->ProcessVectorFrustum(false);
        }
        } else {
            _InterlockedDecrement(&pData->lLock);
        }
    }
}
}   // namespace ns_CullingJob_BatchCull_BatchCullP1Arena
#pragma pop_macro("NDEBUG")

// @f4 0x141cd10c0  bsmain/BSCullingProcess.cpp:721
namespace ns_CullingJob_BatchCull_BatchProcessCuller {
// src: PC_PDB_2019 0x141cd10c0
//
// CullingJob::BatchCull::BatchProcessCuller
//
// Rebuilds the batch's camera frustum planes from the job context, copies them
// into the culler's plane array, optionally overwrites them from the batch's
// own frustum, then runs the culler over the batch.

class NiPlane {
public:
    NiPlane();
    float a, b, c, d;
};

class NiFrustum {
public:
    NiPlane planes[6];
};

class NiTransform {
public:
    uint8_t pad[0x70];
};

class NiFrustumPlanes {
public:
    void Set(const NiFrustum& frustum, const NiTransform& transform);
    NiPlane planes[6];       // 0x00
    uint32_t active;         // 0x60
    uint32_t active2;        // 0x64
};


extern "C" bool BSPreCulledObjects_QEnabled();                        // BSPreCulledObjects::QEnabled
extern "C" void BSCuller_ProcessVectorFrustum(void* culler, bool full);  // BSCuller::ProcessVectorFrustum
extern "C" void BSCuller_ProcessCompoundFrustum(void* culler, bool full);  // BSCuller::ProcessCompoundFrustum

class BSCuller {
public:
    NiPlane planes[6];                    // 0x00
    uint8_t pad60[0x3a00];
    BSCompoundFrustum* preCulledObjects; // 0x3a60
    uint32_t count;                       // 0x3a68
    uint8_t pad3a6c[3];
    uint8_t flag;                         // 0x3a6f
};

class CullingJob {
public:
    class BatchCull {
    public:
        static void BatchProcessCuller(void* apData);
    };
};

// The job context the batch reads its camera transform and frustum from.
struct CullerContext {
    uint8_t pad000[0x70];
    NiTransform transform;   // 0x70
    uint8_t pad0e0[0x160 - 0x70 - 0x70];
    NiFrustum frustum;       // 0x160
};

// The per-batch argument block handed to the job function.
struct BatchArg {
    uint8_t pad00[0x8];
    BSCuller* culler;        // 0x08
    uint8_t pad10[0x8];
    CullerContext* context;  // 0x18
    NiFrustum* frustums;     // 0x20
};

void CullingJob::BatchCull::BatchProcessCuller(void* apData)
{
    BatchArg* self = (BatchArg*)apData;
    const size_t count = 6;

    if (self->context)
    {
        NiFrustumPlanes kcamplanes;
        kcamplanes.active = 0x3f;
        kcamplanes.active2 = 0x3f;
        kcamplanes.Set(self->context->frustum, self->context->transform);

        __m128* dst = (__m128*)self->culler->planes;
        const __m128* src = (const __m128*)kcamplanes.planes;
        ptrdiff_t delta = (ptrdiff_t)dst - (ptrdiff_t)src;
        size_t n = count;
        do
        {
            *(__m128*)((char*)src + delta) = _mm_loadu_ps((const float*)src);
            ++src;
        } while (--n);
    }

    if (self->frustums)
    {
        __m128* dst = (__m128*)self->culler->planes;
        const __m128* src = (const __m128*)self->frustums->planes;
        ptrdiff_t delta = (ptrdiff_t)dst - (ptrdiff_t)src;
        size_t n = count;
        do
        {
            *(__m128*)((char*)src + delta) = _mm_loadu_ps((const float*)src);
            ++src;
        } while (--n);
    }

    BSCuller* culler = self->culler;
    if (culler->count > 0)
    {
        if (BSPreCulledObjects_QEnabled() && culler->flag == 0)
            return;

        if (culler->preCulledObjects && culler->preCulledObjects->iFreeOp)
            return BSCuller_ProcessCompoundFrustum(culler, false);

        BSCuller_ProcessVectorFrustum(culler, false);
    }
}
}   // namespace ns_CullingJob_BatchCull_BatchProcessCuller

// @f4 0x141cd11f0  bsmain/BSCullingProcess.cpp:739
namespace ns_CullingJob_BatchCull_BatchProcessNodeCuller {
class NiPlane {
public:
  NiPlane();
  float normal[3], constant;
};
class NiFrustumPlanes {
public:
  NiPlane m_akCullingPlanes[6];
  unsigned m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2];
  NiFrustumPlanes() : m_uiActivePlanes(63), m_uiBasePlaneStates(63) {}
  void Set(const NiFrustum &, const NiTransform &);
};
class NiCamera {
public:
  char localAndParent[0x70];
  NiTransform worldTransform;
  char cameraData[0xb0];
  NiFrustum frustum;
};
class BSCompoundFrustum {
public:
  char frustumData[0xc4];
  unsigned planeCount;
};
struct GeometryFlags {
  unsigned char flags[4], state;
  GeometryFlags() {
    flags[0] = 0;
    flags[1] = 0;
    flags[2] = 0;
    flags[3] = 0;
    state = 0;
  }
};
struct __declspec(align(16)) XMFLOAT4A {
  float a[4];
};
class BSCuller {
public:
  XMFLOAT4A kPlanes[6];
  __m128 fpSphereBounds[512];
  void *pObject[512];
  GeometryFlags pFlags[512];
  BSCompoundFrustum *pCompoundFrustum;
  unsigned uiSize;
  bool bBeginGroupingAlphas, bEndGroupingAlphas, bNoSortGroupedAlphas,
      bIgnorePrecull;
  BSCuller()
      : pCompoundFrustum(0), uiSize(0), bBeginGroupingAlphas(false),
        bEndGroupingAlphas(false), bNoSortGroupedAlphas(false),
        bIgnorePrecull(false) {}
  void SetPlanes(const NiPlane *planes) {
    for (int i = 0; i < 6; ++i)
      _mm_store_ps(kPlanes[i].a, _mm_loadu_ps(planes[i].normal));
  }
  void BSCuller_ProcessCompoundFrustum(bool);
  void BSCuller_ProcessVectorFrustum(bool);
};
namespace BSPreCulledObjects {
bool QEnabled();
}
namespace CullingJob {
class BatchCull;
struct SubGroupAlloc {};
struct SubGroup;
} // namespace CullingJob
template <class T, class Alloc, unsigned N> class BSTObjectArena {
public:
  struct Page {
    T items[N];
    Page *next;
  };
  Page *head, **next, *tail, *freePages;
  T *pEnd, *pBegin;
  unsigned size;
  void PopPage() {
    Page *n = head->next;
    if (head == tail) {
      pEnd = 0;
      pBegin = 0;
      next = &head;
      tail = 0;
    } else
      pBegin = n->items;
    head->next = freePages;
    freePages = head;
    head = n;
  }
  void *Reserve();
};
namespace CullingJob {
struct SubGroup {
  BSTObjectArena<BSCuller, SubGroupAlloc, 1> kCullers;
  BSCuller *pCurrent;
};
} // namespace CullingJob
class BSCullingGroup {
public:
  XMFLOAT4A pCullingPlanes[6];
  char cullingArenas[0xf8];
  BSCompoundFrustum *pCompoundFrustum;

protected:
  friend class CullingJob::BatchCull;
  void ProcessNodeCuller(BSCuller &, CullingJob::SubGroup *);
};
namespace CullingJob {
class BatchCull {
  struct BatchParam {
    SubGroup *pSubGroup;
    BSCuller *pCuller;
    BSCullingGroup *pGroup;
    NiCamera *pCamera;
    const NiPlane *pPlanes;
  };
  static void BatchProcessNodeCuller(void *);
};

// src: PC_PDB_2019 0x141cd11f0
void BatchCull::BatchProcessNodeCuller(void *apData) {
  BatchParam *batch = static_cast<BatchParam *>(apData);
  if (batch->pCamera) {
    NiFrustumPlanes kcamplanes;
    kcamplanes.Set(batch->pCamera->frustum, batch->pCamera->worldTransform);
    batch->pCuller->SetPlanes(kcamplanes.m_akCullingPlanes);
    for (int i = 0; i < 6; ++i)
      _mm_store_ps(batch->pGroup->pCullingPlanes[i].a,
                   _mm_load_ps(batch->pCuller->kPlanes[i].a));
  }
  if (batch->pPlanes) {
    batch->pCuller->SetPlanes(batch->pPlanes);
    for (int i = 0; i < 6; ++i)
      _mm_store_ps(batch->pGroup->pCullingPlanes[i].a,
                   _mm_load_ps(batch->pCuller->kPlanes[i].a));
  }
  BSCuller *c = batch->pCuller;
  if (c->uiSize > 0 && (!BSPreCulledObjects::QEnabled() || c->bIgnorePrecull)) {
    if (c->pCompoundFrustum && c->pCompoundFrustum->planeCount)
      c->BSCuller_ProcessCompoundFrustum(false);
    else
      c->BSCuller_ProcessVectorFrustum(false);
  }
  BSTObjectArena<BSCuller, SubGroupAlloc, 1> &arena =
      batch->pSubGroup->kCullers;
  for (; arena.size; --arena.size) {

    if (++arena.pBegin >= arena.head->items + 1)
      arena.PopPage();
  }
  while (arena.head)
    arena.PopPage();
  arena.next = &arena.head;
  arena.tail = 0;
  arena.pEnd = 0;
  arena.pBegin = 0;

  batch->pSubGroup->pCurrent =
      new (batch->pSubGroup->kCullers.Reserve()) BSCuller;
  BSCullingGroup *group = batch->pGroup;
  BSCuller *cur = batch->pSubGroup->pCurrent;
  for (int i = 0; i < 6; ++i)
    _mm_store_ps(cur->kPlanes[i].a, _mm_load_ps(group->pCullingPlanes[i].a));
  batch->pSubGroup->pCurrent->pCompoundFrustum =
      batch->pGroup->pCompoundFrustum;
  batch->pGroup->ProcessNodeCuller(*batch->pCuller, batch->pSubGroup);
}
} // namespace CullingJob
}   // namespace ns_CullingJob_BatchCull_BatchProcessNodeCuller

// @f4 0x141cd14e0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_CullingJob {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_Begin_CullingJob() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_Begin_CullingJob() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_Begin_CullingJob

// @f4 0x141cd1550  bscore/BSTObjectArena.h:554
// A position in a block chain: the current pointer and the block it is in.
struct ChainPosition
{
    ChainPosition(char* current, void* block) : current(current), block(block) {}

    char* current;
    void* block;
};

// Owner of the chain: link to the next chain at 0x3a70.
struct ChainOwner
{
    uint8_t unk0000[0x3a70];
    char* next;  // 0x3a70
};

// Reader over a block chain.
struct ChainReader
{
    void* block;
    void* unk08;
    ChainOwner* owner;  // 0x10
    void* unk18;
    char* start;        // 0x20
    char* end;          // 0x28

    // The start pointer, moved on to the next chain when it has run past this one.
    char* ResolvedStart() const
    {
        char* current = start;
        if (owner && current >= reinterpret_cast<char*>(&owner->next) && owner->next)
            current = owner->next;
        return current;
    }

    ChainPosition BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Begin() const;
};

// Returns the reader's current position.
ChainPosition ChainReader::BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Begin() const
{
    return end == start ? ChainPosition(ResolvedStart(), 0) : ChainPosition(block ? end : 0, block);
}

// @f4 0x141cd15c0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Begin {
struct Entry;
struct EntryBlock;

struct EntryCursor
{
    Entry* entry;
    EntryBlock* block;
    EntryCursor(Entry* position, EntryBlock* owner) : entry(position), block(owner) {}
};

struct EntryRange
{
    EntryBlock* block;
    EntryBlock* lastBlock;
    const unsigned char* storage;
    const unsigned char* storageEnd;
    Entry* first;
    Entry* last;

    Entry* EmptyPosition() const
    {
        Entry* position = first;
        if (storage)
        {
            Entry* const* next = reinterpret_cast<Entry* const*>(storage + 0x3a70);
            if (reinterpret_cast<uintptr_t>(position) >= reinterpret_cast<uintptr_t>(next))
            {
                Entry* successor = *next;
                if (successor)
                    position = successor;
            }
        }
        return position;
    }

    EntryCursor BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Begin() const;
};

EntryCursor EntryRange::BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Begin() const
{
    return last == first
        ? EntryCursor(EmptyPosition(), 0)
        : EntryCursor(block ? last : 0, block);
}
}   // namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Begin

// @f4 0x141cd1640  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_Clear {


class CullingJob
{
public:
    class BatchCull
    {
    public:
        // An element of the array; its fields are not identified yet.
        struct BatchParam
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            NiPointer<NiRefObject> unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
            uint64_t unk58;
            uint64_t unk60;
        };
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x141cd1640
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool abFreeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (abFreeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>::Clear(bool);
}   // namespace ns_BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_Clear

// @f4 0x141cd16c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_Clear {
struct CullingJob_BatchCull_CullParam;  // CullingJob::BatchCull::CullParam

// BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>
struct CullingJob_BatchCull_CullParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CullingJob_BatchCull_CullParamArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_Clear

// @f4 0x141cd1710  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Clear {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);


struct SpinWait
{
    unsigned int count;
    SpinWait() : count(0) {}
    void Wait()
    {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock
{
    volatile long lLock;

    void Lock()
    {
        SpinWait spin;
        while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
            spin.Wait();
        _mm_mfence();
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

template <class T>
struct BSAutoLock
{
    T* pLock;
    BSAutoLock(T& arLock) : pLock(&arLock) { pLock->Lock(); }
    void Release()
    {
        if (pLock)
            pLock->Unlock();
    }
};


namespace CullingJob
{
    class SubGroupScrapHeap
    {
    public:
        virtual ~SubGroupScrapHeap();

        ScrapHeap kHeap;               // 08
        BSNonReentrantSpinLock kLock;  // 98 (shared between culling threads)

        void Deallocate(void* apMem)
        {
            BSAutoLock<BSNonReentrantSpinLock> lock(kLock);
            kHeap.Deallocate(apMem);
            lock.Release();
        }
    };

    // Allocator policy of the culling arenas: pages come from the SubGroupScrapHeap singleton.
    struct SubGroupAlloc
    {
    };
}

extern CullingJob::SubGroupScrapHeap* BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T items[N];
        Page* pNext;
    };

    Page* pHead;          // 00
    Page** ppTail;        // 08
    Page* pCurr;          // 10
    Page* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30

    void FreeHeadPage(bool abFreeMemory)
    {
        Page* pNext = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = reinterpret_cast<char*>(pNext);
        }
        if (abFreeMemory) {
            BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap->Deallocate(pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = pNext;
    }

    void PopFront(bool abFreeMemory)
    {
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= reinterpret_cast<char*>(pHead->items + N))
            FreeHeadPage(abFreeMemory);
        --Size;
    }

    void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x141cd1710
template <>
void BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Clear(bool abFreeMemory)
{
    while (Size)
        PopFront(abFreeMemory);
    while (pHead)
        FreeHeadPage(abFreeMemory);
    ppTail = &pHead;
    pCurr = 0;
    pCurrAddPos = 0;
    pCurrHeadPos = 0;
    if (abFreeMemory) {
        while (pAvail) {
            Page* pNext = pAvail->pNext;
            BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap->Deallocate(pAvail);
            pAvail = pNext;
        }
    }
}
}   // namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Clear

// @f4 0x141cd1920  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_ClearFront {
extern "C" void BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_RemoveHeadPage(void* self);

// A 0x3a70-byte block header; the fields below are the ones this unit touches.
struct Block {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

void BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_ClearFront(Block* self) {
    uint64_t base = self->unk00;
    self->unk28 += 0x3a70;
    uint64_t limit = base + 0x3a70;
    if (self->unk28 >= limit) {
        BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_RemoveHeadPage(self);
    }
    --self->unk30;
}
}   // namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_ClearFront

// @f4 0x141cd1a20  bscore/bstsingleton.h:217
namespace ns_BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_Create {
extern void* BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;
extern unsigned char BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_BSCullingProcess[];
extern uint32_t cBuffer_152_BSCullingProcess;

uint32_t ScrapHeap_QMaxMemory();
void ScrapHeap_ctor(void*, uint32_t, uint32_t);

void* BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_Create()
{
    BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap = BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;
    ScrapHeap_ctor(cBuffer_8_BSCullingProcess, ScrapHeap_QMaxMemory(), 0x40000);
    cBuffer_152_BSCullingProcess = 0;
    return BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_Create

// @f4 0x141cd1a60  bscore/bstsingleton.h:217
namespace ns_BSTSingletonSDMOpStaticBuffer_CullingJob_SubGroupScrapHeap_Create {
extern void* BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_CullingJob[];
extern unsigned char cBuffer_8_BSCullingProcess_2[];
extern uint32_t cBuffer_152_BSCullingProcess_2;

uint32_t ScrapHeap_QMaxMemory();
void ScrapHeap_ctor(void*, uint32_t, uint32_t);

void* BSTSingletonSDMOpStaticBuffer_CullingJob_SubGroupScrapHeap_Create()
{
    BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap = BSTSingletonSDMOpStaticBuffer_cBuffer_CullingJob;
    ScrapHeap_ctor(cBuffer_8_BSCullingProcess_2, ScrapHeap_QMaxMemory(), 0x10000);
    cBuffer_152_BSCullingProcess_2 = 0;
    return BSTSingletonSDMOpStaticBuffer_cBuffer_CullingJob;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CullingJob_SubGroupScrapHeap_Create

// @f4 0x141cd1aa0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiAVObject_bool {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_NiAVObject_bool(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiAVObject_bool

// @f4 0x141cd1ae0  bsmain/BSCullingProcess.cpp:102
namespace ns_CullerArenaScrapHeap_Deallocate {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" void ScrapHeap_Deallocate(void* a, void* b);

class Processor {
public:
    uint8_t pad0[0x8];
    uint8_t state;
    uint8_t pad9[0x8f];
    long lockWord;

    void Execute(void* value);
};

void Processor::Execute(void* apBlock)
{
    long* lock = &lockWord;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    ScrapHeap_Deallocate(&state, apBlock);
    if (lock) {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
}
}   // namespace ns_CullerArenaScrapHeap_Deallocate

// @f4 0x141cd1b70  bsmain/BSCullingProcess.cpp:1066
namespace ns_CullingJob_SubGroupScrapHeap_Deallocate {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" void ScrapHeap_Deallocate(void* a, void* b);

class SubGroupScrapHeap {
public:
    uint8_t pad0[0x8];
    uint8_t state;
    uint8_t pad9[0x8f];
    long Lock;

    void CullingJob_SubGroupScrapHeap_Deallocate(void* value);
};

void SubGroupScrapHeap::CullingJob_SubGroupScrapHeap_Deallocate(void* apBlock)
{
    long* lock = &Lock;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    ScrapHeap_Deallocate(&state, apBlock);
    if (lock) {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
}
}   // namespace ns_CullingJob_SubGroupScrapHeap_Deallocate

// @f4 0x141cd1c10  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_Destroy {
extern "C" void ScrapHeap_dtor(void* arg1);

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;
}

extern "C" void BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_Destroy(void* apPtr)
{

    ScrapHeap_dtor((uint8_t*)apPtr + 8);
    BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_Destroy

// @f4 0x141cd1c30  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_CullingJob_SubGroupScrapHeap_Destroy {
extern "C" void ScrapHeap_dtor(void* arg1);

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;
}

extern "C" void BSTSingletonSDMOpStaticBuffer_CullingJob_SubGroupScrapHeap_Destroy(void* apPtr)
{

    ScrapHeap_dtor((uint8_t*)apPtr + 8);
    BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CullingJob_SubGroupScrapHeap_Destroy

// @f4 0x141cd1c60  bscore/BSTArray.inl:1452


// A 104-byte element that holds one counted object.
struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    NiPointer<NiRefObject> object;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
};

// The storage of an array of the elements.
struct ItemArray {
    void BSTArray_DestructItems_CullingJob(uint32_t index, uint32_t count);

    Item* data;
};

// Ends count elements starting at an index, dropping the objects they hold.
void ItemArray::BSTArray_DestructItems_CullingJob(uint32_t index, uint32_t count)
{
    Item* item = &data[index];
    for (uint32_t i = 0; i < count; ++i) {
        item->~Item();
        ++item;
    }
}

// @f4 0x141cd2540  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_bool_BSCullingProcess_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_bool_BSCullingProcess_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_bool_BSCullingProcess_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_bool_BSCullingProcess_2

// @f4 0x141cd25a0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_NiAVObject_bool {
struct Node {
    uint64_t key;
    uint8_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;
    uint64_t unk18;
    Node* buckets;

    bool BSTScatterTableBase_GetAtImpl_NiAVObject_bool(const uint64_t* key, uint8_t* outVal);
};

extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool Map::BSTScatterTableBase_GetAtImpl_NiAVObject_bool(const uint64_t* aKey, uint8_t* aValue) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiAVObject_bool

// @f4 0x141cd2660  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_NiAVObject_bool {
struct ScatterTable
{
    uint32_t entryCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;

    ScatterEntry* BSTScatterTableKernel_GetNewEntry_NiAVObject_bool(ScatterEntry* entries);
};

ScatterEntry* ScatterTable::BSTScatterTableKernel_GetNewEntry_NiAVObject_bool(ScatterEntry* apTable)
{
    ScatterEntry* entry = 0;
    if (freeCount)
    {
        const uint32_t mask = capacity - 1;
        do
        {
            freeHint = (freeHint - 1) & mask;
            ScatterEntry* candidate = &apTable[freeHint];
            if (candidate->next == 0)
                entry = candidate;
        }
        while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiAVObject_bool

// @f4 0x141cd26c0  bsmain/BSCullingProcess.h:381
namespace ns_BSCullingProcess_GetRTTI {
class NiRTTI;
extern char BSCullingProcess_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* BSCullingProcess_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::BSCullingProcess_GetRTTI() const
{
    return &BSCullingProcess_ms_RTTI;
}
}   // namespace ns_BSCullingProcess_GetRTTI

// @f4 0x141cd26d0  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiAVObject_bool_BSCullingProcess {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiAVObject_bool_BSCullingProcess(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiAVObject_bool_BSCullingProcess

// @f4 0x141cd26f0  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiAVObject_bool_BSCullingProcess_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x141cd2710  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_NiAVObject_bool {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_NiAVObject_bool(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_NiAVObject_bool

// @f4 0x141cd2720  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BatchCull {
extern unsigned char BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BatchCull;
void* CullingJob_BatchCull_ctor(void*);

void BSTSingletonSDM_InitSDM_BatchCull()
{
    if (BSTSingletonSDMBase_pinstanceS_BatchCull == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BatchCull = CullingJob_BatchCull_ctor(BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BatchCull

// @f4 0x141cd2750  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_CullerArenaScrapHeap {
extern void* BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;
extern unsigned char BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_BSCullingProcess[];
extern uint32_t cBuffer_152_BSCullingProcess;

uint32_t ScrapHeap_QMaxMemory();
void ScrapHeap_ctor(void*, uint32_t, uint32_t);

void BSTSingletonSDM_InitSDM_CullerArenaScrapHeap()
{
    if (BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap == 0) {
        BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap = BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;
        ScrapHeap_ctor(cBuffer_8_BSCullingProcess, ScrapHeap_QMaxMemory(), 0x40000);
        BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap = BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;
        cBuffer_152_BSCullingProcess = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_CullerArenaScrapHeap

// @f4 0x141cd27b0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_SubGroupScrapHeap {
extern void* BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_CullingJob[];
extern unsigned char cBuffer_8_BSCullingProcess_2[];
extern uint32_t cBuffer_152_BSCullingProcess_2;

uint32_t ScrapHeap_QMaxMemory();
void ScrapHeap_ctor(void*, uint32_t, uint32_t);

void BSTSingletonSDM_InitSDM_SubGroupScrapHeap()
{
    if (BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap == 0) {
        BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap = BSTSingletonSDMOpStaticBuffer_cBuffer_CullingJob;
        ScrapHeap_ctor(cBuffer_8_BSCullingProcess_2, ScrapHeap_QMaxMemory(), 0x10000);
        BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap = BSTSingletonSDMOpStaticBuffer_cBuffer_CullingJob;
        cBuffer_152_BSCullingProcess_2 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_SubGroupScrapHeap

// @f4 0x141cd2810  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BatchCull {
extern unsigned char BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BatchCull;
void* CullingJob_BatchCull_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BatchCull()
{
    if (BSTSingletonSDMBase_pinstanceS_BatchCull == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BatchCull = CullingJob_BatchCull_ctor(BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BatchCull

// @f4 0x141cd2840  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_CullerArenaScrapHeap {
extern void* BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;
extern unsigned char BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_BSCullingProcess[];
extern uint32_t cBuffer_152_BSCullingProcess;

uint32_t ScrapHeap_QMaxMemory();
void ScrapHeap_ctor(void*, uint32_t, uint32_t);

void BSTSingletonSDMBase_InitSDM_CullerArenaScrapHeap()
{
    if (BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap == 0) {
        BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap = BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;
        ScrapHeap_ctor(cBuffer_8_BSCullingProcess, ScrapHeap_QMaxMemory(), 0x40000);
        BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap = BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;
        cBuffer_152_BSCullingProcess = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_CullerArenaScrapHeap

// @f4 0x141cd28a0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_SubGroupScrapHeap {
extern void* BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_CullingJob[];
extern unsigned char cBuffer_8_BSCullingProcess_2[];
extern uint32_t cBuffer_152_BSCullingProcess_2;

uint32_t ScrapHeap_QMaxMemory();
void ScrapHeap_ctor(void*, uint32_t, uint32_t);

void BSTSingletonSDMBase_InitSDM_SubGroupScrapHeap()
{
    if (BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap == 0) {
        BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap = BSTSingletonSDMOpStaticBuffer_cBuffer_CullingJob;
        ScrapHeap_ctor(cBuffer_8_BSCullingProcess_2, ScrapHeap_QMaxMemory(), 0x10000);
        BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap = BSTSingletonSDMOpStaticBuffer_cBuffer_CullingJob;
        cBuffer_152_BSCullingProcess_2 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_SubGroupScrapHeap

// @f4 0x141cd2900  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BatchParam {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BatchParam(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BatchParam(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 104);
}
}   // namespace ns_BSTArray_InitialReserve_BatchParam

// @f4 0x141cd2940  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_CullParam {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_CullParam(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_CullParam(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 40);
}
}   // namespace ns_BSTArray_InitialReserve_CullParam

// @f4 0x141cd29d0  bscore/bstsingleton.h:197
extern void* BSTSingletonSDMBase_pinstanceS_BatchCull;
void CullingJob_BatchCull_dtor(void*);

void BSTSingletonSDM_KillSDM_BatchCull()
{
    if (BSTSingletonSDMBase_pinstanceS_BatchCull != 0)
    {
        CullingJob_BatchCull_dtor(BSTSingletonSDMBase_pinstanceS_BatchCull);
        BSTSingletonSDMBase_pinstanceS_BatchCull = 0;
    }
}

// @f4 0x141cd2a00  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_CullerArenaScrapHeap {
extern "C" {
    void ScrapHeap_dtor(void* arg1);
}

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;
}

void BSTSingletonSDM_KillSDM_CullerArenaScrapHeap()
{
    uint64_t val = BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;

    if (val != 0)
    {
        ScrapHeap_dtor((void*)(val + 8));
        BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_CullerArenaScrapHeap

// @f4 0x141cd2a30  bscore/bstsingleton.h:197
extern "C" {
    void ScrapHeap_dtor(void* arg1);
}

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;
}

void BSTSingletonSDM_KillSDM_SubGroupScrapHeap()
{
    uint64_t val = BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;

    if (val != 0)
    {
        ScrapHeap_dtor((void*)(val + 8));
        BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap = 0;
    }
}

// @f4 0x141cd2a60  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BatchCull {
extern void* BSTSingletonSDMBase_pinstanceS_BatchCull;
void CullingJob_BatchCull_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BatchCull()
{
    if (BSTSingletonSDMBase_pinstanceS_BatchCull != 0)
    {
        CullingJob_BatchCull_dtor(BSTSingletonSDMBase_pinstanceS_BatchCull);
        BSTSingletonSDMBase_pinstanceS_BatchCull = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BatchCull

// @f4 0x141cd2a90  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_CullerArenaScrapHeap {
extern "C" {
    void ScrapHeap_dtor(void* arg1);
}

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;
}

void BSTSingletonSDMBase_KillSDM_CullerArenaScrapHeap()
{
    uint64_t val = BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;

    if (val != 0)
    {
        ScrapHeap_dtor((void*)(val + 8));
        BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_CullerArenaScrapHeap

// @f4 0x141cd2ac0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_SubGroupScrapHeap {
extern "C" {
    void ScrapHeap_dtor(void* arg1);
}

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;
}

void BSTSingletonSDMBase_KillSDM_SubGroupScrapHeap()
{
    uint64_t val = BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;

    if (val != 0)
    {
        ScrapHeap_dtor((void*)(val + 8));
        BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_SubGroupScrapHeap

// @f4 0x141cd2af0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiAVObject_bool {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiAVObject_bool()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiAVObject_bool

// @f4 0x141cd2b00  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_CullingJob {
void* BSTObjectArena_PageEnd_CullingJob(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x400);
}
}   // namespace ns_BSTObjectArena_PageEnd_CullingJob

// @f4 0x141cd2b10  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_PageEnd(Obj* apPage) { return (Obj*)(apPage + 0x3a70); }
}   // namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_PageEnd

// @f4 0x141cd2b20  bscore/BSTObjectArena.h:68
void* BSTObjectArena_PageEndT_CullingJob(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}

// @f4 0x141cd2b30  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_PageEndT {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_PageEndT(Obj* apPage) { return (Obj*)(apPage + 0x3a70); }
}   // namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_PageEndT

// @f4 0x141cd2b40  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_PageEndT {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_PageEndT(Obj* apPage) { return (Obj*)(apPage + 0x3a70); }
}   // namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_PageEndT

// @f4 0x141cd2b50  bscore/BSTArray.inl:367
namespace ns_BSTArray_QAllocSize_CullingJob {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_QAllocSize_CullingJob(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_BSTArray_QAllocSize_CullingJob

// @f4 0x141cd2b60  bsmain/BSCullingProcess.h:118
namespace ns_BSCuller_QBeginGroupingAlphas {
// src: reasoned; a 5-byte entry
struct Entry {
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char d;
    unsigned char e;
};

struct BSCuller {
    char unk0000[0x3062];
    Entry entries[1];  // 3062
    unsigned char QBeginGroupingAlphas(unsigned int i) const;
};

// src: reasoned; the first byte of entry i. Name unknown.
unsigned char BSCuller::QBeginGroupingAlphas(unsigned int auiObj) const
{
    return entries[auiObj].a;
}
}   // namespace ns_BSCuller_QBeginGroupingAlphas

// @f4 0x141cd2b70  bsshader/BSFadeNode.h:109
// Returns the pointer it was given unchanged.
void* BSFadeNode_FlattenedGeometryData_QBound(void* p)
{
    return p;
}

// @f4 0x141cd2b80  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer_cBuffer;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer

// @f4 0x141cd2b90  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer

// @f4 0x141cd2ba0  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_CullingJob_SubGroupScrapHeap_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_CullingJob;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_CullingJob_SubGroupScrapHeap_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_CullingJob_SubGroupScrapHeap_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_cBuffer_CullingJob;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CullingJob_SubGroupScrapHeap_QBuffer

// @f4 0x141cd2bb0  bsmain/BSCullingProcess.h:308
// movzx eax, byte ptr [rcx + 0x169]. // src: reasoned name

unsigned char BSCullingGroup_QCallFadeNodeOnVisible(void* self, void* a2)
{
    return *(unsigned char *)&((fields::BSCullingGroup *)self)->bCallFadeNodeOnVisible;
}

// @f4 0x141cd2bc0  bsmain/BSCullingProcess.h:311
struct BSCullingGroup {
    char m_pad_0x0[0x160];
    NiCamera* pCamera;
    const NiCamera* QCamera();
};

const NiCamera* BSCullingGroup::QCamera() { return pCamera; }

// @f4 0x141cd2bd0  gamebryo/corelibs/nimain/NiCullingProcess.h:143
namespace ns_NiCullingProcess_QCustomCullPlanes_BSCullingProcess {
    struct NiCullingProcess { char m_pad[1];
    NiCullingProcess* QCustomCullPlanes();
};
NiCullingProcess* NiCullingProcess::QCustomCullPlanes() { return (NiCullingProcess*)(this + 0xac); }
}   // namespace ns_NiCullingProcess_QCustomCullPlanes_BSCullingProcess

// @f4 0x141cd2be0  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_QEmpty {
struct Object
{
    bool BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_QEmpty() const;

    uint8_t unk00[0x30];
    uint32_t value; // 0x30
};

// Compares the field with zero.
bool Object::BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_QEmpty() const
{
    return value == 0;
}
}   // namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_QEmpty

// @f4 0x141cd2bf0  bsmain/BSCompoundFrustum.h:125
namespace ns_BSCompoundFrustum_QEmpty {
// BSCompoundFrustum_QEmpty: whether the 32-bit value at +0xC4 is zero.
// src: reasoned (name unknown)
struct BSCompoundFrustum {
    uint64_t kPlanes_pBuffer;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t kFunctionOperators_pBuffer;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t kViewFrustum_m_Pad;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t pCamera;  // B0
    uint64_t pCPUFeatures;  // B8
    uint32_t iFreePlane;  // C0
    uint32_t iFreeOp;  // C4

    bool BSCompoundFrustum_QEmpty();
};

bool BSCompoundFrustum::BSCompoundFrustum_QEmpty()
{
    return iFreeOp == 0;
}
}   // namespace ns_BSCompoundFrustum_QEmpty

// @f4 0x141cd2c00  bsmain/BSCullingProcess.h:120
namespace ns_BSCuller_QEndGroupingAlphas {
// The table indexed here has five bytes per element.  src: reasoned name
struct FiveByteEntry {
    uint8_t bytes[5];
};

// The object holding the table at +0x3063.  src: reasoned name
struct BSCuller {
    char pad00[0x3063];
    FiveByteEntry entries[1];  // +0x3063
    uint8_t QEndGroupingAlphas(uint32_t index);
};

// Returns the first byte of the indexed table entry.  src: reasoned name
uint8_t BSCuller::QEndGroupingAlphas(uint32_t auiObj)
{
    return (&entries[0])[auiObj].bytes[0];
}
}   // namespace ns_BSCuller_QEndGroupingAlphas

// @f4 0x141cd2c10  bsmain/BSCullingProcess.h:129
namespace ns_BSCuller_QIgnorePrecull {
// src: reasoned name; reads the object's byte-valued state flag.
unsigned int GetObjectByteStateFlag(void* object)
{
    return *(static_cast<unsigned char*>(object) + 0x3a6f);
}
}   // namespace ns_BSCuller_QIgnorePrecull

// @f4 0x141cd2c20  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_QInstance_BatchCull {
extern void* BSTSingletonSDMBase_pinstanceS_BatchCull;

void* BSTSingletonSDM_QInstance_BatchCull()
{
    return BSTSingletonSDMBase_pinstanceS_BatchCull;
}
}   // namespace ns_BSTSingletonSDM_QInstance_BatchCull

// @f4 0x141cd2c30  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_QInstance_CullerArenaScrapHeap {
extern void* BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;

void* BSTSingletonSDM_QInstance_CullerArenaScrapHeap()
{
    return BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;
}
}   // namespace ns_BSTSingletonSDM_QInstance_CullerArenaScrapHeap

// @f4 0x141cd2c40  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_QInstance_SubGroupScrapHeap {
extern void* BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;

void* BSTSingletonSDM_QInstance_SubGroupScrapHeap()
{
    return BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;
}
}   // namespace ns_BSTSingletonSDM_QInstance_SubGroupScrapHeap

// @f4 0x141cd2c50  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_BatchCull {
extern void* BSTSingletonSDMBase_pinstanceS_BatchCull;

void* BSTSingletonSDMBase_QInstance_BatchCull()
{
    return BSTSingletonSDMBase_pinstanceS_BatchCull;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_BatchCull

// @f4 0x141cd2c60  bscore/bstsingleton.h:138
extern void* BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;

void* BSTSingletonSDMBase_QInstance_CullerArenaScrapHeap()
{
    return BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;
}

// @f4 0x141cd2c70  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_SubGroupScrapHeap {
extern void* BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;

void* BSTSingletonSDMBase_QInstance_SubGroupScrapHeap()
{
    return BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_SubGroupScrapHeap

// @f4 0x141cd2c80  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_BatchCull {
extern char BSTSingletonSDMBase_pinstanceS_BatchCull;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_BatchCull() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_BatchCull() const
{
    return &BSTSingletonSDMBase_pinstanceS_BatchCull;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_BatchCull

// @f4 0x141cd2c90  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_CullerArenaScrapHeap {
extern char BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_CullerArenaScrapHeap() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_CullerArenaScrapHeap() const
{
    return &BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_CullerArenaScrapHeap

// @f4 0x141cd2ca0  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_SubGroupScrapHeap {
extern char BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_SubGroupScrapHeap() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_SubGroupScrapHeap() const
{
    return &BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_SubGroupScrapHeap

// @f4 0x141cd2cb0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_NiAVObject_bool_QKey(void* value)
{
    return value;
}

// @f4 0x141cd2cc0  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_NiAVObject_bool {
void* BSTScatterTableEntry_QKey_NiAVObject_bool(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_NiAVObject_bool

// @f4 0x141cd2cd0  bsmain/BSCullingProcess.h:125
namespace ns_BSCuller_QObj {
class NiAVObject;
struct BSCuller
{
    void* BSCuller_QObj(uint32_t index) const;

    uint8_t unk00[0x2060];
    void* items[1]; // 0x2060
};

// Returns the item at the index.
void* BSCuller::BSCuller_QObj(uint32_t auiObj) const
{
    return items[auiObj];
}
}   // namespace ns_BSCuller_QObj

// @f4 0x141cd2ce0  bsmain/BSCullingProcess.h:94
namespace ns_BSCuller_QPlanes {
// Returns its argument unchanged.
void* BSCuller_QPlanes(void* object)
{
    return object;
}
}   // namespace ns_BSCuller_QPlanes

// @f4 0x141cd2cf0  bscore/BSTObjectArena.h:154
namespace ns_BSTObjectArena_QSize_CullingJob {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int BSTObjectArena_QSize_CullingJob(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace ns_BSTObjectArena_QSize_CullingJob

// @f4 0x141cd2d00  bscore/BSTObjectArena.h:154
namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_QSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_QSize(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_QSize

// @f4 0x141cd2d10  bsmain/BSCullingProcess.h:127
namespace ns_BSCuller_QSize {
struct BSCuller {
    char m_pad[0x3a68];
    int uiSize;
    int QSize();
};

int BSCuller::QSize() { return uiSize; }
}   // namespace ns_BSCuller_QSize

// @f4 0x141cd2d20  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_NiAVObject_bool {
extern char BSTScatterTableKernel_deadbeef_NiAVObject_bool;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_NiAVObject_bool() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_NiAVObject_bool() const
{
    return &BSTScatterTableKernel_deadbeef_NiAVObject_bool;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_NiAVObject_bool

// @f4 0x141cd2d30  gamebryo/corelibs/nimain/NiCullingProcess.h:134
namespace ns_NiCullingProcess_QUseCustomCullPlanes {
// movzx eax, byte ptr [rcx + 0x11f]. // src: reasoned name

unsigned char NiCullingProcess_QUseCustomCullPlanes(void* self, void* a2)
{
    return *(unsigned char *)&((fields::NiCullingProcess *)self)->bCustomCullPlanes;
}
}   // namespace ns_NiCullingProcess_QUseCustomCullPlanes

// @f4 0x141cd2d40  bscore/BSTScatterTable.h:1616
// lea rax, [rcx + 8]. // src: reasoned name

void* BSTScatterTableDefaultKVStorage_NiAVObject_bool_QValue(void* self)
{
    return (char*)self + 8;
}

// @f4 0x141cd2d50  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_NiAVObject_bool {
// lea rax, [rcx + 8]. // src: reasoned name

void* BSTScatterTableEntry_QValue_NiAVObject_bool(void* self)
{
    return (char*)self + 8;
}
}   // namespace ns_BSTScatterTableEntry_QValue_NiAVObject_bool

// @f4 0x141cd2d60  bsmain/BSCullingProcess.h:116
namespace ns_BSCuller_QVis {
struct GeometryFlags
{
    uint8_t bCullResults;
    uint8_t bAlwaysRender;
    uint8_t unknown002[3];
};

struct BSCuller
{
    uint8_t unknown000[0x3060];
    GeometryFlags entries[1];
    uint8_t QVis(uint32_t index);
};

uint8_t BSCuller::QVis(uint32_t auiObj)
{
    return entries[auiObj].bAlwaysRender | entries[auiObj].bCullResults;
}
}   // namespace ns_BSCuller_QVis

// @f4 0x141cd2d80  bsmain/BSCombinedTriShape.h:110
namespace ns_BSCombinedTriShape_QWorldDatas {
    struct BSCombinedTriShape { char m_pad[1];
    BSCombinedTriShape* QWorldDatas();
};
BSCombinedTriShape* BSCombinedTriShape::QWorldDatas() { return (BSCombinedTriShape*)(this + 0x1c0); }
}   // namespace ns_BSCombinedTriShape_QWorldDatas

// @f4 0x141cd2d90  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_NiAVObject_bool {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_NiAVObject_bool_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_NiAVObject_bool(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_NiAVObject_bool_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiAVObject_bool

// @f4 0x141cd2ec0  bscore/BSTObjectArena.h:105
uint64_t CullingJob_SubGroupScrapHeap_Deallocate(uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;

uint64_t BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_RemoveHeadPage(uint64_t self, uint64_t abFreeMemory)
{
    uint64_t result;
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value161 = *reinterpret_cast<const uint64_t*>(value131 + 0x3a70);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(value131 != value231)) {
        *reinterpret_cast<uint64_t*>(self + 0x8) = self;
        *reinterpret_cast<uint64_t*>(self + 0x20) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(self + 0x28) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(self + 0x10) = static_cast<uint64_t>(0);
    } else {
        *reinterpret_cast<uint64_t*>(self + 0x28) = value161;
    }
    if (!(static_cast<uint8_t>(abFreeMemory) == 0)) {
        const uint64_t value601 = BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;
        const uint64_t callResult671 = CullingJob_SubGroupScrapHeap_Deallocate(value601, value131);
        *reinterpret_cast<uint64_t*>(self) = value161;
        result = callResult671;
    } else {
        const uint64_t value861 = *reinterpret_cast<const uint64_t*>(self + 0x18);
        *reinterpret_cast<uint64_t*>(value131 + 0x3a70) = value861;
        const uint64_t value971 = *reinterpret_cast<const uint64_t*>(self);
        *reinterpret_cast<uint64_t*>(self) = value161;
        *reinterpret_cast<uint64_t*>(self + 0x18) = value971;
        result = value971;
    }
    return result;
}

// @f4 0x141cd2f40  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_CullingJob {
extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap;
extern "C" void* CullerArenaScrapHeap_Allocate(unsigned __int64 a1, int a2);

// Page of a subgroup arena; its allocation holds 0x400 bytes of objects.
struct SubGroupPage // src: PDB 1.10.155
{
    char objects[0x400];
    SubGroupPage* pNext;
};

// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>
struct SubGroupArena // src: PDB 1.10.155
{
    char pad0[8];
    SubGroupPage** ppTail;
    SubGroupPage* pCurr;
    SubGroupPage* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    int Size;
};

// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>::Reserve // src: PDB 1.10.155
char* BSTObjectArena_Reserve_CullingJob(SubGroupArena* arena)
{
    SubGroupPage* pCurr = arena->pCurr;
    if (pCurr == nullptr || (SubGroupPage**)arena->pCurrAddPos == &pCurr->pNext)
    {
        SubGroupPage* pAvail = arena->pAvail;
        if (pAvail != nullptr)
        {
            arena->pAvail = pAvail->pNext;
        }
        else
        {
            pAvail = (SubGroupPage*)CullerArenaScrapHeap_Allocate(BSTSingletonSDMBase_pinstanceS_CullerArenaScrapHeap, 0x408);
        }
        if (pAvail != nullptr)
        {
            pAvail->pNext = nullptr;
            *arena->ppTail = pAvail;
            arena->ppTail = &pAvail->pNext;
        }
        bool wasEmpty = arena->pCurrHeadPos == nullptr;
        arena->pCurr = pAvail;
        arena->pCurrAddPos = (char*)pAvail;
        if (wasEmpty)
        {
            arena->pCurrHeadPos = (char*)pAvail;
        }
    }
    char* result = arena->pCurrAddPos;
    ++arena->Size;
    arena->pCurrAddPos = result + 0x40;
    return result;
}
}   // namespace ns_BSTObjectArena_Reserve_CullingJob

// @f4 0x141cd2fd0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Reserve {
// src: PC_PDB_2019 0x141cd2fd0
// BSTObjectArena<BSCuller,CullingJob::SubGroupAlloc,1>::Reserve

extern "C" void* CullingJob_SubGroupScrapHeap_Allocate(void* container, unsigned int size);
extern "C" void* BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap;

struct Page
{
    char  data[0x3a70];
    void* next;   // +0x3a70
};

struct Arena
{
    void*          pHead;     // +0x00
    void**         ppTail;    // +0x08
    Page*          pCurr;     // +0x10
    Page*          pAvail;    // +0x18
    Page*          field20;   // +0x20
    Page*          field28;   // +0x28
    unsigned int   Size;      // +0x30
    char           pad[20];   // +0x34
};

void* BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Reserve(Arena* self)
{
    Page* curr = self->pCurr;

    if (!curr || (char*)self->field20 == (char*)curr + 0x3a70)
    {
        Page* avail = self->pAvail;

        if (avail)
            self->pAvail = (Page*)avail->next;
        else
            avail = (Page*)CullingJob_SubGroupScrapHeap_Allocate(BSTSingletonSDMBase_pinstanceS_SubGroupScrapHeap, 0x3a78);

        if (avail)
        {
            avail->next = 0;
            *self->ppTail = avail;
            self->ppTail = &avail->next;
        }

        self->pCurr = avail;
        self->field20 = avail;
        if (!self->field28)
            self->field28 = avail;
    }

    Page* result = self->field20;
    ++self->Size;
    self->field20 = (Page*)((char*)result + 0x3a70);
    return result;
}
}   // namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Reserve

// @f4 0x141cd3080  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_bool_BSTScatterTableHeapAllocator {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_NiAVObject_bool(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_NiAVObject_bool_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NiAVObject_bool(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_bool_BSTScatterTableHeapAllocator

// @f4 0x141cd31d0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_bool_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiAVObject_bool_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_NiAVObject_bool(HashMap* map);

void BSTScatterTableBase_SetAtImpl_NiAVObject_bool_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_NiAVObject_bool_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_NiAVObject_bool(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_bool_BSTScatterTableHeapAllocator

// @f4 0x141cd3300  bsmain/BSCullingProcess.cpp:1022
namespace ns_CullingJob_BatchCull_WaitBatch {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* handle, uint32_t milliseconds, int alertable);
struct NiRefObject { virtual void unused0(); virtual void Release(); uint32_t refCount; uint32_t pad0; };
struct QueueEntry { NiRefObject* object; char payload[0x60]; };
struct QueueBlock { char header[0x18]; QueueEntry entries[1]; };
struct BatchCull {
    char pad0[0x08];
    QueueBlock* BatchParamA_pBuffer;
    char pad1[0x08];
    uint32_t BatchParamA_iSize;
    uint32_t pad2;
    void* CullParamA_pBuffer;
    char pad3[0x08];
    uint32_t CullParamA_iSize;
    uint32_t pad4;
    void* BatchCompleteEvent;
    void WaitBatch();
};
void BatchCull::WaitBatch()
{
    if (BatchParamA_iSize != 0) {
        WaitForSingleObjectEx(BatchCompleteEvent, 0xFFFFFFFF, 0);
        QueueBlock* block = BatchParamA_pBuffer;
        if (block) {
            uint32_t n = BatchParamA_iSize;
            if (n != 0) {
                uint64_t remaining = n;
                QueueEntry* entry = &block->entries[0];
                do {
                    NiRefObject* object = entry->object;
                    if (object) {
                        long left = _InterlockedDecrement((long*)&object->refCount);
                        if (left == 0)
                            object->Release();
                    }
                    entry = (QueueEntry*)((char*)entry + 0x68);
                } while (--remaining);
            }
            BatchParamA_iSize = 0;
        }
        if (CullParamA_pBuffer)
            CullParamA_iSize = 0;
    }
}
}   // namespace ns_CullingJob_BatchCull_WaitBatch

// @f4 0x141cd3420  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_CullingJob {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_begin_CullingJob() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_begin_CullingJob() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_begin_CullingJob

// @f4 0x141cd3490  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_begin {
struct Page
{
    unsigned char data[0x3a70];
    Page* next;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x3a70 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_begin() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_begin

// @f4 0x141cd3500  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_begin {
struct Page
{
    unsigned char data[0x3a70];
    Page* next;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x3a70 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_begin() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_begin

// @f4 0x142af4c60  bsmain/BSCullingProcess.cpp:1669
namespace ns_init_BSCullingProcess_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSCullingProcess_ms_RTTI;
extern TypeInfo NiCullingProcess_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSCullingProcess type by name.  src: STRING "BSCullingProcess"
void init_BSCullingProcess_ms_RTTI()
{
    NiRTTI_ctor(&BSCullingProcess_ms_RTTI, "BSCullingProcess", &NiCullingProcess_ms_RTTI);
}
}   // namespace ns_init_BSCullingProcess_ms_RTTI

// @f4 0x142af4c80  bsmain/BSCullingProcess.cpp:1042
namespace ns_init_CullingJob_INI_bBatchEnabled {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting CullingJob_INI_bBatchEnabled;   // INISetting "bCullingBatch:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_CullingJob_INI_bBatchEnabled();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bCullingBatch:General": registers it with the INISettingCollection.
// src: STRING "bCullingBatch:General" (the key of the setting at CullingJob_INI_bBatchEnabled)
void InitINISetting_bCullingBatch_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&CullingJob_INI_bBatchEnabled);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_CullingJob_INI_bBatchEnabled);
}
}   // namespace ns_init_CullingJob_INI_bBatchEnabled

// @f4 0x142bfe6b0
namespace ns_atexit_CullingJob_INI_bBatchEnabled {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* CullingJob_INI_bBatchEnabled;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bCullingBatch:General" (the key of the setting at CullingJob_INI_bBatchEnabled)
void DestroyINISetting_bCullingBatch_General()
{
	CullingJob_INI_bBatchEnabled = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&CullingJob_INI_bBatchEnabled));
	Setting_dtor(&CullingJob_INI_bBatchEnabled);
}
}   // namespace ns_atexit_CullingJob_INI_bBatchEnabled
