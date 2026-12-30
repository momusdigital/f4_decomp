// Functions of Havok/common/serialize/data/native/hkDataObjectNative in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "shared/hkStringMapOperations.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "hkPlanarPrelude.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hknpCollisionTypes.h"
#include "types/hkClass.h"
#include "havok_base.h"
#include "types/hkClassNameRegistry.h"

// @f4 0x1417d8860  Havok/common/serialize/data/native/hkDataObjectNative.cpp:848
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkDataWorldNative_ctor {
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
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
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






// A hash map that caches the key hashes.  src: modding community (Buffout 4 PDB)
template <typename OPS, typename Allocator>
class hkCachedHashMap {
public:
    // src: PC_PDB_2019 (bound name)
    hkCachedHashMap(OPS ops = OPS());
    void* m_elem;       // +00
    int m_numElems;     // +08
    int m_hashMod;      // +0C
    unsigned char pad10[0x8];
};
// A map keyed by strings.  src: modding community (Havok headers)
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap {
public:
    HK_FORCE_INLINE hkStringMap() {}
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};
class hkClass;
class hkClassNameRegistry : public hkReferencedObject {
};
class hkVtableClassRegistry : public hkReferencedObject {
};
class hkTypeInfoRegistry : public hkReferencedObject {
};
class hkDataClassNative : public hkReferencedObject {
};
// The registries of the classes built into the program.  src: modding community (Buffout 4 PDB); slot order
// src: reasoned
class hkBuiltinTypeRegistry : public hkReferencedObject {
public:
    virtual hkTypeInfoRegistry* getTypeInfoRegistry();
    virtual hkClassNameRegistry* getClassNameRegistry();
    virtual hkVtableClassRegistry* getVtableClassRegistry();
};
// hkSingleton<hkBuiltinTypeRegistry>::s_instance.  src: reasoned (the instance the code reads)
extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;
// The types a data world knows.  src: modding community (Buffout 4 PDB); fields not needed here
class hkTypeManager {
public:
    // src: PC_PDB_2019 (bound name)
    hkTypeManager();
    // src: PC_PDB_2019 (bound name)
    virtual ~hkTypeManager();
    unsigned char pad08[0xf8];
};
// The base of data worlds.  src: modding community (Buffout 4 PDB)
class hkDataWorld : public hkReferencedObject {
};
// A data world over native objects.  src: PC_PDB_2019 0x1417d8860 (class, field names and types)
class hkDataWorldNative : public hkDataWorld {
public:
    // src: PC_PDB_2019 (bound name)
    hkDataWorldNative(hkBool accessSerializeIgnored);

    hkRefPtr<const hkClassNameRegistry> m_reg;                  // +10
    hkRefPtr<const hkVtableClassRegistry> m_vtable;             // +18
    hkRefPtr<const hkTypeInfoRegistry> m_infoReg;               // +20
    hkStringMap<hkDataClassNative*> m_classes;                  // +28
    hkVariant m_contents;                                       // +40
    hkBool m_accessSerializeIgnored;                            // +50
    hkTypeManager m_typeManager;                                // +58
    hkArray<unsigned char> m_buffer;                            // +158
};

// Starts empty and takes the built-in registries.  src: PC_PDB_2019 0x1417d8860
hkDataWorldNative::hkDataWorldNative(hkBool accessSerializeIgnored) : m_accessSerializeIgnored(accessSerializeIgnored)
{
    m_contents.m_class = 0;
    m_contents.m_object = 0;
    m_vtable = hkSingleton_hkBuiltinTypeRegistry_s_instance->getVtableClassRegistry();
    m_reg = hkSingleton_hkBuiltinTypeRegistry_s_instance->getClassNameRegistry();
    m_infoReg = hkSingleton_hkBuiltinTypeRegistry_s_instance->getTypeInfoRegistry();
}
}   // namespace ns_hkDataWorldNative_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1417d8a60  Havok/common/serialize/data/native/hkDataObjectNative.cpp:857
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkDataWorldNative_dtor {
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
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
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
    hkMemoryAllocator& heap() { return *m_heap; }
    // src: PC_PDB_2019 (bound name)
    static void easyFree(hkMemoryAllocator& b, void* p);
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Frees a block from the thread's heap.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE void hkDeallocate(T* p)
{
    hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), p);
}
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



// The opaque iterator type of Havok's hash maps.  src: modding community (Havok headers)
class Dummy;

// A hash map that caches the key hashes.  src: modding community (Buffout 4 PDB)
template <typename OPS, typename Allocator>
class hkCachedHashMap {
public:
    typedef Dummy* Iterator;
    // src: PC_PDB_2019 (bound name)
    ~hkCachedHashMap();
    // src: PC_PDB_2019 (bound name)
    Iterator getIterator() const;
    // src: PC_PDB_2019 (bound name)
    unsigned __int64 getValue(Iterator it) const;
    // src: PC_PDB_2019 (bound name)
    Iterator getNext(Iterator it) const;
    // src: PC_PDB_2019 (bound name)
    hkBool isValid(Iterator it) const;
    void* m_elem;       // +00
    int m_numElems;     // +08
    int m_hashMod;      // +0C
    unsigned char pad10[0x8];
};
// A map keyed by strings.  src: modding community (Havok headers)
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap {
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;
    HK_FORCE_INLINE Iterator getIterator() const { return m_map.getIterator(); }
    HK_FORCE_INLINE V getValue(Iterator it) const { return (V)m_map.getValue(it); }
    HK_FORCE_INLINE Iterator getNext(Iterator it) const { return m_map.getNext(it); }
    HK_FORCE_INLINE hkBool isValid(Iterator it) const { return m_map.isValid(it); }
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};
class hkVtableClassRegistry : public hkReferencedObject {
};
class hkTypeInfoRegistry : public hkReferencedObject {
};
// The class wrappers a native data world hands out.  src: modding community (Buffout 4 PDB)
class hkDataClassNative : public hkReferencedObject {
};
// The types a data world knows.  src: modding community (Buffout 4 PDB)
class hkTypeManager {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hkTypeManager();
    unsigned char pad08[0xf8];
};
// A world of serializable data.  src: modding community (Buffout 4 PDB)
class hkDataWorld : public hkReferencedObject {
};

// A data world over native objects.  src: PC_PDB_2019 (class name, field names and types of 0x1417d8a60)
class hkDataWorldNative : public hkDataWorld {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hkDataWorldNative();

    hkRefPtr<const hkClassNameRegistry> m_reg;                  // +10
    hkRefPtr<const hkVtableClassRegistry> m_vtable;             // +18
    hkRefPtr<const hkTypeInfoRegistry> m_infoReg;               // +20
    hkStringMap<hkDataClassNative*> m_classes;                  // +28
    hkVariant m_contents;                                       // +40
    hkBool m_accessSerializeIgnored;                            // +50
    hkTypeManager m_typeManager;                                // +58
    hkArray<unsigned char> m_buffer;                            // +158
};

// Deletes the class wrappers it made.  src: PC_PDB_2019 0x1417d8a60
hkDataWorldNative::~hkDataWorldNative()
{
    for (hkStringMap<hkDataClassNative*>::Iterator it = m_classes.getIterator(); m_classes.isValid(it); it = m_classes.getNext(it)) {
        delete m_classes.getValue(it);
    }
}
}   // namespace ns_hkDataWorldNative_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1417d9680  Havok/common/serialize/data/native/hkDataObjectNative.cpp:465
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkDataObjectNative_dtor {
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

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;






// Reads and writes the members of an object through its class.  src: modding community (Buffout 4 PDB)
class hkClassAccessor {
public:
    void* getAddress() const { return m_variant.m_object; }
    hkVariant m_variant;
};
// The base of counted data-world objects.  src: modding community (Buffout 4 PDB); field src: reasoned
class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted() {}
    int m_count;
};
// The base of data-world objects.  src: modding community (Buffout 4 PDB)
class hkDataObjectImpl : public hkDataRefCounted {
};
class hkDataWorldNative;
// A data-world view of a native object.  src: PC_PDB_2019 0x1417d9680 (class, field names and types)
class hkDataObjectNative : public hkDataObjectImpl {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hkDataObjectNative();

    hkClassAccessor m_object;         // +10
    hkDataWorldNative* m_world;       // +20
    hkBool m_hasOwnedRef;             // +28
};

// Releases the object when this view holds a reference to it.  src: PC_PDB_2019 0x1417d9680
hkDataObjectNative::~hkDataObjectNative()
{
    if (m_hasOwnedRef) {
        static_cast<hkReferencedObject*>(m_object.getAddress())->removeReference();
    }
}
}   // namespace ns_hkDataObjectNative_dtor
#pragma pop_macro("HK_FORCE_INLINE")
