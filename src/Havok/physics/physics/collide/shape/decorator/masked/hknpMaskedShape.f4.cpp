// Functions of Havok/physics/physics/collide/shape/decorator/masked/hknpMaskedShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "shared/hknpSparseCompactMap.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e143a0  Havok/physics/physics/collide/shape/decorator/masked/hknpMaskedShape.cpp:55
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpMaskedShape_dtor {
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

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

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

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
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
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};


template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};



// A list of callbacks.  src: modding community (Buffout 4 PDB)
class hkSignal {
public:
    HK_FORCE_INLINE ~hkSignal() { destroy(); }
    // src: PC_PDB_2019 (bound name)
    void destroy();
    void* m_slots;
};
// A signal whose callbacks take no arguments.  src: modding community (Buffout 4 PDB)
class hkSignal0 : public hkSignal {
public:
    // src: PC_PDB_2019 (bound name)
    void fire();
};
// A signal whose callbacks take one argument.  src: modding community (Buffout 4 PDB)
template <class P0>
class hkSignal1 : public hkSignal {
};
// The base of every physics shape.  src: modding community (Buffout 4 PDB)
class hknpShape : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpShape();
    unsigned char pad10[0x20];
};
// The signals a shape fires when it changes.  src: PC_PDB_2019 (class name); field names src: reasoned
struct hknpShapeSignals {
    hkSignal1<const hknpShape*> m_shapeMutated;    // +00
    hkSignal0 m_shapeDestroyed;                    // +08
};
// A shape that wraps another shape.  src: modding community (Buffout 4 PDB)
class hknpDecoratorShape : public hknpShape {
public:
    const hknpShape* m_coreShape;    // +30
    int m_coreShapeSize;             // +38
};
// A set of enabled shape keys.  src: modding community (Buffout 4 PDB)
class hknpShapeKeyMask {
public:
    virtual ~hknpShapeKeyMask();
};
// A shape with some of its keys turned off.  src: PC_PDB_2019 0x141e143a0 (class, field names and types)
class hknpMaskedShape : public hknpDecoratorShape {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpMaskedShape();

    // Gives the mask the shape's interface.  src: PC_PDB_2019 (class name); field src: reasoned
    class MaskWrapper : public hkBaseObject {
    public:
        hknpMaskedShape* m_maskedShape;
    };

    hknpShapeKeyMask* m_mask;               // +40
    MaskWrapper m_maskWrapper;              // +48
    hknpShapeSignals m_mutationSignals;     // +58
    int m_maskSize;                         // +68
};

// Tells the listeners the shape is going away, deletes an owned mask and releases the wrapped shape.
// src: PC_PDB_2019 0x141e143a0
hknpMaskedShape::~hknpMaskedShape()
{
    m_mutationSignals.m_shapeDestroyed.fire();
    if (m_mask && m_memSize != 0) {
        delete m_mask;
        m_mask = 0;
    }
    m_coreShape->removeReference();
}
}   // namespace ns_hknpMaskedShape_dtor
#pragma pop_macro("HK_FORCE_INLINE")
