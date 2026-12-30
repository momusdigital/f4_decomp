// Functions of Havok/behavior/custom/modifier/bslookat/BSLookAtModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <new>
#include "shared/hkbGeneratorPartitionInfo.h"

// @f4 0x141f6cae0  Havok/behavior/custom/modifier/bslookat/BSLookAtModifier.cpp:65
namespace ns_BSLookAtModifier_ctor {
class hkbVariableBindingSet : public hkReferencedObject {};
class hkbBindable : public hkReferencedObject {
public:
 hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
 hkArray<hkbBindable*> m_cachedBindables;
 hkBool m_areBindablesCached,m_hasEnableChanged;
};
enum hkbNodeType { NODE_BS_LOOK_AT_MODIFIER=116 };
class hkbNodeInfo;
class hkbNode : public hkbBindable {
public:
 enum CloneState { CLONE_DEFAULT=0 };
 hkbNode(hkbNodeType);
 hkUlong m_userData;
 hkStringPtr m_name;
 hkUint16 m_id;
 hkEnum<CloneState,signed char> m_cloneState;
 hkEnum<hkbNodeType,unsigned char> m_type;
 hkbNodeInfo* m_nodeInfo;
};
class hkbModifier : public hkbNode {
public:
 hkbModifier(hkbNodeType type):hkbNode(type),m_enable(true) {}
 hkBool m_enable,m_padModifier[3];
};
struct BSLookAtModifierBoneData {
 enum AXIS_COLOR { AXIS_RED=0 };
 short m_index;
 hkVector4f m_fwdAxisLS,m_upAxisLS;
 hkBool m_specifyAxesByColor;
 hkEnum<AXIS_COLOR,signed char> m_forwardAxisColor,m_upAxisColor;
 float m_limitAngleDegrees,m_limitAngleDegreesLeft,m_limitAngleDegreesRight,m_limitAngleDegreesUp,m_limitAngleDegreesDown;
 float m_onGain,m_offGain,m_onLeadIn,m_offLeadIn;
 hkBool m_rotateAboutAxes,m_enabled,m_drawDebugInfo;
 hkVector4f m_axisFwdLS,m_axisUpLS,m_axisSideLS,m_currentFwdAxisLS;
 hkQuaternionf m_currentRotMS;
 float m_currentGain;
 hkQsTransformf m_defaultRefTransformMS,m_defaultRefTransformLS;
 float m_defaultOffsetFwd,m_defaultOffsetVert;
 hkQsTransformf m_customRefTransformMS,m_customRefTransformLS;
 float m_customOffsetFwd,m_customOffsetVert;
 hkQsTransformf m_currentRefTransformMS,m_currentRefTransformLS;
 float m_currentOffsetFwd,m_currentOffsetVert;
 BSLookAtModifierBoneData();
};
class hkbEventPayload;
class hkbEventBase {
public:
 int m_id;
 hkbEventPayload* m_payload;
 hkbEventBase():m_id(-1),m_payload(0) {}
};
class hkbEventProperty : public hkbEventBase {};
class BSLookAtModifier : public hkbModifier {
public:
 enum TARGET { TARGET_DEFAULT=0 };
 enum CHARACTER_TYPE { CHARACTER_DEFAULT=0 };
 BSLookAtModifier();
 virtual ~BSLookAtModifier();
 hkBool m_additive,m_clampAdditive;
 hkEnum<TARGET,signed char> m_target;
 hkBool m_HeadTrackingOn1,m_HeadTrackingOn2;
 hkEnum<CHARACTER_TYPE,signed char> m_characterType;
 BSLookAtModifierBoneData m_rootBone;
 hkArray<BSLookAtModifierBoneData> m_bones,m_eyeBones;
 hkBool m_useIndividualLimitAngles;
 float m_limitAngleThresholdDegrees;
 hkBool m_continueLookOutsideOfLimit;
 float m_onGain,m_offGain,m_onLeadIn,m_offLeadIn;
 hkBool m_useBoneGains;
 float m_refPoseBlendGain;
 int m_restoreDefaultRefPosEventId;
 hkVector4f m_targetLocation;
 hkBool m_targetOutsideLimits;
 hkbEventProperty m_targetOutOfLimitEvent;
 int m_snapToTargetEventId;
 hkBool m_lookActive,m_modificationActive;
 float m_lookAtCameraX,m_lookAtCameraY,m_lookAtCameraZ;
 hkBool m_drawDebugInfo,m_prevLookAtTarget,m_targetOutsideLimitsPrev,m_buseCustomRefPose;
 float m_refPoseGain;
 hkBool m_snapToTarget;
 float m_timeStep;
 hkBool m_curLookAtTarget;
 hkVector4f m_curTargetLocation;
 hkBool m_ballBonesValid;
};
static_assert(sizeof(BSLookAtModifierBoneData)==528,"bone layout");
static_assert(sizeof(BSLookAtModifier)==816,"modifier layout");
// src: PC_PDB_2019 0x141f6cae0
BSLookAtModifier::BSLookAtModifier():hkbModifier(NODE_BS_LOOK_AT_MODIFIER),
 m_additive(false),m_clampAdditive(false),m_target(TARGET_DEFAULT),
 m_HeadTrackingOn1(true),m_HeadTrackingOn2(true),m_characterType(CHARACTER_DEFAULT),
 m_useIndividualLimitAngles(false),m_limitAngleThresholdDegrees(0),m_continueLookOutsideOfLimit(false),
 m_onGain(0.05f),m_offGain(0.05f),m_onLeadIn(1),m_offLeadIn(1),m_useBoneGains(false),
 m_refPoseBlendGain(0.05f),m_restoreDefaultRefPosEventId(-1),m_targetLocation(hkVector4f(0.0f,0.0f,0.0f,0.0f)),m_targetOutsideLimits(false),
 m_snapToTargetEventId(-1),m_lookActive(false),m_modificationActive(false),
 m_lookAtCameraX(0),m_lookAtCameraY(0),m_lookAtCameraZ(0),m_drawDebugInfo(false),
 m_prevLookAtTarget(false),m_targetOutsideLimitsPrev(false),m_buseCustomRefPose(false),
 m_refPoseGain(1),m_snapToTarget(false),m_timeStep(0),m_curLookAtTarget(false),m_curTargetLocation(hkVector4f(0.0f,0.0f,0.0f,0.0f)),m_ballBonesValid(false)
{


 m_userData=0;
}

}   // namespace ns_BSLookAtModifier_ctor

// @f4 0x141f6ccb0  Havok/behavior/custom/modifier/bslookat/BSLookAtModifier.cpp:144
namespace ns_BSLookAtModifier_activate {
// src: PC_PDB_2019 0x141f6ccb0
union PackedReferenceCount{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;};
class hkReferencedObject{public:virtual void slot0();virtual void slot1();virtual void getClassType();virtual void DeleteThis();PackedReferenceCount count;void Add(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;++next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);}}void Drop(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);PackedReferenceCount result;result.bits=after;if(result.fields.references==0)DeleteThis();}}};
class hkaSkeleton:public hkReferencedObject{public:void*f10;void*f18;void*f20;void*f28;int boneCount;int boneCapacity;void*referencePose;};
template<class T>class hkRefPtr{public:T*p;hkRefPtr(T*value=0):p(value){if(p)p->Add();}hkRefPtr(const hkRefPtr&other){if(other.p)other.p->Add();p=other.p;}~hkRefPtr(){if(p)p->Drop();}};
class hkbCharacterSetup{public:void*f0;void*f8;void*f10;void*f18;hkRefPtr<hkaSkeleton>m_skeleton;};class hkbCharacter{public:void*f0;void*f8;void*f10;void*f18;void*f20;void*f28;int boneCount;int boneCapacity;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70; hkbCharacterSetup*m_setup;};

class hkbContext{public:hkbCharacter*m_character;};
struct BSLookAtModifierBoneData {
 short bone; unsigned char unknown02[0xc0-2]; float transform[24];
 float forwardAngle,verticalAngle; unsigned char unknown128[0x200-0x128];
 float currentForward,currentVertical; unsigned char unknown208[8];
 void Init(hkaSkeleton*);
};
void BSLookAtModifierUtils_GetBoneAngleOffsetFwd(BSLookAtModifierBoneData*,float*,BSLookAtModifierBoneData*,float*,float*);
void BSLookAtModifierUtils_GetBoneAngleOffsetVert(BSLookAtModifierBoneData*,float*,BSLookAtModifierBoneData*,float*,float*);
struct BoneArray{BSLookAtModifierBoneData*data;int size,capacity;};
class BSLookAtModifier {public:
 virtual void activate(const hkbContext&);
 unsigned char unknown08[0x60-8]; BSLookAtModifierBoneData m_rootBone;
 BoneArray m_bones,m_eyeBones; unsigned char unknown290[0x2d0-0x290];
 bool m_targetOutsideLimits; unsigned char unknown2d1[0x2fe-0x2d1];
 bool m_targetOutsideLimitsPrev; unsigned char unknown2ff[0x308-0x2ff];
 float m_timeStep; unsigned char unknown30c[0x320-0x30c]; hkBool m_ballBonesValid;
};
void BSLookAtModifier::activate(const hkbContext&arContext){
 m_timeStep=0; m_targetOutsideLimits=false;m_targetOutsideLimitsPrev=false;
 hkaSkeleton*skeleton=(arContext.m_character->m_setup?arContext.m_character->m_setup->m_skeleton:hkRefPtr<hkaSkeleton>()).p;
 int count=skeleton?skeleton->boneCount:0;
 m_ballBonesValid=true;
 for(int i=0;i<m_bones.size;++i){if(!m_ballBonesValid)break;m_ballBonesValid=m_bones.data[i].bone<count;}
 for(int i=0;i<m_eyeBones.size;++i){if(!m_ballBonesValid)break;m_ballBonesValid=m_eyeBones.data[i].bone<count;}
 if(skeleton){
 if(m_rootBone.bone>=0&&m_rootBone.bone<count)m_rootBone.Init(skeleton);
 for(int i=0;i<m_bones.size;++i){
 BSLookAtModifierBoneData&bone=m_bones.data[i];bone.Init(skeleton);
 BSLookAtModifierBoneData&previous=i==0?m_rootBone:m_bones.data[i-1];
 if(previous.bone>=0&&previous.bone<count){
 BSLookAtModifierUtils_GetBoneAngleOffsetFwd(&bone,bone.transform,&previous,previous.transform,&bone.forwardAngle);
 BSLookAtModifierUtils_GetBoneAngleOffsetVert(&bone,bone.transform,&previous,previous.transform,&bone.verticalAngle);
 bone.currentForward=bone.forwardAngle;bone.currentVertical=bone.verticalAngle;
 }
 }
 for(int i=0;i<m_eyeBones.size;++i)m_eyeBones.data[i].Init(skeleton);
 }
}
}   // namespace ns_BSLookAtModifier_activate

// @f4 0x141f6d5c0  Havok/behavior/custom/modifier/bslookat/BSLookAtModifier.cpp:316
namespace ns_BSLookAtModifier_modify {
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
  hkArray<float> m_referenceFloats;
  hkArray<hkStringPtr> m_floatSlots;
};

class hkaPose {
public:
  const hkaSkeleton *m_skeleton;
  hkArray<hkQsTransformf> m_localPose, m_modelPose;
  hkArray<unsigned> m_boneFlags;
  hkBool m_modelInSync, m_localInSync;
  hkArray<float> m_floatSlotValues;

  __forceinline hkaPose(const hkaSkeleton *skel, char *storage)
      : m_skeleton(skel),
        m_localPose(reinterpret_cast<hkQsTransformf *>(storage),
                    skel->m_bones.getSize(), skel->m_bones.getSize()),
        m_modelPose(reinterpret_cast<hkQsTransformf *>(storage) +
                        skel->m_bones.getSize(),
                    skel->m_bones.getSize(), skel->m_bones.getSize()),
        m_boneFlags(reinterpret_cast<unsigned *>(m_modelPose.begin() +
                                                 skel->m_bones.getSize()),
                    skel->m_bones.getSize(), skel->m_bones.getSize()),
        m_modelInSync(false), m_localInSync(false),
        m_floatSlotValues(reinterpret_cast<float *>(m_boneFlags.begin() +
                                                    skel->m_bones.getSize()),
                          skel->m_floatSlots.getSize(),
                          (skel->m_floatSlots.getSize() + 3) & ~3) {}
  ~hkaPose();
};

extern hkArray<hkQsTransformf> &hkaPose_accessUnsyncedPoseLocalSpace(hkaPose *self);
class hkbGeneratorOutput {
public:
  enum StandardTracks {
    TRACK_WORLD_FROM_MODEL,
    TRACK_EXTRACTED_MOTION,
    TRACK_POSE
  };

  struct TrackHeader {
    hkInt16 m_capacity;
    hkInt16 m_numData;
    hkInt16 m_dataOffset;
    hkInt16 m_elementSizeBytes;
    hkFloat32 m_onFraction;
    hkInt8 m_flags;
    hkInt8 m_type;
  };
  struct Tracks {
    int m_numBytes;
    int m_numTracks;
    char m_masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  };

  __forceinline const hkQsTransformf *
  getTrackDataQsTransform(int trackId) const {
    return reinterpret_cast<const hkQsTransformf *>(
        reinterpret_cast<char *>(m_tracks) +
        m_tracks->m_trackHeaders[trackId].m_dataOffset);
  }
  bool hasTrack(int track) const {
    return track < m_tracks->m_numTracks &&
           !(m_tracks->m_trackHeaders[track].m_flags & 16);
  }
  struct ConstTrack {
    const TrackHeader *header;
    const hkQsTransformf *data;
    ConstTrack(const TrackHeader &h, const hkQsTransformf *p)
        : header(&h), data(p) {}
    const hkQsTransformf *transforms() const { return data; }
    int count() const { return header->m_numData; }
  };
  ConstTrack getTrack(int id) const {
    return ConstTrack(m_tracks->m_trackHeaders[id],
                      getTrackDataQsTransform(id));
  }
  const float *getBoneWeights() const {
    ConstTrack track = getTrack(TRACK_POSE);
    return reinterpret_cast<const float *>(track.transforms() + track.count());
  }
  int getNumBoneWeights() const {
    if (hasTrack(TRACK_POSE))
      return getTrack(TRACK_POSE).count() + 1;
    return 0;
  }
  __forceinline const hkbGeneratorPartitionInfo &getPartitionInfo() const {
    return *reinterpret_cast<const hkbGeneratorPartitionInfo *>(
        getBoneWeights() +
        (static_cast<hkLong>(getNumBoneWeights() + 3) & ~hkLong(3)));
  }
  __forceinline int getNumPoseLocal() const {
    return hasTrack(TRACK_POSE) ? m_tracks->m_trackHeaders[TRACK_POSE].m_numData
                                : 0;
  }
  __forceinline hkBool isValid(int id) const {
    if (hasTrack(id))
      return !(m_tracks->m_trackHeaders[id].m_onFraction <= 0.0f);
    return false;
  }
  Tracks *m_tracks;
};

struct hkbCharacterSetup {
  char m_setupData[0x20];
  const hkaSkeleton *m_animationSkeleton;
};
struct hkbCharacter {
  char m_characterState[0x78];
  hkbCharacterSetup *m_setup;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  const hkaSkeleton *skeleton() const {
    return m_character->m_setup->m_animationSkeleton;
  }
};

struct BSLookAtModifierBoneData {
  short m_index;
  char axesAndGains[190];
  hkQsTransformf m_defaultRefTransformMS, m_defaultRefTransformLS;
  float m_defaultOffsetFwd, m_defaultOffsetVert;
  hkQsTransformf m_customRefTransformMS, m_customRefTransformLS;
  float m_customOffsetFwd, m_customOffsetVert;
  hkQsTransformf m_currentRefTransformMS, m_currentRefTransformLS;
  float m_currentOffsetFwd, m_currentOffsetVert;
};
class BSLookAtModifier {
public:
  virtual void modify(const hkbContext &, hkbGeneratorOutput &);
  char modifierState[0x50];
  hkBool m_additive, m_clampAdditive;
  signed char m_target;
  hkBool m_HeadTrackingOn1, m_HeadTrackingOn2;
  signed char m_characterType;
  BSLookAtModifierBoneData m_rootBone;
  hkArray<BSLookAtModifierBoneData> m_bones, m_eyeBones;
  char limitAndTargetSettings[111];
  hkBool m_buseCustomRefPose;
  float m_refPoseGain;
  hkBool m_snapToTarget;
  float m_timeStep;
  hkBool m_curLookAtTarget;
  hkVector4f m_curTargetLocation;
  hkBool m_ballBonesValid;
};
class hkbLodUtils {
public:
  static void initPoseFromPartialPoseLocal(const hkbGeneratorOutput &,
                                           const hkaSkeleton *,
                                           const hkbGeneratorPartitionInfo &,
                                           hkQsTransformf *, int);
};
class BSLookAtModifierUtils {
public:
  static void GetBoneAngleOffsetFwd(const BSLookAtModifierBoneData &,
                                    const hkQsTransformf &,
                                    const BSLookAtModifierBoneData &,
                                    const hkQsTransformf &, float &);
  static void GetBoneAngleOffsetVert(const BSLookAtModifierBoneData &,
                                     const hkQsTransformf &,
                                     const BSLookAtModifierBoneData &,
                                     const hkQsTransformf &, float &);
  static void modifyInternal(BSLookAtModifier &, hkaPose &,
                             hkbGeneratorOutput &, const hkbContext *);
};
// src: PC_PDB_2019 0x141f6d5c0
void BSLookAtModifier::modify(const hkbContext &context,
                              hkbGeneratorOutput &inOut) {
  if (!context.m_character || !context.m_character->m_setup ||
      !context.skeleton() || !m_ballBonesValid || m_bones.getSize() <= 0 ||
      inOut.getNumPoseLocal() <= 0)
    return;
  const hkaSkeleton *skeleton = context.skeleton();
  int paddedBones = (skeleton->m_bones.getSize() + 3) & ~3;
  int paddedSlots = (skeleton->m_floatSlots.getSize() + 3) & ~3;
  int bytes = ((paddedBones * 25 + paddedSlots) * 4 + 15) & ~15;
  char *storage = hkAllocateStack<char>(bytes);
  {
    hkaPose pose(context.skeleton(), storage);
    hkbLodUtils::initPoseFromPartialPoseLocal(
        inOut, context.skeleton(), inOut.getPartitionInfo(),
        hkaPose_accessUnsyncedPoseLocalSpace(&pose).begin(), context.skeleton()->m_bones.getSize());
    if (inOut.isValid(3)) {
      // The custom reference track stores local transforms before model
      // transforms.
      const hkQsTransformf *local = inOut.getTrackDataQsTransform(3);
      const hkQsTransformf *model =
          local + inOut.m_tracks->m_trackHeaders[3].m_capacity / 2;
      if (m_rootBone.m_index >= 0 &&
          m_rootBone.m_index < inOut.getNumPoseLocal()) {
        m_rootBone.m_customRefTransformMS = model[m_rootBone.m_index];
        m_rootBone.m_customRefTransformLS = local[m_rootBone.m_index];
      }
      for (int i = 0; i < m_bones.getSize(); ++i) {
        BSLookAtModifierBoneData &bone = m_bones[i];
        if (bone.m_index < inOut.getNumPoseLocal()) {
          bone.m_customRefTransformMS = model[bone.m_index];
          bone.m_customRefTransformLS = local[bone.m_index];
          const BSLookAtModifierBoneData &parent =
              i == 0 ? m_rootBone : m_bones[i - 1];
          if (parent.m_index >= 0 && parent.m_index < inOut.getNumPoseLocal()) {
            BSLookAtModifierUtils::GetBoneAngleOffsetFwd(
                bone, bone.m_customRefTransformMS, parent,
                parent.m_customRefTransformMS, bone.m_customOffsetFwd);
            BSLookAtModifierUtils::GetBoneAngleOffsetVert(
                bone, bone.m_customRefTransformMS, parent,
                parent.m_customRefTransformMS, bone.m_customOffsetVert);
          }
        }
      }
      m_buseCustomRefPose = true;
      m_refPoseGain = 0.0f;
    }
    BSLookAtModifierUtils::modifyInternal(*this, pose, inOut, &context);
  }
  hkDeallocateStack(storage, bytes);
}
}   // namespace ns_BSLookAtModifier_modify

// @f4 0x141f6f1c0  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_BSLookAtModifierBoneData_copyFromArray {


namespace hkTrait {
template <int B>
struct TraitBool {};
}

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <class T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    template <class T>
    static void constructWithArray(T* dst, int n, const T* src)
    {
        for (int i = 0; i < n; ++i)
            ::new ((void*)(dst + i)) T(src[i]);
    }
};

// One bone's settings in a look-at modifier (0x210 bytes).
struct BSLookAtModifierBoneData {
    BSLookAtModifierBoneData(const BSLookAtModifierBoneData& other);
    BSLookAtModifierBoneData& operator=(const BSLookAtModifierBoneData& other);

    uint8_t data[0x210];
};

template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<0>);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
hkArrayBase<T>& hkArrayBase<T>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<0>)
{
    const int newSize = a.m_size;
    const int copiedSize = newSize > m_size ? m_size : newSize;

    reserve(alloc, newSize);
    hkArrayUtil::copy(m_data, a.m_data, copiedSize);
    hkArrayUtil::constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);

    m_size = newSize;
    return *this;
}

// src: PC_PDB_2019 0x141f6f1c0
template hkArrayBase<BSLookAtModifierBoneData>& hkArrayBase<BSLookAtModifierBoneData>::copyFromArray(hkMemoryAllocator&, const hkArrayBase<BSLookAtModifierBoneData>&, hkTrait::TraitBool<0>);
}   // namespace ns_hkArrayBase_BSLookAtModifierBoneData_copyFromArray
