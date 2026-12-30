#include "f4_common.h"
#include "Actor.h"

class ActorValueInfo;

// A damage type: the actor value that resists it follows the form header.
class BGSDamageType
{
public:
    ActorValueInfo* GetResistance() const { return pResistance; }  // src: reasoned

    unsigned char ucFormData[0x20];  // 0x00
    ActorValueInfo* pResistance;     // 0x20
};

namespace
{
// The lambda that applies each resistance as a base actor value.
struct ApplyResistances
{
    void operator()(const BGSDamageType* apType, int aiValue) const
    {
        const ActorValueInfo* pResistance = apType ? apType->GetResistance() : 0;
        if (pResistance && aiValue)
            rActor.SetBaseActorValue(*pResistance, (float)aiValue);
    }

    Actor& rActor;  // 0x00
};

// Damage type -> resistance amount, kept as a scatter table.
class ResistanceCollection
{
public:
    struct Entry
    {
        const BGSDamageType* pKey;  // 0x00
        int iValue;                 // 0x08
        Entry* pNext;               // 0x10
    };

    class const_iterator
    {
    public:
        const_iterator(const Entry* apEntry, const Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        const Entry* operator->() const { return pEntry; }
        const_iterator& operator++()
        {
            do
                ++pEntry;
            while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

        const Entry* pEntry;
        const Entry* pEnd;
    };

    const_iterator begin() const
    {
        const Entry* pEntry = 0;
        const Entry* pEnd = 0;
        if (pEntries)
        {
            pEntry = pEntries;
            pEnd = pEntries + uiCapacity;
            bool bSkipping = true;
            do
            {
                if (pEntry >= pEnd)
                    break;
                if (pEntry->pNext)
                    break;
                ++pEntry;
            } while (bSkipping);
        }
        return const_iterator(pEntry, pEnd);
    }
    const_iterator end() const
    {
        const Entry* pEnd = pEntries ? pEntries + uiCapacity : 0;
        return const_iterator(pEnd, pEnd);
    }

    void ForEach(const ApplyResistances& functor);

    unsigned int uiUnk00;    // 0x00
    unsigned int uiUnk04;    // 0x04
    unsigned int uiUnk08;    // 0x08
    unsigned int uiCapacity; // 0x0C
    unsigned int uiFree;     // 0x10
    unsigned int uiLastFree; // 0x14
    Entry* pSentinel;        // 0x18
    unsigned __int64 uiUnk20;// 0x20
    Entry* pEntries;         // 0x28
};

// ResistanceCollection::ForEach, here with the lambda that applies the resistances: calls the functor with the
// damage type and amount of every used entry.
// src: PC_PDB_2019 0x140ca82d0
void ResistanceCollection::ForEach(const ApplyResistances& functor)
{
    for (const_iterator it = begin(); it != end(); ++it)
    {
        const BGSDamageType* pType = 0;
        int iValue = 0;
        if (it.operator->())
        {
            pType = it->pKey;
            iValue = it->iValue;
        }
        functor(pType, iValue);
    }
}
}
