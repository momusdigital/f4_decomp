#include "f4_common.h"
#include <new>

// src: PC_PDB_2019 0x1420f58b0
// Scaleform HashSetBase<StateBagImpl::StatePtr>::RemoveAlt<StateType>: finds the state of that type in its natural bucket chain
// (cached hashes) and unlinks it: a chain head is replaced by the next entry, a later entry is skipped over by its
// predecessor; the freed entry is marked empty and the entry count drops.


namespace Scaleform
{
namespace GFx
{
class State
{
public:
    enum StateType
    {
        State_None
    };

    void Scaleform_RefCountImpl_Release();   // drops a reference (not bound to its name)

    uint8_t unk00[0x10];
    StateType Type;
};

class StateBagImpl
{
public:
    struct StatePtr
    {
        ~StatePtr()
        {
            if (pState)
                pState->Scaleform_RefCountImpl_Release();
        }
        bool operator==(const State::StateType& type) const { return pState->Type == type; }

        State* pState;
    };

    struct StatePtrHashOp
    {
        unsigned __int64 operator()(const State::StateType& type) const { return (unsigned __int64)type; }
    };
};
}

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    HashsetCachedEntry(const HashsetCachedEntry& e);

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    void RemoveAlt(const K& key);

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef GFx::StateBagImpl::StatePtr FormatPtr;
typedef GFx::StateBagImpl::StatePtrHashOp FormatHash;
typedef HashsetCachedEntry<FormatPtr, FormatHash> FormatEntry;

template <>
template <>
void HashSetBase<FormatPtr, FormatHash, FormatHash, AllocatorGH<FormatPtr, 2>, FormatEntry>::RemoveAlt<GFx::State::StateType>(
    const GFx::State::StateType& key)
{
    if (pTable == 0)
        return;
    unsigned __int64 hashValue = FormatHash()(key);
    __int64 index = hashValue & pTable->SizeMask;
    FormatEntry* e = &E(index);
    if (e->IsEmpty() || ((unsigned __int64)e->GetCachedHash(pTable->SizeMask) != (unsigned __int64)index))
        return;

    unsigned __int64 naturalIndex = index;
    __int64 prevIndex = -1;
    while ((e->GetCachedHash(pTable->SizeMask) != naturalIndex) || !(e->Value == key))
    {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1)
            return;
        e = &E(index);
    }

    if (naturalIndex == (unsigned __int64)index)
    {
        if (!e->IsEndOfChain())
        {
            FormatEntry* enext = &E(e->NextInChain);
            e->Clear();
            new (e) FormatEntry(*enext);
            e = enext;
        }
    }
    else
    {
        E(prevIndex).NextInChain = e->NextInChain;
    }
    e->Clear();
    pTable->EntryCount--;
}
}
