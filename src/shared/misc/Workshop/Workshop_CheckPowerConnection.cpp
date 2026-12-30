#define NIPOINT3COPY_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include <new>
#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"

#include "havok_base.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "Workshop_ExtraData.h"
#include "types/hkRefCountedProperties.h"
#include "enums/EXTRA_FLAGS_ENUM.h"

typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;
class hknpCollisionFilter;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};
class hknpShape : public hkReferencedObject {
public:
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  hkReal m_convexRadius;
  hkUlong m_userData;
  hkRefCountedProperties* m_properties;
  hknpShape(hkUint8 dispatchType, float radius) : m_convexRadius(radius), m_properties(0) {
    m_flags = 1;
    m_numShapeKeyBits = 0;
    m_dispatchType = dispatchType;
    m_userData = 0;
  }
};
template <class T> struct hkRelArray {
  hkUint16 m_size, m_offset;
  T *begin() { return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset); }
};
class hknpConvexShape : public hknpShape {
public:
  __declspec(align(16)) hkRelArray<hkVector4f> m_vertices;
  hknpConvexShape(int numVertices, float radius) : hknpShape(1, radius) {
    m_vertices.m_offset = 16;
    m_vertices.m_size = static_cast<hkUint16>(numVertices);
  }
  hkVector4f *getVertices() { return m_vertices.begin(); }
};
class hknpSphereShape : public hknpConvexShape {
public:
  hknpSphereShape(const hkVector4f &center, float radius) : hknpConvexShape(4, radius) {
    m_flags = 0x111;
    hkVector4f *v = getVertices();
    v[0] = center;
    v[1] = center;
    v[2] = center;
    v[3] = center;
    v[0].setInt24W(0);
    v[1].setInt24W(0);
    v[2].setInt24W(0);
    v[3].setInt24W(0);
  }
  static __forceinline hknpSphereShape *createInPlace(const hkVector4f &center, float radius, void *buffer) {
    hknpSphereShape *sphere = new (buffer) hknpSphereShape(center, radius);
    sphere->setMemorySizeAndFlags(0);
    return sphere;
  }
};
class hknpCollisionFilter : public hkReferencedObject {
public:
  unsigned char m_type;
};
class hknpBSCustomCollisionFilter : public hknpCollisionFilter {
public:
  hkUlong CollideAgainstLayers;
  unsigned CustomFilter;
  bool IgnoreNoCollisionFlag;
  hknpBSCustomCollisionFilter() : CollideAgainstLayers(0x37c16777eULL), CustomFilter(0) { m_type = 4; }
};

class hknpBody;
struct hknpClosestPointsQuery : hknpCollisionQuery {
  const hknpShape *m_shape;
  float m_maxDistance;
  const hknpBody* m_body;
  hknpClosestPointsQuery(const hknpShape *shape) : m_shape(shape), m_maxDistance(0), m_body(0) {}
};
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
  typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> Base;
  hknpBodyId() {}
  explicit hknpBodyId(unsigned v) : Base(v) {}
  static hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }
};
struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  unsigned m_hitResult;
  hknpBodyId getHitBodyId() const { return m_hitBodyInfo.m_bodyId; }
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId = m_queryBodyInfo.m_shapeMaterialId.invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
    m_hitResult = 0;
  }
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  virtual void reset() = 0;
  virtual void addHit(const hknpCollisionResult &) = 0;
  virtual bool hasHit() const = 0;
  virtual int getNumHits() const = 0;
  virtual const hknpCollisionResult *getHits() const = 0;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  void addHit(const hknpCollisionResult &);
  bool hasHit() const { return m_hits.getSize() != 0; }
  int getNumHits() const { return m_hits.getSize(); }
  const hknpCollisionResult *getHits() const { return m_hits.begin(); }
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  __forceinline hknpAllHitsCollector() { reset(); }
  ~hknpAllHitsCollector() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
  }
};
class hknpWorld;
class hknpBSWorld;
// Each access check passes the world as its only argument.
extern void hknpBSWorld_markForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);

// The world precedes the query, transform and collector.
extern void hknpWorld_getClosestPoints(const hknpWorld *, const hknpClosestPointsQuery &, const hkTransformf &,
                          hknpCollisionQueryCollector *);
class hknpWorld : public hkReferencedObject {};
class hknpBSWorld : public hknpWorld {};
class bhkWorld {
public:
  char worldState[96];
  hkRefPtr<hknpBSWorld> spWorldNP;
};

extern const hkQuadReal vBS2HkScaleSC_Workshop, DirectX_g_XMMask3, DirectX_g_XMIdentityR3;
extern unsigned hknpBSCustomCollisionFilter_QueryFilterValueSC;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
class bhkWorldReadGuard {
  hknpBSWorld *world;
  int mode;

public:
  explicit bhkWorldReadGuard(hknpBSWorld *w) : world(w), mode(0) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      hknpBSWorld_markForRead(world);
    } else {
      world = 0;
      mode = 2;
    }
  }
  ~bhkWorldReadGuard() {
    if (world) {
      if (mode == 0)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};

extern const NiTransform NiTransform_IDENTITY;
// The cell and reference methods take the receiver in the first argument slot.
extern bhkWorld *TESObjectCELL_GetbhkWorld(const TESObjectCELL *);
extern void SplineUtils_GetSplineSnapPointLocation(const TESObjectREFR &, unsigned, NiPoint3 &);
extern TESObjectREFR *TESHavokUtilities_FindBodyIdRef(const hknpBSWorld &, hknpBodyId);
extern bool TESObjectREFR_IsSpline(const TESObjectREFR *);
extern bool ExtraDataList_IsPowerLink(const ExtraDataList *, unsigned);
extern void ExtraDataList_AddPowerLink(ExtraDataList *, TESObjectREFR &, unsigned);
// The flag is passed as a 32-bit enum before the boolean.
extern void ExtraDataList_SetExtraFlag(ExtraDataList *, int, bool);
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup takes the mutable handle and output by reference with no receiver.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned bits = aHandle.iBits;
  if (bits) {
    const unsigned index = bits & 0x1fffff;
    const unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(entry.spPointer));
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

class RefrPointer : public NiPointer<TESObjectREFR> {
public:
  explicit RefrPointer(RefHandle &handle) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, *this); }
};
extern const RefHandle BSUntypedPointerHandle_21_5_hNull;
struct PowerLinkEndpoints {
  RefHandle *hendpoint1;
  unsigned *linkType1;
  RefHandle *hendpoint2;
  unsigned *linkType2;
};
// The visitor receives four references in capture order.
extern void ExtraDataList_ForEachPowerLink_lambda_f072903c(ExtraDataList *, PowerLinkEndpoints &);

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~BSScrapArray() {
    T *p = static_cast<T *>(data);
    if (p) {
      unsigned n = size;
      for (unsigned i = 0; i < n; ++i)
        p[i].~T();
      Deallocate();
      size = 0;
    }
  }
  T GetAt(unsigned i) { return static_cast<T *>(data)[i]; }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
  unsigned Find(const T &item) {
    unsigned found = ~0u;
    unsigned i = 0;
    if (i < size) {
      T *cursor = static_cast<T *>(data);
      do {
        if (found != ~0u)
          break;
        if (*cursor == item)
          found = i;
        ++cursor;
      } while (++i < size);
    }
    return found;
  }
  void Push(const T &item) {
    unsigned i = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
    if (i != ~0u)
      new (&(*this)[i]) T(item);
  }
};

namespace Workshop {
// src: PC_PDB_2019 0x14020da30
void CheckPowerConnection(ExtraData &arExtra, TESObjectREFR &arConnection) {
  if (!arConnection.pParentCell)
    return;
  bhkWorld *physics = TESObjectCELL_GetbhkWorld(arConnection.pParentCell);
  if (!physics || !physics->spWorldNP)
    return;
  hknpBSWorld *world = physics->spWorldNP;
  __declspec(align(16)) char shapeBuffer[256];
  hknpSphereShape *sphere = hknpSphereShape::createInPlace(hkVector4f::getZero(), 0.1f, shapeBuffer);
  hknpAllHitsCollector collector;
  hknpClosestPointsQuery query(sphere);
  hknpBSCustomCollisionFilter customFilter;
  customFilter.CollideAgainstLayers = 2;
  query.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
  query.m_filter = &customFilter;
  customFilter.IgnoreNoCollisionFlag = false;
  customFilter.CustomFilter = 6 << 16;
  BSScrapArray<TESObjectREFR *> wiresToLinkA;
  for (unsigned type = 0; type < 3; ++type) {
    NiPoint3 wireSnapPoint;
    SplineUtils_GetSplineSnapPointLocation(arConnection, type, wireSnapPoint);
    NiTransform ksnapPointTransform;
    ksnapPointTransform.m_fScale = 1.0f;
    ksnapPointTransform.m_Rotate = NiTransform_IDENTITY.m_Rotate;
    _mm_store_ps(&ksnapPointTransform.m_Translate.x, _mm_load_ps(&NiTransform_IDENTITY.m_Translate.x));

    ksnapPointTransform.m_Translate = wireSnapPoint;
    hkTransformf kqueryTransformHK;
    kqueryTransformHK.getRotation().getColumn(0).m_quad =
        _mm_and_ps(_mm_load_ps(ksnapPointTransform.m_Rotate.m_pEntry[0].m_pt), DirectX_g_XMMask3);
    kqueryTransformHK.getRotation().getColumn(1).m_quad =
        _mm_and_ps(_mm_load_ps(ksnapPointTransform.m_Rotate.m_pEntry[1].m_pt), DirectX_g_XMMask3);
    kqueryTransformHK.getRotation().getColumn(2).m_quad =
        _mm_and_ps(_mm_load_ps(ksnapPointTransform.m_Rotate.m_pEntry[2].m_pt), DirectX_g_XMMask3);
    _mm_store_si128(reinterpret_cast<__m128i *>(&kqueryTransformHK.getTranslation()),
                    _mm_or_si128(_mm_castps_si128(_mm_mul_ps(_mm_load_ps(&ksnapPointTransform.m_Translate.x),
                                                             vBS2HkScaleSC_Workshop)),
                                 _mm_castps_si128(DirectX_g_XMIdentityR3)));
    {
      bhkWorldReadGuard read(world);
      hknpWorld_getClosestPoints(world, query, kqueryTransformHK, &collector);
    }

    for (int i = 0; i < collector.getNumHits(); ++i) {
      TESObjectREFR *pwire = TESHavokUtilities_FindBodyIdRef(*world, collector.getHits()[i].getHitBodyId());
      if (pwire && TESObjectREFR_IsSpline(pwire) && !ExtraDataList_IsPowerLink(arConnection.spExtraList.pPtr, pwire->iFormID) &&
          wiresToLinkA.Find(pwire) == ~0u)
        wiresToLinkA.Push(pwire);
    }
  }
  for (unsigned i = 0; i < wiresToLinkA.size; ++i) {
    TESObjectREFR *const &pwire = wiresToLinkA.GetAt(i);
    RefHandle hsplineAttachPoint2 = BSUntypedPointerHandle_21_5_hNull;
    RefHandle hsplineAttachPoint1 = BSUntypedPointerHandle_21_5_hNull;
    unsigned linkType1 = 0;
    unsigned linkType2 = 0;
    PowerLinkEndpoints visit;
    visit.hendpoint1 = &hsplineAttachPoint1;
    ExtraDataList *links = pwire->spExtraList.pPtr;
    visit.linkType1 = &linkType1;
    visit.hendpoint2 = &hsplineAttachPoint2;
    visit.linkType2 = &linkType2;
    ExtraDataList_ForEachPowerLink_lambda_f072903c(links, visit);
    RefrPointer spendPoint1(hsplineAttachPoint1);
    RefrPointer spendPoint2(hsplineAttachPoint2);
    TESObjectREFR *first = spendPoint1;
    if (first && first->iFormID == arConnection.iFormID &&
        !ExtraDataList_IsPowerLink(arConnection.spExtraList.pPtr, pwire->iFormID)) {
      ExtraDataList_AddPowerLink(arConnection.spExtraList.pPtr, *pwire, 0);
      arConnection.AddChange(0x200);
    }
    TESObjectREFR *second = spendPoint2;
    if (second && second->iFormID == arConnection.iFormID &&
        !ExtraDataList_IsPowerLink(arConnection.spExtraList.pPtr, pwire->iFormID)) {
      ExtraDataList_AddPowerLink(arConnection.spExtraList.pPtr, *pwire, 0);
      arConnection.AddChange(0x200);
    }
    if (second && second->iFormID != arConnection.iFormID)
      arExtra.AddConnection(arConnection, *second, pwire);
    else if (first && first->iFormID != arConnection.iFormID)
      arExtra.AddConnection(arConnection, *first, pwire);
  }
  ExtraDataList_SetExtraFlag(arConnection.spExtraList.pPtr, EXTRA_FLAG_POWER_CONNECTOR_FIXED, true);
  arConnection.AddChange(static_cast<int>(0x80000000u));
}
}
