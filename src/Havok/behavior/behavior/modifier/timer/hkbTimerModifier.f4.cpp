// Functions of Havok/behavior/behavior/modifier/timer/hkbTimerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbEventPayload.h"

// @f4 0x141ef6000  Havok/behavior/behavior/modifier/timer/hkbTimerModifier.cpp:28
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbTimerModifier_ctor_2 {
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
    virtual void deleteThisReferencedObject() const;

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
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
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<bool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkBool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<signed char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkQsTransformf> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkVector4f> { typedef hkTypeIsPod type; };


// An event with its payload.  src: modding community (Buffout 4 PDB)
class hkbEventBase {
public:
    HK_FORCE_INLINE hkbEventBase(int id) { m_id = id; }
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};
// An event as stored in a behavior file.  src: modding community (Buffout 4 PDB)
class hkbEventProperty : public hkbEventBase {
public:
    HK_FORCE_INLINE hkbEventProperty(const hkbEventProperty& other) : hkbEventBase(other.m_id) { m_payload = other.m_payload.val(); }
};

// Sends an event after a time.  src: PC_PDB_2019 (class name)
class hkbTimerModifier : public hkbModifier {
public:
    // src: PC_PDB_2019 0x141ef6000
    hkbTimerModifier(const hkbTimerModifier& mod);

    float m_alarmTimeSeconds;          // +58
    hkbEventProperty m_alarmEvent;     // +60
    float m_secondsElapsed;            // +70
};

// src: PC_PDB_2019 0x141ef6000
hkbTimerModifier::hkbTimerModifier(const hkbTimerModifier& that) :
    hkbModifier(that), m_alarmTimeSeconds(that.m_alarmTimeSeconds), m_alarmEvent(that.m_alarmEvent), m_secondsElapsed(0.0f)
{
}
}   // namespace ns_hkbTimerModifier_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ef6260
namespace ns_hkbTimerModifier_dtor {


class hkbEventBase {
public:
    int m_id;
    hkbEventPayload* m_payload;

    ~hkbEventBase() {
        if (m_payload) {
            m_payload->removeReference();
        }
        m_payload = nullptr;
    }
};

class hkbEventProperty : public hkbEventBase {};

class hkbNode : public hkReferencedObject {
public:
    uint8_t m_pad10[0x48];
    virtual ~hkbNode();
};

class hkbModifier : public hkbNode {};

// src: PC_PDB_2019 0x141ef6260
class hkbTimerModifier : public hkbModifier {
public:
    float m_alarmTimeSeconds;
    hkbEventProperty m_alarmEvent;
    float m_secondsElapsed;
};

void forceEmitTimerModifierDtor(hkbTimerModifier* p) {
    p->hkbTimerModifier::~hkbTimerModifier();
}
}   // namespace ns_hkbTimerModifier_dtor
