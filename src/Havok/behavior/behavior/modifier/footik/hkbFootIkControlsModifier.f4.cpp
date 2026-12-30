// Functions of Havok/behavior/behavior/modifier/footik/hkbFootIkControlsModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbEventPayload.h"

// @f4 0x141ed7690  Havok/behavior/behavior/modifier/footik/hkbFootIkControlsModifier.cpp:25
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbFootIkControlsModifier_ctor {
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
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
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
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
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
    HK_FORCE_INLINE void setZero() { m_quad = _mm_setzero_ps(); }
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
    // Resizes the array: destroys the elements past n, default-constructs the new ones.  src: reasoned
    HK_FORCE_INLINE void setSize(int n)
    {
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        destruct(m_data + n, m_size - n);
        construct(m_data + m_size, n - m_size);
        m_size = n;
    }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    static HK_FORCE_INLINE void construct(T* p, int n)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T();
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
// A rotation.  src: modding community (Buffout 4 PDB)
class hkQuaternionf {
public:
    hkVector4f m_vec;
};
class hkbEventPayload : public hkReferencedObject {
};
// The id of an event: Havok's event base.  src: modding community (Buffout 4 PDB)
class hkbEventBase {
public:
    HK_FORCE_INLINE hkbEventBase() : m_id(-1) {}
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};
// An event with its payload.  src: modding community (Buffout 4 PDB)
class hkbEventProperty : public hkbEventBase {
};
// A vector constant of Havok's (an entry of its constant table).  src: reasoned
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;
extern const hkVector4f g_vectorfConstants_32_m128_f32_0;

// Havok's copy of a block whose size and alignment are known.  src: modding community (Havok headers)
namespace hkMemUtil {
    template <int SIZE, int ALIGNMENT>
    HK_FORCE_INLINE void memCpyOneAligned(void* dst, const void* src)
    {
        const __m128* s = static_cast<const __m128*>(src);
        __m128* d = static_cast<__m128*>(dst);
        for (int i = 0; i < SIZE / 16; ++i)
            d[i] = s[i];
    }
}

// The gains of the foot inverse kinematics.  src: modding community (Havok reflection)
struct hkbFootIkGains {
    HK_FORCE_INLINE hkbFootIkGains() :
        m_onOffGain(0.2f), m_groundAscendingGain(1.0f), m_groundDescendingGain(1.0f), m_footPlantedGain(1.0f),
        m_footRaisedGain(1.0f), m_footLockingGain(1.0f), m_worldFromModelFeedbackGain(0.0f),
        m_errorUpDownBias(1.0f), m_alignWorldFromModelGain(0.0f), m_hipOrientationGain(0.0f),
        m_maxKneeAngleDifference(0.0f), m_ankleOrientationGain(0.5f) {}
    float m_onOffGain;
    float m_groundAscendingGain;
    float m_groundDescendingGain;
    float m_footPlantedGain;
    float m_footRaisedGain;
    float m_footLockingGain;
    float m_worldFromModelFeedbackGain;
    float m_errorUpDownBias;
    float m_alignWorldFromModelGain;
    float m_hipOrientationGain;
    float m_maxKneeAngleDifference;
    float m_ankleOrientationGain;
};
// The controls of the foot inverse kinematics.  src: modding community (Havok reflection)
struct __declspec(align(16)) hkbFootIkControlData {
    hkbFootIkGains m_gains;
    // The rest of the controls.  src: reasoned
    float m_reserved[8];
    HK_FORCE_INLINE void operator=(const hkbFootIkControlData& d)
    {
        hkMemUtil::memCpyOneAligned<sizeof(hkbFootIkControlData), 16>(this, &d);
    }
};

// Sets the foot inverse-kinematics controls.  src: PC_PDB_2019 (class name, field names and types)
class hkbFootIkControlsModifier : public hkbModifier {
public:
    // The state of one leg.  src: modding community (Havok reflection)
    struct Leg {
        HK_FORCE_INLINE Leg() : m_groundPosition(g_vectorfConstants_2_m128_f32_0), m_verticalError(0.0f), m_hitSomething(false),
                                m_isPlantedMS(false), m_enabled(true) {}
        hkVector4f m_groundPosition;
        hkbEventProperty m_ungroundedEvent;
        float m_verticalError;
        hkBool m_hitSomething;
        hkBool m_isPlantedMS;
        hkBool m_enabled;
    };

    // src: PC_PDB_2019 0x141ed7690
    hkbFootIkControlsModifier(const hkbFootIkControlsModifier& mod);

    hkbFootIkControlData m_controlData;                 // +60
    hkArray<Leg, hkContainerHeapAllocator> m_legs;      // +B0
    hkVector4f m_errorOutTranslation;                   // +C0
    hkQuaternionf m_alignWithGroundRotation;            // +D0
};

// Copies the controls and the legs' events; the legs' ground state starts fresh.  src: PC_PDB_2019 0x141ed7690
hkbFootIkControlsModifier::hkbFootIkControlsModifier(const hkbFootIkControlsModifier& mod) : hkbModifier(mod)
{
    m_alignWithGroundRotation.m_vec = g_vectorfConstants_32_m128_f32_0;
    m_controlData = mod.m_controlData;
    int numLegs = mod.m_legs.getSize();
    m_legs.setSize(numLegs);
    for (int i = 0; i < numLegs; i++) {
        const Leg& srcLeg = mod.m_legs[i];
        m_legs[i].m_groundPosition.setZero();
        hkbEventProperty& ungroundedEvent = m_legs[i].m_ungroundedEvent;
        ungroundedEvent.m_id = srcLeg.m_ungroundedEvent.m_id;
        ungroundedEvent.m_payload = srcLeg.m_ungroundedEvent.m_payload.val();
        m_legs[i].m_verticalError = 0.0f;
        m_legs[i].m_hitSomething = false;
        m_legs[i].m_isPlantedMS = false;
        m_legs[i].m_enabled = srcLeg.m_enabled;
    }
}
}   // namespace ns_hkbFootIkControlsModifier_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ed79b0  Havok/behavior/behavior/modifier/footik/hkbFootIkControlsModifier.cpp:59
namespace ns_hkbFootIkControlsModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);



class hkbBehaviorGraph;

class hkbNode {
public:
    virtual ~hkbNode();
    virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const = 0;

    char m_bindableAndNode[0x48];
};

class hkbModifier : public hkbNode {
public:
    char m_modifier[0x10];
};

class hkbFootIkControlsModifier : public hkbModifier {
public:
    void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
    void operator delete(void* p);

    virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const;

protected:
    hkbFootIkControlsModifier(const hkbFootIkControlsModifier& mod);

    char m_controlData[0x50];
    char m_legs[0x10];
    float m_errorOutTranslation[4];
    float m_alignWithGroundRotation[4];
};

// src: PC_PDB_2019 0x141ed79b0
hkbNode* hkbFootIkControlsModifier::cloneNode(hkbBehaviorGraph& rootBehavior) const
{
    return new hkbFootIkControlsModifier(*this);
}
}   // namespace ns_hkbFootIkControlsModifier_cloneNode

// @f4 0x141ed7f20
namespace ns_hkbFootIkControlsModifier_dtor {
// src: PC_PDB_2019 0x141ed7f20 (hkbFootIkControlsModifier::~hkbFootIkControlsModifier,
// Havok/Behavior/Behavior/Modifier/FootIk/hkbFootIkControlsModifier.cpp): the implicit destructor.

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes) throw();
};

// hkContainerHeapAllocator::s_alloc
class hkContainerHeapAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual ~hkContainerHeapAllocatorImpl();
};
extern hkContainerHeapAllocatorImpl hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};



// src: Havok (hkArrayUtil::destruct)
namespace hkArrayUtil
{
    template <class T>
    __forceinline void destruct(T* t, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            t[i].~T();
    }
}

// src: Havok (hkArray layout and flags)
template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    __forceinline ~hkArray() { clearAndDeallocate(); }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    __forceinline void releaseMemory()
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    }

    __forceinline void clearAndDeallocate()
    {
        clear();
        releaseMemory();
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (hkVector4f / hkQuaternionf)
class hkVector4f
{
public:
    __m128 m_quad;
};



// src: Havok (hkbEventProperty)
class hkbEventProperty
{
public:
    int m_id;                            // 00
    hkRefPtr<hkbEventPayload> m_payload; // 08
};

// src: Havok (hkbNode, 0x58 bytes)
class hkbNode
{
public:
    virtual ~hkbNode();

    char data08[0x58 - 0x08];
};

// src: Havok (hkbModifier)
class hkbModifier : public hkbNode
{
public:
    bool m_enable;                       // 58
};

// src: Havok (hkbFootIkControlData, reduced)
class hkbFootIkControlData
{
public:
    hkVector4f m_gains[5];               // 00 hkbFootIkGains
};

// src: PC_PDB_2019 (hkbFootIkControlsModifier)
class __declspec(novtable) hkbFootIkControlsModifier : public hkbModifier
{
public:
    // src: Havok (hkbFootIkControlsModifier::Leg, 0x30 bytes)
    struct Leg
    {
        hkVector4f m_groundPosition;            // 00
        hkbEventProperty m_ungroundedEvent;     // 10
        float m_verticalError;                  // 20
        bool m_hitSomething;                    // 24
        bool m_isPlantedMS;                     // 25
    };

    virtual ~hkbFootIkControlsModifier();

    hkbFootIkControlData m_controlData;                     // 60
    hkArray<Leg, hkContainerHeapAllocator> m_legs;          // b0
    hkVector4f m_errorOutTranslation;                       // c0
    hkQuaternionf m_alignWithGroundRotation;                // d0
};

// src: PC_PDB_2019 0x141ed7f20
hkbFootIkControlsModifier::~hkbFootIkControlsModifier()
{
}
}   // namespace ns_hkbFootIkControlsModifier_dtor
