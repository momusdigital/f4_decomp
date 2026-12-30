// Functions of Havok/animation/animation/motionanalysis/hkaFootstepAnalysisInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include "havok_base.h"
#include "types/hkClass.h"

// @f4 0x141f9fcf0  Havok/animation/animation/motionanalysis/hkaFootstepAnalysisInfo.cpp:32
namespace ns_hkaFootstepAnalysisInfo_ctor_int {
struct hkContainerHeapAllocator
{
    struct Allocator;
    static __forceinline hkMemoryAllocator& get(const void*);
};
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return *reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
}




namespace hkTrait
{
    template<bool Value> struct TraitBool {};
}

template<class T> struct hkIsPodType
{
    typedef hkTrait::TraitBool<false> type;
};
template<> struct hkIsPodType<short>
{
    typedef hkTrait::TraitBool<true> type;
};
template<> struct hkIsPodType<char>
{
    typedef hkTrait::TraitBool<true> type;
};
template<> struct hkIsPodType<float>
{
    typedef hkTrait::TraitBool<true> type;
};
template<> struct hkIsPodType<hkMatrix4f>
{
    typedef hkTrait::TraitBool<true> type;
};









namespace hkString
{
    int strLen(const char*);
    void strCpy(char*, const char*);
}

class hkaFootstepAnalysisInfo : public hkReferencedObject
{
public:
    hkArray<char> m_name;
    hkArray<char> m_nameStrike;
    hkArray<char> m_nameLift;
    hkArray<char> m_nameLock;
    hkArray<char> m_nameUnlock;
    hkArray<float> m_minPos;
    hkArray<float> m_maxPos;
    hkArray<float> m_minVel;
    hkArray<float> m_maxVel;
    hkArray<float> m_allBonesDown;
    hkArray<float> m_anyBonesDown;
    float m_posTol;
    float m_velTol;
    float m_duration;
    hkaFootstepAnalysisInfo(int n, float duration, float posTol, float velTol,
        const char* name, const char* nameStrike, const char* nameLift,
        const char* nameLock, const char* nameUnlock);
    virtual ~hkaFootstepAnalysisInfo();
};
static_assert(sizeof(hkaFootstepAnalysisInfo) == 208, "hkaFootstepAnalysisInfo size");

// src: PC_PDB_2019 0x141f9fcf0
hkaFootstepAnalysisInfo::hkaFootstepAnalysisInfo(int n, float duration, float posTol, float velTol,
    const char* name, const char* nameStrike, const char* nameLift,
    const char* nameLock, const char* nameUnlock)
    : m_minPos(n, 3.40282e38f), m_maxPos(n, -3.40282e38f),
      m_minVel(n, 3.40282e38f), m_maxVel(n, -3.40282e38f),
      m_allBonesDown(n, 0.0f), m_anyBonesDown(n, 1.0f),
      m_posTol(posTol), m_velTol(velTol), m_duration(duration)
{
    m_name.setSize(hkString::strLen(name) + 1);
    hkString::strCpy(m_name.begin(), name);
    m_nameStrike.setSize(hkString::strLen(nameStrike) + 1);
    hkString::strCpy(m_nameStrike.begin(), nameStrike);
    m_nameLift.setSize(hkString::strLen(nameLift) + 1);
    hkString::strCpy(m_nameLift.begin(), nameLift);
    m_nameLock.setSize(hkString::strLen(nameLock) + 1);
    hkString::strCpy(m_nameLock.begin(), nameLock);
    m_nameUnlock.setSize(hkString::strLen(nameUnlock) + 1);
    hkString::strCpy(m_nameUnlock.begin(), nameUnlock);
}
}   // namespace ns_hkaFootstepAnalysisInfo_ctor_int

// @f4 0x141fa0240  Havok/animation/animation/motionanalysis/hkaFootstepAnalysisInfo.cpp:66
namespace ns_hkaFootstepAnalysisInfo_dtor {

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};



class hkaFootstepAnalysisInfo : public hkReferencedObject {
public:
    virtual ~hkaFootstepAnalysisInfo();

    hkPodArray<char> m_name;
    hkPodArray<char> m_nameStrike;
    hkPodArray<char> m_nameLift;
    hkPodArray<char> m_nameLock;
    hkPodArray<char> m_nameUnlock;
    hkPodArray<float> m_minPos;
    hkPodArray<float> m_maxPos;
    hkPodArray<float> m_minVel;
    hkPodArray<float> m_maxVel;
    hkPodArray<float> m_allBonesDown;
    hkPodArray<float> m_anyBonesDown;
};

// src: PC_PDB_2019 0x141fa0240
hkaFootstepAnalysisInfo::~hkaFootstepAnalysisInfo() {
}
}   // namespace ns_hkaFootstepAnalysisInfo_dtor

// @f4 0x141fa0850  Havok/animation/animation/motionanalysis/hkaFootstepAnalysisInfo.cpp:149
namespace ns_hkaFootstepAnalysisInfoContainer_newPreviewInfo {
class hkaFootstepAnalysisInfo : public hkReferencedObject
{
public:
    hkaFootstepAnalysisInfo(int numFrames, float duration, float posTol, float velTol, char const* name,
                            char const* nameStrike, char const* nameLift, char const* nameLock,
                            char const* nameUnlock);

    hkArray<char, hkContainerHeapAllocator> m_name;
    hkArray<char, hkContainerHeapAllocator> m_nameStrike;
    hkArray<char, hkContainerHeapAllocator> m_nameLift;
    hkArray<char, hkContainerHeapAllocator> m_nameLock;
    hkArray<char, hkContainerHeapAllocator> m_nameUnlock;
    hkArray<float, hkContainerHeapAllocator> m_minPos;
    hkArray<float, hkContainerHeapAllocator> m_maxPos;
    hkArray<float, hkContainerHeapAllocator> m_minVel;
    hkArray<float, hkContainerHeapAllocator> m_maxVel;
    hkArray<float, hkContainerHeapAllocator> m_allBonesDown;
    hkArray<float, hkContainerHeapAllocator> m_anyBonesDown;
    float m_posTol;
    float m_velTol;
    float m_duration;
};

class hkaFootstepAnalysisInfoContainer : public hkReferencedObject
{
public:
    hkaFootstepAnalysisInfo* newPreviewInfo(int numFrames, float duration, float posTol, float velTol,
                                            char const* name, char const* nameStrike, char const* nameLift,
                                            char const* nameLock, char const* nameUnlock);

    hkArray<hkRefPtr<hkaFootstepAnalysisInfo>, hkContainerHeapAllocator> m_previewInfo;
};

// src: PC_PDB_2019 0x141fa0850
hkaFootstepAnalysisInfo* hkaFootstepAnalysisInfoContainer::newPreviewInfo(
    int numFrames, float duration, float posTol, float velTol, char const* name, char const* nameStrike,
    char const* nameLift, char const* nameLock, char const* nameUnlock)
{
    hkRefPtr<hkaFootstepAnalysisInfo> info = new hkaFootstepAnalysisInfo(
        numFrames, duration, posTol, velTol, name, nameStrike, nameLift, nameLock, nameUnlock);
    m_previewInfo.pushBack(info);
    info->removeReference();
    return m_previewInfo[m_previewInfo.getSize() - 1];
}
}   // namespace ns_hkaFootstepAnalysisInfoContainer_newPreviewInfo
