// Functions of game/ai/ActorValueStorage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include "Setting.h"
#include "TESFileContainer.h"
#include "TESForm.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/BSTArrayIterator.h"
#include "Modifiers.h"

// @f4 0x140e25c40  game/ai/ActorValueStorage.cpp:350
class TESFile;



class ActorValueInfo : public TESForm {};



template <class First, class Second>
struct BSTTuple {
    BSTTuple(First aFirst, Second aSecond) : first(aFirst), second(aSecond) {}
    First first;
    Second second;
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }

};


class ActorValueStorage {
public:
    void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    BSTArray<BSTTuple<unsigned int, float> > BaseValuesA;
    BSTArray<BSTTuple<unsigned int, Modifiers> > ModifiersA;
    BSReadWriteLock AVLock;
};

// src: PC_PDB_2019 0x140e25c40
void ActorValueStorage::SetBaseActorValue(const ActorValueInfo& arInfo, float afValue)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(AVLock);
    typedef BSTTuple<unsigned int, float> Entry;
    for (Entry& value : BaseValuesA) {
        if (value.first == arInfo.iFormID) {
            value.second = afValue;
            return;
        }
    }

    unsigned int formID = arInfo.iFormID;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&BaseValuesA);
    unsigned int index = BaseValuesA.AddUninitialized(allocator, BaseValuesA.capacity, sizeof(Entry));
    if (index != ~0u)
        new (static_cast<Entry*>(BaseValuesA.data) + index) Entry(formID, afValue);
}
