#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include <new.h>
#include "hkPlanarPrelude.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "BSTSmartPointer_BSConnectPoint_Parent_BSTSmartPointerIntrusiveRefCount.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "ActorValue.h"
#include "shared/CFilter.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiTimeController.h"
#include "NiObjectNET.h"
#include "types/hkRefCountedProperties.h"

// Set while this thread already holds the physics world's lock.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Scale from game units to Havok units.
extern "C" const float fBS2HkScaleSC_Workshop;
// Collision filter info used by the snapped-reference query.
extern "C" const unsigned int hknpBSCustomCollisionFilter_QueryFilterValueSC;
// Name of the extra data that holds a reference's connect points.
extern BSFixedString BSConnectPoint_Parents_TagS;

// parentNameStr, its init guard and its exit destructor.
extern BSFixedString anonymous_namespace_ForEachConnectPoint_lambda_5a6045c1_parentNameStr;
extern unsigned int anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_5a6045c1;
void __cdecl atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_5a6045c1();

class NiAVObject;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BSConnectPoint { class Parent; }

// src: PC_PDB_2019 (hknpBSWorld)
class hknpBSWorld
{
public:
    void markForRead();   // hknpBSWorld::markForRead
    void unmarkForRead();   // hknpBSWorld::unmarkForRead
    void unmarkForWrite();   // hknpBSWorld::unmarkForWrite
};

// Stand-in for bhkWorld: only the physics world pointer at 0x60 is touched.
class bhkWorld
{
public:
    void* pVTable;
    unsigned char unknown008[0x58];
    hknpBSWorld* spWorldNP;   // 0x60
};

// src: PC_PDB_2019 (NiObjectNET, size 0x28)

// Stand-in for NiAVObject: the transform at 0x70 is the field the snap test reads.
class NiAVObject : public NiObjectNET
{
public:
    unsigned char unknown028[0x70 - 0x28];
    NiTransform unknown070;   // 0x70
};

// src: PC_PDB_2019 (hknpCollisionFilter)
class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type
    {
        TYPE_UNKNOWN,
        TYPE_CONSTRAINT,
        TYPE_GROUP,
        TYPE_PAIR,
        TYPE_USER
    };

    hknpCollisionFilter(Type aType) : m_type(static_cast<unsigned char>(aType)) {}
    virtual ~hknpCollisionFilter() {}

    unsigned char m_type;
};


// src: PC_PDB_2019 (hknpBSCustomCollisionFilter)
class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    hknpBSCustomCollisionFilter(unsigned __int64 aCollideAgainstLayers, unsigned int auiFilter)
        : hknpCollisionFilter(TYPE_USER), CollideAgainstLayers(aCollideAgainstLayers), IgnoreNoCollisionFlag(false)
    {
        CustomFilter.uiFilter = auiFilter;
    }
    virtual ~hknpBSCustomCollisionFilter() {}

    unsigned __int64 CollideAgainstLayers;
    CFilter CustomFilter;
    bool IgnoreNoCollisionFlag;
};

// src: PC_PDB_2019 (hknpQueryFilterData)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xFFFF), m_collisionFilterInfo(0), m_userData(0) {}

    unsigned short m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

// src: PC_PDB_2019 (hknpCollisionQuery)
struct hknpCollisionQuery
{
    hknpCollisionQuery() : m_filter(0), m_levelOfDetail(0) {}

    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

class hknpShape;
class hknpBody;

// src: PC_PDB_2019 (hknpClosestPointsQuery)
struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hknpClosestPointsQuery(const hknpShape* apShape, float afMaxDistance) : m_shape(apShape), m_maxDistance(afMaxDistance), m_body(0) {}

    const hknpShape* m_shape;
    float m_maxDistance;
    const hknpBody* m_body;
};

struct hknpCollisionDispatchType
{
    enum Enum
    {
        NONE = 0,
        CONVEX = 1
    };
};
// Array stored after its owner, addressed by a 16-bit offset from the array header.
template <typename T>
class hkRelArray
{
public:
    T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
    hkUint16 m_size;    // 0x00
    hkUint16 m_offset;  // 0x02
};
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum
    {
        IS_CONVEX_SHAPE = 1 << 0,
        IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
        IS_COMPOSITE_SHAPE = 1 << 2,
        IS_HEIGHT_FIELD_SHAPE = 1 << 3,
        USE_SINGLE_POINT_MANIFOLD = 1 << 4,
        IS_INTERIOR_TRIANGLE = 1 << 5,
        SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 1 << 6,
        USE_NORMAL_TO_FIND_SUPPORT_PLANE = 1 << 7,
        USE_SMALL_FACE_INDICES = 1 << 8
    };
    hknpShape(hknpCollisionDispatchType::Enum dispatchType)
        : m_properties(0)
    {
        m_flags.setAll(IS_CONVEX_SHAPE);
        m_numShapeKeyBits = 0;
        m_dispatchType = hkUint8(dispatchType);
        m_convexRadius = 0.0f;
        m_userData = 0;
    }
    hkFlags<FlagsEnum, hkUint16> m_flags;  // 0x10
    hkUint8 m_numShapeKeyBits;   // 0x12
    hkUint8 m_dispatchType;      // 0x13
    hkReal m_convexRadius;       // 0x14
    hkUint64 m_userData;         // 0x18
    hkRefCountedProperties* m_properties;          // 0x20
    hkUint64 m_unk28;            // 0x28
};
class hknpConvexShape : public hknpShape
{
public:
    hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
        : hknpShape(hknpCollisionDispatchType::CONVEX)
    {
        m_convexRadius = radius;
        m_vertices.m_offset = hkUint16(sizeOfBaseClass - offsetof(hknpConvexShape, m_vertices));
        m_vertices.m_size = hkUint16(numVertices);
    }
    hkRelArray<hkVector4f> m_vertices;  // 0x30
};
class hknpSphereShape : public hknpConvexShape
{
public:
    hknpSphereShape(const hkVector4f& center, hkReal radius)
        : hknpConvexShape(4, radius, sizeof(hknpSphereShape))
    {
        m_flags.orWith(USE_SINGLE_POINT_MANIFOLD | USE_SMALL_FACE_INDICES);
        hkVector4f* vertices = m_vertices.begin();
        vertices[0] = center;
        vertices[1] = center;
        vertices[2] = center;
        vertices[3] = center;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(0);
        vertices[2].setInt24W(0);
        vertices[3].setInt24W(0);
    }
    virtual ~hknpSphereShape();
    static hknpSphereShape* createInPlace(const hkVector4f& center, hkReal radius, hkUint8* buffer, int bufferSize)
    {
        hknpSphereShape* shape = new (buffer) hknpSphereShape(center, radius);
        shape->setMemorySizeAndFlags(0);
        return shape;
    }
    hkUint64 m_pad38;  // 0x38
};
// src: PC_PDB_2019 (hknpCollisionQueryCollector, size 0x20)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual ~hknpCollisionQueryCollector() {}

    int m_hints;
    __m128 m_earlyOutThreshold;
};

// src: PC_PDB_2019 (hknpBodyId, size 4)
struct hknpBodyId
{
    unsigned int m_bodyId;
};

// One closest-point hit (size 0x60): the body id is at 0x40.
struct hknpCollisionResult
{
    unsigned char unknown000[0x40];
    hknpBodyId m_hitBodyInfo;                    // 0x40
    unsigned char unknown044[0x4e - 0x44];
    unsigned short unknown04e;            // 0x4e
    unsigned char unknown050[0x60 - 0x50];
};

// Stand-in for hknpAllHitsCollector: hits and their count, with the inline
// hit buffer the constructor fills (size 0x3f0).
class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    virtual ~hknpAllHitsCollector();

    hknpCollisionResult* m_hits;     // 0x20
    int m_numHits;             // 0x28
    int m_hits_m_capacityAndFlags;            // 0x2c
    hknpCollisionResult m_hitBuffer[10];   // 0x30
};

// Stand-in for hknpUniqueBodyIdHitCollector (size 0x400).
class hknpUniqueBodyIdHitCollector : public hknpAllHitsCollector
{
public:
    hknpUniqueBodyIdHitCollector();
    virtual ~hknpUniqueBodyIdHitCollector();

    hknpBSWorld* spLatentWorld_m_pntr;                    // 0x3f0
    unsigned char unknown3f8[8];         // 0x3f8
};

// src: PC_PDB_2019 (hknpWorld)
class hknpWorld
{
public:
    void getClosestPoints(const hknpClosestPointsQuery& arQuery, const hkTransformf& arQueryShapeTransform, hknpCollisionQueryCollector* apCollector) const;
};

// Holds a read lock on a physics world unless this thread already holds its lock.
struct bhkWorldReadLock
{
    enum Mode
    {
        kRead,
        kWrite,
        kNone
    };

    bhkWorldReadLock(const bhkWorld* apWorld) : eMode(kRead)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            pWorld = apWorld ? apWorld->spWorldNP : 0;
            if (pWorld)
                pWorld->markForRead();
        } else {
            pWorld = 0;
            eMode = kNone;
        }
    }
    ~bhkWorldReadLock()
    {
        if (pWorld) {
            if (eMode == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    Mode eMode;
};

// src: PC_PDB_2019 (TESObjectREFR, size 0x110): the primary virtual list to
// slot 140 and the other bases at their PDB offsets, so the actor-value
// owner subobject sits at 0x58 as in the game.
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual ~TESObjectREFR();
    virtual void unknownVirtual250();   // slot 74 (+0x250)
    virtual void unknownVirtual258();
    virtual void unknownVirtual260();
    virtual void unknownVirtual268();
    virtual void unknownVirtual270();
    virtual void unknownVirtual278();
    virtual void unknownVirtual280();
    virtual void unknownVirtual288();
    virtual void unknownVirtual290();
    virtual void unknownVirtual298();
    virtual void unknownVirtual2a0();
    virtual void unknownVirtual2a8();
    virtual void unknownVirtual2b0();
    virtual void unknownVirtual2b8();
    virtual void unknownVirtual2c0();
    virtual void unknownVirtual2c8();
    virtual void unknownVirtual2d0();
    virtual void unknownVirtual2d8();
    virtual void unknownVirtual2e0();
    virtual void unknownVirtual2e8();
    virtual void unknownVirtual2f0();
    virtual void unknownVirtual2f8();
    virtual void unknownVirtual300();
    virtual void unknownVirtual308();
    virtual void unknownVirtual310();
    virtual void unknownVirtual318();
    virtual void unknownVirtual320();
    virtual void unknownVirtual328();
    virtual void unknownVirtual330();
    virtual void unknownVirtual338();
    virtual void unknownVirtual340();
    virtual void unknownVirtual348();
    virtual void unknownVirtual350();
    virtual void unknownVirtual358();
    virtual void unknownVirtual360();
    virtual void unknownVirtual368();
    virtual void unknownVirtual370();
    virtual void unknownVirtual378();
    virtual void unknownVirtual380();
    virtual void unknownVirtual388();
    virtual void unknownVirtual390();
    virtual void unknownVirtual398();
    virtual void unknownVirtual3a0();
    virtual void unknownVirtual3a8();
    virtual void unknownVirtual3b0();
    virtual void unknownVirtual3b8();
    virtual void unknownVirtual3c0();
    virtual void unknownVirtual3c8();
    virtual void unknownVirtual3d0();
    virtual void unknownVirtual3d8();
    virtual void unknownVirtual3e0();
    virtual void unknownVirtual3e8();
    virtual void unknownVirtual3f0();
    virtual void unknownVirtual3f8();
    virtual void unknownVirtual400();
    virtual void unknownVirtual408();
    virtual void unknownVirtual410();
    virtual void unknownVirtual418();
    virtual void unknownVirtual420();
    virtual void unknownVirtual428();
    virtual void unknownVirtual430();
    virtual void unknownVirtual438();
    virtual void unknownVirtual440();
    virtual void unknownVirtual448();
    virtual void unknownVirtual450();
    virtual NiAVObject* Get3D() const;          // slot 140 (+0x460)
    virtual NiAVObject* Get3D(bool abLoaded) const;   // slot 139 (+0x458)

    unsigned char unknown0b8[0x110 - 0xb8];
};

namespace TESHavokUtilities
{
    // src: PC_PDB_2019 (TESHavokUtilities::FindBodyIdRef)
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

namespace
{

// Outcome of a snapped-reference search, written into the caller's status.
struct SnappedReferencePointStatus
{
    int status;
    unsigned int unknown004;
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> spParent;
};

// The snap test's three captures: the found reference's world transform,
// the connect point in world space, and the caller's status.
struct SnapPointCaptures
{
    NiTransform* pTransform;
    const NiPoint3* pPoint;
    SnappedReferencePointStatus* pStatus;
};

// The name filter the connect-point iteration passes to the array.
struct ConnectPointFilter
{
    BSFixedString** pParentName;
    SnapPointCaptures* pCaptures;
};

// The connect points of a reference, as an array of parents.
struct ConnectPointArray : public BSTArray<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
{
    uint32_t BSTArray_ForEach_lambda_6406f82a(ConnectPointFilter& arFilter);   // BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach
};

// Stand-in for the derived extra data holding the connect points
// (the array sits right after the 0x18-byte NiExtraData base).
class ConnectPointsExtraData : public NiExtraData
{
public:
    ConnectPointArray connectPoints;   // 0x18
};

// src: PC_PDB_2019 0x1401fee00
TESObjectREFR* GetSnappedReference(const TESObjectREFR& arRefr, const NiPoint3& arConnectPointWS, const bhkWorld& arPhysicsWorld, SnappedReferencePointStatus& arStatus, float aRadius)
{
    float fRadius = aRadius * fBS2HkScaleSC_Workshop;
    arStatus.status = 0;
    TESObjectREFR* pResult = 0;
    unsigned char shapeBuffer[256];
    hknpSphereShape* pShape = hknpSphereShape::createInPlace(hkVector4f::getZero(), fRadius, shapeBuffer, sizeof(shapeBuffer));
    hkVector4f magPointHK;
    hkTransformf detectTransf;
    detectTransf.setIdentity();
    magPointHK.m_quad.m128_f32[0] = arConnectPointWS.x * fBS2HkScaleSC_Workshop;
    magPointHK.m_quad.m128_f32[1] = arConnectPointWS.y * fBS2HkScaleSC_Workshop;
    magPointHK.m_quad.m128_f32[2] = arConnectPointWS.z * fBS2HkScaleSC_Workshop;
    magPointHK.m_quad.m128_f32[3] = 0.0f;
    detectTransf.setTranslation(magPointHK);
    hknpClosestPointsQuery query(pShape, 0.0f);
    hknpBSCustomCollisionFilter customFilter(6, 0x60000);
    query.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
    query.m_filter = &customFilter;
    hknpUniqueBodyIdHitCollector bodyCollector;
    {
        bhkWorldReadLock lock(&arPhysicsWorld);
        reinterpret_cast<const hknpWorld*>(arPhysicsWorld.spWorldNP)->getClosestPoints(query, detectTransf, &bodyCollector);
    }
    const hknpAllHitsCollector& collector = bodyCollector;
    if (collector.m_numHits != 0)
    {
        ActorValueInfo* pSnapTransmitsPower = ActorValue::QInstance().pWORKSHOP_SNAP_TRANSMITS_POWER;
        bool bSnapTransmitsPower = arRefr.GetActorValue(*pSnapTransmitsPower) != 0.0f;
        for (int i = 0; i < collector.m_numHits && !pResult; i++)
        {
            hknpCollisionResult& hit = collector.m_hits[i];
            TESObjectREFR* pFound = TESHavokUtilities::FindBodyIdRef(*arPhysicsWorld.spWorldNP, hit.m_hitBodyInfo);
            if (pFound)
            {
                if (pFound == &arRefr)
                    continue;
                if (bSnapTransmitsPower)
                {
                    ActorValueInfo* pSnapInfo = ActorValue::QInstance().pWORKSHOP_SNAP_TRANSMITS_POWER;
                    if (pFound->GetActorValue(*pSnapInfo) == 0.0f)
                        continue;
                }
                arStatus.status = 1;
                pResult = pFound;
                SnapPointCaptures captures = { &pFound->Get3D()->unknown070, &arConnectPointWS, &arStatus };
                BSFixedString* pParentName = 0;   // Q14: parent-name pointer for the connect-point filter, kept for the bytes (the PDB lists no such local)
                NiAVObject* p3D = pFound->Get3D();
                if (p3D)
                {
                    NiExtraData* pExtra = p3D->GetExtraData(BSConnectPoint_Parents_TagS);
                    if (pExtra)
                    {
                        // Q14: parentNameStr is a function-local static in the source; its guard and exit destructor are spelled out because the symbol map has no names for them.
                        if (!(anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_5a6045c1 & 1))
                        {
                            anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_5a6045c1 |= 1;
                            new (&anonymous_namespace_ForEachConnectPoint_lambda_5a6045c1_parentNameStr) BSFixedString("WorkshopConnectPoints");
                            atexit(atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_5a6045c1);
                        }
                        ConnectPointFilter filter = { &pParentName, &captures };
                        static_cast<ConnectPointsExtraData*>(pExtra)->connectPoints.BSTArray_ForEach_lambda_6406f82a(filter);
                    }
                }
                if (bSnapTransmitsPower && arStatus.status != 2)
                    pResult = 0;
            }
            else
            {
                if (hit.unknown04e == 7)
                    arStatus.status = 3;
            }
        }
    }
    return pResult;
}

} // anonymous namespace
