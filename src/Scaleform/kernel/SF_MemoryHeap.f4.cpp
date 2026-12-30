// Functions of Scaleform/kernel/SF_MemoryHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x14210e8e0  Scaleform/kernel/SF_MemoryHeap.cpp:118
namespace ns_Scaleform_MemoryHeap_DumpMemoryLeaks {
// src: PC_PDB_2019 0x14210e8e0

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apCriticalSection);

namespace Scaleform {

// A critical section.
class Lock {
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    // Holds the lock for the lifetime of the scope.
    class Locker {
    public:
        Locker(Lock* apLock) : pLock(apLock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
        Lock* pLock;
    };

    uint64_t cs[5];
};

class MemoryHeap {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual bool dumpMemoryLeaks();

    bool DumpMemoryLeaks();

    uint8_t unk008[0x98 - 0x008];
    Lock HeapLock;
};

// Reports the heap's leaks under the heap lock.
bool MemoryHeap::DumpMemoryLeaks()
{
    Lock::Locker kLock(&HeapLock);
    return dumpMemoryLeaks();
}

}
}   // namespace ns_Scaleform_MemoryHeap_DumpMemoryLeaks

// @f4 0x14210e990  Scaleform/kernel/SF_MemoryHeap.cpp:110
namespace ns_Scaleform_MemoryHeap_LockAndVisit {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* criticalSection);

namespace Scaleform
{

struct Lock
{
    unsigned char cs[40];

    struct Locker
    {
        Lock* pLock;
        Locker(Lock* lock) : pLock(lock) { EnterCriticalSection(pLock->cs); }
        ~Locker() { LeaveCriticalSection(pLock->cs); }
    };
};

class MemoryHeap
{
public:
    struct HeapVisitor
    {
        virtual ~HeapVisitor();
        virtual void Visit(MemoryHeap* heap, MemoryHeap* owner);
    };

    void LockAndVisit(HeapVisitor* visitor);

private:
    unsigned char pad[0x98];
    Lock HeapLock;
};

} // namespace Scaleform

// src: PC_PDB_2019 0x14210e990
void Scaleform::MemoryHeap::LockAndVisit(HeapVisitor* visitor)
{
    Scaleform::Lock::Locker locker(&HeapLock);
    visitor->Visit(nullptr, this);
}
}   // namespace ns_Scaleform_MemoryHeap_LockAndVisit

// @f4 0x14210ea30  Scaleform/kernel/SF_MemoryHeap.cpp:94
namespace ns_Scaleform_MemoryHeap_VisitChildHeaps {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apSection);

namespace Scaleform {

typedef unsigned __int64 UPInt;

class LockSafe
{
public:
    void DoLock() { EnterCriticalSection(this); }
    void Unlock() { LeaveCriticalSection(this); }
    char cs[0x28];

    struct Locker
    {
        explicit Locker(LockSafe* pLock) throw() : pLock(pLock) { pLock->DoLock(); }
        ~Locker() throw() { pLock->Unlock(); }
        LockSafe* pLock;
    };
};

template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

template <class T, class B = T>
class List
{
public:
    ListNode<B> Root;
    T* GetFirst() const { return Root.pNext; }
    T* GetNext(const T* p) const { return p->pNext; }
    bool IsNull(const T* p) const { return (p == (const T*)&Root); }
};

class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapVisitor
    {
        virtual void v00();
        virtual void Visit(MemoryHeap* parent, MemoryHeap* child);
    };

    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();

    char pad18[0x88 - 0x18];
    List<MemoryHeap> ChildHeaps;    // 0x88
    LockSafe HeapLock;                  // 0x98

    void VisitChildHeaps(HeapVisitor* visitor);
};

// src: PC_PDB_2019 0x14210ea30
void MemoryHeap::VisitChildHeaps(HeapVisitor* visitor)
{
    LockSafe::Locker lock(&HeapLock);
    for (MemoryHeap* child = ChildHeaps.GetFirst(); !ChildHeaps.IsNull(child); child = ChildHeaps.GetNext(child))
        visitor->Visit(this, child);
}

}
}   // namespace ns_Scaleform_MemoryHeap_VisitChildHeaps
