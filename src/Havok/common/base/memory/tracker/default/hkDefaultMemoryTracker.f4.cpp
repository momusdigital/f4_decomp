// Functions of Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "shared/hkStringMapOperations.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "shared/hkDefaultMemoryTrackerAllocator.h"
#include "havok_base.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/hkFreeList.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hknpCollisionTypes.h"

// @f4 0x141ac3750  Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker.cpp:270
namespace ns_hkDefaultMemoryTracker_addTypeDefinition {
// Windows critical section (the kit has no windows.h)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
    inline void enter()
    {
        EnterCriticalSection(&m_section);
    }
    inline void leave()
    {
        LeaveCriticalSection(&m_section);
    }

protected:
    _RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSectionLock
{
public:
    inline hkCriticalSectionLock(hkCriticalSection* section)
    {
        m_section = section;
        section->enter();
    }
    inline ~hkCriticalSectionLock()
    {
        m_section->leave();
    }

protected:
    hkCriticalSection* m_section;
};



template <typename Operations, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap
{
public:
    void insert(hkUlong key, hkUlong val);

protected:
    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    __forceinline void insert(const char* key, V val)
    {
        m_map.insert(hkUlong(key), hkUlong(val));
    }

protected:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkMemoryTracker.h
class hkMemoryTracker
{
public:
    struct TypeDefinition
    {
        const char* m_typeName;
        const char* m_library;
        hkUint16 m_size;
        hkUint8 m_alignment;
        hkUint8 m_type;
    };

    virtual void onNewReferencedObject(const char* typeName, hk_size_t size, void* ptr) = 0;
    virtual void onDeleteReferencedObject(void* ptr) = 0;
    virtual void onNewObject(const char* typeName, hk_size_t size, void* ptr) = 0;
    virtual void onDeleteObject(void* ptr) = 0;
    virtual void onNewRaw(const char* name, hk_size_t size, void* ptr) = 0;
    virtual void onDeleteRaw(void* ptr) = 0;
    virtual void addTypeDefinition(const TypeDefinition& def) = 0;
    virtual void clearTypeDefinitions() = 0;
    virtual const TypeDefinition* findTypeDefinition(const char* name) = 0;
    virtual const hkClass* getClassType() const { return 0; }
    virtual hk_size_t getTypeDefinitions(const TypeDefinition** typeDefinitions) = 0;
    virtual ~hkMemoryTracker() {}
};


class hkDefaultMemoryTracker : public hkMemoryTracker
{
public:
    struct ClassAlloc
    {
        const char* m_typeName;
        hk_size_t m_size;
        void* m_ptr;
        int m_flags;
    };
    typedef hkPointerMap<void*, ClassAlloc*, hkDefaultMemoryTrackerAllocator> ClassAllocMapType;
    typedef hkPointerMap<void*, int, hkDefaultMemoryTrackerAllocator> DeletedMap;
    typedef hkPointerMap<void*, ClassAlloc*, hkDefaultMemoryTrackerAllocator> CreatedMap;

    virtual void onNewReferencedObject(const char* typeName, hk_size_t size, void* ptr);
    virtual void onDeleteReferencedObject(void* ptr);
    virtual void onNewObject(const char* typeName, hk_size_t size, void* ptr);
    virtual void onDeleteObject(void* ptr);
    virtual void onNewRaw(const char* name, hk_size_t size, void* ptr);
    virtual void onDeleteRaw(void* ptr);
    virtual void addTypeDefinition(const TypeDefinition& def);
    virtual void clearTypeDefinitions();
    virtual const TypeDefinition* findTypeDefinition(const char* name);
    virtual hk_size_t getTypeDefinitions(const TypeDefinition** typeDefinitions);

protected:
    typedef hkStringMap<const TypeDefinition*, hkDefaultMemoryTrackerAllocator> NameTypeMap;

    hkBool m_trackingEnabled;
    DeletedMap m_deletedMap;
    CreatedMap m_createdMap;
    hkFreeList m_classAllocFreeList;
    ClassAllocMapType m_classAllocMap;
    NameTypeMap m_nameTypeMap;
    const ClassAlloc* m_assertOnRemove;
    mutable hkCriticalSection m_criticalSection;
};

// src: PC_PDB_2019 0x141ac3750
void hkDefaultMemoryTracker::addTypeDefinition(const TypeDefinition& defIn)
{
    hkCriticalSectionLock lock(&m_criticalSection);
    if (!findTypeDefinition(defIn.m_typeName))
    {
        m_nameTypeMap.insert(defIn.m_typeName, &defIn);
    }
}
}   // namespace ns_hkDefaultMemoryTracker_addTypeDefinition

// @f4 0x141ac3a40  Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker.cpp:66
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkDefaultMemoryTracker_ctor {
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
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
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



// The allocator the memory tracker's own maps use.  src: PC_PDB_2019 (type name)
// A hash map that keeps each key's hash.  src: PC_PDB_2019 (type name); fields not needed here
template <class OPS, class Allocator>
class hkCachedHashMap {
public:
    // src: PC_PDB_2019 (bound name)
    hkCachedHashMap(OPS ops = OPS());
    unsigned char pad00[0x18];
};
// A map from strings to values.  src: PC_PDB_2019 (type name)
template <class V, class Allocator>
class hkStringMap {
public:
    HK_FORCE_INLINE hkStringMap() {}
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};
// Blocks of equal-sized elements handed out from a list.  src: modding community (Buffout 4 PDB); fields not needed
// here
class hkFreeList {
public:
    // src: PC_PDB_2019 (bound name)
    hkFreeList(size_t elementSize, size_t alignment, size_t blockSize, hkMemoryAllocator* elementAllocator, hkMemoryAllocator* blockAllocator);
    unsigned char pad00[0x70];
};
// A lock for code that only one thread may run at a time.  src: modding community (Buffout 4 PDB); fields not needed
// here
class hkCriticalSection {
public:
    // src: PC_PDB_2019 (bound name)
    hkCriticalSection(int spinCount = 0);
    unsigned char pad00[0x28];
};
// Watches the creation and deletion of Havok objects.  src: modding community (Buffout 4 PDB)
class hkMemoryTracker {
public:
    // The size, alignment and members of a type.  src: PC_PDB_2019 (type name); fields not needed here
    struct TypeDefinition {
        unsigned char pad00[0x18];
    };
    HK_FORCE_INLINE hkMemoryTracker() {}
    HK_FORCE_INLINE virtual ~hkMemoryTracker() {}
    virtual void onNewObject(const char* typeName, size_t size, void* ptr) = 0;
    virtual void onDeleteReferencedObject(void* ptr) = 0;
    virtual void onDeleteObject(void* ptr) = 0;
    virtual void onDeleteRaw(void* ptr) = 0;
    virtual void addTypeDefinition(const TypeDefinition& def) = 0;
};
// The types the tracker knows from the start.  src: reasoned; the symbol map does not name this table
extern const hkMemoryTracker::TypeDefinition s_defaultTypes[27];
// The memory tracker Havok uses unless the program gives another.  src: PC_PDB_2019 0x141ac3a40 (class, fields)
class hkDefaultMemoryTracker : public hkMemoryTracker {
public:
    // One tracked object.  src: PC_PDB_2019 (type name); fields src: reasoned
    struct ClassAlloc {
        const char* m_typeName;
        size_t m_size;
        void* m_ptr;
        int m_flags;
    };
    // src: PC_PDB_2019 (bound name)
    hkDefaultMemoryTracker(hkMemoryAllocator* allocator);
    // src: PC_PDB_2019 (bound names)
    virtual void onNewObject(const char* typeName, size_t size, void* ptr);
    virtual void onDeleteReferencedObject(void* ptr);
    virtual void onDeleteObject(void* ptr);
    virtual void onDeleteRaw(void* ptr);
    virtual void addTypeDefinition(const TypeDefinition& def);

    hkBool m_trackingEnabled;                                                             // +08
    hkPointerMap<void*, int, hkDefaultMemoryTrackerAllocator> m_deletedMap;               // +10
    hkPointerMap<void*, ClassAlloc*, hkDefaultMemoryTrackerAllocator> m_createdMap;       // +20
    hkFreeList m_classAllocFreeList;                                                      // +30
    hkPointerMap<void*, ClassAlloc*, hkDefaultMemoryTrackerAllocator> m_classAllocMap;    // +A0
    hkStringMap<const TypeDefinition*, hkDefaultMemoryTrackerAllocator> m_nameTypeMap;    // +B0
    const ClassAlloc* m_assertOnRemove;                                                   // +C8
    hkCriticalSection m_criticalSection;                                                  // +D0
};

// Sets up the maps and the free list of tracked objects, then adds the built-in types.  src: PC_PDB_2019 0x141ac3a40
hkDefaultMemoryTracker::hkDefaultMemoryTracker(hkMemoryAllocator* allocator)
    : m_classAllocFreeList(sizeof(ClassAlloc), 8, 4096, allocator, 0), m_criticalSection(0)
{
    for (int i = 0; i < 27; i++) {
        hkDefaultMemoryTracker::addTypeDefinition(s_defaultTypes[i]);
    }
    m_assertOnRemove = 0;
    m_trackingEnabled = false;
}
}   // namespace ns_hkDefaultMemoryTracker_ctor
#pragma pop_macro("HK_FORCE_INLINE")
