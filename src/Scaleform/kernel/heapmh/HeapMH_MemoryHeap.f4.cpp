// Functions of Scaleform/kernel/heapmh/HeapMH_MemoryHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>

// @f4 0x1420392e0  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:516
namespace ns_Scaleform_MemoryHeapMH_Alloc_HeapMH_MemoryHeap {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1420392e0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
    };
    struct HeapInfo
    {
        HeapDesc        Desc;
        MemoryHeap*     pParent;
        char*           pName;
    };
protected:
public:
protected:
    typedef List<MemoryHeap> ChildListType;
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
    ChildListType       ChildHeaps;
    mutable Lock        HeapLock;
    bool                UseLocks;
};
}
namespace Scaleform {
namespace HeapMH
{
    class  AllocEngineMH;
    struct PageMH;
    struct NodeMH;
}
class MemoryHeapMH : public MemoryHeap
{
private:
public:
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
private:
    void* allocMem(UPInt size, UPInt align, const AllocInfo* info, bool globalLocked);
    HeapMH::AllocEngineMH*  pEngine;
};
}
namespace Scaleform { namespace HeapMH {
struct PageInfoMH
{
    PageMH* Page;
    NodeMH* Node;
    UPInt   UsableSize;
};
}}
namespace Scaleform { namespace HeapMH {
class AllocEngineMH
{
public:
    void*   Alloc(UPInt size, UPInt alignSize, PageInfoMH* info, bool globalLocked);
private:
};
}}
namespace Scaleform {
inline void* MemoryHeapMH::allocMem(UPInt size, UPInt align, const AllocInfo* info, bool globalLocked)
{
    HeapMH::PageInfoMH pageInfo;
    void* ptr = pEngine->Alloc(size, align, &pageInfo, globalLocked);
    (info);
    return ptr;
}
void* MemoryHeapMH::Alloc(UPInt size, UPInt align, const AllocInfo* info)
{
    if (UseLocks)
    {
        Lock::Locker locker(&HeapLock);
        return allocMem(size, align, info, false);
    };
    return allocMem(size, align, info, false);
}
}
}   // namespace ns_Scaleform_MemoryHeapMH_Alloc_HeapMH_MemoryHeap

// @f4 0x142039380  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:504
namespace ns_Scaleform_MemoryHeapMH_Alloc_HeapMH_MemoryHeap_2 {
struct Lock {
    void* debugInfo;
    long lockCount, recursionCount;
    void* owningThread;
    void* semaphore;
    unsigned __int64 spinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(Lock*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(Lock*);

struct PageInfoMH {
    char data[0x20];
};

struct Table;
void* Scaleform_HeapMH_AllocEngineMH_Alloc_2(Table* table, void* key, PageInfoMH* tmp, uint64_t zero);

class MemoryHeapMH {
public:
    void* Scaleform_MemoryHeapMH_Alloc(void* key);

    char pad00[0x98];
    Lock lock;          // 0x98
    bool useLock;                   // 0xc0
    char padc1[7];
    Table* table;         // 0xc8
};

struct Guard {
    explicit Guard(Lock* s) throw() : section(s) { EnterCriticalSection(section); }
    ~Guard() throw() { LeaveCriticalSection(section); }
    Lock* section;
};

void* MemoryHeapMH::Scaleform_MemoryHeapMH_Alloc(void* size)
{
    PageInfoMH tmp;
    if (useLock) {
        Guard guard(&lock);
        return Scaleform_HeapMH_AllocEngineMH_Alloc_2(table, size, &tmp, 0);
    }
    return Scaleform_HeapMH_AllocEngineMH_Alloc_2(table, size, &tmp, 0);
}
}   // namespace ns_Scaleform_MemoryHeapMH_Alloc_HeapMH_MemoryHeap_2

// @f4 0x142039410  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:598
namespace ns_Scaleform_MemoryHeapMH_AllocAutoHeap_HeapMH_MemoryHeap {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142039410
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
};
class LockSafe
{
public:
    void DoLock()
    {
        mLock.DoLock();
    }
    void Unlock()
    {
        mLock.Unlock();
    }
    class Locker
    {
    public:
        LockSafe *pLock;
        Locker(LockSafe *lock)
        {
            pLock = lock;
            pLock->DoLock();
        }
        ~Locker()
        {
            pLock->Unlock();
        }
    };
private:
    Lock mLock;
};
}
namespace Scaleform {
class SysAllocBase
{
protected:
};
class SysAlloc : public SysAllocBase
{
public:
protected:
};
}
namespace Scaleform {
template<class T, class Accessor> class RadixTree
{
public:
    const T* FindGrEq(UPInt key) const;
    T*  Root;
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
    };
    struct HeapInfo
    {
        HeapDesc        Desc;
        MemoryHeap*     pParent;
        char*           pName;
    };
protected:
public:
protected:
    typedef List<MemoryHeap> ChildListType;
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
    ChildListType       ChildHeaps;
    mutable Lock        HeapLock;
    bool                UseLocks;
};
}
namespace Scaleform {
namespace HeapMH
{
    class  AllocEngineMH;
    struct PageInfoMH;
}
class MemoryHeapMH : public MemoryHeap
{
private:
public:
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0);
private:
    void* allocMem(HeapMH::PageInfoMH* parentInfo, const void *thisPtr, UPInt size, UPInt align, const AllocInfo* info, bool globalLocked);
    HeapMH::AllocEngineMH*  pEngine;
};
}
namespace Scaleform { namespace HeapMH {
struct PageMH : public ListNode<PageMH>
{
    MemoryHeapMH   *pHeap;
};
struct NodeMH
{
    NodeMH* Parent;
    NodeMH* Child[2];
    UPInt   pHeap;
    MemoryHeapMH* GetHeap() const
    {
        return (MemoryHeapMH*)(pHeap & ~UPInt(3));
    }
};
struct TreeNodeAccessor
{
};
struct PageInfoMH
{
    PageMH* Page;
    NodeMH* Node;
    UPInt   UsableSize;
};
class RootMH
{
    typedef RadixTree<NodeMH, TreeNodeAccessor> HeapTreeType;
public:
    LockSafe*      GetLock() { return &RootLock; }
    PageMH* ResolveAddress(UPInt addr) const;
    NodeMH* FindNodeInGlobalTree(UByte* ptr)
    {
        return (NodeMH*)HeapTree.FindGrEq(UPInt(ptr));
    }
private:
    SysAlloc*          pSysAlloc;
    mutable LockSafe   RootLock;
    List<PageMH>       FreePages;
    unsigned           TableCount;
    HeapTreeType       HeapTree;
public:
};
extern RootMH*      Scaleform_HeapMH_GlobalRootMH;
}}
namespace Scaleform { namespace HeapMH {
class AllocEngineMH
{
public:
    void*   Alloc(UPInt size, UPInt alignSize, PageInfoMH* info, bool globalLocked);
private:
};
}}
namespace Scaleform {
inline void* MemoryHeapMH::allocMem(HeapMH::PageInfoMH* parentInfo,
                                    const void *thisPtr, UPInt size, UPInt align,
                                    const AllocInfo* info, bool globalLocked)
{
    HeapMH::PageInfoMH pageInfo;
    void* ptr = pEngine->Alloc(size, align, &pageInfo, globalLocked);
    (parentInfo);(thisPtr);(info);
    return ptr;
}
void* MemoryHeapMH::AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info)
{
    MemoryHeapMH* heap;
    HeapMH::PageMH* page = HeapMH::Scaleform_HeapMH_GlobalRootMH->ResolveAddress(UPInt(thisPtr));
    void* ptr = 0;
    if (page)
    {
        heap = page->pHeap;
        if (heap->UseLocks)
        {
            Lock::Locker locker(&heap->HeapLock);
            return heap->allocMem(0, thisPtr, size, align, info, false);
        }
        else
        {;
            return heap->allocMem(0, thisPtr, size, align, info, false);
        }
    }
    else
    {
        HeapMH::NodeMH* node = 0;
        {
            LockSafe::Locker locker(HeapMH::Scaleform_HeapMH_GlobalRootMH->GetLock());
            node = HeapMH::Scaleform_HeapMH_GlobalRootMH->FindNodeInGlobalTree((UByte*)thisPtr);
            heap = node->GetHeap();
        }
        if (heap->UseLocks)
        {
            Lock::Locker locker1(&heap->HeapLock);
            LockSafe::Locker locker2(HeapMH::Scaleform_HeapMH_GlobalRootMH->GetLock());
            ptr = heap->allocMem(0, thisPtr, size, align, info, true);
        }
        else
        {
            LockSafe::Locker locker2(HeapMH::Scaleform_HeapMH_GlobalRootMH->GetLock());
            ptr = heap->allocMem(0, thisPtr, size, align, info, true);
        }
    }
    return ptr;
}
}
}   // namespace ns_Scaleform_MemoryHeapMH_AllocAutoHeap_HeapMH_MemoryHeap

// @f4 0x1420395a0  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:530
namespace ns_Scaleform_MemoryHeapMH_AllocAutoHeap_HeapMH_MemoryHeap_2 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1420395a0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
};
class LockSafe
{
public:
    void DoLock()
    {
        mLock.DoLock();
    }
    void Unlock()
    {
        mLock.Unlock();
    }
    class Locker
    {
    public:
        LockSafe *pLock;
        Locker(LockSafe *lock)
        {
            pLock = lock;
            pLock->DoLock();
        }
        ~Locker()
        {
            pLock->Unlock();
        }
    };
private:
    Lock mLock;
};
}
namespace Scaleform {
class SysAllocBase
{
protected:
};
class SysAlloc : public SysAllocBase
{
public:
protected:
};
}
namespace Scaleform {
template<class T, class Accessor> class RadixTree
{
public:
    const T* FindGrEq(UPInt key) const;
    T*  Root;
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
    };
    struct HeapInfo
    {
        HeapDesc        Desc;
        MemoryHeap*     pParent;
        char*           pName;
    };
protected:
public:
protected:
    typedef List<MemoryHeap> ChildListType;
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
    ChildListType       ChildHeaps;
    mutable Lock        HeapLock;
    bool                UseLocks;
};
}
namespace Scaleform {
namespace HeapMH
{
    class  AllocEngineMH;
    struct PageInfoMH;
}
class MemoryHeapMH : public MemoryHeap
{
private:
public:
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0);
private:
    void* allocMem(HeapMH::PageInfoMH* parentInfo, const void *thisPtr, UPInt size, const AllocInfo* info, bool globalLocked);
    HeapMH::AllocEngineMH*  pEngine;
};
}
namespace Scaleform { namespace HeapMH {
struct PageMH : public ListNode<PageMH>
{
    MemoryHeapMH   *pHeap;
};
struct NodeMH
{
    NodeMH* Parent;
    NodeMH* Child[2];
    UPInt   pHeap;
    MemoryHeapMH* GetHeap() const
    {
        return (MemoryHeapMH*)(pHeap & ~UPInt(3));
    }
};
struct TreeNodeAccessor
{
};
struct PageInfoMH
{
    PageMH* Page;
    NodeMH* Node;
    UPInt   UsableSize;
};
class RootMH
{
    typedef RadixTree<NodeMH, TreeNodeAccessor> HeapTreeType;
public:
    LockSafe*      GetLock() { return &RootLock; }
    PageMH* ResolveAddress(UPInt addr) const;
    NodeMH* FindNodeInGlobalTree(UByte* ptr)
    {
        return (NodeMH*)HeapTree.FindGrEq(UPInt(ptr));
    }
private:
    SysAlloc*          pSysAlloc;
    mutable LockSafe   RootLock;
    List<PageMH>       FreePages;
    unsigned           TableCount;
    HeapTreeType       HeapTree;
public:
};
extern RootMH*      Scaleform_HeapMH_GlobalRootMH;
}}
namespace Scaleform { namespace HeapMH {
class AllocEngineMH
{
public:
    void*   Alloc(UPInt size, PageInfoMH* info, bool globalLocked);
private:
};
}}
namespace Scaleform {
inline void* MemoryHeapMH::allocMem(HeapMH::PageInfoMH* parentInfo, const void *thisPtr,
                                    UPInt size, const AllocInfo* info, bool globalLocked)
{
    HeapMH::PageInfoMH pageInfo;
    void* ptr = pEngine->Alloc(size, &pageInfo, globalLocked);
    (parentInfo);(thisPtr);(info);
    return ptr;
}
void* MemoryHeapMH::AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info)
{
    MemoryHeapMH* heap;
    HeapMH::PageMH* page = HeapMH::Scaleform_HeapMH_GlobalRootMH->ResolveAddress(UPInt(thisPtr));
    void* ptr = 0;
    if (page)
    {
        heap = page->pHeap;
        if (heap->UseLocks)
        {
            Lock::Locker locker(&heap->HeapLock);
            return heap->allocMem(0, thisPtr, size, info, false);
        }
        else
        {;
            return heap->allocMem(0, thisPtr, size, info, false);
        }
    }
    else
    {
        HeapMH::NodeMH* node = 0;
        {
            LockSafe::Locker locker(HeapMH::Scaleform_HeapMH_GlobalRootMH->GetLock());
            node = HeapMH::Scaleform_HeapMH_GlobalRootMH->FindNodeInGlobalTree((UByte*)thisPtr);
            heap = node->GetHeap();
        }
        if (heap->UseLocks)
        {
            Lock::Locker locker1(&heap->HeapLock);
            LockSafe::Locker locker2(HeapMH::Scaleform_HeapMH_GlobalRootMH->GetLock());
            ptr = heap->allocMem(0, thisPtr, size, info, true);
        }
        else
        {
            LockSafe::Locker locker2(HeapMH::Scaleform_HeapMH_GlobalRootMH->GetLock());
            ptr = heap->allocMem(0, thisPtr, size, info, true);
        }
    }
    return ptr;
}
}
}   // namespace ns_Scaleform_MemoryHeapMH_AllocAutoHeap_HeapMH_MemoryHeap_2

// @f4 0x142039720  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:939
namespace ns_Scaleform_MemoryHeapMH_AllocSysDirect {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142039720
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
};
class LockSafe
{
public:
    void DoLock()
    {
        mLock.DoLock();
    }
    void Unlock()
    {
        mLock.Unlock();
    }
    class Locker
    {
    public:
        LockSafe *pLock;
        Locker(LockSafe *lock)
        {
            pLock = lock;
            pLock->DoLock();
        }
        ~Locker()
        {
            pLock->Unlock();
        }
    };
private:
    Lock mLock;
};
}
namespace Scaleform {
class SysAllocBase
{
protected:
    virtual ~SysAllocBase() ;
    virtual bool initHeapEngine(const void* heapDesc) ;
    virtual bool shutdownHeapEngine() ;
};
class SysAlloc : public SysAllocBase
{
public:
    virtual void* Alloc(UPInt size, UPInt align) = 0;
protected:
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
protected:
public:
protected:
};
}
namespace Scaleform {
class MemoryHeapMH : public MemoryHeap
{
private:
public:
    virtual void*   AllocSysDirect(UPInt size);
private:
};
}
namespace Scaleform { namespace HeapMH {
class RootMH
{
public:
    SysAlloc* GetSysAlloc() { return pSysAlloc; }
    LockSafe*      GetLock() { return &RootLock; }
private:
    SysAlloc*          pSysAlloc;
    mutable LockSafe   RootLock;
public:
};
extern RootMH*      Scaleform_HeapMH_GlobalRootMH;
}}
namespace Scaleform {
void* MemoryHeapMH::AllocSysDirect(UPInt size)
{
    LockSafe::Locker locker(HeapMH::Scaleform_HeapMH_GlobalRootMH->GetLock());
    return HeapMH::Scaleform_HeapMH_GlobalRootMH->GetSysAlloc()->Alloc(size, sizeof(void*));
}
}
}   // namespace ns_Scaleform_MemoryHeapMH_AllocSysDirect

// @f4 0x1420397d0  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:163
namespace ns_Scaleform_MemoryHeapMH_CreateHeap {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1420397d0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
};
class LockSafe
{
public:
    void DoLock()
    {
        mLock.DoLock();
    }
    void Unlock()
    {
        mLock.Unlock();
    }
    class Locker
    {
    public:
        LockSafe *pLock;
        Locker(LockSafe *lock)
        {
            pLock = lock;
            pLock->DoLock();
        }
        ~Locker()
        {
            pLock->Unlock();
        }
    };
private:
    Lock mLock;
};
}
namespace Scaleform {
class SysAllocBase
{
protected:
};
class SysAlloc : public SysAllocBase
{
public:
protected:
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    void PushBack(ValueType* p)
    {
        p->pPrev          =  Root.pPrev;
        p->pNext          = (ValueType*)&Root;
        Root.pPrev->pNext =  p;
        Root.pPrev        =  p;
    }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
    };
    struct HeapInfo
    {
        HeapDesc        Desc;
        MemoryHeap*     pParent;
        char*           pName;
    };
protected:
public:
    virtual void  FreeSysDirect(void* ptr, UPInt size) = 0;
protected:
    typedef List<MemoryHeap> ChildListType;
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
    ChildListType       ChildHeaps;
    mutable Lock        HeapLock;
};
}
namespace Scaleform {
class MemoryHeapMH : public MemoryHeap
{
private:
public:
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc);
private:
};
}
namespace Scaleform { namespace HeapMH {
class RootMH
{
public:
    MemoryHeapMH*  CreateHeap(const char*  name,
                              MemoryHeapMH* parent,
                              const MemoryHeap::HeapDesc& desc);
    LockSafe*      GetLock() { return &RootLock; }
private:
    SysAlloc*          pSysAlloc;
    mutable LockSafe   RootLock;
public:
};
extern RootMH*      Scaleform_HeapMH_GlobalRootMH;
}}
namespace Scaleform {
MemoryHeap* MemoryHeapMH::CreateHeap(const char* name,
                                     const HeapDesc& desc)
{
    MemoryHeap* heap = 0;
    {
        LockSafe::Locker lock(HeapMH::Scaleform_HeapMH_GlobalRootMH->GetLock());
        heap = HeapMH::Scaleform_HeapMH_GlobalRootMH->CreateHeap(name, this, desc);
        if (heap)
        {
            RefCount++;
        }
    }
    if (heap)
    {
        Lock::Locker lock(&HeapLock);
        ChildHeaps.PushBack(heap);
    }
    return heap;
}
}
}   // namespace ns_Scaleform_MemoryHeapMH_CreateHeap

// @f4 0x142039c60  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:911
namespace ns_Scaleform_MemoryHeapMH_GetAllocHeap {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142039c60
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
};
class LockSafe
{
public:
    void DoLock()
    {
        mLock.DoLock();
    }
    void Unlock()
    {
        mLock.Unlock();
    }
    class Locker
    {
    public:
        LockSafe *pLock;
        Locker(LockSafe *lock)
        {
            pLock = lock;
            pLock->DoLock();
        }
        ~Locker()
        {
            pLock->Unlock();
        }
    };
private:
    Lock mLock;
};
}
namespace Scaleform {
class SysAllocBase
{
protected:
};
class SysAlloc : public SysAllocBase
{
public:
protected:
};
}
namespace Scaleform {
template<class T, class Accessor> class RadixTree
{
public:
    const T* FindGrEq(UPInt key) const;
    T*  Root;
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct RootStats
    {
    };
protected:
public:
protected:
    virtual void  getUserDebugStats(RootStats* stats) const = 0;
};
}
namespace Scaleform {
class MemoryHeapMH : public MemoryHeap
{
private:
public:
    virtual MemoryHeap* GetAllocHeap(const void *thisPtr);
private:
};
}
namespace Scaleform { namespace HeapMH {
struct PageMH : public ListNode<PageMH>
{
    MemoryHeapMH   *pHeap;
};
struct NodeMH
{
    NodeMH* Parent;
    NodeMH* Child[2];
    UPInt   pHeap;
    MemoryHeapMH* GetHeap() const
    {
        return (MemoryHeapMH*)(pHeap & ~UPInt(3));
    }
};
struct TreeNodeAccessor
{
};
class RootMH
{
    typedef RadixTree<NodeMH, TreeNodeAccessor> HeapTreeType;
public:
    LockSafe*      GetLock() { return &RootLock; }
    PageMH* ResolveAddress(UPInt addr) const;
    NodeMH* FindNodeInGlobalTree(UByte* ptr)
    {
        return (NodeMH*)HeapTree.FindGrEq(UPInt(ptr));
    }
private:
    SysAlloc*          pSysAlloc;
    mutable LockSafe   RootLock;
    List<PageMH>       FreePages;
    unsigned           TableCount;
    HeapTreeType       HeapTree;
public:
};
extern RootMH*      Scaleform_HeapMH_GlobalRootMH;
}}
namespace Scaleform {
MemoryHeap* MemoryHeapMH::GetAllocHeap(const void *thisPtr)
{
    HeapMH::PageMH* page = HeapMH::Scaleform_HeapMH_GlobalRootMH->ResolveAddress(UPInt(thisPtr));
    if (page) return page->pHeap;
    LockSafe::Locker locker(HeapMH::Scaleform_HeapMH_GlobalRootMH->GetLock());
    HeapMH::NodeMH* node = HeapMH::Scaleform_HeapMH_GlobalRootMH->FindNodeInGlobalTree((UByte*)thisPtr);
    return node->GetHeap();
}
}
}   // namespace ns_Scaleform_MemoryHeapMH_GetAllocHeap

// @f4 0x142039e20  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:952
namespace ns_Scaleform_MemoryHeapMH_GetStats {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142039e20
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
};
}
namespace Scaleform {
class SysAllocBase
{
protected:
};
class SysAllocPaged : public SysAllocBase
{
public:
protected:
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
class Stat
{
public:
};
class CounterStat : public Stat
{
public:
    CounterStat(UPInt) { }
};
class StatBag
{
public:
    inline bool AddStat(unsigned, const Stat&)      { return false;                     }
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
          ValueType* GetFirst()       { return Root.pNext; }
    bool IsNull (const ValueType* p) const { return p == (const T*)(const B*)&Root; }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
enum StatHeap
{
    StatHeap_Summary = StatHeap_Start,
        StatHeap_TotalFootprint,
        StatHeap_LocalFootprint,
        StatHeap_ChildFootprint,
        StatHeap_ChildHeaps,
        StatHeap_LocalUsedSpace,
        StatHeap_SysDirectSpace,
        StatHeap_Bookkeeping,
        StatHeap_DebugInfo,
        StatHeap_Segments,
        StatHeap_Granularity,
        StatHeap_DynamicGranularity,
        StatHeap_Reserve
};
class MemoryHeap : public ListNode<MemoryHeap>
{
    friend class MemoryHeapMH;
public:
    enum HeapFlags
    {
        Heap_ThreadUnsafe       = 0x0001,
        Heap_FastTinyBlocks     = 0x0002,
        Heap_FixedGranularity   = 0x0004,
        Heap_Root               = 0x0008,
        Heap_NoDebugInfo        = 0x0010,
        Heap_UserDebug          = 0x1000
    };
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
    };
    struct HeapInfo
    {
        HeapDesc        Desc;
        MemoryHeap*     pParent;
        char*           pName;
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
    virtual MemoryHeap* GetAllocHeap(const void *thisPtr) = 0;
    virtual UPInt   GetUsableSize(const void* ptr) = 0;
    virtual void* AllocSysDirect(UPInt size) = 0;
    virtual void  FreeSysDirect(void* ptr, UPInt size) = 0;
    virtual bool GetStats(StatBag* bag) = 0;
    virtual UPInt   GetFootprint() const = 0;
    virtual UPInt   GetTotalFootprint() const = 0;
protected:
    typedef List<MemoryHeap> ChildListType;
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
    ChildListType       ChildHeaps;
    mutable Lock        HeapLock;
};
}
namespace Scaleform {
namespace HeapMH
{
    class  AllocEngineMH;
}
class MemoryHeapMH : public MemoryHeap
{
private:
public:
    virtual bool    GetStats(StatBag* bag);
private:
    HeapMH::AllocEngineMH*  pEngine;
};
}
namespace Scaleform { namespace HeapMH {
class AllocEngineMH
{
public:
    UPInt   GetFootprint() const { return Footprint; }
    UPInt   GetUsedSpace() const { return UsedSpace; }
private:
    UPInt           Footprint;
    UPInt           UsedSpace;
};
}}
namespace Scaleform {
bool MemoryHeapMH::GetStats(StatBag* bag)
{
    Lock::Locker locker(&HeapLock);
    UPInt footprint = pEngine->GetFootprint();
    bag->AddStat(StatHeap_LocalFootprint,   CounterStat(footprint));
    bag->AddStat(StatHeap_LocalUsedSpace,   CounterStat(pEngine->GetUsedSpace()));
    bag->AddStat(StatHeap_Granularity,      CounterStat(0));
    bag->AddStat(StatHeap_Reserve,          CounterStat(0));
    bag->AddStat(StatHeap_Bookkeeping,         CounterStat(0));
    bag->AddStat(StatHeap_Segments,            CounterStat(0));
    bag->AddStat(StatHeap_DynamicGranularity,  CounterStat(0));
    bag->AddStat(StatHeap_SysDirectSpace,      CounterStat(0));
    UPInt childHeapCount = 0;
    UPInt childFootprint = 0;
    MemoryHeap* heap = ChildHeaps.GetFirst();
    while(!ChildHeaps.IsNull(heap))
    {
        if (!(heap->Info.Desc.Flags & MemoryHeap::Heap_UserDebug))
        {
            childHeapCount++;
            childFootprint += heap->GetTotalFootprint();
        }
        heap = heap->pNext;
    }
    if (childHeapCount)
    {
        bag->AddStat(StatHeap_ChildHeaps,    CounterStat(childHeapCount));
        bag->AddStat(StatHeap_ChildFootprint,CounterStat(childFootprint));
    }
    bag->AddStat(StatHeap_TotalFootprint,   CounterStat(childFootprint + footprint));
    return true;
}
}
}   // namespace ns_Scaleform_MemoryHeapMH_GetStats

// @f4 0x142039eb0  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:191
namespace ns_Scaleform_MemoryHeapMH_GetTotalFootprint {
// src: PC_PDB_2019 0x142039eb0
// Scaleform::MemoryHeapMH::GetTotalFootprint
// ?GetTotalFootprint@MemoryHeapMH@Scaleform@@UEBA_KXZ
namespace Scaleform {
struct AllocEngineMH { char m_pad[0x230]; unsigned __int64 m_debugFootprint; };
template<class T> struct ListNode { T* pPrev; T* pNext; };
class MemoryHeap : public ListNode<MemoryHeap> {
public:
    virtual ~MemoryHeap() {}
    virtual void vf02()=0; virtual void vf03()=0; virtual void vf04()=0;
    virtual void vf05()=0; virtual void vf06()=0; virtual void vf07()=0;
    virtual void vf08()=0; virtual void vf09()=0; virtual void vf10()=0;
    virtual void vf11()=0; virtual void vf12()=0; virtual void vf13()=0;
    virtual void vf14()=0; virtual void vf15()=0; virtual void vf16()=0;
    virtual void vf17()=0; virtual void vf18()=0; virtual void vf19()=0;
    virtual void vf20()=0; virtual void vf21()=0;
    virtual unsigned __int64 GetFootprint() const =0;
    virtual unsigned __int64 GetTotalFootprint() const =0;
    char m_pad0[0x20];
    unsigned int m_flags;
    char m_pad1[0x48];
    ListNode<MemoryHeap> m_root;
    mutable CRITICAL_SECTION m_lock;
    char m_pad2[8];
};
class MemoryHeapMH : public MemoryHeap {
public:
    AllocEngineMH* m_pEngine;
    virtual unsigned __int64 GetTotalFootprint() const;
};

struct LockGuard {
    CRITICAL_SECTION* p;
    LockGuard(CRITICAL_SECTION* q) : p(q) { EnterCriticalSection(p); }
    ~LockGuard() { LeaveCriticalSection(p); }
};
unsigned __int64 MemoryHeapMH::GetTotalFootprint() const {
    LockGuard guard(&m_lock);
    unsigned __int64 total = 0;
    if (!(m_flags & 0x1000)) total = m_pEngine->m_debugFootprint;
    MemoryHeap* child = m_root.pNext;
    ListNode<MemoryHeap>* rp = (ListNode<MemoryHeap>*)&m_root;
    while (child != (MemoryHeap*)rp) { total += child->GetFootprint(); child = child->pNext; }
    return total;
}
} // namespace Scaleform
}   // namespace ns_Scaleform_MemoryHeapMH_GetTotalFootprint

// @f4 0x142039f50  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:216
namespace ns_Scaleform_MemoryHeapMH_GetTotalUsedSpace {
struct Lock {
  void *debugInfo;
  long lockCount, recursionCount;
  void *owningThread;
  void *semaphore;
  unsigned __int64 spinCount;
};
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(Lock *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(Lock *);

struct Guard {
  Lock *section;
  explicit Guard(Lock &s) throw() : section(&s) {
    EnterCriticalSection(section);
  }
  ~Guard() throw() { LeaveCriticalSection(section); }
};

struct AllocEngineMH {
  char pad[0x238];
  unsigned __int64 baseSize;
};

struct Child {
  virtual void v0();
  virtual void CreateArena();
  virtual void DestroyArena();
  virtual void ArenaIsEmpty();
  virtual void CreateHeap();
  virtual void SetLimitHandler();
  virtual void SetLimit();
  virtual void AddRef();
  virtual void Release();
  virtual void v9();
  virtual void v10();
  virtual void Realloc();
  virtual void Free();
  virtual void v13();
  virtual void v14();
  virtual void GetAllocHeap();
  virtual void GetUsableSize();
  virtual void AllocSysDirect();
  virtual void FreeSysDirect();
  virtual void GetStats();
  virtual void GetFootprint();
  virtual void GetTotalFootprint();
  virtual void GetUsedSpace();
  virtual unsigned __int64 GetSize();
};

struct MemoryHeap : Child {
  void *link;
  MemoryHeap *next;
};

struct Link {
  void *pad;
  MemoryHeap *first;
};

struct MemoryHeapMH {
  char pad00[0x38];
  unsigned flags;
  char pad3c[0x88 - 0x3c];
  Link list;
  Lock lock;
  char pad_c8[0xc8 - 0x98 - sizeof(Lock)];
  AllocEngineMH *owner;

  unsigned __int64 Scaleform_MemoryHeapMH_GetTotalUsedSpace();
};

unsigned __int64 MemoryHeapMH::Scaleform_MemoryHeapMH_GetTotalUsedSpace() {
  Guard guard(lock);
  unsigned __int64 total = 0;
  if (!(flags & 0x1000))
    total = owner->baseSize;
  MemoryHeap *it = list.first;
  Link *l = &list;
  while (it != (l ? (MemoryHeap *)((char *)l - 8) : 0)) {
    total += it->GetSize();
    it = it->next;
  }
  return total;
}
}   // namespace ns_Scaleform_MemoryHeapMH_GetTotalUsedSpace

// @f4 0x142039ff0  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:922
namespace ns_Scaleform_MemoryHeapMH_GetUsableSize {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

namespace Scaleform {

class MemoryHeapMH;

namespace HeapMH {

struct PageInfoMH
{
    uint64_t Start;
    uint64_t Pad;
    uint64_t UsableSize;
    uint64_t Pad2;
};

struct PageMH
{
    char pad00[0x10];
    MemoryHeapMH* pHeap;            // 0x10
};

struct NodeMH
{
    char pad00[0x18];
    uint64_t ParentAndFlags;        // 0x18
};

class AllocEngineMH
{
public:
    void GetPageInfoWithSize(PageMH* page, const void* ptr, PageInfoMH* info) const;
    void GetPageInfoWithSize(NodeMH* node, const void* ptr, PageInfoMH* info) const;
};

struct TreeNodeAccessor;

}

template <class T, class A>
class RadixTree
{
public:
    const T* FindGrEq(uint64_t key) const;
};

namespace HeapMH {

class RootMH
{
public:
    PageMH* ResolveAddress(uint64_t addr) const;

    char pad00[8];
    char Lock[0x28];                                // 0x08 CRITICAL_SECTION
    char pad30[0x48 - 0x30];
    RadixTree<NodeMH, TreeNodeAccessor> NodeTree;   // 0x48
};

}

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    char pad08[0xc8 - 8];
};

class MemoryHeapMH : public MemoryHeap
{
public:
    virtual uint64_t GetUsableSize(const void* ptr);
    HeapMH::AllocEngineMH* pEngine;     // 0xc8
};

}

extern Scaleform::HeapMH::RootMH* Scaleform_HeapMH_GlobalRootMH;

struct LockerMH
{
    LockerMH(Scaleform::HeapMH::RootMH* r) throw() : pLock(r->Lock) { EnterCriticalSection(pLock); }
    ~LockerMH() throw() { LeaveCriticalSection(pLock); }
    char* pLock;
};

// src: PC_PDB_2019 0x142039ff0
uint64_t Scaleform::MemoryHeapMH::GetUsableSize(const void* ptr)
{
    using namespace Scaleform::HeapMH;
    PageInfoMH pageInfo;
    RootMH* root = Scaleform_HeapMH_GlobalRootMH;
    PageMH* page = root->ResolveAddress((uint64_t)ptr);
    if (page)
    {
        page->pHeap->pEngine->GetPageInfoWithSize(page, ptr, &pageInfo);
        return pageInfo.UsableSize;
    }
    LockerMH locker(Scaleform_HeapMH_GlobalRootMH);
    NodeMH* node = (NodeMH*)Scaleform_HeapMH_GlobalRootMH->NodeTree.FindGrEq((uint64_t)ptr);
    ((MemoryHeapMH*)(node->ParentAndFlags & ~(uint64_t)3))->pEngine->GetPageInfoWithSize(node, ptr, &pageInfo);
    return pageInfo.UsableSize;
}
}   // namespace ns_Scaleform_MemoryHeapMH_GetUsableSize

// @f4 0x14203a160  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:861
namespace ns_Scaleform_MemoryHeapMH_Realloc {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp, MemoryHeapMH::Realloc
// src: PC_PDB_2019 0x14203a160
namespace Scaleform { namespace HeapMH { class RootMH; } }
extern Scaleform::HeapMH::RootMH* Scaleform_HeapMH_GlobalRootMH;   // HeapMH::GlobalRootMH

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

class Lock {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Lock* pLock;
        inline Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        inline ~Locker() { pLock->Unlock(); }
    };
};

class LockSafe {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        LockSafe* pLock;
        inline Locker(LockSafe* plock) { pLock = plock; pLock->DoLock(); }
        inline ~Locker() { pLock->Unlock(); }
    };
};

template<class T, class Accessor>
class RadixTree
{
public:
    const T* FindGrEq(UPInt key) const;
};

class MemoryHeapMH;

namespace HeapMH {

struct PageInfoMH
{
    UPInt UsableSize;
    UPInt Pad[3];
};

struct PageMH
{
    char pad[0x10];
    MemoryHeapMH* pHeap;
    UByte* Start;
};

struct NodeMH
{
    NodeMH* Parent;
    NodeMH* Child[2];
    UPInt   pHeap;
    UPInt   Align;

    MemoryHeapMH* GetHeap() const
    {
        return (MemoryHeapMH*)(pHeap & ~UPInt(3));
    }
};

struct TreeNodeAccessor { };

class AllocEngineMH
{
public:
    void* ReallocInNode(NodeMH* node, void* oldPtr, UPInt newSize, PageInfoMH* pinfo, bool globalLocked);
};

class RootMH
{
public:
    LockSafe* GetLock() { return &RootLock; }
    PageMH* ResolveAddress(UPInt addr) const;
    NodeMH* FindNodeInGlobalTree(UByte* ptr)
    {
        return (NodeMH*)HeapTree.FindGrEq(UPInt(ptr));
    }

private:
    char pad0[8];
    LockSafe RootLock;
    char pad1[0x48 - 8 - sizeof(LockSafe)];
    RadixTree<NodeMH, TreeNodeAccessor> HeapTree;
};

}

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
};

class MemoryHeapMH : public MemoryHeap
{
public:
    virtual void* Realloc(void* oldPtr, UPInt newSize);
private:
    void* reallocMem(HeapMH::PageMH* page, void* oldPtr, UPInt newSize, bool globalLocked);
    inline void* reallocMem(HeapMH::NodeMH* node, void* oldPtr, UPInt newSize, bool globalLocked)
    {
        HeapMH::PageInfoMH newPageInfo;
        void* newPtr = pEngine->ReallocInNode(node, oldPtr, newSize, &newPageInfo, globalLocked);
        return newPtr;
    }

    char                        pad0[0x98 - 8];
    Lock                        HeapLock;
    bool                        UseLocks;
    char                        pad2[7];
    HeapMH::AllocEngineMH*      pEngine;
};

void* MemoryHeapMH::Realloc(void* oldPtr, UPInt newSize)
{
    MemoryHeapMH* heap;
    HeapMH::PageMH* page = Scaleform_HeapMH_GlobalRootMH->ResolveAddress(UPInt(oldPtr));
    void* newPtr = 0;
    if (page)
    {
        heap = page->pHeap;
        if (heap->UseLocks)
        {
            Lock::Locker locker(&heap->HeapLock);
            newPtr = heap->reallocMem(page, oldPtr, newSize, false);
        }
        else
        {
            newPtr = heap->reallocMem(page, oldPtr, newSize, false);
        }
    }
    else
    {
        HeapMH::NodeMH* node = 0;
        {
            LockSafe::Locker locker(Scaleform_HeapMH_GlobalRootMH->GetLock());
            node = Scaleform_HeapMH_GlobalRootMH->FindNodeInGlobalTree((UByte*)oldPtr);
            heap = node->GetHeap();
        }
        if (heap->UseLocks)
        {
            Lock::Locker locker1(&heap->HeapLock);
            LockSafe::Locker locker2(Scaleform_HeapMH_GlobalRootMH->GetLock());
            newPtr = heap->reallocMem(node, oldPtr, newSize, true);
        }
        else
        {
            LockSafe::Locker locker2(Scaleform_HeapMH_GlobalRootMH->GetLock());
            newPtr = heap->reallocMem(node, oldPtr, newSize, true);
        }
    }
    return newPtr;
}

}
}   // namespace ns_Scaleform_MemoryHeapMH_Realloc

// @f4 0x14203a3f0  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:114
namespace ns_Scaleform_MemoryHeap_ReleaseRootHeapMH {
namespace Scaleform
{
    class Lock
    {
    public:
        CRITICAL_SECTION cs;

        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Lock* pLock;
            Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }
        };
    };

    class RootMH
    {
    public:
        void* pSysAlloc;
        Lock  RootLock;

        Lock* GetLock() { return &RootLock; }
    };

    class MemoryHeap
    {
    public:
        virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
        virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
        virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
        virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
        virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
        virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
        virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
        virtual void v1c();
        virtual void Release();          // slot 0xe8
        virtual void v1e(); virtual void v1f();
        virtual bool DumpMemoryLeaks();  // slot 0x100

        static bool ReleaseRootHeapMH();
    };
}

extern Scaleform::RootMH* Scaleform_HeapMH_GlobalRootMH;
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x14203a3f0
bool Scaleform::MemoryHeap::ReleaseRootHeapMH()
{
    if (!Scaleform_HeapMH_GlobalRootMH)
        return true;
    {
        bool cleanShutdown;
        Lock::Locker lock(&Scaleform_HeapMH_GlobalRootMH->RootLock);
        if (!Scaleform_Memory_pGlobalHeap)
            cleanShutdown = true;
        else
        {
            cleanShutdown = !Scaleform_Memory_pGlobalHeap->DumpMemoryLeaks();
            Scaleform_Memory_pGlobalHeap->Release();
            Scaleform_Memory_pGlobalHeap = 0;
        }
        return cleanShutdown;
    }
}
}   // namespace ns_Scaleform_MemoryHeap_ReleaseRootHeapMH

// @f4 0x14203a720  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:345
namespace ns_Scaleform_MemoryHeapMH_freeLocked {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14203a720
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
};
class LockSafe
{
public:
    void DoLock()
    {
        mLock.DoLock();
    }
    void Unlock()
    {
        mLock.Unlock();
    }
    class Locker
    {
    public:
        LockSafe *pLock;
        Locker(LockSafe *lock)
        {
            pLock = lock;
            pLock->DoLock();
        }
        ~Locker()
        {
            pLock->Unlock();
        }
    };
private:
    Lock mLock;
};
}
namespace Scaleform {
class SysAllocBase
{
protected:
};
class SysAlloc : public SysAllocBase
{
public:
protected:
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
    };
    struct HeapInfo
    {
        HeapDesc        Desc;
        MemoryHeap*     pParent;
        char*           pName;
    };
protected:
public:
protected:
    typedef List<MemoryHeap> ChildListType;
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
    ChildListType       ChildHeaps;
    mutable Lock        HeapLock;
    bool                UseLocks;
};
}
namespace Scaleform {
namespace HeapMH
{
    class  AllocEngineMH;
}
class MemoryHeapMH : public MemoryHeap
{
private:
public:
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc);
private:
    void freeLocked(void* ptr, bool globalLocked);
    HeapMH::AllocEngineMH*  pEngine;
};
}
namespace Scaleform { namespace HeapMH {
class RootMH
{
public:
    LockSafe*      GetLock() { return &RootLock; }
private:
    SysAlloc*          pSysAlloc;
    mutable LockSafe   RootLock;
public:
};
extern RootMH*      Scaleform_HeapMH_GlobalRootMH;
}}
namespace Scaleform { namespace HeapMH {
class AllocEngineMH
{
public:
    void    Free(void* ptr, bool globalLocked);
private:
};
}}
namespace Scaleform {
void MemoryHeapMH::freeLocked(void* ptr, bool globalLocked)
{
    Lock::Locker heapLocker(&HeapLock);
    if (globalLocked)
    {
        pEngine->Free(ptr, true);
    }
    else
    {
        LockSafe::Locker rootLocker(HeapMH::Scaleform_HeapMH_GlobalRootMH->GetLock());
        pEngine->Free(ptr, true);
    }
}
}
}   // namespace ns_Scaleform_MemoryHeapMH_freeLocked

// @f4 0x14203a7e0  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:1019
namespace ns_Scaleform_MemoryHeapMH_getUserDebugStats {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14203a7e0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
};
}
namespace Scaleform {
namespace Heap { class MemVisitor; class SegVisitor; }
class SysAllocBase
{
protected:
};
class SysAlloc : public SysAllocBase
{
public:
protected:
};
class SysAllocPaged : public SysAllocBase
{
public:
protected:
};
}
namespace Scaleform {
class StatBag
{
public:
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    const ValueType* GetFirst() const { return Root.pNext; }
    bool IsNull (const ValueType* p) const { return p == (const T*)(const B*)&Root; }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
    friend class MemoryHeapMH;
public:
    enum HeapFlags
    {
        Heap_ThreadUnsafe       = 0x0001,
        Heap_FastTinyBlocks     = 0x0002,
        Heap_FixedGranularity   = 0x0004,
        Heap_Root               = 0x0008,
        Heap_NoDebugInfo        = 0x0010,
        Heap_UserDebug          = 0x1000
    };
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
    };
    struct HeapInfo
    {
        HeapDesc        Desc;
        MemoryHeap*     pParent;
        char*           pName;
    };
    struct LimitHandler
    {
    };
    struct HeapTracer
    {
    };
    struct RootStats
    {
        UPInt SysMemFootprint;
        UPInt SysMemUsedSpace;
        UPInt PageMapFootprint;
        UPInt PageMapUsedSpace;
        UPInt BookkeepingFootprint;
        UPInt BookkeepingUsedSpace;
        UPInt DebugInfoFootprint;
        UPInt DebugInfoUsedSpace;
        UPInt UserDebugFootprint;
        UPInt UserDebugUsedSpace;
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
    virtual MemoryHeap* GetAllocHeap(const void *thisPtr) = 0;
    virtual UPInt   GetUsableSize(const void* ptr) = 0;
    virtual void* AllocSysDirect(UPInt size) = 0;
    virtual void  FreeSysDirect(void* ptr, UPInt size) = 0;
    virtual bool GetStats(StatBag* bag) = 0;
    virtual UPInt   GetFootprint() const = 0;
    virtual UPInt   GetTotalFootprint() const = 0;
    virtual UPInt   GetUsedSpace() const = 0;
    virtual UPInt   GetTotalUsedSpace() const = 0;
    virtual void    GetRootStats(RootStats* stats) = 0;
    virtual void    VisitMem(Heap::MemVisitor* visitor, unsigned flags) = 0;
    virtual void    VisitRootSegments(Heap::SegVisitor* visitor) = 0;
    virtual void    VisitHeapSegments(Heap::SegVisitor* visitor) const = 0;
    virtual void    SetTracer(HeapTracer* tracer) = 0;
protected:
    virtual void  destroyItself() = 0;
    virtual void  ultimateCheck() = 0;
    virtual void  releaseCachedMem() = 0;
    virtual bool  dumpMemoryLeaks() = 0;
    virtual void  checkIntegrity() const = 0;
    virtual void  getUserDebugStats(RootStats* stats) const = 0;
    typedef List<MemoryHeap> ChildListType;
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
    ChildListType       ChildHeaps;
    mutable Lock        HeapLock;
    bool                UseLocks;
};
}
namespace Scaleform {
namespace HeapMH
{
    class  AllocEngineMH;
    struct PageMH;
}
class MemoryHeapMH : public MemoryHeap
{
private:
public:
private:
    virtual void  getUserDebugStats(RootStats* stats) const;
    HeapMH::AllocEngineMH*  pEngine;
};
}
namespace Scaleform { namespace HeapMH {
struct BinNodeMH
{
};
struct ListBinMH
{
    enum { BinSize = 8*sizeof(UPInt) };
private:
    UPInt       Mask;
    BinNodeMH*  Roots[BinSize];
};
}}
namespace Scaleform { namespace HeapMH {
class AllocBitSet2MH
{
public:
private:
    ListBinMH Bin;
};
}}
namespace Scaleform { namespace HeapMH {
class AllocEngineMH
{
    typedef List<PageMH> PageListType;
public:
    UPInt   GetFootprint() const { return Footprint; }
    UPInt   GetUsedSpace() const { return UsedSpace; }
private:
    SysAlloc*       pSysAlloc;
    MemoryHeapMH*   pHeap;
    UPInt           MinAlignSize;
    AllocBitSet2MH  Allocator;
    PageListType    Pages;
    UPInt           Footprint;
    UPInt           UsedSpace;
};
}}
namespace Scaleform {
void MemoryHeapMH::getUserDebugStats(RootStats* stats) const
{
    Lock::Locker lock(&HeapLock);
    if (Info.Desc.Flags & MemoryHeap::Heap_UserDebug)
    {
        stats->UserDebugFootprint += pEngine->GetFootprint();
        stats->UserDebugUsedSpace += pEngine->GetUsedSpace();
    }
    const MemoryHeap* heap = ChildHeaps.GetFirst();
    while(!ChildHeaps.IsNull(heap))
    {
        heap->getUserDebugStats(stats);
        heap = heap->pNext;
    }
}
}
}   // namespace ns_Scaleform_MemoryHeapMH_getUserDebugStats

// @f4 0x14203a900  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:752
namespace ns_Scaleform_MemoryHeapMH_reallocMem_PageMH {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14203a900
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
};
class LockSafe
{
public:
    void DoLock()
    {
        mLock.DoLock();
    }
    void Unlock()
    {
        mLock.Unlock();
    }
    class Locker
    {
    public:
        LockSafe *pLock;
        Locker(LockSafe *lock)
        {
            pLock = lock;
            pLock->DoLock();
        }
        ~Locker()
        {
            pLock->Unlock();
        }
    };
private:
    Lock mLock;
};
}
namespace Scaleform {
class SysAllocBase
{
protected:
};
class SysAlloc : public SysAllocBase
{
public:
protected:
};
}
namespace Scaleform {
template<class T, class Accessor> class RadixTree
{
public:
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
    };
    struct HeapInfo
    {
        HeapDesc        Desc;
        MemoryHeap*     pParent;
        char*           pName;
    };
protected:
public:
protected:
    virtual void  checkIntegrity() const = 0;
    typedef List<MemoryHeap> ChildListType;
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
    ChildListType       ChildHeaps;
    mutable Lock        HeapLock;
    bool                UseLocks;
};
}
namespace Scaleform {
namespace HeapMH
{
    class  AllocEngineMH;
    struct PageMH;
}
class MemoryHeapMH : public MemoryHeap
{
private:
public:
private:
    void* reallocMem(HeapMH::PageMH* page, void* oldPtr, UPInt newSize, bool globalLocked);
    HeapMH::AllocEngineMH*  pEngine;
};
}
namespace Scaleform { namespace HeapMH {
struct NodeMH
{
};
struct TreeNodeAccessor
{
};
struct PageInfoMH
{
    PageMH* Page;
    NodeMH* Node;
    UPInt   UsableSize;
};
class RootMH
{
public:
    LockSafe*      GetLock() { return &RootLock; }
private:
    SysAlloc*          pSysAlloc;
    mutable LockSafe   RootLock;
public:
};
extern RootMH*      Scaleform_HeapMH_GlobalRootMH;
}}
namespace Scaleform { namespace HeapMH {
class AllocEngineMH
{
public:
    void*   ReallocInPage(PageMH* page, void* oldPtr, UPInt newSize, PageInfoMH* newInfo, bool globalLocked);
    void*   ReallocGeneral(PageMH* page, void* oldPtr, UPInt newSize, PageInfoMH* newInfo, bool globalLocked);
private:
};
}}
namespace Scaleform {
void* MemoryHeapMH::reallocMem(HeapMH::PageMH* page, void* oldPtr, UPInt newSize, bool globalLocked)
{
    HeapMH::PageInfoMH newPageInfo;
    void* newPtr = pEngine->ReallocInPage(page, oldPtr, newSize, &newPageInfo, globalLocked);
    if (newPtr == 0)
    {
        if (globalLocked)
        {
            newPtr = pEngine->ReallocGeneral(page, oldPtr, newSize, &newPageInfo, true);
        }
        else
        {
            LockSafe::Locker locker(HeapMH::Scaleform_HeapMH_GlobalRootMH->GetLock());
            newPtr = pEngine->ReallocGeneral(page, oldPtr, newSize, &newPageInfo, true);
        }
    }
    return newPtr;
}
}
}   // namespace ns_Scaleform_MemoryHeapMH_reallocMem_PageMH
