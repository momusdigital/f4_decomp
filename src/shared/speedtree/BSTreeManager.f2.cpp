// Functions of shared/speedtree/BSTreeManager in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "NiTransform.h"
#include <xmmintrin.h>
#include <math.h>
#include "BSTArray.h"
#include <utility>
#include "types/BSTreeManager.h"
#include "types/ShadowSceneNode.h"
#include "types/OBJ_TREE.h"
#include "types/BoneData.h"
#include "NiAVObject.h"
#include "types/BSTreeNode.h"
#include "types/BSCullingProcess.h"
#include "enums/etWindType.h"

// @f4 0x140695b50  shared/speedtree/BSTreeManager.cpp:128
namespace ns_BSTreeManager_Update {
// The updater: two enable flags, a pending task, the scale and the time the last update took.
struct BSTreeManager {
    bool unk00;               // 00
    bool bTreesEnabled;             // 01
    bool bTreeAnimationsEnabled;              // 02
    char unk03[0x35];         // 03
    void* kSortedVisibleTreeA_pBuffer;            // 38
    char unk40[0x08];         // 40
    uint32_t kSortedVisibleTreeA_iSize;    // 48
    char unk4C[0x2C];         // 4C
    float fWindStrength;              // 78
    float fLastUpdateTime;     // 7C
    void Update(BSCullingProcess* source, bool skip);
};

extern float appTimer_fDelta;      // the frame time in seconds
extern float fUpdateBudget_uValue_str;      // the most time an update may take
extern uint32_t Main_iSceneIsComplex;   // whether updates get no time
extern float BSPrecisionTimer_fFrequencyMS;      // timer ticks per millisecond
extern float BSPrecisionTimer_fFrequencyMSRecip;      // milliseconds per timer tick
extern float BSShaderManager_St_fTimerValues_5;      // the update scale factor
extern int64_t BSTreeNodeUtils_kTreeAnimationTimer;    // when the update started (timer ticks)
extern int64_t BSTreeNodeUtils_kTreeAnimationTimer_iTargetTime;    // the update's time budget (timer ticks)
extern float BSLeafAnimNode_fWindNoise;      // the computed update weight

int64_t BSPrecisionTimer_GetTimer();                                    // the timer
float GetWindNoise(float value, uint32_t unk);             // the update weight
void BSTreeManager_UpdateTreeVisibility(BSTreeManager* updater, void* source);    // takes the source in
void BSTreeManager_UpdateTreeAnimations(BSTreeManager* updater, float frameTime); // runs the update

// src: reasoned name (a time-budgeted update; the real name is not known yet).
// Unless skipped or disabled: gives the update what is left of a 35 ms frame (clamped to the maximum, none when
// updates get no time), runs it and records how long it took.
void BSTreeManager::Update(BSCullingProcess* apCullingProcess, bool abMenuMode)
{
    if (abMenuMode || !bTreesEnabled || !bTreeAnimationsEnabled) {
        return;
    }
    const float frameTime = appTimer_fDelta;
    float budget = 35.0f - (frameTime * 1000.0f - fLastUpdateTime);
    if (!(budget > 0.0f)) {
        budget = 0.0f;
    }
    if (!(budget < fUpdateBudget_uValue_str)) {
        budget = fUpdateBudget_uValue_str;
    }
    if (Main_iSceneIsComplex) {
        budget = 0.0f;
    }
    BSTreeNodeUtils_kTreeAnimationTimer = BSPrecisionTimer_GetTimer();
    BSTreeNodeUtils_kTreeAnimationTimer_iTargetTime = static_cast<int64_t>(BSPrecisionTimer_fFrequencyMS * budget);
    BSLeafAnimNode_fWindNoise = GetWindNoise(BSShaderManager_St_fTimerValues_5 * fWindStrength, WIND_TYPE_TURBULENT2);
    if (apCullingProcess) {
        BSTreeManager_UpdateTreeVisibility(this, apCullingProcess);
    }
    BSTreeManager_UpdateTreeAnimations(this, frameTime);
    if (kSortedVisibleTreeA_pBuffer) {
        kSortedVisibleTreeA_iSize = 0;
    }
    fLastUpdateTime = static_cast<float>(BSPrecisionTimer_GetTimer() - BSTreeNodeUtils_kTreeAnimationTimer) * BSPrecisionTimer_fFrequencyMSRecip;
}
}   // namespace ns_BSTreeManager_Update

// @f4 0x140696160  shared/speedtree/BSTreeManager.cpp:714
// BSTreeManager::SetWindMagnitude  // src: PDB 1.10.155


extern ShadowSceneNode *BSShaderManager_St;

void BSTreeManager_SetWindMagnitude(BSTreeManager *treeManager, float afWindStrength)
{
    float windMagnitude = afWindStrength * 0.1f * 0.1f;
    float clamped = windMagnitude > 0.1f ? 0.1f : windMagnitude;
    treeManager->fWindStrength = clamped < 0.0f ? 0.0f : clamped;
    BSShaderManager_St->fWindMagnitude = afWindStrength;
}

// @f4 0x1406968e0  shared/speedtree/bstreemanager_static.cxx:41
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_UpdateBranchAnimations_Impl {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern const __m128 DirectX_g_XMIdentityR3;

static inline __m128 Vector(const NiPoint4 &p) { return _mm_load_ps(p.m_pt); }
static inline void TransposeRotation(NiMatrix3 &result, const NiMatrix3 &m) {
  __m128 a = Vector(m.m_pEntry[0]), b = Vector(m.m_pEntry[1]), c = Vector(m.m_pEntry[2]);
  __m128 ab = _mm_shuffle_ps(a, b, 0x44), cd = _mm_shuffle_ps(c, DirectX_g_XMIdentityR3, 0x44);
  __m128 abHigh = _mm_shuffle_ps(a, b, 0xee), cdHigh = _mm_shuffle_ps(c, DirectX_g_XMIdentityR3, 0xee);
  _mm_store_ps(result.m_pEntry[0].m_pt, _mm_shuffle_ps(ab, cd, 0x88));
  _mm_store_ps(result.m_pEntry[1].m_pt, _mm_shuffle_ps(ab, cd, 0xdd));
  _mm_store_ps(result.m_pEntry[2].m_pt, _mm_shuffle_ps(abHigh, cdHigh, 0x88));
}

struct AxisValue {
  __m128 data;
  AxisValue(__m128 v) : data(v) {}
  operator __m128() const { return data; }
  AxisValue operator+(AxisValue v) const { return _mm_add_ps(data, v.data); }
  AxisValue operator*(AxisValue v) const { return _mm_mul_ps(data, v.data); }
  template <int lane> AxisValue splat() const {
    return _mm_shuffle_ps(data, data, _MM_SHUFFLE(lane, lane, lane, lane));
  }
};

static inline NiMatrix3 Multiply(const NiMatrix3 &rotation, const NiMatrix3 &orientation) {
  NiMatrix3 product;
  AxisValue xAxis(Vector(rotation.m_pEntry[0]));
  AxisValue yAxis(Vector(rotation.m_pEntry[1]));
  AxisValue zAxis(Vector(rotation.m_pEntry[2]));
  AxisValue first(Vector(orientation.m_pEntry[0]));
  AxisValue second(Vector(orientation.m_pEntry[1]));
  AxisValue xTerm = first.splat<0>() * xAxis;
  _mm_store_ps(product.m_pEntry[0].m_pt, (first.splat<1>() * yAxis + xTerm) + first.splat<2>() * zAxis);
  _mm_store_ps(product.m_pEntry[1].m_pt,
               (second.splat<1>() * yAxis + second.splat<0>() * xAxis) + second.splat<2>() * zAxis);
  AxisValue third(Vector(orientation.m_pEntry[2]));
  _mm_store_ps(product.m_pEntry[2].m_pt,
               (third.splat<1>() * yAxis + third.splat<0>() * xAxis) + third.splat<2>() * zAxis);
  return product;
}
static inline void CopyRotation(NiMatrix3 &dest, const NiMatrix3 &product) {
  for (unsigned i = 0; i < 3; ++i)
    dest.m_pEntry[i] = product.m_pEntry[i];
}

class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  NiQuaternion() {}
  // Each axis-angle construction takes an angle and a point by reference.
  NiQuaternion(float, const NiPoint3 &);
  void Slerp(float, const NiQuaternion &, const NiQuaternion &);
  void ToRotation(NiMatrix3 &) const;
};


enum etWindType { BranchNoise = 2 };
extern float GetWindNoise(float, etWindType);
extern NiPoint3 RotWindDir;
extern NiPoint3 unitZ;
extern unsigned S19_BSTreeManager;
extern float NI_TWO_PI_BSTreeManager;
extern float s_fCosTableA[];

static inline NiPoint3 RotateTangent(const NiMatrix3& parent, const NiPoint3& tangent) {
  NiPoint3 result;
  const float xFromY = parent.m_pEntry[1].v.x * tangent.y;
  const float zFromX = parent.m_pEntry[0].v.z * tangent.x;
  result.x = parent.m_pEntry[0].v.x * tangent.x + xFromY + parent.m_pEntry[2].v.x * tangent.z;
  result.y = parent.m_pEntry[0].v.y * tangent.x + parent.m_pEntry[1].v.y * tangent.y + parent.m_pEntry[2].v.y * tangent.z;
  result.z = zFromX + parent.m_pEntry[1].v.z * tangent.y + parent.m_pEntry[2].v.z * tangent.z;
  return result;
}
// src: PC_PDB_2019 0x1406968e0
void UpdateBranchAnimations_Impl(BSTreeNode *apTreeNode, const OBJ_TREE &arData, const BoneData *apBones,
                                 const NiMatrix3 *apParentRots, float afWindStrength) {
  const unsigned total = apTreeNode->kBranchBones.size;
  unsigned count = apTreeNode->uiNumBranchesToAnimate;
  if (total == count) {
    float blend = (1.0f - apTreeNode->fCurrentShaderLODLevel - 0.85f) * 10.000004f;
    if (blend > 1.0f)
      blend = 1.0f;
    else if (blend < 0.0f)
      blend = 0.0f;
    count = static_cast<unsigned>(count * blend);
  }
  if (!count)
    return;
  const unsigned start = apTreeNode->uiBranchAnimationRangeStart;
  const unsigned end = total < start + count ? total : start + count;
  NiMatrix3 inverse;
  TransposeRotation(inverse, apTreeNode->m_kWorld.m_Rotate);
  const NiPoint3 wind = inverse * RotWindDir;
  NiPoint3 tangent;
  tangent.x = -wind.y;
  tangent.y = wind.x;
  tangent.z = 0;
  float phase = static_cast<float>(start);
  for (unsigned i = start; i < end; ++i, ++phase) {
    const BoneData &bone = apBones[i];
    const NiMatrix3 &parent = apParentRots[bone.uiParentWorldBoneRotationIndex];
    if (!(S19_BSTreeManager & 1)) {
      S19_BSTreeManager |= 1;
      unitZ.x = 0;
      unitZ.y = 0;
      unitZ.z = 1;
    }
    NiPoint3 trunkAxis;
    trunkAxis = parent * unitZ;
    NiPoint3 offset = bone.kWorldBoneDir;
    offset.z = 0;
    offset.Unitize();
    NiPoint3 branchWindTangent;
    branchWindTangent = RotateTangent(parent, tangent);
    const float alignment = offset.Dot(wind);
    const float back = arData.fBackAmplitude;
    const float front = arData.fFrontAmplitude;
    float amplitude;
    if (back == front) amplitude = back;
    else {
      float t = (1.0f - (alignment + 1.0f) * 0.5f - back) / (front - back);
      t = t > 0.0f ? (t < 1.0f ? t : 1.0f) : 0.0f;
      float value = front > t ? front : t;
      amplitude = back < value ? back : value;
    }
    const float speed = alignment > 0 ? arData.fFrontFrequency : arData.fBackFrequency;
    const float fSideAmplitude = arData.fSideAmplitude;
    const float time =
        (apTreeNode->fRunningTime + s_fCosTableA[static_cast<int>((512.0f / NI_TWO_PI_BSTreeManager) * phase) & 511]) *
        afWindStrength;
    const float side = GetWindNoise(time * arData.fSideFrequency, BranchNoise);
    const float bend = GetWindNoise(time * speed, BranchNoise);
    NiQuaternion quatFrontAndBack(bend * amplitude, branchWindTangent);
    NiQuaternion quatSide(side * fSideAmplitude, trunkAxis);
    NiQuaternion finalQuat;
    finalQuat.Slerp(fabsf(alignment), quatSide, quatFrontAndBack);
    NiMatrix3 rMatrix;
    finalQuat.ToRotation(rMatrix);
    const NiMatrix3 rotation = rMatrix;
    const NiMatrix3 result = Multiply(rotation, bone.kLocalBoneRotation);
    CopyRotation(static_cast<NiAVObject **>(apTreeNode->kBranchBones.data)[i]->m_kLocal.m_Rotate, result);
  }
}
}   // namespace ns_UpdateBranchAnimations_Impl
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x1406972e0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator {
class BSTreeNode {
public:
    char fadeNode[0x1c0];
    float sortDistance;
};

class DoSortTrees {
public:
    int operator()(const BSTreeNode* tree, const BSTreeNode* pivot) const {
        const float difference = tree->sortDistance - pivot->sortDistance;
        if (difference < 0.0f)
            return -1;
        if (difference > 0.0f)
            return 1;
        return 0;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

template <class T, class Order, class Allocator>
unsigned ArrayPartitionRecursive(BSTArray<T, Allocator>&, const Order&, unsigned, unsigned);

template <>
// src: PC_PDB_2019 0x1406972e0
unsigned ArrayPartitionRecursive(BSTArray<BSTreeNode*, BSTArrayHeapAllocator>& arArray,
                                 const DoSortTrees& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    BSTreeNode* const& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last)
            std::swap(arArray[left], arArray[last]);
    }
    std::swap(arArray[aiLowIndex], arArray[last]);
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator
