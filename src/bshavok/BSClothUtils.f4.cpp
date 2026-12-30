// Functions of bshavok/BSClothUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "havok_base.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include "NiExtraData.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkBitFieldBase.h"
#include "types/hclAction.h"
#include "types/BSDynamicTriShape.h"
#include "types/MemoryManager.h"
#include "types/BSGeometry.h"
#include "types/BSTriShape.h"

// @f4 0x141dab060  bshavok/BSClothUtils.cpp:2551
namespace ns_BSClothUtils_ScaleSkinBones {
// src: Havok 2014.1.0 SDK, hkBitField.h (the storage: its word array and bit count, the constructor and getOffset)
template <typename ArrayType>
struct hkBitFieldStorage {
    ArrayType m_words;
    int m_numBits;

    __forceinline hkBitFieldStorage() : m_words(0), m_numBits(0) {}
    __forceinline int getOffset() const { return 0; }
};

// src: Havok 2014.1.0 SDK, hkBitField.h (storage name and layout from the symbol the calls bind to)
template <typename Storage>
class hkBitFieldBase {
public:
    __forceinline hkBitFieldBase() {}

    void setSizeAndFill(int startBit, int numBits, int fillValue);

    // src: Havok 2014.1.0 SDK, hkBitField.inl
    __forceinline int get(int index) const {
        const int wordIdx = (index >> 5) - m_storage.getOffset();
        return (m_storage.m_words[wordIdx] >> (index & 31)) & 1;
    }
    __forceinline void set(int index) {
        const int wordIdx = (index >> 5) - m_storage.getOffset();
        m_storage.m_words[wordIdx] |= 1 << (index & 31);
    }
    template <int FillBit>
    __forceinline void assignAll() {
        hkString::memSet4(m_storage.m_words.begin(), -FillBit, m_storage.m_words.getSize());
    }
    template <typename OtherStorage>
    __forceinline void orWith(const hkBitFieldBase<OtherStorage>& other) {
        const int deltaOffset = other.getOffset() - getOffset();
        hkUint32* __restrict wThis = &m_storage.m_words.begin()[deltaOffset];
        const hkUint32* __restrict wOther = other.m_storage.m_words.begin();
        int len = other.m_storage.m_words.getSize() - other.getOffset();
        while (len--)
            wThis[len] |= wOther[len];
    }
    __forceinline const hkUint32* getWords() const { return m_storage.m_words.begin(); }
    __forceinline int getNumWords() const { return m_storage.m_words.getSize(); }
    __forceinline int getOffset() const { return m_storage.getOffset(); }

    Storage m_storage;
};

// src: Havok 2014.1.0 SDK, hkBitField.h (the bit field over the heap word array)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > > {
public:
    __forceinline hkBitField() {}
};

template <class TScatterKey, class TScatterValue>
struct BSTDefaultScatterTable;

template <class TMapKey, class TMapValue, template <class, class> class TMapTable>
class BSTHashMap;

// The skeleton reached through the transform set; only its parent-index array is read here
// src: PDB 1.10.155 (base, the name and the parent-index array at their offsets)
class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;                  // 0x10
    hkArray<hkInt16> m_parentIndices;    // 0x18
};

// How a cloth state uses one transform set: one tracker per component (stand-in layout, from the offsets read in the loop below)
// src: PDB 1.10.155 (the flags, the tracker array and the tracker's three bit fields at their offsets)
class hclTransformSetUsage {
public:
    struct TransformTracker {
        hkBitField m_read;
        hkBitField m_readBeforeWrite;
        hkBitField m_written;            // 0x30
    };
    hkUint8 m_perComponentFlags[2];
    hkArray<TransformTracker> m_perComponentTransformTrackers;   // 0x08
};

// A cloth state and the transform sets it uses (stand-in layout)
// src: PDB 1.10.155 (base, the members and the transform set access with its index and usage)
class hclClothState : public hkReferencedObject {
public:
    struct TransformSetAccess {
        hkUint32 m_transformSetIndex;
        hclTransformSetUsage m_transformSetUsage;   // 0x08
    };
    hkStringPtr m_name;
    hkArray<hkUint32> m_operators;
    hkArray<hkUint32> m_usedBuffers;
    hkArray<TransformSetAccess> m_usedTransformSets;   // 0x40
    hkArray<hkUint32> m_usedSimCloths;
};

// The cloth data reached from the instance; only its cloth-state array is read here
// src: PDB 1.10.155 (base, the members at their offsets, the cloth state array at +0x58)
class hclClothData : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<const void*> m_simClothDatas;
    hkArray<const void*> m_bufferDefinitions;
    hkArray<const void*> m_transformSetDefinitions;
    hkArray<const void*> m_operators;
    hkArray<const hclClothState*> m_clothStateDatas;   // 0x58
};

// The base transform set: its transform array gives the bone count
// src: PDB 1.10.155 (base, the transform arrays at their offsets)
class hclTransformSet : public hkReferencedObject {
public:
    hkArray<hkMatrix4f> m_transforms;            // 0x10
    hkArray<hkMatrix4f> m_inverseTransposes;     // 0x20
};

namespace BSClothUtils {
// The game-side transform set (the skeleton pointer sits at its PDB offset)
// src: PDB 1.10.155 (base, the skeleton pointer and ScaleSkinBones with its parameters)
class BSTransformSet : public hclTransformSet {
public:
    void ScaleSkinBones(const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>& arBoneScaleMap,
        const hkBitField& arInterested);

    hkRefPtr<const hkaSkeleton> spSkeleton;      // 0x30
};
}

class hclSimClothInstance;
class hclBuffer;

// The cloth instance: its transform sets are walked in the loop below
// src: PDB 1.10.155 (base, the members at their offsets, the transform set array at +0x40)
class hclClothInstance : public hkReferencedObject {
public:
    const hclClothData* m_clothData;
    unsigned int m_currentState;
    float m_stateTiming;
    hkArray<hclSimClothInstance*> m_simClothInstances;
    hkArray<hclBuffer*> m_buffers;
    hkArray<hclTransformSet*> m_transformSets;   // 0x40
    hkArray<const hclAction*> m_actions;
};

namespace BSClothUtils {
void ScaleSkinBones(hclClothInstance* apCloth,
    const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>& arBoneScaleMap);
}

// src: PC_PDB_2019 0x141dab060
void BSClothUtils::ScaleSkinBones(hclClothInstance* apCloth,
    const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>& arBoneScaleMap)
{
    hkBitField transformsWritten;
    hkBitField transformsScalesInterested;
    for (int i = 0; i < apCloth->m_transformSets.getSize(); ++i) {
        BSTransformSet* pSet = static_cast<BSTransformSet*>(apCloth->m_transformSets[i]);
        transformsWritten.assignAll<0>();
        transformsWritten.setSizeAndFill(0, pSet->m_transforms.getSize(), 0);

        const hkArray<const hclClothState*>& states = apCloth->m_clothData->m_clothStateDatas;
        for (const hclClothState* const* it = states.begin(), * const* end = states.end(); it != end; ++it) {
            const hclClothState* pState = *it;
            for (int j = 0; j < pState->m_usedTransformSets.getSize(); ++j) {
                if (pState->m_usedTransformSets[j].m_transformSetIndex == (hkUint32)i) {
                    transformsWritten.orWith(pState->m_usedTransformSets[j].m_transformSetUsage.m_perComponentTransformTrackers[0].m_written);
                    break;
                }
            }
        }

        transformsScalesInterested.assignAll<0>();
        transformsScalesInterested.setSizeAndFill(0, pSet->m_transforms.getSize(), 0);
        for (int k = 0; k < pSet->m_transforms.getSize(); ++k) {
            if (transformsWritten.get(k)) {
                const hkInt16 parent = pSet->spSkeleton->m_parentIndices[k];
                if (parent != -1 && !transformsWritten.get(parent))
                    transformsScalesInterested.set(parent);
            }
        }
        pSet->ScaleSkinBones(arBoneScaleMap, transformsScalesInterested);
    }
}
}   // namespace ns_BSClothUtils_ScaleSkinBones

// @f4 0x141dab3f0  bshavok/BSClothUtils.cpp:2623
namespace ns_BSClothUtils_BSInstantiationUtil_instantiateTransformSet {
// ---- types the shared headers do not carry yet ---------------------------

class hkaSkeleton;
class hclClothData;
class hclClothInstance;
class hclOperator;
class hclTransformSet;
class hclTransformSetDefinition;

// src: PC_PDB_2019 (NiObjectNET 0x28 bytes: m_kName at 0x10 after the NiRefObject part)
class NiObjectNET : public NiObject
{
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;   // 0x10
};

class NiAVObject : public NiObjectNET
{
};

enum hclOperatorType
{
    HCL_OPERATOR_SIMPLE_MESH_BONE_DEFORM = 17,
};

// One transform set a cloth data defines: the skeleton it animates.  // src: reasoned
class hclTransformSetDefinition : public hkReferencedObject
{
public:
    const hkaSkeleton* m_skeletonAndFlags;   // 0x10: the skeleton, with a flag in the low bit
};

// A step of a cloth simulation.  // src: reasoned
class hclOperator : public hkReferencedObject
{
public:
    hkStringPtr m_name;              // 0x10
    hclOperatorType m_type;          // 0x18
};

// A bone/triangle pair of the simple mesh bone deform operator.  // src: reasoned
class hclTriangleBonePair
{
public:
    unsigned short m_boneOffset;      // 0x00: the bone index, followed by six flag bits
    unsigned short m_triangleOffset;  // 0x02
};

// Deforms a mesh with per-bone transforms, one pair for every triangle vertex.  // src: reasoned
class hclSimpleMeshBoneDeformOperator : public hclOperator
{
public:
    unsigned int m_inputBufferIdx;                    // 0x20
    unsigned int m_outputTransformSetIdx;             // 0x24
    hkArray<hclTriangleBonePair> m_triangleBonePairs; // 0x28
};

// Everything one cloth declares: its sets, buffers and operators.  // src: PC_PDB_2019 layout (hclClothData, 128 bytes;
// the members this function reads)
class hclClothData : public hkReferencedObject
{
public:
    hkStringPtr m_name;                                                   // 0x10
    hkArray<const void*> m_simClothDatas;                                 // 0x18
    hkArray<const void*> m_bufferDefinitions;                             // 0x28
    hkArray<const hclTransformSetDefinition*> m_transformSetDefinitions;  // 0x38
    hkArray<const hclOperator*> m_operators;                              // 0x48
};

// A transform set the cloth instance fills in.  // src: reasoned
class hclTransformSet : public hkReferencedObject
{
};

// The runtime state of one cloth data.  // src: reasoned
class hclClothInstance : public hkReferencedObject
{
public:
    const hclClothData* m_clothData;   // 0x10

    void setTransformSet(unsigned int uiIndex, hclTransformSet* pTransformSet);
};

// The set of skeletons the cloth's transform sets bind to: BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>,
// BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> > (src: map names of 0x141db0890)
class BSSkeletonSet
{
public:
    // src: map (BSTSetBase<...>::SetForEachConstShimFunctor<lambda>): the visitor the set hands to the table walk
    template <typename FUNCTOR>
    class SetForEachConstShimFunctor
    {
    public:
        const FUNCTOR* m_pFunctor;   // 0x00
    };

    // src: reasoned (the set's ForEach wraps the functor in the shim and walks the table)
    template <typename FUNCTOR>
    void ForEach(const FUNCTOR& arFunctor) const
    {
        SetForEachConstShimFunctor<FUNCTOR> shim;
        shim.m_pFunctor = &arFunctor;
        BSTScatterTableBase_ForEachImpl_lambda_fbc51225(&shim);
    }

    // BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton>,BSTSetKeyValuePolicy,
    // BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton> >,BSTScatterTableHeapAllocator<...>,8> >::ForEachImpl<
    // SetForEachConstShimFunctor<lambda> > (the lambda type is local to the caller, so the shim is passed untyped)
    void BSTScatterTableBase_ForEachImpl_lambda_fbc51225(const void* apShim) const;
};

// Holder the cloth instance keeps its skeleton set in.  // src: reasoned
class BSClothSkeletonSets
{
public:
    void* m_pOwner;          // 0x00
    BSSkeletonSet m_set;     // 0x08
};

// What an instantiation is given: the instance to fill, the object it deforms and its place in the world.
// src: PDB 1.10.155 (hclInstantiationInput)
class hclInstantiationInput
{
public:
    hclClothInstance* m_clothInstance;     // 0x00
    NiAVObject* m_object;                  // 0x08
    BSClothSkeletonSets* m_skeletonSets;   // 0x10
    void* m_reserved;                      // 0x18
    NiTransform m_transform;               // 0x20
};

class hclInstantiationOutput;
class hclInstantiationUtil : public hkReferencedObject
{
public:
    const hclInstantiationInput* m_input;   // 0x10
    hclInstantiationOutput* m_reserved;                       // 0x18
};

// src: Havok (hkLocalArray: an array whose buffer comes from the thread's stack allocator; constructor as verified in
// 0x14186fe90; the destructor gives the stack buffer back and lets ~hkArray free a reallocated heap buffer)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    ~hkLocalArray()
    {
        if (!wasReallocated())
        {
            this->clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    hkBool wasReallocated() const { return m_localMemory != this->m_data; }

    T* m_localMemory;
    int m_initialCapacity;
};

namespace BSClothUtils
{
    // Moves one skeleton's bone transforms onto the cloth instance.  // src: PC_PDB_2019 0x141dab860
    class BSTransformSet : public hclTransformSet
    {
    public:
        BSTransformSet(NiAVObject& cloth3d, const hkaSkeleton& skeleton,
                       const hkArray<unsigned short>& boneIndices, const char* pName,
                       hclClothInstance* pClothInstance, const NiTransform& transform,
                       const BSFixedString& name);

    private:
        unsigned char m_setData[432];   // the transform set's own state
    };

    class BSInstantiationUtil : public hclInstantiationUtil
    {
    public:
        NiAVObject* pCloth3d;   // 0x20

    private:
        void instantiateTransformSet();
    };
}

// Fills the cloth instance's transform sets from the skeleton sets the cloth data names.
// src: PC_PDB_2019 0x141dab3f0
void BSClothUtils::BSInstantiationUtil::instantiateTransformSet()
{
    for (unsigned int uiIndex = 0;
         uiIndex < (unsigned int)this->m_input->m_clothInstance->m_clothData->m_transformSetDefinitions.getSize();
         ++uiIndex)
    {
        const hkaSkeleton* ptransformSetSkel = 0;
        BSTransformSet* pTransformSet = 0;
        const hclTransformSetDefinition* pDefinition =
            this->m_input->m_clothInstance->m_clothData->m_transformSetDefinitions[uiIndex];
        const hkUlong uiSkeletonAndFlag = (hkUlong)pDefinition->m_skeletonAndFlags;
        const hkaSkeleton* pWantedSkeleton = (const hkaSkeleton*)(uiSkeletonAndFlag & ~(hkUlong)1);
        if (pWantedSkeleton != 0)
        {
            auto matcher = [&ptransformSetSkel, pWantedSkeleton](const hkRefPtr<hkaSkeleton>& skeleton)
            {
                if (skeleton == pWantedSkeleton)
                    ptransformSetSkel = skeleton;
            };
            this->m_input->m_skeletonSets->m_set.ForEach(matcher);
        }

        hkLocalArray<unsigned short> deformedBoneIdxA(20);
        const hkArray<const hclOperator*>& operators = this->m_input->m_clothInstance->m_clothData->m_operators;
        const hclOperator* const* ppOperator = operators.begin();
        const hclOperator* const* ppOperatorEnd = operators.end();
        while (ppOperator != ppOperatorEnd)
        {
            const hclOperator* pOperator = *ppOperator;
            if (pOperator->m_type == HCL_OPERATOR_SIMPLE_MESH_BONE_DEFORM)
            {
                const hclSimpleMeshBoneDeformOperator* pDeformOperator =
                    (const hclSimpleMeshBoneDeformOperator*)pOperator;
                const hclTriangleBonePair* pPair = pDeformOperator->m_triangleBonePairs.begin();
                const hclTriangleBonePair* pPairEnd = pDeformOperator->m_triangleBonePairs.end();
                while (pPair != pPairEnd)
                {
                    deformedBoneIdxA.pushBack((unsigned short)(pPair->m_boneOffset >> 6));
                    ++pPair;
                }
            }
            ++ppOperator;
        }

        if (ptransformSetSkel != 0 && this->m_input->m_object != 0)
        {
            pTransformSet = new BSTransformSet(
                *this->m_input->m_object, *ptransformSetSkel, deformedBoneIdxA,
                this->m_input->m_clothInstance->m_clothData->m_name.cString(),
                this->m_input->m_clothInstance, this->m_input->m_transform, this->pCloth3d->GetName());
        }
        this->m_input->m_clothInstance->setTransformSet(uiIndex, pTransformSet);
        if (pTransformSet != 0)
            pTransformSet->removeReference();
    }
}
}   // namespace ns_BSClothUtils_BSInstantiationUtil_instantiateTransformSet

// @f4 0x141db0420  bshavok/BSClothUtils.cpp:2687
namespace ns_BSClothUtils_lambda_ce4fe95d_operator_call {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.

namespace BSStringPool {
class Entry;
}

// src: PDB 1.10.155 (class BSFixedString: the member pData, the copy and assignment, QString and the destructor)
// The interned-string handle: the shared header gives only the entry pointer, so the copy, assignment, text and
// destruction used here are declared on this stand-in, at the same layout.
class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& rhs);
    const char* QString() const;

    BSStringPool::Entry* pData;
};

class BSTriShape;

// src: PDB 1.10.155 (class NiStringExtraData, base, the member m_kString at 0x18)
class NiStringExtraData : public NiExtraData {
public:
    BSFixedString m_kString;
};

// The scene object base, with the tri-shape query in its slot and the name at its offset.
// src: PDB 1.10.155 (class NiObjectNET: the member m_kName at 0x10 and GetExtraData; the virtual slots are NiObject's, whose IsTriShape is slot 10, offset 0x50)
class NiObjectNET {
public:
    virtual ~NiObjectNET();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual BSTriShape* IsTriShape();

    NiExtraData* GetExtraData(const BSFixedString& name) const;

    char unknown008[8];
    BSFixedString m_kName;
};

// src: PDB 1.10.155 (class BSGeometry, base, the member ucType at 0x158; the range before it is a gap)
class BSGeometry : public NiObjectNET {
public:
    char unknown018[0x140];
    uint8_t ucType;
};

// src: PDB 1.10.155 (class BSTriShape, base)
class BSTriShape : public BSGeometry {};

namespace BSClothUtils {
// src: PC_PDB_2019 0x141daf630 (function name and parameter)
BSDynamicTriShape* ConvertBSTriShapeToBSDynamicTriShape(BSTriShape* shape);

// src: PDB 1.10.155 (class BSInstantiationUtil, the nested struct Mesh: the members pName at 0 and SectionA at 8, the size, 0x28; the array class is a stand-in of ours)
class BSInstantiationUtil {
public:
    struct Mesh {
        char* pName;
        // The scrap array of converted shapes (the shared headers give the allocator and the array base;
        // the element store on append is written here).
        class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
        public:
            void Add(BSDynamicTriShape* const& value)
            {
                const uint32_t capacity = this->capacity;
                uint32_t index;
                {
                    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
                    index = AddUninitialized(allocator, capacity, sizeof(BSDynamicTriShape*));
                }
                new (static_cast<BSDynamicTriShape**>(data) + index) BSDynamicTriShape*(value);
            }
        } SectionA;
    };
};
}

// The buffer definition reached through the second capture: only its name string is read here.
// src: PDB 1.10.155 (class hclBufferDefinition, the member m_name at 0x10, the size, 0x48; the base and the range before the name are a gap)
struct hclBufferDefinition {
    char unknown000[0x10];
    hkStringPtr m_name;
};

// The cached extra-data name the geometry name is replaced from, when present.
extern BSFixedString CachedNameExtraDataNameSC;

// src: PDB 1.10.155 (the lambda class, named as the PDB names it, with its two pointer captures)
class lambda_ce4fe95da14229312382f38b92f82bcb {
public:
    int operator()(BSGeometry* apGeom) const;

    BSClothUtils::BSInstantiationUtil::Mesh* pmesh;
    const hclBufferDefinition* apBufferDefinition;
};

// src: PDB 1.10.155 0x141db0420 (the lambda's call operator and its parameter)
int lambda_ce4fe95da14229312382f38b92f82bcb::operator()(BSGeometry* apGeom) const
{
    if (apGeom) {
        BSTriShape* shape = apGeom->IsTriShape();
        if (shape) {
            const uint8_t type = shape->ucType;
            if ((static_cast<uint8_t>(type - 3) & 0xfa) == 0 && type != 7) {
                const size_t nameLength = apBufferDefinition->m_name ? apBufferDefinition->m_name.getLength() : 0; // Q14: the buffer-name length, kept for the bytes (the PDB lists no such local); 356 B with it, 330 B with the length recomputed at the comparison call
                BSFixedString geometryName(apGeom->m_kName);
                const NiExtraData* extra = apGeom->GetExtraData(CachedNameExtraDataNameSC);
                if (extra)
                    geometryName = static_cast<const NiStringExtraData*>(extra)->m_kString;

                if (apBufferDefinition->m_name) {
                    const char* name = geometryName.QString(); // Q14: the geometry-name text, kept for the bytes (the PDB lists no such local); 356 B with it, 347 B with the text query written inline at the comparison call
                    if (strncmp(apBufferDefinition->m_name, name, nameLength) == 0)
                        pmesh->SectionA.Add(BSClothUtils::ConvertBSTriShapeToBSDynamicTriShape(shape));
                } else {
                    pmesh->SectionA.Add(BSClothUtils::ConvertBSTriShapeToBSDynamicTriShape(shape));
                }
            }
        }
    }

    return 0;
}
}   // namespace ns_BSClothUtils_lambda_ce4fe95d_operator_call

// @f4 0x141db0dc0  Havok/common/base/container/array/hkArrayUtil.inl:52
namespace ns_hkArrayUtil_constructWithArray_hclTransformSetUsage_TransformTracker {
// src: Havok 2014 SDK Common/Base/Container/Array/hkArrayUtil.inl:50-56 (constructWithArray, TypeIsClass); Common/Base/Container/BitField/hkBitField.h:52-85,240-311,455-474 and hkBitField.inl:47-51,555-583 (copy ctor, copy); layouts from PDB (PC_PDB_2019 1.10.155)

// havok/source/common/base/container/bitfield/hkbitfield.h:43  (size 0x18)
template<class T0> struct hkBitFieldStorage;
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
    __forceinline hkBitFieldStorage(int startBit, int numBits)   // hkBitField.h:58
    :   m_words((numBits + 31 ) >> 5)
    ,   m_numBits(numBits)
    {
        m_words.setSize((numBits + 31 ) >> 5);
    }
    __forceinline int getOffset() const { return 0; }   // hkBitField.h:80
    __forceinline int getSize() const { return m_numBits; }   // hkBitField.h:84
    hkArray<unsigned int,hkContainerHeapAllocator> m_words;   // 0x0
    int m_numBits;   // 0x10
};

// havok/source/common/base/container/bitfield/hkbitfield.h:231  (size 0x18)
template<class T0> class hkBitFieldBase;
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
    typedef hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > Storage;
    __forceinline hkBitFieldBase(const hkBitFieldBase& other)   // hkBitField.inl:47
    :   m_storage(other.getStartBit(), other.getSize())
    {
        copy(other);
    }
    __forceinline int getSize() const { return m_storage.getSize(); }
    __forceinline int getStartBit() const { return m_storage.getOffset() << 5; }
    __forceinline int getOffset() const { return m_storage.getOffset(); }
    __forceinline int getNumWords() const { return m_storage.getOffset() + m_storage.m_words.getSize(); }
    __forceinline unsigned int* accessWords() { return m_storage.m_words.begin(); }
    __forceinline const unsigned int* getWords() const { return m_storage.m_words.begin(); }
    __forceinline void copy(const hkBitFieldBase& other)   // hkBitField.inl:577
    {
        copy(other.getWords(), other.getOffset(), other.getNumWords() - other.getOffset());
    }
    __forceinline void copy(const unsigned int* __restrict ptrOther, int otherOffset, int otherNumWords)   // hkBitField.inl:555
    {
        const int s0 = getOffset();
        const int s = hkMath::max2(s0, otherOffset);
        const int e = hkMath::min2(getNumWords(), otherOffset + otherNumWords);
        const int len = e - s;
        unsigned int* __restrict wThis = &accessWords()[s - s0];
        const unsigned int* __restrict wOther = &ptrOther[s - otherOffset];
        hkString::memCpy4(wThis, wOther, len);
    }
    Storage m_storage;   // 0x0
};

// havok/source/common/base/container/bitfield/hkbitfield.h:455  (size 0x18)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
    typedef hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > > Base;
    __forceinline hkBitField(const hkBitField& other) : Base(other) {}   // hkBitField.h:471
};

struct hclTransformSetUsage
{
    struct TransformTracker
    {
        __forceinline TransformTracker(const TransformTracker& o) : m_read(o.m_read), m_readBeforeWrite(o.m_readBeforeWrite), m_written(o.m_written) {}
        hkBitField m_read;   // 0x0
        hkBitField m_readBeforeWrite;   // 0x18
        hkBitField m_written;   // 0x30
    };
};

void hkArrayUtil_constructWithArray_hclTransformSetUsage_TransformTracker(hclTransformSetUsage::TransformTracker* t, int n, const hclTransformSetUsage::TransformTracker* tcopy, hkTrait::TraitBool<0> tag)
{
    hkArrayUtil::constructWithArray(t, n, tcopy, tag);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hclTransformSetUsage_TransformTracker

// @f4 0x141db1870
namespace ns_hclTransformSetUsage_TransformTracker_ctor_BSClothUtils {
template<typename WordArray>
struct hkBitFieldStorage
{
    __forceinline hkBitFieldStorage(int numBits) : m_words(getNumWordsFor(numBits)), m_numBits(numBits) {}

    static __forceinline int getNumWordsFor(int numBits) { return (numBits + 31) >> 5; }
    __forceinline int getNumWords() const { return getNumWordsFor(m_numBits); }

    WordArray m_words;
    int m_numBits;
};

template<typename Storage>
class hkBitFieldBase
{
public:
    __forceinline hkBitFieldBase(int numBits) : m_storage(numBits) {}

    Storage m_storage;
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > >
{
public:
    __forceinline hkBitField(const hkBitField& other)
        : hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > >(other.m_storage.m_numBits)
    {
        const int numWords = m_storage.getNumWords();
        m_storage.m_words.setSize(numWords);
        hkString::memCpy4(m_storage.m_words.begin(), other.m_storage.m_words.begin(),
            hkMath::min2(numWords, other.m_storage.m_words.getSize()));
    }
};

struct hclTransformSetUsage
{
    struct TransformTracker
    {
        TransformTracker(const TransformTracker& other);

        hkBitField m_read;
        hkBitField m_readBeforeWrite;
        hkBitField m_written;
    };
};

// src: PC_PDB_2019 0x141db1870
hclTransformSetUsage::TransformTracker::TransformTracker(const TransformTracker& other)
    : m_read(other.m_read), m_readBeforeWrite(other.m_readBeforeWrite), m_written(other.m_written)
{
}
}   // namespace ns_hclTransformSetUsage_TransformTracker_ctor_BSClothUtils

// @f4 0x141db2020  bshavok/BSClothUtils.cpp:1234
// Frees the four temporary vertex buffers of a cloth buffer bound to a tri-shape, then drops the shape reference.


extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}










// src: RTTI
class hclBuffer : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x141e18b50
    virtual ~hclBuffer();
    uint64_t m_positions_m_bufferStart;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t m_triangles_m_bufferStart;
    uint64_t unk030;
    uint64_t m_normals_m_bufferStart;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t m_tangents_m_bufferStart;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t m_biTangents_m_bufferStart;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
};

namespace BSClothUtils {

// src: RTTI
class BSTriShapeBuffer : public hclBuffer {
public:
    // src: PC_PDB_2019 0x141db2020
    virtual ~BSTriShapeBuffer();

    NiPointer<BSTriShape> shape;
    __m128* tempBuffer0;
    __m128* tempBuffer1;
    __m128* tempBuffer2;
    __m128* tempBuffer3;
};

BSTriShapeBuffer::~BSTriShapeBuffer()
{
    __m128* buffer0 = tempBuffer0;
    if (buffer0) {
        MemoryManager::Instance().Deallocate(buffer0, true);
    }
    __m128* buffer1 = tempBuffer1;
    if (buffer1) {
        MemoryManager::Instance().Deallocate(buffer1, true);
    }
    __m128* buffer2 = tempBuffer2;
    if (buffer2) {
        MemoryManager::Instance().Deallocate(buffer2, true);
    }
    __m128* buffer3 = tempBuffer3;
    if (buffer3) {
        MemoryManager::Instance().Deallocate(buffer3, true);
    }
}

}

// @f4 0x141db2210
namespace ns_hclTransformSet_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc






class __declspec(novtable) hclTransformSet : public hkReferencedObject {
public:
    virtual ~hclTransformSet();
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_transforms;          // 10
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_inverseTransposes;   // 20
};

// src: PC_PDB_2019 0x141db2210
hclTransformSet::~hclTransformSet() {
}
}   // namespace ns_hclTransformSet_dtor

// @f4 0x141db24d0  Havok/common/base/container/array/hkarray.inl:583
#pragma push_macro("s_alloc")
namespace ns_hkArray_operator_assign_hclTransformSetUsage {
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc


namespace hclTransformSetUsage
{
struct TransformTracker
{
	TransformTracker(TransformTracker const&);
	~TransformTracker();
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_a;
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_b;
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_c;
};
}

// src: PC_PDB_2019 0x141db24d0
hkArray<hclTransformSetUsage::TransformTracker,hkContainerHeapAllocator>& hkArray_operator_assign_hclTransformSetUsage(hkArray<hclTransformSetUsage::TransformTracker,hkContainerHeapAllocator>* self, hkArray<hclTransformSetUsage::TransformTracker,hkContainerHeapAllocator> const* a)
{
	*self = *a;
	return *self;
}
}   // namespace ns_hkArray_operator_assign_hclTransformSetUsage
#pragma pop_macro("s_alloc")

// @f4 0x141db2740
namespace ns_hclTransformSetUsage_operator_assign {

struct hclTransformSetUsage {
    struct TransformTracker {
        hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator>> m_read;
        hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator>> m_readBeforeWrite;
        hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator>> m_written;
        TransformTracker(const TransformTracker& other);
        ~TransformTracker();
    };

    hkUint8 m_perComponentFlags[2];
    hkArray<TransformTracker, hkContainerHeapAllocator> m_perComponentTransformTrackers;

    hclTransformSetUsage& operator=(const hclTransformSetUsage& other);
};

hclTransformSetUsage& hclTransformSetUsage::operator=(const hclTransformSetUsage& other) {
    m_perComponentFlags[0] = other.m_perComponentFlags[0];
    m_perComponentFlags[1] = other.m_perComponentFlags[1];
    m_perComponentTransformTrackers = other.m_perComponentTransformTrackers;
    return *this;
}
}   // namespace ns_hclTransformSetUsage_operator_assign

// @f4 0x141db3740  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hclTransformSetUsage_TransformTracker_copyFromArray {


// src: PDB 1.10.155
struct hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >
{
};

namespace hclTransformSetUsage
{
	// src: PDB 1.10.155
	struct TransformTracker
	{
		TransformTracker(const TransformTracker& other);
		~TransformTracker();

		hkBitField m_read;
		hkBitField m_readBeforeWrite;
		hkBitField m_written;
	};
}

// The tracker set's array, with the copy routine the game compiles out of line.
struct TransformTrackerArray : public hkArrayBase<hclTransformSetUsage::TransformTracker>
{
	TransformTrackerArray& copyFromArray(hkMemoryAllocator& alloc, const TransformTrackerArray& a, hkTrait::TypeIsClass isClass);
};

// Copies a into this array: reserves room, destroys the elements past the new
// size, assigns the overlapping ones and constructs the rest from a.
// src: PC_PDB_2019 0x141db3740
TransformTrackerArray& TransformTrackerArray::copyFromArray(
	hkMemoryAllocator& alloc,
	const TransformTrackerArray& a,
	hkTrait::TypeIsClass isClass)
{
	int oldSize = m_size;
	int newSize = a.getSize();
	int copiedSize = newSize > oldSize ? oldSize : newSize;

	_reserve(alloc, newSize);

	hkArrayUtil::destruct(m_data + newSize, oldSize - newSize, hkTrait::TypeIsClass());
	copy(m_data, a.m_data, copiedSize);
	hkArrayUtil::constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize, hkTrait::TypeIsClass());

	m_size = newSize;
	return *this;
}
}   // namespace ns_hkArrayBase_hclTransformSetUsage_TransformTracker_copyFromArray
