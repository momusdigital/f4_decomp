// Functions of Havok/behavior/behavior/modifier/ragdoll/hkbKeyframeBonesModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "havok_base.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hknpCollisionTypes.h"

// @f4 0x141ee8b50  Havok/behavior/behavior/modifier/ragdoll/hkbKeyframeBonesModifier.cpp:19
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbKeyframeBonesModifier_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;



class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
class hkbNode : public hkbBindable {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};

// Holds chosen bones at keyframed positions.  src: PC_PDB_2019 (class name, field names and types)
class hkbKeyframeBonesModifier : public hkbModifier {
public:
    // The target of one bone.  src: modding community (Buffout 4 PDB)
    struct KeyframeInfo {
        hkVector4f m_keyframedPosition;
        hkQuaternionf m_keyframedRotation;
        short m_boneIndex;
        bool m_isValid;
    };

    // src: PC_PDB_2019 0x141ee8b50
    hkbKeyframeBonesModifier(const hkbKeyframeBonesModifier& mod);

    hkArray<KeyframeInfo, hkContainerHeapAllocator> m_keyframeInfo; // +58
    hkRefPtr<hkbBoneIndexArray> m_keyframedBonesList;    // +68
};

// Copies the modifier; a bone list with bindings gets its own copy.  src: PC_PDB_2019 0x141ee8b50
hkbKeyframeBonesModifier::hkbKeyframeBonesModifier(const hkbKeyframeBonesModifier& mod) : hkbModifier(mod)
{
    m_userData |= 1;
    m_keyframeInfo = mod.m_keyframeInfo;
    if (mod.m_keyframedBonesList) {
        if (!mod.m_keyframedBonesList->m_variableBindingSet)
            m_keyframedBonesList = mod.m_keyframedBonesList;
        else
            m_keyframedBonesList.setAndDontIncrementRefCount(new hkbBoneIndexArray(*mod.m_keyframedBonesList));
    }
}
}   // namespace ns_hkbKeyframeBonesModifier_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ee8dc0  Havok/behavior/behavior/modifier/ragdoll/hkbKeyframeBonesModifier.cpp:56
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbKeyframeBonesModifier_dtor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;






// A node of a behavior graph.  src: modding community (Buffout 4 PDB); fields not needed here
class hkbNode : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hkbNode();
    unsigned char pad10[0x38];
};
// The base of nodes that change a pose.  src: modding community (Buffout 4 PDB); fields not needed here
class hkbModifier : public hkbNode {
public:
    unsigned char pad48[0x10];
};
class hkbBoneIndexArray : public hkReferencedObject {
};
// Keyframes chosen bones of a ragdoll.  src: PC_PDB_2019 0x141ee8dc0 (class, field names and types)
class hkbKeyframeBonesModifier : public hkbModifier {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hkbKeyframeBonesModifier();

    // The target of one bone.  src: PC_PDB_2019 (class name); fields not needed here
    struct __declspec(align(16)) KeyframeInfo {
        unsigned char pad00[0x30];
    };

    hkArray<KeyframeInfo> m_keyframeInfo;                    // +58
    hkRefPtr<hkbBoneIndexArray> m_keyframedBonesList;        // +68
};

// The members release the bone list and free the keyframes.  src: PC_PDB_2019 0x141ee8dc0
hkbKeyframeBonesModifier::~hkbKeyframeBonesModifier()
{
}
}   // namespace ns_hkbKeyframeBonesModifier_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ee8ee0  Havok/behavior/behavior/modifier/ragdoll/hkbKeyframeBonesModifier.cpp:81
#pragma push_macro("s_alloc")
#pragma push_macro("s_memoryRouter")
namespace ns_hkbKeyframeBonesModifier_isValid {
#define s_memoryRouter hkMemoryRouter_s_memoryRouter
#define s_alloc hkContainerHeapAllocator_s_alloc
#undef s_alloc
#undef s_memoryRouter
class hkbCharacter;
enum hkbNodeType : int;
// src: PC_PDB_2019 hkLocalArray
template <class T> class hkLocalArray : public hkArray<T>
{
  public:
    T *m_localMemory;
    int m_initialCapacity;
    __forceinline hkLocalArray(int capacity)
    {
        m_initialCapacity = capacity;
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }
};
// src: PC_PDB_2019 hkLocalPointerMap<int,int,hkContainerHeapAllocator>
template <class K, class V, class Allocator = hkContainerHeapAllocator>
class hkLocalPointerMap : public hkPointerMap<K, V, Allocator>
{
  public:
    hkPadSpu<char *> m_data;
    int m_numData;
    __forceinline hkLocalPointerMap(int numKeys)
        : hkPointerMap<K, V, Allocator>(hkPointerMap<K, V, Allocator>::UNINITIALIZED)
    {
        m_numData = this->getSizeInBytesFor(numKeys);
        m_data = hkAllocateStack<char>(m_numData);
        this->init(m_data, m_numData);
    }
    __forceinline ~hkLocalPointerMap()
    {
        this->m_map.clearAndDeallocate(Allocator().get(this));
        hkDeallocateStack(m_data.val(), m_numData);
    }
};
// src: PC_PDB_2019 hkbBindable
class hkbBindable : public hkReferencedObject
{
  public:
    virtual ~hkbBindable();
    hkRefPtr<class hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable *> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};
// src: PC_PDB_2019 hkbNode
class hkbNode : public hkbBindable
{
  public:
    enum CloneState : int;
    virtual ~hkbNode();
    hkUint64 m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkEnum<CloneState, hkInt8> m_cloneState;
    hkEnum<hkbNodeType, hkUint8> m_type;
    class hkbNodeInfo *m_nodeInfo;
};
// src: PC_PDB_2019 hkbModifier
class hkbModifier : public hkbNode
{
  public:
    virtual ~hkbModifier();
    hkBool m_enable;
    hkBool m_padModifier[3];
};
// src: PC_PDB_2019 hkbBoneIndexArray
class hkbBoneIndexArray : public hkbBindable
{
  public:
    virtual ~hkbBoneIndexArray();
    hkArray<short> m_boneIndices;
};
// src: PC_PDB_2019 hkbKeyframeBonesModifier
class hkbKeyframeBonesModifier : public hkbModifier
{
  public:
    struct KeyframeInfo
    {
        hkVector4f m_keyframedPosition;
        hkQuaternionf m_keyframedRotation;
        short m_boneIndex;
        hkBool m_isValid;
    };
    virtual ~hkbKeyframeBonesModifier();
    hkArray<KeyframeInfo> m_keyframeInfo;
    hkRefPtr<hkbBoneIndexArray> m_keyframedBonesList;
    virtual bool isValid(const hkbCharacter *character, hkStringPtr &errorString) const;
};
static_assert(sizeof(hkbBindable) == 48, "bindable layout");
static_assert(sizeof(hkbNode) == 80, "node layout");
static_assert(sizeof(hkbModifier) == 88, "modifier layout");
static_assert(sizeof(hkbBoneIndexArray) == 64, "bone list layout");
static_assert(sizeof(hkbKeyframeBonesModifier::KeyframeInfo) == 48, "keyframe entry layout");
static_assert(sizeof(hkbKeyframeBonesModifier) == 112, "keyframe modifier layout");
static_assert(sizeof(hkLocalPointerMap<int, int>) == 32, "local pointer map layout");
// src: PC_PDB_2019 0x141ee8ee0
bool hkbKeyframeBonesModifier::isValid(const hkbCharacter *character, hkStringPtr &errorString) const
{
    int numBones = 0;
    if (!m_variableBindingSet)
        numBones = m_keyframeInfo.getSize();
    if (m_keyframedBonesList && !m_keyframedBonesList->m_variableBindingSet)
        numBones += m_keyframedBonesList->m_boneIndices.getSize();
    if (numBones > 0)
    {
        hkLocalArray<short> boneIndices(numBones);
        if (!m_variableBindingSet)
        {
            for (int i = 0; i < m_keyframeInfo.getSize(); ++i)
                boneIndices.pushBack(m_keyframeInfo[i].m_boneIndex);
        }
        if (m_keyframedBonesList && !m_keyframedBonesList->m_variableBindingSet)
        {
            for (int i = 0; i < m_keyframedBonesList->m_boneIndices.getSize(); ++i)
                boneIndices.pushBack(m_keyframedBonesList->m_boneIndices[i]);
        }
        hkLocalPointerMap<int, int> boneIndexMap(numBones);
        for (int i = 0; i < boneIndices.getSize(); ++i)
        {
            if (boneIndices[i] == -1)
            {
                errorString = "Unspecified bone index.";
                return false;
            }
            if (boneIndexMap.getWithDefault(boneIndices[i], -1) != -1)
            {
                errorString = "Duplicate bone index.";
                return false;
            }
            boneIndexMap.insert(boneIndices[i], 1);
        }
    }
    return true;
}
}   // namespace ns_hkbKeyframeBonesModifier_isValid
#pragma pop_macro("s_alloc")
#pragma pop_macro("s_memoryRouter")
