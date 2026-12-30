// Functions of Havok/animation/animation/rig/hkaPose in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include "fields/hkaPose.h"

// @f4 0x1418bc810  Havok/animation/animation/rig/hkaPose.cpp:23
namespace ns_hkaPose_ctor_hkArrayBase {
class hkaSkeleton
{
public:
    unsigned char m_pad_0000[136];
};


template <class T>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        m_data = 0;
        m_size = 0;
        m_capacityAndFlags = static_cast<int>(0x80000000u);
    }
};

class hkaPose
{
public:
    enum PoseSpace
    {
        POSE_SPACE_LOCAL = 0,
        POSE_SPACE_MODEL = 1
    };

    hkaPose(PoseSpace space, hkaSkeleton const* skeleton, hkArrayBase<hkQsTransformf> const& pose);

private:
    void init(PoseSpace space, hkaSkeleton const* skeleton, hkArrayBase<hkQsTransformf> const& pose);

public:
    hkaSkeleton const* m_skeleton;                          // +0x00
    hkArray<hkQsTransformf> m_localPose;                    // +0x08
    hkArray<hkQsTransformf> m_modelPose;                    // +0x18
    hkArray<unsigned int> m_boneFlags;                      // +0x28
    bool m_modelInSync;                                     // +0x38
    bool m_localInSync;                                     // +0x39
    hkArray<float> m_floatSlotValues;                       // +0x40
};

// src: PC_PDB_2019 0x1418bc810
hkaPose::hkaPose(PoseSpace space, hkaSkeleton const* skeleton, hkArrayBase<hkQsTransformf> const& pose)
    : m_skeleton(skeleton)
    , m_localPose()
    , m_modelPose()
    , m_boneFlags()
    , m_floatSlotValues()
{
    init(space, skeleton, pose);
}
}   // namespace ns_hkaPose_ctor_hkArrayBase

// @f4 0x1418bc870  Havok/animation/animation/rig/hkaPose.cpp:30
namespace ns_hkaPose_ctor_int {
template <typename T> class hkArray : public hkArrayBase<T> {};
class hkaSkeleton;
class hkaPose {
public:
    enum PoseSpace { MODEL_SPACE, LOCAL_SPACE };
    hkaPose(PoseSpace space, const hkaSkeleton* skeleton, const hkQsTransformf* pose, int numBones);
private:
    void init(PoseSpace space, const hkaSkeleton* skeleton, const hkArrayBase<hkQsTransformf>& pose);
public:
    const hkaSkeleton* m_skeleton;          // 00
    hkArray<hkQsTransformf> m_localPose;    // 08
    hkArray<hkQsTransformf> m_modelPose;    // 18
    hkArray<unsigned> m_boneFlags;          // 28
    bool m_modelInSync;                     // 38
    bool m_localInSync;                     // 39
    hkArray<float> m_floatSlotValues;       // 40
};

// src: PC_PDB_2019 0x1418bc870
hkaPose::hkaPose(PoseSpace space, const hkaSkeleton* skeleton, const hkQsTransformf* pose, int numBones) : m_skeleton(skeleton) {
    hkArrayBase<hkQsTransformf> poseArray(const_cast<hkQsTransformf*>(pose), numBones, numBones);
    init(space, skeleton, poseArray);
}
}   // namespace ns_hkaPose_ctor_int

// @f4 0x1418bc8f0  Havok/animation/animation/rig/hkaPose.cpp:147
namespace ns_hkaPose_getSyncedPoseLocalSpace {
struct hkaPose;

struct hkaPose
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    void* getSyncedPoseLocalSpace();
};

void hkaPose_syncLocalSpace(void*);

void* hkaPose::getSyncedPoseLocalSpace()
{
    hkaPose_syncLocalSpace(this);
    return &m8;
}
}   // namespace ns_hkaPose_getSyncedPoseLocalSpace

// @f4 0x1418bc910  Havok/animation/animation/rig/hkaPose.cpp:193
namespace ns_hkaPose_getSyncedPoseModelSpace {
struct hkaPose;

struct hkaPose
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void* getSyncedPoseModelSpace();
};

void hkaPose_syncModelSpace(void*);

void* hkaPose::getSyncedPoseModelSpace()
{
    hkaPose_syncModelSpace(this);
    return &m18;
}
}   // namespace ns_hkaPose_getSyncedPoseModelSpace

// @f4 0x1418bc930  Havok/animation/animation/rig/hkaPose.cpp:242
namespace ns_hkaPose_setPoseLocalSpace {
class hkaBone
{
public:
    const char* m_name;
    hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    const char* m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaPose
{
public:
    enum
    {
        BONE_LOCAL = 2
    };

    void setPoseLocalSpace(hkArrayBase<hkQsTransformf> const& poseLocal);

private:
    const hkaSkeleton* m_skeleton;
    hkArray<hkQsTransformf> m_localPose;
    hkArray<hkQsTransformf> m_modelPose;
    hkArray<unsigned int> m_boneFlags;
    hkBool m_modelInSync;
    hkBool m_localInSync;
    hkArray<float> m_floatSlotValues;
};

// src: PC_PDB_2019 0x1418bc930
void hkaPose::setPoseLocalSpace(hkArrayBase<hkQsTransformf> const& poseLocal)
{
    const int numBones = m_skeleton->m_bones.getSize();
    hkString::memCpy16(m_localPose.begin(), poseLocal.begin(), numBones * (sizeof(hkQsTransformf) / 16));

    for (int i = 0; i < numBones; ++i)
    {
        m_boneFlags[i] = BONE_LOCAL;
    }

    m_modelInSync = false;
    m_localInSync = true;
}
}   // namespace ns_hkaPose_setPoseLocalSpace

// @f4 0x1418bc9a0  Havok/animation/animation/rig/hkaPose.cpp:262
namespace ns_hkaPose_setPoseModelSpace {
class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaPose
{
public:
    void setPoseModelSpace(const hkArrayBase<hkQsTransformf>& poseModel);

private:
    enum BoneFlag { LOCAL_DIRTY = 1 };

    const hkaSkeleton* m_skeleton;
    hkArray<hkQsTransformf> m_localPose;
    hkArray<hkQsTransformf> m_modelPose;
    hkArray<unsigned int> m_boneFlags;
    hkBool m_modelInSync;
    hkBool m_localInSync;
    hkArray<float> m_floatSlotValues;
};

// src: PC_PDB_2019 0x1418bc9a0
void hkaPose::setPoseModelSpace(const hkArrayBase<hkQsTransformf>& poseModel)
{
    const hkLong numBones = m_skeleton->m_bones.getSize();
    hkString::memCpy16(m_modelPose.begin(), poseModel.begin(),
                      static_cast<int>(numBones) * (sizeof(hkQsTransformf) / 16));
    for (hkLong bone = 0; bone < numBones; ++bone) {
        m_boneFlags.begin()[bone] = LOCAL_DIRTY;
    }
    m_modelInSync = true;
    m_localInSync = false;
}
}   // namespace ns_hkaPose_setPoseModelSpace

// @f4 0x1418bca10  Havok/animation/animation/rig/hkaPose.cpp:156
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaPose_syncLocalSpace {
#define HK_DISABLE_MATH_CONSTRUCTORS


extern const hkQuadFloat32 hkMath_hkSse_floatTwo; // 2.0f in each lane
extern const hkQuadFloat32 g_vectorfConstants_18_m128_f32_0; // 0.5f in each lane

static __forceinline hkQuadFloat32 reciprocal(const hkQuadFloat32& scale)
{
    const hkQuadFloat32 estimate = _mm_rcp_ps(scale);
    const hkQuadFloat32 scaledEstimate = _mm_mul_ps(scale, estimate);
    const hkQuadFloat32 correction = _mm_sub_ps(hkMath_hkSse_floatTwo, scaledEstimate);
    return _mm_mul_ps(estimate, correction);
}

static __forceinline void invertTransform(hkQsTransformf& inverse, const hkQsTransformf& transform)
{
    inverse.m_translation.setRotatedInverseDir(transform.m_rotation, transform.m_translation);
    inverse.m_translation.setNeg<4>(inverse.m_translation);
    inverse.m_rotation.setInverse(transform.m_rotation);
    inverse.m_scale.m_quad = reciprocal(transform.m_scale.m_quad);
    inverse.m_scale.zeroComponent<3>();
}

static __forceinline void rotateDirection(hkVector4f& result, const hkQuaternionf& rotation, const hkVector4f& direction)
{
    const hkSimdFloat32 real = rotation.m_vec.getComponent<3>();
    const hkSimdFloat32 realTerm = real * real - hkSimdFloat32::convert(g_vectorfConstants_18_m128_f32_0);
    hkVector4f rotated;
    rotated.setMul(direction, realTerm);
    const hkSimdFloat32 imaginaryDot = rotation.getImag().dot<3>(direction);
    rotated.addMul(rotation.getImag(), imaginaryDot);
    hkVector4f cross;
    cross.setCross(rotation.getImag(), direction);
    rotated.addMul(cross, real);
    result.setAdd(rotated, rotated);
}

static __forceinline void multiplyTransforms(hkQsTransformf& result, const hkQsTransformf& a, const hkQsTransformf& b)
{
    hkVector4f extraTranslation;
    rotateDirection(extraTranslation, a.m_rotation, b.m_translation);
    result.m_translation.setAdd(a.m_translation, extraTranslation);
    result.m_rotation.setMul(a.m_rotation, b.m_rotation);
    result.m_scale.setMul(a.m_scale, b.m_scale);
}

static __forceinline void setRelativeTransform(hkQsTransformf& result, const hkQsTransformf& parent, const hkQsTransformf& child)
{
    hkQsTransformf inverse;
    invertTransform(inverse, parent);
    multiplyTransforms(result, inverse, child);
}


class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaPose
{
public:
    void syncLocalSpace() const;

private:
    enum BoneFlag { LOCAL_DIRTY = 1, MODEL_DIRTY = 2 };

    const hkaSkeleton* m_skeleton;
    mutable hkArray<hkQsTransformf> m_localPose;
    mutable hkArray<hkQsTransformf> m_modelPose;
    mutable hkArray<hkUint32> m_boneFlags;
    mutable hkBool m_modelInSync;
    mutable hkBool m_localInSync;
    mutable hkArray<hkFloat32> m_floatSlotValues;

    const hkQsTransformf& calculateBoneModelSpace(int bone) const;
    const hkQsTransformf& getBoneModelSpace(int bone) const
    {
        return !(m_boneFlags[bone] & MODEL_DIRTY) ? m_modelPose[bone] : calculateBoneModelSpace(bone);
    }
};

// src: PC_PDB_2019 0x1418bca10
void hkaPose::syncLocalSpace() const
{
    if (m_localInSync) {
        return;
    }

    const int numBones = m_skeleton->m_bones.getSize();
    for (int bone = 0; bone < numBones; ++bone) {
        if (m_boneFlags[bone] & LOCAL_DIRTY) {
            const hkQsTransformf& model = m_modelPose[bone];
            const hkInt16 parent = m_skeleton->m_parentIndices[bone];
            if (parent != -1) {
                const hkQsTransformf& parentModel = getBoneModelSpace(parent);
                setRelativeTransform(m_localPose[bone], parentModel, model);
            } else {
                m_localPose[bone] = model;
            }
            m_boneFlags[bone] &= ~LOCAL_DIRTY;
        }
    }

    m_localInSync = true;
}
}   // namespace ns_hkaPose_syncLocalSpace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418bccc0  Havok/animation/animation/rig/hkaPose.cpp:202
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaPose_syncModelSpace {
#define HK_DISABLE_MATH_CONSTRUCTORS


extern const hkQuadFloat32 hkMath_hkSse_floatTwo; // 2.0f in each lane
extern const hkQuadFloat32 g_vectorfConstants_18_m128_f32_0; // 0.5f in each lane

static __forceinline hkQuadFloat32 reciprocal(const hkQuadFloat32& scale)
{
    const hkQuadFloat32 estimate = _mm_rcp_ps(scale);
    const hkQuadFloat32 scaledEstimate = _mm_mul_ps(scale, estimate);
    const hkQuadFloat32 correction = _mm_sub_ps(hkMath_hkSse_floatTwo, scaledEstimate);
    return _mm_mul_ps(estimate, correction);
}

static __forceinline void invertTransform(hkQsTransformf& inverse, const hkQsTransformf& transform)
{
    inverse.m_translation.setRotatedInverseDir(transform.m_rotation, transform.m_translation);
    inverse.m_translation.setNeg<4>(inverse.m_translation);
    inverse.m_rotation.setInverse(transform.m_rotation);
    inverse.m_scale.m_quad = reciprocal(transform.m_scale.m_quad);
    inverse.m_scale.zeroComponent<3>();
}

static __forceinline void rotateDirection(hkVector4f& result, const hkQuaternionf& rotation, const hkVector4f& direction)
{
    const hkSimdFloat32 real = rotation.m_vec.getComponent<3>();
    const hkSimdFloat32 realTerm = real * real - hkSimdFloat32::convert(g_vectorfConstants_18_m128_f32_0);
    hkVector4f rotated;
    rotated.setMul(direction, realTerm);
    const hkSimdFloat32 imaginaryDot = rotation.getImag().dot<3>(direction);
    rotated.addMul(rotation.getImag(), imaginaryDot);
    hkVector4f cross;
    cross.setCross(rotation.getImag(), direction);
    rotated.addMul(cross, real);
    result.setAdd(rotated, rotated);
}

static __forceinline void multiplyTransforms(hkQsTransformf& result, const hkQsTransformf& a, const hkQsTransformf& b)
{
    hkVector4f extraTranslation;
    rotateDirection(extraTranslation, a.m_rotation, b.m_translation);
    result.m_translation.setAdd(a.m_translation, extraTranslation);
    result.m_rotation.setMul(a.m_rotation, b.m_rotation);
    result.m_scale.setMul(a.m_scale, b.m_scale);
}

static __forceinline void setRelativeTransform(hkQsTransformf& result, const hkQsTransformf& parent, const hkQsTransformf& child)
{
    hkQsTransformf inverse;
    invertTransform(inverse, parent);
    multiplyTransforms(result, inverse, child);
}


class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaPose
{
public:
    void syncLocalSpace() const;
    void syncModelSpace() const;

private:
    enum BoneFlag { LOCAL_DIRTY = 1, MODEL_DIRTY = 2, INTERNAL_FLAG1 = 8 };

    const hkaSkeleton* m_skeleton;
    mutable hkArray<hkQsTransformf> m_localPose;
    mutable hkArray<hkQsTransformf> m_modelPose;
    mutable hkArray<hkUint32> m_boneFlags;
    mutable hkBool m_modelInSync;
    mutable hkBool m_localInSync;
    mutable hkArray<hkFloat32> m_floatSlotValues;

    const hkQsTransformf& calculateBoneModelSpace(int bone) const;
    const hkQsTransformf& getBoneModelSpace(int bone) const
    {
        return !(m_boneFlags[bone] & MODEL_DIRTY) ? m_modelPose[bone] : calculateBoneModelSpace(bone);
    }
};

// src: PC_PDB_2019 0x1418bccc0
void hkaPose::syncModelSpace() const
{
    if (m_modelInSync) {
        return;
    }
    const int numBones = m_skeleton->m_bones.getSize();
    for (int bone = 0; bone < numBones; ++bone) {
        if (m_boneFlags[bone] & MODEL_DIRTY) {
            const hkQsTransformf& local = m_localPose[bone];
            const hkInt16 parent = m_skeleton->m_parentIndices[bone];
            if (parent != -1) {
                m_modelPose[bone].setMul(m_modelPose[parent], local);
            } else {
                m_modelPose[bone] = local;
            }
            m_boneFlags[bone] &= ~MODEL_DIRTY;
        }
    }
    m_modelInSync = true;
}
}   // namespace ns_hkaPose_syncModelSpace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418bce80  Havok/animation/animation/rig/hkaPose.cpp:284
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaPose_accessBoneLocalSpace {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
};
// src: Havok 2014.1 hkaPose.h:30 (layout PC_PDB_2019); helpers hkaPose.inl:29-175, HK_FORCE_INLINE = __forceinline (hkaPose.h:97,101,230-240)
class hkaPose {
public:
  hkQsTransformf &accessBoneLocalSpace(int boneIdx);
  __forceinline const hkQsTransformf &getBoneModelSpace(int boneIdx) const;
  __forceinline const hkQsTransformf &getBoneLocalSpace(int boneIdx) const;
private:
  typedef hkUint32 hkaPoseFlag;
  const hkaSkeleton *m_skeleton;
  mutable hkArray<hkQsTransformf> m_localPose;
  mutable hkArray<hkQsTransformf> m_modelPose;
  mutable hkArray<hkaPoseFlag> m_boneFlags;
  mutable hkBool m_modelInSync;
  mutable hkBool m_localInSync;
  hkArray<float> m_floatSlotValues;
  enum {
    F_BONE_LOCAL_DIRTY = 0x1,
    F_BONE_MODEL_DIRTY = 0x2,
    F_BONE_INTERNAL_FLAG1 = 0x4
  };
  __forceinline int isFlagOn(int boneIdx, hkaPoseFlag enumToCheck) const;
  __forceinline void setFlag(int boneIdx, hkaPoseFlag enumToCheck) const;
  __forceinline void clearFlag(int boneIdx, hkaPoseFlag enumToCheck) const;
  __forceinline int isFlagOnExplicit(hkaPoseFlag flag, hkaPoseFlag enumToCheck) const;
  __forceinline void setFlagExplicit(hkaPoseFlag &flag, hkaPoseFlag enumToCheck) const;
  __forceinline void clearFlagExplicit(hkaPoseFlag &flag, hkaPoseFlag enumToCheck) const;
  __forceinline void makeAllChildrenLocalSpace(int boneIdx) const;
  const hkQsTransformf &calculateBoneModelSpace(int boneIdx) const;
};

int hkaPose::isFlagOn(int boneIdx, hkaPoseFlag enumToCheck) const {
  return m_boneFlags[boneIdx] & enumToCheck;
}
void hkaPose::setFlag(int boneIdx, hkaPoseFlag enumToCheck) const {
  m_boneFlags[boneIdx] |= enumToCheck;
}
void hkaPose::clearFlag(int boneIdx, hkaPoseFlag enumToCheck) const {
  m_boneFlags[boneIdx] &= static_cast<hkaPoseFlag>(~enumToCheck);
}
int hkaPose::isFlagOnExplicit(hkaPoseFlag flag, hkaPoseFlag enumToCheck) const {
  return flag & enumToCheck;
}
void hkaPose::setFlagExplicit(hkaPoseFlag &flag, hkaPoseFlag enumToCheck) const {
  flag |= enumToCheck;
}
void hkaPose::clearFlagExplicit(hkaPoseFlag &flag, hkaPoseFlag enumToCheck) const {
  flag &= static_cast<hkaPoseFlag>(~enumToCheck);
}

const hkQsTransformf &hkaPose::getBoneModelSpace(int boneIdx) const {
  if (!isFlagOn(boneIdx, F_BONE_MODEL_DIRTY)) {
    return m_modelPose[boneIdx];
  } else {
    return calculateBoneModelSpace(boneIdx);
  }
}

const hkQsTransformf &hkaPose::getBoneLocalSpace(int boneIdx) const {
  if (!isFlagOn(boneIdx, F_BONE_LOCAL_DIRTY)) {
    return m_localPose[boneIdx];
  } else {
    const hkQsTransformf &modelFromBone = m_modelPose[boneIdx];
    const hkInt16 parentIdx = m_skeleton->m_parentIndices[boneIdx];
    if (parentIdx != -1) {
      const hkQsTransformf &modelFromParent = getBoneModelSpace(parentIdx);
      m_localPose[boneIdx].setMulInverseMul(modelFromParent, modelFromBone);
    } else {
      m_localPose[boneIdx] = modelFromBone;
    }
    clearFlag(boneIdx, F_BONE_LOCAL_DIRTY);
    return m_localPose[boneIdx];
  }
}

void hkaPose::makeAllChildrenLocalSpace(int boneIdx) const {
  const int numBones = m_skeleton->m_bones.getSize();
  setFlag(boneIdx, F_BONE_INTERNAL_FLAG1);
  {
    for (int i = boneIdx + 1; i < numBones; ++i) {
      const hkInt16 parentId = m_skeleton->m_parentIndices[i];
      if (parentId != -1 && isFlagOn(parentId, F_BONE_INTERNAL_FLAG1)) {
        getBoneLocalSpace(i);
        setFlag(i, F_BONE_INTERNAL_FLAG1);
        m_modelInSync = false;
      }
    }
  }
  {
    for (int i = boneIdx + 1; i < numBones; ++i) {
      hkaPoseFlag f = m_boneFlags[i];
      if (isFlagOnExplicit(f, F_BONE_INTERNAL_FLAG1)) {
        setFlagExplicit(f, F_BONE_MODEL_DIRTY);
        clearFlagExplicit(f, F_BONE_INTERNAL_FLAG1);
        m_boneFlags[i] = f;
      }
    }
  }
}

// src: PC_PDB_2019 0x1418bce80 (hkaPose.cpp); body per the Havok 2014 prebuilt hkaAnimation release object
hkQsTransformf &hkaPose::accessBoneLocalSpace(int boneIdx) {
  makeAllChildrenLocalSpace(boneIdx);
  getBoneLocalSpace(boneIdx);
  m_boneFlags[boneIdx] = F_BONE_MODEL_DIRTY;
  m_modelInSync = false;
  return m_localPose[boneIdx];
}
}   // namespace ns_hkaPose_accessBoneLocalSpace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418bd380  Havok/animation/animation/rig/hkaPose.cpp:300
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaPose_accessBoneModelSpace {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkaBone;
// src: RTTI class name and sibling pose layout.
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
};
// src: PC_PDB_2019 0x1418bd380
class hkaPose {
  enum BoneFlag { LocalDirty = 1, ModelDirty = 2, Descendant = 4 };
  const hkaSkeleton *m_skeleton;
  mutable hkArray<hkQsTransformf> m_localPose, m_modelPose;
  mutable hkArray<unsigned> m_boneFlags;
  mutable hkBool m_modelInSync, m_localInSync;
  hkArray<float> m_floatSlotValues;
  // src: PC_PDB_2019 0x1418bdd50
  const hkQsTransformf &calculateBoneModelSpace(int boneIdx) const;
  // src: Havok 2014.1 hkaPose.inl:86
  __forceinline const hkQsTransformf &getBoneModelSpace(int boneIdx) const {
    if (!(m_boneFlags[boneIdx] & ModelDirty))
      return m_modelPose[boneIdx];
    return calculateBoneModelSpace(boneIdx);
  }
  // src: Havok 2014.1 hkaPose.inl:99
  __forceinline const hkQsTransformf &getBoneLocalSpace(int boneIdx) const {
    if (!(m_boneFlags[boneIdx] & LocalDirty))
      return m_localPose[boneIdx];
    const hkQsTransformf &modelFromBone = m_modelPose[boneIdx];
    const short parentIdx = m_skeleton->m_parentIndices[boneIdx];
    if (parentIdx != -1) {
      const hkQsTransformf &modelFromParent = getBoneModelSpace(parentIdx);
      m_localPose[boneIdx].setMulInverseMul(modelFromParent, modelFromBone);
    } else {
      m_localPose[boneIdx] = modelFromBone;
    }
    m_boneFlags[boneIdx] &= ~unsigned(LocalDirty);
    return m_localPose[boneIdx];
  }
  // src: Havok 2014.1 hkaPose.inl:134
  __forceinline void makeAllChildrenLocalSpace(int boneIdx) const {
    const int numBones = m_skeleton->m_bones.getSize();
    m_boneFlags[boneIdx] |= Descendant;
    for (int i = boneIdx + 1; i < numBones; ++i) {
      const short parentId = m_skeleton->m_parentIndices[i];
      if (parentId != -1 && (m_boneFlags[parentId] & Descendant)) {
        getBoneLocalSpace(i);
        m_boneFlags[i] |= Descendant;
        m_modelInSync = false;
      }
    }
    for (int i = boneIdx + 1; i < numBones; ++i) {
      unsigned f = m_boneFlags[i];
      if (f & Descendant) {
        f |= ModelDirty;
        f &= ~unsigned(Descendant);
        m_boneFlags[i] = f;
      }
    }
  }
  // src: Havok 2014.1 hkaPose.inl:172
  __forceinline void makeFirstChildrenModelSpace(int boneIdx) const {
    const int numBones = m_skeleton->m_bones.getSize();
    for (int i = boneIdx + 1; i < numBones; ++i) {
      const short parentId = m_skeleton->m_parentIndices[i];
      if (parentId == boneIdx) {
        getBoneModelSpace(i);
        m_boneFlags[i] = LocalDirty;
        m_localInSync = false;
      }
    }
  }

public:
  enum PropagateOrNot { DONT_PROPAGATE, PROPAGATE };
  hkQsTransformf &accessBoneModelSpace(int boneIdx, PropagateOrNot propagateOrNot);
};
// src: PC_PDB_2019 0x1418bd380
hkQsTransformf &hkaPose::accessBoneModelSpace(int boneIdx, PropagateOrNot propagateOrNot) {
  if (!propagateOrNot)
    makeFirstChildrenModelSpace(boneIdx);
  else
    makeAllChildrenLocalSpace(boneIdx);
  getBoneModelSpace(boneIdx);
  m_boneFlags[boneIdx] = LocalDirty;
  m_localInSync = false;
  return m_modelPose[boneIdx];
}
}   // namespace ns_hkaPose_accessBoneModelSpace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418bd750  Havok/animation/animation/rig/hkaPose.cpp:326
void hkaPose_syncLocalSpace(void*);
void hkaPose_accessUnsyncedPoseLocalSpace(void*);

void hkaPose_accessSyncedPoseLocalSpace(void* apArg1)
{
    hkaPose_syncLocalSpace(apArg1);
    hkaPose_accessUnsyncedPoseLocalSpace(apArg1);
}

// @f4 0x1418bd780  Havok/animation/animation/rig/hkaPose.cpp:334
void hkaPose_syncModelSpace(void*);
void hkaPose_accessUnsyncedPoseModelSpace(void*);

void hkaPose_accessSyncedPoseModelSpace(void* apArg1)
{
    hkaPose_syncModelSpace(apArg1);
    hkaPose_accessUnsyncedPoseModelSpace(apArg1);
}

// @f4 0x1418bd7b0  Havok/animation/animation/rig/hkaPose.cpp:342
namespace ns_hkaPose_accessUnsyncedPoseLocalSpace {
struct hkaSkeleton
{
    char unk00[0x30];
    int count;
};

struct hkaPose
{
    hkaSkeleton* inner;
    char unk08[0x20];
    int* items;
    char unk30[0x08];
    uint8_t flag38;
    uint8_t flag39;
    hkaPose* accessUnsyncedPoseLocalSpace();
};

hkaPose*hkaPose::accessUnsyncedPoseLocalSpace()
{
    int count = inner->count;
    for (int i = 0; i < count; ++i)
        items[i] = 2;
    flag38 = 0;
    flag39 = 1;
    return (hkaPose*)((char*)this + 8);
}
}   // namespace ns_hkaPose_accessUnsyncedPoseLocalSpace

// @f4 0x1418bd7f0  Havok/animation/animation/rig/hkaPose.cpp:358
namespace ns_hkaPose_accessUnsyncedPoseModelSpace {

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaSkeleton {
public:
    uint8_t pad00[0x30];
    int m_numBones;
};

class hkaPose {
public:
    const hkaSkeleton* m_skeleton;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_localPose;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_modelPose;
    hkArray<unsigned int, hkContainerHeapAllocator> m_boneFlags;
    bool m_modelInSync;
    bool m_localInSync;

    hkArray<hkQsTransformf, hkContainerHeapAllocator>& accessUnsyncedPoseModelSpace();
};

// src: PC_PDB_2019 0x1418bd7f0
hkArray<hkQsTransformf, hkContainerHeapAllocator>& hkaPose::accessUnsyncedPoseModelSpace() {
    int numBones = m_skeleton->m_numBones;
    for (int i = 0; i < numBones; ++i) {
        m_boneFlags.m_data[i] = 1;
    }
    m_modelInSync = true;
    m_localInSync = false;
    return m_modelPose;
}
}   // namespace ns_hkaPose_accessUnsyncedPoseModelSpace

// @f4 0x1418bd830  Havok/animation/animation/rig/hkaPose.cpp:452
namespace ns_hkaPose_setToReferencePose {
class hkaBone;

// Havok 2014.1 hkaSkeleton.h
class hkaSkeleton : public hkReferencedObject
{
	public:
		hkStringPtr m_name;
		hkArray<hkInt16> m_parentIndices;
		hkArray<hkaBone> m_bones;
		hkArray<hkQsTransform> m_referencePose;
		hkArray<hkReal> m_referenceFloats;
		hkArray<hkStringPtr> m_floatSlots;
};

// Havok 2014.1 hkaPose.h
class hkaPose
{
	public:
		void setToReferencePose();

		typedef hkUint32 hkaPoseFlag;

		const hkaSkeleton* m_skeleton;
		mutable hkArray<hkQsTransform> m_localPose;
		mutable hkArray<hkQsTransform> m_modelPose;
		mutable hkArray<hkaPoseFlag> m_boneFlags;
		mutable hkBool m_modelInSync;
		mutable hkBool m_localInSync;
		hkArray<hkReal> m_floatSlotValues;

		enum
		{
			F_BONE_LOCAL_DIRTY = 0x1,
			F_BONE_MODEL_DIRTY = 0x2,
		};
};

// src: PC_PDB_2019 0x1418bd830
void hkaPose::setToReferencePose()
{
	hkString::memCpy16(m_localPose.begin(), m_skeleton->m_referencePose.begin(), m_skeleton->m_bones.getSize() * (sizeof(hkQsTransform) / 16));

	for (int i = 0; i < m_skeleton->m_bones.getSize(); i++)
	{
		m_boneFlags[i] = F_BONE_MODEL_DIRTY;
	}

	m_modelInSync = false;
	m_localInSync = true;

	for (int f = 0; f < m_skeleton->m_floatSlots.getSize(); f++)
	{
		m_floatSlotValues[f] = 0.0f;
	}
}
}   // namespace ns_hkaPose_setToReferencePose

// @f4 0x1418bd8d0  Havok/animation/animation/rig/hkaPose.cpp:474
namespace ns_hkaPose_enforceSkeletonConstraintsLocalSpace {
// Havok 2014.1 hkaBone.h
class hkaBone
{
	public:
		hkStringPtr m_name;
		hkBool m_lockTranslation;
};

// Havok 2014.1 hkaSkeleton.h
class hkaSkeleton : public hkReferencedObject
{
	public:
		hkStringPtr m_name;
		hkArray<hkInt16> m_parentIndices;
		hkArray<hkaBone> m_bones;
		hkArray<hkQsTransform> m_referencePose;
		hkArray<hkReal> m_referenceFloats;
		hkArray<hkStringPtr> m_floatSlots;
};

// Havok 2014.1 hkaPose.h
class hkaPose
{
	public:
		void syncLocalSpace() const;
		void enforceSkeletonConstraintsLocalSpace();

	private:
		typedef hkUint32 hkaPoseFlag;

		const hkaSkeleton* m_skeleton;
		mutable hkArray<hkQsTransform> m_localPose;
		mutable hkArray<hkQsTransform> m_modelPose;
		mutable hkArray<hkaPoseFlag> m_boneFlags;
		mutable hkBool m_modelInSync;
		mutable hkBool m_localInSync;
		hkArray<hkReal> m_floatSlotValues;

		enum
		{
			F_BONE_LOCAL_DIRTY = 0x1,
			F_BONE_MODEL_DIRTY = 0x2,
			F_BONE_INTERNAL_FLAG1 = 0x4,
			F_BONE_INTERNAL_FLAG2 = 0x8,
			F_BONE_INTERNAL_FLAG3 = 0x10,
			M_BONE_INTERNAL_FLAGS = F_BONE_INTERNAL_FLAG1 | F_BONE_INTERNAL_FLAG2 | F_BONE_INTERNAL_FLAG3
		};

		// Havok 2014.1 hkaPose.inl
		__forceinline int isFlagOn(int boneIdx, hkaPoseFlag enumToCheck) const
		{
			return m_boneFlags[boneIdx] & enumToCheck;
		}

		__forceinline void setFlag(int boneIdx, hkaPoseFlag enumToCheck) const
		{
			m_boneFlags[boneIdx] |= enumToCheck;
		}

		__forceinline void clearInternalFlags() const
		{
			const int numBones = m_boneFlags.getSize();
			for (int i = 0; i < numBones; ++i)
			{
				m_boneFlags[i] &= (~M_BONE_INTERNAL_FLAGS);
			}
		}
};

// src: PC_PDB_2019 0x1418bd8d0
void hkaPose::enforceSkeletonConstraintsLocalSpace()
{
	const int numBones = m_skeleton->m_bones.getSize();

	syncLocalSpace();

	for (int boneIdx = 0; boneIdx < numBones; boneIdx++)
	{
		const hkaBone& bone = m_skeleton->m_bones[boneIdx];
		if (bone.m_lockTranslation)
		{
			m_localPose[boneIdx].m_translation = m_skeleton->m_referencePose[boneIdx].m_translation;
			setFlag(boneIdx, F_BONE_MODEL_DIRTY);
			setFlag(boneIdx, F_BONE_INTERNAL_FLAG1);
		}
		else
		{
			const hkInt16 parentIdx = m_skeleton->m_parentIndices[boneIdx];
			if ((parentIdx != -1) && isFlagOn(parentIdx, F_BONE_INTERNAL_FLAG1))
			{
				setFlag(boneIdx, F_BONE_MODEL_DIRTY);
				setFlag(boneIdx, F_BONE_INTERNAL_FLAG1);
			}
		}
	}

	clearInternalFlags();
}
}   // namespace ns_hkaPose_enforceSkeletonConstraintsLocalSpace

// @f4 0x1418bdb20  Havok/animation/animation/rig/hkaPose.cpp:564
namespace ns_hkaPose_getModelSpaceAabb {
// src: PC_PDB_2019 0x1418bdb20
// The bounding box of a pose in the skeleton's model space: starts empty, makes sure the model pose is
// up to date, then grows over the translation of every bone's model-space transform.

extern __m128 g_vectorfConstants_33_m128_f32_0;    // FLT_MAX in every lane


template <typename T>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;                 // 0x00
    int m_size;                // 0x08
    int m_capacityAndFlags;    // 0x0c
};

struct hkBone;


class hkaSkeleton
{
public:
    void* m_vtable;                             // 0x00
    int m_referenceCount;                       // 0x08
    int m_pad0c;                                // 0x0c
    const char* m_name;                         // 0x10
    hkArray<short> m_parentIndices;             // 0x18
    hkArray<hkBone> m_bones;                    // 0x28
    hkArray<hkQsTransformf> m_referencePose;    // 0x38
};

class hkaPose
{
public:
    void getModelSpaceAabb(hkAabb& aabbOut) const;
    void syncModelSpace() const;

    const hkaSkeleton* m_skeleton;              // 0x00
    hkArray<hkQsTransformf> m_localPose;        // 0x08
    hkArray<hkQsTransformf> m_modelPose;        // 0x18
    hkArray<unsigned int> m_boneFlags;          // 0x28
    hkBool m_modelInSync;                       // 0x38
    hkBool m_localInSync;                       // 0x39
    hkArray<float> m_floatSlotValues;           // 0x40
};

void hkaPose::getModelSpaceAabb(hkAabb& aabbOut) const
{
    aabbOut.setEmpty();

    const int numBones = m_skeleton->m_bones.m_size;

    syncModelSpace();

    for (int i = 0; i < numBones; ++i)
    {
        const hkVector4f& translation = m_modelPose[i].m_translation;
        aabbOut.m_min.m_quad = _mm_min_ps(aabbOut.m_min.m_quad, translation.m_quad);
        aabbOut.m_max.m_quad = _mm_max_ps(aabbOut.m_max.m_quad, translation.m_quad);
    }
}
}   // namespace ns_hkaPose_getModelSpaceAabb

// @f4 0x1418bdbc0  Havok/animation/animation/rig/hkaPose.cpp:41
namespace ns_hkaPose_init {
// 0x1418bdbc0

extern char hkContainerHeapAllocator_s_alloc[];

struct hkaSkeleton {
    char pad00[0x30];
    int32_t numBones;
    char pad34[0x2c];
    int32_t numFloats;
};

class hkaPose {
public:
    const hkaSkeleton* skeleton;
    hkArrayBase<hkQsTransformf> modelPose;
    hkArrayBase<hkQsTransformf> localPose;
    hkArrayBase<uint32_t> boneFlags;
    char pad38[0x08];
    hkArrayBase<float> floatSlotValues;

    void setPoseLocalSpace(const hkArrayBase<hkQsTransformf>& pose);
    void setPoseModelSpace(const hkArrayBase<hkQsTransformf>& pose);
};

extern "C" void hkaPose_init(hkaPose* self, int32_t space, void*, const hkArrayBase<hkQsTransformf>& pose) {
    hkMemoryAllocator& alloc = *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    int32_t numBones = self->skeleton->numBones;
    self->localPose._setSize(alloc, numBones);
    self->modelPose._setSize(alloc, numBones);
    self->boneFlags._setSize(alloc, numBones);

    if (space == 1) {
        self->setPoseLocalSpace(pose);
    } else {
        self->setPoseModelSpace(pose);
    }

    int32_t numFloats = self->skeleton->numFloats;
    int32_t rounded = (numFloats + 3) & ~3;
    self->floatSlotValues._reserveExactly(alloc, rounded);
    self->floatSlotValues._setSize(alloc, self->skeleton->numFloats, 0.0f);
}
}   // namespace ns_hkaPose_init

// @f4 0x1418bdd50  Havok/animation/animation/rig/hkaPose.cpp:78
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS


extern const hkQuadFloat32 hkMath_hkSse_floatTwo; // 2.0f in each lane
extern const hkQuadFloat32 g_vectorfConstants_18_m128_f32_0; // 0.5f in each lane

static __forceinline hkQuadFloat32 reciprocal(const hkQuadFloat32& scale)
{
    const hkQuadFloat32 estimate = _mm_rcp_ps(scale);
    const hkQuadFloat32 scaledEstimate = _mm_mul_ps(scale, estimate);
    const hkQuadFloat32 correction = _mm_sub_ps(hkMath_hkSse_floatTwo, scaledEstimate);
    return _mm_mul_ps(estimate, correction);
}

static __forceinline void invertTransform(hkQsTransformf& inverse, const hkQsTransformf& transform)
{
    inverse.m_translation.setRotatedInverseDir(transform.m_rotation, transform.m_translation);
    inverse.m_translation.setNeg<4>(inverse.m_translation);
    inverse.m_rotation.setInverse(transform.m_rotation);
    inverse.m_scale.m_quad = reciprocal(transform.m_scale.m_quad);
    inverse.m_scale.zeroComponent<3>();
}

static __forceinline void rotateDirection(hkVector4f& result, const hkQuaternionf& rotation, const hkVector4f& direction)
{
    const hkSimdFloat32 real = rotation.m_vec.getComponent<3>();
    const hkSimdFloat32 realTerm = real * real - hkSimdFloat32::convert(g_vectorfConstants_18_m128_f32_0);
    hkVector4f rotated;
    rotated.setMul(direction, realTerm);
    const hkSimdFloat32 imaginaryDot = rotation.getImag().dot<3>(direction);
    rotated.addMul(rotation.getImag(), imaginaryDot);
    hkVector4f cross;
    cross.setCross(rotation.getImag(), direction);
    rotated.addMul(cross, real);
    result.setAdd(rotated, rotated);
}

static __forceinline void multiplyTransforms(hkQsTransformf& result, const hkQsTransformf& a, const hkQsTransformf& b)
{
    hkVector4f extraTranslation;
    rotateDirection(extraTranslation, a.m_rotation, b.m_translation);
    result.m_translation.setAdd(a.m_translation, extraTranslation);
    result.m_rotation.setMul(a.m_rotation, b.m_rotation);
    result.m_scale.setMul(a.m_scale, b.m_scale);
}

static __forceinline void setRelativeTransform(hkQsTransformf& result, const hkQsTransformf& parent, const hkQsTransformf& child)
{
    hkQsTransformf inverse;
    invertTransform(inverse, parent);
    multiplyTransforms(result, inverse, child);
}


class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaPose
{
public:
    void syncLocalSpace() const;
    void syncModelSpace() const;

private:
    enum BoneFlag { LOCAL_DIRTY = 1, MODEL_DIRTY = 2, INTERNAL_FLAG1 = 8 };

    const hkaSkeleton* m_skeleton;
    mutable hkArray<hkQsTransformf> m_localPose;
    mutable hkArray<hkQsTransformf> m_modelPose;
    mutable hkArray<hkUint32> m_boneFlags;
    mutable hkBool m_modelInSync;
    mutable hkBool m_localInSync;
    mutable hkArray<hkFloat32> m_floatSlotValues;

    const hkQsTransformf& calculateBoneModelSpace(int bone) const;
    const hkQsTransformf& getBoneModelSpace(int bone) const
    {
        return !(m_boneFlags[bone] & MODEL_DIRTY) ? m_modelPose[bone] : calculateBoneModelSpace(bone);
    }
};

// src: PC_PDB_2019 0x1418bdd50
const hkQsTransformf& hkaPose::calculateBoneModelSpace(int theBoneIdx) const
{
    int rootIdx = theBoneIdx;
    while (m_boneFlags[rootIdx] & MODEL_DIRTY) {
        const hkInt16 parentIdx = m_skeleton->m_parentIndices[rootIdx];
        if (parentIdx == -1) {
            m_modelPose[rootIdx] = m_localPose[rootIdx];
            m_boneFlags[rootIdx] &= ~MODEL_DIRTY;
            break;
        }
        m_boneFlags[rootIdx] |= INTERNAL_FLAG1;
        rootIdx = parentIdx;
    }
    for (int bone = rootIdx + 1; bone <= theBoneIdx; ++bone) {
        if (m_boneFlags[bone] & INTERNAL_FLAG1) {
            const hkInt16 parentIdx = m_skeleton->m_parentIndices[bone];
            m_modelPose[bone].setMul(m_modelPose[parentIdx], m_localPose[bone]);
            m_boneFlags[bone] &= ~(MODEL_DIRTY | INTERNAL_FLAG1);
        }
    }
    return m_modelPose[theBoneIdx];
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418bdfa0  Havok/animation/animation/rig/hkaPose.cpp:376
struct Flags {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t* flags;
    uint8_t unk30;
    uint8_t unk31;
    uint8_t unk32;
    uint8_t unk33;
    uint8_t unk34;
    uint8_t unk35;
    uint8_t unk36;
    uint8_t unk37;
    uint8_t flag38;
    uint8_t flag39;
};

struct Header {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    int32_t count30;
};

struct Result {
    uint8_t value;
};

Result* hkaPose_checkPoseValidity(Flags* obj, Result* result)
{
    Header* header = *(Header**)obj;
    int32_t count = header->count30;

    for (int32_t i = 0; i < count; ++i) {
        uint32_t f = obj->flags[i];
        if ((f & 1) && (f & 2)) {
            result->value = 0;
            return result;
        }
    }

    if (obj->flag39) {
        for (int32_t i = 0; i < count; ++i) {
            if (obj->flags[i] & 1) {
                result->value = 0;
                return result;
            }
        }
    }

    if (obj->flag38) {
        for (int32_t i = 0; i < count; ++i) {
            if (obj->flags[i] & 2) {
                result->value = 0;
                return result;
            }
        }
    }

    result->value = 1;
    return result;
}

// @f4 0x1418be050  Havok/animation/animation/rig/hkaPose.cpp:422
namespace ns_hkaPose_checkPoseTransformsValidity {
// src: PC_PDB_2019 0x1418be050
// Havok/Animation/Animation/Rig/hkaPose.cpp: a pose is valid when no bone is dirty in both spaces and
// every clean transform (model or local) is finite and normalized.


// src: PC_PDB_2019 (hkaBone)
struct hkaBone;

// src: PC_PDB_2019 (hkaSkeleton, reduced)
class hkaSkeleton
{
public:
    char m_pad[0x28];
    hkArray<hkaBone> m_bones;       // 0x28
};

// src: PC_PDB_2019 (hkaPose, reduced)
class hkaPose
{
public:
    enum PoseFlags
    {
        F_BONE_LOCAL_DIRTY = 0x1,
        F_BONE_MODEL_DIRTY = 0x2
    };

    hkBool checkPoseTransformsValidity() const;

    const hkaSkeleton* m_skeleton;          // 0x00
    hkArray<hkQsTransformf> m_localPose;    // 0x08
    hkArray<hkQsTransformf> m_modelPose;    // 0x18
    hkArray<unsigned int> m_boneFlags;      // 0x28
    bool m_modelInSync;                     // 0x38
    bool m_localInSync;                     // 0x39
    hkArray<float> m_floatSlotValues;       // 0x40
};

hkBool hkaPose::checkPoseTransformsValidity() const
{
    const int numBones = m_skeleton->m_bones.getSize();
    for (int i = 0; i < numBones; i++)
    {
        const unsigned int flags = m_boneFlags[i];
        if ((flags & F_BONE_MODEL_DIRTY) && (flags & F_BONE_LOCAL_DIRTY))
        {
            return false;
        }
        if (!(flags & F_BONE_MODEL_DIRTY))
        {
            if (!m_modelPose[i].isOk())
            {
                return false;
            }
        }
        if (!(m_boneFlags[i] & F_BONE_LOCAL_DIRTY))
        {
            if (!m_localPose[i].isOk())
            {
                return false;
            }
        }
    }
    return true;
}
}   // namespace ns_hkaPose_checkPoseTransformsValidity

// @f4 0x1418be120  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_float_reserveExactly {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h
// src: PC_PDB_2019 0x1418be120 (struct hkResult hkArrayBase<float>::_reserveExactly(class hkMemoryAllocator &,int)); 0x1414d7140 (hkArrayUtil::_reserve)



struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserveExactly(hkMemoryAllocator& alloc, int n);

    uint8_t unknown000[0xc];
    int m_capacityAndFlags;
};

template <typename T>
hkResult hkArrayBase<T>::_reserveExactly(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n)
    {
        return hkArrayUtil::_reserve(alloc, this, n, sizeof(T));
    }

    return HK_SUCCESS;
}

template hkResult hkArrayBase<float>::_reserveExactly(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_float_reserveExactly

// @f4 0x1418be1c0  Havok/animation/animation/rig/hkaPose.inl:173
extern void hkaPose_calculateBoneModelSpace(uint64_t, uint32_t);

void hkaPose_makeFirstChildrenModelSpace(int64_t *self,int boneIdx)
{
  int value1;
  int64_t value2;
  int value3;

  value3 = boneIdx + 1;
  value1 = *(int *)(*self + 0x30);
  for (value2 = (int64_t)value3; value2 < value1; value2 = value2 + 1) {
    if (*(short *)(*(int64_t *)(*self + 0x18) + value2 * 2) == boneIdx) {
      if ((*(uint8_t *)(self[5] + value2 * 4) & 2) != 0) {
        hkaPose_calculateBoneModelSpace((uint64_t)(self), (uint32_t)(value3));
      }
      *(uint32_t *)(self[5] + value2 * 4) = 1;
      *(uint8_t *)&((fields::hkaPose *)self)->m_localInSync_m_bool = 0;
    }
    value3 = value3 + 1;
  }
  return;
}

// @f4 0x1418be260  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_float_hkContainerHeapAllocator_reserveExactly {
// The static member hkContainerHeapAllocator::s_alloc, declared as a placeholder global because the checker binds only placeholders.

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1418be260 (struct hkResult hkArray<float,struct hkContainerHeapAllocator>::reserveExactly(int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hkMemoryAllocator;


struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserveExactly(hkMemoryAllocator& alloc, int n);

    uint8_t unknown000[0xc];
    int m_capacityAndFlags;
};

template <typename T>
hkResult hkArrayBase<T>::_reserveExactly(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n)
    {
        return hkArrayUtil::_reserve(alloc, this, n, sizeof(T));
    }

    return HK_SUCCESS;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    hkResult reserveExactly(int size);
};

template <typename T, typename Allocator>
hkResult hkArray<T, Allocator>::reserveExactly(int size)
{
    return hkArrayBase<T>::_reserveExactly(AllocatorType().get(this), size);
}

template hkResult hkArray<float, hkContainerHeapAllocator>::reserveExactly(int size);
}   // namespace ns_hkArray_float_hkContainerHeapAllocator_reserveExactly
