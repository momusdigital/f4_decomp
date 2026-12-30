// Functions of shared/tesforms/world/TESObjectCELL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/Page.h"
#include "shared/Position.h"
#include "hknpCollisionTypes.h"
#include "shared/hkDiagonalizedMassProperties.h"
#include "shared/hknpCollisionQueryContext.h"
#include "hknpSolverInfo.h"
#include "Setting.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkGeometry.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x1403df160  bscore/BSTObjectArena.h:551
namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_end {
struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_end() const;
};

Position PagedBuffer::BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_end() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_end

// @f4 0x1403df1a0  bscore/BSTObjectArena.h:551
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_end {
struct Result
{
    char* ptr;
    uint64_t extra;
};

struct Source
{
    char pad00[0x18];
    char* base;                 // 0x18
    char pad20[0x28 - 0x20];
    char* fallback;             // 0x28

    Result* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_end(Result* out);
};

Result* Source::BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_end(Result* out)
{
    char* result = fallback;
    if (base)
    {
        char** slot = (char**)(base + 0x100);
        if (result >= (char*)slot)
        {
            if (*slot)
                result = *slot;
        }
    }
    out->ptr = result;
    out->extra = 0;
    return out;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_end

// @f4 0x1403df1e0  bscore/BSTObjectArena.h:551
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_end {
struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_end() const;
};

Position PagedBuffer::BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_end() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_end

// @f4 0x1403df220  bscore/BSTObjectArena.h:551
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary200(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x200) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x200);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}

// @f4 0x1403df260  Havok/common/base/types/hkPtrAndInt.inl:54
namespace ns_hkPtrAndInt_hkSlot_unsigned_int_3_getInt {
struct Self {
    unsigned int value;
};

// src: reasoned — low two bits of the field at offset 0
unsigned int hkPtrAndInt_hkSlot_unsigned_int_3_getInt(Self* self)
{
    return self->value & 3;
}
}   // namespace ns_hkPtrAndInt_hkSlot_unsigned_int_3_getInt

// @f4 0x1403df270  gamebryo/corelibs/nimain/nismartpointer.h:191
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_BSLeafAnimNode_getPtr(Owner* p) { return p->value; }

// @f4 0x1403df280  Havok/common/base/types/hkPtrAndInt.inl:36
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt0ByFFFFFFFFFFFFFFFC(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[0]) & 0xfffffffffffffffc;
}

// @f4 0x1403df290  Havok/physics/physics/collide/query/hknpCollisionResult.inl:120
namespace ns_hknpRayCastQueryResult_getShapeCollisionFilterInfo {
// Stand-in for the pointed-to type until include/ defines it.
struct hknpRayCastQueryResult {
    uint8_t unknown0[76];
    int m_hitBodyInfo_m_shapeCollisionFilterInfo;
    int getShapeCollisionFilterInfo();
};

// Reads the value through argument 1.
int hknpRayCastQueryResult::getShapeCollisionFilterInfo() { return m_hitBodyInfo_m_shapeCollisionFilterInfo; }
}   // namespace ns_hknpRayCastQueryResult_getShapeCollisionFilterInfo

// @f4 0x1403df2a0  Havok/common/base/types/hkSignalSlots.hxx:61
struct hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int hkSignal2_MemberSlot_matchMethod_FOCollisionListener(hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Self* self, hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Arg2* arg, uint32_t type)
{
    uint8_t typeMatch = (type == 0x10);
    uint64_t value = arg->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || arg->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}

// @f4 0x1403df2e0  Havok/physics/physics/collide/shape/hknpShapeQueryInterface.inl:176
namespace ns_hknpShapeQueryInterface_queryPoint_hkTransformf {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?queryPoint@hknpShapeQueryInterface@@SAXPEAUhknpCollisionQueryContext@@AEBUhknpPointQuery@@AEBVhknpShape@@AEBVhkTransformf@@PEAVhknpCollisionQueryCollector@@@Z
// unit:   -Zi -Wall -WX -O2 -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -YuAppPCH.h -Gd -TP
// source: Shared/TESForms/World/TESObjectCELL.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
template<class T0> class hkBlockStream;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkcdGsk {
	struct Cache;
}
struct hknpAabbQuery;
struct hknpClosestPointsQuery;
class hknpCollisionFilter;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;
struct hknpMaterialIdBaseDiscriminant;
struct hknpPointQuery;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeQueryInfo;
class hknpShapeQueryInterface;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpShapeQueryInterface
{
public:
	static void queryPoint(hknpCollisionQueryContext * queryContext, hknpPointQuery const & query, hknpShape const & targetShape, hkTransformf const & targetShapeTransform, hknpCollisionQueryCollector * collector);
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<class T0> class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
	class Writer;
};
class hknpShape : public hkReferencedObject
{
public:
	struct BuildSurfaceGeometryConfig;
	struct GetShapeKeysConfig;
	struct MassConfig;
	struct SdfContactPoint;
	struct SdfQuery;
	enum FlagsEnum {};
	virtual ~hknpShape();
	virtual hknpShapeType::Enum getType() const;
	virtual int calcSize() const;
	virtual void calcAabb(hkTransformf const & transform, hkAabb & aabbOut) const;
	virtual hknpShapeSignals * getMutationSignals();
	virtual int getNumberOfSupportVertices() const;
	virtual hkcdVertex const * getSupportVertices(hkcdVertex * vertexBuffer, int bufferSize) const;
	virtual void getSupportingVertex(hkVector4f const & direction, hkcdVertex * vertexBufferOut) const;
	virtual void convertVertexIdsToVertices(unsigned char const * ids, int numIds, hkcdVertex * verticesOut) const;
	virtual int getNumberOfFaces() const;
	virtual void getFaceInfo(int faceId, hkVector4f & planeOut, int & minAngleOut) const;
	virtual int getFaceVertices(int faceId, hkVector4f & planeOut, hkcdVertex * const vertexBufferOut) const;
	virtual int getSupportingFace(hkVector4f const & direction, hkVector4f const & surfacePoint, hkcdGsk::Cache const * gskCache, bool useB, unsigned int prevFaceId, hkVector4f & planeOut, int & minAngleOut) const;
	virtual float calcMinAngleBetweenFaces() const;
	virtual void getSignedDistances(hknpShape::SdfQuery const & query, hknpShape::SdfContactPoint * contactsOut) const;
	virtual int getSignedDistanceContacts(hknpCdBody const & queryBody, float maxDistance, int vertexIdOffset, hkBlockStream<hknpShape::SdfContactPoint>::Writer & contactPointsOut) const;
	virtual hknpShapeKeyMask * createShapeKeyMask() const;
	virtual int getShapeKeys(unsigned int * shapeKeysOut, int capacity, unsigned int previousKey, hknpShape::GetShapeKeysConfig const & config) const;
	virtual int getLeafShapes(unsigned int const * keys, int numKeys, hknpShapeCollector * collector) const;
	virtual void castRayImpl(hknpCollisionQueryContext * queryContext, hknpRayCastQuery const & query, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector) const;
	virtual void queryPointImpl(hknpCollisionQueryContext * queryContext, hknpPointQuery const & query, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector) const;
	virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, hknpAabbQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector, hkAabb * nmpInOut) const;
	virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, hknpAabbQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hkArray<unsigned int,hkContainerHeapAllocator> * hits, hkAabb * nmpInOut) const;
	virtual int selectLevelOfDetail(hknpSolverInfo const & si, hknpCdBody const & partner, int previousLevelOfDetail) const;
	virtual void buildMassProperties(hknpShape::MassConfig const & massConfig, hkDiagonalizedMassProperties & massPropertiesOut) const;
	virtual hkResult buildSurfaceGeometry(hknpShape::BuildSurfaceGeometryConfig const & config, hkGeometry * geometryOut) const;
	virtual void checkConsistency() const;
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
struct hknpQueryFilterData
{
	hknpMaterialId m_materialId;
	hkPadSpu<unsigned int> m_collisionFilterInfo;
	hkPadSpu<unsigned __int64> m_userData;
};
struct hknpCollisionQuery
{
	hkPadSpu<hknpCollisionFilter *> m_filter;
	hknpQueryFilterData m_filterData;
	unsigned char m_levelOfDetail;
};
struct hknpPointQuery : public hknpCollisionQuery
{
	hkVector4f m_point;
	hkPadSpu<float> m_maxDistance;
};
struct hknpMaterialIdBaseDiscriminant
{
};
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};
extern const hkVector4f xmm_3f8000003f8000003f8000003f800000;
struct hknpShapeQueryInfo
{
    __m128i m_a;
    unsigned __int64 m_parentShape_m_storage;
    int m_shapeKeyPath_m_key;
    int m_shapeKeyPath_m_size;
    const hkTransformf* m_shapeToWorld;
    unsigned __int64 m_shapeKeyMask_m_storage;
    float m_shapeConvexRadius_m_storage;
    int m_g;
    int m_h;
    int m_pad;
    hkVector4f m_i;
    hkVector4f m_j;
    hknpShapeQueryInfo()
    {
        m_a = _mm_setzero_si128();
        m_shapeKeyPath_m_size = 0;
        m_parentShape_m_storage = 0;
        m_i = xmm_3f8000003f8000003f8000003f800000;
        m_j.setZero();
        m_shapeConvexRadius_m_storage = 0.0f;
        m_shapeKeyMask_m_storage = 0;
        m_g = 0;
        m_h = 0;
    }
};
struct hkTimerEntry
{
    const char* m_label;
    unsigned int m_ticks;
};
struct hkMonitorStreamHolder
{
    unsigned __int64 m_start;
    hkTimerEntry* m_cursor;
    unsigned __int64 m_pad;
    hkTimerEntry* m_end;
};
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
inline void hkTimerRecord(hkMonitorStreamHolder* stream, const char* label)
{
    if (stream->m_cursor < stream->m_end)
    {
        hkTimerEntry* entry = stream->m_cursor;
        entry->m_label = label;
        entry->m_ticks = (unsigned int)__rdtsc();
        stream->m_cursor = entry + 1;
    }
}
void hknpShapeQueryInterface::queryPoint(hknpCollisionQueryContext * queryContext, hknpPointQuery const & query, hknpShape const & targetShape, hkTransformf const & targetShapeTransform, hknpCollisionQueryCollector * collector)
{
    hkMonitorStreamHolder* stream = (hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance);
    hkTimerRecord(stream, "TtQueryPoint");
    hknpQueryFilterData targetShapeFilterData;
    targetShapeFilterData.m_materialId = hknpMaterialId::invalid();
    targetShapeFilterData.m_collisionFilterInfo = 0;
    targetShapeFilterData.m_userData = 0;
    hknpShapeQueryInfo targetShapeInfo;
    targetShapeInfo.m_shapeKeyPath_m_key = -1;
    targetShapeInfo.m_shapeToWorld = &targetShapeTransform;
    targetShape.queryPointImpl(queryContext, query, targetShapeFilterData, targetShapeInfo, collector);
    hkTimerRecord(stream, str_Et);
}
}   // namespace ns_hknpShapeQueryInterface_queryPoint_hkTransformf

// @f4 0x1429cbf10  shared/tesforms/world/TESObjectCELL.cpp:248
namespace ns_init_TESObjectCELL_AutoWaterListLock {
void atexit_TESObjectCELL_AutoWaterListLock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_TESObjectCELL_AutoWaterListLock()
{
    atexit_atonexit(atexit_TESObjectCELL_AutoWaterListLock);
}
}   // namespace ns_init_TESObjectCELL_AutoWaterListLock

// @f4 0x1429cbf20  shared/tesforms/world/TESObjectCELL.cpp:247
void atexit_TESObjectCELL_AutoWaterReflectList();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_TESObjectCELL_AutoWaterReflectList()
{
    atexit_atonexit(atexit_TESObjectCELL_AutoWaterReflectList);
}

// @f4 0x1429cbf30  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCELL {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCELL();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCELL() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCELL);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCELL

// @f4 0x1429cbf60  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectCELL()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429cbf70  bscore/bstsingleton.h:138
// Padded rows of the global orientation matrix, four floats per row.
extern float Scaleform_Render_Matrix3x4_float_Identity[12];

// Clears each padded row of the matrix and sets its diagonal element to one.
void init_Scaleform_Render_Matrix3x4_float_Identity_TESObjectCELL()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity[0], 0, 4 * sizeof(float));
    Scaleform_Render_Matrix3x4_float_Identity[0] = 1.0f;
    memset(&Scaleform_Render_Matrix3x4_float_Identity[4], 0, 4 * sizeof(float));
    Scaleform_Render_Matrix3x4_float_Identity[5] = 1.0f;
    memset(&Scaleform_Render_Matrix3x4_float_Identity[8], 0, 4 * sizeof(float));
    Scaleform_Render_Matrix3x4_float_Identity[10] = 1.0f;
}

// @f4 0x1429cbfc0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectCELL();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectCELL()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectCELL);
}

// @f4 0x1429cbfd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectCELL {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectCELL();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectCELL()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectCELL);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectCELL

// @f4 0x1429cbfe0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCELL {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCELL();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCELL()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCELL);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCELL

// @f4 0x1429cbff0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectCELL {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectCELL();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectCELL()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectCELL);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectCELL

// @f4 0x1429cc000  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectCELL();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectCELL()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectCELL);
}

// @f4 0x1429cc010  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectCELL {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectCELL();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectCELL()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectCELL);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectCELL

// @f4 0x1429cc020  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectCELL {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectCELL();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectCELL()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectCELL);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectCELL

// @f4 0x1429cc030  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectCELL {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectCELL();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectCELL()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectCELL);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectCELL

// @f4 0x1429cc040  shared/tesforms/world/TESObjectCELL.cpp:238
namespace ns_init_TESObjectCELL_fSeenDataUpdateRadius {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting TESObjectCELL_fSeenDataUpdateRadius;
void SettingDestructor_fSeenDataUpdateRadius();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fSeenDataUpdateRadius"
void InitGameSetting_fSeenDataUpdateRadius()
{
    GameSettingCollection::Register(&TESObjectCELL_fSeenDataUpdateRadius, 1024.0f);
    atexit_atonexit(SettingDestructor_fSeenDataUpdateRadius);
}
}   // namespace ns_init_TESObjectCELL_fSeenDataUpdateRadius

// @f4 0x1429cc0b0  shared/tesforms/world/TESObjectCELL.cpp:242
namespace ns_init_TESObjectCELL_fSkyCellRefProcessDistanceMult {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting TESObjectCELL_fSkyCellRefProcessDistanceMult;
void SettingDestructor_fSkyCellRefProcessDistanceMult();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fSkyCellRefProcessDistanceMult"
void InitGameSetting_fSkyCellRefProcessDistanceMult()
{
    GameSettingCollection::Register(&TESObjectCELL_fSkyCellRefProcessDistanceMult, 10.0f);
    atexit_atonexit(SettingDestructor_fSkyCellRefProcessDistanceMult);
}
}   // namespace ns_init_TESObjectCELL_fSkyCellRefProcessDistanceMult

// @f4 0x1429cc120  shared/tesforms/world/TESObjectCELL.cpp:239
namespace ns_init_TESObjectCELL_iHoursToClearCorpses {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESObjectCELL_iHoursToClearCorpses[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESObjectCELL_iHoursToClearCorpses();
int atexit_atonexit(void (*callback)());

// src: string iHoursToClearCorpses; registers the game setting and its exit handler.
int RegisterIHoursToClearCorpses() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESObjectCELL_iHoursToClearCorpses);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESObjectCELL_iHoursToClearCorpses);
}
}   // namespace ns_init_TESObjectCELL_iHoursToClearCorpses

// @f4 0x1429cc180  shared/tesforms/world/TESObjectCELL.cpp:240
namespace ns_init_TESObjectCELL_iHoursToRespawnCell {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESObjectCELL_iHoursToRespawnCell[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESObjectCELL_iHoursToRespawnCell();
int atexit_atonexit(void (*callback)());

// src: string iHoursToRespawnCell; registers the game setting and its exit handler.
int RegisterIHoursToRespawnCell() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESObjectCELL_iHoursToRespawnCell);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESObjectCELL_iHoursToRespawnCell);
}
}   // namespace ns_init_TESObjectCELL_iHoursToRespawnCell

// @f4 0x1429cc1e0  shared/tesforms/world/TESObjectCELL.cpp:241
namespace ns_init_TESObjectCELL_iHoursToRespawnCellCleared {
struct GameSetting;

struct GameSettings
{
    virtual void Destroy();
    virtual void Add(GameSetting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern GameSettings* SettingT_GameSettingCollection_pCollection;
extern GameSetting TESObjectCELL_iHoursToRespawnCellCleared;

void SettingT_GameSettingCollection_InitCollection();
void atexit_TESObjectCELL_iHoursToRespawnCellCleared();
int atexit_atonexit(void (*cleanup)());

int init_TESObjectCELL_iHoursToRespawnCellCleared()
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(&TESObjectCELL_iHoursToRespawnCellCleared);
    *context = previous;

    return atexit_atonexit(atexit_TESObjectCELL_iHoursToRespawnCellCleared);
}
}   // namespace ns_init_TESObjectCELL_iHoursToRespawnCellCleared

// @f4 0x1429cc240  shared/tesforms/world/TESObjectCELL.cpp:237
namespace ns_init_TESObjectCELL_sDefaultCellName {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESObjectCELL_sDefaultCellName[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESObjectCELL_sDefaultCellName();
int atexit_atonexit(void (*callback)());

// src: string sDefaultCellName; registers the game setting and its exit handler.
int RegisterSDefaultCellName() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESObjectCELL_sDefaultCellName);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESObjectCELL_sDefaultCellName);
}
}   // namespace ns_init_TESObjectCELL_sDefaultCellName

// @f4 0x1429cc2a0  shared/tesforms/world/TESObjectCELL.cpp:243
namespace ns_init_TESObjectCELL_sDefaultInteriorCubeMapName {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESObjectCELL_sDefaultInteriorCubeMapName[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESObjectCELL_sDefaultInteriorCubeMapName();
int atexit_atonexit(void (*callback)());

// src: string sDefaultCubeMap; registers the game setting and its exit handler.
int RegisterSDefaultCubeMap() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESObjectCELL_sDefaultInteriorCubeMapName);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESObjectCELL_sDefaultInteriorCubeMapName);
}
}   // namespace ns_init_TESObjectCELL_sDefaultInteriorCubeMapName

// @f4 0x1429cc300  shared/tesforms/world/TESObjectCELL.cpp:553
extern unsigned char CELLJobs_AnimatedRefJobDataA[];
extern unsigned char CELLJobs_AnimatedRefJobDataA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_CELLJobs_AnimatedRefJobDataA();

void init_CELLJobs_AnimatedRefJobDataA()
{
    BSTArrayHeapAllocator_ctor(CELLJobs_AnimatedRefJobDataA);
    BSTArrayBase_ctor(CELLJobs_AnimatedRefJobDataA_iSize);
    atexit_atonexit(atexit_CELLJobs_AnimatedRefJobDataA);
}

// @f4 0x1429cc330  shared/tesforms/world/TESObjectCELL.cpp:9963
namespace ns_init_CellDecalApplier {
void TESObjectREFR_Events_RegisterForCellReadyToApplyDecals(void* object);
void atexit_atonexit(void (*callback)());
void atexit_CellDecalApplier();
extern uint64_t CellDecalApplier;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_CellDecalApplier() {
    TESObjectREFR_Events_RegisterForCellReadyToApplyDecals(&CellDecalApplier);
    atexit_atonexit(atexit_CellDecalApplier);
}
}   // namespace ns_init_CellDecalApplier

// @f4 0x1429cc350  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESObjectCELL {
extern float DEG_1_TESObjectCELL;
extern float real_41700000;
extern float DEG_15_TESObjectCELL;

void init_DEG_15_TESObjectCELL()
{
	DEG_15_TESObjectCELL = real_41700000 * DEG_1_TESObjectCELL;
}
}   // namespace ns_init_DEG_15_TESObjectCELL

// @f4 0x1429cc370  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESObjectCELL {
extern float DEG_TO_RAD_TESObjectCELL;
extern float DEG_1_TESObjectCELL;

void init_DEG_1_TESObjectCELL()
{
    DEG_1_TESObjectCELL = DEG_TO_RAD_TESObjectCELL;
}
}   // namespace ns_init_DEG_1_TESObjectCELL

// @f4 0x1429cc390  shared/tesforms/world/TESObjectCELL.cpp:230
extern unsigned char EMSystemTurfLink_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_EMSystemTurfLink_DO();

void init_EMSystemTurfLink_DO()
{
    BGSDefaultObject_ctor(EMSystemTurfLink_DO, "EMSystemTurfLink", 4, "This is the keyword used to link EMS actors to their turf.");
    atexit_atonexit(atexit_EMSystemTurfLink_DO);
}

// @f4 0x1429cc3d0  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectCELL {
extern unsigned char EmptyIdentifierSC_TESObjectCELL[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectCELL()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESObjectCELL, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectCELL

// @f4 0x1429cc3e0  shared/tesforms/world/TESObjectCELL.cpp:233
namespace ns_init_HoursToRespawnCellClearedMult_DO {
extern unsigned char HoursToRespawnCellClearedMult_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_HoursToRespawnCellClearedMult_DO();

void init_HoursToRespawnCellClearedMult_DO()
{
    BGSDefaultObject_ctor(HoursToRespawnCellClearedMult_DO, "HoursToRespawnCellClearedMult_DO", 0xb, "Global multiplier for the iHoursToRespawnCellCleared GameSetting");
    atexit_atonexit(atexit_HoursToRespawnCellClearedMult_DO);
}
}   // namespace ns_init_HoursToRespawnCellClearedMult_DO

// @f4 0x1429cc420  shared/tesforms/world/TESObjectCELL.cpp:232
namespace ns_init_HoursToRespawnCellMult_DO {
extern unsigned char HoursToRespawnCellMult_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_HoursToRespawnCellMult_DO();

void init_HoursToRespawnCellMult_DO()
{
    BGSDefaultObject_ctor(HoursToRespawnCellMult_DO, "HoursToRespawnCellMult_DO", 0xb, "Global multiplier for the iHoursToRespawnCell GameSetting");
    atexit_atonexit(atexit_HoursToRespawnCellMult_DO);
}
}   // namespace ns_init_HoursToRespawnCellMult_DO

// @f4 0x1429cc460  shared/tesforms/world/TESObjectCELL.cpp:9320
extern int SetLowestLock_uiLockCount;

void init_SetLowestLock()
{
    SetLowestLock_uiLockCount = 0;
}

// @f4 0x1429cc470  shared/tesforms/world/TESObjectCELL.cpp:229
namespace ns_init_Skip3DLoadOnVertibird_DO {
extern unsigned char Skip3DLoadOnVertibird_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Skip3DLoadOnVertibird_DO();

void init_Skip3DLoadOnVertibird_DO()
{
    BGSDefaultObject_ctor(Skip3DLoadOnVertibird_DO, "Skip3DLoadOnVertibird", 4, "Put this keyword on an object to have it skip 3D load during vertibird flights.");
    atexit_atonexit(atexit_Skip3DLoadOnVertibird_DO);
}
}   // namespace ns_init_Skip3DLoadOnVertibird_DO

// @f4 0x1429cc630  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectCELL {
extern float fHk2BSScaleSC_TESObjectCELL;
extern float fBS2HkScaleSC_TESObjectCELL;

void init_bhkConvert_fBS2HkScaleSC_TESObjectCELL()
{
    fBS2HkScaleSC_TESObjectCELL = 1.0f / fHk2BSScaleSC_TESObjectCELL;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectCELL

// @f4 0x1429cc6c0  shared/tesforms/world/TESObjectCELL.cpp:1023
namespace ns_init_HavokWorldProps_fIntHavokWorldSizeSC {
extern float fHk2BSScaleSC_TESObjectCELL;
extern float real_454b2000;
extern float fIntHavokWorldSizeSC;

void init_HavokWorldProps_fIntHavokWorldSizeSC()
{
	fIntHavokWorldSizeSC = real_454b2000 * fHk2BSScaleSC_TESObjectCELL;
}
}   // namespace ns_init_HavokWorldProps_fIntHavokWorldSizeSC

// @f4 0x1429cc6e0  bspathfinding/MovementDefines.h:247
extern float DEG_15_TESObjectCELL;
extern float fMaxAngleToConsiderForwardC_TESObjectCELL;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectCELL()
{
    fMaxAngleToConsiderForwardC_TESObjectCELL = DEG_15_TESObjectCELL;
}

// @f4 0x1429cc700  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectCELL {
extern float DEG_1_TESObjectCELL;
extern float fSmallAngleS_TESObjectCELL;

void init_Movement_Constants_fSmallAngleS_TESObjectCELL()
{
    fSmallAngleS_TESObjectCELL = DEG_1_TESObjectCELL;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectCELL

// @f4 0x1429cc720  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectCELL {
extern float DEG_1_TESObjectCELL;
extern float fSmallAngleSpeedS_TESObjectCELL;

void init_Movement_Constants_fSmallAngleSpeedS_TESObjectCELL()
{
    fSmallAngleSpeedS_TESObjectCELL = DEG_1_TESObjectCELL;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectCELL

// @f4 0x1429cc930  shared/tesforms/world/TESObjectCELL.cpp:510
namespace ns_init_pDrawName {
class BSFixedString;

extern BSFixedString pDrawName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_pDrawName();
extern int atexit_atonexit(void (*cleanup)());

void init_pDrawName()
{
    BSFixedString_ctor_char(&pDrawName, "MaxHeightNode");
    atexit_atonexit(atexit_pDrawName);
}
}   // namespace ns_init_pDrawName

// @f4 0x1429cc960  shared/tesforms/world/TESObjectCELL.cpp:511
extern unsigned char pMaxHeightPath[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_pMaxHeightPath();

void init_pMaxHeightPath()
{
    BSFixedString_ctor_char(pMaxHeightPath, "Data\\MaxHeights");
    atexit_atonexit(atexit_pMaxHeightPath);
}

// @f4 0x1429cc990  shared/tesforms/world/TESObjectCELL.cpp:512
namespace ns_init_pVisDataPath {
extern unsigned char pVisDataPath[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_pVisDataPath();

void init_pVisDataPath()
{
    BSFixedString_ctor_char(pVisDataPath, "Data\\Vis");
    atexit_atonexit(atexit_pVisDataPath);
}
}   // namespace ns_init_pVisDataPath

// @f4 0x1429cc9c0  shared/tesforms/world/TESObjectCELL.cpp:282
namespace ns_init_sCellFactory {
extern unsigned char sCellFactory[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sCellFactory();

void init_sCellFactory()
{
    IFormFactory_RegisterFormFactory(0x3f, sCellFactory);
    atexit_atonexit(atexit_sCellFactory);
}
}   // namespace ns_init_sCellFactory

// @f4 0x1429ccb10  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectCELL {
extern "C" float fBS2HkScaleSC_TESObjectCELL;
extern "C" float vBS2HkScaleSC_TESObjectCELL;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESObjectCELL;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESObjectCELL;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESObjectCELL()
{
    float v = fBS2HkScaleSC_TESObjectCELL;
    vBS2HkScaleSC_TESObjectCELL = v;
    vBS2HkScaleSC_m128_f32_1_TESObjectCELL = v;
    vBS2HkScaleSC_m128_f32_2_TESObjectCELL = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectCELL

// @f4 0x1429ccb40  bshavok/bhkconvert.h:55
extern "C" float fHk2BSScaleSC_TESObjectCELL;
extern "C" float vHk2BSScaleSC_TESObjectCELL;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESObjectCELL;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESObjectCELL;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESObjectCELL()
{
    float v = fHk2BSScaleSC_TESObjectCELL;
    vHk2BSScaleSC_TESObjectCELL = v;
    vHk2BSScaleSC_m128_f32_1_TESObjectCELL = v;
    vHk2BSScaleSC_m128_f32_2_TESObjectCELL = v;
}

// @f4 0x142b68fa0
namespace ns_atexit_TESObjectCELL_AutoWaterListLock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_TESObjectCELL_AutoWaterListLock()
{
}
}   // namespace ns_atexit_TESObjectCELL_AutoWaterListLock

// @f4 0x142b68fb0
namespace ns_atexit_TESObjectCELL_AutoWaterReflectList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESObjectCELL_AutoWaterReflectList;
void BSSimpleList_dtor(void *object);

void atexit_TESObjectCELL_AutoWaterReflectList() { BSSimpleList_dtor(&TESObjectCELL_AutoWaterReflectList); }
}   // namespace ns_atexit_TESObjectCELL_AutoWaterReflectList

// @f4 0x142b68fc0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142b69020
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectCELL()
{
}

// @f4 0x142b69030
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectCELL {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectCELL()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectCELL

// @f4 0x142b69040
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCELL {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCELL()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCELL

// @f4 0x142b69050
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectCELL {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectCELL()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectCELL

// @f4 0x142b69060
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectCELL()
{
}

// @f4 0x142b69070
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectCELL {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectCELL()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectCELL

// @f4 0x142b69080
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectCELL {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectCELL()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectCELL

// @f4 0x142b69090
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectCELL {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectCELL()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectCELL

// @f4 0x142b690a0
namespace ns_atexit_TESObjectCELL_fSeenDataUpdateRadius {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fSeenDataUpdateRadius" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESObjectCELL_fSeenDataUpdateRadius;

void SettingDestructor_fSeenDataUpdateRadius()
{
    TESObjectCELL_fSeenDataUpdateRadius = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESObjectCELL_fSeenDataUpdateRadius);

    Setting_dtor(&TESObjectCELL_fSeenDataUpdateRadius);
}
}   // namespace ns_atexit_TESObjectCELL_fSeenDataUpdateRadius

// @f4 0x142b690e0
namespace ns_atexit_TESObjectCELL_fSkyCellRefProcessDistanceMult {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fSkyCellRefProcessDistanceMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESObjectCELL_fSkyCellRefProcessDistanceMult;

void SettingDestructor_fSkyCellRefProcessDistanceMult()
{
    TESObjectCELL_fSkyCellRefProcessDistanceMult = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESObjectCELL_fSkyCellRefProcessDistanceMult);

    Setting_dtor(&TESObjectCELL_fSkyCellRefProcessDistanceMult);
}
}   // namespace ns_atexit_TESObjectCELL_fSkyCellRefProcessDistanceMult

// @f4 0x142b69120
namespace ns_atexit_TESObjectCELL_iHoursToClearCorpses {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "iHoursToClearCorpses" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESObjectCELL_iHoursToClearCorpses;

void SettingDestructor_iHoursToClearCorpses()
{
    TESObjectCELL_iHoursToClearCorpses = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESObjectCELL_iHoursToClearCorpses);

    Setting_dtor(&TESObjectCELL_iHoursToClearCorpses);
}
}   // namespace ns_atexit_TESObjectCELL_iHoursToClearCorpses

// @f4 0x142b69160
namespace ns_atexit_TESObjectCELL_iHoursToRespawnCell {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "iHoursToRespawnCell" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESObjectCELL_iHoursToRespawnCell;

void SettingDestructor_iHoursToRespawnCell()
{
    TESObjectCELL_iHoursToRespawnCell = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESObjectCELL_iHoursToRespawnCell);

    Setting_dtor(&TESObjectCELL_iHoursToRespawnCell);
}
}   // namespace ns_atexit_TESObjectCELL_iHoursToRespawnCell

// @f4 0x142b691a0
namespace ns_atexit_TESObjectCELL_iHoursToRespawnCellCleared {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "iHoursToRespawnCellCleared" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESObjectCELL_iHoursToRespawnCellCleared;

void SettingDestructor_iHoursToRespawnCellCleared()
{
    TESObjectCELL_iHoursToRespawnCellCleared = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESObjectCELL_iHoursToRespawnCellCleared);

    Setting_dtor(&TESObjectCELL_iHoursToRespawnCellCleared);
}
}   // namespace ns_atexit_TESObjectCELL_iHoursToRespawnCellCleared

// @f4 0x142b691e0
namespace ns_atexit_TESObjectCELL_sDefaultCellName {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sDefaultCellName" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESObjectCELL_sDefaultCellName;

void SettingDestructor_sDefaultCellName()
{
    TESObjectCELL_sDefaultCellName = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESObjectCELL_sDefaultCellName);

    Setting_dtor(&TESObjectCELL_sDefaultCellName);
}
}   // namespace ns_atexit_TESObjectCELL_sDefaultCellName

// @f4 0x142b69220
namespace ns_atexit_TESObjectCELL_sDefaultInteriorCubeMapName {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sDefaultCubeMap" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESObjectCELL_sDefaultInteriorCubeMapName;

void SettingDestructor_sDefaultCubeMap()
{
    TESObjectCELL_sDefaultInteriorCubeMapName = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESObjectCELL_sDefaultInteriorCubeMapName);

    Setting_dtor(&TESObjectCELL_sDefaultInteriorCubeMapName);
}
}   // namespace ns_atexit_TESObjectCELL_sDefaultInteriorCubeMapName

// @f4 0x142b69260
namespace ns_atexit_CELLJobs_AnimatedRefJobDataA {
struct Object;
struct NiRefObject;

struct Object
{
    NiRefObject* m0; // +0x0
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int CELLJobs_AnimatedRefJobDataA_iSize;
extern void* CELLJobs_AnimatedRefJobDataA;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void atexit_CELLJobs_AnimatedRefJobDataA()
{
    Object* value7 = (Object*)CELLJobs_AnimatedRefJobDataA;
    if (CELLJobs_AnimatedRefJobDataA != 0)
    {
        Object* value6 = (Object*)CELLJobs_AnimatedRefJobDataA;
        if (CELLJobs_AnimatedRefJobDataA_iSize != 0)
        {
            void* value = CELLJobs_AnimatedRefJobDataA;
            int value2 = CELLJobs_AnimatedRefJobDataA_iSize;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    NiRefObject* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value5->DeleteThis();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x18);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&CELLJobs_AnimatedRefJobDataA);
        CELLJobs_AnimatedRefJobDataA_iSize = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&CELLJobs_AnimatedRefJobDataA_iSize);
    BSTArrayHeapAllocator_dtor(&CELLJobs_AnimatedRefJobDataA);
}
}   // namespace ns_atexit_CELLJobs_AnimatedRefJobDataA

// @f4 0x142b692e0
extern void* CellDecalApplier;
extern void* DecalApplier_vftable[];
extern void* BSTEventSink_TESCellReadyToApplyDecalsEvent_vftable[];
void TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals(void* apThis);

void atexit_CellDecalApplier()
{
	CellDecalApplier = DecalApplier_vftable;
	TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals(&CellDecalApplier);
	CellDecalApplier = BSTEventSink_TESCellReadyToApplyDecalsEvent_vftable;
}

// @f4 0x142b69320
namespace ns_atexit_EMSystemTurfLink_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char EMSystemTurfLink_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_EMSystemTurfLink_DO() { BGSDefaultObject_dtor(&EMSystemTurfLink_DO); }
}   // namespace ns_atexit_EMSystemTurfLink_DO

// @f4 0x142b69330
namespace ns_atexit_HoursToRespawnCellClearedMult_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HoursToRespawnCellClearedMult_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_HoursToRespawnCellClearedMult_DO() { BGSDefaultObject_dtor(&HoursToRespawnCellClearedMult_DO); }
}   // namespace ns_atexit_HoursToRespawnCellClearedMult_DO

// @f4 0x142b69340
namespace ns_atexit_HoursToRespawnCellMult_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HoursToRespawnCellMult_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_HoursToRespawnCellMult_DO() { BGSDefaultObject_dtor(&HoursToRespawnCellMult_DO); }
}   // namespace ns_atexit_HoursToRespawnCellMult_DO

// @f4 0x142b69350
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Skip3DLoadOnVertibird_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_Skip3DLoadOnVertibird_DO() { BGSDefaultObject_dtor(&Skip3DLoadOnVertibird_DO); }

// @f4 0x142b69460
namespace ns_atexit_TESObjectCELL_EnumReferencesCloseToPointFromInterior_checkedcells {
struct Node {
    Node* next;
    uint64_t unk08;
    void* unk10;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern Node* checkedcells;
extern void* checkedcells_m_pkTail;
extern uint32_t checkedcells_at_10;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

void atexit_TESObjectCELL_EnumReferencesCloseToPointFromInterior_checkedcells()
{
    Node* next = checkedcells;
    while (next != 0)
    {
        Node* node = next;
        next = next->next;
        node->unk10 = 0;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(node, false);
    }
    checkedcells_at_10 = 0;
    checkedcells = 0;
    checkedcells_m_pkTail = 0;
}
}   // namespace ns_atexit_TESObjectCELL_EnumReferencesCloseToPointFromInterior_checkedcells

// @f4 0x142b694f0
namespace ns_atexit_TESObjectCELL_Load3D_dynamicNode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char dynamicNode;
void BSFixedString_dtor(void *object);

void atexit_TESObjectCELL_Load3D_dynamicNode() { BSFixedString_dtor(&dynamicNode); }
}   // namespace ns_atexit_TESObjectCELL_Load3D_dynamicNode

// @f4 0x142b69680
namespace ns_atexit_CELLJobs_PostRenderUpdateJob_maxStrC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char maxStrC;
void BSFixedString_dtor(void *object);

void atexit_CELLJobs_PostRenderUpdateJob_maxStrC() { BSFixedString_dtor(&maxStrC); }
}   // namespace ns_atexit_CELLJobs_PostRenderUpdateJob_maxStrC

// @f4 0x142b69690
namespace ns_atexit_CELLJobs_PostRenderUpdateJob_minStrC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char minStrC;
void BSFixedString_dtor(void *object);

void atexit_CELLJobs_PostRenderUpdateJob_minStrC() { BSFixedString_dtor(&minStrC); }
}   // namespace ns_atexit_CELLJobs_PostRenderUpdateJob_minStrC

// @f4 0x142b696a0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char pDrawName;
void BSFixedString_dtor(void *object);

void atexit_pDrawName() { BSFixedString_dtor(&pDrawName); }

// @f4 0x142b696b0
namespace ns_atexit_pMaxHeightPath {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char pMaxHeightPath;
void BSFixedString_dtor(void *object);

void atexit_pMaxHeightPath() { BSFixedString_dtor(&pMaxHeightPath); }
}   // namespace ns_atexit_pMaxHeightPath

// @f4 0x142b696c0
namespace ns_atexit_pVisDataPath {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char pVisDataPath;
void BSFixedString_dtor(void *object);

void atexit_pVisDataPath() { BSFixedString_dtor(&pVisDataPath); }
}   // namespace ns_atexit_pVisDataPath
