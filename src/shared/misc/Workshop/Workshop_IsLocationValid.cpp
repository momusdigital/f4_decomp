#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include <float.h>
#include "NiAVObject.h"
#include "shared/TESDataHandler.h"
#include "types/BGSMaterialType.h"
#include "types/LOADED_REF_DATA.h"
#include "types/TESObjectCELL.h"
#include "types/TESObjectLAND.h"
#include "types/TESLandTexture.h"
#include "types/BGSDefaultObject.h"
#include "types/TESWaterForm.h"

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

class hknpWorld {};

class hknpBSWorld : public hknpWorld {};

class bhkWorld {
public:
  char state[0x60];
  hknpBSWorld *spWorldNP;
};

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
namespace hkTrait {
template <> struct IsPodType<hknpBodyId> {
  typedef TypeIsPod type;
};
} // namespace hkTrait
static __forceinline void SetXYZ(hkVector4f &arOut, float afX, float afY, float afZ) {
  arOut(0) = afX;
  arOut(1) = afY;
  arOut(2) = afZ;
  arOut(3) = 0.0f;
}
struct hknpAabbQuery : public hknpCollisionQuery {
  hkAabb m_aabb;
};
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




class TESWorldSpace;
class TES {
public:
  char worldData[0x58];
  TESObjectCELL *interiorCell;
};

class hknpShape;
class hknpBody {
public:
  char state[0x48];
  const hknpShape *m_shape;
};

class CFilter {
public:
  unsigned value;
  CFilter(unsigned mask) : value(mask) {}
};

class __declspec(align(16)) bhkPickData {
public:
  char castState[0xa8];
  unsigned hitShapeKey;
  char hitState[0x1c];
  hkUlong CustomCollideLayers;
  char collectorState[16];
  bhkPickData(CFilter, const NiPoint3 &, const NiPoint3 &);
  ~bhkPickData();
};

struct COORD_DATA {
  char coordData[0x18];
  unsigned char block;
  char samples[0x23];
  unsigned short vertexIndex;
  char textureData[0x12];
};

extern BGSDefaultObject Workshop_MaterialTypeTerrain;
extern TES *tes_2;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern Actor *pPlayer_2;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup takes the mutable handle and output by reference with no receiver.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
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

extern ObjectRefHandle Workshop_hCurrentWorkshop, Workshop_hPlacementItem;
extern unsigned hknpBSCustomCollisionFilter_QueryFilterValueSC;
extern unsigned char Workshop_InternalPlacementStatus;
extern bool Workshop_kLastGroundInfo_SinkValid, Workshop_bCurrentItemFloating, Workshop_bCurrentItemIntersecting, Workshop_bAllAttachedSplinesValid;
extern float fBS2HkScaleSC_Workshop, Workshop_CurrentPlacementItemData_SinkDepth;
extern NiPoint3 NiPoint3_UNIT_ALL;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern bool Workshop_IsReferenceWithinBuildableArea(class TESObjectREFR const &arWorkshop, class TESObjectREFR const &arRef);
extern class TESObjectCELL *TES_GetCellForPoint(TES *self, class NiPoint3 aLocation);
extern int Workshop_GetPlacementRestrictions(class TESObjectREFR const &arRef);
extern float TESObjectREFR_GetRelevantWaterHeight(TESObjectREFR const *self);
extern bool TESObjectCELL_GetWaterHeight(TESObjectCELL *self, class NiPoint3 const &arPos, float &arHeight,
                          ObjectRefHandle *aphOutWaterRef);
extern class bhkWorld *TESObjectCELL_GetbhkWorld(TESObjectCELL const *self);
extern void hknpBSWorld_markForRead(hknpBSWorld const *self);
extern void hknpWorld_queryAabb(hknpWorld const *self, struct hknpAabbQuery const &query,
                          hkArray<hknpBodyId> &hitsOut);
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const *self);
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const *self);
extern class NiAVObject *bhkUtilFunctions_GetAVObjectFromBodyID(class hknpBSWorld const &arWorld, struct hknpBodyId aBodyId);
extern class TESObjectREFR *TESObjectREFR_FindReferenceFor3D(class NiAVObject *apAVObjectIn);
extern class TESWorldSpace *TES_GetWorldSpace(TES const *self);
extern class TESObjectCELL *TESDataHandler_GetCellFromWorldCoord(TESDataHandler *self, float afX, float afY,
                                          class TESWorldSpace *apWorldSpace, bool abCreateCell);
extern float Actor_IsPointDeepUnderWater(Actor const *self, class NiPoint3 const &arPoint, class TESObjectCELL *apCell,
                           ObjectRefHandle *aphOutWaterHandle);
extern unsigned int Workshop_GetDefaultWaterMaterialID();
extern class NiAVObject *TES_Pick(TES *self, class bhkPickData &arResult);
extern bool bhkPickData_HasHit(bhkPickData const *self);
extern class hknpBody const *bhkPickData_GetBody(bhkPickData const *self);
extern unsigned int bhkUtilFunctions_GetMaterialForShape(class hknpShape const *apShape, unsigned int aKey);
extern class TESObjectLAND *TESObjectCELL_GetLand(TESObjectCELL *self);
extern bool TESObjectLAND_GetCoordData(TESObjectLAND const *self, struct COORD_DATA *cdata, class NiPoint3 const &coord,
                          unsigned int auiFlags);
extern class TESLandTexture *TESObjectLAND_GetMainTexture_uchar(TESObjectLAND *self, unsigned char acBlock,
                                           unsigned short asVertIndex);
extern unsigned int TESLandTexture_GetHavokMaterialType(TESLandTexture const *self);
extern bool Workshop_IsMatchingMaterial(unsigned int aeMaterial, class BGSDefaultObject const &arMaterialObject);
extern bool TESObjectREFR_IsSpline(TESObjectREFR const *self);

struct WorldReadLock {
  int mode;
  hknpBSWorld *world;
  WorldReadLock(bhkWorld *owner) : mode(0), world(0) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      if (owner) {
        world = owner->spWorldNP;
        if (world)
          hknpBSWorld_markForRead(world);
      }
    } else
      mode = 2;
  }
  __forceinline ~WorldReadLock() {
    if (world) {
      if (mode == 0)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};

static __forceinline unsigned GetPlacementMaterial(const NiPoint3 &pos) {
  TESObjectCELL *ground = tes_2->interiorCell;
  bool interior = ground != 0;
  if (!interior) {
    TESDataHandler *handler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    ground = TESDataHandler_GetCellFromWorldCoord(handler, pos.x, pos.y, TES_GetWorldSpace(tes_2), false);
  }

  unsigned material = 0;
  if (!ground)
    return 0;
  if (Actor_IsPointDeepUnderWater(pPlayer_2, pos, ground, 0) > 0.0f) {
    LOADED_REF_DATA *loaded = pPlayer_2->pLoadedData;
    material = loaded && loaded->pCurrentWaterType && loaded->pCurrentWaterType->pMaterialType
                   ? loaded->pCurrentWaterType->pMaterialType->uiMaterialID
                   : Workshop_GetDefaultWaterMaterialID();
  }
  bool hitWithoutMaterial = false;
  if (!material) {
    {
      NiPoint3 kfrom(pos.x, pos.y, pos.z + 128.f), kto(pos.x, pos.y, pos.z - 256.f);
      CFilter filter(0x60000);
      bhkPickData pd(filter, kfrom, kto);
      pd.CustomCollideLayers = 0x2220e;
      if (TES_Pick(tes_2, pd) && bhkPickData_HasHit(&pd)) {
        material = bhkUtilFunctions_GetMaterialForShape(bhkPickData_GetBody(&pd)->m_shape, pd.hitShapeKey);
        hitWithoutMaterial = !material;
      }
    }
    if (hitWithoutMaterial)
      return 0;
  }
  if (!material && !interior && TESObjectCELL_GetLand(ground)) {
    COORD_DATA cdata;
    TESObjectLAND_GetCoordData(TESObjectCELL_GetLand(ground), &cdata, pos, 1);
    TESLandTexture *texture = TESObjectLAND_GetMainTexture_uchar(TESObjectCELL_GetLand(ground), cdata.block, cdata.vertexIndex);
    if (texture)
      material = TESLandTexture_GetHavokMaterialType(texture);
  }

  return material;
}

namespace Workshop {
bool IsLocationValid(const TESObjectREFR *);
}

// src: PC_PDB_2019 0x140208cc0
bool Workshop::IsLocationValid(const TESObjectREFR *apRefr) {
  bool valid = false;
  if (apRefr) {
    const NiPoint3 &pos = apRefr->data.Location;
    NiPointer<TESObjectREFR> spworkshop;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hCurrentWorkshop, spworkshop);
    if (spworkshop) {
      valid = Workshop_IsReferenceWithinBuildableArea(*spworkshop, *apRefr);
      Workshop_InternalPlacementStatus = valid ? Workshop_InternalPlacementStatus : 7;
      TESObjectCELL *cell = TES_GetCellForPoint(tes_2, pos);
      if (valid && cell) {
        int restriction = Workshop_GetPlacementRestrictions(*apRefr);
        if (restriction != 3) {
          if (restriction != 2) {
            float fheight = TESObjectREFR_GetRelevantWaterHeight(apRefr);
            valid = fheight > -FLT_MAX;
            if (!valid)
              valid = TESObjectCELL_GetWaterHeight(cell, pos, fheight, 0);
            if (valid) {
              if (fheight > -FLT_MAX) {
                if (restriction == 1)
                  valid = pos.z <= fheight;
                else
                  valid = pos.z > fheight;
              }
            }
            if (!valid) {
              if (pos.z > fheight) {
                bhkWorld *world = TESObjectCELL_GetbhkWorld(cell);
                hkAabb aabb;
                NiPoint3 low(pos);
                low -= NiPoint3_UNIT_ALL;
                NiPoint3 high = pos + NiPoint3_UNIT_ALL;
                float scale = fBS2HkScaleSC_Workshop;
                low = low * scale;
                SetXYZ(aabb.m_min, low.x, low.y, low.z);
                high = high * scale;
                SetXYZ(aabb.m_max, high.x, high.y, high.z);
                hknpAabbQuery query;
                query.m_aabb = aabb;
                hkLocalArray<hknpBodyId> hitsA(5);
                hknpBSCustomCollisionFilter customFilter;
                customFilter.CollideAgainstLayers = 0x800;
                query.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
                query.m_filter = &customFilter;
                customFilter.IgnoreNoCollisionFlag = false;
                customFilter.CustomFilter = 0x60000;
                {
                  WorldReadLock lock(world);
                  hknpWorld_queryAabb(world->spWorldNP, query, hitsA);
                }
                valid = restriction != 1;
                for (const hknpBodyId *hit = hitsA.begin(), *end = hitsA.end(); hit != end; ++hit) {
                  NiPointer<TESObjectREFR> ref(TESObjectREFR_FindReferenceFor3D(bhkUtilFunctions_GetAVObjectFromBodyID(*world->spWorldNP, *hit)));
                  if (restriction == 1) {
                    valid = ref && ref->IsWater() && pos.z <= ref->data.Location.z;
                    if (valid)
                      break;
                  } else {
                    valid = ref && ref->IsWater() && !(pos.z <= ref->data.Location.z);
                    if (!valid)
                      break;
                  }
                }
              }
              if (!valid && restriction != 1)
                valid = Workshop_CurrentPlacementItemData_SinkDepth != 0.0f && Workshop_kLastGroundInfo_SinkValid;
              if (!valid)
                Workshop_InternalPlacementStatus = 5;
            }
          }
        } else {
          valid = false;
          unsigned material = GetPlacementMaterial(pos);
          if (material) {
            valid = Workshop_IsMatchingMaterial(material, Workshop_MaterialTypeTerrain);
            Workshop_InternalPlacementStatus = valid ? Workshop_InternalPlacementStatus : 4;
          }
        }
      }
    }
    NiPointer<TESObjectREFR> spworkshopRef;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hPlacementItem, spworkshopRef);
    valid = valid && (TESObjectREFR_IsSpline(apRefr) || apRefr != spworkshopRef ||
                      (!Workshop_bCurrentItemFloating && !Workshop_bCurrentItemIntersecting && Workshop_bAllAttachedSplinesValid));
  }
  return valid;
}
