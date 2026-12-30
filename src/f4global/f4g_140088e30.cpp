// src: PC_PDB_2019 0x140088e30 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, the lock policy)
#include "f4_common.h"
#include "BSExtraData.h"
// The shared header's own switch: it declares the array bases' constructors, which the game's code calls out of line.
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>

// Private stand-ins until include/ has the types.

// The heap allocator's two accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248d0); the game's code inlines them.
inline void* BSTArrayHeapAllocator::QBuffer()
{
    return data;
}

inline uint32_t BSTArrayHeapAllocator::QAllocSize() const
{
    return capacity;
}

// src: PDB 1.10.155 (the game's global new over the memory manager, and its parameter)
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_EXTRADATA = 0x5e
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum EXTRA_DATA_TYPE
{
    EXTRA_FOLLOWER = 0x1d
};

// src: PDB 1.10.155 (members and methods this function uses; the size, 0x8)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PDB 1.10.155 (Lock and Unlock with their parameter): the write-lock policy of the shared header's BSAutoLock
template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& aLock) { aLock.LockForWrite(); }
    static void Unlock(T& aLock) { aLock.UnlockWrite(); }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, operator[], Add, AddUninitialized and
// ConstructItems with their parameters); the inline members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }

    unsigned int Add(const T& aValue)
    {
        unsigned int index = AddUninitialized();
        if (index != 0xFFFFFFFF)
            ConstructItems<const T&>(index, 1, aValue);
        return index;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
    }

    template <class ItemArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, ItemArgument aP0)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0);
            ++item;
        }
    }
};

class Actor;

// src: PDB 1.10.155 (member, the constructors, the comparison; the template's two arguments as the decorated name
// needs them)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(unsigned int auiBits) : iBits(auiBits) {}

    bool operator==(const BSUntypedPointerHandle& arHandle) const { return iBits == arHandle.iBits; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (the default and copy constructors it declares)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

// hPlayer (src: PDB 1.10.155), the player's handle; a global the shared map does not name
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_145aa4390;

// src: PDB 1.10.155 (the default constructor, called out of line as the game does; the element type of the followers
// array, its members; the size, 0x30)
class ExtraFollower : public BSExtraData
{
public:
    struct FollowerInfo
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
        float fIntendedFollowDistance;
    };

    ExtraFollower();

    BSTArray<FollowerInfo, BSTArrayHeapAllocator> ActorFollowerArray;
};

// src: PDB 1.10.155 (members; the size, 0x18)
class BaseExtraList
{
public:
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PDB 1.10.155 (the reference count of the BSIntrusiveRefCounted base, members, methods and their parameters; the
// size, 0x28)
class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void AddFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, float afIntendedFollowDistance);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// Makes the actor a follower of the reference (in the game's extra data memory context, with the list locked for
// writing), unless it is the player: the follower data is made and added first if the list has none; an actor already
// among the followers has its intended follow distance replaced, any other is appended with it. The memory context's
// other arguments do not reach the code: written false, __FILE__ and __LINE__.
void ExtraDataList::AddFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, float afIntendedFollowDistance)
{
    AutoMemContext memContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> listLock(ExtraRWLock);
    if (!(ahActor == DAT_145aa4390))
    {
        ExtraFollower* pFollowerData = static_cast<ExtraFollower*>(GetExtraData(EXTRA_FOLLOWER));
        if (!pFollowerData)
        {
            pFollowerData = new ExtraFollower();
            AddExtra(pFollowerData);
        }

        BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>& arFollowers = pFollowerData->ActorFollowerArray;
        unsigned int uiIndex = 0xFFFFFFFF;
        for (unsigned int i = 0; i < arFollowers.size && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (arFollowers[i].hActor == ahActor)
                uiIndex = i;
        }

        if (uiIndex < pFollowerData->ActorFollowerArray.size)
        {
            arFollowers[uiIndex].fIntendedFollowDistance = afIntendedFollowDistance;
        }
        else
        {
            ExtraFollower::FollowerInfo kInfo;
            kInfo.hActor = ahActor;
            kInfo.fIntendedFollowDistance = afIntendedFollowDistance;
            arFollowers.Add(kInfo);
        }
    }
}

