// Functions of Havok/behavior/utilities/physics/hkbRagdollUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <windows.h>
#include <intrin.h>
#include "shared/hkaRaycastInterface.h"
#include "shared/hkbSpatialQueryInterface.h"
#include "shared/hkFixedArray.h"
#include "types/hkRootLevelContainer.h"
#include "types/hkSimplePropertyValue.h"
#include "types/hkbPhysicsInterface.h"

// @f4 0x1418a7160  Havok/behavior/utilities/physics/hkbRagdollUtils.cpp:33
namespace ns_hkbRagdollUtils_addCharacterPropertyToRagdollRigidBodies {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?addCharacterPropertyToRagdollRigidBodies@hkbRagdollUtils@@SAXPEAVhkbPhysicsInterface@@PEAVhkbCharacter@@GPEAHH@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Utilities/hkbUtilities.h -Gd -TP
// source: Havok/Behavior/Utilities/Physics/hkbRagdollUtils.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
template<class T0> class hkBitFieldBase;
template<class T0> struct hkBitFieldStorage;
template<class T0, class T1> class hkCachedHashMap;
template<class T0> class hkQueue;
template<class T0, class T1> class hkStorageStringMap;
template<class T0, class T1> class hkStringMap;
class hkBitField;
class hkCriticalSection;
class hkPseudoRandomGenerator;
struct hkStringMapOperations;
class hkaBoneAttachment;
class hkaMirroredSkeleton;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkbAnimationBindingSet;
class hkbAnimationBindingWithTriggers;
class hkbAssetBundle;
class hkbAssetLoader;
class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBindable;
class hkbCharacter;
class hkbCharacterController;
class hkbCharacterControllerDriver;
class hkbCharacterData;
class hkbCharacterSetup;
class hkbDockingDriver;
class hkbDockingTarget;
class hkbEvent;
class hkbEventBase;
class hkbEventPayload;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbGenerateNodesJob;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbHandIkDriver;
class hkbNode;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
class hkbPhysicsInterface;
class hkbProjectAssetManager;
class hkbProjectData;
class hkbProjectStringData;
class hkbRagdollController;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbRagdollUtils;
class hkbSceneModifier;
class hkbScriptAssetLoader;
class hkbSharedEventQueue;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbSymbolLinker;
class hkbTransitionEffect;
class hkbUnloadedAnimationListener;
class hkbVariableBindingSet;
class hkbVariableValueSet;
class hkbWorld;
struct hkbWorldEnums;
struct hkbWorldFromModelModeData;
class hkbWorldListener;
enum hkbNodeType {};
class hkbRagdollUtils
{
public:
	static void addCharacterPropertyToRagdollRigidBodies(hkbPhysicsInterface * physicsInterface, hkbCharacter * character, unsigned short propertyKey, int * rigidBodyIndices, int numRigidBodyIndices);
};
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface
{
public:
	virtual void createRagdollInterface();   // slot 4 (name from the exe vtable + PDB; signature not needed here)
	virtual void createCharacterController();   // slot 5 (name from the exe vtable + PDB; signature not needed here)
	virtual void createRagdollController();   // slot 6 (name from the exe vtable + PDB; signature not needed here)
	virtual void isRigidBodyInWorld();   // slot 7 (name from the exe vtable + PDB; signature not needed here)
	virtual void isCollisionEnabled();   // slot 8 (name from the exe vtable + PDB; signature not needed here)
	virtual void getGravity();   // slot 9 (name from the exe vtable + PDB; signature not needed here)
	virtual void step();   // slot 10 (name from the exe vtable + PDB; signature not needed here)
	virtual void endFrame();   // slot 11 (name from the exe vtable + PDB; signature not needed here)
	virtual void getRigidBodyCenterOfMassImpl();   // slot 12 (name from the exe vtable + PDB; signature not needed here)
	virtual void setRigidBodyTransformImpl();   // slot 13 (name from the exe vtable + PDB; signature not needed here)
	virtual void getRigidBodyTransformImpl();   // slot 14 (name from the exe vtable + PDB; signature not needed here)
	virtual void getRigidBodyFutureTransformImpl();   // slot 15 (name from the exe vtable + PDB; signature not needed here)
	virtual void getRigidBodyLocalFrameImpl();   // slot 16 (name from the exe vtable + PDB; signature not needed here)
	virtual void setRigidBodyLinearVelocityImpl();   // slot 17 (name from the exe vtable + PDB; signature not needed here)
	virtual void getRigidBodyLinearVelocityImpl();   // slot 18 (name from the exe vtable + PDB; signature not needed here)
	virtual void setRigidBodyAngularVelocityImpl();   // slot 19 (name from the exe vtable + PDB; signature not needed here)
	virtual void getRigidBodyAngularVelocityImpl();   // slot 20 (name from the exe vtable + PDB; signature not needed here)
	virtual void getRigidBodyTypeImpl();   // slot 21 (name from the exe vtable + PDB; signature not needed here)
	virtual void setRigidBodyTypeImpl();   // slot 22 (name from the exe vtable + PDB; signature not needed here)
	virtual void getRigidBodyCollisionFilterInfoImpl();   // slot 23 (name from the exe vtable + PDB; signature not needed here)
	virtual void setRigidBodyCollisionFilterInfoImpl();   // slot 24 (name from the exe vtable + PDB; signature not needed here)
	virtual void disableRigidBodyCollisionImpl();   // slot 25 (name from the exe vtable + PDB; signature not needed here)
	virtual void getRigidBodyPropertyImpl();   // slot 26 (name from the exe vtable + PDB; signature not needed here)
	virtual void setRigidBodyPropertyImpl(hkReferencedObject* rigidBody, unsigned short propertyKey, hkbCharacter* character);   // slot 27, name from hkbnpPhysicsInterface's vtable
};
class hkbCharacter : public hkReferencedObject
{
public:
	hkArray<hkbCharacter *,hkContainerHeapAllocator> m_nearbyCharacters;
	unsigned __int64 m_userData;
	short m_currentLod;
	short m_numTracksInLod;
	hkbGeneratorOutput* m_generatorOutput;
	hkStringPtr m_name;
	hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
	hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
	hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
	hkRefPtr<hkbFootIkDriver> m_footIkDriver;
	hkRefPtr<hkbHandIkDriver> m_handIkDriver;
	hkRefPtr<hkbDockingDriver> m_dockingDriver;
	hkRefPtr<hkReferencedObject> m_aiControlDriver;
	hkRefPtr<hkbCharacterSetup> m_setup;
	hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
	hkRefPtr<hkbProjectData> m_projectData;
	hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
	hkbSpatialQueryInterface* m_spatialQueryInterface;
	hkbWorld* m_world;
	hkArray<hkaBoneAttachment *,hkContainerHeapAllocator> m_boneAttachments;
	hkbEventQueue* m_eventQueue;
	void* m_characterLuaState;
	hkbProjectAssetManager* m_assetManager;
	int m_capabilities;
	int m_effectiveCapabilities;
};
class hkLocalFrame;
class hkaBone;
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;
    // havok/source/animation/animation/rig/hkaskeleton.h:41  (size 0x10)
    struct LocalFrameOnBone
    {
        hkRefPtr<hkLocalFrame> m_localFrame;   // 0x0
        short m_boneIndex;   // 0x8
    };
    // havok/source/animation/animation/rig/hkaskeleton.h:57  (size 0x10)
    struct Partition
    {
        hkStringPtr m_name;   // 0x0
        short m_startBoneIndex;   // 0x8
        short m_numBones;   // 0xa
    };
    hkStringPtr m_name;   // 0x10
    hkArray<short,hkContainerHeapAllocator> m_parentIndices;   // 0x18
    hkArray<hkaBone,hkContainerHeapAllocator> m_bones;   // 0x28
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;   // 0x38
    hkArray<float,hkContainerHeapAllocator> m_referenceFloats;   // 0x48
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;   // 0x58
    hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;   // 0x68
    hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;   // 0x78
};
class hkaBone
{
public:
    hkStringPtr m_name;   // 0x0
    hkBool m_lockTranslation;   // 0x8
};
class hkbRagdollInterface : public hkReferencedObject
{
public:
	virtual void isInWorld();   // slot 4 (name from the exe vtable + PDB; signature not needed here)
	virtual void clone();   // slot 5 (name from the exe vtable + PDB; signature not needed here)
	virtual void scaleBy();   // slot 6 (name from the exe vtable + PDB; signature not needed here)
	virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex);
	virtual void getConstraintOfBone();   // slot 8 (name from the exe vtable + PDB; signature not needed here)
	virtual void updateConstraints();   // slot 9 (name from the exe vtable + PDB; signature not needed here)
	virtual const hkaSkeleton* getSkeleton();
};
void hkbRagdollUtils::addCharacterPropertyToRagdollRigidBodies(hkbPhysicsInterface * physicsInterface, hkbCharacter * character, unsigned short propertyKey, int * rigidBodyIndices, int numRigidBodyIndices)
{
    hkbRagdollInterface* ragdollInterface = character->m_ragdollInterface;
    if (rigidBodyIndices)
    {
        for (int i = 0; i < numRigidBodyIndices; i++)
        {
            hkReferencedObject* rigidBody = ragdollInterface->getRigidBodyOfBone(rigidBodyIndices[i]);
            if (rigidBody)
            {
                physicsInterface->setRigidBodyPropertyImpl(rigidBody, propertyKey, character);
            }
        }
    }
    else
    {
        for (int i = 0; i < (short)ragdollInterface->getSkeleton()->m_bones.getSize(); i++)
        {
            hkReferencedObject* rigidBody = ragdollInterface->getRigidBodyOfBone(i);
            if (rigidBody)
            {
                physicsInterface->setRigidBodyPropertyImpl(rigidBody, propertyKey, character);
            }
        }
    }
}
}   // namespace ns_hkbRagdollUtils_addCharacterPropertyToRagdollRigidBodies

// @f4 0x1418a7d00  Havok/behavior/utilities/physics/hkbRagdollUtils.cpp:166
namespace ns_hkbRagdollUtils_getRigidBodiesInRagdoll {
// hkbRagdollUtils::getRigidBodiesInRagdoll
// src: PC_PDB_2019 0x1418a7d00

class hkReferencedObject;

struct hkbRagdollSkeleton {
    char  pad00[0x28];
    hkArray<void*> m_bones;  // 28
};

class hkbRagdollInterface {
public:
    virtual void v00();
    virtual void v01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isInWorld();
    virtual void clone();
    virtual void scaleBy();
    virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const;  // 38
    virtual void getConstraintOfBone();
    virtual void updateConstraints();
    virtual const hkbRagdollSkeleton* getSkeleton() const;  // 50
};

class hkbPhysicsInterface {
public:
    virtual void v00();
    virtual void v01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void createRagdollInterface();
    virtual void createCharacterController();
    virtual void createRagdollController();
    virtual hkBool isRigidBodyInWorld(hkReferencedObject* rb);              // 38
    virtual hkBool isCollisionEnabled(unsigned int a, unsigned int b);      // 40
    virtual void getGravity();
    virtual void step();
    virtual void endFrame();
    virtual void getRigidBodyCenterOfMassImpl();
    virtual void setRigidBodyTransformImpl();
    virtual void getRigidBodyTransformImpl();
    virtual void getRigidBodyFutureTransformImpl();
    virtual void getRigidBodyLocalFrameImpl();
    virtual void setRigidBodyLinearVelocityImpl();
    virtual void getRigidBodyLinearVelocityImpl();
    virtual void setRigidBodyAngularVelocityImpl();
    virtual void getRigidBodyAngularVelocityImpl();
    virtual void getRigidBodyTypeImpl();
    virtual void setRigidBodyTypeImpl();
    virtual unsigned int getCollisionFilterInfo(hkReferencedObject* rb);    // B8
};

class hkbRagdollUtils {
public:
    static void getRigidBodiesInRagdoll(hkbPhysicsInterface* physicsInterface, const hkbRagdollInterface* ragdoll,
                                        unsigned int filterInfo,
                                        hkArray<hkReferencedObject*, hkContainerHeapAllocator>& rigidBodies,
                                        bool onlyInWorld);
};

void hkbRagdollUtils::getRigidBodiesInRagdoll(hkbPhysicsInterface* physicsInterface, const hkbRagdollInterface* ragdollInterface,
                                              unsigned int collisionFilterInfo,
                                              hkArray<hkReferencedObject*, hkContainerHeapAllocator>& rigidBodies,
                                              bool onlyIncludeBodiesInWorld)
{
    rigidBodies.clear();
    for (int i = 0; i < hkInt16(ragdollInterface->getSkeleton()->m_bones.getSize()); i++) {
        hkReferencedObject* rb = ragdollInterface->getRigidBodyOfBone(i);
        if (rb != 0) {
            if (!onlyIncludeBodiesInWorld || physicsInterface->isRigidBodyInWorld(rb)) {
                unsigned int rbInfo = physicsInterface->getCollisionFilterInfo(rb);
                if (physicsInterface->isCollisionEnabled(collisionFilterInfo, rbInfo)) {
                    rigidBodies.pushBack(rb);
                }
            }
        }
    }
}
}   // namespace ns_hkbRagdollUtils_getRigidBodiesInRagdoll

// @f4 0x1418a7e00  Havok/behavior/utilities/physics/hkbRagdollUtils.cpp:203
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbRagdollUtils_setPoseAndVelocitiesModelSpace {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#define g_vectorfConstants g_vectorfConstants_2

class hkaBone;

class hkaSkeleton
{
public:
    char m_pad0[0x18];
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkbPhysicsInterface
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void createRagdollInterface();
    virtual void createCharacterController();
    virtual void createRagdollController();
    virtual void isRigidBodyInWorld();
    virtual void isCollisionEnabled();
    virtual void getGravity();
    virtual void step();
    virtual void endFrame();
    virtual void getRigidBodyCenterOfMassImpl();
    virtual void setRigidBodyTransform(hkReferencedObject* rb, const hkQsTransformf& transform);
    virtual void getRigidBodyTransformImpl();
    virtual void getRigidBodyFutureTransformImpl();
    virtual void getRigidBodyLocalFrameImpl();
    virtual void setLinearVelocity(hkReferencedObject* rb, const hkVector4f& velocity);
    virtual void getRigidBodyLinearVelocityImpl();
    virtual void setAngularVelocity(hkReferencedObject* rb, const hkVector4f& velocity);
};

class hkbRagdollInterface
{
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isInWorld();
    virtual void clone();
    virtual void scaleBy();
    virtual hkReferencedObject* getRigidBodyOfBone(int index) const;
    virtual void getConstraintOfBone();
    virtual void updateConstraints();
    virtual const hkaSkeleton* getSkeleton() const;
};

class hkbRagdollUtils
{
public:
    static void setPoseAndVelocitiesModelSpace(hkbPhysicsInterface* physicsInterface, hkbRagdollInterface* ragdollInterface,
                                               const hkQsTransformf* poseModelSpaceA, int poseModelSpaceASize,
                                               const hkQsTransformf& worldFromModelA, const hkQsTransformf* poseModelSpaceB,
                                               int poseModelSpaceBSize, const hkQsTransformf& worldFromModelB, hkReal timestep);
};

// src: PC_PDB_2019 0x1418a7e00
void hkbRagdollUtils::setPoseAndVelocitiesModelSpace(hkbPhysicsInterface* physicsInterface, hkbRagdollInterface* ragdollInterface,
                                                     const hkQsTransformf* poseModelSpaceA, int poseModelSpaceASize,
                                                     const hkQsTransformf& worldFromModelA, const hkQsTransformf* poseModelSpaceB,
                                                     int poseModelSpaceBSize, const hkQsTransformf& worldFromModelB, hkReal timestep)
{
    const hkaSkeleton* skeleton = ragdollInterface->getSkeleton();
    const int numBones = static_cast<hkInt16>(skeleton->m_bones.getSize());
    const hkReal invTimestep = 1.0f / timestep;
    for (int i = 0; i < numBones; i++)
    {
        hkReferencedObject* rigidBody = ragdollInterface->getRigidBodyOfBone(i);
        if (rigidBody)
        {
            hkQsTransformf transformA;
            transformA.setMul(worldFromModelA, poseModelSpaceA[i]);
            transformA.m_rotation.normalize();
            hkQsTransformf rbTransformB;
            rbTransformB.setMul(worldFromModelB, poseModelSpaceB[i]);
            rbTransformB.m_rotation.normalize();
            physicsInterface->setRigidBodyTransform(rigidBody, rbTransformB);

            hkVector4f linearVelocity;
            linearVelocity.setSub(rbTransformB.getTranslation(), transformA.getTranslation());
            linearVelocity.mul(hkSimdFloat32(invTimestep));
            physicsInterface->setLinearVelocity(rigidBody, linearVelocity);

            hkQuaternionf quatDif;
            quatDif.setMulInverse(rbTransformB.getRotation(), transformA.getRotation());
            quatDif.normalize();
            hkVector4f angularVelocity;
            if (!quatDif.hasValidAxis())
            {
                angularVelocity.setZero();
            }
            else
            {
                hkReal angle = quatDif.getAngleSr().getReal();
                hkReal speed = angle * invTimestep;
                hkVector4f axis;
                quatDif.getAxis(axis);
                angularVelocity.setMul(hkSimdFloat32(speed), axis);
            }
            physicsInterface->setAngularVelocity(rigidBody, angularVelocity);
        }
    }
}
}   // namespace ns_hkbRagdollUtils_setPoseAndVelocitiesModelSpace
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418a8360  Havok/behavior/utilities/physics/hkbRagdollUtils.cpp:267
// src: PC_PDB_2019 0x1418a8360
void* FUN_GetBones(void*); void hkbRagdollUtils_getApproxCurrentPoseWorldSpaceInternal(void*,void*,int,void*,float);
void FUN(void* physics, void* ragdoll, void* out, int outSize, float t);
void FUN(void* physics, void* ragdoll, void* out, int outSize, float t)
{
    void** vt=*(void***)ragdoll; void* sk=((void*(*)(void*))vt[10])(ragdoll); short n=*(short*)((char*)sk+0x30);
    for(int i=0;i<n;i++){ hkbRagdollUtils_getApproxCurrentPoseWorldSpaceInternal(physics,ragdoll,i,(char*)out+i*0x30,t); }
}

// @f4 0x1418a83f0  Havok/behavior/utilities/physics/hkbRagdollUtils.cpp:356
struct Target {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* arg, float f);
    virtual void unk28();
    virtual void unk30();
};

struct Source {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual Target* unk30();
};

struct Context {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

void hkbRagdollUtils_driveControllerToPose(Source* source, void* setup, void* instanceSetup, Context* context,
                   uint8_t flag, uint64_t currentWeights, uint64_t currentWeightsSize, float f, uint64_t poseLocal, uint64_t poseLocalSize,
                   uint64_t worldFromModel, Target** out)
{
    if (flag)
        *out = source->unk30();

    if (*out != 0)
    {
        context->unk18 = currentWeights;
        context->unk20 = poseLocal;
        context->unk28 = worldFromModel;
        (*out)->unk20(context, f);
    }
}

// @f4 0x1418a8460  Havok/behavior/utilities/physics/hkbRagdollUtils.cpp:392
namespace ns_hkbRagdollUtils_computeRagdollBoneCenterOfMassFromModelPose {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint32_t m_memSizeAndRefCount;
    uint32_t pad0c;
};

class hkpRigidBody;



class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual void vf1(); virtual void getClassType(); virtual void deleteThisReferencedObject();
    virtual void isInWorld(); virtual void clone(); virtual void scaleBy();
    virtual hkpRigidBody* getRigidBodyOfBone(int boneIndex);    // 0x38
};

class hkbPhysicsInterface : public hkReferencedObject
{
public:
    virtual void vf1(); virtual void getClassType(); virtual void deleteThisReferencedObject(); virtual void createRagdollInterface();
    virtual void createCharacterController(); virtual void createRagdollController(); virtual void isRigidBodyInWorld(); virtual void isCollisionEnabled();
    virtual void getGravity(); virtual void step(); virtual void endFrame();
    virtual void getRigidBodyCenterOfMass(hkpRigidBody* rigidBody, hkVector4f& com);    // 0x60
};

class hkbRagdollUtils
{
public:
    static void computeRagdollBoneCenterOfMassFromModelPose(int boneIndex, hkbPhysicsInterface* physicsInterface, const hkbRagdollInterface* ragdollInterface, const hkQsTransformf* modelPose, const hkQsTransformf& worldFromModel, hkVector4f& com);
};

// src: PC_PDB_2019 0x1418a8460
void hkbRagdollUtils::computeRagdollBoneCenterOfMassFromModelPose(int boneIndex, hkbPhysicsInterface* physicsInterface, const hkbRagdollInterface* ragdollInterface, const hkQsTransformf* modelPose, const hkQsTransformf& worldFromModel, hkVector4f& com)
{
    if (ragdollInterface && physicsInterface)
    {
        hkVector4f localCom;
        hkVector4f modelCom;
        hkpRigidBody* body = const_cast<hkbRagdollInterface*>(ragdollInterface)->getRigidBodyOfBone(boneIndex);
        if (!body)
            localCom.setZero();
        else
            physicsInterface->getRigidBodyCenterOfMass(body, localCom);
        modelCom.setTransformedPos(modelPose[boneIndex], localCom);
        com.setTransformedPos(worldFromModel, modelCom);
    }
    else
    {
        com.setZero();
    }
}
}   // namespace ns_hkbRagdollUtils_computeRagdollBoneCenterOfMassFromModelPose

// @f4 0x1418a87f0  Havok/behavior/utilities/physics/hkbRagdollUtils.cpp:513
namespace ns_hkbRagdollUtils_accumulateRagdollBoneCenterOfMassFromModelPose {
// src: PC_PDB_2019 0x1418a87f0
// Havok/Behavior/Utilities/Physics/hkbRagdollUtils.cpp: adds the mass-weighted world-space center of mass of one
// ragdoll bone's rigid body (placed by the model pose) to the running center-of-mass and mass sums.

typedef void* hkbRigidBodyHandle;




// src: Havok (hkbPropertyValue): an 8-byte property value
class hkbPropertyValue
{
public:
    hkbPropertyValue() {}
    float getReal() const
    {
        union
        {
            unsigned int m_bits;
            float m_real;
        } value;
        value.m_bits = (unsigned int)m_value;
        return value.m_real;
    }

    unsigned __int64 m_value;
};

// src: PC_PDB_2019 (hkbRagdollInterface)
class hkbRagdollInterface
{
public:
    virtual ~hkbRagdollInterface();
    virtual void vf08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isInWorld();
    virtual void clone();
    virtual void scaleBy();
    virtual hkbRigidBodyHandle getRigidBodyOfBone(int boneIndex) const;   // 38
};

// src: PC_PDB_2019 (hkbPhysicsInterface)
class hkbPhysicsInterface
{
public:
    // The property id of a rigid body's mass.
    enum { MASS_PROPERTY = 0x1403 };

    virtual ~hkbPhysicsInterface();
    virtual void vf08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void createRagdollInterface();
    virtual void createCharacterController();
    virtual void createRagdollController();
    virtual void isRigidBodyInWorld();
    virtual void isCollisionEnabled();
    virtual void getGravity();
    virtual void step();
    virtual void endFrame();
    virtual void getRigidBodyCenterOfMassLocal(hkbRigidBodyHandle body, hkVector4f& centerOfMassOut);    // 60
    virtual void setRigidBodyTransformImpl();
    virtual void getRigidBodyTransformImpl();
    virtual void getRigidBodyFutureTransformImpl();
    virtual void getRigidBodyLocalFrameImpl();
    virtual void setRigidBodyLinearVelocityImpl();
    virtual void getRigidBodyLinearVelocityImpl();
    virtual void setRigidBodyAngularVelocityImpl();
    virtual void getRigidBodyAngularVelocityImpl();
    virtual void getRigidBodyTypeImpl();
    virtual void setRigidBodyTypeImpl();
    virtual void getRigidBodyCollisionFilterInfoImpl();
    virtual void setRigidBodyCollisionFilterInfoImpl();
    virtual void disableRigidBodyCollisionImpl();
    virtual hkbPropertyValue getRigidBodyProperty(hkbRigidBodyHandle body, unsigned int propertyId);     // d0
};

// src: PC_PDB_2019 (hkbRagdollUtils)
class hkbRagdollUtils
{
public:
    static void accumulateRagdollBoneCenterOfMassFromModelPose(int boneIndex, hkbPhysicsInterface& physicsInterface, const hkbRagdollInterface& ragdollInterface, const hkQsTransformf* modelPose, const hkQsTransformf& worldFromModel, hkVector4f& comAccumulator, float& massAccumulator);
};

void hkbRagdollUtils::accumulateRagdollBoneCenterOfMassFromModelPose(int boneIndex, hkbPhysicsInterface& physicsInterface, const hkbRagdollInterface& ragdollInterface, const hkQsTransformf* modelPose, const hkQsTransformf& worldFromModel, hkVector4f& comAccumulator, float& massAccumulator)
{
    hkbRigidBodyHandle body = ragdollInterface.getRigidBodyOfBone(boneIndex);
    if (body)
    {
        hkbPropertyValue thisMass = physicsInterface.getRigidBodyProperty(body, hkbPhysicsInterface::MASS_PROPERTY);

        hkVector4f localCom;
        physicsInterface.getRigidBodyCenterOfMassLocal(body, localCom);

        hkVector4f modelCom;
        modelCom.setTransformedPos(modelPose[boneIndex], localCom);
        hkVector4f worldCom;
        worldCom.setTransformedPos(worldFromModel, modelCom);

        hkSimdFloat32 massSr;
        massSr.setFromFloat(thisMass.getReal());
        worldCom.mul(massSr);
        comAccumulator.add(worldCom);
        massAccumulator += thisMass.getReal();
    }
}
}   // namespace ns_hkbRagdollUtils_accumulateRagdollBoneCenterOfMassFromModelPose

// @f4 0x1418a8a60  Havok/behavior/utilities/physics/hkbRagdollUtils.cpp:614
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbRagdollUtils_getRagdollRigidBodySpeedSum {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?getRagdollRigidBodySpeedSum@hkbRagdollUtils@@SAMPEAVhkbPhysicsInterface@@PEBVhkbRagdollInterface@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Utilities/hkbUtilities.h -Gd -TP
// source: Havok/Behavior/Utilities/Physics/hkbRagdollUtils.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
class hkbPhysicsInterface;
class hkbRagdollInterface;
class hkbRagdollUtils;
class hkbRagdollUtils
{
public:
	static float getRagdollRigidBodySpeedSum(hkbPhysicsInterface * physicsInterface, hkbRagdollInterface const * ragdollInterface);
};
class hkbCharacterSetup;
class hkbCharacterController;
struct hkbCharacterControllerSetup;
struct hkbCharacterControllerInstanceSetup;
class hkbRagdollController;
struct hkbRagdollControllerSetup;
struct hkbRagdollControllerInstanceSetup;
class hkLocalFrame;
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface
{
public:
	virtual hkbRagdollInterface* createRagdollInterface(const hkbCharacterSetup* a, const hkRootLevelContainer& b) const;
	virtual hkbCharacterController* createCharacterController(const hkbCharacterControllerSetup& a, const hkbCharacterControllerInstanceSetup& b) const;
	virtual hkbRagdollController* createRagdollController(const hkbRagdollControllerSetup& a, const hkbRagdollControllerInstanceSetup& b) const;
	virtual hkBool isRigidBodyInWorld(hkReferencedObject* rb) const;
	virtual hkBool isCollisionEnabled(unsigned int a, unsigned int b) const;
	virtual void getGravity(hkVector4f& g) const;
	virtual void step(float dt);
	virtual void endFrame();
	virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject* rb, hkVector4f& out) const;
	virtual void setRigidBodyTransformImpl(hkReferencedObject* rb, const hkQsTransformf& t) const;
	virtual void getRigidBodyTransformImpl(hkReferencedObject* rb, hkQsTransformf& t) const;
	virtual void getRigidBodyFutureTransformImpl(hkReferencedObject* rb, float dt, hkQsTransformf& t) const;
	virtual const hkLocalFrame* getRigidBodyLocalFrameImpl(hkReferencedObject* rb) const;
	virtual void setRigidBodyLinearVelocityImpl(hkReferencedObject* rb, const hkVector4f& v) const;
	virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject* rb, hkVector4f& v) const;
	virtual void setRigidBodyAngularVelocityImpl(hkReferencedObject* rb, const hkVector4f& v) const;
	virtual void getRigidBodyAngularVelocityImpl(hkReferencedObject* rb, hkVector4f& v) const;
};

class hkaBone;
class hkaSkeleton : public hkReferencedObject
{
public:
	hkStringPtr m_name;
	hkArray<short,hkContainerHeapAllocator> m_parentIndices;
	hkArray<hkaBone,hkContainerHeapAllocator> m_bones;
};
class hkbRagdollInterface : public hkReferencedObject
{
public:
	virtual bool isInWorld() const;
	virtual hkbRagdollInterface* clone() const;
	virtual void scaleBy(float f);
	virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const;
	virtual hkReferencedObject* getConstraintOfBone(int boneIndex) const;
	virtual void updateConstraints();
	virtual const hkaSkeleton* getSkeleton() const;
};

float hkbRagdollUtils::getRagdollRigidBodySpeedSum(hkbPhysicsInterface* physicsInterface, const hkbRagdollInterface* ragdollInterface)
{
	if (ragdollInterface == 0 || physicsInterface == 0)
	{
		return 0.0f;
	}
	float sum = 0.0f;
	for (int i = 0; i < (short)ragdollInterface->getSkeleton()->m_bones.getSize(); i++)
	{
		hkReferencedObject* rb = ragdollInterface->getRigidBodyOfBone(i);
		if (rb)
		{
			hkVector4f angularVelocity;
			hkVector4f linearVelocity;
			physicsInterface->getRigidBodyLinearVelocityImpl(rb, linearVelocity);
			physicsInterface->getRigidBodyAngularVelocityImpl(rb, angularVelocity);
			hkSimdFloat32 a = angularVelocity.length<3>();
			hkSimdFloat32 l = linearVelocity.length<3>();
			l.add(a);
			sum += l.getReal();
		}
	}
	return sum;
}
}   // namespace ns_hkbRagdollUtils_getRagdollRigidBodySpeedSum
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418a8c10  Havok/behavior/utilities/physics/hkbRagdollUtils.cpp:645
namespace ns_hkbRagdollUtils_mapAnimationPoseLocalToRagdollPoseModel {
struct hkLifoAllocator;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int numBytes);

struct hkLifoAllocator {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

    void* fastBlockAlloc(int numBytes) {
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, numBytes);
    }
    void fastBlockFree(char* p, int numBytes) {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && p + rounded == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
            return;
        }
        hkLifoAllocator_slowBlockFree(this, p, rounded);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;

struct hkQsTransformf { char d[0x30]; };
struct hkaSkeleton {
    char pad0[0x18];
    const short* m_parentIndices_m_data;
    char pad1[0x30 - 0x20];
    int m_bones_m_size;
    char pad2[0x38 - 0x34];
    const hkQsTransformf* m_referencePose_m_data;
};
struct hkaSkeletonMapper {
    char pad0[0x10];
    hkaSkeleton* m_mapping_m_skeletonA;
    hkaSkeleton* m_mapping_m_skeletonB;
};

void hkaSkeletonUtils_transformLocalPoseToModelPose(int n, const short* parents, const hkQsTransformf* local, hkQsTransformf* out);
void hkaSkeletonMapper_mapPose_hkQsTransformf(const hkaSkeletonMapper* mapper, const hkQsTransformf* a, const hkQsTransformf* b, hkQsTransformf* out, int constraint);

// src: PC_PDB_2019 0x1418a8c10
void hkbRagdollUtils_mapAnimationPoseLocalToRagdollPoseModel(const hkQsTransformf* animPoseLocal, const hkaSkeletonMapper* animToRagdollMapper, hkQsTransformf* ragdollPoseModel)
{
    const hkaSkeleton* skelB = animToRagdollMapper->m_mapping_m_skeletonB;
    const hkaSkeleton* skelA = animToRagdollMapper->m_mapping_m_skeletonA;
    int n = skelA->m_bones_m_size;
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = (n * (int)sizeof(hkQsTransformf) + 127) & ~127;
    hkQsTransformf* tmp = (hkQsTransformf*)stack->fastBlockAlloc(bytes);
    hkaSkeletonUtils_transformLocalPoseToModelPose(skelA->m_bones_m_size, skelA->m_parentIndices_m_data, animPoseLocal, tmp);
    hkaSkeletonUtils_transformLocalPoseToModelPose(skelB->m_bones_m_size, skelB->m_parentIndices_m_data, skelB->m_referencePose_m_data, ragdollPoseModel);
    hkaSkeletonMapper_mapPose_hkQsTransformf(animToRagdollMapper, tmp, skelB->m_referencePose_m_data, ragdollPoseModel, 2);
    stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    stack->fastBlockFree((char*)tmp, bytes);
}
}   // namespace ns_hkbRagdollUtils_mapAnimationPoseLocalToRagdollPoseModel

// @f4 0x1418a8d30  Havok/behavior/utilities/physics/hkbRagdollUtils.cpp:303
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbRagdollUtils_getApproxCurrentPoseWorldSpaceInternal {
#define g_vectorfConstants g_vectorfConstants_2

class hkaSkeleton
{
public:
    char m_pad0[0x18];
    hkArray<short> m_parentIndices;
    char m_pad1[0x38 - 0x28];
    hkArray<hkQsTransformf> m_referencePose;
};

class hkaSkeletonUtils
{
public:
    static void getModelSpaceScale(const hkaSkeleton& skeleton, const hkQsTransformf* poseLocal, int boneId, hkVector4f& scaleOut);
};

class hkbPhysicsInterface
{
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void p8();
    virtual void p9();
    virtual void p10();
    virtual void p11();
    virtual void p12();
    virtual void p13();
    virtual void p14();
    virtual void getRigidBodyFutureTransform(hkReferencedObject* rb, float timestep, hkQsTransformf& futureTransformOut) const;
};

class hkbRagdollInterface
{
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isInWorld();
    virtual void clone();
    virtual void scaleBy();
    virtual hkReferencedObject* getRigidBodyOfBone(int index) const;
    virtual void getConstraintOfBone();
    virtual void updateConstraints();
    virtual const hkaSkeleton* getSkeleton() const;
};

class hkbRagdollUtils
{
public:
protected:
    static void getApproxCurrentPoseWorldSpaceInternal(hkbPhysicsInterface* physicsInterface, hkbRagdollInterface* ragdollInterface, int i, hkQsTransformf& boneWorldSpaceOut, float timestep);
};

// src: PC_PDB_2019 0x1418a8d30
void hkbRagdollUtils::getApproxCurrentPoseWorldSpaceInternal(hkbPhysicsInterface* physicsInterface, hkbRagdollInterface* ragdollInterface, int i, hkQsTransformf& boneWorldSpaceOut, float timeRemainder)
{
    const hkaSkeleton* skeleton = ragdollInterface->getSkeleton();
    hkReferencedObject* rigidBody = ragdollInterface->getRigidBodyOfBone(i);
    if (rigidBody)
    {
        physicsInterface->getRigidBodyFutureTransform(rigidBody, timeRemainder, boneWorldSpaceOut);
        hkaSkeletonUtils::getModelSpaceScale(*skeleton, skeleton->m_referencePose.begin(), i, boneWorldSpaceOut.m_scale);
    }
    else
    {
        hkQsTransformf worldFromParent;
        const int parentIndex = skeleton->m_parentIndices[i];
        if (parentIndex >= 0)
        {
            getApproxCurrentPoseWorldSpaceInternal(physicsInterface, ragdollInterface, parentIndex, worldFromParent, timeRemainder);
        }
        else
        {
            worldFromParent.setIdentity();
        }
        boneWorldSpaceOut.setMul(worldFromParent, skeleton->m_referencePose[i]);
    }
}
}   // namespace ns_hkbRagdollUtils_getApproxCurrentPoseWorldSpaceInternal
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1418a8f60  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hkBool_ctor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long idx);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;                          // hkMemoryRouter TLS index

class hkLifoAllocator
{
protected:
    void* allocateFromNewSlab(int size) throw();

public:
    char pad00[0x10];
    int m_slabSize;             // 0x10
    char* m_cur;                // 0x18
    char* m_end;                // 0x20

    void* fastBlockAlloc(int numBytes) throw()
    {
        numBytes = (numBytes + 0x7f) & ~0x7f;
        char* p = m_cur;
        char* next = p + numBytes;
        if (numBytes <= m_slabSize && next <= m_end)
        {
            m_cur = next;
            return p;
        }
        return allocateFromNewSlab(numBytes);
    }
};

inline hkLifoAllocator& getLifoAllocator()
{
    return *(hkLifoAllocator*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
}



template <class T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};

// src: PC_PDB_2019 0x1418a8f60
template <class T>
hkLocalBuffer<T>::hkLocalBuffer(int capacity, const char* what)
{
    int bytes = capacity * (int)sizeof(T);
    this->m_data = (T*)getLifoAllocator().fastBlockAlloc(bytes);
    this->m_size = capacity;
}

template hkLocalBuffer<hkBool>::hkLocalBuffer(int, const char*);
}   // namespace ns_hkLocalBuffer_hkBool_ctor

// @f4 0x1418a8fe0  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_hkBool_dtor {
// Release the buffer held by a hkLocalBuffer back to the per-thread LIFO allocator. The
// allocator's fast path is inlined here: a block that exactly completes the region already
// marked as freed, and that is not the block still handed out, simply becomes the new tail of
// the freed region; every other block goes to the out-of-line slow path.
// src: PC_PDB_2019 0x1418a8fe0


template<class T>
class hkFixedArray {
public:
    T* m_data;
    int m_size;
};

class hkLifoAllocator {
public:
    void* vtbl;
    void* m_impl;
    int m_maxSize;
    void* m_lastFreedBlock;
    void* m_end;
    void* m_lastAllocedBlock;
};

// hkLifoAllocator::slowBlockFree is protected, so this toolchain mangles it under a name the
// symbol map does not bind; it is called through its placeholder name.
extern void hkLifoAllocator_slowBlockFree(hkLifoAllocator* pAllocator, void* pBlock, unsigned int iSize);

extern unsigned int hkMemoryRouter_s_memoryRouter;

template<class T>
class hkLocalBuffer : public hkFixedArray<T> {
};

extern "C" void hkLocalBuffer_hkBool_dtor(hkLocalBuffer<hkBool>* pBuffer) {
    hkBool* pData = pBuffer->m_data;
    const int iSize = (pBuffer->m_size + 0x7F) & ~0x7F;
    hkLifoAllocator* pAllocator = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int iAligned = (iSize + 0x0F) & ~0x0F;

    if (iSize <= pAllocator->m_maxSize &&
        pData + iAligned == pAllocator->m_lastFreedBlock &&
        pAllocator->m_lastAllocedBlock != pData) {
        pAllocator->m_lastFreedBlock = pData;
    } else {
        hkLifoAllocator_slowBlockFree(pAllocator, pData, iAligned);
    }
}
}   // namespace ns_hkLocalBuffer_hkBool_dtor

// @f4 0x1418a9130  Havok/behavior/utilities/physics/interface/hkbPhysicsInterface.h:202



// src: PC_PDB_2019 0x1418a9130
void hkbPhysicsInterface::setRigidBodyProperty(hkReferencedObject* rigidBody, unsigned short key,
                                               hkSimplePropertyValue value) const
{
    setRigidBodyPropertyImpl(rigidBody, key, value);
}
