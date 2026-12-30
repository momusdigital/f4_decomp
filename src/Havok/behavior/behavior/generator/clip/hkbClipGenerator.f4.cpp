// Functions of Havok/behavior/behavior/generator/clip/hkbClipGenerator in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkaAnimation.h"
#include "types/hkaDefaultAnimationControlMapperData.h"
#include "types/hkbEventPayload.h"

// @f4 0x1418aa270  Havok/behavior/behavior/generator/clip/hkbClipGenerator.cpp:115
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbClipGenerator_ctor {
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
// The kinds of behavior nodes.  src: modding community (Havok headers)
enum hkbNodeType {
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_FIRST_GENERATOR = 1,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR,
    // src: reasoned (the value the constructor passes)
    HKB_NODE_TYPE_CLIP_GENERATOR = 4
};
class hkbNode : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbNode(hkbNodeType nodeType);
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
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE void reserve(int n)
    {
        if (getCapacity() < n)
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n, sizeof(T));
    }
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), &m_data, sizeof(T));
        m_data[m_size++] = t;
    }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int numAssigned = n > m_size ? m_size : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
    HK_FORCE_INLINE hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    hkbGeneratorSyncInfo* m_syncInfo;                           // +78
    uint64_t pad80;
};
// A translation, rotation and scale.  src: modding community (Buffout 4 PDB)
class hkQsTransformf {
public:
    enum IdentityInitializer { IDENTITY };
    HK_FORCE_INLINE hkQsTransformf(IdentityInitializer);
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};
// Entries of Havok's vector constant table: the identity rotation (0, 0, 0, 1) and all ones.  src: reasoned (values
// read from the game's data; the symbol map has no names for them)
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern __m128 g_vectorfConstants_3_m128_f32_0;
HK_FORCE_INLINE hkQsTransformf::hkQsTransformf(IdentityInitializer)
{
    m_translation.m_quad = _mm_setzero_ps();
    m_rotation.m_vec.m_quad = g_vectorfConstants_32_m128_f32_0;
    m_scale.m_quad = g_vectorfConstants_3_m128_f32_0;
}
class hkbClipTriggerArray : public hkReferencedObject {
};
class hkaAnimationBinding;
class hkaDefaultAnimationControlMapperData;
// The base of animation controls: plays one binding.  src: PC_PDB_2019 (class name)
class hkaAnimationControl : public hkReferencedObject {
public:
    float getLocalTime() const { return m_localTime; }
    float m_localTime;    // +10
};
// An animation control with ease curves, cropping and an optional skeleton mapper.  src: PC_PDB_2019 (class name)
class hkaDefaultAnimationControl : public hkaAnimationControl {
};
// Sampling jobs for animations.  src: PC_PDB_2019 (class name)
struct hkaAnimationSampleOnlyJob {
    struct AnimationData;
};

// Plays one animation clip.  src: PC_PDB_2019 (class name, field names and types of 0x1418aa3b0)
class hkbClipGenerator : public hkbGenerator {
public:
    // src: reasoned
    enum PlaybackMode {
        MODE_SINGLE_PLAY = 0,
        MODE_LOOPING = 1,
        MODE_USER_CONTROLLED = 2,
        MODE_PING_PONG = 3,
        MODE_COUNT = 4
    };
    struct Echo;

    hkbClipGenerator();

    hkStringPtr m_animationBundleName;                                                      // +88
    hkStringPtr m_animationName;                                                            // +90
    hkRefPtr<hkbClipTriggerArray> m_triggers;                                               // +98
    unsigned int m_userPartitionMask;                                                       // +A0
    float m_cropStartAmountLocalTime;                                                       // +A4
    float m_cropEndAmountLocalTime;                                                         // +A8
    float m_startTime;                                                                      // +AC
    float m_playbackSpeed;                                                                  // +B0
    float m_enforcedDuration;                                                               // +B4
    float m_userControlledTimeFraction;                                                     // +B8
    short m_animationBindingIndex;                                                          // +BC
    hkEnum<PlaybackMode, signed char> m_mode;                                               // +BE
    char m_flags;                                                                           // +BF
    hkArray<hkaAnimationSampleOnlyJob::AnimationData, hkContainerHeapAllocator> m_animDatas;  // +C0
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;                                // +D0
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;                                       // +D8
    hkaDefaultAnimationControlMapperData* m_mapperData;                                     // +E0
    hkaAnimationBinding* m_binding;                                                         // +E8
    int m_numAnimationTracks;                                                               // +F0
    hkQsTransformf m_extractedMotion;                                                       // +100
    hkArray<Echo, hkContainerHeapAllocator> m_echos;                                        // +130
    float m_localTime;                                                                      // +140
    float m_time;                                                                           // +144
    float m_previousUserControlledTimeFraction;                                             // +148
    int m_bufferSize;                                                                       // +14C
    hkBool m_atEnd;                                                                         // +150
    hkBool m_ignoreStartTime;                                                               // +151
    hkBool m_pingPongBackward;                                                              // +152
};

// Makes a looping clip generator with no animation control yet.
// src: PC_PDB_2019 0x1418aa270
hkbClipGenerator::hkbClipGenerator() :
    hkbGenerator(HKB_NODE_TYPE_CLIP_GENERATOR), m_triggers(0), m_userPartitionMask(0), m_cropStartAmountLocalTime(0.0f),
    m_cropEndAmountLocalTime(0.0f), m_startTime(0.0f), m_playbackSpeed(1.0f), m_enforcedDuration(0.0f),
    m_userControlledTimeFraction(0.0f), m_animationBindingIndex(-1), m_mode(MODE_LOOPING), m_flags(0),
    m_originalTriggers(0), m_mapperData(0), m_binding(0), m_numAnimationTracks(0),
    m_extractedMotion(hkQsTransformf::IDENTITY), m_localTime(0.0f), m_time(0.0f), m_previousUserControlledTimeFraction(0.0f),
    m_bufferSize(0), m_atEnd(false), m_ignoreStartTime(false), m_pingPongBackward(false)
{
}
}   // namespace ns_hkbClipGenerator_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1418aa3b0  Havok/behavior/behavior/generator/clip/hkbClipGenerator.cpp:142
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbClipGenerator_ctor_hkaDefaultAnimationControl {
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
// The kinds of behavior nodes.  src: modding community (Havok headers)
enum hkbNodeType {
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_FIRST_GENERATOR = 1,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR,
    // src: reasoned (the value the constructor passes)
    HKB_NODE_TYPE_CLIP_GENERATOR = 4
};
class hkbNode : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbNode(hkbNodeType nodeType);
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
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE void reserve(int n)
    {
        if (getCapacity() < n)
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n, sizeof(T));
    }
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), &m_data, sizeof(T));
        m_data[m_size++] = t;
    }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int numAssigned = n > m_size ? m_size : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
    HK_FORCE_INLINE hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    hkbGeneratorSyncInfo* m_syncInfo;                           // +78
    uint64_t pad80;
};
// A translation, rotation and scale.  src: modding community (Buffout 4 PDB)
class hkQsTransformf {
public:
    enum IdentityInitializer { IDENTITY };
    HK_FORCE_INLINE hkQsTransformf(IdentityInitializer);
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};
// Entries of Havok's vector constant table: the identity rotation (0, 0, 0, 1) and all ones.  src: reasoned (values
// read from the game's data; the symbol map has no names for them)
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern __m128 g_vectorfConstants_3_m128_f32_0;
HK_FORCE_INLINE hkQsTransformf::hkQsTransformf(IdentityInitializer)
{
    m_translation.m_quad = _mm_setzero_ps();
    m_rotation.m_vec.m_quad = g_vectorfConstants_32_m128_f32_0;
    m_scale.m_quad = g_vectorfConstants_3_m128_f32_0;
}
class hkbClipTriggerArray : public hkReferencedObject {
};
class hkaAnimationBinding;
class hkaDefaultAnimationControlMapperData;
// The base of animation controls: plays one binding.  src: PC_PDB_2019 (class name)
class hkaAnimationControl : public hkReferencedObject {
public:
    float getLocalTime() const { return m_localTime; }
    float m_localTime;    // +10
};
// An animation control with ease curves, cropping and an optional skeleton mapper.  src: PC_PDB_2019 (class name)
class hkaDefaultAnimationControl : public hkaAnimationControl {
};
// Sampling jobs for animations.  src: PC_PDB_2019 (class name)
struct hkaAnimationSampleOnlyJob {
    struct AnimationData;
};

// Plays one animation clip.  src: PC_PDB_2019 (class name, field names and types of 0x1418aa3b0)
class hkbClipGenerator : public hkbGenerator {
public:
    // src: reasoned
    enum PlaybackMode {
        MODE_SINGLE_PLAY = 0,
        MODE_LOOPING = 1,
        MODE_USER_CONTROLLED = 2,
        MODE_PING_PONG = 3,
        MODE_COUNT = 4
    };
    struct Echo;

    hkbClipGenerator(hkaDefaultAnimationControl* animationControl);

    hkStringPtr m_animationBundleName;                                                      // +88
    hkStringPtr m_animationName;                                                            // +90
    hkRefPtr<hkbClipTriggerArray> m_triggers;                                               // +98
    unsigned int m_userPartitionMask;                                                       // +A0
    float m_cropStartAmountLocalTime;                                                       // +A4
    float m_cropEndAmountLocalTime;                                                         // +A8
    float m_startTime;                                                                      // +AC
    float m_playbackSpeed;                                                                  // +B0
    float m_enforcedDuration;                                                               // +B4
    float m_userControlledTimeFraction;                                                     // +B8
    short m_animationBindingIndex;                                                          // +BC
    hkEnum<PlaybackMode, signed char> m_mode;                                               // +BE
    char m_flags;                                                                           // +BF
    hkArray<hkaAnimationSampleOnlyJob::AnimationData, hkContainerHeapAllocator> m_animDatas;  // +C0
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;                                // +D0
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;                                       // +D8
    hkaDefaultAnimationControlMapperData* m_mapperData;                                     // +E0
    hkaAnimationBinding* m_binding;                                                         // +E8
    int m_numAnimationTracks;                                                               // +F0
    hkQsTransformf m_extractedMotion;                                                       // +100
    hkArray<Echo, hkContainerHeapAllocator> m_echos;                                        // +130
    float m_localTime;                                                                      // +140
    float m_time;                                                                           // +144
    float m_previousUserControlledTimeFraction;                                             // +148
    int m_bufferSize;                                                                       // +14C
    hkBool m_atEnd;                                                                         // +150
    hkBool m_ignoreStartTime;                                                               // +151
    hkBool m_pingPongBackward;                                                              // +152
};

// Makes a looping clip generator that plays through the given control.
// src: PC_PDB_2019 0x1418aa3b0
hkbClipGenerator::hkbClipGenerator(hkaDefaultAnimationControl* animationControl) :
    hkbGenerator(HKB_NODE_TYPE_CLIP_GENERATOR), m_triggers(0), m_userPartitionMask(0), m_cropStartAmountLocalTime(0.0f),
    m_cropEndAmountLocalTime(0.0f), m_startTime(0.0f), m_playbackSpeed(1.0f), m_enforcedDuration(0.0f),
    m_userControlledTimeFraction(0.0f), m_animationBindingIndex(-1), m_mode(MODE_LOOPING), m_flags(0),
    m_animationControl(animationControl), m_originalTriggers(0), m_mapperData(0), m_binding(0), m_numAnimationTracks(0),
    m_extractedMotion(hkQsTransformf::IDENTITY), m_localTime(0.0f), m_time(0.0f), m_previousUserControlledTimeFraction(0.0f),
    m_bufferSize(0), m_atEnd(false), m_ignoreStartTime(false), m_pingPongBackward(false)
{
    if (m_animationControl) {
        m_localTime = m_animationControl->getLocalTime();
    }
}
}   // namespace ns_hkbClipGenerator_ctor_hkaDefaultAnimationControl
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1418aa530  Havok/behavior/behavior/generator/clip/hkbClipGenerator.cpp:164
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbClipGenerator_ctor_2 {
#define g_vectorfConstants g_vectorfConstants_2
class hkbNode : public hkReferencedObject {
    char m_nodeState[64];
protected:
    hkbNode(const hkbNode&);
};
class hkbGeneratorPartitionInfo {
    unsigned m_boneMask[8], m_partitionMask;
    short m_numBones, m_numMaxPartitions;
public:
    hkbGeneratorPartitionInfo();
};
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    void* m_runtimeState;
protected:
    hkbGenerator(const hkbGenerator& src) : hkbNode(src), m_syncInfo(0) {}
    virtual ~hkbGenerator();
};
class hkaAnimationBinding : public hkReferencedObject {};
class hkaAnimationControl : public hkReferencedObject {
public:
    float m_localTime, m_weight;
    hkArray<unsigned char> m_transformTrackWeights, m_floatTrackWeights;
    hkRefPtr<hkaAnimationBinding> m_binding;
};
class hkaDefaultAnimationControl : public hkaAnimationControl {
    char playbackState[128];
public:
    hkaDefaultAnimationControl(const hkaAnimationBinding*, hkBool, int);
};
class hkbClipTriggerArray : public hkReferencedObject {};
class hkaDefaultAnimationControlMapperData;
class hkbClipGenerator : public hkbGenerator {
    hkStringPtr m_animationBundleName, m_animationName;
    hkRefPtr<hkbClipTriggerArray> m_triggers;
    unsigned m_userPartitionMask;
    float m_cropStartAmountLocalTime, m_cropEndAmountLocalTime, m_startTime, m_playbackSpeed, m_enforcedDuration, m_userControlledTimeFraction;
    short m_animationBindingIndex;
    char m_mode, m_flags;
    hkArray<void*> m_animDatas;
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;
    hkaDefaultAnimationControlMapperData* m_mapperData;
    hkaAnimationBinding* m_binding;
    int m_numAnimationTracks;
    hkQsTransformf m_extractedMotion;
    hkArray<void*> m_echos;
    float m_localTime, m_time, m_previousTime, m_fraction;
    short m_bufferSize;
    bool m_atEnd;
protected:
    hkbClipGenerator(const hkbClipGenerator&);
    virtual ~hkbClipGenerator();
};
extern void hkString_memCpy(void*, const void*, int);
// src: PC_PDB_2019 0x1418aa530
hkbClipGenerator::hkbClipGenerator(const hkbClipGenerator& clipGen)
    : hkbGenerator(clipGen), m_animationBundleName(clipGen.m_animationBundleName), m_animationName(clipGen.m_animationName),
      m_userPartitionMask(clipGen.m_userPartitionMask), m_mapperData(clipGen.m_mapperData), m_binding(0),
      m_extractedMotion(hkQsTransformf::IDENTITY), m_localTime(0), m_time(0), m_previousTime(0), m_fraction(0), m_bufferSize(0), m_atEnd(false) {
    hkString_memCpy(&m_cropStartAmountLocalTime, &clipGen.m_cropStartAmountLocalTime, 28);
    if (clipGen.m_animationControl) {
        m_animationControl.setAndDontIncrementRefCount(new hkaDefaultAnimationControl(clipGen.m_animationControl->m_binding, true, 2));
        m_localTime = m_animationControl->m_localTime;
    }
    m_triggers = clipGen.m_triggers;
}
}   // namespace ns_hkbClipGenerator_ctor_2
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1418ab6f0  Havok/behavior/behavior/generator/clip/hkbClipGenerator.cpp:772
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkbClipGenerator_generate {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaMirroredSkeleton;
class hkaSkeleton;


class hkaAnimationBinding : public hkReferencedObject {
public:
    enum BlendHint {
        NORMAL = 0,
        ADDITIVE = 1,
    };
    unsigned char pad10[0x08];
    hkRefPtr<hkaAnimation> m_animation; // +0x18
    hkArray<hkInt16> m_transformTrackToBoneIndices; // +0x20
    unsigned char pad30[0x20];
    hkEnum<BlendHint, hkInt8> m_blendHint; // +0x50
};

class hkaAnimationControl : public hkReferencedObject {
public:
    float m_localTime;             // +0x10
    unsigned char pad14[0x24];
    hkRefPtr<hkaAnimationBinding> m_binding; // +0x38
};

struct hkaSampleAndCombineUtils {
    static int __cdecl getMaxTrackIndex(const hkInt16* trackToBoneIndices, const hkUint8* boneToTrackIndices, unsigned int maxBoneIndex, unsigned int numTracks, hkBool useMask);
};

class hkbCharacterData {
public:
    unsigned char pad00[0xe0];
    float m_scale; // +0xe0
};

class hkbCharacterSetup {
public:
    unsigned char pad00[0x20];
    const hkaSkeleton* m_animationSkeleton; // +0x20
    unsigned char pad28[0x18];
    const hkbCharacterData* m_data;         // +0x40
    const hkaMirroredSkeleton* getMirroredSkeleton() const;
};

struct hkbGeneratorOutputTrackHeader {
    hkInt16 m_capacity;     // +0x00
    hkInt16 m_numData;      // +0x02
    hkInt16 m_dataOffset;   // +0x04
    hkInt16 m_elementSizeBytes; // +0x06
    float m_onFraction;     // +0x08
    hkUint8 m_flags;        // +0x0c
    hkUint8 m_type;         // +0x0d
    hkInt16 m_pad;          // +0x0e
};

class hkbGeneratorOutput {
public:
    struct Tracks {
        int m_masterHeader;
        int m_numTracks;
        int m_pad08[2];
        hkbGeneratorOutputTrackHeader m_trackHeaders[1];
    };
    Tracks* m_tracks;

    __forceinline int getTrackCapacity(int trackId) const {
        if (m_tracks->m_numTracks > trackId && !(m_tracks->m_trackHeaders[trackId].m_flags & 0x10)) {
            return m_tracks->m_trackHeaders[trackId].m_numData;
        }
        return 0;
    }

    __forceinline const hkQsTransformf& getWorldFromModel() const {
        const char* base = reinterpret_cast<const char*>(m_tracks);
        return *reinterpret_cast<const hkQsTransformf*>(base + m_tracks->m_trackHeaders[0].m_dataOffset);
    }
};

class hkbCharacter {
public:
    unsigned char pad00[0x2a];
    hkInt16 m_numPoseLocal;          // +0x2a
    unsigned char pad2c[0x04];
    hkbGeneratorOutput* m_worldFromModelOutput; // +0x30
    unsigned char pad38[0x40];
    const hkbCharacterSetup* m_setup; // +0x78
};

class hkbContext {
public:
    hkbCharacter* m_character; // +0x00
};

class hkbClipGenerator;

struct hkbClipGeneratorUtils {
    static void __cdecl generateInternal(
        const hkbClipGenerator& gen,
        const hkaAnimationBinding& binding,
        float outputTimeOffset,
        const hkQsTransformf& worldFromModel,
        const hkaMirroredSkeleton* mirroredSkeleton,
        float characterScale,
        const hkaSkeleton* skeleton,
        int maxNumBones,
        int maxNumFloats,
        hkaAnimationBinding::BlendHint blendHint,
        hkbGeneratorOutput& output);
};

class hkbClipGenerator {
public:
    virtual ~hkbClipGenerator();
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const;

    unsigned char pad08[0xb7];
    hkUint8 m_flags;                  // +0xbf
    unsigned char padc0[0x10];
    hkaAnimationControl* m_animationControl; // +0xd0
    unsigned char padd8[0x08];
    hkaDefaultAnimationControlMapperData* m_mapperData;               // +0xe0
    unsigned char pade8[0x58];
    float m_localTime;                // +0x140
};

void hkbClipGenerator::generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const {
    bool ok = true;
    ok = ok && (m_animationControl != 0);
    ok = ok && (m_animationControl->m_binding != 0);
    if (!ok) {
        return;
    }

    m_animationControl->m_localTime = m_localTime;
    const hkaAnimationBinding* binding = m_animationControl->m_binding;
    const hkaAnimation* anim = (binding ? binding->m_animation : hkRefPtr<hkaAnimation>(0)).val();
    if (anim == 0) {
        return;
    }

    int maxNumBones;
    if (m_mapperData != 0) {
        maxNumBones = anim->m_numberOfTransformTracks;
    } else {
        maxNumBones = hkaSampleAndCombineUtils::getMaxTrackIndex(
            binding->m_transformTrackToBoneIndices.begin(),
            0,
            output.getTrackCapacity(2),
            anim->m_numberOfTransformTracks,
            false) + 1;
    }

    hkbCharacter* character = context.m_character;
    if (character->m_numPoseLocal > -1) {
        int lim = character->m_numPoseLocal;
        if (lim < maxNumBones) {
            maxNumBones = lim;
        }
    }

    const hkbCharacterSetup* setup = character->m_setup;
    int maxNumFloats = (output.getTrackCapacity(5) > 0) ? anim->m_numberOfFloatTracks : 0;
    const hkaSkeleton* skeleton = setup->m_animationSkeleton;
    const hkaMirroredSkeleton* mirroredSkeleton = (m_flags & 4) ? setup->getMirroredSkeleton() : 0;

    hkbClipGeneratorUtils::generateInternal(
        *this,
        *binding,
        timeOffset,
        context.m_character->m_worldFromModelOutput->getWorldFromModel(),
        mirroredSkeleton,
        setup->m_data->m_scale,
        skeleton,
        maxNumBones,
        maxNumFloats,
        binding->m_blendHint,
        output);
}
}   // namespace ns_hkbClipGenerator_generate
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418ac6f0  Havok/behavior/behavior/generator/clip/hkbClipGenerator.cpp:1387
namespace ns_hkbClipGenerator_addTrigger {
class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEventProperty : public hkbEventBase
{
public:
    __forceinline hkbEventProperty(const hkbEventBase& e)
    {
        m_id = e.m_id;
        m_payload = 0;
        setPayload(e.m_payload);
    }
    __forceinline hkbEventProperty(const hkbEventProperty& e)
    {
        m_id = e.m_id;
        m_payload = 0;
        setPayload(e.m_payload);
    }
    __forceinline ~hkbEventProperty() { setPayload(0); }
    __forceinline void setPayload(hkbEventPayload* payload)
    {
        if (payload) payload->addReference();
        if (m_payload) m_payload->removeReference();
        m_payload = payload;
    }
};

class hkbClipTrigger
{
public:
    __forceinline hkbClipTrigger(float localTime, const hkbEventBase& event, bool relativeToEndOfClip, bool acyclic, bool isAnnotation)
        : m_localTime(localTime), m_event(event), m_relativeToEndOfClip(relativeToEndOfClip), m_acyclic(acyclic), m_isAnnotation(isAnnotation) {}
    __forceinline hkbClipTrigger(const hkbClipTrigger& t)
        : m_localTime(t.m_localTime), m_event(t.m_event), m_relativeToEndOfClip(t.m_relativeToEndOfClip), m_acyclic(t.m_acyclic), m_isAnnotation(t.m_isAnnotation) {}
    float m_localTime;
    hkbEventProperty m_event;
    hkBool m_relativeToEndOfClip;
    hkBool m_acyclic;
    hkBool m_isAnnotation;
};

class hkbClipTriggerArray : public hkReferencedObject
{
public:
    __forceinline hkbClipTriggerArray() {}
    hkArray<hkbClipTrigger> m_triggers;
};

class hkbClipGenerator
{
public:
    void addTrigger(float localTime, const hkbEventBase& event, bool relativeToEndOfClip, bool acyclic, bool isAnnotation);
    char m_pad[0x98];
    hkRefPtr<hkbClipTriggerArray> m_triggers;
};

// src: PC_PDB_2019 0x1418ac6f0
void hkbClipGenerator::addTrigger(float localTime, const hkbEventBase& event, bool relativeToEndOfClip, bool acyclic, bool isAnnotation)
{
    if (!m_triggers.val())
    {
        m_triggers.setAndDontIncrementRefCount(new hkbClipTriggerArray());
    }
    m_triggers->m_triggers.pushBack(hkbClipTrigger(localTime, event, relativeToEndOfClip, acyclic, isAnnotation));
}
}   // namespace ns_hkbClipGenerator_addTrigger

// @f4 0x1418acaf0  Havok/behavior/behavior/generator/clip/hkbClipGenerator.cpp:1016
namespace ns_hkbClipGenerator_resetBindingPointers {
// src: PC_PDB_2019 0x1418acaf0
// hkbClipGenerator::resetBindingPointers (Havok/Behavior/Behavior/Generator/Clip/hkbClipGenerator.cpp): looks the
// clip's animation binding up in the character's binding set (the character's own set, else its setup's) and hands it
// to the animation control.

class hkaAnimationBinding : public hkReferencedObject
{
};

// src: PC_PDB_2019 (hkaAnimationControl, reduced)
class hkaAnimationControl : public hkReferencedObject
{
public:
    void setAnimationBinding(const hkaAnimationBinding* binding);
};

class hkaDefaultAnimationControl : public hkaAnimationControl
{
};

// src: PC_PDB_2019 (hkbAnimationBindingWithTriggers, reduced)
class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
public:
    hkRefPtr<hkaAnimationBinding> m_binding;   // 10
};

// src: PC_PDB_2019 (hkbAnimationBindingSet, reduced)
class hkbAnimationBindingSet : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<hkbAnimationBindingWithTriggers> > m_bindings;   // 10
};

// src: PC_PDB_2019 (hkbCharacterSetup, reduced)
class hkbCharacterSetup : public hkReferencedObject
{
public:
    char m_unk10[0x28];
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;   // 38
};

// src: PC_PDB_2019 (hkbCharacter, reduced)
class hkbCharacter : public hkReferencedObject
{
public:
    hkbAnimationBindingSet* getAnimationBindingSet() const
    {
        if (m_animationBindingSet)
            return m_animationBindingSet;
        if (m_setup)
            return m_setup->m_animationBindingSet;
        return 0;
    }

    char m_unk10[0x68];
    hkRefPtr<hkbCharacterSetup> m_setup;                      // 78
    char m_unk80[0x10];
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;   // 90
};

// src: PC_PDB_2019 (hkbContext, reduced)
class hkbContext
{
public:
    hkbCharacter* getCharacter() const { return m_character; }

    hkbCharacter* m_character;   // 00
};

// src: PC_PDB_2019 (hkbClipGenerator, reduced)
class hkbClipGenerator : public hkReferencedObject
{
public:
    void resetBindingPointers(const hkbContext& context);

    char m_unk10[0xac];
    hkInt16 m_animationBindingIndex;                          // bc
    char m_unkbe[0x12];
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;  // d0
    char m_unkd8[0x10];
    hkaAnimationBinding* m_binding;                           // e8
};

void hkbClipGenerator::resetBindingPointers(const hkbContext& arContext)
{
    hkbAnimationBindingSet* bindingSet = arContext.getCharacter() ? arContext.getCharacter()->getAnimationBindingSet() : 0;
    hkaAnimationBinding* binding =
        (bindingSet && m_animationBindingIndex < bindingSet->m_bindings.getSize() &&
            bindingSet->m_bindings[m_animationBindingIndex])
            ? bindingSet->m_bindings[m_animationBindingIndex]->m_binding
            : 0;
    if (m_animationControl)
        m_animationControl->setAnimationBinding(binding);
    m_binding = binding;
}
}   // namespace ns_hkbClipGenerator_resetBindingPointers

// @f4 0x1418ad610  Havok/behavior/behavior/generator/clip/hkbClipGenerator.cpp:1114
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbClipGenerator_computeMotion {
#define g_vectorfConstants g_vectorfConstants_2

class hkaAnnotationTrack;
class hkaAnimatedReferenceFrame : public hkReferencedObject {};
class hkaAnimation : public hkReferencedObject {
public:
    virtual void sampleTracks(float, hkQsTransformf*, float*) const = 0;
    virtual void samplePartialTracks(float, unsigned, hkQsTransformf*, unsigned, float*) const;
    virtual void sampleIndividualTransformTracks(float, const short*, unsigned, hkQsTransformf*) const = 0;
    virtual void sampleIndividualFloatTracks(float, const short*, unsigned, float*) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
    struct DataChunk { const unsigned char *m_data; unsigned m_size; };
    virtual int getNumDataChunks(unsigned frame, float delta) const;
    virtual void getDataChunks(unsigned frame, float delta, DataChunk *chunks, int count) const;
    virtual int getMaxSizeOfCombinedDataChunks() const;
    virtual int getMaxDecompressionTempBytes() const;
    virtual void getExtractedMotionReferenceFrame(float, hkQsTransformf &) const;
    virtual void getExtractedMotionDeltaReferenceFrame(float, float, int, hkQsTransformf &, float, float) const;
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks, m_numberOfFloatTracks;
    hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;
    hkArray<hkaAnnotationTrack> m_annotationTracks;
};
class hkaAnimationBinding : public hkReferencedObject {
public:
    hkStringPtr m_originalSkeletonName;
    hkRefPtr<hkaAnimation> m_animation;
    hkArray<short> m_transformTrackToBoneIndices;
};

class hkaDefaultAnimationControl {
public:
    const hkaAnimationBinding *getAnimationBinding() const { return m_binding; }
    char m_controlData[0x38];
    const hkaAnimationBinding *m_binding;
};
class hkaSkeletonMapper {
public:
    void mapExtractedMotion(const hkQsTransformf &, hkQsTransformf &) const;
};
class hkaMirroredSkeleton {
public:
    void mirrorExtractedMotion(hkQsTransformf &) const;
};
class hkaDefaultAnimationControlMapperData : public hkReferencedObject {
public:
    const hkaSkeletonMapper *m_mapper;
};
class hkbClipTriggerArray;
class hkbClipGenerator {
    char m_generatorData[0xa4];
    float m_cropStartAmountLocalTime, m_cropEndAmountLocalTime;
    float m_startTime, m_playbackSpeed, m_enforcedDuration, m_userControlledTimeFraction;
    short m_animationBindingIndex;
    signed char m_mode, m_flags;
    char m_animDatas[16];
    hkaDefaultAnimationControl *m_animationControl;
    hkbClipTriggerArray* m_originalTriggers;
    hkaDefaultAnimationControlMapperData *m_mapperData;
    char m_playbackState[0x150-0xe8];
    hkBool m_atEnd;
    void computeMotion(const hkaMirroredSkeleton *, float, float, float, int, hkQsTransformf &) const;
};

// src: PC_PDB_2019 0x1418ad610
void hkbClipGenerator::computeMotion(const hkaMirroredSkeleton *mirroredSkeleton, float characterScale,
        float beginAnimLocalTime, float endAnimLocalTime, int loops, hkQsTransformf &motion) const {
    const hkaAnimationBinding *binding = m_animationControl->m_binding;
    const hkaAnimation *animation = m_animationControl->getAnimationBinding()
        ? m_animationControl->getAnimationBinding()->m_animation
        : hkRefPtr<hkaAnimation>();
    if (animation && !(m_flags & 32) && animation->m_extractedMotion && (!m_atEnd || (m_flags & 1))) {
        binding->m_animation->getExtractedMotionDeltaReferenceFrame(beginAnimLocalTime, endAnimLocalTime,
                m_mode == 3 ? 0 : loops, motion, m_cropStartAmountLocalTime, m_cropEndAmountLocalTime);
        motion.m_translation.mul(hkSimdFloat32::fromFloat(characterScale));
        if (m_mapperData) {
            hkQsTransformf preRetargetedMotion = motion;
            m_mapperData->m_mapper->mapExtractedMotion(preRetargetedMotion, motion);
        }
        if (m_flags & 4) mirroredSkeleton->mirrorExtractedMotion(motion);
    } else {
        motion.setIdentity();
    }
}
}   // namespace ns_hkbClipGenerator_computeMotion
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1418ae0f0  Havok/behavior/behavior/generator/clip/hkbClipGenerator.cpp:218
namespace ns_hkbClipGenerator_addTriggersFromBindingSet {
class hkbEventPayload;
class hkaAnimationBinding;
class hkbBehaviorGraph;
class hkbCharacter;

class hkbBindable : public hkReferencedObject
{
    char m_bindingData[0x20];
};

class hkbNodeInfo;
class hkbNode : public hkbBindable
{
public:
    enum CloneState { CLONE_STATE_CLONE = 2 };

    hkUint64 m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkEnum<CloneState, hkInt8> m_cloneState;
    hkUint8 m_nodeType;
    hkbNodeInfo* m_cloneInfo;
};

class hkbGenerator : public hkbNode
{
    char m_generatorData[0x28];
};

class hkbEventBase
{
public:
    hkbEventBase(int id, hkbEventPayload* payload) : m_id(id), m_payload(payload) {}

private:
    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEvent : public hkbEventBase
{
public:
    hkbEvent(int id, hkbEventPayload* payload, hkbNode* sender)
        : hkbEventBase(id, payload), m_sender(sender)
    {
    }

private:
    hkbNode* m_sender;
};

struct hkbEventProperty
{
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
public:
    struct Trigger
    {
        float m_time;
        hkbEventProperty m_event;
    };

    hkRefPtr<hkaAnimationBinding> m_binding;
    hkArray<Trigger> m_triggers;
};

class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internalId) const;
    virtual int getInternal(int externalId) const;
};

class hkbBehaviorGraphStringData : public hkReferencedObject
{
public:
    hkArray<hkStringPtr> m_eventNames;
};

class hkbBehaviorGraphData : public hkReferencedObject
{
    char m_graphData[0x58];

public:
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;
};

class hkbBehaviorGraph : public hkbGenerator
{
    char m_graphSetup[0x50];

public:
    hkRefPtr<hkbBehaviorGraphData> m_data;

private:
    char m_graphMappings[0x20];
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;

public:
    hkbNode* getNodeTemplate(const hkbNode* node) const;

    int getInternalEventId(int externalId) const
    {
        if (!m_eventIdMap) {
            return externalId;
        }
        return m_eventIdMap->getInternal(externalId);
    }
};

class hkbCharacter : public hkReferencedObject
{
    char m_characterSetup[0x70];

public:
    hkRefPtr<hkbBehaviorGraph> m_behavior;
};

class hkbContext
{
public:
    __forceinline hkbBehaviorGraph* getRootBehavior() const
    {
        return m_rootBehavior ? m_rootBehavior : m_character->m_behavior.val();
    }
    hkbBehaviorGraph* getBehavior() const { return m_behavior; }

    __forceinline const hkbBehaviorGraphStringData* getRootStringData() const
    {
        const hkbBehaviorGraph* root = getRootBehavior();
        if (!root || !root->m_data) {
            return 0;
        }
        return root->m_data->m_stringData.val();
    }

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

class hkbClipGenerator : public hkbGenerator
{
    enum FlagBits { FLAG_DONT_CONVERT_ANNOTATIONS_TO_TRIGGERS = 16 };
    enum { USE_TEMPLATE_EVENT_IDS = 4 };

    char m_clipSetup[0x2c];
    float m_cropStartAmountLocalTime;
    char m_playbackSetup[0x17];
    hkFlags<FlagBits, hkUint8> m_flags;

    void addTriggersFromBindingSet(const hkbContext& context, hkbAnimationBindingWithTriggers* binding);

public:
    float getDurationLocalTime() const;
    void addTrigger(float time, const hkbEventBase& event, bool relativeToEndOfClip,
                    bool acyclic, bool isAnnotation);
};

extern hkError* hkSingleton_hkError_s_instance;

// src: PC_PDB_2019 0x1418ae0f0
void hkbClipGenerator::addTriggersFromBindingSet(const hkbContext& context,
                                                hkbAnimationBindingWithTriggers* bwt)
{
    if (!bwt || m_flags.anyIsSet(FLAG_DONT_CONVERT_ANNOTATIONS_TO_TRIGGERS)) {
        return;
    }

    const int triggerCount = bwt->m_triggers.getSize();
    if (triggerCount <= 0) {
        return;
    }

    const float duration = getDurationLocalTime();
    for (int i = 0; i < triggerCount; ++i) {
        const hkbAnimationBindingWithTriggers::Trigger* trigger = &bwt->m_triggers[i];
        const float localTime = trigger->m_time - m_cropStartAmountLocalTime;
        if (!(localTime >= 0.0f) || localTime > duration) {
            continue;
        }

        const hkbEventProperty& eventProperty = trigger->m_event;
        const int externalId = eventProperty.m_id;
        hkbEventPayload* const payload = eventProperty.m_payload.val();
        const hkbBehaviorGraph* behavior = context.getBehavior();
        if (m_userData == USE_TEMPLATE_EVENT_IDS && behavior && behavior->m_cloneState == hkbNode::CLONE_STATE_CLONE) {
            if (context.getRootBehavior()) {
                behavior = static_cast<hkbBehaviorGraph*>(context.getRootBehavior()->getNodeTemplate(behavior));
            }
        }

        const int eventId = behavior ? behavior->getInternalEventId(externalId) : -1;
        if (eventId == -1) {
            hkStringBuf errStr;
            const hkbBehaviorGraphStringData* stringData = context.getRootStringData();
            const int eventCount = stringData ? stringData->m_eventNames.getSize() : 0;
            errStr.printf("%s: Could not find event %d (%s) in graph %s ", m_name.cString(), externalId,
                           externalId >= 0 && externalId < eventCount
                               ? stringData->m_eventNames[externalId].cString()
                               : "unknown",
                           context.getBehavior() ? context.getBehavior()->m_name.cString() : "null");
            hkSingleton_hkError_s_instance->message(hkError::MESSAGE_WARNING, 0, errStr.cString(),
                                  "Generator\\Clip\\hkbClipGenerator.cpp", 259);
        } else {
            const hkbEvent internalEvent(eventId, payload, 0);
            addTrigger(localTime, internalEvent, false, false, true);
        }
    }
}
}   // namespace ns_hkbClipGenerator_addTriggersFromBindingSet

// @f4 0x1418ae3c0  Havok/behavior/behavior/generator/clip/hkbClipGenerator.cpp:1875
namespace ns_hkbClipGenerator_ctor_hkFinishLoadedObjectFlag {
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    hkRefPtr(hkFinishLoadedObjectFlag) {}
    T* m_pntr;
};
class hkbNode {
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();
    uint64_t unk08;
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint16_t m_id;
    uint8_t m_cloneState_m_storage;
    uint8_t m_type;   // 43
    uint32_t unk44;
    uint64_t m_nodeInfo;
};
class hkbGeneratorPartitionInfo {
public:
    hkbGeneratorPartitionInfo();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};
class hkbGenerator : public hkbNode {
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
    virtual ~hkbGenerator();
    hkbGeneratorPartitionInfo m_partitionInfo;   // 50
};
class hkbClipTriggerArray;
class hkaDefaultAnimationControl;
class hkaDefaultAnimationControlMapperData;
class hkaAnimationBinding;
struct hkaAnimationSampleOnlyJob { struct AnimationData { uint64_t a, b; }; };
class hkbClipGenerator : public hkbGenerator {
public:
    enum { HKB_NODE_TYPE_CLIP_GENERATOR = 4 };
    struct Echo { float a, b, c, d; };
    hkbClipGenerator(hkFinishLoadedObjectFlag flag);
    virtual ~hkbClipGenerator();
    hkStringPtr m_animationBundleName;                     // 88
    hkStringPtr m_animationName;                           // 90
    hkRefPtr<hkbClipTriggerArray> m_triggers;              // 98
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    hkArray<hkaAnimationSampleOnlyJob::AnimationData> m_animDatas;   // c0
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;          // d0
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;                 // d8
    hkaDefaultAnimationControlMapperData* m_mapperData;               // e0
    hkaAnimationBinding* m_binding;                                   // e8
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    hkArray<Echo> m_echos;                                            // 130
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
};

// src: PC_PDB_2019 0x1418ae3c0
hkbClipGenerator::hkbClipGenerator(hkFinishLoadedObjectFlag flag)
    : hkbGenerator(flag), m_animationBundleName(flag), m_animationName(flag), m_triggers(flag), m_binding(0) {
    if (flag.m_finishing)
        m_type = HKB_NODE_TYPE_CLIP_GENERATOR;
}
}   // namespace ns_hkbClipGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x1418ae7c0  Havok/common/base/container/array/hkArrayUtil.inl:33
namespace ns_hkArrayUtil_constructWithCopy_hkbClipTrigger {


// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    hkRefPtr() {}

    __forceinline hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }

    T* val() const { return m_pntr; }

    T* m_pntr;
};


// src: Havok (hkTrait::TraitBool)
namespace hkTrait
{
    template <int B>
    struct TraitBool
    {
    };
}

// src: Havok (hkbEventPayload)
class hkbEventPayload : public hkReferencedObject
{
};

// src: Havok (hkbEventBase)
class hkbEventBase
{
public:
    __forceinline hkbEventBase(const hkbEventBase& eb)
    {
        m_id = eb.m_id;
        m_payload.m_pntr = 0;
        hkbEventPayload* p = eb.m_payload.m_pntr;
        if (p)
            p->addReference();
        if (m_payload.m_pntr)
            m_payload.m_pntr->removeReference();
        m_payload.m_pntr = p;
    }

    int m_id;                               // 00
    hkRefPtr<hkbEventPayload> m_payload;    // 08
};

// src: Havok (hkbEventProperty)
class hkbEventProperty : public hkbEventBase
{
public:
    __forceinline hkbEventProperty(const hkbEventProperty& ep) : hkbEventBase(ep) {}
};

// src: PC_PDB_2019 (hkbClipTrigger)
class hkbClipTrigger
{
public:
    float m_localTime;              // 00
    hkbEventProperty m_event;       // 08
    hkBool m_relativeToEndOfClip;   // 18
    hkBool m_acyclic;               // 19
    hkBool m_isAnnotation;          // 1a
};

// src: Havok (hkArrayUtil)
class hkArrayUtil
{
public:
    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x1418ae7c0
template <typename T>
void hkArrayUtil::constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) T(tcopy);
}

template void hkArrayUtil::constructWithCopy<hkbClipTrigger>(hkbClipTrigger* t, int n, const hkbClipTrigger& tcopy,
                                                             hkTrait::TraitBool<0>);
}   // namespace ns_hkArrayUtil_constructWithCopy_hkbClipTrigger

// @f4 0x1418aeb90  Havok/animation/animation/animation/hkaAnimationBinding.inl:11
namespace ns_hkaAnimationBinding_ctor_hkbClipGenerator {
// src: PC_PDB_2019 0x1418aeb90 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)



struct hkRefPtr_hkaAnimation
{
    hkRefPtr_hkaAnimation() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkArray_short_hkContainerHeapAllocator
{
    hkArray_short_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_short_hkContainerHeapAllocator_30
{
    hkArray_short_hkContainerHeapAllocator_30() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_short_hkContainerHeapAllocator_40
{
    hkArray_short_hkContainerHeapAllocator_40() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkEnum_enum_hkaAnimationBinding_BlendHint_signed_bf5a
{
    hkEnum_enum_hkaAnimationBinding_BlendHint_signed_bf5a() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x7];
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    hkaAnimationBinding();

    hkStringPtr m_originalSkeletonName;   // 10
    hkRefPtr_hkaAnimation m_animation;   // 18 hkRefPtr<hkaAnimation>
    hkArray_short_hkContainerHeapAllocator m_transformTrackToBoneIndices;   // 20 hkArray<short,hkContainerHeapAllocator>
    hkArray_short_hkContainerHeapAllocator_30 m_floatTrackToFloatSlotIndices;   // 30 hkArray<short,hkContainerHeapAllocator>
    hkArray_short_hkContainerHeapAllocator_40 m_partitionIndices;   // 40 hkArray<short,hkContainerHeapAllocator>
    hkEnum_enum_hkaAnimationBinding_BlendHint_signed_bf5a m_blendHint;   // 50 hkEnum<enum hkaAnimationBinding::BlendHint,signed char>
};

hkaAnimationBinding::hkaAnimationBinding()
    : m_originalSkeletonName(), m_animation(), m_transformTrackToBoneIndices(), m_floatTrackToFloatSlotIndices(), m_partitionIndices(), m_blendHint()
{
}
}   // namespace ns_hkaAnimationBinding_ctor_hkbClipGenerator

// @f4 0x1418af0a0
namespace ns_hkaAnimationBinding_dtor {
// src: PC_PDB_2019 0x1418af0a0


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


class __declspec(novtable) hkaAnimationBinding : public hkReferencedObject {
public:
    virtual ~hkaAnimationBinding();
    hkStringPtr m_unk10;                  // +0x10
    hkRefPtr<hkReferencedObject> m_unk18; // +0x18
    hkPodArray<uint16_t> m_unk20;         // +0x20
    hkPodArray<uint16_t> m_unk30;         // +0x30
    hkPodArray<uint16_t> m_unk40;         // +0x40
};

hkaAnimationBinding::~hkaAnimationBinding() {
}
}   // namespace ns_hkaAnimationBinding_dtor

// @f4 0x1418af1c0
namespace ns_hkbClipGenerator_dtor {
// src: PC_PDB_2019 0x1418af1c0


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


class hkbGenerator : public hkReferencedObject {
public:
    virtual ~hkbGenerator();
    uint8_t unk10[0x78];
};

struct Elem240 {
    uint8_t b[240];
};

struct Elem16 {
    uint8_t b[16];
};

class __declspec(novtable) hkbClipGenerator : public hkbGenerator {
public:
    virtual ~hkbClipGenerator();
    hkStringPtr m_unk88;                  // +0x88
    hkStringPtr m_unk90;                  // +0x90
    hkRefPtr<hkReferencedObject> m_unk98; // +0x98
    uint8_t unkA0[0x20];                  // +0xa0
    hkPodArray<Elem240> m_unkC0;          // +0xc0
    hkRefPtr<hkReferencedObject> m_unkD0; // +0xd0
    hkRefPtr<hkReferencedObject> m_unkD8; // +0xd8
    uint8_t unkE0[0x50];                  // +0xe0
    hkPodArray<Elem16> m_unk130;          // +0x130
};

hkbClipGenerator::~hkbClipGenerator() {
}
}   // namespace ns_hkbClipGenerator_dtor

// @f4 0x1418af3e0
namespace ns_hkbClipTriggerArray_dtor {



class hkMemoryAllocator
{
public:
    virtual void vf00(); virtual void blockAlloc(); virtual void blockFree(); virtual void bufAlloc();
    virtual void bufFree(void* p, int numBytes); // slot 4
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc


template <class T> __forceinline void hkArrayUtil_destruct(T* t, int numElements)
{
    for (int i = numElements - 1; i >= 0; i--)
        t[i].~T();
}



struct hkbClipTrigger
{
    float m_localTime;                     // +0x00
    int m_id;                              // +0x08
    int pad0c;
    hkRefPtr<hkbEventPayload> m_payload;   // +0x10
    bool m_relativeToEndOfClip;            // +0x18
    bool m_acyclic;
    bool m_isAnnotation;
};

class __declspec(novtable) hkbClipTriggerArray : public hkReferencedObject
{
public:
    virtual ~hkbClipTriggerArray();
    hkArray<hkbClipTrigger> m_triggers; // +0x10
};

hkbClipTriggerArray::~hkbClipTriggerArray()
{
}
}   // namespace ns_hkbClipTriggerArray_dtor
