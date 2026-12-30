#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/BSValueNode.h"
#include "types/NiNode.h"

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141cd6540 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and layout names of the stand-in types;
// untouched ranges are gaps named by their offset; the locals below are ours, the PDB lists none for
// this function)

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator used here)
enum MEM_CONTEXT
{
    MC_GAME_EFFECTS = 0x5c
};

// the thread-local memory context at TLS offset 0x9c0, which the shared map does not name here
// (src: PDB 1.10.155: the public ?etMemContextS@@3W4MEM_CONTEXT@@A, a MEM_CONTEXT)
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (class AutoMemContext, with its constructor's and destructor's parameters)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
        : iOldMemContext(etMemContextS)
    {
        etMemContextS = memContext;
    }

    ~AutoMemContext()
    {
        etMemContextS = iOldMemContext;
    }

    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (class BSSafeSleep, the constructor, Sleep, members; the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    void Reset();

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (class BSNonReentrantSpinLock, member, Lock and Unlock with the bodies of their
// game copies; the size, 0x4): a private stand-in because the shared header declares the lock word
// only, with no Lock or Unlock
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange((long*)&uiLock, 1, 0) != 0)
        {
            sleeper.Sleep();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange((long*)&uiLock, 0);
    }

    unsigned int uiLock;
};

// the add queue's lock (AddQueueLock, src: PDB 1.10.155), a file-static the shared map does not name
extern BSNonReentrantSpinLock AddQueueLock;




namespace BSModelDB
{
    // src: PDB 1.10.155 (struct DBTraits, its nested ArgsType; the size, 0x1)
    struct DBTraits
    {
        struct ArgsType
        {
            uint8_t unknown000[0x10];
        };
    };
}

namespace BSResource
{
    // src: PDB 1.10.155 (class template EntryDB)
    template <class TTraits>
    class EntryDB
    {
    };

    // src: PDB 1.10.155 (class template EntryDBTraits, its nested struct CArgs; the size, 0x18)
    template <class TTraits, class TDB>
    class EntryDBTraits
    {
    public:
        struct CArgs
        {
            uint8_t unknown000[0x18];
        };
    };

    // src: PDB 1.10.155 (class template Entry, members; the size, 0x30)
    template <class T, class TTraits>
    class Entry
    {
    public:
        uint8_t unknown000[0x18];
        Entry* pNext;       // 18
        T Data;             // 20
        unsigned int UserFlags; // 28
    };

    // src: PDB 1.10.155 (class template RHandleType, member; the size, 0x8)
    template <class TEntry, class TDB>
    class RHandleType
    {
    public:
        TEntry* pEntry; // 00
    };
}

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: operator[],
// AddUninitialized and Add)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& aValue)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(aValue);
        return uiIndex;
    }
};

// src: PDB 1.10.155 (class, base, members, the constructor and its parameters, the nested struct
// QueuedMPS with its members; the size, 0x160)
class BSParticleSystemManager : public NiNode
{
public:
    struct QueuedMPS
    {
        QueuedMPS(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> >& aHandle,
                  BSValueNode* apValueNode, unsigned int auiParticleCap, unsigned int auiIndex, bool abAlwaysLoaded);

        BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> pEmitters; // 00
        BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > Handle; // 18
        NiPointer<BSValueNode> spValueNode;                               // 20
        unsigned int uiParticleCap;                                       // 28
        unsigned int uiIndex;                                             // 2c
        bool bAlwaysLoaded;                                               // 30
        uint8_t unknown031[0x7];
    };

    void QueueMPS(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> >& aHandle,
                  bool abAlwaysLoaded, unsigned int auiIndex, unsigned int auiParticleCap, BSValueNode* apValueNode);

    BSTArray<QueuedMPS*, BSTArrayHeapAllocator> AddQueue; // 140
    uint8_t unknown158[0x8];
};

void BSParticleSystemManager::QueueMPS(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> >& aHandle,
                                       bool abAlwaysLoaded, unsigned int auiIndex, unsigned int auiParticleCap, BSValueNode* apValueNode)
{
    AutoMemContext memContext(MC_GAME_EFFECTS, false, __FILE__, __LINE__);
    if (aHandle.pEntry)
    {
        QueuedMPS* pQueuedMPS = new QueuedMPS(aHandle, apValueNode, auiParticleCap, auiIndex, abAlwaysLoaded);
        BSAutoLock<BSNonReentrantSpinLock> autoLock(AddQueueLock);
        AddQueue.Add(pQueuedMPS);
    }
}
