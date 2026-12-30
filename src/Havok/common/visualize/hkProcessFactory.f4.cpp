// Functions of Havok/common/visualize/hkProcessFactory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"

// @f4 0x1419d0d90  Havok/common/visualize/hkProcessFactory.cpp:15
namespace ns_hkProcessFactory_ctor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index



class hkCriticalSection
{
public:
    hkCriticalSection(int spinCount);
    static void* operator new(size_t nbytes) throw()
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }
    static void operator delete(void*, size_t) {}

    char cs[0x28];
};



struct ProcessIdPair
{
    void* a;
    void* b;
};


// src: RTTI (class name)
class hkProcessFactory : public hkReferencedObject, public hkSingleton<hkProcessFactory>
{
public:
    hkProcessFactory();

    int m_freeTag;                                  // 0x10
    hkArray<ProcessIdPair> m_name2creationFunction; // 0x18
    hkCriticalSection* m_criticalSection;           // 0x28
};

// src: PC_PDB_2019 0x1419d0d90
hkProcessFactory::hkProcessFactory()
    : m_freeTag(0)
{
    m_criticalSection = new hkCriticalSection(2000);
}
}   // namespace ns_hkProcessFactory_ctor

// @f4 0x1419d0e20  Havok/common/visualize/hkProcessFactory.cpp:20
namespace ns_hkProcessFactory_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
class hkCriticalSection {
public:
    ~hkCriticalSection() { DeleteCriticalSection(&m_section); }
    static void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkCriticalSection)); }
    struct { uint64_t a, b, c, d, e; } m_section;
};
class hkProcessFactory : public hkReferencedObject {
public:
    struct ProcessIdPair {
        hkStringPtr m_name;   // 00
        int m_id;             // 08
        void* m_processCreationFunction;   // 10
    };
    virtual ~hkProcessFactory();
    int m_freeTag;                                       // 10
    hkArray<ProcessIdPair> m_name2creationFunction;      // 18
    hkCriticalSection* m_criticalSection;                // 28
};

// src: PC_PDB_2019 0x1419d0e20
hkProcessFactory::~hkProcessFactory() {
    delete m_criticalSection;
}
}   // namespace ns_hkProcessFactory_dtor

// @f4 0x1419d0ef0  Havok/common/visualize/hkProcessFactory.cpp:25
namespace ns_hkProcessFactory_registerProcess {
// hkProcessFactory::registerProcess
// src: PC_PDB_2019 0x1419d0ef0

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

class hkCriticalSection {
public:
    void enter() { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(this)); }
    void leave() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(this)); }
};

class hkProcess;
class hkProcessContext;
typedef hkProcess* (__cdecl* hkProcessCreationFunction)(const hkArray<hkProcessContext*>& contexts);

class hkProcessFactory : public hkReferencedObject {
public:
    struct ProcessIdPair {
        hkStringPtr m_name;                                   // 00
        hkProcessCreationFunction m_processCreationFunction;  // 08
        int m_tag;                                            // 10
    };

    int registerProcess(const char* viewerName, hkProcessCreationFunction creationFunction);

    int m_freeTag;                                   // 10
    hkArray<ProcessIdPair> m_name2creationFunction;  // 18
    hkCriticalSection* m_criticalSection;            // 28
};

int hkProcessFactory::registerProcess(const char* viewerName, hkProcessCreationFunction creationFunction)
{
    m_criticalSection->enter();
    ProcessIdPair* pair = 0;
    for (int i = 0; i < m_name2creationFunction.getSize(); ++i) {
        if (m_name2creationFunction[i].m_name == viewerName) {
            pair = &m_name2creationFunction[i];
            break;
        }
    }
    if (pair == 0) {
        pair = m_name2creationFunction.expandBy(1);
        pair->m_name = viewerName;
        pair->m_processCreationFunction = creationFunction;
        pair->m_tag = m_freeTag++;
    }
    m_criticalSection->leave();
    return pair->m_tag;
}
}   // namespace ns_hkProcessFactory_registerProcess

// @f4 0x1419d15e0  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkProcessFactory_ProcessIdPair_expandBy {




namespace hkProcessFactory
{
    struct ProcessIdPair
    {
        hkStringPtr m_name;
        void* m_processCreationFunction;
        int m_tag;
    };
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    hkProcessFactory::ProcessIdPair* _expandBy(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419d15e0
template <>
hkProcessFactory::ProcessIdPair* hkArrayBase<hkProcessFactory::ProcessIdPair>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    typedef hkProcessFactory::ProcessIdPair ProcessIdPair;
    int oldSize = m_size;
    int capacity = m_capacityAndFlags & 0x3fffffff;
    int newSize = oldSize + n;
    if (capacity < newSize)
    {
        int doubled = capacity + capacity;
        int reserveSize = (newSize < doubled) ? doubled : newSize;
        hkArrayUtil::_reserve(alloc, this, reserveSize, sizeof(ProcessIdPair));
    }
    ProcessIdPair* e = m_data + m_size;
    for (int i = 0; i < n; ++i)
    {
        if (e)
        {
            new (&e->m_name) hkStringPtr();
        }
        ++e;
    }
    m_size += n;
    return m_data + oldSize;
}
}   // namespace ns_hkArrayBase_hkProcessFactory_ProcessIdPair_expandBy

// @f4 0x1419d17a0  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hkProcessFactory_ProcessIdPair_hkContainerHeapAllocator_expandBy {
class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}



class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return p;
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};


class hkProcess;
class hkDisplayContext;

class hkProcessFactory
{
public:
    struct ProcessIdPair
    {
        hkStringPtr m_name;
        hkProcess* (*m_processCreationFunction)(const void* contexts);
        int m_tag;
    };
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    // (Havok declares these HK_FORCE_INLINE.)
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
            new ((t + i)) T;
    }

    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        destruct(m_data + n, m_size - n);
        construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    __forceinline hkArray(const hkArray& a) : hkArrayBase<T>()
    {
        int n = a.getSize();
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::copy(p, a.m_data, size);
    }

    __forceinline ~hkArray() { releaseMemory(); }

    __forceinline void releaseMemory()
    {
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get(this).bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    // Appends n default-constructed elements; returns the first of them.
    // src: PC_PDB_2019 0x1419d17a0
    T* expandBy(int n)
    {
        const int oldsize = this->m_size;
        // The result is only checked by a debug assert in Havok's source.
        const hkResult res = this->_reserve(Allocator::get(this), oldsize + n);
        hkArrayBase<T>::construct(this->m_data + this->m_size, n);
        this->m_size += n;
        return this->m_data + oldsize;
    }
};

template hkProcessFactory::ProcessIdPair* hkArray<hkProcessFactory::ProcessIdPair, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_hkProcessFactory_ProcessIdPair_hkContainerHeapAllocator_expandBy
