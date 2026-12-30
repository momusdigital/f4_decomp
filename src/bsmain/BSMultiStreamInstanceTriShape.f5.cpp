// Functions of bsmain/BSMultiStreamInstanceTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>
#include <new>

// @f4 0x141cc3820  bsmain/BSMultiStreamInstanceTriShape.cpp:335
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

extern float
BSUtilities_ConvertHalfToFloat(unsigned short afValue); // BSUtilities::ConvertHalfToFloat

struct ShapeDispatch;
extern const ShapeDispatch BSMultiBoundAABB_vftable;
struct InstanceGroup;
struct BSMultiBoundAABB;
extern void BSMultiBoundShape_ctor(BSMultiBoundAABB *);
struct Renderer;
struct RendererDispatch {
  void *renderMethods[40];
  void *(*createInstanceBuffer)(Renderer *, unsigned *, unsigned short *,
                                unsigned, void *);
};
struct Renderer {
  RendererDispatch *ops;
};
extern Renderer *IRendererResourceManager_pInstance;
struct BSMultiBoundAABB {
  const ShapeDispatch *ops;
  char boundState[24];
  __declspec(align(16)) NiPoint3 center;
  __declspec(align(16)) NiPoint3 halfExtent;
  BSMultiBoundAABB(const NiPoint3 &arCenter, const NiPoint3 &arHalfExtends) {
    BSMultiBoundShape_ctor(this);
    ops = &BSMultiBoundAABB_vftable;
    center.x = arCenter.x;
    center.y = arCenter.y;
    center.z = arCenter.z;
    halfExtent.x = arHalfExtends.x;
    halfExtent.y = arHalfExtends.y;
    halfExtent.z = arHalfExtends.z;
  }
};
struct InstanceGroup {
  BSMultiBoundAABB Bound;
  void *pVertexStream;
  unsigned uiNumTriangles, uiInstanceCount;
  bool bVisible, bHidden;
  static void *operator new(size_t n) throw() {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
  InstanceGroup(const NiPoint3 &arCenter, const NiPoint3 &arHalfExtends,
                bool visible, unsigned triangles, unsigned count,
                unsigned short *data, unsigned stride)
      : Bound(arCenter, arHalfExtends), uiNumTriangles(triangles),
        uiInstanceCount(count), bVisible(visible), bHidden(false) {
    unsigned bytes = count * stride * sizeof(unsigned short);
    pVertexStream = IRendererResourceManager_pInstance->ops->createInstanceBuffer(
        IRendererResourceManager_pInstance, &bytes, data, 0, 0);
  }
};
struct Groups : BSTArrayHeapAllocator, BSTArrayBase {
  unsigned Find(InstanceGroup *item) {
    unsigned index = -1;
    for (unsigned i = 0; i < size && index == -1; ++i)
      if (entries()[i] == item)
        index = i;
    return index;
  }
  unsigned Append(InstanceGroup *group) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> alloc(this);
    unsigned index = AddUninitialized(alloc, capacity, sizeof(group));
    if (index != -1)
      new (entries() + index) InstanceGroup *(group);
    return index;
  }
  InstanceGroup **entries() { return static_cast<InstanceGroup **>(data); }
};
extern BSNonReentrantSpinLock BSMultiStreamInstanceTriShape_AddGroupLock;
class BSMultiStreamInstanceTriShape {
public:
  virtual unsigned AddGroup(unsigned, unsigned short *, unsigned, float);
  char sceneData[0x60 - 8];
  NiPoint3 translate;
  char transformState[0xbc - 0x6c];
  float worldScale;
  char geometryState[0x108 - 0xc0];
  unsigned __int64 flags;
  char instanceState[0x170 - 0x110];
  Groups GroupsA;
  unsigned uiNumTrianglesPerInstance, uiMaxInstancesPerGroup;
  float fMaxFar;
  unsigned short *pfInstanceDataBuffer;
  unsigned uiCurrentGroupInstanceCount, uiCurrentGroupFloatsPerInstance,
      uiActiveGroupCount;
};
// src: PC_PDB_2019 0x141cc3820
unsigned BSMultiStreamInstanceTriShape::AddGroup(
    unsigned auiInstanceCount, unsigned short *apfInstanceData,
    unsigned auiFloatsPerInstance, float afBoundRadius) {
  NiPoint3 low = {FLT_MAX, FLT_MAX, FLT_MAX};
  NiPoint3 high = {-FLT_MAX, -FLT_MAX, -FLT_MAX};
  unsigned short *pos = apfInstanceData;
  for (unsigned i = 0; i < auiInstanceCount; ++i) {
    float value = BSUtilities_ConvertHalfToFloat(*pos) + translate.x;
    if (low.x >= value)
      low.x = value;
    value = BSUtilities_ConvertHalfToFloat(*pos) + translate.x;
    if (high.x <= value)
      high.x = value;

    const unsigned short *yCoord = &pos[1];
    value = BSUtilities_ConvertHalfToFloat(*yCoord) + translate.y;
    if (low.y >= value)
      low.y = value;
    value = BSUtilities_ConvertHalfToFloat(*yCoord) + translate.y;
    if (high.y <= value)
      high.y = value;
    ++pos;

    value = BSUtilities_ConvertHalfToFloat(pos[1]);
    ++pos;
    if (low.z >= value)
      low.z = value;
    value = BSUtilities_ConvertHalfToFloat(*pos);
    if (high.z <= value)
      high.z = value;
    pos += size_t(auiFloatsPerInstance - 3) + 1;
  }
  low.x -= afBoundRadius;
  low.y -= afBoundRadius;
  low.z -= afBoundRadius;
  high.x += afBoundRadius;
  high.y += afBoundRadius;
  high.z += afBoundRadius;
  NiPoint3 center = {high.x, high.y, high.z};
  center.x -= low.x;
  center.y -= low.y;
  center.z -= low.z;
  center.x *= 0.5f;
  center.y *= 0.5f;
  center.z *= 0.5f;
  center.x += low.x;
  center.y += low.y;
  center.z += low.z;

  void *storage = InstanceGroup::operator new(sizeof(InstanceGroup));
  InstanceGroup *group;
  if (storage) {
    NiPoint3 half = {high.x - center.x, high.y - center.y, high.z - center.z};
    group = ::new (storage) InstanceGroup(
        center, half, true, uiNumTrianglesPerInstance * auiInstanceCount,
        auiInstanceCount, apfInstanceData, auiFloatsPerInstance);
  } else
    group = 0;

  // Acquire the nonrecursive lock before publishing the group.
  unsigned spins = 0;
  while (_InterlockedCompareExchange(
             reinterpret_cast<long *>(&BSMultiStreamInstanceTriShape_AddGroupLock.uiLock), 1, 0) != 0) {
    if (spins < 10000) {
      ++spins;
      Sleep(0);
    } else
      Sleep(1);
  }
  _mm_mfence();

  unsigned index = GroupsA.Find(0);
  if (index == -1) {
    index = GroupsA.Append(group);
  } else {
    GroupsA.entries()[index] = group;
  }
  flags |= 0x800;
  worldScale = 1.0f;

  // Publish the new bounds and flags before releasing the lock.
  _mm_mfence();
  _InterlockedExchange(reinterpret_cast<long *>(&BSMultiStreamInstanceTriShape_AddGroupLock.uiLock), 0);
  ++uiActiveGroupCount;
  return index;
}
