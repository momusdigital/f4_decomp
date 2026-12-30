#include "types/BGSObjectInstanceExtra.h"
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_TESScriptFunctions
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_TESScriptFunctions[16*4]; }
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "MemoryManager.h"
#include "NiPoint3.h"

class hknpBSWorld : public hkReferencedObject {};
class CFilter {
public:
  union {
    unsigned uiFilter;
    struct {
      unsigned short flags, group;
    } parts;
  };
  CFilter() {}
  CFilter(unsigned layer, unsigned short group) {
    uiFilter = (unsigned(group) << 16) | layer;
  }
};

extern void bhkPickData_ctor_NiPoint3(void *, CFilter, const NiPoint3 &, const NiPoint3 &);
class bhkPickData {
public:
  char npCastQuery[0x60];
  hkVector4f position, normal;
  char pad0[0xa8 - 0x80];
  unsigned shapeKey;
  char pad1[0xc0 - 0xac];
  char spCastWorld[8];
  unsigned __int64 CustomCollideLayers;
  char pad2[0xe0 - 0xd0];
  bhkPickData(CFilter aiFilter, const NiPoint3 &arFrom, const NiPoint3 &arTo) {
    bhkPickData_ctor_NiPoint3(this, aiFilter, arFrom, arTo);
  }
  __forceinline ~bhkPickData() {
    reinterpret_cast<hkRefPtr<const hknpBSWorld> *>(spCastWorld)->~hkRefPtr();
  }
};
class NiPoint3A : public NiPoint3 {
public:
  float w;
};
struct NiMatrix3 {
  float m[3][4];
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence, BSUntypedPointerHandle_21_5_hNull;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
class ExtraDataList;
extern void ExtraDataList_dtor(ExtraDataList *);
struct ObjectRefHandle {
  unsigned value;
  ObjectRefHandle() : value(BSUntypedPointerHandle_21_5_hNull) {}
  ObjectRefHandle(const ObjectRefHandle &o) : value(o.value) {}
};
// ExtraDataList::SetAshPileRef: the by-value handle class is passed as the address of the caller's copy
class ExtraDataList;
extern void ExtraDataList_SetAshPileRef(ExtraDataList *, const ObjectRefHandle &);
class ExtraDataList {
public:
  long refCount;
  void release() {
    if (!_InterlockedDecrement(&refCount)) {
      ExtraDataList_dtor(this);
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
      MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
  }
};
struct NiRefObject {
  virtual void destroy();
  virtual void DeleteThis();
  long m_uiRefCount;
  void release() {
    long remaining = _InterlockedDecrement(&m_uiRefCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR;
class TESWorldSpace;
class TESObjectCELL;
class TESBoundObject;
struct ReferenceMethods {
  void *formOperations[13];
  void (*AddChange)(TESObjectREFR *, unsigned);
};
class TESObjectREFR {
public:
  ReferenceMethods *methods;
  char form[8];
  unsigned formFlags;
  char form2[6];
  unsigned char formType;
  char form3[5];
  NiRefObject references;
  char services[136];
  TESObjectCELL *pParentCell;
  struct Placement {
    NiPoint3 angle;
    float angleW;
    NiPoint3 location;
  } data;
  char loadedData[36];
  ExtraDataList *spExtraList;
};
class Actor : public TESObjectREFR {};
extern ObjectRefHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR *);
static __forceinline ObjectRefHandle GetHandle(TESObjectREFR *apRef) {
  if (apRef && !(apRef->references.m_uiRefCount & 0x3ff))
    return ObjectRefHandle();
  return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(apRef);
}
extern bool Script_ParseParameters(struct SCRIPT_PARAMETER const *arg0, char const *arg1,
                          unsigned int &arg2, class TESObjectREFR *arg3,
                          class TESObjectREFR *arg4, class Script *arg5,
                          class ScriptLocals *arg6, ...);
extern bool Actor_GetEssential(const Actor *, bool);
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &, TESObjectREFR *&);
extern void TESObjectREFR_SetDroppedRef(TESObjectREFR *, bool);
extern void TESObjectREFR_SetRefPersists(TESObjectREFR *, bool);
extern void TESForm_SetInGameFormFlags(TESObjectREFR *, unsigned short, bool);
extern TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR *);
extern bool bhkPickData_HasHit(const bhkPickData *);
class hknpShape;
struct hknpBody {
  char pad[0x48];
  hknpShape* shape;
};
extern const hknpBody *bhkPickData_GetBody(const bhkPickData *);
extern unsigned bhkUtilFunctions_GetMaterialForShape(const void *, unsigned);
extern bool bhkUtilFunctions_GetMaterialIsStairs(unsigned);
extern void BSUtilities_GetRotationZToVectorTranspose(const NiPoint3A &, NiMatrix3 &);
extern bool NiMatrix3_ToEulerAnglesXYZ(const NiMatrix3 *, float &, float &, float &);
extern bool BSPathing_GetNavmeshNormalForLocation(void *, void *, NiPoint3 &);
extern void BSPathingLocation_dtor(void *);
class BSPathingLocation {
public:
  ~BSPathingLocation() { BSPathingLocation_dtor(this); }
  char data[0x30];
};
class Pathing {
public:
  BSPathingLocation MakePathingLocation(const TESObjectREFR *);
};
class TES;
extern void *TES_Pick(TES *, bhkPickData &);
class BGSPrimitive;
class INSTANCE_FILTER;
struct NEW_REFR_DATA {
  virtual void HandlePre3D(TESObjectREFR *) {}
  NiPoint3 location, direction;
  TESBoundObject *object;
  TESObjectCELL *interior;
  TESWorldSpace *world;
  TESObjectREFR *reference;
  BGSPrimitive* addPrimitive;
  void *additionalData;
  struct ExtraOwner {
    ExtraDataList *ptr;
    ~ExtraOwner() {
      if (ptr)
        ptr->release();
    }
  } extra;
  INSTANCE_FILTER* instanceFilter;
  BGSObjectInstanceExtra* modExtra;
  unsigned short maxLevel;
  bool forcePersist, clearStillLoadingFlag, initializeScripts,
      initiallyDisabled;
};
class TESDataHandler {
public:
  ObjectRefHandle CreateReferenceAtLocation(NEW_REFR_DATA &);
};
extern TES *tes_2;
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern TESBoundObject *pAshPile1, *pAshPile2;
extern float fHk2BSScaleSC_TESScriptFunctions;
static __forceinline TESObjectREFR *GetSmartPointer(const ObjectRefHandle &h) {
  TESObjectREFR *p = 0;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(h, p);
  return p;
}
struct RefPtr {
  TESObjectREFR *ptr;
  RefPtr(TESObjectREFR *p) : ptr(p) {}
  ~RefPtr() { if (ptr) ptr->references.release(); }
  TESObjectREFR *operator->() const { return ptr; }
  operator TESObjectREFR *() const { return ptr; }
};
// Q14: the scalar SSE multiply keeps the scale as the destination operand
static __forceinline float ScaledComponent(float fScale,
                                           const hkSimdFloat32 &component) {
  return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(fScale), component.m_real));
}
class Script {
public:
  static bool AttachAshPileFunction(const SCRIPT_PARAMETER *, const char *,
                                    TESObjectREFR *, TESObjectREFR *, Script *,
                                    ScriptLocals *, float &, unsigned &);
};
// src: PC_PDB_2019 0x140509400
bool Script::AttachAshPileFunction(const SCRIPT_PARAMETER *apParameters,
                                   const char *apCompiledParams,
                                   TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript,
                                   ScriptLocals *apScriptLocals,
                                   float &afReturnValue, unsigned &auiOffset) {
  ObjectRefHandle ahRefObject;
  ahRefObject = GetHandle(apRefObject);
  int iparam = 0;
  if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                     apContainer, apScript, apScriptLocals, &iparam))
    return false;
  if (!apRefObject)
    return true;
  Actor *pActor =
      apRefObject->formType == 0x41 ? static_cast<Actor *>(apRefObject) : 0;
  if (!pActor || Actor_GetEssential(pActor, false))
    return true;
  NiPoint3 rotation(0, 0, apRefObject->data.angle.z);
  NiPoint3 loc = apRefObject->data.location;
  NiPoint3 from(loc.x, loc.y, loc.z + 32.0f);
  NiPoint3 to(loc.x, loc.y, loc.z - 256.0f);
  bool bHit = false;
  bhkPickData pd(CFilter(0u, 6), from, to);
  pd.CustomCollideLayers = 0x802280a;
  TES_Pick(tes_2, pd);
  if (bhkPickData_HasHit(&pd)) {
    unsigned mat =
        bhkUtilFunctions_GetMaterialForShape(bhkPickData_GetBody(&pd)->shape,
                      pd.shapeKey);
    NiPoint3 hitNormal;
    if (bhkUtilFunctions_GetMaterialIsStairs(mat)) {
      BSPathingLocation location = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(apRefObject);
      BSPathing_GetNavmeshNormalForLocation(BSTSingletonSDMBase_pinstanceS_Pathing, &location, hitNormal);
    } else {
      hitNormal.x = ScaledComponent(fHk2BSScaleSC_TESScriptFunctions, pd.normal.getComponent(0));
      hitNormal.y = ScaledComponent(fHk2BSScaleSC_TESScriptFunctions, pd.normal.getComponent(1));
      hitNormal.z = fHk2BSScaleSC_TESScriptFunctions * pd.normal.getComponent(2).getReal();
    }
    NiPoint3A normal;
    normal.x = hitNormal.x;
    normal.y = hitNormal.y;
    normal.z = hitNormal.z;
    NiMatrix3 rot;
    BSUtilities_GetRotationZToVectorTranspose(normal, rot);
    NiMatrix3_ToEulerAnglesXYZ(&rot, rotation.x, rotation.y, rotation.z);
    bHit = true;
    loc.x = pd.position.getComponent(0).getReal() * fHk2BSScaleSC_TESScriptFunctions;
    loc.y = pd.position.getComponent(1).getReal() * fHk2BSScaleSC_TESScriptFunctions;
    loc.z = pd.position.getComponent(2).getReal() * fHk2BSScaleSC_TESScriptFunctions;
  }
  TESBoundObject *pashpile = iparam == 2 ? pAshPile2 : pAshPile1;
  TESObjectCELL *cell = apRefObject->pParentCell;
  TESWorldSpace *world = TESObjectREFR_GetWorldSpace(apRefObject);
  NEW_REFR_DATA refData;
  refData.location = loc;
  refData.direction = rotation;
  refData.object = pashpile;
  refData.interior = cell;
  refData.world = world;
  refData.reference = 0;
  refData.addPrimitive = 0;
  refData.additionalData = 0;
  refData.extra.ptr = 0;
  refData.instanceFilter = 0;
  refData.modExtra = 0;
  refData.maxLevel = 0;
  refData.forcePersist = false;
  refData.clearStillLoadingFlag = true;
  refData.initializeScripts = true;
  refData.initiallyDisabled = false;
  RefPtr spashpile(GetSmartPointer(BSTSingletonSDMBase_pinstanceS_TESDataHandler->CreateReferenceAtLocation(refData)));
  TESObjectREFR_SetDroppedRef(spashpile, !bHit);
  spashpile->formFlags |= 0x8000000;
  TESObjectREFR_SetRefPersists(spashpile, true);
  TESForm_SetInGameFormFlags(spashpile, 0x40, true);
  ObjectRefHandle hCopy = ahRefObject;
  ExtraDataList_SetAshPileRef(spashpile->spExtraList, hCopy);
  ExtraDataList_SetAshPileRef(apRefObject->spExtraList, GetHandle(spashpile));
  spashpile->methods->AddChange(spashpile, 0x80000000);
  apRefObject->methods->AddChange(apRefObject, 0x80000000);
  return true;
}
