// Functions of Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "shared/hkbGeneratorPartitionInfo.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ed5350  Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffect.cpp:22
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbExtrapolatingTransitionEffect_ctor {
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
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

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
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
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
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    void* m_syncInfo;                           // +78
    uint64_t pad80;
};
// A rotation.  src: modding community (Buffout 4 PDB)
class hkQuaternionf {
public:
    hkVector4f m_vec;
};
// A translation, rotation and scale.  src: modding community (Buffout 4 PDB)
class hkQsTransformf {
public:
    enum IdentityInitializer { IDENTITY };
    enum ZeroInitializer { ZERO };
    HK_FORCE_INLINE hkQsTransformf() {}
    HK_FORCE_INLINE hkQsTransformf(IdentityInitializer);
    HK_FORCE_INLINE hkQsTransformf(ZeroInitializer)
    {
        m_translation.m_quad = _mm_setzero_ps();
        m_rotation.m_vec.m_quad = _mm_setzero_ps();
        m_scale.m_quad = _mm_setzero_ps();
    }
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};
// Blend curve shapes.  src: PC_PDB_2019 (class name)
class hkbBlendCurveUtils {
public:
    enum BlendCurve { BLEND_CURVE_SMOOTH = 0, BLEND_CURVE_LINEAR = 1, BLEND_CURVE_LINEAR_TO_SMOOTH = 2, BLEND_CURVE_SMOOTH_TO_LINEAR = 3 };
};

// A generator that blends between two others during a transition.  src: PC_PDB_2019 (class name, field names and types)
class hkbTransitionEffect : public hkbGenerator {
public:
    enum SelfTransitionMode { SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC = 0, SELF_TRANSITION_MODE_CONTINUE = 1, SELF_TRANSITION_MODE_RESET = 2, SELF_TRANSITION_MODE_BLEND = 3 };
    enum EventMode { EVENT_MODE_DEFAULT = 0, EVENT_MODE_PROCESS_ALL = 1, EVENT_MODE_IGNORE_FROM_GENERATOR = 2, EVENT_MODE_IGNORE_TO_GENERATOR = 3 };
protected:
    // src: PC_PDB_2019 (bound name)
    hkbTransitionEffect(const hkbTransitionEffect& te);
public:
    hkEnum<SelfTransitionMode, signed char> m_selfTransitionMode;  // +88
    hkEnum<EventMode, signed char> m_eventMode;                    // +89
    hkEnum<EventMode, signed char> m_defaultEventMode;             // +8A
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;             // +90
    hkbGenerator* m_fromGenerator;                                 // +98
    hkbGenerator* m_toGenerator;                                   // +A0
};

// Blends from one generator to the other over a time.  src: PC_PDB_2019 (class name, field names and types)
class hkbBlendingTransitionEffect : public hkbTransitionEffect {
public:
    enum FlagBits { FLAG_NONE = 0, FLAG_IGNORE_FROM_WORLD_FROM_MODEL = 1, FLAG_SYNC = 2, FLAG_IGNORE_TO_WORLD_FROM_MODEL = 4 };
    enum EndMode { END_MODE_NONE = 0, END_MODE_TRANSITION_UNTIL_END_OF_FROM_GENERATOR = 1, END_MODE_CAP_DURATION_AT_END_OF_FROM_GENERATOR = 2 };

    // src: PC_PDB_2019 (bound name)
    hkbBlendingTransitionEffect();
    // src: PC_PDB_2019 (bound name)
    hkbBlendingTransitionEffect(float duration, unsigned short flags, EndMode endMode);

protected:
    // src: PC_PDB_2019 (bound name)
    hkbBlendingTransitionEffect(const hkbBlendingTransitionEffect& bte);
public:

    float m_duration;                                                        // +A8
    float m_toGeneratorStartTimeFraction;                                    // +AC
    hkFlags<FlagBits, unsigned short> m_flags;                               // +B0
    hkEnum<EndMode, signed char> m_endMode;                                  // +B2
    hkEnum<hkbBlendCurveUtils::BlendCurve, signed char> m_blendCurve;        // +B3
    short m_alignmentBone;                                                   // +B4
    hkVector4f m_fromPos;                                                    // +C0
    hkQuaternionf m_fromRot;                                                 // +D0
    hkVector4f m_toPos;                                                      // +E0
    hkQuaternionf m_toRot;                                                   // +F0
    hkVector4f m_lastPos;                                                    // +100
    hkQuaternionf m_lastRot;                                                 // +110
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_characterPoseAtBeginningOfTransition;  // +120
    float m_timeRemaining;                                                   // +130
    float m_timeInTransition;                                                // +134
    hkEnum<SelfTransitionMode, signed char> m_toGeneratorSelfTranstitionMode;  // +138
    hkBool m_initializeCharacterPose;                                        // +139
    hkBool m_alignThisFrame;                                                 // +13A
    hkBool m_alignmentFinished;                                              // +13B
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
// The sync state of a generator.  src: PC_PDB_2019 (class name)
class hkbGeneratorSyncInfo {
public:
    // src: PC_PDB_2019 (bound name)
    hkbGeneratorSyncInfo();
    uint8_t pad00[0xa8];
};

// Extrapolates the pose of the from-generator during the transition.  src: PC_PDB_2019 (class name, field names and types of 0x141ed5510)
class hkbExtrapolatingTransitionEffect : public hkbBlendingTransitionEffect {
public:
    // src: PC_PDB_2019 0x141ed5350
    hkbExtrapolatingTransitionEffect();

    hkbGeneratorSyncInfo m_fromGeneratorSyncInfo;          // +140
    hkbGeneratorPartitionInfo m_fromGeneratorPartitionInfo;  // +1E8
    hkQsTransformf m_worldFromModel;                       // +210
    hkQsTransformf m_motion;                               // +240
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_pose;           // +270
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_additivePose;   // +280
    hkArray<float, hkContainerHeapAllocator> m_boneWeights;             // +290
    float m_toGeneratorDuration;                           // +2A0
    hkBool m_isFromGeneratorActive;                        // +2A4
    hkBool m_gotPose;                                      // +2A5
    hkBool m_gotAdditivePose;                              // +2A6
};

// Makes an extrapolating blend with the default blend settings.
// src: PC_PDB_2019 0x141ed5350
hkbExtrapolatingTransitionEffect::hkbExtrapolatingTransitionEffect() :
    m_worldFromModel(hkQsTransformf::IDENTITY), m_motion(hkQsTransformf::ZERO), m_toGeneratorDuration(0.0f),
    m_isFromGeneratorActive(true), m_gotPose(false), m_gotAdditivePose(false)
{
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ed5430  Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffect.cpp:33
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbExtrapolatingTransitionEffect_ctor_float {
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
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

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
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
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
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    void* m_syncInfo;                           // +78
    uint64_t pad80;
};
// A rotation.  src: modding community (Buffout 4 PDB)
class hkQuaternionf {
public:
    hkVector4f m_vec;
};
// A translation, rotation and scale.  src: modding community (Buffout 4 PDB)
class hkQsTransformf {
public:
    enum IdentityInitializer { IDENTITY };
    enum ZeroInitializer { ZERO };
    HK_FORCE_INLINE hkQsTransformf() {}
    HK_FORCE_INLINE hkQsTransformf(IdentityInitializer);
    HK_FORCE_INLINE hkQsTransformf(ZeroInitializer)
    {
        m_translation.m_quad = _mm_setzero_ps();
        m_rotation.m_vec.m_quad = _mm_setzero_ps();
        m_scale.m_quad = _mm_setzero_ps();
    }
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};
// Blend curve shapes.  src: PC_PDB_2019 (class name)
class hkbBlendCurveUtils {
public:
    enum BlendCurve { BLEND_CURVE_SMOOTH = 0, BLEND_CURVE_LINEAR = 1, BLEND_CURVE_LINEAR_TO_SMOOTH = 2, BLEND_CURVE_SMOOTH_TO_LINEAR = 3 };
};

// A generator that blends between two others during a transition.  src: PC_PDB_2019 (class name, field names and types)
class hkbTransitionEffect : public hkbGenerator {
public:
    enum SelfTransitionMode { SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC = 0, SELF_TRANSITION_MODE_CONTINUE = 1, SELF_TRANSITION_MODE_RESET = 2, SELF_TRANSITION_MODE_BLEND = 3 };
    enum EventMode { EVENT_MODE_DEFAULT = 0, EVENT_MODE_PROCESS_ALL = 1, EVENT_MODE_IGNORE_FROM_GENERATOR = 2, EVENT_MODE_IGNORE_TO_GENERATOR = 3 };
protected:
    // src: PC_PDB_2019 (bound name)
    hkbTransitionEffect(const hkbTransitionEffect& te);
public:
    hkEnum<SelfTransitionMode, signed char> m_selfTransitionMode;  // +88
    hkEnum<EventMode, signed char> m_eventMode;                    // +89
    hkEnum<EventMode, signed char> m_defaultEventMode;             // +8A
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;             // +90
    hkbGenerator* m_fromGenerator;                                 // +98
    hkbGenerator* m_toGenerator;                                   // +A0
};

// Blends from one generator to the other over a time.  src: PC_PDB_2019 (class name, field names and types)
class hkbBlendingTransitionEffect : public hkbTransitionEffect {
public:
    enum FlagBits { FLAG_NONE = 0, FLAG_IGNORE_FROM_WORLD_FROM_MODEL = 1, FLAG_SYNC = 2, FLAG_IGNORE_TO_WORLD_FROM_MODEL = 4 };
    enum EndMode { END_MODE_NONE = 0, END_MODE_TRANSITION_UNTIL_END_OF_FROM_GENERATOR = 1, END_MODE_CAP_DURATION_AT_END_OF_FROM_GENERATOR = 2 };

    // src: PC_PDB_2019 (bound name)
    hkbBlendingTransitionEffect();
    // src: PC_PDB_2019 (bound name)
    hkbBlendingTransitionEffect(float duration, unsigned short flags, EndMode endMode);

protected:
    // src: PC_PDB_2019 (bound name)
    hkbBlendingTransitionEffect(const hkbBlendingTransitionEffect& bte);
public:

    float m_duration;                                                        // +A8
    float m_toGeneratorStartTimeFraction;                                    // +AC
    hkFlags<FlagBits, unsigned short> m_flags;                               // +B0
    hkEnum<EndMode, signed char> m_endMode;                                  // +B2
    hkEnum<hkbBlendCurveUtils::BlendCurve, signed char> m_blendCurve;        // +B3
    short m_alignmentBone;                                                   // +B4
    hkVector4f m_fromPos;                                                    // +C0
    hkQuaternionf m_fromRot;                                                 // +D0
    hkVector4f m_toPos;                                                      // +E0
    hkQuaternionf m_toRot;                                                   // +F0
    hkVector4f m_lastPos;                                                    // +100
    hkQuaternionf m_lastRot;                                                 // +110
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_characterPoseAtBeginningOfTransition;  // +120
    float m_timeRemaining;                                                   // +130
    float m_timeInTransition;                                                // +134
    hkEnum<SelfTransitionMode, signed char> m_toGeneratorSelfTranstitionMode;  // +138
    hkBool m_initializeCharacterPose;                                        // +139
    hkBool m_alignThisFrame;                                                 // +13A
    hkBool m_alignmentFinished;                                              // +13B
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
// The sync state of a generator.  src: PC_PDB_2019 (class name)
class hkbGeneratorSyncInfo {
public:
    // src: PC_PDB_2019 (bound name)
    hkbGeneratorSyncInfo();
    uint8_t pad00[0xa8];
};

// Extrapolates the pose of the from-generator during the transition.  src: PC_PDB_2019 (class name, field names and types of 0x141ed5510)
class hkbExtrapolatingTransitionEffect : public hkbBlendingTransitionEffect {
public:
    // src: PC_PDB_2019 0x141ed5430
    hkbExtrapolatingTransitionEffect(float duration, unsigned short flags, hkbBlendingTransitionEffect::EndMode endMode);

    hkbGeneratorSyncInfo m_fromGeneratorSyncInfo;          // +140
    hkbGeneratorPartitionInfo m_fromGeneratorPartitionInfo;  // +1E8
    hkQsTransformf m_worldFromModel;                       // +210
    hkQsTransformf m_motion;                               // +240
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_pose;           // +270
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_additivePose;   // +280
    hkArray<float, hkContainerHeapAllocator> m_boneWeights;             // +290
    float m_toGeneratorDuration;                           // +2A0
    hkBool m_isFromGeneratorActive;                        // +2A4
    hkBool m_gotPose;                                      // +2A5
    hkBool m_gotAdditivePose;                              // +2A6
};

// Makes an extrapolating blend of the given duration.
// src: PC_PDB_2019 0x141ed5430
hkbExtrapolatingTransitionEffect::hkbExtrapolatingTransitionEffect(float duration, unsigned short flags,
                                                                   hkbBlendingTransitionEffect::EndMode endMode) :
    hkbBlendingTransitionEffect(duration, flags, endMode), m_worldFromModel(hkQsTransformf::IDENTITY),
    m_motion(hkQsTransformf::ZERO), m_toGeneratorDuration(0.0f), m_isFromGeneratorActive(true), m_gotPose(false),
    m_gotAdditivePose(false)
{
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_ctor_float
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ed5510  Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffect.cpp:44
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbExtrapolatingTransitionEffect_ctor_2 {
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
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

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
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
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
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    void* m_syncInfo;                           // +78
    uint64_t pad80;
};
// A rotation.  src: modding community (Buffout 4 PDB)
class hkQuaternionf {
public:
    hkVector4f m_vec;
};
// A translation, rotation and scale.  src: modding community (Buffout 4 PDB)
class hkQsTransformf {
public:
    enum IdentityInitializer { IDENTITY };
    enum ZeroInitializer { ZERO };
    HK_FORCE_INLINE hkQsTransformf() {}
    HK_FORCE_INLINE hkQsTransformf(IdentityInitializer);
    HK_FORCE_INLINE hkQsTransformf(ZeroInitializer)
    {
        m_translation.m_quad = _mm_setzero_ps();
        m_rotation.m_vec.m_quad = _mm_setzero_ps();
        m_scale.m_quad = _mm_setzero_ps();
    }
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};
// Blend curve shapes.  src: PC_PDB_2019 (class name)
class hkbBlendCurveUtils {
public:
    enum BlendCurve { BLEND_CURVE_SMOOTH = 0, BLEND_CURVE_LINEAR = 1, BLEND_CURVE_LINEAR_TO_SMOOTH = 2, BLEND_CURVE_SMOOTH_TO_LINEAR = 3 };
};

// A generator that blends between two others during a transition.  src: PC_PDB_2019 (class name, field names and types)
class hkbTransitionEffect : public hkbGenerator {
public:
    enum SelfTransitionMode { SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC = 0, SELF_TRANSITION_MODE_CONTINUE = 1, SELF_TRANSITION_MODE_RESET = 2, SELF_TRANSITION_MODE_BLEND = 3 };
    enum EventMode { EVENT_MODE_DEFAULT = 0, EVENT_MODE_PROCESS_ALL = 1, EVENT_MODE_IGNORE_FROM_GENERATOR = 2, EVENT_MODE_IGNORE_TO_GENERATOR = 3 };
protected:
    // src: PC_PDB_2019 (bound name)
    hkbTransitionEffect(const hkbTransitionEffect& te);
public:
    hkEnum<SelfTransitionMode, signed char> m_selfTransitionMode;  // +88
    hkEnum<EventMode, signed char> m_eventMode;                    // +89
    hkEnum<EventMode, signed char> m_defaultEventMode;             // +8A
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;             // +90
    hkbGenerator* m_fromGenerator;                                 // +98
    hkbGenerator* m_toGenerator;                                   // +A0
};

// Blends from one generator to the other over a time.  src: PC_PDB_2019 (class name, field names and types)
class hkbBlendingTransitionEffect : public hkbTransitionEffect {
public:
    enum FlagBits { FLAG_NONE = 0, FLAG_IGNORE_FROM_WORLD_FROM_MODEL = 1, FLAG_SYNC = 2, FLAG_IGNORE_TO_WORLD_FROM_MODEL = 4 };
    enum EndMode { END_MODE_NONE = 0, END_MODE_TRANSITION_UNTIL_END_OF_FROM_GENERATOR = 1, END_MODE_CAP_DURATION_AT_END_OF_FROM_GENERATOR = 2 };

protected:
    // src: PC_PDB_2019 (bound name)
    hkbBlendingTransitionEffect(const hkbBlendingTransitionEffect& bte);
public:

    float m_duration;                                                        // +A8
    float m_toGeneratorStartTimeFraction;                                    // +AC
    hkFlags<FlagBits, unsigned short> m_flags;                               // +B0
    hkEnum<EndMode, signed char> m_endMode;                                  // +B2
    hkEnum<hkbBlendCurveUtils::BlendCurve, signed char> m_blendCurve;        // +B3
    short m_alignmentBone;                                                   // +B4
    hkVector4f m_fromPos;                                                    // +C0
    hkQuaternionf m_fromRot;                                                 // +D0
    hkVector4f m_toPos;                                                      // +E0
    hkQuaternionf m_toRot;                                                   // +F0
    hkVector4f m_lastPos;                                                    // +100
    hkQuaternionf m_lastRot;                                                 // +110
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_characterPoseAtBeginningOfTransition;  // +120
    float m_timeRemaining;                                                   // +130
    float m_timeInTransition;                                                // +134
    hkEnum<SelfTransitionMode, signed char> m_toGeneratorSelfTranstitionMode;  // +138
    hkBool m_initializeCharacterPose;                                        // +139
    hkBool m_alignThisFrame;                                                 // +13A
    hkBool m_alignmentFinished;                                              // +13B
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
// The sync state of a generator.  src: PC_PDB_2019 (class name)
class hkbGeneratorSyncInfo {
public:
    // src: PC_PDB_2019 (bound name)
    hkbGeneratorSyncInfo();
    uint8_t pad00[0xa8];
};

// Extrapolates the pose of the from-generator during the transition.  src: PC_PDB_2019 (class name, field names and types of 0x141ed5510)
class hkbExtrapolatingTransitionEffect : public hkbBlendingTransitionEffect {
public:
    // src: PC_PDB_2019 0x141ed5510
    hkbExtrapolatingTransitionEffect(const hkbExtrapolatingTransitionEffect& ete);

    hkbGeneratorSyncInfo m_fromGeneratorSyncInfo;          // +140
    hkbGeneratorPartitionInfo m_fromGeneratorPartitionInfo;  // +1E8
    hkQsTransformf m_worldFromModel;                       // +210
    hkQsTransformf m_motion;                               // +240
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_pose;           // +270
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_additivePose;   // +280
    hkArray<float, hkContainerHeapAllocator> m_boneWeights;             // +290
    float m_toGeneratorDuration;                           // +2A0
    hkBool m_isFromGeneratorActive;                        // +2A4
    hkBool m_gotPose;                                      // +2A5
    hkBool m_gotAdditivePose;                              // +2A6
};

// src: PC_PDB_2019 0x141ed5510
hkbExtrapolatingTransitionEffect::hkbExtrapolatingTransitionEffect(const hkbExtrapolatingTransitionEffect& ete) :
    hkbBlendingTransitionEffect(ete), m_worldFromModel(hkQsTransformf::IDENTITY), m_motion(hkQsTransformf::ZERO),
    m_toGeneratorDuration(0.0f), m_isFromGeneratorActive(true), m_gotPose(false), m_gotAdditivePose(false)
{
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")
