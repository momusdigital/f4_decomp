#include "f4_common.h"
#include "BSTArray.h"
#include "ActorValueOwner.h"
#include "BSTSingletonImplicit.h"

// The dynamic array, with the iteration members this function inlines.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const
    {
        const T* pFirst = 0;
        if (size)
            pFirst = static_cast<const T*>(data);
        return const_iterator(pFirst);
    }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class ActorValueInfo
{
public:
    enum Flags
    {
        DOES_NOT_RECOVER = 0x10000000
    };

    bool IsFlagSet(Flags aeFlag) const { return (uFlags & aeFlag) != 0; }

    uint8_t unknown000[0x16c];
    uint32_t uFlags;    // 16c
};

class ActorValue
{
public:
    uint8_t unknown000[0x178];
    ActorValueInfo* pPERCEPTION_CONDITION;                                    // 178
    uint8_t unknown180[0x2b8];
    BSTArray<ActorValueInfo*, BSTArrayHeapAllocator> ConditionActorValuesA;   // 438
};


class Actor
{
public:
    void RestoreCondition(float afSecondsElapsed);
    bool UpdateRegenDelay(const ActorValueInfo& arInfo, float afSecondsElapsed);
    float GetRestoreActorValueRate(const ActorValueInfo& arInfo);

    uint8_t unknown000[0x58];
    ActorValueOwner AVOwner;    // 058
};

// Holds the elapsed time of one restore step.
struct RestoreStep
{
    RestoreStep(float afSeconds) : fSeconds(afSeconds) {}

    float fSeconds;
};

// Restores one condition value; refers to the elapsed time of the caller.
struct RestoreFunctor
{
    RestoreFunctor(Actor* apActor, float& arfSecondsElapsed) : pActor(apActor), rfSecondsElapsed(arfSecondsElapsed) {}

    bool operator()(ActorValueInfo* apInfo) const
    {
        if (!apInfo->IsFlagSet(ActorValueInfo::DOES_NOT_RECOVER))
        {
            const RestoreStep kStep(rfSecondsElapsed);    // Q14: wrapper object fixes the multiply operand order
            float fRate = pActor->GetRestoreActorValueRate(*apInfo);
            if (fRate > 0.0f)
                pActor->AVOwner.RestoreActorValue(*apInfo, kStep.fSeconds * fRate);
        }
        return true;
    }

    Actor* pActor;
    float& rfSecondsElapsed;
};

// src: PC_PDB_2019 0x140df6370
void Actor::RestoreCondition(float afSecondsElapsed)
{
    if (UpdateRegenDelay(*BSTSingletonImplicit<ActorValue>::QInstance().pPERCEPTION_CONDITION, afSecondsElapsed))
        return;

    RestoreFunctor restore(this, afSecondsElapsed);
    const BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>& kValues = BSTSingletonImplicit<ActorValue>::QInstance().ConditionActorValuesA;
    RestoreFunctor kFunctor = restore;    // Q14: second copy of the functor, as when passed by value
    for (BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>::const_iterator it = kValues.begin(), itEnd = kValues.end(); it != itEnd; ++it)
    {
        if (*it && !kFunctor(*it))
            break;
    }
}
