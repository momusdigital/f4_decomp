// Functions of gamebryo/corelibs/nimain/NiExtraData in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSReadWriteLock.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BSTArrayConstIterator.h"
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiPointer.h"
#include "NiObject.h"
#include "types/NiStream.h"
#include "types/BSTempEffect.h"

// @f4 0x141b96520  gamebryo/corelibs/nimain/NiExtraData.cpp:321
namespace ns_NiExtraData_CreateObject {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, uint32_t* state);
extern void NiObject_ctor(void* obj);
extern void BSFixedString_ctor(void* str);

extern __declspec(thread) int32_t etMemContextS;

struct AutoMemContext {
    int32_t prev;
    AutoMemContext(int32_t ctx) : prev(etMemContextS) { etMemContextS = ctx; }
    ~AutoMemContext() { etMemContextS = prev; }
};

class BSFixedString {
public:
    const char* data;
    BSFixedString() { BSFixedString_ctor(this); }
};

class __declspec(novtable) NiObject {
public:
    NiObject() { NiObject_ctor(this); }
    virtual ~NiObject();
    uint32_t refCount;
};

class NiExtraData : public NiObject {
public:
    BSFixedString name;

    NiExtraData() {}

    static NiObject* CreateObject();  // src: RTTI
};

NiObject* NiExtraData::CreateObject() {
    AutoMemContext ctx(0x3c);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Instance_cbuffer.Allocate(sizeof(NiExtraData), 0, false);
    if (mem) {
        return new (mem) NiExtraData();
    }
    return nullptr;
}
}   // namespace ns_NiExtraData_CreateObject

// @f4 0x141b969f0  gamebryo/corelibs/nimain/NiExtraData.cpp:99
namespace ns_NiExtraDataContainer_FindIndex {
// src: PC_PDB_2019 0x141b969f0



// Keeps the read lock for as long as the guard lives.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : m_pkLock(apLock)
    {
        m_pkLock->LockForRead();
    }

    ~BSAutoReadLock()
    {
        if (m_pkLock)
        {
            m_pkLock->UnlockRead();
        }
    }

    BSReadWriteLock* m_pkLock;
};


class NiExtraDataContainer
{
protected:
    int FindIndex(const BSFixedString& arKey) const;

public:
    NiExtraData** m_ppkExtraData;     // +0x00
    uint32_t m_uiCapacity;            // +0x08
    uint32_t m_uiUnknown0C;           // +0x0C
    uint32_t m_uiSize;                // +0x10
    uint32_t m_uiUnknown14;           // +0x14
    mutable BSReadWriteLock m_kLock;  // +0x18
};

int NiExtraDataContainer::FindIndex(const BSFixedString& arKey) const
{
    BSAutoReadLock kLock(&m_kLock);
    const char* key = arKey.QString();
    int index = -1;
    for (uint32_t i = 0; i < m_uiSize; ++i)
    {
        NiExtraData* data;
        {
            BSAutoReadLock kArrayLock(&m_kLock);
            data = m_ppkExtraData[i];
        }
        if (data && data->m_kName.QString() == key)
        {
            index = static_cast<int>(i);
            break;
        }
    }
    return index;
}
}   // namespace ns_NiExtraDataContainer_FindIndex

// @f4 0x141b96b10  gamebryo/corelibs/nimain/NiExtraData.cpp:169
namespace ns_NiExtraDataContainer_MoveExtras {
// src: PC_PDB_2019 0x141b96b10


void BSReadWriteLock_LockForWrite(BSReadWriteLock* apLock);
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* apLock);


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear()
    {
        T* pData = static_cast<T*>(this->data);
        if (pData) {
            uint32_t uiCount = size;
            if (uiCount) {
                unsigned __int64 uiLeft = uiCount;
                do {
                    pData->~T();
                    ++pData;
                } while (--uiLeft);
            }
            size = 0;
        }
    }
};

typedef BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator> ExtraArray;

void BSTArray_AppendTo_NiExtraData(ExtraArray* apThis, ExtraArray& arOther);

class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { BSReadWriteLock_LockForWrite(pLock); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockWrite(pLock);
    }
    BSReadWriteLock* pLock;
};

class NiExtraDataContainer
{
public:
    void MoveExtras(NiExtraDataContainer& arFrom);

    ExtraArray ExtraA;
    BSReadWriteLock Lock;
};

void NiExtraDataContainer::MoveExtras(NiExtraDataContainer& arFrom)
{
    BSAutoWriteLock kLock(&Lock);
    BSAutoWriteLock kFromLock(&arFrom.Lock);
    BSTArray_AppendTo_NiExtraData(&ExtraA, arFrom.ExtraA);
    arFrom.ExtraA.Clear();
}
}   // namespace ns_NiExtraDataContainer_MoveExtras

// @f4 0x141b96c80  gamebryo/corelibs/nimain/NiExtraData.cpp:201
namespace ns_NiExtraDataContainer_LinkObject {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};


// Locks a BSReadWriteLock for writing through the engine's scoped guard.
template <class T>
struct Unknown_WritePolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};




// A NiPointer<NiExtraData>.  src: PC_PDB_2019 (field type)
class Unknown_Ptr {
public:
    explicit Unknown_Ptr(NiExtraData* object) : m_pObject(object)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    NiExtraData* m_pObject;
};

// A BSTArray<NiPointer<NiExtraData>> on the heap allocator.
struct Unknown_Array {
    void Add(NiExtraData* pData)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Ptr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Ptr* slot = static_cast<Unknown_Ptr*>(allocator.data) + index;
            if (slot) {
                new (slot) Unknown_Ptr(pData);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The extra data of a scene graph object.  src: PC_PDB_2019 NiExtraDataContainer (layout)
class NiExtraDataContainer {
protected:
    void LinkObject(NiStream& arStream, unsigned int auiNumLinks);

public:
    Unknown_Array ExtraA;
    BSReadWriteLock Lock;
};

// Resolves the links of the loaded extra data and adds each object to the list.  src: PC_PDB_2019 0x141b96c80
void NiExtraDataContainer::LinkObject(NiStream& arStream, unsigned int auiNumLinks)
{
    BSAutoLock<BSReadWriteLock, Unknown_WritePolicy> guard(Lock);
    while (auiNumLinks--) {
        NiExtraData* pData = static_cast<NiExtraData*>(arStream.GetObjectFromLinkID());
        ExtraA.Add(pData);
    }
}
}   // namespace ns_NiExtraDataContainer_LinkObject

// @f4 0x141b96d70  gamebryo/corelibs/nimain/NiExtraData.cpp:216
namespace ns_NiExtraDataContainer_SaveBinary {

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

    private:
        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};



// src: Gamebryo (NiBinaryStream: the absolute position at 0x8; slot 6 writes)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void Unknown08();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual unsigned __int64 Read(void* apBuffer, unsigned __int64 auiBytes);
    virtual unsigned __int64 Write(const void* apBuffer, unsigned __int64 auiBytes) throw();   // slot 6

    // Writes the bytes and advances the position by what was written.
    unsigned __int64 BinaryWrite(const void* apBuffer, unsigned __int64 auiBytes)
    {
        const unsigned __int64 uiWritten = Write(apBuffer, auiBytes);
        uiAbsoluteCurrentPos += uiWritten;
        return uiWritten;
    }

    unsigned __int64 uiAbsoluteCurrentPos;   // 0x08
};

// src: Gamebryo (NiStream: the output stream at 0x3a0; slot 11 saves an object's link id)
class NiStream
{
public:
    virtual ~NiStream();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void RegisterFixedString();
    virtual void RegisterSaveObject();
    virtual void ChangeObject();
    virtual void GetLinkIDFromObject();
    virtual void SaveLinkID(const NiObject* apObject) throw();   // slot 11 (+0x58)

    char cStreamData[0x3a0 - 0x8];
    NiBinaryStream* pOStr;   // 0x3a0
};

// src: PC_PDB_2019 (NiExtraDataContainer: the extra data at 0x0, its lock at 0x18)
class NiExtraDataContainer
{
protected:
    void SaveBinary(NiStream& arStream);

    BSTArray<NiExtraData*> kExtraData;   // 0x00
    BSReadWriteLock kLock;               // 0x18
};

// Saves the links to the extra data that is saved: their count, then each link.
// src: PC_PDB_2019 0x141b96d70
void NiExtraDataContainer::SaveBinary(NiStream& arStream)
{
    BSAutoReadLock kLocker(&kLock);
    unsigned int uistream = 0;
    for (BSTArray<NiExtraData*>::iterator it = kExtraData.begin(), itEnd = kExtraData.end(); it != itEnd; ++it)
    {
        if ((*it)->IsStreamable())
            ++uistream;
    }
    arStream.pOStr->BinaryWrite(&uistream, sizeof(uistream));
    if (uistream)
    {
        for (BSTArray<NiExtraData*>::iterator it = kExtraData.begin(), itEnd = kExtraData.end(); it != itEnd; ++it)
        {
            if (*it && (*it)->IsStreamable())
                arStream.SaveLinkID(*it);
        }
    }
}
}   // namespace ns_NiExtraDataContainer_SaveBinary

// @f4 0x141b96ea0  bscore/BSTArray.inl:219
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_AppendTo_NiExtraData {
// src: PC_PDB_2019 0x141b96ea0
#define BSTARRAY_SPECIAL_MEMBERS
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)



typedef NiPointer<BSTempEffect> TempEffectPointer;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<TempEffectPointer, BSTArrayHeapAllocator>::AppendTo<TempEffectPointer, BSTArrayHeapAllocator>(
    BSTArray<TempEffectPointer, BSTArrayHeapAllocator>&) const;
}   // namespace ns_BSTArray_AppendTo_NiExtraData
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
