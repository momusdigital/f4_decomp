// Functions of gamebryo/corelibs/nimain/BSFlattenedBoneTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <math.h>
#include <stddef.h>
#include <cmath>
#include "NiPointer.h"
#include "NiExtraData.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"

// @f4 0x141ba1910  gamebryo/corelibs/nimain/BSFlattenedBoneTree.cpp:472
namespace ns_BSFlattenedBoneTree_GetOrCreateBoneNode_int {
struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
  void Set(float newX, float newY, float newZ, float newW) {
    x = newX;
    y = newY;
    z = newZ;
    w = newW;
  }
  NiPoint4 &operator=(const NiPoint4 &o) {
    Set(o.x, o.y, o.z, o.w);
    return *this;
  }
};
struct NiMatrix3 {
  NiPoint4 row[3];
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};
class NiNode;
struct NiRefObject;
struct NiDispatch {
  void *deletingDestructor;
  void (*deleteThis)(NiRefObject *);
  void *objectMethods[43];
  void (*setAppCulled)(NiNode *, bool);
  void *updateMethods[12];
  void (*attachChild)(NiNode *, NiNode *, bool);
};
struct NiRefObject {
  NiDispatch *methods;
  volatile long references;
  unsigned long IncRefCount() { return _InterlockedIncrement(&references); }
  unsigned long DecRefCount() {
    unsigned long remaining = _InterlockedDecrement(&references);
    if (remaining == 0)
      methods->deleteThis(this);
    return remaining;
  }
};
struct ChildArray {
  void *methods;
  NiNode **data;
  unsigned short capacity, freeIndex, size, growBy;
};
class NiTimeController;
class NiNode : public NiRefObject {
public:
  void AttachChild(NiNode *child, bool firstAvailable) {
    methods->attachChild(this, child, firstAvailable);
  }
  const char *name;
  NiTimeController* controller;
  NiExtraDataContainer* extraData;
  NiNode *parent;
  NiTransform local, world;
  NiBound worldBound;
  NiTransform previousWorld;
  NiCollisionObject* collisionObject;
  unsigned __int64 flags;
  void *userData;
  float fadeAmount;
  unsigned meshLOD;
  ChildArray children;
  long dirtyState;
  float meshLODFadeAmount;
};
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
struct MemoryManager {
  void *Allocate(size_t size, unsigned alignment, bool aligned);
  static MemoryManager *GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
  }
};
extern BSFixedString BSBoneMap_TagS;
extern NiNode *NiNode_ctor(void *, unsigned);
extern void NiObjectNET_SetName(NiNode *, BSFixedString &&);
extern NiExtraData *NiObjectNET_GetExtraData(NiNode *, const BSFixedString &);
extern void BSBoneMap_AddBone(NiExtraData *, NiNode *);

struct FlattenedBone {
  NiTransform Local, World;
  short iParent, iFirstChild;
  unsigned short uiChildCount;
  short iNextSibling;
  NiPointer<NiNode> spGBNode;
  BSFixedString Name;
  bool bDeferredAttach;
};

struct BSFlattenedBoneTree : NiNode {
  NiNode *GetOrCreateBoneNode(int aiBone, bool &arDefer);
  NiNode *GetBoneNode(int i) const {
    NiNode *node = 0;
    if (i >= 0) {
      const FlattenedBone *bone = &pBoneA[i];
      if (bone->spGBNode != 0)
        node = bone->spGBNode;
    } else
      return const_cast<BSFlattenedBoneTree *>(this);
    return node;
  }
  int iBoneCount;
  int iExpandedBoneCount;
  FlattenedBone *pBoneA;
};

// src: PC_PDB_2019 0x141ba1910
NiNode *BSFlattenedBoneTree::GetOrCreateBoneNode(int aiBone, bool &arDefer) {
  NiNode *pCur = GetBoneNode(aiBone);
  if (!pCur) {
    NiNode *pNode = 0;
    FlattenedBone &rBone = pBoneA[aiBone];
    NiNode *pParent = GetOrCreateBoneNode(rBone.iParent, arDefer);
    void *storage =
        MemoryManager::GetSingleton()->Allocate(sizeof(NiNode), 16, true);
    if (storage)
      pNode = NiNode_ctor(storage, 0);
    if (arDefer) {
      rBone.bDeferredAttach = true;
      flags |= 1ULL << 50;
      arDefer = false;
    } else {
      pParent->AttachChild(pNode, true);
    }
    rBone.spGBNode = pNode;
    ++iExpandedBoneCount;
    NiObjectNET_SetName(pNode, static_cast<BSFixedString &&>(rBone.Name));
    pNode->local.rotate = rBone.Local.rotate;
    pNode->local.translate = rBone.Local.translate;
    pNode->local.scale = fabsf(rBone.Local.scale);
    pNode->world = rBone.World;
    if (parent) {
      NiExtraData *pData = NiObjectNET_GetExtraData(parent, BSBoneMap_TagS);
      if (pData)
        BSBoneMap_AddBone(pData, pNode);
    }
    return pNode;
  }
  return pCur;
}
}   // namespace ns_BSFlattenedBoneTree_GetOrCreateBoneNode_int

// @f4 0x142aeeb70  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float real_3f758559;
extern float real_3f800a31;
extern float ISQRT_ADDITIVE_CONSTANT_BSFlattenedBoneTree;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT_BSFlattenedBoneTree()
{
    float divisor = real_3f758559;
    float factor = real_3f800a31;
    ISQRT_ADDITIVE_CONSTANT_BSFlattenedBoneTree = factor / sqrtf(divisor);
}

// @f4 0x142aeeb90  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_BSFlattenedBoneTree;

void init_ISQRT_FACTOR_BSFlattenedBoneTree()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSFlattenedBoneTree = result;
}
