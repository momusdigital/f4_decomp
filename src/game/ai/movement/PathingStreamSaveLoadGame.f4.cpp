// Functions of game/ai/movement/PathingStreamSaveLoadGame in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/BSPathingStreamRead.h"
#include "types/ScrapHeap.h"

// @f4 0x140f40360  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSPathingRequest {
// src: PC_PDB_2019 0x140f40360

class BSIntrusiveRefCounted
{
public:
    volatile long iRefCount;
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    BSIntrusiveRefCounted kRef; // +0x08
};


struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr)
    {
        if (rhs.pPtr)
            _InterlockedIncrement(&rhs.pPtr->kRef.iRefCount);
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->kRef.iRefCount) == 0)
            delete p;
    }
    T* pPtr;
};

template <class T1, class T2> struct BSTTuple
{
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}
    T1 first;
    T2 second;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class P0, class P1> void ConstructItem(unsigned int uiIndex, P0 aP0, P1 aP1)
    {
        T* pEntry = static_cast<T*>(data) + uiIndex;
        if (pEntry)
            new (pEntry) T(aP0, aP1);
    }
    template <class P0, class P1> unsigned int Add(P0 aP0, P1 aP1)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            ConstructItem(uiIndex, aP0, aP1);
        return uiIndex;
    }
};

typedef BSTArray<BSTTuple<BSPathingRequest*, BSTSmartPointer<BSPathingRequest> >, BSScrapArrayAllocator> RequestPairArray;

template unsigned int RequestPairArray::Add<BSPathingRequest*, BSTSmartPointer<BSPathingRequest> >(BSPathingRequest*, BSTSmartPointer<BSPathingRequest>);
}   // namespace ns_BSTArray_Add_BSPathingRequest

// @f4 0x140f40430  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSPathingSolution {
// src: PC_PDB_2019 0x140f40430

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

// The memory manager singleton, initialised on first use.
inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}


// A computed path.  src: PC_PDB_2019 (BSPathingSolution : BSIntrusiveRefCounted)
class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    ~BSPathingSolution();
    static void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
};

struct BSTSmartPointerIntrusiveRefCount {};

// Intrusive smart pointer.  src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject) {
        if (pObject) _InterlockedIncrement((long*)&pObject->uiRefCount);
    }
    ~BSTSmartPointer() {
        T* pTemp = pObject;
        if (pTemp && _InterlockedDecrement((long*)&pTemp->uiRefCount) == 0) delete pTemp;
    }
    T* pObject;
};

// A pair of values.  src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& arFirst, const T2& arSecond) : first(arFirst), second(arSecond) {}
    T1 first;
    T2 second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1);

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0, P1 aP1) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0, aP1);
        }
    }
};

// Appends a (solution, reference) pair built in place; returns its index, or -1.  src: PC_PDB_2019 0x140f40430
template <>
template <>
unsigned int BSTArray<BSTTuple<BSPathingSolution*, BSTSmartPointer<BSPathingSolution> >, BSScrapArrayAllocator>::Add<BSPathingSolution*, BSTSmartPointer<BSPathingSolution> >(BSPathingSolution* aP0, BSTSmartPointer<BSPathingSolution> aP1)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BSTTuple<BSPathingSolution*, BSTSmartPointer<BSPathingSolution> >));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<BSPathingSolution*, BSTSmartPointer<BSPathingSolution> >(uiIndex, 1, aP0, aP1);
    }
    return uiIndex;
}
}   // namespace ns_BSTArray_Add_BSPathingSolution

// @f4 0x140f40730  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_IMovementPlayIdleResult {
class IMovementPlayIdleResult {
public:
    virtual ~IMovementPlayIdleResult();
    virtual void GetResult() = 0;
    virtual unsigned IncRef() = 0;
    virtual unsigned DecRef() = 0;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (other.pPtr)
            other.pPtr->IncRef();
    }
    ~BSTSmartPointer() {
        T* previous = pPtr;
        if (previous && previous->DecRef() == 0)
            delete previous;
    }
    T* pPtr;
};

template <class Key, class Value>
struct BSTTuple {
    BSTTuple(const Key& key, const Value& value) : first(key), second(value) {}
    Key first;
    Value second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1);
};

typedef BSTTuple<IMovementPlayIdleResult*, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> > IdleEntry;

typedef BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> IdleResultPtr;
template<> template<>
// src: PC_PDB_2019 0x140f40730
void BSTArray<IdleEntry, BSScrapArrayAllocator>::ConstructItems<IMovementPlayIdleResult*, IdleResultPtr>(
    unsigned aiStartIndex, unsigned aiCount, IMovementPlayIdleResult* aP0, IdleResultPtr aP1) {
    IdleEntry* next = static_cast<IdleEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) IdleEntry(aP0, aP1);
}
}   // namespace ns_BSTArray_ConstructItems_IMovementPlayIdleResult

// @f4 0x140f41740  bspathfinding/bstpathingsmartpointermap.h:44
namespace ns_BSTPathingSmartPointerMap_Read_BSPathingRequest {
// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    long uiRefCount;   // 0x00 (volatile-qualified in the PDB)
};

// src: PC_PDB_2019 (BSPathingRequest : BSIntrusiveRefCounted, polymorphic; only the count and the destructor are used here)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(&apPtr->uiRefCount);
    }
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)   // kept copy 0x14000d7d0 (BSPathingSolution)
    {
        // Q14: compare spelled right-hand side first, as the kept copy loads and compares it (cmp new, old)
        if (arRHS.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arRHS.pPtr;
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    template <class K, class V>
    unsigned int Add(K akKey, V aValue);   // 0x140f40430
};


template <class T, unsigned int N>
class BSTSmartPointerPathingFactoryManager;

template <class T, template <class> class RefManager, unsigned int N>
class BSTPathingFactoryManager
{
public:
    static bool Read(BSPathingStreamRead& arStream, BSTSmartPointer<T, RefManager>& aspObject);   // 0x140f41610
};

template <class T, class Factory, class Allocator>
class BSTPathingSmartPointerMap
{
public:
    bool Read(BSPathingStreamRead& arStream, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspRetObject);

private:
    bool GetAt(T* const& akKey, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspObject) const
    {
        unsigned int uiFound = 0xffffffff;
        for (unsigned int i = 0; i < PointerTupleArray.size && uiFound == 0xffffffff; ++i)
        {
            if (akKey == PointerTupleArray[i].first)
                uiFound = i;
        }
        bool bFound = uiFound != 0xffffffff;
        if (bFound)
            aspObject = PointerTupleArray[uiFound].second;
        return bFound;
    }
    void SetAt(T* const& akKey, const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspObject)
    {
        unsigned int uiFound = 0xffffffff;
        for (unsigned int i = 0; i < PointerTupleArray.size && uiFound == 0xffffffff; ++i)
        {
            if (akKey == PointerTupleArray[i].first)
                uiFound = i;
        }
        if (uiFound != 0xffffffff)
            PointerTupleArray[uiFound].second = aspObject;
        else
            PointerTupleArray.Add(akKey, aspObject);
    }

    BSTArray<BSTTuple<T*, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >, Allocator> PointerTupleArray;   // 0x00
};

// src: PC_PDB_2019 0x140f41740
template <>
bool BSTPathingSmartPointerMap<BSPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>, BSScrapArrayAllocator>::Read(BSPathingStreamRead& arStream, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRetObject)
{
    unsigned int uiptrAsInt;
    arStream.ReadUInt32(uiptrAsInt);
    BSPathingRequest* pptr = reinterpret_cast<BSPathingRequest*>(uiptrAsInt);
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spObject;
    // Q14: one exit through bResult; two returns give a different register choice in the inlined GetAt
    bool bResult = true;
    if (pptr && !GetAt(pptr, spObject))
    {
        bResult = BSTPathingFactoryManager<BSPathingRequest, BSTSmartPointerIntrusiveRefCount, 64>::Read(arStream, aspRetObject);
        SetAt(pptr, aspRetObject);
    }
    else
    {
        aspRetObject = spObject;
    }
    return bResult;
}
}   // namespace ns_BSTPathingSmartPointerMap_Read_BSPathingRequest

// @f4 0x140f41850  bspathfinding/bstpathingsmartpointermap.h:44
namespace ns_BSTPathingSmartPointerMap_Read_BSPathingSolution {
// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    long uiRefCount;   // 0x00 (volatile-qualified in the PDB)
};

// src: PC_PDB_2019 (BSPathingSolution : BSIntrusiveRefCounted; only the count is used here)
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();   // 0x14249c4f0
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(&apPtr->uiRefCount);
    }
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)   // kept copy 0x14000d7d0 (BSPathingSolution)
    {
        // Q14: compare spelled right-hand side first, as the kept copy loads and compares it (cmp new, old)
        if (arRHS.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arRHS.pPtr;
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    template <class K, class V>
    unsigned int Add(K akKey, V aValue);   // 0x140f40430
};


template <class T, unsigned int N>
class BSTSmartPointerPathingFactoryManager;

template <class T, template <class> class RefManager, unsigned int N>
class BSTPathingFactoryManager
{
public:
    static bool Read(BSPathingStreamRead& arStream, BSTSmartPointer<T, RefManager>& aspObject);   // 0x140f41610
};

template <class T, class Factory, class Allocator>
class BSTPathingSmartPointerMap
{
public:
    bool Read(BSPathingStreamRead& arStream, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspRetObject);

private:
    // src: reasoned name (the index of the key's tuple, or -1). Q14: GetAt and SetAt share this find; with the loop
    // written out in both, VS2012 does not inline SetAt into this Read as the game does. The same template body stays
    // byte-exact for the matched BSPathingRequest instance 0x140f41740.
    unsigned int FindIndex(T* const& akKey) const
    {
        unsigned int uiFound = 0xffffffff;
        for (unsigned int i = 0; i < PointerTupleArray.size && uiFound == 0xffffffff; ++i)
        {
            if (akKey == PointerTupleArray[i].first)
                uiFound = i;
        }
        return uiFound;
    }
    bool GetAt(T* const& akKey, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspObject) const
    {
        unsigned int uiFound = FindIndex(akKey);
        bool bFound = uiFound != 0xffffffff;
        if (bFound)
            aspObject = PointerTupleArray[uiFound].second;
        return bFound;
    }
    void SetAt(T* const& akKey, const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspObject)
    {
        unsigned int uiFound = FindIndex(akKey);
        if (uiFound != 0xffffffff)
            PointerTupleArray[uiFound].second = aspObject;
        else
            PointerTupleArray.Add(akKey, aspObject);
    }

    BSTArray<BSTTuple<T*, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >, Allocator> PointerTupleArray;   // 0x00
};

// src: PC_PDB_2019 0x140f41850
template <>
bool BSTPathingSmartPointerMap<BSPathingSolution, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64>, BSScrapArrayAllocator>::Read(BSPathingStreamRead& arStream, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspRetObject)
{
    unsigned int uiptrAsInt;
    arStream.ReadUInt32(uiptrAsInt);
    BSPathingSolution* pptr = reinterpret_cast<BSPathingSolution*>(uiptrAsInt);
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spObject;
    // Q14: one exit through bResult; two returns give a different register choice in the inlined GetAt
    bool bResult = true;
    if (pptr && !GetAt(pptr, spObject))
    {
        bResult = BSTPathingFactoryManager<BSPathingSolution, BSTSmartPointerIntrusiveRefCount, 64>::Read(arStream, aspRetObject);
        SetAt(pptr, aspRetObject);
    }
    else
    {
        aspRetObject = spObject;
    }
    return bResult;
}
}   // namespace ns_BSTPathingSmartPointerMap_Read_BSPathingSolution

// @f4 0x140f41a10  bspathfinding/bstpathingsmartpointermap.h:44
namespace ns_BSTPathingSmartPointerMap_Read_IMovementPlayIdleResult {
// src: PC_PDB_2019 (IMovementPlayIdleResult, vtable 0x14302f208); reasoned: it counts its own references through virtuals
class IMovementPlayIdleResult
{
public:
    virtual ~IMovementPlayIdleResult();
    virtual void OnPlayIdleResult();
    virtual void IncRef();             // src: reasoned name (vtable +0x10, called to acquire)
    virtual unsigned int DecRef();     // src: reasoned name (vtable +0x18, the count left after a release)
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
    }
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)   // kept copy 0x14000d7d0 (BSPathingSolution)
    {
        // Q14: compare spelled right-hand side first, as the kept copy loads and compares it (cmp new, old)
        if (arRHS.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arRHS.pPtr;
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    template <class K, class V>
    unsigned int Add(K akKey, V aValue);   // 0x140f40430
};


// src: reasoned (the play-idle results are not created by the stream: the dummy factory reads nothing)
struct IMovementPlayIdleResultDummyFactory
{
    static bool Read(BSPathingStreamRead& arStream, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>& aspObject)
    {
        return true;
    }
};

template <class T, class Factory, class Allocator>
class BSTPathingSmartPointerMap
{
public:
    bool Read(BSPathingStreamRead& arStream, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspRetObject);

private:
    bool GetAt(T* const& akKey, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspObject) const
    {
        unsigned int uiFound = 0xffffffff;
        for (unsigned int i = 0; i < PointerTupleArray.size && uiFound == 0xffffffff; ++i)
        {
            if (akKey == PointerTupleArray[i].first)
                uiFound = i;
        }
        bool bFound = uiFound != 0xffffffff;
        if (bFound)
            aspObject = PointerTupleArray[uiFound].second;
        return bFound;
    }
    void SetAt(T* const& akKey, const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspObject)
    {
        unsigned int uiFound = 0xffffffff;
        for (unsigned int i = 0; i < PointerTupleArray.size && uiFound == 0xffffffff; ++i)
        {
            if (akKey == PointerTupleArray[i].first)
                uiFound = i;
        }
        if (uiFound != 0xffffffff)
            PointerTupleArray[uiFound].second = aspObject;
        else
            PointerTupleArray.Add(akKey, aspObject);
    }

    BSTArray<BSTTuple<T*, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >, Allocator> PointerTupleArray;   // 0x00
};

// src: PC_PDB_2019 0x140f41a10
template <>
bool BSTPathingSmartPointerMap<IMovementPlayIdleResult, IMovementPlayIdleResultDummyFactory, BSScrapArrayAllocator>::Read(BSPathingStreamRead& arStream, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>& aspRetObject)
{
    unsigned int uiptrAsInt;
    arStream.ReadUInt32(uiptrAsInt);
    IMovementPlayIdleResult* pptr = reinterpret_cast<IMovementPlayIdleResult*>(uiptrAsInt);
    BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> spObject;
    // Q14: one exit through bResult; two returns give a different register choice in the inlined GetAt
    bool bResult = true;
    if (pptr && !GetAt(pptr, spObject))
    {
        bResult = IMovementPlayIdleResultDummyFactory::Read(arStream, aspRetObject);
        SetAt(pptr, aspRetObject);
    }
    else
    {
        aspRetObject = spObject;
    }
    return bResult;
}
}   // namespace ns_BSTPathingSmartPointerMap_Read_IMovementPlayIdleResult

// @f4 0x140f41e20  bspathfinding/bstpathingsmartpointermap.h:73
namespace ns_BSTPathingSmartPointerMap_Write_BSPathingRequest {
// src: PC_PDB_2019 (BSIntrusiveRefCounted: the count sits behind the vtable of a polymorphic derived class)
class BSIntrusiveRefCounted
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

// src: PC_PDB_2019 (BSPathingRequest : BSIntrusiveRefCounted, polymorphic; only the count and the destructor are used here)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRefCount();
    }
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRefCount() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)   // kept copy 0x140f40ca0
    {
        // Q14: compared right-hand side first, as the kept copy loads and tests it before the old pointer
        if (arRHS.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arRHS.pPtr;
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return this->data[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// src: PC_PDB_2019 (BSPathingStreamWrite: the pathing save-game writer; its own vtable holds pure calls, every member is overridden)
class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void WriteUInt32(unsigned int auiValue);   // src: reasoned name (writes the 4-byte identifier of the object)
};

template <class T, unsigned int N>
class BSTSmartPointerPathingFactoryManager;

template <class T, template <class> class RefManager, unsigned int N>
class BSTPathingFactoryManager
{
public:
    static bool Write(BSPathingStreamWrite& arStream, const BSTSmartPointer<T, RefManager>& aspObject);   // 0x140f41d60
};

template <class T, class Factory, class Allocator>
class BSTPathingSmartPointerMap
{
public:
    bool Write(BSPathingStreamWrite& arStream, const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspObject);

private:
    bool GetAt(T* const& akKey, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspObject) const
    {
        unsigned int uiFound = 0xffffffff;
        // Q14: the element count read once into a local (declared after uiFound); reading the member in the loop condition
        // swaps the counter and the offset registers of the search loop
        unsigned int uiSize = PointerTupleArray.size;
        for (unsigned int i = 0; i < uiSize && uiFound == 0xffffffff; ++i)
        {
            if (akKey == PointerTupleArray[i].first)
                uiFound = i;
        }
        bool bFound = uiFound != 0xffffffff;
        if (bFound)
            aspObject = PointerTupleArray[uiFound].second;
        return bFound;
    }
    void SetAt(T* const& akKey, const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspObject);   // 0x140f41b40

    BSTArray<BSTTuple<T*, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >, Allocator> PointerTupleArray;   // 0x00
};

// src: PC_PDB_2019 0x140f41e20
template <>
bool BSTPathingSmartPointerMap<BSPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>, BSScrapArrayAllocator>::Write(BSPathingStreamWrite& arStream, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspObject)
{
    // Q14: the object pointer is used from a register copy; only the second copy (the local the debug information
    // lists, its address goes to SetAt) lives in a stack slot
    BSPathingRequest* pObject = aspObject.pPtr;
    BSPathingRequest* pptr = pObject;
    arStream.WriteUInt32(static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(pObject)));
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spObject;
    bool bResult = true;
    if (pObject && !GetAt(pObject, spObject))
    {
        bResult = BSTPathingFactoryManager<BSPathingRequest, BSTSmartPointerIntrusiveRefCount, 64>::Write(arStream, aspObject);
        SetAt(pptr, aspObject);
    }
    return bResult;
}
}   // namespace ns_BSTPathingSmartPointerMap_Write_BSPathingRequest

// @f4 0x140f41f00  bspathfinding/bstpathingsmartpointermap.h:73
namespace ns_BSTPathingSmartPointerMap_Write_BSPathingSolution {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern char MemoryManager_Instance_cbuffer;        // MemoryManager cbuffer (the singleton's storage)
extern uint32_t MemoryManager_Instance_uiinitFence;    // MemoryManager uiInitFence (2 = ready)

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)&MemoryManager_Instance_cbuffer;
    }
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* initFence);
};

class BSPathingSolution
{
public:
    ~BSPathingSolution();
    void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    volatile long uiRefCount;       // 0x00 (BSIntrusiveRefCounted)
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && AtomicDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    BSTSmartPointer() : pPtr(0) {}
    const BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* pNew = rhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* get() const { return pPtr; }

    T* pPtr;
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};


class BSScrapArrayAllocator
{
public:
    ScrapHeap* pHeap;               // 0x00
    void* pData;                    // 0x08
    uint32_t uiCapacity;            // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class A, class B>
    uint32_t Add(A a, B b);

    T& operator[](uint32_t i) { return ((T*)this->pData)[i]; }
    const T& operator[](uint32_t i) const { return ((const T*)this->pData)[i]; }
    uint32_t GetSize() const { return this->size; }
};

class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void WriteUInt32(uint32_t auiValue);    // slot 0x20 (name guessed)
};

template <class T, class RefCount, int N>
class BSTPathingFactoryManager
{
public:
    static bool Write(BSPathingStreamWrite& arStream, const BSTSmartPointer<T, RefCount>& aspObject);
};

template <class T, int N>
class BSTSmartPointerPathingFactoryManager : public BSTPathingFactoryManager<T, BSTSmartPointerIntrusiveRefCount, N>
{
};

template <class T, class Factory, class Allocator>
class BSTPathingSmartPointerMap
{
public:
    typedef BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> SmartPointer;

    bool Find(T* const& arpObject, uint32_t& auiIndex)
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < PointerTupleArray.GetSize(); ++i)
        {
            if (uiFound != 0xFFFFFFFF)
                break;
            if (arpObject == PointerTupleArray[i].first)
                uiFound = i;
        }
        auiIndex = uiFound;
        bool bResult = uiFound != 0xFFFFFFFF;
        return bResult;
    }

    bool GetAt(T* const& arpPtr1, SmartPointer& aspPtr2) const
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < PointerTupleArray.GetSize(); ++i)
        {
            if (uiFound != 0xFFFFFFFF)
                break;
            if (arpPtr1 == PointerTupleArray[i].first)
                uiFound = i;
        }
        bool bResult = uiFound != 0xFFFFFFFF;
        if (bResult)
            aspPtr2 = PointerTupleArray[uiFound].second;
        return bResult;
    }

    // src: PC_PDB_2019 0x140f41f00
    bool Write(BSPathingStreamWrite& arStream, const SmartPointer& aspObject);

    BSTArray<BSTTuple<T*, SmartPointer>, Allocator> PointerTupleArray;
};

// src: PC_PDB_2019 0x140f41f00
template <>
bool BSTPathingSmartPointerMap<BSPathingSolution, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64>, BSScrapArrayAllocator>::Write(BSPathingStreamWrite& arStream, const SmartPointer& aspObject)
{
    BSPathingSolution* pObject = aspObject.get();
    arStream.WriteUInt32((uint32_t)(uintptr_t)pObject);
    bool bResult = true;
    if (pObject)
    {
        SmartPointer spExisting;
        if (!GetAt(pObject, spExisting))
        {
            bResult = BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64>::Write(arStream, aspObject);
            uint32_t uiIndex;
            if (Find(pObject, uiIndex))
                PointerTupleArray[uiIndex].second = aspObject;
            else
                PointerTupleArray.Add(pObject, aspObject);
        }
    }
    return bResult;
}
}   // namespace ns_BSTPathingSmartPointerMap_Write_BSPathingSolution

// @f4 0x140f42080  bspathfinding/bstpathingsmartpointermap.h:73
namespace ns_BSTPathingSmartPointerMap_Write_IMovementPlayIdleResult {
class IMovementPlayIdleResult
{
public:
    virtual ~IMovementPlayIdleResult();
    virtual void OnPlayIdleResult();
    virtual void IncRef();
    virtual int DecRef();
};

struct IMovementPlayIdleResultDummyFactory
{
};


struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* p) { p->IncRef(); }
    template <class T> static void Release(T* p) { if (!p->DecRef()) delete p; }
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { if (pPtr) RefManager::Release(pPtr); }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* p = rhs.pPtr;
        if (p) RefManager::Acquire(p);
        T* old = pPtr;
        pPtr = p;
        if (old) RefManager::Release(old);
        return *this;
    }

    T* pPtr;
};

class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void WriteUInt32(uint32_t a);
};

template <class K, class V>
struct BSTTuple
{
    K first;
    V second;
};

template <class T, class Factory, class Allocator>
class BSTPathingSmartPointerMap
{
public:
    typedef BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> SP;

    bool Write(BSPathingStreamWrite& arStream, const SP& aspObject);

private:
    void SetAt(T* const& key, const SP& value);

    __forceinline bool GetAt(T* key, SP& out)
    {
        uint32_t idx = (uint32_t)-1;
        for (uint32_t i = 0; i < size && idx == (uint32_t)-1; ++i)
        {
            if (key == static_cast<BSTTuple<T*, SP>*>(alloc.data)[i].first)
                idx = i;
        }
        bool found = idx != (uint32_t)-1;
        if (found)
            out = static_cast<BSTTuple<T*, SP>*>(alloc.data)[idx].second;
        return found;
    }

    Allocator alloc;
    uint32_t size;
};

// src: PC_PDB_2019 0x140f42080
template <class T, class Factory, class Allocator>
bool BSTPathingSmartPointerMap<T, Factory, Allocator>::Write(BSPathingStreamWrite& arStream, const SP& aspObject)
{
    T* const p = aspObject.pPtr;
    T* pptr = p;
    arStream.WriteUInt32((uint32_t)(uintptr_t)p);
    if (p)
    {
        SP spFound;
        if (!GetAt(p, spFound))
            SetAt(pptr, aspObject);
    }
    return true;
}

template bool BSTPathingSmartPointerMap<IMovementPlayIdleResult, IMovementPlayIdleResultDummyFactory, BSScrapArrayAllocator>::Write(BSPathingStreamWrite&, const SP&);
}   // namespace ns_BSTPathingSmartPointerMap_Write_IMovementPlayIdleResult
