// Functions of Havok/cloth/cloth/operator/skin/hclSkinOperatorCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hclOperator.h"
#include "types/LinearBlendSkinning.h"
#include "types/DualQuaternionSkinning.h"

// @f4 0x141e36b10  Havok/cloth/cloth/operator/skin/hclSkinOperatorCpu.cpp:33
namespace ns_hclSkinOperator_dtor {
// src: checked FO4 array-release reference. Destructor identities follow RTTI hclSkinOperator, hclOperator, hkBaseObject; field offsets and element strides recovered from target.
struct hkMemoryAllocator{virtual void slot0();virtual void blockAlloc();virtual void blockFree();virtual void bufAlloc();virtual void Free(void*,unsigned);};extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
template<class T>struct Array{T* data;int count;unsigned capacity;void Clear(hkMemoryAllocator& allocator){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)allocator.Free(data,(cap&0x3fffffffu)*sizeof(T));data=0;capacity=0x80000000u;}~Array(){Clear(hkContainerHeapAllocator_s_alloc);}};
struct Record64{float field0,field4,field8,fieldc,field10,field14,field18,field1c,field20,field24,field28,field2c,field30,field34,field38,field3c;};struct String{const char* value;void hkStringPtr_dtor();~String(){hkStringPtr_dtor();}};
struct hclOperator:hkBaseObject{unsigned short field8,fielda;unsigned fieldc;String name;unsigned field18,field1c;virtual ~hclOperator(){}};
struct hclSkinOperator:hclOperator{Array<unsigned short> array20,array30;Array<Record64> array40;Array<unsigned short> array50;virtual ~hclSkinOperator();};hclSkinOperator::~hclSkinOperator(){}
}   // namespace ns_hclSkinOperator_dtor

// @f4 0x141e36df0  Havok/cloth/cloth/operator/skin/hclSkinOperatorCpu.cpp:58
namespace ns_hclSkinOperator_executeCpu_linear {
extern "C" char hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::s_alloc

struct SkinningMatrixAllocator
{
    hkMemoryAllocator& get(const void*) const { return reinterpret_cast<hkMemoryAllocator&>(hkContainerHeapAllocator_s_alloc); }
};

class SkinningMatrixArray : public hkArray<hkMatrix4f, SkinningMatrixAllocator>
{
public:
    explicit SkinningMatrixArray(int capacity)
        : hkArray<hkMatrix4f, SkinningMatrixAllocator>(capacity ? hkAllocateStack<hkMatrix4f>(capacity) : 0, 0,
                                                      capacity),
          m_stackData(begin()), m_stackCapacity(capacity)
    {}

    __forceinline ~SkinningMatrixArray() { hkDeallocateStack(m_stackData, m_stackCapacity); }

private:
    hkMatrix4f* m_stackData;
    int m_stackCapacity;
};

class hkMonitorStream
{
public:
    static inline hkMonitorStream& getInstance();

    void addTimerCommand(const char* command)
    {
        char* end = m_end;
        if (end < m_capacityMinusPadding)
        {
            TimerCommand* timer = reinterpret_cast<TimerCommand*>(end);
            timer->m_command = command;
            timer->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = end + sizeof(TimerCommand);
        }
    }

private:
    struct TimerCommand
    {
        const char* m_command;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusPadding;
};

extern "C" hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

inline hkMonitorStream& hkMonitorStream::getInstance()
{
    return *hkMonitorStream_m_instance.getData();
}

class hclWorld;
struct hclDualQuaternion;

class hclBuffer : public hkReferencedObject
{
public:
    hclBuffer();
    virtual ~hclBuffer();

    const hkMatrix4f& getWorldToBuffer() const { return m_worldToBuffer; }

private:
    struct VectorChannel
    {
        void* m_data;
        int m_size;
        hkUint8 m_stride;
        hkUint32 m_flags;
    };

    struct IndexChannel
    {
        void* m_data;
        int m_size;
        hkUint16 m_stride;
    };

    VectorChannel m_positions;
    IndexChannel m_indices;
    VectorChannel m_normals;
    VectorChannel m_tangents;
    VectorChannel m_bitangents;
    hkMatrix4f m_bufferToWorld;
    hkMatrix4f m_worldToBuffer;
    hkUint32 m_bufferFlags;
};

class hclTransformSet : public hkReferencedObject
{
public:
    hkArrayBase<hkMatrix4f> m_transforms;
};

struct hclSkinningParameters;

class hclSkinOperator : public hkReferencedObject
{
public:
    struct BoneInfluence;

    void executeCpu_linear(const hclBuffer& inputBuffer, const hclTransformSet& transformSet,
                           const hclBuffer& outputBuffer, const hclWorld* world) const;

    template <class Skinning>
    void executeCpu(hclSkinningParameters& parameters, const hclBuffer& inputBuffer,
                    const hclTransformSet& transformSet, const hclBuffer& outputBuffer, const hclWorld* world) const;

private:
    void buildCompositeMatrices(hkArrayBase<hkMatrix4f>& composites, const hclTransformSet& transformSet,
                                const hclBuffer& outputBuffer) const;

    hkStringPtr m_name;
    int m_operatorType;
    hkArrayBase<BoneInfluence> m_boneInfluences;
    hkArrayBase<hkUint16> m_boneInfluenceStartPerVertex;
    hkArrayBase<hkMatrix4f> m_boneFromSkinMeshTransforms;
    hkArrayBase<hkUint16> m_transformSubset;
    hkBool m_skinPosition;
    hkBool m_skinNormal;
    hkBool m_skinTangent;
    hkBool m_skinBitangent;
    hkUint32 m_inputBufferIdx;
    hkUint32 m_outputBufferIdx;
    hkUint32 m_transformSetIdx;
    hkUint16 m_startVertex;
    hkUint16 m_endVertex;
    hkUint16 m_dualQuaternionMode;
    hkUint8 m_numTransformsPerSubset;
};

struct hclSkinningParameters
{
    const hkMatrix4f* m_compositeMatrices;
    const hclDualQuaternion* m_dualQuaternions;
    const hclSkinOperator::BoneInfluence* m_boneInfluences;
    const hkUint16* m_boneInfluenceStartPerVertex;
    hclBuffer m_input;
    hclBuffer m_output;
    int m_numCompositeMatrices;
};

static_assert(sizeof(hclBuffer) == 0x110, "Cloth buffer layout");
static_assert(sizeof(hclSkinningParameters) == 0x250, "Skinning parameter layout");

__forceinline void hclSkinOperator::buildCompositeMatrices(hkArrayBase<hkMatrix4f>& composites,
                                                          const hclTransformSet& transformSet,
                                                          const hclBuffer& outputBuffer) const
{
    hkMonitorStream::getInstance().addTimerCommand("TtBuild composite matrices");
    const int numSubsets = m_transformSubset.getSize();
    if (numSubsets > 0)
    {
        composites.setSizeUnchecked(numSubsets * m_numTransformsPerSubset);
        const hkUint32 numTransforms = transformSet.m_transforms.getSize();
        const hkMatrix4f* boneFromSkinMesh = m_boneFromSkinMeshTransforms.begin();
        hkMatrix4f* composite = composites.begin();
        for (hkUint32 subset = 0; subset < static_cast<hkUint32>(numSubsets); ++subset)
        {
            const hkMatrix4f* transform = transformSet.m_transforms.begin() +
                                          m_transformSubset[subset] * m_numTransformsPerSubset;
            for (hkUint32 component = 0; component < m_numTransformsPerSubset; ++component)
            {
                hkMath::prefetch128(boneFromSkinMesh + 1);
                hkMath::prefetch128(transform + 1);
                hkMath::prefetch128(composite + 1);
                if (m_transformSubset[subset] * m_numTransformsPerSubset + component < numTransforms)
                {
                    hkMatrix4f worldFromSkinMesh;
                    worldFromSkinMesh.setMulAffine(*transform, *boneFromSkinMesh);
                    composite->setMulAffine(outputBuffer.getWorldToBuffer(), worldFromSkinMesh);
                }
                ++boneFromSkinMesh;
                ++transform;
                ++composite;
            }
        }
    }
    else
    {
        const hkUint32 numTransforms = transformSet.m_transforms.getSize();
        composites.setSizeUnchecked(numTransforms);
        hkMatrix4f* composite = composites.begin();
        const hkMatrix4f* boneFromSkinMesh = m_boneFromSkinMeshTransforms.begin();
        const hkMatrix4f* transform = transformSet.m_transforms.begin();
        for (hkUint32 bone = 0; bone < numTransforms; ++bone)
        {
            hkMath::prefetch128(boneFromSkinMesh + 1);
            hkMath::prefetch128(transform + 1);
            hkMath::prefetch128(composite + 1);
            hkMatrix4f worldFromSkinMesh;
            worldFromSkinMesh.setMulAffine(*transform, *boneFromSkinMesh);
            composite->setMulAffine(outputBuffer.getWorldToBuffer(), worldFromSkinMesh);
            ++boneFromSkinMesh;
            ++transform;
            ++composite;
        }
    }
    hkMonitorStream::getInstance().addTimerCommand("Et");
}

// src: PC_PDB_2019 0x141e36df0
void hclSkinOperator::executeCpu_linear(const hclBuffer& bufferIn, const hclTransformSet& transformSetIn,
                                        const hclBuffer& bufferOut, const hclWorld* world) const
{
    const int numComposites = m_transformSubset.getSize() > 0
                                 ? m_transformSubset.getSize() * m_numTransformsPerSubset
                                 : transformSetIn.m_transforms.getSize();
    SkinningMatrixArray composites(numComposites);
    buildCompositeMatrices(composites, transformSetIn, bufferOut);
    hclSkinningParameters parameters;
    parameters.m_numCompositeMatrices = numComposites;
    parameters.m_compositeMatrices = composites.begin();
    executeCpu<LinearBlendSkinning>(parameters, bufferIn, transformSetIn, bufferOut, world);
}
}   // namespace ns_hclSkinOperator_executeCpu_linear

// @f4 0x141e374c0  Havok/cloth/cloth/operator/skin/hclSkinOperatorCpu.cpp:82
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclSkinOperator_executeCpu_dual {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        if (m_end < m_capacityMinus16) {
            TimerCommand *entry = m_end;
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};
class hclTransformSet : public hkReferencedObject {
public:
    hkArray<hkMatrix4f> m_transforms, m_inverseTransposes;
};
struct hclVectorBuffer {
    void *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkUint32 m_flags;
};
struct hclTriangleBuffer {
    const void *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
public:
    hclBuffer();
    virtual ~hclBuffer();
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals, m_tangents, m_biTangents;
    hkMatrix4f m_worldFromMesh, m_meshFromWorld;
    hkUint32 m_currentShadowIndex;
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int count)
      : hkArray<T>(count ? hkAllocateStack<T>(count) : 0, count, count),
        m_localMemory(this->m_data), m_initialCapacity(count) {}
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
class hclWorld;
struct hclDualQuaternion {
    hkQuaternionf real, dual;

    __forceinline void set(const hkMatrix4f& transform, const hkVector4f& reference) {
        hkRotationf rotation;
        rotation.setCols(transform.getColumn<0>(), transform.getColumn<1>(), transform.getColumn<2>());
        dual.m_vec = transform.getColumn<3>();
        real.set(rotation);
        const hkQuaternionf orientation = real;
        const hkVector4f& q = orientation.m_vec;
        hkVector4f negative;
        negative.setNeg<4>(q);
        real.m_vec.setSelect(q.dot<4>(reference).lessZero(), negative, q);
        dual.m_vec.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        dual.m_vec.zeroComponent<3>();
        dual.setMul(dual, real);
    }
};
struct hclSkinningParameters {
    const hkMatrix4f* m_compositeMatrices;
    const hclDualQuaternion* m_dualQuaternions;
    const void* m_boneInfluences;
    const hkUint16* m_boneInfluenceStartPerVertex;
    hclBuffer m_bufferIn, m_bufferOut;
    int m_numBones;
};

class hclSkinOperator : public hclOperator {
public:
    struct BoneInfluence { hkUint8 m_boneIndex, m_weight; };
    hkArray<BoneInfluence> m_boneInfluences;
    hkArray<unsigned short> m_boneInfluenceStartPerVertex;
    hkArray<hkMatrix4f> m_boneFromSkinMeshTransforms;
    hkArray<unsigned short> m_usedBoneGroupIds;
    hkBool m_skinPositions, m_skinNormals, m_skinTangents, m_skinBiTangents;
    unsigned m_inputBufferIndex, m_outputBufferIndex, m_transformSetIndex;
    unsigned short m_startVertex, m_endVertex;
    hkBool m_partialSkinning, m_dualQuaternionSkinning;
    unsigned char m_boneGroupSize;

    __forceinline void buildDualQuaternions(const hkArray<hkMatrix4f>& matrices,
            hkArray<hclDualQuaternion>& quaternions, const hclTransformSet& transformSetIn) const {
        hkMonitorStream::getInstance().timer("TtBuild dual quaternions");
        unsigned num = numBones(transformSetIn);
        const hkMatrix4f* matrix = matrices.begin();
        hclDualQuaternion* output = quaternions.begin();
        hkVector4f first = hkVector4f::getConstant<HK_QUADREAL_1>();
        _mm_prefetch((const char*)(matrix + 1), _MM_HINT_NTA);
        _mm_prefetch((const char*)(output + 1), _MM_HINT_NTA);
        output->set(*matrix, first);
        hkVector4f reference = output->real.m_vec;
        ++matrix;
        ++output;
        for (unsigned i = 1; i < num; ++i, ++matrix, ++output) {
            _mm_prefetch((const char*)(matrix + 1), _MM_HINT_NTA);
            _mm_prefetch((const char*)(output + 1), _MM_HINT_NTA);
            output->set(*matrix, reference);
        }
        hkMonitorStream::getInstance().timer(str_Et);
    }
    int numBones(const hclTransformSet& transforms) const {
        int groups = m_usedBoneGroupIds.getSize();
        return groups > 0 ? groups * m_boneGroupSize : transforms.m_transforms.getSize();
    }
    template<class Skinning>
    void executeCpu(hclSkinningParameters&, const hclBuffer&, const hclTransformSet&, const hclBuffer&, const hclWorld*) const;
    void executeCpu_dual(const hclBuffer&, const hclTransformSet&, const hclBuffer&, const hclWorld*) const;
    __forceinline void buildCompositeMatrices(hkArray<hkMatrix4f>&, const hclTransformSet&, const hclBuffer&) const;
};

inline void hclSkinOperator::buildCompositeMatrices(hkArray<hkMatrix4f>& compositeMatrices,
        const hclTransformSet& transformSetIn, const hclBuffer& bufferOut) const {
    hkMonitorStream::getInstance().timer("TtBuild composite matrices");
    const int groups = m_usedBoneGroupIds.getSize();
    if (groups > 0) {
        compositeMatrices.setSizeUnchecked(groups * m_boneGroupSize);
        unsigned count = transformSetIn.m_transforms.getSize();
        const hkMatrix4f* bind = m_boneFromSkinMeshTransforms.begin();
        hkMatrix4f* output = compositeMatrices.begin();
        for (unsigned group = 0; group < (unsigned)groups; ++group) {
            const hkMatrix4f* bone = transformSetIn.m_transforms.begin() + m_usedBoneGroupIds[group] * m_boneGroupSize;
            for (unsigned i = 0; i < m_boneGroupSize; ++i, ++bind, ++bone, ++output) {
                _mm_prefetch((const char*)(bind+1), _MM_HINT_NTA);
                _mm_prefetch((const char*)(bone+1), _MM_HINT_NTA);
                _mm_prefetch((const char*)(output+1), _MM_HINT_NTA);
                if (m_usedBoneGroupIds[group] * m_boneGroupSize + i < count) {
                    hkMatrix4f world;
                    world.setMulAffine(*bone, *bind);
                    output->setMulAffine(bufferOut.m_meshFromWorld, world);
                }
            }
        }
    } else {
        unsigned count = transformSetIn.m_transforms.getSize();
        compositeMatrices.setSizeUnchecked(count);
        const hkMatrix4f* bind = m_boneFromSkinMeshTransforms.begin();
        const hkMatrix4f* bone = transformSetIn.m_transforms.begin();
        hkMatrix4f* output = compositeMatrices.begin();
        for (unsigned i = 0; i < count; ++i, ++bind, ++bone, ++output) {
            _mm_prefetch((const char*)(bind+1), _MM_HINT_NTA);
            _mm_prefetch((const char*)(bone+1), _MM_HINT_NTA);
            _mm_prefetch((const char*)(output+1), _MM_HINT_NTA);
            hkMatrix4f world;
            world.setMulAffine(*bone, *bind);
            output->setMulAffine(bufferOut.m_meshFromWorld, world);
        }
    }
    hkMonitorStream::getInstance().timer(str_Et);
}

// src: PC_PDB_2019 0x141e374c0
void hclSkinOperator::executeCpu_dual(const hclBuffer& bufferIn, const hclTransformSet& transformSetIn,
                                       const hclBuffer& bufferOut, const hclWorld* world) const {
    int count = numBones(transformSetIn);
    hkLocalArray<hkMatrix4f> matrices(count);
    buildCompositeMatrices(matrices, transformSetIn, bufferOut);
    hclSkinningParameters parameters;
    parameters.m_numBones = count;
    parameters.m_compositeMatrices = matrices.begin();
    hkLocalArray<hclDualQuaternion> quaternions(count);

    buildDualQuaternions(matrices, quaternions, transformSetIn);
    parameters.m_dualQuaternions = quaternions.begin();
    executeCpu<DualQuaternionSkinning>(parameters, bufferIn, transformSetIn, bufferOut, world);
}
}   // namespace ns_hclSkinOperator_executeCpu_dual
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e5eed0  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hclDualQuaternion_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return allocator.blockAlloc(numBytes);
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// class key unknown (no RTTI)
struct hclDualQuaternion {
    uint8_t data[0x20];  // src: reasoned (the size the code uses)
};

// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hclDualQuaternion>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hclDualQuaternion_dtor
