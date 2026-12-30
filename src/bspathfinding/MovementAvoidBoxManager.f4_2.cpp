// Functions of bspathfinding/MovementAvoidBoxManager in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_MovementAvoidBoxManager
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "BSTSingletonSDM.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "shared/hknpThreadSafetyCheck.h"
#include "types/BSPathingSpace.h"
#include "types/BSNavmeshInfo.h"
#include "NiAVObject.h"
#include "types/MovementAvoidBoxOperation.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x142530f70  bspathfinding/MovementAvoidBoxManager.cpp:237
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_FLOAT_MAX")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_MovementAvoidBoxManager_CheckAvoidBox {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_MovementAvoidBoxManager

// src: PC_PDB_2019 0x142530f70 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts where the records below say so)

class BSPathingCell;
class BSPathingDoor;
class bhkWorld;
class hknpShape;
class hknpBody;
class hknpCollisionQueryCollector;
class hknpAllHitsCollector;
struct hknpClosestPointsQuery;
class hknpCollisionFilter;

struct BSTSmartPointerIntrusiveRefCount
{
};

// The intrusive smart pointer over the shared refcounted bases (a private stand-in until include/ has the
// BSPathingDoor instantiation; the BSPathingCell instantiation is the kit's layout header).
template <class T, class U>
class BSTSmartPointer
{
public:
    // Q14: stand-in assignment (self test, add the new reference, release the old one)
    BSTSmartPointer& operator=(T* pNewPtr)
    {
        if (pPtr != pNewPtr)
        {
            if (pNewPtr)
                _InterlockedIncrement(&pNewPtr->m_refCount);
            T* pOldPtr = pPtr;
            pPtr = pNewPtr;
            if (pOldPtr && _InterlockedDecrement(&pOldPtr->m_refCount) == 0)
                delete pOldPtr;
        }
        return *this;
    }

    T* pPtr;   // 0x0
};

class BSPathingDoor
{
public:
    virtual ~BSPathingDoor();

    long m_refCount;   // 0x8, the intrusive count at the shared base
    uint8_t unknown00c[4];
};

class bhkWorld
{
public:
    uint8_t unknown000[0x60];
    class hknpBSWorld* pWorld;   // 0x60
};

// The cell's world accessor is its seventh virtual slot (0x38); the stand-in declares the slots the
// records name, in order, so the call lands on the same slot.
class BSPathingCell
{
public:
    virtual ~BSPathingCell();
    virtual unsigned int GetType() const = 0;
    virtual void Write() const = 0;
    virtual void Read() = 0;
    virtual void FixupNumericID() = 0;
    virtual bool IsEqual(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& arCell) const = 0;
    virtual void GetSpace(BSTSmartPointer<class BSPathingSpace, BSTSmartPointerIntrusiveRefCount>& arSpace) const = 0;
    virtual bhkWorld* GetBhkWorld() const = 0;

    long m_refCount;   // 0x8
};


class BSPathingLocation
{
public:
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;

    NiPoint3 Location;                                                        // 0x0
    uint8_t unknown00c[4];
    const BSNavmeshInfo* pNavMesh;                                            // 0x10
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;  // 0x18
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;  // 0x20
    unsigned short usTriangle;                                                // 0x28
    unsigned char uiFlags;                                                    // 0x2a
    unsigned char uiClientData;                                               // 0x2b
    uint8_t unknown02c[4];
};

// src: PDB 1.10.155 (members and layout); a private stand-in until include/ has it
class MovementAvoidBoxQuery
{
public:
    BSPathingLocation Location;   // 0x0
    float fRadius;                // 0x30
    float fHeightOffset;          // 0x34
    float fZAngle;                // 0x38
    uint8_t unknown03c[4];
};

class MovementAvoidBoxResultSignal
{
public:
    // src: PDB 1.10.155 (the nested result's member names; the enumerator names are ours)
    enum RESULT_TYPE
    {
        RESULT_TYPE_0 = 0,
        RESULT_TYPE_1 = 1
    };

    class Result
    {
    public:
        RESULT_TYPE eType;   // 0x0
        uint8_t unknown004[4];
        BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spDoor;   // 0x8
    };

    virtual ~MovementAvoidBoxResultSignal();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040(void* pSource, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* pDoor);
};

extern MovementAvoidBoxResultSignal* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;   // BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS placeholder from the shared map's unnamed globals


// The scoped read access hknpWorld's accessors use (the name and member name are ours; its shape is what the
// kept copies of getBody 0x140067ee0 and getCollisionFilter 0x140254010 need)
class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck* apCheck) : pCheck(apCheck) { pCheck->acquireReadAccess(); }
    ~hknpReadAccessScope() { pCheck->releaseReadAccess(); }

    hknpThreadSafetyCheck* pCheck;
};

class hknpModifierManager
{
public:
    uint8_t unknown000[0x5e8];
    hknpCollisionFilter* m_collisionFilter_m_pntr;   // 0x5e8
};

struct hknpBodyId;
class hknpWorld
{
public:
    void getClosestPoints(const hknpClosestPointsQuery& arQuery, const hkTransformf& arTransform, hknpCollisionQueryCollector* pCollector) const;

    hknpCollisionFilter* getCollisionFilter()   // proven body, kept copy 0x140254010
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_modifierManager->m_collisionFilter_m_pntr;
    }

    const hknpBody& getBody(hknpBodyId aBodyId);

    uint8_t unknown000[0x20];
    hknpBody* bodies;   // 0x20, the body manager's array
    uint8_t unknown028[0x150 - 0x28];
    hknpModifierManager* m_modifierManager;   // 0x150
    uint8_t unknown158[0x690 - 0x158];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
    uint8_t unknown6c8[0x6d0 - 0x6c8];
};

class hknpBSWorld : public hknpWorld
{
public:
    void hknpBSWorld_markForWrite() const;   // hknpBSWorld::markForWrite (src: PDB 1.10.155)
    void markForRead() const;   // hknpBSWorld::markForRead (src: PDB 1.10.155)
    void unmarkForWrite() const;   // hknpBSWorld::unmarkForWrite (src: PDB 1.10.155)
    void unmarkForRead() const;   // hknpBSWorld::unmarkForRead (src: PDB 1.10.155)

    bhkWorld* pbhkWorld;   // 0x6d0
};

class hknpBody
{
public:
    uint8_t unknown000[0x48];
    const hknpShape* m_shape;   // 0x48
    uint8_t unknown050[0x90 - 0x50];
};

class hknpShape : public hkReferencedObject
{
public:
    // Q14: stand-in constructor; the property pointer is set ahead of the other members
    hknpShape() : m_properties(0)
    {
        m_flags = 1;
        m_numShapeKeyBits = 0;
        m_dispatchType = 1;
        m_convexRadius = 0.0f;
        m_userData = 0;
    }
    virtual ~hknpShape();

    unsigned short m_flags;        // 0x10
    unsigned char m_numShapeKeyBits;   // 0x12
    unsigned char m_dispatchType;      // 0x13
    float m_convexRadius;          // 0x14
    unsigned __int64 m_userData;   // 0x18
    hkRefCountedProperties* m_properties;            // 0x20
    uint8_t unknown028[8];
};

// The relative array the convex shape holds its vertices through (the SDK's form: a size and a byte
// offset from the array object to its storage).
template <class T>
class hkRelArray
{
public:
    void set(unsigned short usSize, const void* pPtr)
    {
        m_size = usSize;
        m_offset = (unsigned short)(pPtr - this);
    }

    T& operator[](int index)
    {
        return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset)[index];
    }

    unsigned short m_size;     // 0x0
    unsigned short m_offset;   // 0x2
};

class hknpConvexShape : public hknpShape
{
public:
    // Q14: in-place constructor stand-in: the vertices follow the shape in the same buffer
    explicit hknpConvexShape(unsigned short usNumVertices)
    {
        m_vertices.m_size = usNumVertices;
        m_vertices.m_offset = 0x40 - 0x30;
    }
    virtual ~hknpConvexShape();

    hkVector4f* getVertices()
    {
        return &m_vertices[0];
    }

    hkRelArray<hkVector4f> m_vertices;   // 0x30
    uint8_t unknown034[0x40 - 0x34];
};

#define HK_FLOAT_MAX 3.40282e+38f

// src: PDB 1.10.155 (struct, presets)
struct hknpMaterialId : public hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0xffff,
        PRESET_DEFAULT = 0
    };

    hknpMaterialId() {}
    hknpMaterialId(Preset aePreset) : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (struct, presets)
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0x7fffffff,
        PRESET_WORLD = 0
    };

    hknpBodyId() {}
    hknpBodyId(Preset aePreset) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(aePreset) {}
};

// proven body, kept copy 0x140067ee0
inline const hknpBody& hknpWorld::getBody(hknpBodyId aBodyId)
{
    hknpReadAccessScope scope(&m_threadSafetyCheck);
    return bodies[static_cast<int>(aBodyId.value())];
}

// src: PDB 1.10.155 (struct, member, the defaults)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(hknpMaterialId::INVALID), m_collisionFilterInfo(0), m_userData(0) {}

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (struct, members, the defaults)
struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

// src: PDB 1.10.155 (struct, enum)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0
    };
};

// src: PDB 1.10.155 (struct, members, the defaults)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };

    hknpCollisionResult() { clear(); }

    void clear()
    {
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_position.setZero();
        m_normal.setZero();
        m_hitResult = 0;
        m_fraction = HK_FLOAT_MAX;
        m_queryBodyInfo.m_bodyId = hknpBodyId::INVALID;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::INVALID;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId::INVALID;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::INVALID;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }

    hkVector4 m_position;
    hkVector4 m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

// src: PDB 1.10.155 (class, nested struct, members)
class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned int m_shapeKey;
        const hknpShape* m_shape;
    };
};

// src: PDB 1.10.155 (members and layout); a private stand-in until include/ has it
struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hknpClosestPointsQuery(const hknpShape* pShape, float fMaxDistance)
        : m_shape(pShape), m_maxDistance(fMaxDistance), m_body(0)
    {
        m_filterData.m_collisionFilterInfo = 0x30022;
    }

    hkPadSpu<const hknpShape*> m_shape;   // 0x20
    hkPadSpu<float> m_maxDistance;        // 0x28
    hkPadSpu<const hknpBody*> m_body;     // 0x30
};

extern __m128 DirectX_g_XMMask3;             // g_XMMask3 (src: shared map)
extern __m128 DirectX_g_XMIdentityR3;             // g_XMIdentityR3 (src: shared map)
extern const float fHk2BSScaleSC_MovementAvoidBoxManager;
static const float fBS2HkScaleSC_MovementAvoidBoxManager = 1.0f / fHk2BSScaleSC_MovementAvoidBoxManager;
static const __m128 vBS2HkScaleSC_MovementAvoidBoxManager = { fBS2HkScaleSC_MovementAvoidBoxManager, fBS2HkScaleSC_MovementAvoidBoxManager, fBS2HkScaleSC_MovementAvoidBoxManager, 0.0f };
extern const float DEG_TO_RAD_MovementAvoidBoxManager;
static const float DEG_1_MovementAvoidBoxManager = DEG_TO_RAD_MovementAvoidBoxManager;
static const float DEG_45_MovementAvoidBoxManager = DEG_1_MovementAvoidBoxManager * 45.0f;

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/Collector/hknpCollisionQueryCollector.h
class hknpCollisionQueryCollector : public hkBaseObject
{
public:

    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>(); }
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/Collector/hknpAllHitsCollector.h (+ .inl: inline
// constructor and destructor, both call reset())
class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:

    hknpAllHitsCollector() { reset(); }
    ~hknpAllHitsCollector() { reset(); }

    virtual void reset() { m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>(); m_hits.clear(); }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const { return m_hits.getSize(); }
    virtual const hknpCollisionResult* getHits() const { return m_hits.begin(); }

    hkInplaceArray<hknpCollisionResult, 10, hkContainerHeapAllocator> m_hits;
};

namespace bhkUtilFunctions
{
    unsigned int GetMaterialForShape(const hknpShape* pShape, unsigned int uiMaterialId);
    bool GetMaterialIsStairs(unsigned int uiMaterial);
}

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);

    uint8_t unknown000[0x10];
    NiAVObject* m_pkSceneObject;   // 0x10
    uint8_t unknown018[0x30 - 0x18];
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;   // bhkAutoWorldMark_UseEmptyMarks placeholder (the thread-local world-mark guard)

// src: PC_PDB_2019 0x140064d40, 0x1400586c0, 0x140058e30 (the class and its inline members; destructor: proven body, kept copy 0x1400586c0)
class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        Read = 0,
        Write = 1,
        Empty = 2
    };

    // proven body, kept copy 0x140064d40
    bhkAutoWorldMark(const bhkWorld* apWorld, MarkType aeMark)
        : eMark(aeMark)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            pWorld = apWorld ? apWorld->pWorld : 0;
            MarkWorld();
        }
        else
        {
            eMark = Empty;
            pWorld = 0;
        }
    }

    ~bhkAutoWorldMark()
    {
        UnmarkWorld();
    }

    void MarkWorld() const
    {
        if (pWorld)
        {
            if (eMark == Read)
                pWorld->markForRead();
            else
                pWorld->hknpBSWorld_markForWrite();
        }
    }

    void UnmarkWorld() const
    {
        if (pWorld)
        {
            if (eMark == Read)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
            pWorld = 0;
            eMark = Empty;
        }
    }

    mutable const hknpBSWorld* pWorld;
    mutable MarkType eMark;
};

// Q14: stand-in for the engine's inline NiTransform to hkTransform conversion (rows masked to three lanes, the
// translation scaled to Havok units with a unit w)
inline void ConvertTransform(const NiTransform& arSource, hkTransformf& arDest)
{
    arDest.getColumn(0).m_quad = _mm_and_ps(_mm_load_ps(arSource.m_Rotate.m_pEntry[0].m_pt), DirectX_g_XMMask3);
    arDest.getColumn(1).m_quad = _mm_and_ps(_mm_load_ps(arSource.m_Rotate.m_pEntry[1].m_pt), DirectX_g_XMMask3);
    arDest.getColumn(2).m_quad = _mm_and_ps(_mm_load_ps(arSource.m_Rotate.m_pEntry[2].m_pt), DirectX_g_XMMask3);
    *(__m128i*)&arDest.getTranslation() = _mm_or_si128(_mm_castps_si128(_mm_mul_ps(_mm_load_ps(&arSource.m_Translate.x), vBS2HkScaleSC_MovementAvoidBoxManager)), _mm_castps_si128(DirectX_g_XMIdentityR3));
}

class MovementAvoidBoxManager : public BSTSingletonSDM<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer>
{
private:
    bool CheckAvoidBox(const MovementAvoidBoxQuery& arQuery, MovementAvoidBoxResultSignal::Result& arRetResult);

    BSSpinLock PendingOperationsLock;
    BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator> PendingOperationsA;
};

// src: PC_PDB_2019 0x142530f70
bool MovementAvoidBoxManager::CheckAvoidBox(const MovementAvoidBoxQuery& arQuery, MovementAvoidBoxResultSignal::Result& arRetResult)
{
    arRetResult.eType = MovementAvoidBoxResultSignal::RESULT_TYPE_1;
    arRetResult.spDoor = 0;

    bhkWorld* pBhkWorld = arQuery.Location.GetCell().pPtr->GetBhkWorld();
    if (pBhkWorld)
    {

    hkAabb aabb;
    // Q14: the half extent stays a register value; the box is spanned from it and its negation
    hkVector4f vHalfExtent;
    vHalfExtent.setAll(arQuery.fRadius * 0.57735026f * fBS2HkScaleSC_MovementAvoidBoxManager);
    aabb.m_min.setNeg<4>(vHalfExtent);
    aabb.m_max = vHalfExtent;

    unsigned char shapeBuffer[256];
    hknpConvexShape* pShape = new (shapeBuffer) hknpConvexShape(8);
    pShape->setMemorySizeAndFlags(0);

    hkVector4f* pVertices = pShape->getVertices();
    pVertices[0] = vHalfExtent;
    pVertices[0].zeroComponent<3>();
    pVertices[1].setSelect<hkVector4ComparisonMask::MASK_X>(aabb.m_min, vHalfExtent);
    pVertices[1].zeroComponent<3>();
    __m128 mask2 = ((const __m128*)HK_MASKTOCMP_F)[2];
    mask2 = _mm_andnot_ps(mask2, vHalfExtent.m_quad);
    pVertices[2].m_quad = _mm_or_ps(_mm_and_ps(((const __m128*)HK_MASKTOCMP_F)[2], aabb.m_min.m_quad), mask2);
    pVertices[2].zeroComponent<3>();
    pVertices[3].setSelect<hkVector4ComparisonMask::MASK_XY>(aabb.m_min, vHalfExtent);
    pVertices[3].zeroComponent<3>();
    __m128 mask4 = ((const __m128*)HK_MASKTOCMP_F)[4];
    mask4 = _mm_andnot_ps(mask4, vHalfExtent.m_quad);
    pVertices[4].m_quad = _mm_or_ps(_mm_and_ps(((const __m128*)HK_MASKTOCMP_F)[4], aabb.m_min.m_quad), mask4);
    pVertices[4].zeroComponent<3>();
    __m128 mask5 = ((const __m128*)HK_MASKTOCMP_F)[5];
    mask5 = _mm_andnot_ps(mask5, vHalfExtent.m_quad);
    pVertices[5].m_quad = _mm_or_ps(_mm_and_ps(((const __m128*)HK_MASKTOCMP_F)[5], aabb.m_min.m_quad), mask5);
    pVertices[5].zeroComponent<3>();
    __m128 mask6 = ((const __m128*)HK_MASKTOCMP_F)[6];
    mask6 = _mm_andnot_ps(mask6, vHalfExtent.m_quad);
    pVertices[6].m_quad = _mm_or_ps(_mm_and_ps(((const __m128*)HK_MASKTOCMP_F)[6], aabb.m_min.m_quad), mask6);
    pVertices[6].zeroComponent<3>();
    pVertices[7].setSelect<hkVector4ComparisonMask::MASK_XYZ>(aabb.m_min, vHalfExtent);
    pVertices[7].zeroComponent<3>();

    for (int index = 0; index < 8; ++index)
        pShape->getVertices()[index].setInt24W(index);

    NiTransform boxtransForm;
    // Q14: the box centre is read into a register local before the rotation is built (the PDB lists stack locals only)
    NiPoint3 boxCenter(arQuery.Location.Location.x, arQuery.Location.Location.y, arQuery.fHeightOffset + arQuery.fRadius + arQuery.Location.Location.z);

    NiMatrix3 boxrot;
    boxrot.FromEulerAnglesZXY(arQuery.fZAngle, DEG_45_MovementAvoidBoxManager, 0.0f);
    boxtransForm.m_Translate = boxCenter;
    boxtransForm.m_fScale = 1.0f;
    hknpClosestPointsQuery query(pShape, 0.0f);
    boxtransForm.m_Rotate = boxrot;
    hkTransformf queryTransf;
    ConvertTransform(boxtransForm, queryTransf);
    query.m_filter = pBhkWorld->pWorld->getCollisionFilter();

    hknpAllHitsCollector collector;

    {
        hknpBSWorld* pWorld = pBhkWorld->pWorld;
        bhkAutoWorldMark mark(pBhkWorld, bhkAutoWorldMark::Read);
        pWorld->getClosestPoints(query, queryTransf, &collector);
    }

    int hitCount = collector.getNumHits();   // Q14: the hit count copied out of the collector, kept for the bytes (the PDB lists no such local)
    if (hitCount > 0)
    {
    bool bFoundNonStairs = false;   // whether any hit was not stairs (the PDB lists no such local)
    const hkArrayBase<hknpCollisionResult>& hits = collector.m_hits;
    for (int index = 0; index < hitCount; ++index)
    {
        if (arRetResult.spDoor.pPtr)
            break;

        const hknpCollisionResult& arHit = hits[index];
        const hknpBody& arBody = pBhkWorld->pWorld->getBody(arHit.m_hitBodyInfo.m_bodyId);

        unsigned int uiMaterial = bhkUtilFunctions::GetMaterialForShape(arBody.m_shape, arHit.m_hitBodyInfo.m_shapeKey);
        bFoundNonStairs = bFoundNonStairs || !bhkUtilFunctions::GetMaterialIsStairs(uiMaterial);

        bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::Getbhk(arBody);
        void* pSource = pCollisionObject ? pCollisionObject->m_pkSceneObject : 0;
        BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->unknownVirtual040(pSource, &arRetResult.spDoor);
    }

    if (bFoundNonStairs)
        arRetResult.eType = MovementAvoidBoxResultSignal::RESULT_TYPE_0;
    }

    }

    return true;
}
}   // namespace ns_MovementAvoidBoxManager_CheckAvoidBox
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_FLOAT_MAX")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
