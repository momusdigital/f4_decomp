// Functions of Havok/physics/physics/dynamics/material/hknpMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hknpCollisionTypes.h"
#include "types/hknpSurfaceVelocity.h"

// @f4 0x1414b0880  Havok/physics/physics/dynamics/material/hknpMaterial.cpp:14
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpMaterial_ctor {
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

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = bufAlloc(n);
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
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
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr& operator=(const char* s);
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};



// Fills n bytes at dst with c.  The game's copy of Havok's hkString::memSet (src: modding community, Buffout 4
// PDB); the shared symbol map does not bind that name, so it is called through its address placeholder.
void hkString_memSet(void* dst, const int c, int n);
// A float in half precision: the top 16 bits of a float.  src: modding community (Havok headers)
class hkHalf {
public:
    // Keeps the top 16 bits; when ROUND is set, scales up by one part in 256 first so the cut rounds.  src: modding community (Havok headers)
    template <bool ROUND>
    HK_FORCE_INLINE void setReal(float r)
    {
        union {
            float f;
            int i;
        } u;
        if (ROUND) {
            u.f = r * (1.0f + 1.0f / 256.0f);
        } else {
            u.f = r;
        }
        m_value = (short)(u.i >> 16);
    }
    HK_FORCE_INLINE hkHalf& operator=(const float& r)
    {
        setReal<false>(r);
        return *this;
    }
    // Sets 1.0.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setOne() { m_value = 0x3f80; }
    short m_value;
};
// A positive float packed into 8 bits.  src: modding community (Buffout 4 PDB)
class hkUFloat8 {
public:
    // src: PC_PDB_2019 (bound name)
    hkUFloat8& operator=(const float& fv);
    unsigned char m_value;
};
// How a body's surface behaves in contacts.  src: PC_PDB_2019 0x1414b0880 (class, fields)
class hknpMaterial {
public:
    // What kind of trigger a material makes.  src: PC_PDB_2019 (type name); values src: the preset names
    enum TriggerType {
        TRIGGER_TYPE_NONE,
        TRIGGER_TYPE_BROAD_PHASE,
        TRIGGER_TYPE_NARROW_PHASE,
        TRIGGER_TYPE_CONTACT_SOLVER
    };
    // How two materials' values combine.  src: PC_PDB_2019 (type name); values src: modding community (Havok
    // headers)
    enum CombinePolicy {
        COMBINE_GEOMETRIC_MEAN,
        COMBINE_MIN,
        COMBINE_MAX,
        COMBINE_ARITHMETIC_MEAN
    };
    // How a body's mass changes in contacts.  src: PC_PDB_2019 (type name); values src: reasoned
    enum MassChangerCategory {
        MASS_CHANGER_IGNORE
    };
    // src: PC_PDB_2019 (bound name)
    hknpMaterial();

    hkStringPtr m_name;                                                          // +00
    unsigned int m_isExclusive;                                                  // +08
    hknpCollisionFlags m_flags;                                                  // +0C
    hkEnum<TriggerType, unsigned char> m_triggerType;                            // +10
    hkUFloat8 m_triggerManifoldTolerance;                                        // +11
    hkHalf m_dynamicFriction;                                                    // +12
    hkHalf m_staticFriction;                                                     // +14
    hkHalf m_restitution;                                                        // +16
    hkEnum<CombinePolicy, unsigned char> m_frictionCombinePolicy;                // +18
    hkEnum<CombinePolicy, unsigned char> m_restitutionCombinePolicy;             // +19
    hkHalf m_weldingTolerance;                                                   // +1A
    float m_maxContactImpulse;                                                   // +1C
    float m_fractionOfClippedImpulseToApply;                                     // +20
    hkEnum<MassChangerCategory, unsigned char> m_massChangerCategory;            // +24
    hkHalf m_massChangerHeavyObjectFactor;                                       // +26
    hkHalf m_softContactForceFactor;                                             // +28
    hkHalf m_softContactDampFactor;                                              // +2A
    hkUFloat8 m_softContactSeperationVelocity;                                   // +2C
    hknpSurfaceVelocity* m_surfaceVelocity;                                      // +30
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;             // +38
    unsigned __int64 m_userData;                                                 // +40
    hkBool m_isShared;                                                           // +48
};

// Clears the material, then sets the default friction, combining, welding and impulse values.
// src: PC_PDB_2019 0x1414b0880
hknpMaterial::hknpMaterial()
{
    hkString_memSet(this, 0, sizeof(hknpMaterial));
    m_triggerType = TRIGGER_TYPE_NONE;
    m_triggerManifoldTolerance = 3.40282e+38f;
    m_dynamicFriction.setReal<true>(0.5f);
    m_staticFriction.setReal<true>(0.5f);
    m_frictionCombinePolicy = COMBINE_MIN;
    m_restitutionCombinePolicy = COMBINE_MAX;
    m_maxContactImpulse = 3.40282e+38f;
    m_fractionOfClippedImpulseToApply = 1.0f;
    m_massChangerCategory = MASS_CHANGER_IGNORE;
    m_weldingTolerance = 0.05f;
    m_massChangerHeavyObjectFactor.setOne();
    m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance = 5.0f;
}
}   // namespace ns_hknpMaterial_ctor
#pragma pop_macro("HK_FORCE_INLINE")
