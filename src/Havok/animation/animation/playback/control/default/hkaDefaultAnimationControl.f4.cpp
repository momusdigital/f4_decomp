// Functions of Havok/animation/animation/playback/control/default/hkaDefaultAnimationControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkaDefaultAnimationControlMapperData.h"
#include "types/hkbCustomIdSelector.h"
#include "types/hkbCondition.h"
#include "types/hkbClipTriggerArray.h"
#include "types/hkaAnimation.h"

// @f4 0x1418df710  Havok/animation/animation/playback/control/default/hkaDefaultAnimationControl.cpp:18
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkaDefaultAnimationControl_ctor_hkaAnimationBinding {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline






// Binds an animation to a skeleton.  src: PC_PDB_2019 (class name)
class hkaAnimationBinding : public hkReferencedObject {
};
class hkaSkeletonMapper;
class hkaDefaultAnimationControlListener;

// The base of animation controls: plays one binding.  src: PC_PDB_2019 (class name, constructor)
class hkaAnimationControl : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    hkaAnimationControl(const hkaAnimationBinding* binding);

    // Slot order: src: PC_PDB_2019 (vtable of hkaDefaultAnimationControl)
    virtual void update(float stepDelta) = 0;
    virtual void getFutureTime(float timestep, float& localTimeOut, int& loopsOut) const = 0;
    virtual void sampleTracks(hkQsTransformf* transformTracksOut, float* floatTracksOut) const = 0;
    virtual void samplePartialTracks(unsigned int maxTransformTracks, hkQsTransformf* transformTracksOut,
                                     unsigned int maxFloatTracks, float* floatTracksOut) const = 0;
    virtual void getExtractedMotionDeltaReferenceFrame(float deltaTime, hkQsTransformf& deltaMotionOut) const = 0;
    virtual int getNumberOfTransformTracks() const;
    virtual int getNumberOfFloatTracks() const;
    virtual int getNumTransformTrackToBoneIndices() const;
    virtual const short* getTransformTrackToBoneIndices() const;
    // src: reasoned (unnamed slot between the named ones)
    virtual int getNumFloatTrackToFloatSlotIndices() const;
    virtual const short* getFloatTrackToFloatSlotIndices() const;
    // src: reasoned (unnamed slot between the named ones)
    virtual int getNumPartitionIndices() const;
    virtual const short* getPartitionIndices() const;
    virtual const hkaSkeletonMapper* getSkeletonMapper() const;

    float m_localTime;                                  // +10
    float m_weight;                                     // +14
    // The track weights.  src: reasoned
    uint8_t pad18[0x20];
    hkRefPtr<const hkaAnimationBinding> m_binding;      // +38
    // The listeners and motion track weight.  src: reasoned
    uint8_t pad40[0x18];
};

// An animation control with ease curves, cropping and an optional skeleton mapper.
// src: PC_PDB_2019 (class name, field names and types of 0x1418df860)
class hkaDefaultAnimationControl : public hkaAnimationControl {
public:
    enum EaseStatus { EASING_IN, EASED_IN, EASING_OUT, EASED_OUT };

    hkaDefaultAnimationControl(const hkaAnimationBinding* binding, hkBool startEasedIn, int maxCycles);

    virtual void update(float stepDelta);
    virtual void getFutureTime(float timestep, float& localTimeOut, int& loopsOut) const;
    virtual void sampleTracks(hkQsTransformf* transformTracksOut, float* floatTracksOut) const;
    virtual void samplePartialTracks(unsigned int maxTransformTracks, hkQsTransformf* transformTracksOut,
                                     unsigned int maxFloatTracks, float* floatTracksOut) const;
    virtual void getExtractedMotionDeltaReferenceFrame(float deltaTime, hkQsTransformf& deltaMotionOut) const;

    // src: PC_PDB_2019 (bound name)
    void setSkeletonMapper(const hkaSkeletonMapper* mapper);

    float m_masterWeight;
    float m_playbackSpeed;
    unsigned int m_overflowCount;
    unsigned int m_underflowCount;
    int m_maxCycles;
    hkVector4f m_easeInCurve;
    hkVector4f m_easeOutCurve;
    float m_easeInvDuration;
    float m_easeT;
    EaseStatus m_easeStatus;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    hkArray<hkaDefaultAnimationControlListener*, hkContainerHeapAllocator> m_defaultListeners;
    hkaDefaultAnimationControlMapperData* m_mapper;
};

// Starts a control at full speed and weight, eased in or out, with default ease curves.
// src: PC_PDB_2019 0x1418df710
hkaDefaultAnimationControl::hkaDefaultAnimationControl(const hkaAnimationBinding* binding, hkBool startEasedIn, int maxCycles)
    : hkaAnimationControl(binding)
{
    m_binding = binding;
    m_masterWeight = 1.0f;
    m_playbackSpeed = 1.0f;
    m_overflowCount = 0;
    m_underflowCount = 0;
    m_easeInCurve.set(0.0f, 0.0f, 1.0f, 1.0f);
    m_easeOutCurve.set(1.0f, 1.0f, 0.0f, 0.0f);
    m_maxCycles = maxCycles;
    m_mapper = 0;
    if (startEasedIn) {
        m_easeStatus = EASED_IN;
        m_weight = 1.0f;
    } else {
        m_easeStatus = EASED_OUT;
        m_weight = 0.0f;
    }
    m_cropStartAmountLocalTime = 0.0f;
    m_cropEndAmountLocalTime = 0.0f;
    m_easeInvDuration = 10.0f;
    m_easeT = 1.0f;
}
}   // namespace ns_hkaDefaultAnimationControl_ctor_hkaAnimationBinding
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1418df860  Havok/animation/animation/playback/control/default/hkaDefaultAnimationControl.cpp:51
#pragma push_macro("HK_FORCE_INLINE")
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline





class hkaAnimationBinding;
class hkaSkeletonMapper;
class hkaDefaultAnimationControlListener;

// The base of animation controls: plays one binding.  src: PC_PDB_2019 (class name, constructor)
class hkaAnimationControl : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    hkaAnimationControl(const hkaAnimationBinding* binding);

    // Slot order: src: PC_PDB_2019 (vtable of hkaDefaultAnimationControl)
    virtual void update(float stepDelta) = 0;
    virtual void getFutureTime(float timestep, float& localTimeOut, int& loopsOut) const = 0;
    virtual void sampleTracks(hkQsTransformf* transformTracksOut, float* floatTracksOut) const = 0;
    virtual void samplePartialTracks(unsigned int maxTransformTracks, hkQsTransformf* transformTracksOut,
                                     unsigned int maxFloatTracks, float* floatTracksOut) const = 0;
    virtual void getExtractedMotionDeltaReferenceFrame(float deltaTime, hkQsTransformf& deltaMotionOut) const = 0;
    virtual int getNumberOfTransformTracks() const;
    virtual int getNumberOfFloatTracks() const;
    virtual int getNumTransformTrackToBoneIndices() const;
    virtual const short* getTransformTrackToBoneIndices() const;
    // src: reasoned (unnamed slot between the named ones)
    virtual int getNumFloatTrackToFloatSlotIndices() const;
    virtual const short* getFloatTrackToFloatSlotIndices() const;
    // src: reasoned (unnamed slot between the named ones)
    virtual int getNumPartitionIndices() const;
    virtual const short* getPartitionIndices() const;
    virtual const hkaSkeletonMapper* getSkeletonMapper() const;

    // The local time, weight and track weights.  src: reasoned
    uint8_t pad10[0x28];
    // Held by a counted reference.  src: reasoned
    const hkaAnimationBinding* m_binding;
    // The listeners and motion track weight.  src: reasoned
    uint8_t pad40[0x18];
};

// An animation control with ease curves, cropping and an optional skeleton mapper.
// src: PC_PDB_2019 (class name, field names and types of 0x1418df860)
class hkaDefaultAnimationControl : public hkaAnimationControl {
public:
    enum EaseStatus { EASING_IN, EASED_IN, EASING_OUT, EASED_OUT };

    hkaDefaultAnimationControl(const hkaDefaultAnimationControl& other);

    virtual void update(float stepDelta);
    virtual void getFutureTime(float timestep, float& localTimeOut, int& loopsOut) const;
    virtual void sampleTracks(hkQsTransformf* transformTracksOut, float* floatTracksOut) const;
    virtual void samplePartialTracks(unsigned int maxTransformTracks, hkQsTransformf* transformTracksOut,
                                     unsigned int maxFloatTracks, float* floatTracksOut) const;
    virtual void getExtractedMotionDeltaReferenceFrame(float deltaTime, hkQsTransformf& deltaMotionOut) const;

    // src: PC_PDB_2019 (bound name)
    void setSkeletonMapper(const hkaSkeletonMapper* mapper);

    float m_masterWeight;
    float m_playbackSpeed;
    unsigned int m_overflowCount;
    unsigned int m_underflowCount;
    int m_maxCycles;
    hkVector4f m_easeInCurve;
    hkVector4f m_easeOutCurve;
    float m_easeInvDuration;
    float m_easeT;
    EaseStatus m_easeStatus;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    hkArray<hkaDefaultAnimationControlListener*, hkContainerHeapAllocator> m_defaultListeners;
    hkaDefaultAnimationControlMapperData* m_mapper;
};

// Copies the playback state and ease curves; listeners are not copied, and the mapper is rebuilt.
// src: PC_PDB_2019 0x1418df860
hkaDefaultAnimationControl::hkaDefaultAnimationControl(const hkaDefaultAnimationControl& other)
    : hkaAnimationControl(other.m_binding)
{
    m_masterWeight = other.m_masterWeight;
    m_playbackSpeed = other.m_playbackSpeed;
    m_overflowCount = other.m_overflowCount;
    m_underflowCount = other.m_underflowCount;
    m_easeInCurve = other.m_easeInCurve;
    m_easeOutCurve = other.m_easeOutCurve;
    m_easeInvDuration = other.m_easeInvDuration;
    m_easeT = other.m_easeT;
    m_easeStatus = other.m_easeStatus;
    m_cropStartAmountLocalTime = other.m_cropStartAmountLocalTime;
    m_cropEndAmountLocalTime = other.m_cropEndAmountLocalTime;
    setSkeletonMapper(other.getSkeletonMapper());
}
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1418dff00  Havok/animation/animation/playback/control/default/hkaDefaultAnimationControl.cpp:299
namespace ns_hkaDefaultAnimationControl_setSkeletonMapper {
typedef int8_t hkInt8;
typedef uint8_t hkUint8;
typedef int16_t hkInt16;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;







template<typename T>
class hkRefPtr
{
public:
    T* m_pntr;
};



class hkbNodeInfo;
class hkbGeneratorSyncInfo;
class hkbEventPayload;
class hkbTransitionEffect;
class hkbStateListener;
class hkbStateMachineEventPropertyArray;
enum hkbNodeType {};

class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    enum CloneState {};

    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkEnum<CloneState, hkInt8> m_cloneState;
    hkEnum<hkbNodeType, hkUint8> m_type;
    hkbNodeInfo* m_nodeInfo;
};


class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4]; // the Havok header's own member
};

class hkaDefaultAnimationControlListener;
class hkaDefaultAnimationControlMapperData;
class hkaAnimationBinding;
class hkaAnimationControlListener;


namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline float max2(float x, float y) { return _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&y))); }
    __forceinline int hkFloatToInt(const float& r) { return _mm_cvtt_ss2si(_mm_load_ss(&r)); }
}


class hkaAnimationBinding : public hkReferencedObject
{
public:
    hkStringPtr m_originalSkeletonName;
    hkRefPtr<hkaAnimation> m_animation;
};



class hkaSkeletonMapper : public hkReferencedObject
{
public:
    void mapExtractedMotion(const hkQsTransformf& deltaMotionIn, hkQsTransformf& deltaMotionOut) const;
};



// hkMemoryRouter::s_memoryRouter (the thread-local slot index)
extern DWORD hkMemoryRouter_s_memoryRouter;


class hkaDefaultAnimationControlMapperData : public hkReferencedObject
{
public:
    hkaDefaultAnimationControlMapperData(const hkaSkeletonMapper* mapper, const hkaAnimationBinding* binding);

    // (Havok's class allocator: HK_DECLARE_CLASS_ALLOCATOR)
    static void* operator new(size_t nbytes) throw() { return hkMemoryRouter::getInstance().heap().blockAlloc(int(nbytes)); }
    static void operator delete(void* p, size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, int(nbytes)); }

    hkRefPtr<const hkaSkeletonMapper> m_mapper;
    hkArray<hkInt16, hkContainerHeapAllocator> m_partitionMap;
    hkArray<hkInt16, hkContainerHeapAllocator> m_srcPartitionIndices;
    hkArray<hkInt16, hkContainerHeapAllocator> m_dstPartitionIndices;
};

class hkaAnimationControl : public hkReferencedObject
{
public:
protected:
    void getExtractedMotionDeltaReferenceFrameInternal(float deltaTime, hkQsTransformf& deltaMotionOut, float cropStartAmountLocalTime, float cropEndAmountLocalTime) const;

public:
    float m_localTime;
    float m_weight;
    hkArray<hkUint8, hkContainerHeapAllocator> m_transformTrackWeights;
    hkArray<hkUint8, hkContainerHeapAllocator> m_floatTrackWeights;
    hkRefPtr<const hkaAnimationBinding> m_binding;
    hkArray<hkaAnimationControlListener*, hkContainerHeapAllocator> m_listeners;
    float m_motionTrackWeight;
};

class hkaDefaultAnimationControl : public hkaAnimationControl
{
public:
    enum EaseStatus {};

    void setSkeletonMapper(const hkaSkeletonMapper* mapper);

    float m_masterWeight;
    float m_playbackSpeed;
    hkUint32 m_overflowCount;
    hkUint32 m_underflowCount;
    int m_maxCycles;
    hkVector4f m_easeInCurve;
    hkVector4f m_easeOutCurve;
    float m_easeInvDuration;
    float m_easeT;
    EaseStatus m_easeStatus;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    hkArray<hkaDefaultAnimationControlListener*, hkContainerHeapAllocator> m_defaultListeners;
    hkaDefaultAnimationControlMapperData* m_mapper;
};

// Drops the current mapper data and, for a non-null mapper, makes new mapper data for this binding.
// src: PC_PDB_2019 0x1418dff00
void hkaDefaultAnimationControl::setSkeletonMapper(const hkaSkeletonMapper* mapper)
{
    if (m_mapper)
        m_mapper->removeReference();

    if (mapper)
        m_mapper = new hkaDefaultAnimationControlMapperData(mapper, m_binding.m_pntr);
    else
        m_mapper = 0;
}
}   // namespace ns_hkaDefaultAnimationControl_setSkeletonMapper

// @f4 0x1418e03a0  Havok/animation/animation/playback/control/default/hkaDefaultAnimationControl.cpp:331
namespace ns_hkaDefaultAnimationControlMapperData_dtor {
// src: PC_PDB_2019 0x1418e03a0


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

class hkaDefaultAnimationControlMapperData : public hkReferencedObject {
public:
    virtual ~hkaDefaultAnimationControlMapperData();
    hkReferencedObject* m_unk10;          // +0x10
    hkPodArray<uint16_t> m_unk18;         // +0x18
    hkPodArray<uint16_t> m_unk28;         // +0x28
    hkPodArray<uint16_t> m_unk38;         // +0x38
};

hkaDefaultAnimationControlMapperData::~hkaDefaultAnimationControlMapperData() {
    m_unk10->removeReference();
}
}   // namespace ns_hkaDefaultAnimationControlMapperData_dtor
