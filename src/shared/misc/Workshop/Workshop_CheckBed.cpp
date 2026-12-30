#define NIPOINT4_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "hkcdRay.h"
#include "havok_base.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "ActorValue.h"
#include "NiAVObject.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/bhkNPCollisionObject.h"
#include "types/hkRefCountedProperties.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"

extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMIdentityR3;

class TESBoundObject;
class TESFurniture;

class TESObjectCELL {
public:
  bool IsInterior() const { return (sCellFlags & 1) != 0; }
  char pad00[0x40];
  unsigned short sCellFlags;
};


class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  struct MassConfig;
  __forceinline hknpShape(hkReal convexRadius)
      : m_convexRadius(convexRadius), m_properties(0) {
    m_flags = 1;
    m_numShapeKeyBits = 0;
    m_dispatchType = 1;
    m_userData = 0;
  }
  // Two unused virtual slots precede the bounding box query.
  virtual void getType();
  virtual void calcSize();
  virtual void calcAabb(const hkTransformf &transform, hkAabb &aabbOut) const;

  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits;
  hkUint8 m_dispatchType;
  hkReal m_convexRadius;
  hkUlong m_userData;
  hkRefCountedProperties *m_properties;
};

template <class T> struct hkRelArray {
  hkUint16 m_size;
  hkUint16 m_offset;
  T *begin() { return reinterpret_cast<T *>(hkAddByteOffset(this, m_offset)); }
};

class hknpConvexShape : public hknpShape {
public:
  __forceinline hknpConvexShape(int numVertices, hkReal convexRadius) : hknpShape(convexRadius) {
    m_vertices.m_offset = static_cast<hkUint16>(hkGetByteOffset(&m_vertices, this + 1));
    m_vertices.m_size = static_cast<hkUint16>(numVertices);
  }
  __declspec(align(16)) hkRelArray<hkVector4f> m_vertices;
};

class hknpSphereShape : public hknpConvexShape {
public:
  __forceinline hknpSphereShape(const hkVector4f &center, hkReal radius) : hknpConvexShape(4, radius) {
    m_flags = 0x111;
    hkVector4f *vertices = m_vertices.begin();
    vertices[0] = center;
    vertices[1] = center;
    vertices[2] = center;
    vertices[3] = center;
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(0);
    vertices[2].setInt24W(0);
    vertices[3].setInt24W(0);
  }
};

struct hknpShapeInstance {
  hknpShapeInstance() : m_transform(hkTransformf::getIdentity()), m_scale(hkVector4f::getConstant<HK_QUADREAL_1>()) {
    m_shapeTag = 0xffff;
    m_destructionTag = 0xffff;
    m_transform.getColumn(0).setInt24W(0x40);
    hkString::memSet(m_padding, 0, sizeof(m_padding));
  }
  void setShape(const hknpShape *shape);
  void setTransform(const hkTransformf &transform);

  hkTransformf m_transform;
  hkVector4f m_scale;
  hkRefPtr<const hknpShape> m_shape;
  hkUint16 m_shapeTag;
  hkUint16 m_destructionTag;
  hkUint8 m_padding[30];
};

struct hknpCompoundShapeCinfo {
  hknpCompoundShapeCinfo();
  const hknpShapeInstance *m_instances;
  int m_numInstances;
  int m_capacity;
  bool m_isMutable;
  const hknpShape::MassConfig *m_massConfig;
  hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant> *m_instanceIdsOut;
};

class __declspec(align(16)) hknpDynamicCompoundShape : public hknpShape {
public:
  hknpDynamicCompoundShape(const hknpCompoundShapeCinfo &cinfo);
  virtual ~hknpDynamicCompoundShape();
  char m_compoundData[0x98];
  class hknpDynamicCompoundShapeData *m_boundingVolumeData;
};

typedef hkHandle<hkUint16, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;

class hknpCollisionFilter : public hkReferencedObject {
public:
  explicit hknpCollisionFilter(hkUint8 type) : m_type(type) {}
  hkUint8 m_type;
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter {
public:
  hknpBSCustomCollisionFilter()
      : hknpCollisionFilter(4), CollideAgainstLayers(0x37c16777eULL), CustomFilter(0) {}
  hkUlong CollideAgainstLayers;
  unsigned CustomFilter;
  bool IgnoreNoCollisionFlag;
};

struct hknpQueryFilterData {
  hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
  hknpMaterialId m_materialId;
  hkPadSpu<hkUint32> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};

struct hknpCollisionQuery {
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
};

static __forceinline void hkcdRay_setOriginDirection(hkcdRay &ray, const hkVector4f &origin, const hkVector4f &direction,
                                                     const hkSimdFloat32 &fraction) {
  hkVector4f dir;
  dir.setXYZ_W(direction, fraction);
  dir.zeroIfTrue(dir.equalZero());

  hkVector4f invDir;
  invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
  invDir.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
  ray.m_direction = dir;
  ray.m_invDirection = invDir;
  ray.m_origin = origin;
}

static __forceinline void hkcdRay_setEndPoints(hkcdRay &ray, const hkVector4f &start, const hkVector4f &end,
                                               const hkSimdFloat32 &fraction) {
  hkVector4f direction;
  direction.setSub(end, start);
  hkcdRay_setOriginDirection(ray, start, direction, fraction);
}

class hknpBody;

struct hknpShapeCastQuery : hknpCollisionQuery {
  hknpShapeCastQuery(const hknpShape *shape, const hkVector4f &castStartPosition, const hkVector4f &castEndPosition)
      : m_shape(shape), m_accuracy(0.001f), m_body(0) {
    m_startTolerance = 0.0f;
    m_hitTolerance = 0.0f;
    hkcdRay_setEndPoints(m_ray, castStartPosition, castEndPosition, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
  }
  hkPadSpu<const hknpShape *> m_shape;
  hkcdRay m_ray;
  hkPadSpu<hkReal> m_accuracy;
  hkPadSpu<hkReal> m_startTolerance;
  hkPadSpu<hkReal> m_hitTolerance;
  hkPadSpu<const hknpBody *> m_body;
};

struct __declspec(align(16)) hknpCollisionResult {
  char m_data[0x60];
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  int m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  virtual ~hknpAllHitsCollector() {
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    m_hits.clear();
  }
  hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

class hknpWorld {};
class hknpBSWorld : public hknpWorld {};

// The world is the receiver, followed by the cast, rotation and two collectors.
extern void hknpWorld_castShape(const hknpWorld *self, const hknpShapeCastQuery &query, const hkRotationf &queryShapeOrientation,
                          hknpCollisionQueryCollector *collector,
                          hknpCollisionQueryCollector *startCollector);   // hknpWorld::castShape
// Each lock operation takes the world as its sole argument.
extern void hknpBSWorld_markForRead(const hknpBSWorld *self);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *self);   // hknpBSWorld::unmarkForRead
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *self);   // hknpBSWorld::unmarkForWrite

template <typename T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      hkArray<T>::clear();
    hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
  }
  T *m_localMemory;
  int m_initialCapacity;
};


template <class T, class Alloc, unsigned N> class BSTObjectArena : public Alloc {
public:
  struct Page {
    char Buffer[sizeof(T) * N];
    Page *pNext;
  };
  class iterator {
  public:
    iterator(char *apPos, Page *apPage) : pPos(apPos), pPage(apPage) {}
    T &operator*() const { return *reinterpret_cast<T *>(pPos); }
    bool operator!=(const iterator &aRhs) const { return pPos != aRhs.pPos; }
    iterator &operator++() {
      pPos += sizeof(T);
      if (pPos >= reinterpret_cast<char *>(&pPage->pNext)) {
        pPage = pPage->pNext;
        if (pPage)
          pPos = pPage->Buffer;
      }
      return *this;
    }
    char *pPos;
    Page *pPage;
  };

  BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
  ~BSTObjectArena();

  iterator begin() { return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? pCurrHeadPos : 0, pHead); }
  iterator end() {
    char *pPos = pCurrAddPos;
    if (pCurr && pPos >= reinterpret_cast<char *>(&pCurr->pNext)) {
      Page *pNext = pCurr->pNext;
      if (pNext)
        pPos = reinterpret_cast<char *>(pNext);
    }
    return iterator(pPos, 0);
  }

  Page *pHead;
  Page **ppTail;
  Page *pCurr;
  Page *pAvail;
  char *pCurrAddPos;
  char *pCurrHeadPos;
  unsigned int Size;
};

template <class T> struct BSTScrapSet {
  ~BSTScrapSet();
  char tree[0x20];
};
// The tree destructor receives the address of the set as its only argument.
extern void BSTBTreePolicy_dtor_uint_BSTScrapSet(BSTScrapSet<unsigned> *self);
template <> __forceinline BSTScrapSet<unsigned>::~BSTScrapSet() { BSTBTreePolicy_dtor_uint_BSTScrapSet(this); }

class bhkWorld {
public:
  char pad00[0x60];
  hkRefPtr<hknpBSWorld> spWorldNP;
};

struct TESObjectREFRSlots {
  void *slots0to139[140];
  NiAVObject *(*Get3D)(const TESObjectREFR *);
};
static inline NiAVObject *Get3D(const TESObjectREFR &arRef) {
  return (*reinterpret_cast<const TESObjectREFRSlots *const *>(&arRef))->Get3D(&arRef);
}

// Each member call passes its receiver first. GetTransform writes to the second argument.
extern bhkWorld *TESObjectCELL_GetbhkWorld(const TESObjectCELL *self);                 // TESObjectCELL::GetbhkWorld
extern bool TESObjectREFR_IsFurniture(const TESObjectREFR *self);                      // TESObjectREFR::IsFurniture
extern TESBoundObject *TESObjectREFR_GetOriginalObjectReference(const TESObjectREFR *self);           // TESObjectREFR::GetOriginalObjectReference
extern bool TESFurniture_CanSleepOn(const TESFurniture *self);                       // TESFurniture::CanSleepOn
extern const hknpShape *bhkNPCollisionObject_GetShape(const bhkNPCollisionObject *self);   // bhkNPCollisionObject::GetShape
extern bool hkAabb_isValid(const hkAabb *self);                             // hkAabb::isValid
extern void TESObjectREFR_GetTransform(const TESObjectREFR *self, NiTransform &arOutTransform);   // TESObjectREFR::GetTransform

typedef BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32> bhkNPCollisionObjectArena;
// The second argument points to the arena filled by the traversal.
extern void bhkUtilFunctions_GatherNPCollisionObjects(NiAVObject *apObject, bhkNPCollisionObjectArena &arColObjA);   // bhkUtilFunctions::GatherNPCollisionObjects

static inline TESBoundObject *GetObjectReference(const TESObjectREFR &arRef) {
  const TESObjectREFR *pActor = arRef.cFormType == 0x41 ? &arRef : 0;
  return pActor ? TESObjectREFR_GetOriginalObjectReference(&arRef) : arRef.data.pObjectReference;
}

extern float fBS2HkScaleSC_Workshop;        // game units to Havok units
extern __m128 vBS2HkScaleSC_Workshop;       // the same scale as a vector
extern const float fHk2BSScaleSC_Workshop;  // Havok units to game units
extern const float Workshop_fWorkshopShelterCheckHeight_uValue_str;
extern unsigned hknpBSCustomCollisionFilter_QueryFilterValueSC;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

static __forceinline void NiTransformToHk(const NiTransform &arTransform, hkTransformf &arOut) {
  const __m128 mask = DirectX_g_XMMask3;
  arOut.getColumn(0).m_quad = _mm_and_ps(_mm_load_ps(arTransform.m_Rotate.m_pEntry[0].m_pt), mask);
  arOut.getColumn(1).m_quad = _mm_and_ps(_mm_load_ps(arTransform.m_Rotate.m_pEntry[1].m_pt), mask);
  arOut.getColumn(2).m_quad = _mm_and_ps(_mm_load_ps(arTransform.m_Rotate.m_pEntry[2].m_pt), mask);
  hkVector4f translation;
  translation.m_quad = _mm_castsi128_ps(
      _mm_or_si128(_mm_castps_si128(_mm_mul_ps(_mm_load_ps(&arTransform.m_Translate.x), vBS2HkScaleSC_Workshop)),
                   _mm_castps_si128(DirectX_g_XMIdentityR3)));
  arOut.setTranslation(translation);
}

static __forceinline void SetXYZ(hkVector4f &arOut, float afX, float afY, float afZ) {
  arOut(0) = afX;
  arOut(1) = afY;
  arOut(2) = afZ;
  arOut(3) = 0.0f;
}

class bhkWorldReadGuard {
public:
  explicit bhkWorldReadGuard(hknpBSWorld *apWorld) : pWorld(apWorld), eMode(0) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      hknpBSWorld_markForRead(pWorld);
    } else {
      pWorld = 0;
      eMode = 2;
    }
  }
  ~bhkWorldReadGuard() {
    if (pWorld) {
      if (eMode == 0)
        hknpBSWorld_unmarkForRead(pWorld);
      else
        hknpBSWorld_unmarkForWrite(pWorld);
    }
  }
  hknpBSWorld *pWorld;
  int eMode;
};

namespace Workshop {

class hknpCheckShelterHitsCollector : public hknpAllHitsCollector {
public:
  hknpCheckShelterHitsCollector();
  BSTScrapSet<unsigned> HitBodies;
};

static __forceinline float GetSphereLocations(const hkAabb &aabb, const hkVector4f &aabbExt, float fHalfX,
                                               float fHalfY, hkVector4f (&sphereLocations)[4]) {
  float fRadius = (fHalfX < fHalfY ? fHalfX : fHalfY) * 0.5f;

  SetXYZ(sphereLocations[0], aabb.m_min(0) + fHalfX, aabb.m_min(1) + fHalfY, fRadius + aabbExt(2));
  SetXYZ(sphereLocations[1], aabb.m_max(0) - fHalfX, aabb.m_min(1) + fHalfY, fRadius + aabbExt(2));
  SetXYZ(sphereLocations[2], aabb.m_min(0) + fHalfX, aabb.m_max(1) - fHalfY, fRadius + aabbExt(2));
  SetXYZ(sphereLocations[3], aabb.m_max(0) - fHalfX, aabb.m_max(1) - fHalfY, fRadius + aabbExt(2));
  return fRadius;
}

// src: PC_PDB_2019 0x140210d50
void CheckBed(TESObjectREFR &arPossibleBed) {
  TESObjectCELL *pCell = arPossibleBed.pParentCell;
  if (!pCell)
    return;
  bhkWorld *pWorld = TESObjectCELL_GetbhkWorld(pCell);
  if (!pWorld)
    return;
  hknpBSWorld *pWorldNP = pWorld->spWorldNP.val();
  if (!pWorldNP)
    return;
  NiAVObject *p3D = Get3D(arPossibleBed);
  if (!p3D || !TESObjectREFR_IsFurniture(&arPossibleBed))
    return;
  TESFurniture *pFurniture = reinterpret_cast<TESFurniture *>(GetObjectReference(arPossibleBed));
  if (!pFurniture || !TESFurniture_CanSleepOn(pFurniture))
    return;

  TESObjectCELL *pParentCell = arPossibleBed.pParentCell;
  bool bSheltered = pParentCell ? pParentCell->IsInterior() : false;
  if (!bSheltered) {
    bhkNPCollisionObjectArena bodyA;
    bhkUtilFunctions_GatherNPCollisionObjects(p3D, bodyA);
    for (bhkNPCollisionObjectArena::iterator it = bodyA.begin(), end = bodyA.end(); it != end; ++it) {
      bhkNPCollisionObject *pColObj = *it;
      const hknpShape *pShape = pColObj ? bhkNPCollisionObject_GetShape(pColObj) : 0;
      if (pShape) {
        hkAabb aabb;
        pShape->calcAabb(hkTransformf::getIdentity(), aabb);
        if (hkAabb_isValid(&aabb)) {
          hkVector4f aabbExt;
          aabbExt.setSub(aabb.m_max, aabb.m_min);
          float fHalfX = aabbExt(0) * 0.5f;
          float fHalfY = aabbExt.getComponent<1>().getReal() * 0.5f;
          hkVector4f sphereLocations[4];
          float fRadius = GetSphereLocations(aabb, aabbExt, fHalfX, fHalfY, sphereLocations);

          __declspec(align(16)) char shapeBuffer[0x100];
          hknpSphereShape *pSphere = new (shapeBuffer) hknpSphereShape(hkVector4f::getZero(), fRadius);
          pSphere->setMemorySizeAndFlags(0);

          hkLocalArray<hknpShapeInstance> shapeInstanceA(4);
          for (hkVector4f location : sphereLocations) {
            hknpShapeInstance &instance = shapeInstanceA.expandOne();
            instance.setShape(pSphere);
            hkTransformf instanceTransf(hkRotationf::getIdentity(), location);
            instance.setTransform(instanceTransf);
          }

          if (shapeInstanceA.getSize()) {
            hknpCompoundShapeCinfo csInfo;
            csInfo.m_instances = shapeInstanceA.begin();
            csInfo.m_numInstances = shapeInstanceA.getSize();
            csInfo.m_capacity = shapeInstanceA.getSize();
            hknpDynamicCompoundShape compoundShape(csInfo);

            NiTransform bedTransform;
            bedTransform.m_fScale = 1.0f;
            TESObjectREFR_GetTransform(&arPossibleBed, bedTransform);
            NiTransform queryTransf;
            queryTransf.m_fScale = 1.0f;
            NiPoint3 bottom = bedTransform.m_Translate;
            bottom.z += fHk2BSScaleSC_Workshop * aabbExt(2);
            NiPoint3 top = bottom;
            top.z += Workshop_fWorkshopShelterCheckHeight_uValue_str;
            hkVector4f bottomHK;
            bottomHK(0) = bottom.x * fBS2HkScaleSC_Workshop;
            bottomHK(1) = bottom.y * fBS2HkScaleSC_Workshop;
            bottomHK(2) = bottom.z * fBS2HkScaleSC_Workshop;
            bottomHK(3) = 0.0f;
            queryTransf.m_Translate = top;
            queryTransf.m_Rotate.m_pEntry[0] = bedTransform.m_Rotate.m_pEntry[0];
            queryTransf.m_Rotate.m_pEntry[1] = bedTransform.m_Rotate.m_pEntry[1];
            queryTransf.m_Rotate.m_pEntry[2] = bedTransform.m_Rotate.m_pEntry[2];
            hkTransformf queryTransfHK;
            NiTransformToHk(queryTransf, queryTransfHK);

            hknpShapeCastQuery query(&compoundShape, bottomHK, queryTransfHK.getTranslation());
            hknpBSCustomCollisionFilter customFilter;
            customFilter.CollideAgainstLayers = 2;
            query.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
            query.m_filter = &customFilter;
            customFilter.IgnoreNoCollisionFlag = false;
            customFilter.CustomFilter = 6 << 16;

            hknpCheckShelterHitsCollector collector;
            hkRotationf rot = queryTransfHK.getRotation();
            {
              bhkWorldReadGuard readGuard(pWorldNP);
              hknpWorld_castShape(pWorldNP, query, rot, &collector, 0);
            }
            bSheltered = collector.m_hits.getSize() >= 3;
          }
        }
        break;
      }
    }
  }

  if (bSheltered) {
    ActorValueInfo *bed = ActorValue::QInstance().pRESOURCE_BED;
    arPossibleBed.RestoreActorValue(*bed, 1000.0f);
  } else {
    ActorValueInfo *current = ActorValue::QInstance().pRESOURCE_BED;
    ActorValueInfo *base = ActorValue::QInstance().pRESOURCE_BED;
    if (arPossibleBed.GetActorValue(*current) == arPossibleBed.GetBaseActorValue(*base)) {
      ActorValueInfo *bed = ActorValue::QInstance().pRESOURCE_BED;
      arPossibleBed.ModActorValue(AVM_DAMAGE, *bed, -1.0f);
    }
  }
}
}
