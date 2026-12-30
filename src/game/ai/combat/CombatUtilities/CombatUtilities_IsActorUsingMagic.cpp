#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "Actor.h"
#include "types/TBO_InstanceData.h"

// src: modding community (weapon instance data and staff type)
class TESObjectWEAP : public TESForm
{
public:
    char cUnk020[0x178];   // the weapon's components, not used here
    struct InstanceData
    {
        char cUnk000[0x137];
        unsigned char weaponType;   // +0x137
    };
    InstanceData weaponData;
    enum { kStaff = 8 };
};


// src: PC_PDB_2019 (constructor); fields from the object instance layout
class BGSObjectInstance
{
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

// src: PC_PDB_2019 0x1410be7e0; trailing equipped-item data is opaque here.
class EquippedItem : public BGSObjectInstance
{
public:
    void* pEquipData[3];   // the equipment slot data, not used here
};

class CombatUtilities
{
public:
    static bool IsActorUsingMagic(Actor* apActor);
    static bool IsOffensiveItem(const BGSObjectInstance& item); // src: PC_PDB_2019 0x1410b8170
};

// src: modding community (form IDs)
enum MagicFormType
{
    kSpell = 0x19,
    kScroll = 0x1a,
    kWeapon = 0x2b,
    kShout = 0x7b
};

// src: PC_PDB_2019 0x1410be7e0 (return type)
namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

// src: PC_PDB_2019 0x1410be7e0 (functor); flags named for their form checks.
struct CheckMagicFunctor
{
    enum Flag
    {
        kCheckSpell = 0,
        kCheckShout = 1,
        kCheckStaff = 2,
        kCheckScroll = 3,
        kAllMagicTypes = (1 << kCheckSpell) | (1 << kCheckShout) | (1 << kCheckStaff) | (1 << kCheckScroll)
    };

    // The result is kept in the sign bit of the packed flags.
    union
    {
        unsigned int flags;
        struct
        {
            unsigned int spell : 1;
            unsigned int shout : 1;
            unsigned int staff : 1;
            unsigned int scroll : 1;
            unsigned int : 27;
            signed int found : 1;
        } bits;
    };

    void SetFound(bool found)
    {
        if (found)
            bits.found = -1;
        else
            bits.found = 0;
    }

    bool IsSet(unsigned int bit) const
    {
        return ((flags >> bit) & 1) != 0;
    }

    __forceinline BSContainer::ForEachResult operator()(const EquippedItem& item)
    {
        if (CombatUtilities::IsOffensiveItem(item)) {
            const TESForm* object = item.object;
            switch (object->cFormType) {
            case kSpell:
                SetFound(IsSet(kCheckSpell));
                break;
            case kScroll:
                SetFound(IsSet(kCheckScroll));
                break;
            case kWeapon:
                SetFound(IsSet(kCheckStaff) &&
                    static_cast<const TESObjectWEAP*>(object)->weaponData.weaponType == TESObjectWEAP::kStaff);
                break;
            case kShout:
                SetFound(IsSet(kCheckShout));
                break;
            }
        }
        return static_cast<int>(flags) < 0 ? BSContainer::kStop : BSContainer::kContinue;
    }
};

template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

// src: PC_PDB_2019 0x1410bd540
class EquippedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const EquippedItem> const_iterator;
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const EquippedItem*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const EquippedItem*>(data) + size); }

    template <class Visitor>
    __forceinline BSContainer::ForEachResult ForEach(Visitor& visitor) const
    {
        for (const EquippedItem& item : *this) {
            if (visitor(item) == BSContainer::kStop)
                return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

class AIProcess;
extern "C" BSSpinLock* AIProcess_GetEquippedItemArrayLock(AIProcess* process);
extern "C" const EquippedItemArray* AIProcess_GetEquippedItemArray(AIProcess* process);

class AIProcess
{
public:
    // src: reasoned from the equipped-item accessor calls
    template <class Visitor>
    __forceinline void ForEachEquippedItem(Visitor& visitor)
    {
        BSAutoLock<BSSpinLock> locker(AIProcess_GetEquippedItemArrayLock(this));
        const EquippedItemArray* items = AIProcess_GetEquippedItemArray(this);
        if (items)
            items->ForEach(visitor);
    }
};

// src: PC_PDB_2019 0x1410b1ef0
bool CombatUtilities::IsActorUsingMagic(Actor* apActor)
{
    bool found = false;
    if (apActor) {
        AIProcess* process = apActor->pCurrentProcess;
        if (process) {
            CheckMagicFunctor functor = {CheckMagicFunctor::kAllMagicTypes};
            process->ForEachEquippedItem(functor);
            found = functor.bits.found != 0;
        }
    }
    return found;
}
