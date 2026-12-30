// Functions of shared/misc/RagDollData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include <string.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "shared/HandleRefObject.h"
#include "types/NiNode.h"
#include "types/NiCamera.h"
#include "types/bhkNPCollisionObject.h"
#include "types/RagDollBone.h"
#include "hknpCollisionTypes.h"

// @f4 0x1401e33b0  shared/misc/RagDollData.cpp:166
struct Rag { unsigned char kind; char pad[7]; void* data; float a, b, c; };
unsigned char RagDollData_Compare(const Rag* self, const Rag* other) {

    if (!other) return 1;
    unsigned char k = self->kind;
    if (k != other->kind) return 1;
    if (self->a != other->a || self->b != other->b || self->c != other->c) return 1;
    if (k && memcmp(self->data, other->data, (size_t)k * 0x1c) != 0) return 1;
    return 0;
}

// @f4 0x1401e3550  shared/misc/RagDollData.cpp:245
namespace ns_RagDollData_UpdateReferenceFromData {
struct NiPoint3 {
  float x, y, z;
  bool operator==(const NiPoint3 &p) const {
    return x == p.x && y == p.y && z == p.z;
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
  void set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &r) {
    set(r.x, r.y, r.z, r.w);
    return *this;
  }
  __forceinline bool equals(const NiPoint4 &rhs) const {
    int mask =
        _mm_movemask_ps(_mm_cmpeq_ps(_mm_load_ps(&x), _mm_load_ps(&rhs.x)));
    enum { allTrue = 0x80, allFalse = 0x20 };
    unsigned result = mask == 15 ? allTrue : mask == 0 ? allFalse : 0;
    return (result & allTrue) != 0;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 row[3];
  __forceinline bool operator==(const NiMatrix3 &other) const {
    return row[0].equals(other.row[0]) && row[1].equals(other.row[1]) &&
           row[2].equals(other.row[2]);
  }
  NiMatrix3 &operator=(const NiMatrix3 &m) {
    for (unsigned i = 0; i < 3; ++i) {
      row[i] = m.row[i];
    }
    return *this;
  }
};
class NiAVObject {
public:
  struct Methods {
    void *inherited[4];
    NiNode *(*AsNode)(NiAVObject *);
  } *methods;
  char objectState[0x28];
  NiMatrix3 m_kLocalRotate;
  NiPoint3 m_kLocalTranslate;
};
static inline NiNode *AsNode(NiAVObject *o) throw();
class NiUpdateData {
public:
  float time;
  NiCamera* camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  NiUpdateData() throw()
      : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
class hknpBSWorld;
class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  long refCount;
};
struct ManagerPtr;
class IAnimationGraphManagerHolder;
class IAnimationGraphManagerHolder;
struct ManagerPtr {
  BSAnimationGraphManager *ptr;
  ManagerPtr() throw() : ptr(0) {}
  ManagerPtr(IAnimationGraphManagerHolder &h, bool &found) throw();
  static void Destroy(BSAnimationGraphManager *p) throw() { delete p; }
  ~ManagerPtr() throw() {
    BSAnimationGraphManager *p = ptr;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      Destroy(p);
  }
};
class IAnimationGraphManagerHolder {
public:
  virtual void vf0();
  virtual void NotifyAnimationGraphImpl();
  virtual void EventSuccessfullyProcessed();
  virtual void ModifyInitialAnimationStateImpl();
  virtual bool GetAnimationGraphManager(ManagerPtr &arManager);
  bool HasAnimationGraphManager() const throw();
  bool GetManager(ManagerPtr &m) throw() { return GetAnimationGraphManager(m); }
};
inline ManagerPtr::ManagerPtr(IAnimationGraphManagerHolder &h, bool &found) throw() : ptr(0) { found = h.GetAnimationGraphManager(*this); }
class TESObjectREFR {
public:
  virtual NiAVObject *Get3D() const throw();
  char formState[0x12];
  unsigned char cFormType;
  char refState[0x48 - 0x1b];
  IAnimationGraphManagerHolder animationHolder;
  char refData[0xd0 - 0x50];
  NiPoint3 location;
  TESObjectREFR *AsActor() throw() {
    return cFormType == 0x41 ? this : 0;
  }
};
struct RagdollFlag {
  bool value;
};
static inline NiNode *AsNode(NiAVObject *o) throw() { return o->methods->AsNode(o); }
static inline NiAVObject *Get3DOf(TESObjectREFR *r) throw() { return r->TESObjectREFR::Get3D(); }
class RagDollData {
  unsigned char iBoneCount;
  RagDollBone *pBoneArray;
  NiPoint3 Bip01Rot;
public:
  bool UpdateReferenceFromData(TESObjectREFR *apRef);
};

extern bhkNPCollisionObject *bhkUtilFunctions_FindFirstCollisionObject(NiAVObject *apObject) throw();
extern hknpBSWorld *bhkNPCollisionObject_GetWorld(const bhkNPCollisionObject *self) throw();
extern void hknpBSWorld_markForWrite(const hknpBSWorld *self) throw();
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *self) throw();
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *self) throw();
extern void RagDollData_UpdateBip01NodeFromRagdollData(RagDollData *self, TESObjectREFR *apRef) throw();
extern bool RagDollData_UpdateNodeFromRagDollData(RagDollData *self, NiNode *apNode,
                          unsigned &aiBoneIndex) throw();
extern NiMatrix3 &TESObjectREFR_GetOrientation(const TESObjectREFR *self, NiMatrix3 &arRot) throw();
extern void bhkNPCollisionObject_ResetSim(NiAVObject *apObject, bool) throw();
extern void NiAVObject_Update(NiAVObject *self, NiUpdateData &arData) throw();
extern bool bhkWorld_SetMotion(NiAVObject *apObject, int aeType, bool abRecurse,
                          bool abForce, bool abAllowActivate) throw();
extern void BSAnimationGraphManager_ForEachAnimationGraph_SyncFromTargetFunctor(BSAnimationGraphManager *self, RagdollFlag &arFunctor) throw();
extern void BSAnimationGraphManager_ForEachAnimationGraph_InitRagdollFunctor(BSAnimationGraphManager *self, RagdollFlag &arFunctor) throw();
extern void BSAnimationGraphManager_ForEachAnimationGraph_HasRagdollFunctor(BSAnimationGraphManager *self, RagdollFlag &arFunctor) throw();
extern void BSVisit_TraverseScenegraphNPCollision_lambda_10e70517(NiAVObject *self, const RagdollFlag &arFlag) throw();
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

struct WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock(hknpBSWorld *w) throw() : world(w), mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() throw() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};

// src: PC_PDB_2019 0x1401e3550
bool RagDollData::UpdateReferenceFromData(TESObjectREFR *apRef) {
  unsigned ibone = 0;
  bool bUpdated = true;
  if (apRef && Get3DOf(apRef) && iBoneCount) {
    NiAVObject *object = Get3DOf(apRef);
    NiNode *node = object ? AsNode(object) : 0;
    bhkNPCollisionObject *collision = bhkUtilFunctions_FindFirstCollisionObject(object);
    hknpBSWorld *world = collision ? bhkNPCollisionObject_GetWorld(collision) : 0;
    WorldLock lock(world);
    if (apRef->AsActor())
      RagDollData_UpdateBip01NodeFromRagdollData(this, apRef);
    bUpdated = RagDollData_UpdateNodeFromRagDollData(this, node, ibone);
    NiMatrix3 rot;
    TESObjectREFR_GetOrientation(apRef, rot);
    if (object) {
      if (!(object->m_kLocalTranslate == apRef->location &&
            object->m_kLocalRotate == rot)) {
        object->m_kLocalTranslate = apRef->location;
        object->m_kLocalRotate = rot;
        bhkNPCollisionObject_ResetSim(object, true);
        NiUpdateData UpdateData;
        NiAVObject_Update(object, UpdateData);
      }
    }
    if (!bUpdated)
      bhkWorld_SetMotion((NiAVObject *)node, hknpMotionPropertiesId::PRESET_DYNAMIC, true, false, true);
    if (apRef->animationHolder.HasAnimationGraphManager()) {
      RagdollFlag syncTransfFunc = {false};
      {
        bool found;
        ManagerPtr spManager(apRef->animationHolder, found);
        if (found)
          BSAnimationGraphManager_ForEachAnimationGraph_SyncFromTargetFunctor(spManager.ptr, syncTransfFunc);
      }
      RagdollFlag initRagdollFunc = {false};
      {
        bool found;
        ManagerPtr spManager(apRef->animationHolder, found);
        if (found)
          BSAnimationGraphManager_ForEachAnimationGraph_InitRagdollFunctor(spManager.ptr, initRagdollFunc);
      }
      RagdollFlag hasRagdollFunc = {false};
      {
        bool found;
        ManagerPtr spManager(apRef->animationHolder, found);
        if (found)
          BSAnimationGraphManager_ForEachAnimationGraph_HasRagdollFunctor(spManager.ptr, hasRagdollFunc);
      }
      if (hasRagdollFunc.value) {
        BSVisit_TraverseScenegraphNPCollision_lambda_10e70517(Get3DOf(apRef), RagdollFlag());
      }
    }
  }
  return ibone == iBoneCount && bUpdated;
}
}   // namespace ns_RagDollData_UpdateReferenceFromData

// @f4 0x1401e3f50  shared/misc/RagDollData.cpp:531
namespace ns_RagDollData_UpdateBip01NodeFromRagdollData {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;


struct RagDollBone;

class TESObjectREFR;

typedef TESObjectREFR* (*TESObjectREFRVirtFunc)(TESObjectREFR*);

struct TESObjectREFRVtbl {
    void* pad00[0x460 / 8];
    TESObjectREFRVirtFunc GetContainer;
};

class TESObjectREFR {
public:
    TESObjectREFRVtbl* vtbl;
};

void ApplyRotationToFirstChild(TESObjectREFR* node, NiMatrix3* rot);
void NiMatrix3_FromEulerAnglesXYZ(NiMatrix3* rot, float x, float y, float z);

class RagDollData {
public:
    uint8_t iBoneCount;
    uint8_t pad01[7];
    RagDollBone* pBoneArray;
    NiPoint3 Bip01Rot;

    // src: PC_PDB_2019 0x1401e3f50
    void UpdateBip01NodeFromRagdollData(TESObjectREFR* apRef);
};

void RagDollData::UpdateBip01NodeFromRagdollData(TESObjectREFR* apRef)
{
    TESObjectREFR* node = nullptr;
    if (apRef) {
        TESObjectREFR* checked = *(uint8_t*)((uint8_t*)apRef + 0x1A) == 0x41 ? apRef : nullptr;
        if (checked) {
            node = apRef->vtbl->GetContainer(apRef);
        }
    }

    if (Bip01Rot.x == NiPoint3_ZERO && Bip01Rot.y == NiPoint3_ZERO_y &&
        Bip01Rot.z == NiPoint3_ZERO_z) {
        return;
    }

    if (node) {
        NiMatrix3 rot;
        NiMatrix3_FromEulerAnglesXYZ(&rot, Bip01Rot.x, Bip01Rot.y, Bip01Rot.z);
        ApplyRotationToFirstChild(node, &rot);
    }
}
}   // namespace ns_RagDollData_UpdateBip01NodeFromRagdollData
