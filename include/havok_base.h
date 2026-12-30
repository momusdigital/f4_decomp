// f4_havok_base.h: the Havok 2014.1 base types most Havok-using units need: hkBaseObject, hkReferencedObject (with
// its inline addReference/removeReference and class allocator), hkMemoryAllocator, hkLifoAllocator (for the router's
// layout), hkContainerHeapAllocator and hkMemoryRouter with its thread-local getter. Names, layouts, virtual order and
// inline bodies follow the hk2014_1_0_r1 SDK text, checked against matched sources that used private copies.
// Contributed by kylechoidev's f4decomp team.
//
// hkPlanarPrelude.h defines the same classes (the full SDK text, with the same public API) and is a superset. A unit
// that needs it includes it first; this header then only adds the declarations above the HK_MASKTOCMP_F test.
// Including this header before hkPlanarPrelude.h is a redefinition error (C2011).
//
// The router's thread-local slot (hkMemoryRouter::s_memoryRouter in the SDK) is read through its placeholder
// hkMemoryRouter_s_memoryRouter, because the static member's own name is not in the symbol map. Do not declare hkMemoryRouter_s_memoryRouter or
// TlsGetValue again in the unit.
#pragma once
#ifndef F4_HAVOK_BASE_H
#define F4_HAVOK_BASE_H

#include <stddef.h>
#include <intrin.h>

typedef unsigned int hkUint32;
typedef unsigned __int64 hk_size_t;
typedef unsigned __int64 hkUlong;
typedef signed __int64 hkLong;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter: the TLS slot holding the thread's router

#ifndef HK_MASKTOCMP_F   // hkPlanarPrelude.h (or a unit about to include it) already provides the classes below

class hkClass;

class hkMemoryAllocator
{
public:
    typedef void(__cdecl* MemoryWalkCallback)(void* start, hk_size_t size, bool allocated, int pool, void* param);

    struct MemoryStatistics
    {
        hkLong m_allocated;
        hkLong m_inUse;
        hkLong m_peakInUse;
        hkLong m_available;
        hkLong m_totalAvailable;
        hkLong m_largestBlock;
    };
    struct ExtendedInterface;

    virtual ~hkMemoryAllocator();                                                             // 00
    virtual void* blockAlloc(int numBytes) = 0;                                               // 08
    virtual void blockFree(void* p, int numBytes) = 0;                                        // 10
    virtual void* bufAlloc(int& reqNumBytesInOut);                                            // 18
    virtual void bufFree(void* p, int numBytes);                                              // 20
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);             // 28
    virtual void blockAllocBatch(void** ptrsOut, int numPtrs, int blockSize);                 // 30
    virtual void blockFreeBatch(void** ptrsIn, int numPtrs, int blockSize);                   // 38
    virtual void getMemoryStatistics(MemoryStatistics& u) const = 0;                          // 40
    virtual int getAllocatedSize(const void* obj, int nbytes) const = 0;                      // 48
    virtual void resetPeakMemoryStatistics() {}                                               // 50
    virtual ExtendedInterface* getExtendedInterface() { return 0; }                           // 58
};

class hkMemoryAllocator;
class hkLifoAllocator : public hkMemoryAllocator
{
public:
    hkLifoAllocator(int slabSize = 32 * 1024);
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
    virtual void getMemoryStatistics(MemoryStatistics& u) const {}
    virtual int getAllocatedSize(const void* obj, int nbytes) const { return nbytes; }

protected:
    class Implementation* m_impl;              // 08
    const int m_slabSize;                      // 10
    void* m_cur;                               // 18
    void* m_end;                               // 20
    void* m_firstNonLifoEnd;                   // 28
    void* m_cachedEmptySlab;                   // 30
    hkMemoryAllocator* m_slabAllocator;        // 38
    hkMemoryAllocator* m_largeAllocator;       // 40
    hkMemoryAllocator* m_internalAllocator;    // 48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void quit(hkMemoryAllocator **);
    void *fastBlockAlloc(int);
    void fastBlockFree(void *, int);
    void *allocateFromNewSlab(int);
    void slowBlockFree(void *, int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void init(hkMemoryAllocator *, hkMemoryAllocator *, hkMemoryAllocator *);
    void popNonLifoFrees();
    void insertNonLifoFree(void *, int);
};

class hkMemoryRouter
{
public:
    typedef hkLifoAllocator Stack;
    typedef hkMemoryAllocator Allocator;

    static inline hkMemoryRouter& __cdecl getInstance();
    static inline hkMemoryRouter* __cdecl getInstancePtr();

    inline Stack& stack() { return m_stack; }
    inline Allocator& temp() { return *m_temp; }
    inline Allocator& heap() { return *m_heap; }
    inline Allocator& debug() { return *m_debug; }
    inline Allocator& solver() { return *m_solver; }

protected:
    Stack m_stack;                 // 00
    Allocator* m_temp;             // 50
    Allocator* m_heap;             // 58
    Allocator* m_debug;            // 60
    Allocator* m_solver;           // 68
    void* m_userData;              // 70
    hkUint32 m_refObjLocalStore;   // 78

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void *alignedAlloc(hkMemoryAllocator &, int, int);
    static void alignedFree(hkMemoryAllocator &, void *);
    static void *easyAlloc(hkMemoryAllocator &, int);
    static void easyFree(hkMemoryAllocator &, void *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void replaceInstance(hkMemoryRouter *);
    void resetPeakMemoryStatistics();
    void setTemp(hkMemoryAllocator *);
    void setHeap(hkMemoryAllocator *);
    void setDebug(hkMemoryAllocator *);
    void setSolver(hkMemoryAllocator *);
    void *getUserData() const;
    void setUserData(void *);
    static unsigned __int64 getEasyAllocSize(hkMemoryAllocator &, const void *);
    static const void *getEasyAllocStartAddress(hkMemoryAllocator &, const void *);
};

// The container heap allocator. Its static instance (s_alloc in the SDK) is not in the symbol map; units declare it by
// its placeholder: extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
        virtual void* blockAlloc(int numBytes);
        virtual void blockFree(void* p, int numBytes);
        virtual void* bufAlloc(int& reqNumBytesInOut);
        virtual void bufFree(void* p, int numBytes);
        virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
        virtual void getMemoryStatistics(MemoryStatistics& u) const;
        virtual int getAllocatedSize(const void* obj, int nbytes) const;
    };

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hkMemoryAllocator &get(const void *);
};

inline hkMemoryRouter& __cdecl hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

inline hkMemoryRouter* __cdecl hkMemoryRouter::getInstancePtr()
{
    return static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkBaseObject
{
public:
    __forceinline virtual ~hkBaseObject() {}                // 00
    virtual void __first_virtual_table_function__() {}     // 08

protected:
    __forceinline hkBaseObject() {}

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};

class hkReferencedObject : public hkBaseObject
{
public:
    // src: PC_PDB_2019
    enum LockMode
    {
        LOCK_MODE_NONE,
        LOCK_MODE_AUTO,
        LOCK_MODE_MANUAL,
    };

    // HK_DECLARE_CLASS_ALLOCATOR: a size of 0xffff means "use the size the caller passes"
    __forceinline void* __cdecl operator new(hk_size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }
    __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(
            p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; }
    __forceinline void __cdecl operator delete(void*, void*) {}

    __forceinline hkReferencedObject() : m_memSizeAndRefCount(0xFFFF0001) {}
    virtual ~hkReferencedObject() {}   // 00

    __forceinline int getAllocatedSize() const { return getMemorySizeAndFlags() & 0x7FFF; }
    __forceinline int getReferenceCount() const { return (m_memSizeAndRefCount & 0xFFFF); }
    __forceinline int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    inline void addReference() const;
    inline void removeReference() const;

    static void __cdecl initializeLock();
    static void __cdecl deinitializeLock();

    virtual const hkClass* getClassType() const;   // 10

protected:
    virtual void deleteThisReferencedObject() const;   // 18

private:
    hkUint32 m_memSizeAndRefCount;   // 08: reference count in the low 16 bits, memory size and flags in the high 16

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    void setMemorySizeAndFlags(int);
    static void removeReferences(const hkReferencedObject **, int, int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void setLockMode(int);
    static int getLockMode();
    static void lockAll();
    static void unlockAll();
    static void lockInit(int);
};

// Atomically increments the reference count (objects with a memory size of 0 are not reference counted).
inline void hkReferencedObject::addReference() const
{
    if (getMemorySizeAndFlags() != 0) {
        hkUint32 volatile* addr = const_cast<hkUint32*>(&m_memSizeAndRefCount);
        hkUint32 oldVal, newVal;
        do {
            oldVal = *addr;
            newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) + 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(reinterpret_cast<long volatile*>(addr), (long)newVal, (long)oldVal) !=
                 (long)oldVal);
    }
}

// Atomically decrements the reference count and deletes the object when it reaches zero.
inline void hkReferencedObject::removeReference() const
{
    if (getMemorySizeAndFlags() != 0) {
        hkUint32 volatile* addr = const_cast<hkUint32*>(&m_memSizeAndRefCount);
        hkUint32 oldVal, newVal;
        do {
            oldVal = *addr;
            newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(reinterpret_cast<long volatile*>(addr), (long)newVal, (long)oldVal) !=
                 (long)oldVal);
        if ((newVal & 0xFFFF) == 0) {
            deleteThisReferencedObject();
        }
    }
}

#endif   // HK_MASKTOCMP_F
#endif   // F4_HAVOK_BASE_H
