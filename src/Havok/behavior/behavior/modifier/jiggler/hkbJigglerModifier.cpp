// Functions of Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkbContext.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "shared/hkbVariableBindingSet.h"
#include "hkbGeneratorOutput.h"
#include "types/hkbNodeInfo.h"

// @f4 0x141ee5bc0  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier.cpp:26
namespace ns_hkbJigglerModifier_ctor {






enum hkbNodeType {
    HKB_NODE_TYPE_JIGGLER_MODIFIER = 0x60,
};

class hkbBehaviorGraph;

class hkbNode {
public:
    hkbNode(hkbNodeType nodeType);
    virtual ~hkbNode();
    virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const = 0;

    char m_bindableAndNode[0x48];
};

class hkbModifier : public hkbNode {
public:
    hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}

    hkBool m_enable;
    char m_padModifier[7];
};

struct hkbJigglerGroup;

// src: PC_PDB_2019 (152 bytes)
class hkbJigglerModifier : public hkbModifier {
public:
    enum JiggleCoordinates {
        JIGGLE_IN_WORLD_COORDINATES = 0,
        JIGGLE_IN_MODEL_COORDINATES = 1,
    };

    hkbJigglerModifier();

    virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const;

    hkArray<hkbJigglerGroup*, hkContainerHeapAllocator> m_jigglerGroups;
    hkEnum<JiggleCoordinates, signed char> m_jiggleCoordinates;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_currentVelocitiesWS;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_currentPositions;
    float m_timeStep;
    hkBool m_initNextModify;
};

// src: PC_PDB_2019 0x141ee5bc0
hkbJigglerModifier::hkbJigglerModifier()
    : hkbModifier(HKB_NODE_TYPE_JIGGLER_MODIFIER)
    , m_jiggleCoordinates(JIGGLE_IN_WORLD_COORDINATES)
    , m_timeStep(0.0f)
    , m_initNextModify(false)
{
}
}   // namespace ns_hkbJigglerModifier_ctor

// @f4 0x141ee5f40  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier.cpp:76
struct Visitor {
    virtual void unk00(void* target);
};

struct Element {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(Visitor* visitor);
};

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Element** elements;
    int32_t count;
};

void hkbJigglerModifier_collectBindables(Container* container, Visitor* visitor)
{
    visitor->unk00(container);

    int64_t count = container->count;
    for (int64_t i = 0; i < count; ++i) {
        container->elements[i]->unk20(visitor);
    }
}

// @f4 0x141ee5fb0  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier.cpp:90
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbJigglerModifier_activate {
#define g_vectorfConstants g_vectorfConstants_2

class hkbContext;

class hkbBoneIndexArray
{
public:
    char m_pad[0x30];
    hkArray<hkInt16> m_boneIndices;
};

class hkbJigglerGroup
{
public:
    char m_pad[0x30];
    hkbBoneIndexArray* m_boneIndices;
};

class hkbJigglerModifier
{
public:
    virtual void activate(const hkbContext& context);

    char m_pad0[0x58 - 8];
    hkArray<hkbJigglerGroup*> m_jigglerGroups;
    char m_pad1[0x70 - 0x68];
    hkArray<hkVector4f> m_currentVelocitiesWS;
    hkArray<hkVector4f> m_currentPositions;
    float m_timeStep;
    hkBool m_initNextModify;
};

// src: PC_PDB_2019 0x141ee5fb0
void hkbJigglerModifier::activate(const hkbContext& context)
{
    int numBones = 0;
    for (int i = 0; i < m_jigglerGroups.getSize(); i++)
    {
        const hkbBoneIndexArray* boneIndices = m_jigglerGroups[i]->m_boneIndices;
        numBones += !boneIndices ? 0 : boneIndices->m_boneIndices.getSize();
    }

    m_currentVelocitiesWS.setSize(0);
    m_currentVelocitiesWS.reserveExactly(numBones);
    m_currentVelocitiesWS.setSize(numBones, hkVector4f::getZero());
    m_currentPositions.reserveExactly(numBones);
    m_currentPositions.setSize(numBones);
    m_timeStep = 0.0f;
    m_initNextModify = true;
}
}   // namespace ns_hkbJigglerModifier_activate
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141ee6160  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier.cpp:443
namespace ns_hkbJigglerModifier_update {
struct hkbJigglerModifier
{
    uint8_t unk00[0x90];
    float value;
};

void hkbJigglerModifier_update(hkbJigglerModifier* object, float context, float timestep)
{
    object->value += timestep;
}
}   // namespace ns_hkbJigglerModifier_update

// @f4 0x141ee6180  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier.cpp:448
namespace ns_hkbJigglerModifier_isValid {
// hkbJigglerModifier::isValid
// src: PC_PDB_2019 0x141ee6180

class hkbCharacter;

class hkbBindable : public hkReferencedObject {
public:
    hkbVariableBindingSet* getVariableBindingSet() const { return m_variableBindingSet.val(); }

    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // 10
    char                   pad18[0x18];
};

class hkbBoneIndexArray : public hkbBindable {
public:
    hkArray<hkInt16> m_boneIndices;  // 30
};

class hkbJigglerGroup : public hkbBindable {
public:
    hkRefPtr<hkbBoneIndexArray> m_boneIndices;  // 30
};

class hkbJigglerModifier {
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    char                       pad08[0x50];
    hkArray<hkbJigglerGroup*>  m_jigglerGroups;  // 58
};

bool hkbJigglerModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    if (m_jigglerGroups.getSize() == 0) {
        errorString = "No jiggler groups present.";
        return false;
    }
    for (int i = 0; i < m_jigglerGroups.getSize(); i++) {
        const hkbJigglerGroup* group = m_jigglerGroups[i];
        const hkbVariableBindingSet* bindings = group->getVariableBindingSet();
        if (group->m_boneIndices != 0 && group->m_boneIndices->m_boneIndices.getSize() == 0) {
            errorString = "No bone indices found.";
            return false;
        }
        if (group->m_boneIndices == 0 && bindings->findBindingByMemberPath("boneIndices") == 0) {
            errorString = "No bone indices found.";
            return false;
        }
    }
    return true;
}
}   // namespace ns_hkbJigglerModifier_isValid

// @f4 0x141ee6240  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier.cpp:475
namespace ns_hkbJigglerModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbJigglerModifier_ctor(uint64_t, uint64_t);

void hkbJigglerModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x98));
  if (value1 == 0) {
    return;
  }
  hkbJigglerModifier_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbJigglerModifier_cloneNode

// @f4 0x141ee6290  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier.cpp:112
namespace ns_hkbJigglerModifier_modify {


struct hkbJigglerModifier
{
    virtual void v00();
    virtual void v01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate();
    virtual void getMaxNumChildren();
    virtual void getChildren();
    virtual void isValid();
    virtual void precompute();
    virtual void cloneNode();
    virtual void createInternalState();
    virtual void getInternalState();
    virtual void getInternalStateUser();
    virtual void setInternalState();
    virtual void setInternalStateUser();
    virtual void getActiveEvents();
    virtual void getActiveVariablesSpecial();
    virtual void modify(hkbContext const& context, hkbGeneratorOutput& inOut);
    virtual void predictiveModify(hkbContext const& context, hkbGeneratorOutput& inOut, float timeStep);
    virtual void modifySyncInfo();
    virtual void modifyPartitionInfo();
};

// src: PC_PDB_2019 0x141ee6290
void hkbJigglerModifier::modify(hkbContext const& context, hkbGeneratorOutput& inOut)
{
    predictiveModify(context, inOut, 0.0f);
}
}   // namespace ns_hkbJigglerModifier_modify

// @f4 0x141ee7330  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier.cpp:480
namespace ns_hkbJigglerModifier_addJigglerGroup {
class hkMemoryAllocator
{
public:
    virtual void Slot0();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* arrayPtr, int elementSize);
};


class hkbJigglerGroup : public hkReferencedObject
{
};

struct hkArrayJiggler
{
    hkbJigglerGroup** m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbJigglerModifier
{
public:
    void addJigglerGroup(hkbJigglerGroup* jigglerGroup);

    char pad[0x58];
    hkArrayJiggler m_jigglerGroups;
};

// src: PC_PDB_2019 0x141ee7330
void hkbJigglerModifier::addJigglerGroup(hkbJigglerGroup* jigglerGroup)
{
    hkArrayJiggler& a = m_jigglerGroups;
    if (a.m_size == (a.m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, &a, 8);
    a.m_data[a.m_size] = jigglerGroup;
    a.m_size++;
    jigglerGroup->addReference();
}
}   // namespace ns_hkbJigglerModifier_addJigglerGroup

// @f4 0x141ee73b0  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier.cpp:486
namespace ns_hkbJigglerModifier_initialize {
class hkaSkeleton;
class hkaPose {
public:
  enum BoneFlag { LOCAL_DIRTY = 1, MODEL_DIRTY = 2 };
  const hkaSkeleton *m_skeleton;
  mutable hkArray<hkQsTransformf> m_localPose, m_modelPose;
  mutable hkArray<unsigned> m_boneFlags;
  const hkQsTransformf &getBoneModelSpace(int bone) const {
    return !(m_boneFlags[bone] & MODEL_DIRTY) ? m_modelPose[bone] : calculateBoneModelSpace(bone);
  }

private:
  const hkQsTransformf &calculateBoneModelSpace(int bone) const;
};

class hkbBoneIndexArray {
public:
  char m_pad[0x30];
  hkArray<hkInt16> m_boneIndices;
};

class hkbJigglerGroup {
public:
  char m_pad[0x30];
  hkbBoneIndexArray *m_boneIndices;
};

class hkbGeneratorOutput {
public:
  enum { TRACK_WORLD_FROM_MODEL = 0, TRACK_POSE = 2 };
  enum { TRACK_FLAG_SPARSE = 1 << 4 };
  struct TrackHeader {
    hkInt16 m_capacity;
    hkInt16 m_numData;
    hkInt16 m_dataOffset;
    hkInt16 m_elementSizeBytes;
    hkReal m_onFraction;
    hkInt8 m_flags;
    hkInt8 m_type;
  };
  struct Tracks {
    hkInt32 m_numBytes;
    hkInt32 m_numTracks;
    hkInt8 m_unused[8];
    TrackHeader m_trackHeaders[1];
  };
  bool trackExists(int trackId) const { return m_tracks->m_numTracks > trackId; }
  const TrackHeader &getTrackHeader(int trackId) const { return m_tracks->m_trackHeaders[trackId]; }
  __forceinline int getNumPoseLocal() const {
    return (trackExists(TRACK_POSE) && ((~((unsigned)getTrackHeader(TRACK_POSE).m_flags >> 4)) & 1))
               ? getTrackHeader(TRACK_POSE).m_numData
               : 0;
  }
  const hkQsTransformf &getWorldFromModel() const {
    return *reinterpret_cast<const hkQsTransformf *>(reinterpret_cast<const char *>(m_tracks) +
                                                     m_tracks->m_trackHeaders[TRACK_WORLD_FROM_MODEL].m_dataOffset);
  }
  Tracks *m_tracks;
};

class hkbJigglerModifier {
public:
  char m_pad0[0x58];
  hkArray<hkbJigglerGroup *> m_jigglerGroups;
  hkBool m_jiggleCoordinates;
  char m_pad1[0x80 - 0x69];
  hkArray<hkVector4f> m_currentPositions;
  float m_timeStep;
  hkBool m_initNextModify;

private:
  void initialize(const hkaPose &pose, const hkbGeneratorOutput &inOut);
};

// src: PC_PDB_2019 0x141ee73b0
void hkbJigglerModifier::initialize(const hkaPose &pose, const hkbGeneratorOutput &inOut) {
  bool initNext = false;
  int index = 0;
  for (int g = 0; g < m_jigglerGroups.getSize(); ++g) {
    const hkbJigglerGroup &group = *m_jigglerGroups[g];
    const int numBones = group.m_boneIndices ? group.m_boneIndices->m_boneIndices.getSize() : 0;
    for (int i = 0; i < numBones; ++i) {
      const hkInt16 boneIndex = group.m_boneIndices->m_boneIndices[i];
      if (boneIndex < 0 || boneIndex >= inOut.getNumPoseLocal()) {
        initNext = true;
      } else {
        if (!m_jiggleCoordinates) {
          const hkQsTransformf &modelFromBone = pose.getBoneModelSpace(boneIndex);
          m_currentPositions[index].setTransformedPos(inOut.getWorldFromModel(), modelFromBone.m_translation);
        } else {
          const hkQsTransformf &modelFromBone = pose.getBoneModelSpace(boneIndex);
          m_currentPositions[index] = modelFromBone.m_translation;
        }
      }
      ++index;
    }
  }
  m_initNextModify = initNext;
  m_timeStep = 0.0f;
}
}   // namespace ns_hkbJigglerModifier_initialize

// @f4 0x141ee7590  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier.cpp:542
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbJigglerModifier_jiggleBone {
#define g_vectorfConstants g_vectorfConstants_2

class hkbJigglerGroup
{
public:
    char groupProperties[0x38];
    float m_mass;
    float m_stiffness;
    float m_damping;
};

class hkbJigglerModifier
{
    char pad[0x90];
    float m_timeStep;
    void jiggleBone(
        const hkVector4f& desiredPositionWS,
        const hkbJigglerGroup& jigglerGroup,
        hkVector4f& currentVelocityWS,
        hkVector4f& currentPositionWS);
};

// src: PC_PDB_2019 0x141ee7590
void hkbJigglerModifier::jiggleBone(
    const hkVector4f& desiredPositionWS,
    const hkbJigglerGroup& jigglerGroup,
    hkVector4f& currentVelocityWS,
    hkVector4f& currentPositionWS)
{
    const float timeStepSq = m_timeStep * m_timeStep;
    hkVector4f force;
    force.setSub(currentPositionWS, desiredPositionWS);
    hkVector4f vk;
    vk.setAll(-jigglerGroup.m_stiffness);
    force.mul(vk);
    hkVector4f vd;
    vd.setAll(-jigglerGroup.m_damping);
    force.addMul(vd, currentVelocityWS);
    hkVector4f vdt;
    vdt.setAll(m_timeStep);
    force.mul(vdt);
    hkVector4f vkdt2;
    vkdt2.setAll(jigglerGroup.m_stiffness * timeStepSq);
    force.subMul(vkdt2, currentVelocityWS);
    hkVector4f vinv;
    vinv.setAll(1.0f / (jigglerGroup.m_mass + jigglerGroup.m_damping * m_timeStep + jigglerGroup.m_stiffness * timeStepSq));
    force.mul(vinv);
    currentVelocityWS.add(force);
    hkVector4f vt;
    vt.setAll(m_timeStep);
    currentPositionWS.addMul(vt, currentVelocityWS);
}
}   // namespace ns_hkbJigglerModifier_jiggleBone
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141ee7660  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier.cpp:591
namespace ns_hkbJigglerModifier_preserveBoneLength {
class hkbBindable : public hkReferencedObject
{
public:
	uint64_t uiUnknown10;   // meaning unknown
	uint64_t uiUnknown18;   // meaning unknown
	uint64_t uiUnknown20;   // meaning unknown
	uint64_t uiUnknown28;   // meaning unknown
};

class hkbBoneIndexArray;

class hkbJigglerGroup : public hkbBindable
{
public:
	hkRefPtr<hkbBoneIndexArray> m_boneIndices;   // +0x30
	float m_mass;                                // +0x38
	float m_stiffness;                           // +0x3C
	float m_damping;                             // +0x40
	float m_maxElongation;                       // +0x44
	float m_maxCompression;                      // +0x48
	hkBool m_propagateToChildren;                // +0x4C
	hkBool m_affectSiblings;                     // +0x4D
	hkBool m_rotateBonesForSkinning;             // +0x4E
};

class hkbJigglerModifier
{
private:
	void preserveBoneLength(float nativeBoneLength, const hkVector4f& positionOfParentWS,
	                        const hkbJigglerGroup& jigglerGroup, hkVector4f& positionOfChildWS);
};

// src: PC_PDB_2019 0x141ee7660
void hkbJigglerModifier::preserveBoneLength(float nativeBoneLength, const hkVector4f& positionOfParentWS,
                                            const hkbJigglerGroup& jigglerGroup, hkVector4f& positionOfChildWS)
{
	// keep the bone between its compressed and elongated lengths
	const float minLength = nativeBoneLength * (1.0f - jigglerGroup.m_maxCompression);
	const float maxLength = nativeBoneLength * (1.0f + jigglerGroup.m_maxElongation);

	hkVector4f bone;
	bone.setSub(positionOfChildWS, positionOfParentWS);

	const float length = hkMath::clamp(bone.length<3>().getReal(), minLength, maxLength);

	bone.normalize<3>();
	positionOfChildWS.setAddMul(positionOfParentWS, bone, length);
}
}   // namespace ns_hkbJigglerModifier_preserveBoneLength

// @f4 0x141ee77c0  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier.cpp:615
namespace ns_hkbJigglerModifier_computeJiggleBoneTransform {
class hkbJigglerGroup;
class hkbJigglerModifier {
    void computeJiggleBoneOrientation(const hkQsTransformf&, const hkQsTransformf&,
        const hkQsTransformf&, const hkQsTransformf&, hkQuaternionf&);
    void computeJiggleBoneTransform(const hkQsTransformf&, const hkbJigglerGroup&,
        const hkQuaternionf&, const hkQsTransformf*, const hkQsTransformf*, hkQsTransformf&);
};

// src: PC_PDB_2019 0x141ee77c0
void hkbJigglerModifier::computeJiggleBoneTransform(const hkQsTransformf& worldFromModel,
    const hkbJigglerGroup& jigglerGroup, const hkQuaternionf& rotationWS,
    const hkQsTransformf* actualChildModelFromBone, const hkQsTransformf* desiredChildModelFromBone,
    hkQsTransformf& modelFromBone) {
    hkQsTransformf worldFromBone;
    worldFromBone.setMul(worldFromModel, modelFromBone);
    hkQuaternionf newWorldFromBoneOrientation;
    computeJiggleBoneOrientation(worldFromModel, worldFromBone, *actualChildModelFromBone,
        *desiredChildModelFromBone, newWorldFromBoneOrientation);

    hkQsTransformf inverse;
    inverse.m_translation.setRotatedInverseDir(worldFromModel.m_rotation, worldFromModel.m_translation);
    inverse.m_translation.setNeg<4>(inverse.m_translation);

    worldFromBone.setRotation(newWorldFromBoneOrientation);
    const hkVector4f scaleWS = worldFromBone.m_scale;
    inverse.m_rotation.setInverse(worldFromModel.m_rotation);
    inverse.m_scale.setReciprocal(worldFromModel.m_scale);
    inverse.m_scale.zeroComponent<3>();

    hkVector4f offset;
    offset._setRotatedDir(inverse.m_rotation, worldFromBone.m_translation);
    modelFromBone.m_translation.setAdd(inverse.m_translation, offset);
    hkQuaternionf modelRotation;
    modelRotation.setMul(inverse.m_rotation, worldFromBone.m_rotation);
    hkVector4f modelScale;
    modelScale.setMul(inverse.m_scale, scaleWS);
    modelFromBone.m_rotation = modelRotation;
    modelFromBone.m_scale = modelScale;
}
}   // namespace ns_hkbJigglerModifier_computeJiggleBoneTransform

// @f4 0x141ee7a80  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier.cpp:660
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkbJigglerModifier_computeJiggleBoneTransformIgnoreSiblings {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2

class hkbJigglerGroup {
public:
    char groupProperties[0x4c];
    hkBool m_propagateToChildren;
};
class hkbJigglerModifier {
    void computeJiggleBoneTransformIgnoreSiblings(const hkQsTransformf& worldFromModel, const hkbJigglerGroup& jigglerGroup,
                                                   const hkQuaternionf& rotationWS, bool hasChildBones,
                                                   hkQsTransformf& modelFromBone, bool& propagetOrNot);
};

// src: PC_PDB_2019 0x141ee7a80
void hkbJigglerModifier::computeJiggleBoneTransformIgnoreSiblings(const hkQsTransformf& worldFromModel,
    const hkbJigglerGroup& jigglerGroup, const hkQuaternionf& rotationWS, bool hasChildBones,
    hkQsTransformf& modelFromBone, bool& propagetOrNot) {
    hkQsTransformf worldFromBone;
    worldFromBone.setMul(worldFromModel, modelFromBone);
    if (!jigglerGroup.m_propagateToChildren && !hasChildBones) {
        worldFromBone.m_rotation.setMul(rotationWS, worldFromBone.m_rotation);
        propagetOrNot = false;
    } else {
        worldFromBone.m_rotation.setMul(rotationWS, worldFromBone.m_rotation);
        propagetOrNot = true;
    }
    modelFromBone.setMulInverseMul(worldFromModel, worldFromBone);
}
}   // namespace ns_hkbJigglerModifier_computeJiggleBoneTransformIgnoreSiblings
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141ee7db0  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier.cpp:639
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbJigglerModifier_computeJiggleBoneOrientation {
#define g_vectorfConstants g_vectorfConstants_2

class hkbJigglerModifier {
    void computeRotation(const hkVector4f&, const hkVector4f&, const hkVector4f&, hkQuaternionf&);
    void computeJiggleBoneOrientation(const hkQsTransformf&, const hkQsTransformf&, const hkQsTransformf&,
                                      const hkQsTransformf&, hkQuaternionf&);
};

// src: PC_PDB_2019 0x141ee7db0
void hkbJigglerModifier::computeJiggleBoneOrientation(const hkQsTransformf& worldFromModel, const hkQsTransformf& worldFromBone,
    const hkQsTransformf& actualChildModelFromBone, const hkQsTransformf& desiredChildModelFromBone, hkQuaternionf& newWorldFromBoneOrientation) {
    hkQsTransformf actualChildWorldFromBone, desiredChildWorldFromBone;
    actualChildWorldFromBone.setMul(worldFromModel, actualChildModelFromBone);
    desiredChildWorldFromBone.setMul(worldFromModel, desiredChildModelFromBone);
    hkQuaternionf rotationWS;
    computeRotation(worldFromBone.m_translation, actualChildWorldFromBone.m_translation, desiredChildWorldFromBone.m_translation, rotationWS);
    newWorldFromBoneOrientation.setMul(rotationWS, worldFromBone.m_rotation);
}
}   // namespace ns_hkbJigglerModifier_computeJiggleBoneOrientation
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141ee8080  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier.cpp:692
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

class hkbJigglerModifier {
    void computeRotation(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c,
                         hkQuaternionf &rotation);
};
// src: PC_PDB_2019 0x141ee8080
void hkbJigglerModifier::computeRotation(const hkVector4f &a, const hkVector4f &b,
                                         const hkVector4f &c, hkQuaternionf &rotation) {
    hkVector4f aTob, aToc;
    aTob.setSub(b, a);
    aTob.normalize<3>();
    aToc.setSub(c, a);
    aToc.normalize<3>();
    hkQuaternionUtilImpl<float>::_computeShortestRotation(aTob, aToc, rotation);
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141ee8350  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier.cpp:707
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkbJigglerModifier_rotateModelFromBone {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

class hkbJigglerModifier {
    void rotateModelFromBone(const hkQuaternionf& rotation, const hkQsTransformf& modelFromParent,
                             hkQsTransformf& parentFromBone);
};

// src: PC_PDB_2019 0x141ee8350
void hkbJigglerModifier::rotateModelFromBone(const hkQuaternionf& rotationWS, const hkQsTransformf& worldFromModel,
                                           hkQsTransformf& parentFromBone) {
    hkQsTransformf modelFromBone;
    modelFromBone.setMul(worldFromModel, parentFromBone);
    hkQuaternionf rotated;
    rotated.setMul(rotationWS, modelFromBone.m_rotation);
    modelFromBone.m_rotation = rotated;
    parentFromBone.setMulInverseMul(worldFromModel, modelFromBone);
}
}   // namespace ns_hkbJigglerModifier_rotateModelFromBone
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141ee8640  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier.cpp:60
namespace ns_hkbJigglerModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141ee8640


// Tells the behavior graph which kind of node this is.
enum hkbNodeType : unsigned char
{
    HKB_NODE_TYPE_LOOK_AT_MODIFIER = 0x50,
    HKB_NODE_TYPE_JIGGLER_MODIFIER = 0x60
};



class hkbVariableBindingSet;
class hkbBindable : public hkReferencedObject
{
public:
    hkbVariableBindingSet* m_variableBindingSet;        // 0x10
    void* m_bindingData;               // 0x18
    int m_numBindings;                 // 0x20
    int m_bindingCapacityAndFlags;     // 0x24
    bool m_areBindingsFinalized;       // 0x28
};

class hkbNode : public hkbBindable
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);

    unsigned __int64 m_userData;       // 0x30
    hkStringPtr m_name;                // 0x38
    unsigned short m_id;               // 0x40
    signed char m_cloneState;          // 0x42
    hkbNodeType m_type;                // 0x43
    hkbNodeInfo* m_nodeInfo;                  // 0x48
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    bool m_enable;                     // 0x50
};

class hkVector4f;
class hkbJigglerModifier : public hkbModifier
{
public:
    hkbJigglerModifier(hkFinishLoadedObjectFlag flag);

    void* m_jigglerGroupsData;         // 0x58
    int m_jigglerGroupsSize;           // 0x60
    int m_jigglerGroupsCapacity;       // 0x64
    signed char m_jiggleCoordinates;   // 0x68
    hkVector4f* m_currentVelocitiesData;     // 0x70
    int m_currentVelocitiesSize;       // 0x78
    int m_currentVelocitiesCapacity;   // 0x7c
    hkVector4f* m_currentPositionsData;      // 0x80
    int m_currentPositionsSize;        // 0x88
    int m_currentPositionsCapacity;    // 0x8c
    float m_timeStep;                  // 0x90
    bool m_initNextModify;             // 0x94
};

hkbJigglerModifier::hkbJigglerModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    // A loaded modifier has to be tagged with its type again.
    if (flag.m_finishing)
        m_type = HKB_NODE_TYPE_JIGGLER_MODIFIER;
}
}   // namespace ns_hkbJigglerModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ee8730  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbJigglerGroup_hkContainerHeapAllocator_dtor {
// The heap every array's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_hkbJigglerGroup_hkContainerHeapAllocator_dtor(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkbJigglerGroup_hkContainerHeapAllocator_dtor

// @f4 0x141ee87a0  Havok/behavior/behavior/modifier/jiggler/hkbJigglerGroup.h:24
namespace ns_hkbJigglerGroup_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbJigglerGroup_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbJigglerGroup_operator_new

// @f4 0x141ee87d0  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier.h:25
namespace ns_hkbJigglerModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbJigglerModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbJigglerModifier_operator_new

// @f4 0x141ee8800  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier.h:25
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbJigglerModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ee8870
namespace ns_hkbJigglerModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbJigglerModifier_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbJigglerModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x98 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbJigglerModifier_scalar_deleting_dtor

// @f4 0x141ee88d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbJigglerGroup_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkbJigglerGroup_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbJigglerGroup_clearAndDeallocate

// @f4 0x141ee8930  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbJigglerGroup_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbJigglerGroup;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141ee8930
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbJigglerGroup*>::_pushBack(hkMemoryAllocator& alloc, hkbJigglerGroup* const& t);
}   // namespace ns_hkArrayBase_hkbJigglerGroup_pushBack

// @f4 0x141ee8980  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkQsTransformf_pushBack {





template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141ee8980
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        m_data[m_size] = t;
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkQsTransformf>::_pushBack(hkMemoryAllocator& alloc, const hkQsTransformf& t);
}   // namespace ns_hkArrayBase_hkQsTransformf_pushBack

// @f4 0x141ee8a00  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbJigglerGroup_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141ee8a00)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbJigglerGroup_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141ee8a80  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbJigglerGroup_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbJigglerGroup_hkContainerHeapAllocator_pushBack

// @f4 0x141ee8ae0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_pushBack {
struct Object;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArray_hkQsTransformf_hkContainerHeapAllocator_pushBack(Object* apArg1, const __m128* e)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x30);
    }
    __int64 index = (__int64)apArg1->m8 * 48;
    void* target = (uint8_t*)apArg1->m0 + index;
    _mm_store_ps((float*)target, *e);
    _mm_store_ps((float*)((uint8_t*)target + 0x10), *(e + 1));
    _mm_store_ps((float*)((uint8_t*)target + 0x20), *(e + 2));
    apArg1->m8 = apArg1->m8 + 1;
}
}   // namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_pushBack
