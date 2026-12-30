#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint2.h"
#include "TESObjectREFR.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <math.h>
#include "NiAVObject.h"
#include "types/NiNode.h"
#include "types/ExtraDataList.h"
#include "types/BGSKeyword.h"
#include "types/TESObjectLAND.h"
#include "types/TESWaterForm.h"
#include "hknpCollisionTypes.h"

class hknpBSWorld;
class bhkWorld {
public:
  char state[0x60];
  hknpBSWorld *spWorldNP;
};
class TESObjectCELL {
public:
  char form[0x48];
  BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
  ExtraDataList *GetExtraList() const { return spExtraList.pPtr; }
};
extern const float HALF_CELL_WIDTH_FLOAT;
extern float fBS2HkScaleSC_TESObjectREFR;
extern const __m128 xmm_bf800000bf800000bf800000bf800000;
class TESBoundObject : public TESForm {
public:
  virtual bool IsBoundAnimObject();
  virtual TESWaterForm *GetWaterType() const;
};
class TESObjectACTI : public TESBoundObject {
public:
  char activator[0x140 - sizeof(TESBoundObject)];
  unsigned short flags;
};
// The keyword interface invokes slot one with a keyword and a null context.
class KeywordForm {
public:
  struct Methods {
    void *destructor;
    bool (*HasKeyword)(KeywordForm *, BGSKeyword *, void *);
  } *methods;
};
class BGSDefaultObjectManager {
public:
  char forms[0x7c0];
  BGSKeyword *waterKeyword;
};
class CFilter {
public:
  unsigned filter;
};
class bhkNPCollisionObject {
public:
  struct Methods {
    void *slots[0x2e];
    void (*AddToWorld)(bhkNPCollisionObject *, bhkWorld &);
    void *next;
    bool (*SetCollisionFilterInfo)(bhkNPCollisionObject *, CFilter);
  } *methods;
  CFilter GetCollisionFilterInfo() const;
};
namespace BGSWaterCollisionManager {
class BGSWaterUpdateI {
public:
  char state[0x30];
  TESWaterForm *pWaterType;
};
class AutoWater : public BGSWaterUpdateI {
public:
  char currents[0x80 - sizeof(BGSWaterUpdateI)];
  hkAabb Aabb;
};
class bhkPlaceableWater : public BGSWaterUpdateI {
public:
  char state[0x78 - sizeof(BGSWaterUpdateI)];
};
} // namespace BGSWaterCollisionManager
using namespace BGSWaterCollisionManager;
static inline bool EqualBounds(const hkAabb &a, const hkAabb &b) {
  return (_mm_movemask_ps(_mm_and_ps(_mm_cmpeq_ps(a.m_max.m_quad, b.m_max.m_quad),
                                     _mm_cmpeq_ps(a.m_min.m_quad, b.m_min.m_quad))) &
          7) == 7;
}
namespace BSCurrent {
class ActionArray;
class Action {
public:
  enum TYPE { Velocity };
  __m128 linear, angular;
};
} // namespace BSCurrent
using BSCurrent::Action;
using BSCurrent::ActionArray;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned n) : previous(etMemContextS) { etMemContextS = n; }
  void restore() { etMemContextS = previous; }
};
extern void hknpBSWorld_markForWrite(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);
struct WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock(bhkWorld *owner) : mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = owner->spWorldNP;
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  void release() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};
extern AutoWater *TESObjectCELL_QAutoWater(const TESObjectCELL *);
// Each constructor takes the allocated storage first and returns the initialized object.
extern AutoWater *BGSWaterCollisionManager_AutoWater_ctor(void *, const hkAabb &, bhkWorld &);
extern bhkPlaceableWater *BGSWaterCollisionManager_bhkPlaceableWater_ctor(void *, bhkNPCollisionObject *);
extern Action *BSCurrent_ActionArray_GetFirstActionOfType(const ActionArray *, Action::TYPE, Action *);
struct FindCollision {
  bhkNPCollisionObject *&result;
  FindCollision(bhkNPCollisionObject *&p) : result(p) {}
};
// The visitor captures the address of the collision object output.
extern void BSVisit_TraverseScenegraphNPCollision_lambda_c4262e3a(NiAVObject *, const FindCollision &);
extern class bhkWorld *TESObjectCELL_GetbhkWorld(TESObjectCELL const *self);
extern class NiNode *TESObjectCELL_Get3D(TESObjectCELL const *self);
extern float TESObjectCELL_GetExteriorWaterHeight(TESObjectCELL *self);
extern class TESObjectLAND *TESObjectCELL_GetLand(TESObjectCELL *self);
extern void TESObjectCELL_GetWorldXandY(TESObjectCELL const *self, float &arX, float &arY);
extern void *BGSWaterCollisionManager_AutoWater_operator_new(unsigned __int64 blocksize);
extern void ExtraDataList_SetWater(ExtraDataList *self, BGSWaterUpdateI *apWater);
extern void TESObjectCELL_SetAutoWater(TESObjectCELL *self, AutoWater *apWater);
extern ActionArray *ExtraDataList_GetWaterCurrentActionArray(ExtraDataList *self, bool abCreate,
                                  unsigned int auiCreateSize);
extern Action *BSCurrent_ActionArray_Add(ActionArray *self, union __m128 const &arLinear,
                             union __m128 const &arAngular);
extern void BSCurrent_Velocities_SetVel(union __m128 const &arVel, union __m128 &arDest);
extern void BGSWaterCollisionManager_BGSWaterUpdateI_SetCurrent(BGSWaterUpdateI *self, ActionArray *apCurrents);
extern BGSWaterUpdateI *ExtraDataList_GetWater(ExtraDataList const *self);
extern class NiAVObject *TESObjectREFR_Get3D(TESObjectREFR const *self);
extern void *operator_new(unsigned __int64 aSize);
extern void TESObjectCELL_AddWaterObject(TESObjectCELL *self, BGSWaterUpdateI &arWater);
extern class BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
// The motion preset travels as a 32-bit argument.
extern void bhkNPCollisionObject_SetMotionType(bhkNPCollisionObject const *self, int aeType);
static inline __m128 Vector(float x, float y, float z) {
  __declspec(align(16)) float components[4] = {x, y, z, 0.0f};
  return _mm_load_ps(components);
}

// TESObjectREFR::InitHavokForPlaceableWater takes the reference in the first argument.
// The shared class lacks this member declaration.
// src: PC_PDB_2019 0x140405ee0
void InitHavokForPlaceableWater(TESObjectREFR *self) {
  TESObjectCELL *cell = self->pParentCell;
  if (!cell)
    return;
  bhkWorld *world = TESObjectCELL_GetbhkWorld(cell);
  unsigned char autoWater;
  if (self->IsWater()) {
    TESObjectACTI *activator = static_cast<TESObjectACTI *>(self->data.pObjectReference);
    autoWater = (static_cast<unsigned char>(activator->flags) >> 2) & 1;
  } else {
    autoWater = 0;
  }
  if (!world)
    return;
  TESWaterForm *water = self->data.pObjectReference->GetWaterType();
  if (autoWater) {
    MemoryContext context(0x37);
    TESObjectCELL_Get3D(cell);
    float height = TESObjectCELL_GetExteriorWaterHeight(cell);

    float depth = fabsf(height - TESObjectCELL_GetLand(cell)->GetMinMaxLandHeight().x) * 0.5f;
    hkVector4f hkmax;
    hkmax.m_quad.m128_f32[0] = 2048.0f * fBS2HkScaleSC_TESObjectREFR;
    hkmax.m_quad.m128_f32[1] = 2048.0f * fBS2HkScaleSC_TESObjectREFR;
    hkmax.m_quad.m128_f32[2] = depth * fBS2HkScaleSC_TESObjectREFR;
    hkmax.m_quad.m128_f32[3] = 0.0f;
    hkVector4f hkmin;
    hkmin.m_quad = _mm_mul_ps(xmm_bf800000bf800000bf800000bf800000, hkmax.m_quad);
    NiPoint3 loc;
    TESObjectCELL_GetWorldXandY(cell, loc.x, loc.y);
    loc.x += HALF_CELL_WIDTH_FLOAT;
    loc.y += HALF_CELL_WIDTH_FLOAT;
    loc.z = height - depth;
    hkVector4f center;
    center.m_quad = Vector(loc.x * fBS2HkScaleSC_TESObjectREFR, loc.y * fBS2HkScaleSC_TESObjectREFR, loc.z * fBS2HkScaleSC_TESObjectREFR);
    hkmin.add(center);
    hkmax.add(center);
    hkAabb aabb(hkmin, hkmax);
    if (!TESObjectCELL_QAutoWater(self->pParentCell) ||
        !EqualBounds(TESObjectCELL_QAutoWater(self->pParentCell)->Aabb, aabb)) {
      void *memory = BGSWaterCollisionManager_AutoWater_operator_new(sizeof(AutoWater));
      AutoWater *plane = memory ? BGSWaterCollisionManager_AutoWater_ctor(memory, aabb, *world) : 0;
      ExtraDataList_SetWater(self->spExtraList.pPtr, plane);
      TESObjectCELL_SetAutoWater(self->pParentCell, plane);
      plane->pWaterType = water;
      ActionArray *actions = ExtraDataList_GetWaterCurrentActionArray(self->pParentCell->GetExtraList(), false, 1024);
      if (!(NiPoint3(water->kLinearVelocity) == NiPoint3::ZERO &&
            NiPoint3(water->kAngularVelocity) == NiPoint3::ZERO)) {
        __m128 linear;
        linear.m128_f32[0] = water->kLinearVelocity.x;
        linear.m128_f32[1] = water->kLinearVelocity.y;
        linear.m128_f32[2] = water->kLinearVelocity.z;
        linear.m128_f32[3] = 0.0f;
        __m128 angular;
        angular.m128_f32[0] = water->kAngularVelocity.x;
        angular.m128_f32[1] = water->kAngularVelocity.y;
        angular.m128_f32[2] = water->kAngularVelocity.z;
        angular.m128_f32[3] = 0.0f;
        if (!actions) {
          actions = ExtraDataList_GetWaterCurrentActionArray(self->pParentCell->GetExtraList(), true, 6);
          BSCurrent_ActionArray_Add(actions, linear, angular);
        } else {
          Action *action = BSCurrent_ActionArray_GetFirstActionOfType(actions, Action::Velocity, 0);
          if (action) {
            __m128 lastAngular = action->angular;
            const __m128 zero = _mm_setzero_ps();
            if (_mm_movemask_ps(_mm_cmpeq_ps(action->linear, zero)) == 15)
              BSCurrent_Velocities_SetVel(linear, action->linear);
            if (_mm_movemask_ps(_mm_cmpeq_ps(lastAngular, zero)) == 15)
              BSCurrent_Velocities_SetVel(angular, action->angular);
          }
        }
      }
      BGSWaterCollisionManager_BGSWaterUpdateI_SetCurrent(plane, actions);
    }
    context.restore();
  } else if (!ExtraDataList_GetWater(self->spExtraList.pPtr)) {
    MemoryContext context(0x37);
    NiAVObject *root = TESObjectREFR_Get3D(self);
    bhkNPCollisionObject *pcolObj = 0;
    BSVisit_TraverseScenegraphNPCollision_lambda_c4262e3a(root, FindCollision(pcolObj));
    if (pcolObj) {
      WorldLock lock(world);
      pcolObj->methods->AddToWorld(pcolObj, *world);
      void *memory = operator_new(sizeof(bhkPlaceableWater));
      bhkPlaceableWater *plane = memory ? BGSWaterCollisionManager_bhkPlaceableWater_ctor(memory, pcolObj) : 0;
      ExtraDataList_SetWater(self->spExtraList.pPtr, plane);
      TESObjectCELL_AddWaterObject(self->pParentCell, *plane);
      plane->pWaterType = water;
      BGSWaterCollisionManager_BGSWaterUpdateI_SetCurrent(plane, ExtraDataList_GetWaterCurrentActionArray(self->spExtraList.pPtr, false, 1024));
      BGSKeyword *keyword = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().waterKeyword;
      KeywordForm *keywords =
          reinterpret_cast<KeywordForm *>(static_cast<IKeywordFormBase *>(self));
      if (keywords->methods->HasKeyword(keywords, keyword, 0))
        bhkNPCollisionObject_SetMotionType(pcolObj, hknpMotionPropertiesId::PRESET_KEYFRAMED);
      CFilter bodyFilter = pcolObj->GetCollisionFilterInfo();
      bodyFilter.filter = (bodyFilter.filter & 0xffffu) | 0x20000u;
      pcolObj->methods->SetCollisionFilterInfo(pcolObj, bodyFilter);
      lock.release();
    }
    context.restore();
  }
}
