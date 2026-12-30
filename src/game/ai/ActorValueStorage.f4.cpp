// Functions of game/ai/ActorValueStorage in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include "Setting.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "TESForm.h"

// @f4 0x140e25d20  game/ai/ActorValueStorage.cpp:373
namespace ns_ActorValueStorage_RemoveBaseActorValue {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the elements the functor marks, until the functor stops.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        BSTArrayIterator<T> it = begin();
        while (it != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*it, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    it = RemoveFastAt(it);
                else
                    it = RemoveAt(it);
            }
            else
                ++it;
        }
    }
};


// Scoped write lock.  src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (ActorValueInfo: a form; its form id at 0x14)
class ActorValueInfo
{
public:
    virtual ~ActorValueInfo();

    char cData08[0xc];
    unsigned int uiFormID;   // 0x14
};

// One stored actor value: the form id of its ActorValueInfo and the value.
struct ActorValueStorageEntry
{
    unsigned int uiFormID;
    float fValue;
};

// src: PC_PDB_2019 (ActorValueStorage: the base values at 0, the lock at 0x30)
class ActorValueStorage
{
public:
    void RemoveBaseActorValue(const ActorValueInfo& arInfo);

    BSTArray<ActorValueStorageEntry> BaseValues;       // 0x00
    BSTArray<ActorValueStorageEntry> ModifiedValues;   // 0x18
    BSReadWriteLock Lock;                              // 0x30
};

// Removes the base value of the actor value.
// src: PC_PDB_2019 0x140e25d20
void ActorValueStorage::RemoveBaseActorValue(const ActorValueInfo& arInfo)
{
    BSAutoWriteLock kLock(&Lock);
    BaseValues.ConditionalRemove([&](const ActorValueStorageEntry& arEntry, bool& rbRemove) -> BSContainer::ForEachResult
    {
        rbRemove = arEntry.uiFormID == arInfo.uiFormID;
        return BSContainer::Continue;
    }, false);
}
}   // namespace ns_ActorValueStorage_RemoveBaseActorValue

// @f4 0x140e25e30  game/ai/ActorValueStorage.cpp:124
namespace ns_ActorValueStorage_ClearBaseValues {

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

extern "C" __declspec(thread) uint32_t etMemContextS;

struct AutoMemContext {
    explicit AutoMemContext(uint32_t id) : prev(etMemContextS) {
        etMemContextS = id;
    }
    ~AutoMemContext() {
        etMemContextS = prev;
    }
    uint32_t prev;
};

struct Target : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint8_t unk14[0x1c];
    BSReadWriteLock lock;

    void Fn();
};

void Target::Fn() {
    AutoMemContext ctx(0x65);
    AutoWriteLock guard(&lock);
    if (data) {
        Deallocate();
        size = 0;
    }
}
}   // namespace ns_ActorValueStorage_ClearBaseValues

// @f4 0x140e25f50  game/ai/ActorValueStorage.cpp:197
namespace ns_ActorValueStorage_AddModifiers {
struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS) { etMemContextS = c; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};


class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
    BSReadWriteLock* pLock;
};

class ActorValueInfo {
public:
    char cPad[0x14];
    uint32_t uiFormID;
};

struct Modifiers {
    Modifiers() { for (int i = 0; i < 3; ++i) fModifiers[i] = 0.0f; }
    Modifiers(const Modifiers& r) { for (int i = 0; i < 3; ++i) fModifiers[i] = r.fModifiers[i]; }
    float fModifiers[3];
};

template <class K, class V>
struct BSTTuple {
    BSTTuple(const K& k) : first(k) {}
    K first;
    V second;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* begin() { if (!size) return 0; return (T*)this->data; }
    T* end() { if (!size) return 0; return (T*)this->data + size; }
    T& operator[](uint32_t i) { return ((T*)this->data)[i]; }
    uint32_t Add(const T& item) {
        BSTArrayAllocatorFunctor<A> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF) {
            T* p = (T*)this->data + uiIndex;
            if (p) new (p) T(item);
        }
        return uiIndex;
    }
};

class ActorValueStorage {
public:
    Modifiers* AddModifiers(const ActorValueInfo& arInfo);

    BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator> BaseValuesA;
    BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator> ModifiersA;
    BSReadWriteLock AVLock;
};

// src: PC_PDB_2019 0x140e25f50
Modifiers* ActorValueStorage::AddModifiers(const ActorValueInfo& arInfo)
{
    BSAutoWriteLock kLock(&AVLock);
    Modifiers* pResult = 0;
    for (BSTTuple<unsigned int, Modifiers>* p = ModifiersA.begin(), *e = ModifiersA.end(); p != e; ++p) {
        if (p->first == arInfo.uiFormID) {
            pResult = &p->second;
            break;
        }
    }
    if (!pResult) {
        MemoryContextScope kScope(0x65);
        BSTTuple<unsigned int, Modifiers> kitem(arInfo.uiFormID);
        BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>& kArray = ModifiersA;
        uint32_t uiIndex = kArray.Add(kitem);
        pResult = &ModifiersA[uiIndex].second;
    }
    return pResult;
}
}   // namespace ns_ActorValueStorage_AddModifiers

// @f4 0x140e261f0  game/ai/ActorValueStorage.cpp:240
namespace ns_ActorValueStorage_SaveGame {
// src: PC_PDB_2019, actor value array element type
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};


// src: PC_PDB_2019, actor value array type
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: reasoned name for the array's iterator bounds
    class Range {
    public:
        Range(T* first, T* last) : first(first), last(last) {}

        BSTArrayIterator<T> begin() const { return BSTArrayIterator<T>(first); }
        BSTArrayIterator<T> end() const { return BSTArrayIterator<T>(last); }

    private:
        T* first;
        T* last;
    };

    Range GetRange() {
        T* last = nullptr;
        T* first = last;
        if (this->size) {
            first = static_cast<T*>(this->data);
            last = first + this->size;
        }
        return Range(first, last);
    }

    Range GetBaseRange() {
        T* first = nullptr;
        T* last;
        if (this->size) {
            first = static_cast<T*>(this->data);
        }
        if (this->size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(this->data) + this->size;
        }
        return Range(first, last);
    }

};



// src: PC_PDB_2019, save buffer type and method names
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void SaveFormID(unsigned int formID, unsigned int offset);
    unsigned int StartVariableSizedValue();
    void SaveVariableSizedValue(unsigned int value, unsigned int offset);

    // src: reasoned name for the typed append operation
    void SaveFloat(const float& source) {
        const uint32_t currentPosition = position;
        const float value = source;
        const uint32_t nextPosition = currentPosition + static_cast<uint32_t>(sizeof(value));
        if (nextPosition > capacity) {
            ExpandBuffer(nextPosition);
        }
        *reinterpret_cast<float*>(buffer + position) = value;
        position = nextPosition;
    }

protected:
    void ExpandBuffer(unsigned int capacity);

    // src: reasoned names for the save buffer and its write cursor
    unsigned char* buffer;
    uint32_t capacity;
    uint32_t position;
};

// src: PC_PDB_2019, save buffer inheritance
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

// src: PC_PDB_2019, actor value modifier type
struct Modifiers {
    // src: reasoned name for the three modifier values
    float values[3];
};

// src: PC_PDB_2019, actor value storage layout
class ActorValueStorage {
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    BSTArray<BSTTuple<unsigned int, float>> BaseValuesA;
    BSTArray<BSTTuple<unsigned int, Modifiers>> ModifiersA;
    BSReadWriteLock AVLock;
};

// src: PC_PDB_2019 0x140e261f0
void ActorValueStorage::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(AVLock);

    const unsigned int baseValueOffset = apSaveGameBuffer->StartVariableSizedValue();
    for (const auto& entry : BaseValuesA.GetBaseRange()) {
        apSaveGameBuffer->SaveFormID(entry.first, 0);
        apSaveGameBuffer->SaveFloat(entry.second);
    }
    apSaveGameBuffer->SaveVariableSizedValue(BaseValuesA.size, baseValueOffset);

    const unsigned int modifierOffset = apSaveGameBuffer->StartVariableSizedValue();
    for (const auto& entry : ModifiersA.GetRange()) {
        apSaveGameBuffer->SaveFormID(entry.first, 0);
        for (size_t index = 0; index < 3; ++index) {
            apSaveGameBuffer->SaveFloat(entry.second.values[index]);
        }
    }
    apSaveGameBuffer->SaveVariableSizedValue(ModifiersA.size, modifierOffset);
}
}   // namespace ns_ActorValueStorage_SaveGame

// @f4 0x140e266b0  game/ai/ActorValueStorage.cpp:132
namespace ns_ActorValueStorage_ClearData {

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

extern "C" __declspec(thread) uint32_t etMemContextS;

struct AutoMemContext {
    explicit AutoMemContext(uint32_t id) : prev(etMemContextS) {
        etMemContextS = id;
    }
    ~AutoMemContext() {
        etMemContextS = prev;
    }
    uint32_t prev;
};

class Arr : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

extern "C" void ActorValueStorage_ClearBaseValues(void* self);

struct Target {
    uint8_t unk00[0x18];
    Arr arr;
    BSReadWriteLock lock;

    void Fn();
};

void Target::Fn() {
    AutoMemContext ctx(0x65);
    AutoWriteLock guard(&lock);
    arr.clear();
    ActorValueStorage_ClearBaseValues(this);
}
}   // namespace ns_ActorValueStorage_ClearData

// @f4 0x140e26990  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_Modifiers {
struct Elem { uint32_t id; uint32_t pad[3]; };
struct Inner { uint8_t pad00[0x14]; uint32_t targetId; };
struct Ctx {
    Inner* inner;
    int operator()(const Elem& e, bool& remove) const {
        remove = (e.id == inner->targetId);
        return 1;
    }
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem* Data() const { return static_cast<Elem*>(data); }

    struct Iter {
        Elem* ptr;
        Iter(Elem* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx& ctx, bool fastRemove);
};

// Iterates array entries and removes elements matching the context identifier.
// src: PC_PDB_2019 0x140e26990
void Array::ForEachRemovable(Ctx& aFunctor, bool abRemoveFast) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = aFunctor(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (abRemoveFast) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_Modifiers

// @f4 0x140e26ae0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_float {
struct Elem { uint32_t id; uint32_t pad; };
struct Inner { uint8_t pad00[0x14]; uint32_t targetId; };
struct Ctx {
    Inner* inner;
    int operator()(const Elem& e, bool& remove) const {
        remove = (e.id == inner->targetId);
        return 1;
    }
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem* Data() const { return static_cast<Elem*>(data); }

    struct Iter {
        Elem* ptr;
        Iter(Elem* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx& ctx, bool fastRemove);
};

// Iterates array entries and removes elements matching the context identifier.
// src: PC_PDB_2019 0x140e26ae0
void Array::ForEachRemovable(Ctx& aFunctor, bool abRemoveFast) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = aFunctor(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (abRemoveFast) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_float

// @f4 0x140e27040  game/ai/ActorValueStorage.cpp:286
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_LoadActorValueData_float {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after each addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and local names, layouts)

// The heap allocator's accessors, which BSTArray.h declares, with the bodies of the game's own copies (0x140011fe0,
// 0x1400248d0); the game's code inlines them.// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, SetAllocSize, Add, AddUninitialized
// and ConstructItems with their parameters); the inline members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    bool SetAllocSize(unsigned int aiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), aiAllocSize,
                                          sizeof(T));
    }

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

// src: PDB 1.10.155 (members, the constructor from the two values and the copy constructor it declares, with their
// parameters)
template <class FirstType, class SecondType>
struct BSTTuple
{
    BSTTuple(const FirstType& arFirst, const SecondType& arSecond) : First(arFirst), Second(arSecond) {}
    BSTTuple(const BSTTuple& arOtherPair) : First(arOtherPair.First), Second(arOtherPair.Second) {}

    FirstType First;
    SecondType Second;
};


// src: PDB 1.10.155 (base; the size, 0x190); a private stand-in until include/ has it
class ActorValueInfo : public TESForm
{
private:
    uint8_t unknown020[0x170];
};

// src: PDB 1.10.155 (LoadVariableSizedValue, LoadDataEndian, LoadFormID and the member template LoadFormID with their
// parameters and local); the template with the body of the game's own copy of its ActorValueInfo instance in this unit
// (0x140e27370); a private stand-in until include/ has it
class BGSLoadGameBuffer
{
public:
    unsigned int LoadVariableSizedValue();
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiElementSize);
    bool LoadFormID(unsigned int& aiFormID);

    template <class T>
    bool LoadFormID(T*& arpForm)
    {
        unsigned int iformID = 0;
        bool result = LoadFormID(iformID);
        arpForm = dynamic_cast<T*>(TESForm::GetFormByNumericID(iformID));
        return result;
    }

private:
    uint8_t unknown000[0x28];
};

// src: PDB 1.10.155 (base; the size, 0x50); a private stand-in until include/ has it
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
private:
    uint8_t unknown028[0x28];
};

namespace
{
// `anonymous namespace'::LoadValueData for a float (src: PDB 1.10.155, function and parameter names): the value read as
// one endian-swapped float
void LoadValueData(BGSLoadFormBuffer* apLoadGameBuffer, float& arIntoData)
{
    apLoadGameBuffer->LoadDataEndian(&arIntoData, sizeof(float), sizeof(float));
}
}

// `anonymous namespace'::LoadActorValueData<float> (src: PDB 1.10.155, function, parameter and local names), the
// instance for float values, under its placeholder because a function template in the anonymous namespace cannot be
// bound. Reads a count, makes room for that many more entries, then reads each actor value and its value and adds the
// pair for every actor value that still exists.
void LoadActorValueData_float(BGSLoadFormBuffer* apLoadGameBuffer,
                   BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>& arIntoData)
{
    const unsigned int count = apLoadGameBuffer->LoadVariableSizedValue();
    if (count)
    {
        const unsigned int newSize = arIntoData.size + count;
        if (newSize > arIntoData.QAllocSize())
            arIntoData.SetAllocSize(newSize);

        for (unsigned int i = 0; i < count; ++i)
        {
            const ActorValueInfo* actorValue;
            apLoadGameBuffer->LoadFormID(actorValue);
            float data;
            LoadValueData(apLoadGameBuffer, data);
            if (actorValue)
            {
                BSTTuple<unsigned int, float> kitem(actorValue->GetFormID(), data);
                arIntoData.Add(kitem);
            }
        }
    }
}
}   // namespace ns_LoadActorValueData_float
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140e271c0  game/ai/ActorValueStorage.cpp:286
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_LoadActorValueData_Modifiers {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after each addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and local names, layouts)

// The heap allocator's accessors, which BSTArray.h declares, with the bodies of the game's own copies (0x140011fe0,
// 0x1400248d0); the game's code inlines them.// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, SetAllocSize, Add, AddUninitialized
// and ConstructItems with their parameters); the inline members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    bool SetAllocSize(unsigned int aiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), aiAllocSize,
                                          sizeof(T));
    }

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

// src: PDB 1.10.155 (members, the constructor from the two values and the copy constructor it declares, with their
// parameters)
template <class FirstType, class SecondType>
struct BSTTuple
{
    BSTTuple(const FirstType& arFirst, const SecondType& arSecond) : First(arFirst), Second(arSecond) {}
    BSTTuple(const BSTTuple& arOtherPair) : First(arOtherPair.First), Second(arOtherPair.Second) {}

    FirstType First;
    SecondType Second;
};


// src: PDB 1.10.155 (base; the size, 0x190); a private stand-in until include/ has it
class ActorValueInfo : public TESForm
{
private:
    uint8_t unknown020[0x170];
};

// src: PDB 1.10.155 (LoadVariableSizedValue, LoadDataEndian, LoadFormID and the member template LoadFormID with their
// parameters and local); the template with the body of the game's own copy of its ActorValueInfo instance in this unit
// (0x140e27370); a private stand-in until include/ has it
class BGSLoadGameBuffer
{
public:
    unsigned int LoadVariableSizedValue();
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiElementSize);
    bool LoadFormID(unsigned int& aiFormID);

    template <class T>
    bool LoadFormID(T*& arpForm)
    {
        unsigned int iformID = 0;
        bool result = LoadFormID(iformID);
        arpForm = dynamic_cast<T*>(TESForm::GetFormByNumericID(iformID));
        return result;
    }

private:
    uint8_t unknown000[0x28];
};

// src: PDB 1.10.155 (member, the default and copy constructors with its parameter; the constructors with the bodies of
// the game's own copies 0x140e257e0 and 0x140e25800); a private stand-in until include/ has it
struct Modifiers
{
    Modifiers()
    {
        for (int i = 0; i < 3; ++i)
            fModifiers[i] = 0.0f;
    }

    Modifiers(const Modifiers& arThat)
    {
        for (int i = 0; i < 3; ++i)
            fModifiers[i] = arThat.fModifiers[i];
    }

    float fModifiers[3];
};

// src: PDB 1.10.155 (base; the size, 0x50); a private stand-in until include/ has it
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
private:
    uint8_t unknown028[0x28];
};

namespace
{
// `anonymous namespace'::LoadValueData for modifiers (src: PDB 1.10.155, function and parameter names): each of the
// three values read as an endian-swapped float
void LoadValueData(BGSLoadFormBuffer* apLoadGameBuffer, Modifiers& arIntoData)
{
    for (int i = 0; i < 3; ++i)
        apLoadGameBuffer->LoadDataEndian(&arIntoData.fModifiers[i], sizeof(float), sizeof(float));
}
}

// `anonymous namespace'::LoadActorValueData<Modifiers> (src: PDB 1.10.155, function, parameter and local names), the
// instance for modifier values, under its placeholder because a function template in the anonymous namespace cannot be
// bound. Reads a count, makes room for that many more entries, then reads each actor value and its value and adds the
// pair for every actor value that still exists.
void LoadActorValueData_Modifiers(BGSLoadFormBuffer* apLoadGameBuffer,
                   BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>& arIntoData)
{
    const unsigned int count = apLoadGameBuffer->LoadVariableSizedValue();
    if (count)
    {
        const unsigned int newSize = arIntoData.size + count;
        if (newSize > arIntoData.QAllocSize())
            arIntoData.SetAllocSize(newSize);

        for (unsigned int i = 0; i < count; ++i)
        {
            const ActorValueInfo* actorValue;
            apLoadGameBuffer->LoadFormID(actorValue);
            Modifiers data;
            LoadValueData(apLoadGameBuffer, data);
            if (actorValue)
            {
                BSTTuple<unsigned int, Modifiers> kitem(actorValue->GetFormID(), data);
                arIntoData.Add(kitem);
            }
        }
    }
}
}   // namespace ns_LoadActorValueData_Modifiers
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
