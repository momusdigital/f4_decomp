// Functions of Havok/animation/animation/rig/hkaSkeletonUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <xmmintrin.h>
#include "types/hkaSkeletonUtils.h"

// @f4 0x141886730  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:194
namespace ns_hkaSkeletonUtils_getBoneChain {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

struct hkaBone { hkStringPtr m_name; hkBool m_lockTranslation; };
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
};
class hkaSkeletonUtils {
public:
  static hkBool getBoneChain(const hkaSkeleton&, short, short, hkArray<short>&);
};
// src: PC_PDB_2019 0x141886730
hkBool hkaSkeletonUtils::getBoneChain(const hkaSkeleton& skeleton, short startBone, short endBone, hkArray<short>& bonesOut) {
  if (startBone > endBone) {
    bonesOut.clear();
    return false;
  }
  hkLocalArray<short> chain(skeleton.m_bones.getSize());
  short current = endBone;
  while (current > -1 && current != startBone) {
    chain.pushBack(current);
    current = skeleton.m_parentIndices[current];
  }
  hkBool found = current > -1;
  if (found) {
    chain.pushBack(startBone);
    const int count = chain.getSize();
    bonesOut.setSize(count);
    for (int i = 0; i < count; ++i)
      bonesOut[i] = chain[count - 1 - i];
  }
  return found;
}
}   // namespace ns_hkaSkeletonUtils_getBoneChain

// @f4 0x1418869b0  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:236
namespace ns_hkaSkeletonUtils_getBoneChainWithinPartition {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    m_localMemory = this->m_data;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

class hkaSkeleton {
public:
  struct Partition {
    const char *m_name;
    short m_startBoneIndex, m_numBones;
    hkBool32 isBonePresentWithinPartition(short bone) const {
      return hkMath::intInRange(bone, m_startBoneIndex,
                                m_startBoneIndex + m_numBones);
    }
  };
  char namedObject[24];
  hkArray<short> m_parentIndices;
  hkArray<void *> m_bones;
  char poseAndSlots[64];
  hkArray<Partition> m_partitions;
};
class hkaSkeletonUtils {
public:
  static hkBool getBoneChainWithinPartition(const hkaSkeleton &, short, short,
                                            hkArray<short> &);
};
// src: PC_PDB_2019 0x1418869b0
hkBool
hkaSkeletonUtils::getBoneChainWithinPartition(const hkaSkeleton &skeleton,
                                              short startBone, short endBone,
                                              hkArray<short> &bonesOut) {
  if (startBone > endBone) {
    bonesOut.clear();
    return false;
  }
  hkLocalArray<short> chain(skeleton.m_bones.getSize());
  const hkArray<hkaSkeleton::Partition> &partitions = skeleton.m_partitions;
  int partition = -1;
  for (int i = 0, n = partitions.getSize(); i < n; ++i)
    if (partitions[i].isBonePresentWithinPartition(endBone))
      partition = i;
  short bone = endBone;
  while (bone > -1 && bone != startBone) {
    if (partition != -1 &&
        !partitions[partition].isBonePresentWithinPartition(bone)) {
      bone = -1;
      break;
    }
    chain.pushBack(bone);
    bone = skeleton.m_parentIndices[bone];
  }
  hkBool found = bone > -1;
  if (found) {
    chain.pushBack(startBone);
    int n = chain.getSize();
    bonesOut.setSize(n);
    for (int i = 0; i < n; ++i)
      bonesOut[i] = chain[n - 1 - i];
  }
  return found;
}
}   // namespace ns_hkaSkeletonUtils_getBoneChainWithinPartition

// @f4 0x141886ce0  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:330
namespace ns_hkaSkeletonUtils_getDescendants {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    m_localMemory = this->m_data;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

class hkaSkeleton {
public:
  struct Partition {
    const char *m_name;
    short m_startBoneIndex, m_numBones;
    hkBool32 isBonePresentWithinPartition(short bone) const {
      return hkMath::intInRange(bone, m_startBoneIndex,
                                m_startBoneIndex + m_numBones);
    }
  };
  char namedObject[24];
  hkArray<short> m_parentIndices;
  hkArray<void *> m_bones;
  char poseAndSlots[64];
  hkArray<Partition> m_partitions;
};
class hkaSkeletonUtils {
public:
  static void getDescendants(const hkaSkeleton&, short, hkArray<short>&, bool);
};
// src: PC_PDB_2019 0x141886ce0
void hkaSkeletonUtils::getDescendants(const hkaSkeleton& skeleton, short startBone,
                                      hkArray<short>& bonesOut, bool includeStart) {
  hkLocalArray<hkUint8> included(skeleton.m_bones.getSize());
  included.setSize(skeleton.m_bones.getSize(), 0);
  if (includeStart) bonesOut.pushBack(startBone);
  included[startBone] = 1;
  for (short i = startBone + 1; i < skeleton.m_bones.getSize(); ++i) {
    short parent = skeleton.m_parentIndices[i];
    if (parent != -1 && included[parent]) {
      included[i] = 1;
      bonesOut.pushBack(i);
    }
  }
}
}   // namespace ns_hkaSkeletonUtils_getDescendants

// @f4 0x141887060  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:389
namespace ns_hkaSkeletonUtils_getLeaves {
class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;

    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};

template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit __forceinline hkLocalArray(int capacity) : m_localCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | this->DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->begin()) {
            this->clear();
        }
        hkDeallocateStack(m_localMemory, m_localCapacity);
    }

private:
    T* m_localMemory;
    int m_localCapacity;
};

class hkaSkeletonUtils
{
public:
    static void getLeaves(const hkaSkeleton& skeleton, hkArray<short>& leavesOut);
};

// src: PC_PDB_2019 0x141887060
void hkaSkeletonUtils::getLeaves(const hkaSkeleton& skeleton, hkArray<short>& leavesOut)
{
    hkLocalArray<hkBool> isParent(skeleton.m_bones.getSize());
    isParent.setSize(skeleton.m_bones.getSize(), false);

    for (int bone = 0; bone < skeleton.m_parentIndices.getSize(); ++bone) {
        const short parent = skeleton.m_parentIndices[bone];
        if (parent != -1) {
            isParent[parent] = true;
        }
    }
    for (short bone = 0; bone < skeleton.m_bones.getSize(); ++bone) {
        if (!isParent[bone]) {
            leavesOut.pushBack(bone);
        }
    }
}
}   // namespace ns_hkaSkeletonUtils_getLeaves

// @f4 0x141887460  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:577
namespace ns_hkaSkeletonUtils_bindByName {
struct hkaBone { hkStringPtr m_name; hkBool m_lockTranslation; };
struct hkaAnnotationTrack {
    hkStringPtr m_trackName;
    struct Annotation;
    hkArray<Annotation> m_annotations;
};
class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};
class hkaAnimation : public hkReferencedObject {
public:
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks, m_numberOfFloatTracks;
    hkRefPtr<hkReferencedObject> m_extractedMotion;
    hkArray<hkaAnnotationTrack> m_annotationTracks;
};
class hkaAnimationBinding : public hkReferencedObject {
public:
    hkStringPtr m_originalSkeletonName;
    hkRefPtr<hkaAnimation> m_animation;
    hkArray<short> m_transformTrackToBoneIndices;
};
class hkaSkeletonUtils {
public:
    static hkResult bindByName(const hkaSkeleton&, const hkaAnimation&, int (*)(const char*, const char*), hkaAnimationBinding&);
};
extern int hkError_messageWarning(int, const char*, const char*, int);

// src: PC_PDB_2019 0x141887460
hkResult hkaSkeletonUtils::bindByName(const hkaSkeleton& skeleton, const hkaAnimation& anim,
    int (*compare)(const char*, const char*), hkaAnimationBinding& bindingOut) {
    if (!bindingOut.m_transformTrackToBoneIndices.getSize() ||
        bindingOut.m_transformTrackToBoneIndices.getSize() != anim.m_numberOfTransformTracks) {
        char assertBuf[512];
        { hkErrStream ostr(assertBuf, sizeof(assertBuf));
          ostr << "Binding is not initiialized";
          hkError_messageWarning(0x654e3435, assertBuf, "Rig\\hkaSkeletonUtils.cpp", 581); }
        return HK_FAILURE;
    }
    if (anim.m_annotationTracks.getSize() != anim.m_numberOfTransformTracks) {
        char assertBuf[512];
        { hkErrStream ostr(assertBuf, sizeof(assertBuf));
          ostr << "No track names present in animation";
          hkError_messageWarning(0x654e3437, assertBuf, "Rig\\hkaSkeletonUtils.cpp", 588); }
        return HK_FAILURE;
    }
    for (int i = 0; i < skeleton.m_bones.getSize(); ++i) {
        if (!skeleton.m_bones[i].m_name.cString()) {
            char assertBuf[512];
            { hkErrStream ostr(assertBuf, sizeof(assertBuf));
              ostr << "No bone name for bone " << i;
              hkError_messageWarning(0x654e3437, assertBuf, "Rig\\hkaSkeletonUtils.cpp", 598); }
            return HK_FAILURE;
        }
    }
    for (int t = 0; t < anim.m_numberOfTransformTracks; ++t) {
        const char* trackName = anim.m_annotationTracks[t].m_trackName.cString();
        bool found = false;
        for (short b = 0; b < skeleton.m_bones.getSize(); ++b) {
            if (compare(skeleton.m_bones[b].m_name.cString(), trackName) == 0) {
                bindingOut.m_transformTrackToBoneIndices[t] = b;
                found = true;
            }
        }
        if (!found) {
            char assertBuf[512];
            { hkErrStream ostr(assertBuf, sizeof(assertBuf));
              ostr << "No match for track " << trackName;
              hkError_messageWarning(0x654e3438, assertBuf, "Rig\\hkaSkeletonUtils.cpp", 620); }
            return HK_FAILURE;
        }
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkaSkeletonUtils_bindByName

// @f4 0x1418877b0  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:629
#pragma push_macro("g_vectorfConstants")
#define g_vectorfConstants g_vectorfConstants_2

extern const hkQuadFloat32 g_vectorfConstants_2[HK_QUADREAL_END];


// src: PC_PDB_2019 0x1418877b0
void __cdecl hkaSkeletonUtils::calcAabb(unsigned int numBones, const hkQsTransformf* poseLocal, const hkInt16* parentIndices, const hkQsTransformf& worldFromModel, hkAabb& aabbOut)
{
    aabbOut.setEmpty();

    hkArray<hkQsTransformf> poseWorld;
    poseWorld.setSize(numBones);

    hkaSkeletonUtils::transformLocalPoseToWorldPose(numBones, parentIndices, worldFromModel, poseLocal, poseWorld.begin());

    for (unsigned int i = 0; i < numBones; ++i)
    {
        aabbOut.includePoint(poseWorld[i].m_translation);
    }
}
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141887fa0  Havok/common/base/container/bitfield/hkBitField.inl:31
// hkBitField.h (Havok 2014.1)
struct hkBitFieldValue
{
	enum Initialized
	{
		ZERO = 0,
		ONE = 1
	};
};

template <class Storage>
struct hkBitFieldStorage
{
	__forceinline hkBitFieldStorage(int startBit, int numBits)
		: m_words((numBits + 31) >> 5)
		, m_numBits(numBits)
	{
		m_words.setSize((numBits + 31) >> 5);
	}

	Storage m_words;
	int m_numBits;
};

template <unsigned N>
struct hkBitFieldInplaceStorage : hkBitFieldStorage< hkInplaceArray<hkUint32, N> >
{
	__forceinline hkBitFieldInplaceStorage(int startBit, int numBits)
		: hkBitFieldStorage< hkInplaceArray<hkUint32, N> >(startBit, numBits)
	{}
};

template <class Storage>
class hkBitFieldBase
{
public:
	hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue);

	__forceinline void assignAll(int bitVal)
	{
		hkString::memSet4(m_storage.m_words.begin(), -bitVal, m_storage.m_words.getSize());
	}

	Storage m_storage;
};

// hkBitField.inl (Havok 2014.1)
// src: PC_PDB_2019 0x141887fa0
template <>
hkBitFieldBase< hkBitFieldInplaceStorage<8> >::hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue)
	: m_storage(0, numBits)
{
	assignAll(initialValue);
}

// @f4 0x1418884c0  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkBool_dtor {



// hkMemoryRouter::s_memoryRouter (the TLS slot of the thread's router)
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static __forceinline hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

template<typename T>
__forceinline T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc(n * int(sizeof(T))));
}

template<typename T>
__forceinline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * int(sizeof(T)) + 127) & ~127);
}

class hkBool
{
public:
    char m_bool;
};



template<typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    // Gives the lifo stack memory back (the elements too if they are still in it), then the heap buffer if it grew.
    // src: PC_PDB_2019 0x1418884c0
    ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

template hkLocalArray<hkBool>::~hkLocalArray();
}   // namespace ns_hkLocalArray_hkBool_dtor
