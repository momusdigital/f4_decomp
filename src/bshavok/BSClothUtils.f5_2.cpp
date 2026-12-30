// Functions of bshavok/BSClothUtils in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "BSTArray.h"
#include <math.h>
#include <DirectXMath.h>
#include "shared/hkBitFieldStorage.h"
#include "NiObject.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "types/NiNode.h"
#include "types/NiRTTI.h"
#include "types/NiStream.h"
#include "types/NiCloningProcess.h"
#include "types/NiCullingProcess.h"
#include "types/NiAlphaProperty.h"
#include "types/NiGeometry.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/NiTriShape.h"
#include "types/NiTriStrips.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiObjectGroup.h"
#include "types/NiControllerManager.h"
#include "types/NiUpdateData.h"
#include "types/BSGeometry.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSLines.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiSwitchNode.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"

// @f4 0x141dae330  bshavok/BSClothUtils.cpp:2131
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_BSClothUtils_BSTransformSet_notifyEndAccess {
// Ends cloth access to the transform set: checks the simulated particles, then (on the last step of the frame) predicts
// the deformation bones, writes the simulated transforms back to the scene graph bones, caches the transforms needed for
// scaling and rebuilds the local transforms of the written bones; finally stores the transforms of the predicted bones.
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// Q14: private accessor (our name): an in-place null comparison; the shared NiPointer has no operator!=
template <class T>
class NiPointerTest : public NiPointer<T>
{
public:
    bool operator!=(const T* apObject) const { return this->m_pObject != apObject; }
};

extern const char str_Et[];   // timer end command

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK, hkMonitorStream.h
// Q14: our free helpers use the shared stream and its timer command.
inline hkMonitorStream* GetMonitorStreamPtr()
{
    return hkMonitorStream__m_instance.getData();
}

inline hkMonitorStream& GetMonitorStream()
{
    return *GetMonitorStreamPtr();
}

inline char* GetStreamEnd(hkMonitorStream& stream)
{
    return stream.m_end.val();
}

inline char* GetStreamLimit(hkMonitorStream& stream)
{
    return stream.m_capacityMinus16.val();
}

inline void SetStreamEnd(hkMonitorStream& stream, char* end)
{
    stream.m_end = end;
}

inline hkBool TimerFits(hkMonitorStream& stream)
{
    return GetStreamEnd(stream) < GetStreamLimit(stream);
}

inline void AddTimerCommand(hkMonitorStream& stream, const char* name)
{
    hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(GetStreamEnd(stream));
    command->m_commandAndMonitor = name;
    command->setTime();
    SetStreamEnd(stream, reinterpret_cast<char*>(command + 1));
}

// src: Havok 2014.1.0 SDK, hkMonitorStream.h (HK_TIME_CODE_BLOCK's scoped end command)
class hkTimeFunctionHelper
{
public:
    hkTimeFunctionHelper(hkMonitorStream& stream) : m_stream(stream) {}
    ~hkTimeFunctionHelper()
    {
        if (TimerFits(m_stream))
        {
            AddTimerCommand(m_stream, str_Et);
        }
    }

    hkMonitorStream& m_stream;
};

class NiLight;
class PerformOpFunc;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;





class NiQuaternion
{
public:
    // Q14: take the scalar first and write the vector components before the scalar.
    NiQuaternion(float w, float x, float y, float z)
    {
        m_fX = x;
        m_fY = y;
        m_fZ = z;
        m_fW = w;
    }

    void Normalize()
    {
        float fLength = m_fW * m_fW + m_fX * m_fX + m_fY * m_fY + m_fZ * m_fZ;
        float fInvLength = 1.0f / sqrtf(fLength);
        m_fW *= fInvLength;
        m_fX *= fInvLength;
        m_fY *= fInvLength;
        m_fZ *= fInvLength;
    }

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// Q14: our helper: clears the rows, then sets the diagonal
inline void MakeDiagonal(NiMatrix3& kMatrix, float fDiag0, float fDiag1, float fDiag2)
{
    _mm_store_ps(kMatrix.m_pEntry[0].m_pt, _mm_setzero_ps());
    _mm_store_ps(kMatrix.m_pEntry[1].m_pt, _mm_setzero_ps());
    _mm_store_ps(kMatrix.m_pEntry[2].m_pt, _mm_setzero_ps());
    kMatrix.m_pEntry[0].v.x = fDiag0;
    kMatrix.m_pEntry[1].v.y = fDiag1;
    kMatrix.m_pEntry[2].v.z = fDiag2;
}

// Q14: our Rotate and InvertTransform helpers form the Y term first and insert scale last.
static inline __m128 Rotate(const NiMatrix3 &rotation, __m128 v) {
  __m128 y = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55));
  __m128 x = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0));
  __m128 z = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa));
  return _mm_add_ps(_mm_add_ps(x, y), z);
}

// The last lane of the translation vector holds the uniform scale.
// Q14: our type: the inverse loads the source and builds the transpose pairs in a constructor
struct TransposePairs {
  __m128 abLow;
  __m128 abHigh;
  __m128 cdLow;
  __m128 cdHigh;
  __m128 translation;
  explicit TransposePairs(const NiTransform &world) {
    const __m128 fourth = DirectX::g_XMIdentityR3;
    __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
    __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
    __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
    abLow = _mm_shuffle_ps(a, b, 0x44);
    abHigh = _mm_shuffle_ps(a, b, 0xee);
    cdLow = _mm_shuffle_ps(c, fourth, 0x44);
    translation = _mm_load_ps(&world.m_Translate.x);
    cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
  }
};

static inline void InvertTransform(NiTransform &dest, const TransposePairs &pairs) {
  NiMatrix3 &rotation = dest.m_Rotate;
  __m128 negative = _mm_sub_ps(_mm_setzero_ps(), pairs.translation);
  _mm_store_ps(rotation.m_pEntry[0].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0x88));
  _mm_store_ps(rotation.m_pEntry[1].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0xdd));
  _mm_store_ps(rotation.m_pEntry[2].m_pt, _mm_shuffle_ps(pairs.abHigh, pairs.cdHigh, 0x88));
  __m128 reciprocal = _mm_div_ps(DirectX::g_XMOne, _mm_shuffle_ps(pairs.translation, pairs.translation, 0xff));
  __m128 offset = Rotate(rotation, negative);
  offset = _mm_mul_ps(offset, reciprocal);
  // Exchange x and w to insert the inverse scale in the low lane.
  offset = _mm_shuffle_ps(offset, offset, 0x27);
  offset = _mm_move_ss(offset, reciprocal);
  _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

// Q14: our names. Three rows held as vectors; the weighted rows and the late point loads follow the bytes.
struct RotationRows {
    __m128 x, y, z;

    __forceinline __m128 rotate(__m128 point) const {
        RotationRows weighted;
        weighted.x = _mm_mul_ps(_mm_shuffle_ps(point, point, 0), x);
        weighted.y = _mm_mul_ps(_mm_shuffle_ps(point, point, 0x55), y);
        weighted.z = _mm_mul_ps(_mm_shuffle_ps(point, point, 0xaa), z);
        return _mm_add_ps(_mm_add_ps(weighted.y, weighted.x), weighted.z);
    }

    // Read a packed translation while the independent row products are in flight.
    __forceinline __m128 rotateAndLoad(__m128 point, const float* translation, __m128& offset) const {
        RotationRows weighted;
        weighted.x = _mm_mul_ps(_mm_shuffle_ps(point, point, 0), x);
        offset = _mm_load_ps(translation);
        weighted.y = _mm_mul_ps(_mm_shuffle_ps(point, point, 0x55), y);
        weighted.z = _mm_mul_ps(_mm_shuffle_ps(point, point, 0xaa), z);
        return _mm_add_ps(_mm_add_ps(weighted.y, weighted.x), weighted.z);
    }
};

// src: PC_PDB_2019 0x1401a0d00 NiTransform::operator*
// Q14: the unnamed result binds between the operands and lives through the assignment.
// Load X, Z, Y and read the translations during the first and third row products.
// @f4-second-body 0x1401a0d00
NiTransform& NiTransform_operator_mul_BGSInteractionUtils(const NiTransform* self, NiTransform&& result, const NiTransform& arxform) {
    RotationRows rotation;
    __m128 origin;
    RotationRows rhs;
    __m128 offsetPoint;
    rotation.x = _mm_load_ps(self->m_Rotate.m_pEntry[0].m_pt);
    rotation.z = _mm_load_ps(self->m_Rotate.m_pEntry[2].m_pt);
    rotation.y = _mm_load_ps(self->m_Rotate.m_pEntry[1].m_pt);
    rhs.x = _mm_load_ps(arxform.m_Rotate.m_pEntry[0].m_pt);
    rhs.y = _mm_load_ps(arxform.m_Rotate.m_pEntry[1].m_pt);
    RotationRows out;
    out.x = rotation.rotateAndLoad(rhs.x, &self->m_Translate.x, origin);
    out.y = rotation.rotate(rhs.y);
    rhs.z = _mm_load_ps(arxform.m_Rotate.m_pEntry[2].m_pt);
    out.z = rotation.rotateAndLoad(rhs.z, &arxform.m_Translate.x, offsetPoint);
    __m128 dx = _mm_mul_ps(rotation.x, _mm_shuffle_ps(offsetPoint, offsetPoint, 0));
    __m128 dy = _mm_mul_ps(rotation.y, _mm_shuffle_ps(offsetPoint, offsetPoint, 0x55));
    __m128 dz = _mm_mul_ps(rotation.z, _mm_shuffle_ps(offsetPoint, offsetPoint, 0xaa));
    __m128 shifted = _mm_add_ps(_mm_add_ps(dy, dx), dz);
    __m128 xyz = _mm_and_ps(shifted, DirectX::g_XMMask3);
    __m128 w = _mm_and_ps(DirectX::g_XMMaskW, offsetPoint);
    __m128 scale = _mm_shuffle_ps(origin, origin, 0xff);
    __m128 translation = _mm_and_ps(DirectX::g_XMMask3, origin);
    __m128 composed = _mm_add_ps(_mm_mul_ps(_mm_or_ps(xyz, w), scale), translation);
    _mm_store_ps(result.m_Rotate.m_pEntry[0].m_pt, out.x);
    _mm_store_ps(result.m_Rotate.m_pEntry[1].m_pt, out.y);
    _mm_store_ps(result.m_Rotate.m_pEntry[2].m_pt, out.z);
    result.m_fScale = 1.0f;   // Q14: unit scale at construction before the packed store
    _mm_store_ps(&result.m_Translate.x, composed);
    return result;
}

// Q14: our type: the finished rows of a product, held until the result is written
struct ProductRows {
    __m128 x, y, z, t;
};

// Q14: our name. The same product where the compiler inlined it. All four rows sit in one struct before the result is
// built; the out-of-line body above does not need that (its own bytes match without it).
inline NiTransform Product(const NiTransform& left, const NiTransform& arxform)
{
    RotationRows rotation;
    __m128 origin;
    RotationRows rhs;
    __m128 offsetPoint;
    ProductRows out;
    rotation.x = _mm_load_ps(left.m_Rotate.m_pEntry[0].m_pt);
    rotation.z = _mm_load_ps(left.m_Rotate.m_pEntry[2].m_pt);
    rotation.y = _mm_load_ps(left.m_Rotate.m_pEntry[1].m_pt);
    rhs.x = _mm_load_ps(arxform.m_Rotate.m_pEntry[0].m_pt);
    rhs.y = _mm_load_ps(arxform.m_Rotate.m_pEntry[1].m_pt);
    out.x = rotation.rotateAndLoad(rhs.x, &left.m_Translate.x, origin);
    out.y = rotation.rotate(rhs.y);
    rhs.z = _mm_load_ps(arxform.m_Rotate.m_pEntry[2].m_pt);
    out.z = rotation.rotateAndLoad(rhs.z, &arxform.m_Translate.x, offsetPoint);
    __m128 dx = _mm_mul_ps(rotation.x, _mm_shuffle_ps(offsetPoint, offsetPoint, 0));
    __m128 dy = _mm_mul_ps(rotation.y, _mm_shuffle_ps(offsetPoint, offsetPoint, 0x55));
    __m128 dz = _mm_mul_ps(rotation.z, _mm_shuffle_ps(offsetPoint, offsetPoint, 0xaa));
    __m128 shifted = _mm_add_ps(_mm_add_ps(dy, dx), dz);
    __m128 xyz = _mm_and_ps(shifted, DirectX::g_XMMask3);
    __m128 w = _mm_and_ps(DirectX::g_XMMaskW, offsetPoint);
    __m128 scale = _mm_shuffle_ps(origin, origin, 0xff);
    __m128 translation = _mm_and_ps(DirectX::g_XMMask3, origin);
    out.t = _mm_add_ps(_mm_mul_ps(_mm_or_ps(xyz, w), scale), translation);
    NiTransform result;
    _mm_store_ps(result.m_Rotate.m_pEntry[0].m_pt, out.x);
    _mm_store_ps(result.m_Rotate.m_pEntry[1].m_pt, out.y);
    _mm_store_ps(result.m_Rotate.m_pEntry[2].m_pt, out.z);
    result.m_fScale = 1.0f;   // Q14: unit scale at construction before the packed store
    _mm_store_ps(&result.m_Translate.x, out.t);
    return result;
}

// src: PC_PDB_2019 0x1401a27b0 NiQuaternion::ToRotation
// Q14: pass the receiver explicitly and set each row from four scalars.
// @f4-second-body 0x1401a27b0
void NiQuaternion_ToRotation(const NiQuaternion* q, NiMatrix3& kRot)
{
    float fTx = 2.0f * q->m_fX;
    float fTy = 2.0f * q->m_fY;
    float fTz = 2.0f * q->m_fZ;
    float fTwx = fTx * q->m_fW;
    float fTwy = fTy * q->m_fW;
    float fTwz = fTz * q->m_fW;
    float fTxx = fTx * q->m_fX;
    float fTxy = fTy * q->m_fX;
    float fTxz = fTz * q->m_fX;
    float fTyy = fTy * q->m_fY;
    float fTyz = fTz * q->m_fY;
    float fTzz = fTz * q->m_fZ;
    kRot.m_pEntry[0].Set(1.0f - (fTyy + fTzz), fTxy + fTwz, fTxz - fTwy, 0.0f);
    kRot.m_pEntry[1].Set(fTxy - fTwz, 1.0f - (fTxx + fTzz), fTyz + fTwx, 0.0f);
    kRot.m_pEntry[2].Set(fTxz + fTwy, fTyz - fTwx, 1.0f - (fTxx + fTyy), 0.0f);
}

// src: PC_PDB_2019 0x140834280 HK2NINS
// Q14: bind the rotation by reference and broadcast the first scale lane before masking.
// @f4-second-body 0x140834280
NiTransform& HK2NINS_NiTransform(NiTransform& arNiTran, const hkQsTransformf& arhkTran)
{
    const hkQuaternionf& q = arhkTran.getRotation();
    NiQuaternion niq(q(3), q(0), q(1), q(2));
    niq.Normalize();
    NiQuaternion_ToRotation(&niq, arNiTran.m_Rotate);
    _mm_store_ps(&arNiTran.m_Translate.x, DirectX::XMVectorOrInt(
        DirectX::XMVectorAndInt(_mm_shuffle_ps(arhkTran.m_scale.m_quad, arhkTran.m_scale.m_quad, 0), DirectX::g_XMMaskW),
        DirectX::XMVectorAndInt(arhkTran.getTranslation().m_quad, DirectX::g_XMMask3)));
    return arNiTran;
}

template <typename Storage>
class hkBitFieldBase
{
public:
    int get(int index) const
    {
        const int wordIndex = getWordIndex(index);
        return ((getWords()[wordIndex] >> getBitIndex(index)) & 1);
    }

    const unsigned int* getWords() const { return m_storage.m_words.begin(); }
    static int getWordIndex(int index) { return index >> 5; }
    static int getBitIndex(int index) { return index & 31; }

protected:
    Storage m_storage;
};


// Q14: hkBitField through its base and storage layers (accessor split chosen from the bytes)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >
{
};

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;                                         // 0x10
    hkArray<hkInt16, hkContainerHeapAllocator> m_parentIndices;  // 0x18
};

class hclSimClothData;
class hclClothData;

// Q14: the particle accessor names are ours. The arrays follow PC_PDB_2019.
class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData; // 0x10
    const hkArray<hkVector4f, hkContainerHeapAllocator>& getParticlePositions() const { return m_particlePositions; }
    const hkArray<hkVector4f, hkContainerHeapAllocator>& getParticlePositionsPrevious() const { return m_particlePositionsPrevious; }
    const hkArray<hkVector4f, hkContainerHeapAllocator>& getParticleNormals() const { return m_particleNormals; }
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;  // 0x18
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositionsPrevious; // 0x28
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particleNormals; // 0x38
};

class hclClothInstance : public hkReferencedObject
{
public:
    const hclClothData* m_clothData;
    unsigned int m_currentState;
    float m_stateTiming;
    // Q14: our count and element accessors keep the array operations separate.
    int getNumSimClothInstances() const { return m_simClothInstances.getSize(); }
    hclSimClothInstance* getSimClothInstance(int i) const { return m_simClothInstances[i]; }
    hkArray<hclSimClothInstance*, hkContainerHeapAllocator> m_simClothInstances;
};

struct hclTransformSetUsage;

class hclTransformSet : public hkReferencedObject
{
public:
    virtual hkResult notifyBeginAccess(const hclTransformSetUsage& usage);
    virtual hkResult notifyEndAccess();
    virtual void getDebugDisplayTransform(hkQsTransformf& transform) const;

    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_transforms;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_inverseTransposes;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Q14: accessor layers of the engine array are ours
    void* GetBuffer() const { return data; }
    T* GetData() { return static_cast<T*>(GetBuffer()); }
    uint32_t GetSize() const { return size; }
    bool IsEmpty() const { return GetSize() == 0; }
    T& GetAt(uint32_t uiIndex) { return GetData()[uiIndex]; }
    T& operator[](uint32_t uiIndex) { return GetAt(uiIndex); }
    // Q14: stand-in for the engine array's one-pointer iterator
    class iterator
    {
    public:
        explicit iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *GetEntry(); }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return !(*this == arOther); }

        bool operator==(const iterator& arOther) const { return GetEntry() == arOther.GetEntry(); }
        T* GetEntry() const { return pEntry; }

    private:
        T* pEntry;
    };

    iterator begin() { return iterator(IsEmpty() ? 0 : GetData()); }
    iterator end() { return iterator(IsEmpty() ? 0 : GetData() + GetSize()); }
};

namespace BSClothUtils
{
    // Our names for the LOD values.
    enum BSClothLODLevel
    {
        LOD_ANIMATED = 0,
        LOD_SIMULATED = 1
    };

    class BSTransformSet : public hclTransformSet
    {
    public:
        struct DeformationBone
        {
            hkQsTransformf PreviousStepTransform;   // 0x0
            unsigned int uiBoneIndex;               // 0x30
        };

        virtual hkResult notifyBeginAccess(const hclTransformSetUsage& usage);
        virtual hkResult notifyEndAccess();
        virtual void getDebugDisplayTransform(hkQsTransformf& transform) const;

        hkRefPtr<const hkaSkeleton> spSkeleton;
        NiPointer<NiNode> spUnparentedClothNode;
        hkBitField TransformsWritten;
        hkBitField TransformsNeededForScaling;
        hkBitField TransformsToPredict;
        BSTArray<NiPointerTest<NiAVObject>, BSTArrayHeapAllocator> BoneMap;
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

static_assert(sizeof(BSClothUtils::BSTransformSet) == 0x1c0, "BSTransformSet");
static_assert(sizeof(BSClothUtils::BSTransformSet::DeformationBone) == 0x40, "DeformationBone");
static_assert(offsetof(NiAVObject, m_kWorld) == 0x70, "m_kWorld");

// src: PC_PDB_2019 0x141dae330
hkResult BSClothUtils::BSTransformSet::notifyEndAccess()
{
    hkMonitorStream& mStream = GetMonitorStream();
    if (TimerFits(mStream))
    {
        AddTimerCommand(mStream, "TtBSTransformSet::notifyEndAccess");
    }
    hkTimeFunctionHelper timeFunctionHelper(mStream);

    bool bParticlesValid = true;
    if (pCloth)
    {
        for (int i = 0; i < pCloth->getNumSimClothInstances(); ++i)
        {
            hclSimClothInstance* pSimCloth = pCloth->getSimClothInstance(i);
            if (pSimCloth)
            {
                for (int j = 0; j < pSimCloth->getParticlePositions().getSize() && bParticlesValid; ++j)
                {
                    if (!pSimCloth->getParticlePositions()[j].isOk3())
                        bParticlesValid = false;
                }
                for (int j = 0; j < pSimCloth->getParticlePositionsPrevious().getSize() && bParticlesValid; ++j)
                {
                    if (!pSimCloth->getParticlePositionsPrevious()[j].isOk3())
                        bParticlesValid = false;
                }
                for (int j = 0; j < pSimCloth->getParticleNormals().getSize() && bParticlesValid; ++j)
                {
                    if (!pSimCloth->getParticleNormals()[j].isOk3())
                        bParticlesValid = false;
                }
            }
        }
    }

    if (!bParticlesValid)
    {
        eTargetLodLevel = LOD_ANIMATED;
        return HK_SUCCESS;
    }

    {
        if (uiStepCounter == uiNumSteps)
        {
            const float fPredictionFactor = fCurrentFrameRemainder / fStepLength + 1.0f;

            for (DeformationBone& rBone : DeformationBoneA)
            {
                if (TransformsToPredict.get(rBone.uiBoneIndex))
                {
                    hkQsTransformf& rCached = ScaleFixupTransformsCache[rBone.uiBoneIndex];
                    hkQsTransformf endTransform;   // Q14: declared before the branch
                    if (bFirstStep)
                    {
                        rCached.set(m_transforms[rBone.uiBoneIndex]);
                    }
                    else
                    {
                        endTransform.set(m_transforms[rBone.uiBoneIndex]);
                        rCached.setInterpolate4(rBone.PreviousStepTransform, endTransform, hkSimdFloat32(fPredictionFactor));
                    }
                    rCached.m_scale = hkVector4f::getConstant<HK_QUADREAL_1>();
                }
            }

            for (DeformationBone& rBone : DeformationBoneA)
            {
                if (BoneMap[rBone.uiBoneIndex] != 0 && TransformsWritten.get(rBone.uiBoneIndex))
                {
                    // Q14: hold the bone through the update and acquire the parent in the local pass.
                    NiPointer<NiAVObject> spBone = BoneMap[rBone.uiBoneIndex];
                    NiTransform newWorldFromBone;
                    newWorldFromBone.m_fScale = 1.0f;   // Q14: the unit's NiTransform constructor sets the scale
                    const hkInt16 iParentIdx = spSkeleton->m_parentIndices[rBone.uiBoneIndex];
                    if (iParentIdx != -1 && BoneMap[iParentIdx])
                    {
                        hkQsTransformf parentFromBoneTransformNoScale;
                        {
                            const hkQsTransformf& rBoneCached = ScaleFixupTransformsCache[rBone.uiBoneIndex];
                            hkQsTransformf worldFromBoneTransformNoScale(rBoneCached.getTranslation(), rBoneCached.getRotation());
                            hkQsTransformf worldFromParentTransformNoScale(ScaleFixupTransformsCache[iParentIdx]);
                            parentFromBoneTransformNoScale.setMulInverseMul(worldFromParentTransformNoScale, worldFromBoneTransformNoScale);
                            parentFromBoneTransformNoScale.setScale(hkVector4f::getConstant<HK_QUADREAL_1>());
                        }

                        NiNode* pParentNode = BoneMap[rBone.uiBoneIndex]->m_pkParent;
                        if (!pParentNode)
                        {
                            NiNode* pNode = BoneMap[iParentIdx]->IsNode();
                            if (pNode)
                            {
                                pNode->AttachChild(BoneMap[rBone.uiBoneIndex], true);
                                pParentNode = pNode;
                            }
                        }

                        // Q14: bind the parent world transform before conversion and optional scaling.
                        const NiTransform& worldFromParent = pParentNode->m_kWorld;
                        NiTransform parentFromBone;
                        parentFromBone.m_fScale = 1.0f;   // Q14: the unit's NiTransform constructor sets the scale
                        HK2NINS_NiTransform(parentFromBone, parentFromBoneTransformNoScale);

                        const unsigned int uiScaleIdx = SkinBoneScalesIndices[iParentIdx];
                        if (uiScaleIdx != 0xffff)
                        {
                            const NiPoint3A& rScale = SkinBoneScales[uiScaleIdx];
                            NiTransform scaleMatrix;
                            scaleMatrix.m_fScale = 1.0f;   // Q14: the unit's NiTransform constructor sets the scale
                            scaleMatrix.MakeIdentity();
                            MakeDiagonal(scaleMatrix.m_Rotate, rScale.x, rScale.y, rScale.z);
                            parentFromBone = Product(scaleMatrix, parentFromBone);
                        }

                        newWorldFromBone = NiTransform_operator_mul_BGSInteractionUtils(&worldFromParent, NiTransform(), parentFromBone);
                        spBone->m_kWorld.m_fScale = newWorldFromBone.m_fScale;
                    }
                    else
                    {
                        HK2NINS_NiTransform(newWorldFromBone, ScaleFixupTransformsCache[rBone.uiBoneIndex]);
                        newWorldFromBone.m_Translate += SimulationOffset;
                    }
                    spBone->m_kWorld.m_Translate = newWorldFromBone.m_Translate;
                    spBone->m_kWorld.m_Rotate = newWorldFromBone.m_Rotate;
                }
            }

            const int iNumTransforms = m_transforms.getSize();
            for (int i = 0; i < iNumTransforms; ++i)
            {
                if (TransformsNeededForScaling.get(i))
                {
                    const hkMatrix4f& rTransform = m_transforms[i];   // Q14: named reference (symbol order)
                    LastClothUpdateResultTransforms[i].set(rTransform);
                }
            }

            bFirstFrame = false;

            for (DeformationBone& rBone : DeformationBoneA)
            {
                if (BoneMap[rBone.uiBoneIndex] != 0 && TransformsWritten.get(rBone.uiBoneIndex))
                {
                    NiPointer<NiNode> spParent = BoneMap[rBone.uiBoneIndex]->m_pkParent;
                    if (spParent)
                    {
                        NiTransform parentInvTransf;
                        parentInvTransf.m_fScale = 1.0f;   // Q14: the unit's NiTransform constructor sets the scale
                        InvertTransform(parentInvTransf, TransposePairs(spParent->m_kWorld));
                        NiTransform localTransf;   // Q14: construct before assigning the product
                        localTransf.m_fScale = 1.0f;   // Q14: the unit's NiTransform constructor sets the scale
                        localTransf = Product(parentInvTransf, BoneMap[rBone.uiBoneIndex]->m_kWorld);
                        BoneMap[rBone.uiBoneIndex]->m_kLocal = localTransf;
                    }
                }
            }
        }

        for (DeformationBone& rBone : DeformationBoneA)
        {
            if (TransformsToPredict.get(rBone.uiBoneIndex))
            {
                // Q14: pass the matrix directly in this loop.
                rBone.PreviousStepTransform.set(m_transforms[rBone.uiBoneIndex]);
            }
        }

        bFirstStep = false;
    }

    return HK_SUCCESS;
}
}   // namespace ns_BSClothUtils_BSTransformSet_notifyEndAccess
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
