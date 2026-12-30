// src/f4staging/f4blk_140b20000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"

// @f4 0x140b259a0
namespace f4m_140b259a0 {
// src: PC_PDB_2019 0x140b259a0

struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    void* unk00;
    void* unk08;
};

struct ExtraDataList {
    char unk00[0x08];
    BaseExtraList list;
    char unk18[0x08];
    BSReadWriteLock lock;
};

namespace InventoryInterface {
    class Handle {
    public:
        unsigned int id;
        Handle& operator=(const unsigned int& rhs);
    };
}

struct TargetObj {
    char unk00[0x3f0];
    InventoryInterface::Handle handle;
    unsigned int unk3f4;
};

struct ArgObj {
    char unk00[0x18];
    ExtraDataList* extraList;
};

struct ExamineFunctor {
    BSExtraData** ppData;
    TargetObj* pTarget;
    unsigned int* pNewHandle;
    unsigned int* pCounter;

    int operator()(const ArgObj& arg) const;
};

int ExamineFunctor::operator()(const ArgObj& arg) const {
    int result = 1;
    ExtraDataList* extraList = arg.extraList;
    if (extraList) {
        BSExtraData* data;
        {
            BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> lock(extraList->lock);
            data = extraList->list.GetExtraData(0x35);
        }
        if (data && *ppData && !(*ppData)->Compare(data)) {
            pTarget->handle = *pNewHandle;
            pTarget->unk3f4 = *pCounter;
            result = 0;
        }
    }
    ++(*pCounter);
    return result;
}
}   // namespace f4m_140b259a0

// @f4 0x140b25f50
namespace f4m_140b25f50 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

struct ComponentSourceEntry
{
    TESForm* pObject;
    uint32_t uiCount;

    ComponentSourceEntry(const ComponentSourceEntry& arOther)
        : pObject(arOther.pObject), uiCount(arOther.uiCount)
    {
    }
};

class ComponentSourceIterator
{
    friend class ComponentSourceArray;

public:
    ComponentSourceIterator(const ComponentSourceIterator& arOther) : pCurrent(arOther.pCurrent) {}
    ~ComponentSourceIterator() {}

    bool operator!=(const ComponentSourceIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    ComponentSourceEntry& operator*() const { return *pCurrent; }
    ComponentSourceIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    ComponentSourceIterator(ComponentSourceEntry* apItem) : pCurrent(apItem) {}

    ComponentSourceEntry* pCurrent;
};

class ComponentSourceArray : protected BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ComponentSourceIterator begin()
    {
        return ComponentSourceIterator(size == 0 ? 0 : static_cast<ComponentSourceEntry*>(this->QBuffer()));
    }

    ComponentSourceIterator end()
    {
        return ComponentSourceIterator(size == 0 ? 0 : static_cast<ComponentSourceEntry*>(this->QBuffer()) + size);
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == size)
        {
            if (this->QBuffer())
                size = 0;
        }
        else
        {
            MoveItems(this->QBuffer(), auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(ComponentSourceEntry));
            size -= auiCount;
        }
    }

    ComponentSourceIterator RemoveAt(ComponentSourceIterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - static_cast<ComponentSourceEntry*>(this->QBuffer()));
        Remove(uiIndex, 1);
        return ComponentSourceIterator(size == 0 ? 0 : static_cast<ComponentSourceEntry*>(this->QBuffer()) + uiIndex);
    }
};

struct lambda_3e5ceb78fa7dc9d54de231a5f332dd27
{
    ComponentSourceArray& componentSourcesA;

    // src: PC_PDB_2019 0x140b25f50
    BSContainer::ForEachResult operator()(TESForm* apForm, uint32_t auiCount) const;
};

// src: PC_PDB_2019 0x140b25f50
BSContainer::ForEachResult lambda_3e5ceb78fa7dc9d54de231a5f332dd27::operator()(TESForm* apForm, uint32_t auiCount) const
{
    // Q14: inlined BSTArray::ConditionalRemove loop (eContinue guard preserves the
    // conditional temporary flag) and value-copied entry decrement for exact codegen.
    BSContainer::ForEachResult eContinue = BSContainer::Continue;
    ComponentSourceArray& rSources = componentSourcesA;
    for (ComponentSourceIterator iter = rSources.begin();
         iter != rSources.end() && eContinue == BSContainer::Continue; )
    {
        ComponentSourceEntry entry = *iter;
        bool bRemove = false;
        if (entry.pObject == apForm)
        {
            entry.uiCount -= auiCount;
            bRemove = entry.uiCount == 0;
        }
        if (bRemove)
            iter = rSources.RemoveAt(iter);
        else
            ++iter;
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140b25f50
