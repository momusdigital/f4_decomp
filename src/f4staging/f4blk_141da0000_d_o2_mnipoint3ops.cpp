// src/f4staging/f4blk_141da0000_d_o2_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "Setting.h"

// @f4 0x141dada60
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_141dada60 {
// Begins access to the transform set for a cloth step: on the first step it
// teleports the cloth when the root bone has moved, refreshes the frame
// transforms of the bones that need them, then uploads the transforms (or
// interpolates them between steps) and resets the collidables on the first
// simulate step.
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 (unit conversion), image setting keys and their values.
extern const float DAT_143853808; // fHk2BSScaleSC
extern Setting DAT_1438538a0;       // fMaxRootDistanceBeforeTeleport:Cloth
extern Setting DAT_1438538b8;       // fMaxRootAngleBeforeTeleport:Cloth
extern Setting DAT_1438538d0;       // fMaxBoneSpeedBeforeDefaultStiffness

namespace DirectX
{
    struct XMVECTORI32
    {
        union
        {
            int i[4];
            __m128 v;
        };
        operator __m128() const { return v; }
    };

    extern const XMVECTORI32 g_XMMask3;
}

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK, hkMonitorStream.h
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    static hkMonitorStream* getInstancePtr()
    {
        return hkMonitorStream__m_instance.getData();
    }

    static hkMonitorStream& getInstance()
    {
        return *getInstancePtr();
    }

    char* getEnd()
    {
        return m_end.val();
    }

    char* getCapacityMinus16()
    {
        return m_capacityMinus16.val();
    }

    hkBool memoryAvailable()
    {
        return getEnd() < getCapacityMinus16();
    }

    void setEnd(char* ptr)
    {
        m_end = ptr;
    }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

class hkClass;
class hclSimClothInstance;
class hclBuffer;
struct hclAction;
class NiNode;

struct hclTransformSetUsage;

// src: Havok SDK (word-backed bit field).
class hkBitField
{
public:
    int get(int index) const
    {
        const int wordIndex = index >> 5;
        return ((m_storage.m_words[wordIndex] >> (index & 31)) & 1);
    }

private:
    struct Storage
    {
        hkArray<unsigned int, hkContainerHeapAllocator> m_words;
        int m_numBits;
    };

    Storage m_storage;
};

class hclTransformSet : public hkReferencedObject
{
public:
    virtual hkResult notifyBeginAccess(const hclTransformSetUsage& usage);
    virtual hkResult notifyEndAccess();
    virtual void getDebugDisplayTransform(hkQsTransformf& transform) const;

    void updateInverseTransposesOrthonormal(hkBitField& transforms);

    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_transforms;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_inverseTransposes;
};

class hclClothInstance : public hkReferencedObject
{
public:
    const void* m_clothData;
    unsigned int m_currentState;
    float m_stateTiming;
    hkArray<hclSimClothInstance*, hkContainerHeapAllocator> m_simClothInstances;
    hkArray<hclBuffer*, hkContainerHeapAllocator> m_buffers;
    hkArray<hclTransformSet*, hkContainerHeapAllocator> m_transformSets;
    hkArray<const hclAction*, hkContainerHeapAllocator> m_actions;
};

class hclCharacterUtils
{
public:
    static void teleport(hclClothInstance* clothInstance, const hkQsTransformf& oldTransform, const hkQsTransformf& newTransform, hkQsTransformf& boneTransform, hkBool update);
    static void repositionPerInstanceCollidables(hclClothInstance* clothInstance);
    static void resetPreviousTransferMotionTransform(hclClothInstance* clothInstance, hclSimClothInstance* simClothInstance);
};

class hclConstraintStiffnessModelUtil
{
public:
    enum Type
    {
        Type2 = 2
    };

    static void setStiffnessModel(hclClothInstance* clothInstance, Type type, float firstValue, float secondValue);
};

class NiQuaternion
{
public:
    void FromRotation(const NiMatrix3& rotation);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

hkQsTransformf& NI2HKNS(hkQsTransformf& hkTransform, const NiTransform& niTransform);

// src: PC_PDB_2019 (BoneMap is a BSTArray of intrusive pointers).
template <class T, class Allocator>
static inline T& elementAt(BSTArray<T, Allocator>& array, unsigned int index)
{
    return static_cast<T*>(array.data)[index];
}

class hkaSkeleton;

// src: PC_PDB_2019 BSClothUtils::BSTransformSet (0x1c0).
namespace BSClothUtils
{
    enum BSClothLODLevel : int;

    class BSTransformSet : public hclTransformSet
    {
    public:
        struct DeformationBone;

        virtual hkResult notifyBeginAccess(const hclTransformSetUsage& usage);
        virtual hkResult notifyEndAccess();
        virtual void getDebugDisplayTransform(hkQsTransformf& transform) const;

        void Teleport(const hkQsTransformf& transform, const hkBitField* transforms);

        hkRefPtr<const hkaSkeleton> spSkeleton;
        NiPointer<NiNode> spUnparentedClothNode;
        hkBitField TransformsWritten;
        hkBitField TransformsNeededForScaling;
        hkBitField TransformsToPredict;
        BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> BoneMap;
        BSTArray<NiPoint3A, BSTArrayHeapAllocator> SkinBoneScales;
        BSTArray<unsigned short, BSTArrayHeapAllocator> SkinBoneScalesIndices;
        BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> DeformationBoneChainA;
        BSTArray<DeformationBone, BSTArrayHeapAllocator> DeformationBoneA;
        hkArray<hkQsTransformf, hkContainerHeapAllocator> ReferencePoseFromRoot;
        hkArray<hkQsTransformf, hkContainerHeapAllocator> FrameTransforms;
        hkArray<hkQsTransformf, hkContainerHeapAllocator> LastClothUpdateResultTransforms;
        hkArray<hkQsTransformf, hkContainerHeapAllocator> ScaleFixupTransformsCache;
        hkQsTransformf PreviousRootTransform;
        NiPoint3A SimulationOffset;
        hclClothInstance* pCloth;
        unsigned int uiRootIdx;
        unsigned int uiNumSteps;
        unsigned int uiStepCounter;
        BSClothLODLevel eTargetLodLevel;
        int AnimateStateIndex;
        int SimulateStateIndex;
        int TransitionToSimulateStage;
        float fFrameDelta;
        float fStepLength;
        float fPreviousFrameRemainder;
        float fCurrentFrameRemainder;
        bool bFirstFrame;
        bool bFirstStep;
        bool bFirstStepInSimulate;
        bool bSettleOnTransitionToSim;
    };
}

// Engine SIMD copy of a transform: rotation rows, scale set to 1, then translation+scale row
inline void CopyTransform(NiTransform& arDest, const NiTransform& arSource)
{
    arDest.m_Rotate = arSource.m_Rotate;
    arDest.m_fScale = 1.0f;
    _mm_store_ps(&arDest.m_Translate.x, _mm_load_ps(&arSource.m_Translate.x));
}

// Scene graph point as a Havok vector without unit scaling (w cleared)
inline void NI2HKNS(const NiPoint3A& arNiPoint, hkVector4f& arhkVector)
{
    arhkVector.m_quad = _mm_and_ps(_mm_load_ps(&arNiPoint.x), DirectX::g_XMMask3);
}

// Scene graph transform as a Havok transform without unit scaling
inline void NI2HKNS(const NiTransform& arNiTransform, hkQsTransformf& arhkTransform)
{
    NiQuaternion kRotation;
    kRotation.FromRotation(arNiTransform.m_Rotate);
    arhkTransform.m_rotation.m_vec(0) = kRotation.m_fX;
    arhkTransform.m_rotation.m_vec(1) = kRotation.m_fY;
    arhkTransform.m_rotation.m_vec(2) = kRotation.m_fZ;
    arhkTransform.m_rotation.m_vec(3) = kRotation.m_fW;
    arhkTransform.m_rotation.normalize();
    hkVector4f translationAndScale;
    translationAndScale.m_quad = _mm_load_ps(&arNiTransform.m_Translate.x);
    arhkTransform.m_translation.m_quad = _mm_and_ps(translationAndScale.m_quad, DirectX::g_XMMask3);
    arhkTransform.m_scale.setBroadcast<3>(translationAndScale);
}


// src: Havok SDK hkQsTransformf::setInterpolate4. Choose the shorter arc and normalize.
static __forceinline void interpolateTransform(hkQsTransformf& v, const hkQsTransformf& a, const hkQsTransformf& b, hkSimdFloat32Parameter t)
{
    v.m_scale.setInterpolate(a.m_scale, b.m_scale, t);
    v.m_translation.setInterpolate(a.m_translation, b.m_translation, t);
    const hkSimdFloat32 oneMinusT = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - t;
    hkVector4fComparison lessZero = a.m_rotation.m_vec.dot<4>(b.m_rotation.m_vec).lessZero();
    hkSimdFloat32 signedT; signedT.setFlipSign(t, lessZero);
    hkQuaternionf rot;
    rot.m_vec.setMul(signedT, b.m_rotation.m_vec);
    rot.m_vec.addMul(oneMinusT, a.m_rotation.m_vec);
    const hkSimdFloat32 invLength = rot.m_vec.lengthInverse<4, HK_ACC_MID, HK_SQRT_IGNORE>();
    v.m_rotation.m_vec.m_quad = _mm_mul_ps(invLength.m_real, rot.m_vec.m_quad);
}

// src: Havok SDK hkVector4f::_setRotatedDir. Rotate the translation without scaling it.
static __forceinline void rotateOffset(hkVector4f& rotated, hkQuaternionfParameter quat, hkVector4f direction)
{
    const hkSimdFloat32 real = quat.m_vec.getComponent<3>();
    const hkSimdFloat32 factor = real * real - hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    hkVector4f temp; temp.setMul(direction, factor);
    hkVector4f qRot; qRot.setPermutation<hkVectorPermutation::YZXW>(quat.getImag());
    hkVector4f pRot; pRot.setPermutation<hkVectorPermutation::YZXW>(direction);
    hkVector4f cross; cross.setMul(quat.getImag(), pRot);
    cross.subMul(direction, qRot);
    cross.setPermutation<hkVectorPermutation::YZXW>(cross);
    const hkSimdFloat32 projection = direction.dot<3>(quat.getImag());
    temp.addMul(quat.getImag(), projection);
    temp.addMul(cross, real);
    rotated.setAdd(temp, temp);
}

static __forceinline hkQuaternionf composeRotation(hkQuaternionfParameter a, hkQuaternionfParameter b, hkVector4f realB)
{
    const hkVector4f imagA = a.getImag();
    const hkVector4f imagB = b.getImag();
    const hkSimdFloat32 realA = a.getRealPart();
    hkVector4f vec; vec.setCross(imagA, imagB);
    vec.m_quad = _mm_add_ps(vec.m_quad, _mm_mul_ps(realA.m_real, imagB.m_quad));
    vec.addMul(realB, imagA);
    const hkSimdFloat32 w = realA * hkSimdFloat32::convert(realB.m_quad) - imagA.dot<3>(imagB);
    hkQuaternionf rotation;
    rotation.m_vec.setXYZ_W(vec, w);
    return rotation;
}

// src: Havok SDK hkQsTransformf::setMul. Compose the pose under the root transform.
static __forceinline void applyPose(hkQsTransformf& result, const hkQsTransformf& root, const hkQsTransformf& pose)
{
    hkVector4f extraTrans;
    rotateOffset(extraTrans, root.m_rotation, pose.m_translation);
    result.m_translation.setAdd(root.m_translation, extraTrans);
    hkVector4f wPose; wPose.setBroadcast<3>(pose.m_rotation.m_vec);
    result.m_rotation = composeRotation(root.m_rotation, pose.m_rotation, wPose);
    result.m_scale.setMul(root.m_scale, pose.m_scale);
}

// src: PC_PDB_2019 0x141dada60
hkResult BSClothUtils::BSTransformSet::notifyBeginAccess(const hclTransformSetUsage&)
{
    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtBeginAccess BoneMap -> TransformSet";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    ++uiStepCounter;
    hkVector4f simulationOffset;
    NI2HKNS(SimulationOffset, simulationOffset);
    if (uiStepCounter == 1)
    {
        hkQsTransformf newRootTransform;
        newRootTransform.setIdentity();

        if (uiRootIdx != static_cast<unsigned int>(-1))
        {
            NiTransform niRootTransform;
            CopyTransform(niRootTransform, elementAt(BoneMap, uiRootIdx)->m_kWorld);
            NI2HKNS(niRootTransform, newRootTransform);

            hkVector4f translationDifference;
            translationDifference.setSub(newRootTransform.m_translation, PreviousRootTransform.m_translation);
            const hkSimdFloat32 translationDistanceSqr = translationDifference.lengthSquared<3>();

            hkQuaternionf oriDiff;
            oriDiff.setMulInverse(newRootTransform.m_rotation, PreviousRootTransform.m_rotation);
            oriDiff.normalize();
            const float angle = oriDiff.getAngleSr().getReal();

            if (translationDistanceSqr.getReal() > DAT_1438538a0.uValue.f * DAT_1438538a0.uValue.f || angle > DAT_1438538b8.uValue.f)
            {
                hkQsTransformf oldTransform;
                oldTransform.m_rotation = PreviousRootTransform.m_rotation;
                oldTransform.m_translation.setSub(PreviousRootTransform.m_translation, simulationOffset);
                oldTransform.m_scale = hkVector4f::getConstant<HK_QUADREAL_1>();

                hkQsTransformf newTransform;
                newTransform.m_rotation = newRootTransform.m_rotation;
                newTransform.m_translation.setSub(newRootTransform.m_translation, simulationOffset);
                newTransform.m_scale = hkVector4f::getConstant<HK_QUADREAL_1>();

                hkQsTransformf boneTransf;
                hclClothInstance* clothInstance = pCloth;
                hclCharacterUtils::teleport(clothInstance, oldTransform, newTransform, boneTransf, true);

                hclTransformSet** endTransformSet = clothInstance->m_transformSets.end();
                for (hclTransformSet** transformSet = clothInstance->m_transformSets.begin(); transformSet != endTransformSet; ++transformSet)
                {
                    static_cast<BSTransformSet*>(*transformSet)->Teleport(boneTransf, &TransformsNeededForScaling);
                }
            }

            PreviousRootTransform = newRootTransform;
        }

        bool needsStiffnessUpdate = false;
        for (unsigned int i = 0; i < BoneMap.size; ++i)
        {
            if (TransformsNeededForScaling.get(i))
            {
                if (elementAt(BoneMap, i))
                {
                    NiTransform boneTransf;
                    CopyTransform(boneTransf, elementAt(BoneMap, i)->m_kWorld);
                    boneTransf.m_Translate -= SimulationOffset;
                    NI2HKNS(FrameTransforms[i], boneTransf);
                }
                else
                {
                    applyPose(FrameTransforms[i], newRootTransform, ReferencePoseFromRoot[i]);
                    FrameTransforms[i].m_translation.sub(simulationOffset);
                }

                FrameTransforms[i].m_scale = hkVector4f::getConstant<HK_QUADREAL_1>();

                const float maxDistance = DAT_143853808 * DAT_1438538d0.uValue.f;
                if (!bFirstFrame && !needsStiffnessUpdate && TransformsNeededForScaling.get(i) && (bFirstStepInSimulate || FrameTransforms[i].m_translation.distanceToSquared(LastClothUpdateResultTransforms[i].m_translation).getReal() > maxDistance * maxDistance * (fPreviousFrameRemainder + fFrameDelta) * (fPreviousFrameRemainder + fFrameDelta)))
                {
                    needsStiffnessUpdate = true;
                }
            }
        }

        if (needsStiffnessUpdate)
        {
            hclConstraintStiffnessModelUtil::setStiffnessModel(pCloth, hclConstraintStiffnessModelUtil::Type2, 1.0f, 1.0f);
        }
    }

    const int numTransforms = m_transforms.getSize();

    if (bFirstFrame)
    {
        for (int i = 0; i < numTransforms; ++i)
        {
            if (TransformsNeededForScaling.get(i))
            {
                m_transforms[i].set(FrameTransforms[i]);
            }
        }
    }
    else
    {
        const float interpolationFactor = static_cast<float>(uiStepCounter) * fStepLength / (fPreviousFrameRemainder + fFrameDelta);

        for (int i = 0; i < numTransforms; ++i)
        {
            if (TransformsNeededForScaling.get(i))
            {
                hkQsTransformf interpolatedTransformNoScale;
                interpolateTransform(interpolatedTransformNoScale, LastClothUpdateResultTransforms.begin()[i], FrameTransforms.begin()[i], hkSimdFloat32(interpolationFactor));
                m_transforms[i].set(interpolatedTransformNoScale);
            }
        }
    }

    updateInverseTransposesOrthonormal(TransformsNeededForScaling);

    if (bFirstStepInSimulate)
    {
        hclCharacterUtils::repositionPerInstanceCollidables(pCloth);

        for (int i = 0; i < pCloth->m_simClothInstances.getSize(); ++i)
        {
            hclCharacterUtils::resetPreviousTransferMotionTransform(pCloth, pCloth->m_simClothInstances[i]);
        }

        bFirstStepInSimulate = false;
    }

    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "Et";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    return hkResult(HK_SUCCESS);
}
}   // namespace f4m_141dada60
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
