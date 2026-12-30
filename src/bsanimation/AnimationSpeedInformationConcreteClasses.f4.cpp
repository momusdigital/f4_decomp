// Functions of bsanimation/AnimationSpeedInformationConcreteClasses in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "shared/AnimationSpeedContour.h"
#include "shared/BSTArrayConstIterator.h"

// @f4 0x1416eecb0  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:42
namespace ns_AnimationSpeedInformationConcreteClasses_InitSDM {
// src: PC_PDB_2019 0x1416eecb0 (function name)
// src: PDB 1.10.155 (class, struct, member, method and namespace names, the statics' names, layouts, virtual slots;
// the factory, creator, singleton and scatter-table templates; the three class-name strings)

// src: PDB 1.10.155 (member)
struct BSStringPool
{
    struct Entry;
};

// src: PDB 1.10.155 (namespace and function names)
namespace BSCRC32
{
    void GenerateCRC(unsigned int&, unsigned __int64, unsigned int);
}

class IndividualClipAnimationSpeedContour;
class SpeedSampledAnimationSpeedContour;
class CollectionAnimationSpeedContour;

// src: PDB 1.10.155 (struct, virtual destructor, slots 1 and 2): makes and frees objects of one family
template <class Made>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual Made* Create() const = 0;
    virtual void Destroy(const Made*) const = 0;
};

// src: PDB 1.10.155 (struct, base, slots 1 and 2): the creator of one class of the family
template <class Concrete, class Made>
struct BSTDerivedCreator : public IBSTCreator<Made>
{
    virtual Made* Create() const;
    virtual void Destroy(const Made*) const;
};

// src: PDB 1.10.155 (struct names)
template <class Keyed, class Stored>
struct BSTScatterTableDefaultKVStorage;
template <class Keyed, class Stored, template <class, class> class Storage>
struct BSTScatterTableEntry;

// src: PDB 1.10.155 (struct, Hash)
template <class Keyed>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const Keyed& key) const;
};

// a string's hash is the CRC of its pool entry
template <>
inline unsigned int BSTScatterTableDefaultHashPolicy<BSFixedString>::Hash(const BSFixedString& key) const
{
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key.pData), 0);
    return crc;
}

// src: PDB 1.10.155 (struct): the types a scatter table is built from
template <class Keyed, class Stored, template <class, class> class Storage, class HashPolicy, class Store,
    unsigned int Capacity>
struct BSTScatterTableTraits
{
    typedef Keyed KeyType;
    typedef Stored ValueType;
    typedef HashPolicy HashPolicyType;
    typedef Store StoreType;
    typedef BSTScatterTableEntry<Keyed, Stored, Storage> EntryType;
    enum { CapacityValue = Capacity };
};

// src: PDB 1.10.155 (class, bases, members, SetAt and its functor)
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicyType
{
public:
    struct NoOpPreviousValueFunctor
    {
    };

    template <class OnPrevious>
    bool SetAt(typename Traits::EntryType*, unsigned int, const typename Traits::KeyType&,
        const typename Traits::ValueType&, OnPrevious&);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::EntryType* pTerminator;
};

// src: PDB 1.10.155 (class, bases, member, SetAtImpl, Rehash): a scatter table over its own entry storage (its
// allocator base, which holds the entries, is the range unknown018)
template <class Traits>
class BSTScatterTableBase : protected BSTScatterTableKernel<Traits>
{
public:
    // a full table grows and tries again
    bool SetAtImpl(const typename Traits::KeyType& key, const typename Traits::ValueType& value)
    {
        const unsigned int hash = this->Hash(key);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previous;
        while (!this->SetAt(pTable, hash, key, value, previous))
            Rehash();
        return true;
    }

    uint8_t unknown018[Traits::CapacityValue * 0x18];
    typename Traits::EntryType* pTable;

private:
    void Rehash();
};

// src: PDB 1.10.155 (class, base)
template <class Keyed, class Stored, template <class, class> class Storage, template <class> class HashPolicy,
    template <class> class Store, unsigned int Capacity>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<Keyed, Stored, Storage, HashPolicy<Keyed>,
                            Store<BSTScatterTableEntry<Keyed, Stored, Storage> >, Capacity> >
{
};

// src: PDB 1.10.155 (class, the nested Allocator and ScatterTableType): a table whose entries live inside it
template <class Keyed, class Stored, unsigned int Capacity, template <class> class HashPolicy>
class BSTStaticHashMapBase
{
public:
    // the entries' storage, inside the table (the table base's range unknown018)
    template <class Entry>
    struct Allocator;

    template <class TableKey, class TableValue>
    struct ScatterTableType
        : public BSTScatterTable<TableKey, TableValue, BSTScatterTableDefaultKVStorage, HashPolicy, Allocator, Capacity>
    {
    };
};

// src: PDB 1.10.155 (struct)
template <class Keyed, class Stored, class Table>
struct BSTHashMapTraits
{
    typedef Keyed KeyType;
    typedef Stored ValueType;
    typedef Table TableType;
};

// src: PDB 1.10.155 (class, bases, SetAt)
template <class Traits>
class BSTHashMapBase : public Traits, private Traits::TableType
{
public:
    bool SetAt(const typename Traits::KeyType& key, const typename Traits::ValueType& value)
    {
        return this->SetAtImpl(key, value);
    }
};

// src: PDB 1.10.155 (class, base)
template <class Keyed, class Stored, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Keyed, Stored, Table<Keyed, Stored> > >
{
};

// src: PDB 1.10.155 (class, base)
template <class Keyed, class Stored, unsigned int Capacity, template <class> class HashPolicy>
class BSTStaticHashMap
    : public BSTHashMap<Keyed, Stored, BSTStaticHashMapBase<Keyed, Stored, Capacity, HashPolicy>::template ScatterTableType>
{
};

// src: PDB 1.10.155 (class, QInstance)
template <class Single>
class BSTSingletonImplicit
{
public:
    static Single& QInstance();
};

// src: PDB 1.10.155 (class, base, member, RegisterFactory): the creators of a family by name
template <class Keyed, class Creator, unsigned int Capacity, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Keyed, Creator, Capacity, Singleton> >
{
public:
    bool RegisterFactory(const Keyed& name, const Creator* creator) { return Factories.SetAt(name, creator); }

    BSTStaticHashMap<Keyed, const Creator*, Capacity, BSTScatterTableDefaultHashPolicy> Factories;
};

// src: PDB 1.10.155 (class, base)
template <class Keyed, class Made, unsigned int Capacity>
class BSTCreateFactoryManager : public BSTFactoryManager<Keyed, IBSTCreator<Made>, Capacity, BSTSingletonImplicit>
{
public:
    typedef Made MadeType;
};

// src: PDB 1.10.155 (class, base, constructor): a creator that registers itself under a name when built
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator
{
public:
    AutoRegisterFactory(const BSFixedString& name) { Manager::QInstance().RegisterFactory(name, this); }
};

// src: PDB 1.10.155 (struct, base, constructor)
template <class Concrete, class Manager>
struct AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Concrete, typename Manager::MadeType>, Manager>
{
    AutoRegisterCreator(const BSFixedString& name)
        : AutoRegisterFactory<BSTDerivedCreator<Concrete, typename Manager::MadeType>, Manager>(name)
    {
    }
};

typedef BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32> AnimationSpeedContourFactory;

extern BSFixedString IndividualClipAnimationSpeedContourNameSC;   // IndividualClipAnimationSpeedContourNameSC (src: PDB 1.10.155)
extern BSFixedString SpeedSampledAnimationSpeedContourNameSC;   // SpeedSampledAnimationSpeedContourNameSC (src: PDB 1.10.155)
extern BSFixedString CollectionAnimationSpeedContourNameSC;   // CollectionAnimationSpeedContourNameSC (src: PDB 1.10.155)

// src: PC_PDB_2019 0x1416eecb0 (namespace and function name)
namespace AnimationSpeedInformationConcreteClasses
{
    void InitSDM();
}

extern unsigned int S1_AnimationSpeedInformationConcreteClasses;   // InitSDM's guard bits, one for each of its statics
// src: PDB 1.10.155 (the three statics' names)
extern AutoRegisterCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContourFactory> registerIndividualClipAnimationSpeedContour;   // registerIndividualClipAnimationSpeedContour
extern AutoRegisterCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContourFactory> registerSpeedSampledAnimationSpeedContour;     // registerSpeedSampledAnimationSpeedContour
extern AutoRegisterCreator<CollectionAnimationSpeedContour, AnimationSpeedContourFactory> registerCollectionAnimationSpeedContour;       // registerCollectionAnimationSpeedContour
void atexit_AnimationSpeedInformationConcreteClasses_InitSDM_registerIndividualClipAnimationSpeedContour();   // registerIndividualClipAnimationSpeedContour's destructor, run at exit
void atexit_AnimationSpeedInformationConcreteClasses_InitSDM_registerSpeedSampledAnimationSpeedContour();   // registerSpeedSampledAnimationSpeedContour's destructor, run at exit
void atexit_AnimationSpeedInformationConcreteClasses_InitSDM_registerCollectionAnimationSpeedContour();   // registerCollectionAnimationSpeedContour's destructor, run at exit

// Registers the creators of the three speed contour classes with the contour factory, once.
// The function-local statics of this function, written out as the compiler generates them (guard bit, construction,
// registration), because the checker binds only placeholders.
void AnimationSpeedInformationConcreteClasses::InitSDM()
{
    if ((S1_AnimationSpeedInformationConcreteClasses & 1) == 0)
    {
        S1_AnimationSpeedInformationConcreteClasses |= 1;
        new (&registerIndividualClipAnimationSpeedContour) AutoRegisterCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContourFactory>(
            IndividualClipAnimationSpeedContourNameSC);
        atexit(atexit_AnimationSpeedInformationConcreteClasses_InitSDM_registerIndividualClipAnimationSpeedContour);
    }
    if ((S1_AnimationSpeedInformationConcreteClasses & 2) == 0)
    {
        S1_AnimationSpeedInformationConcreteClasses |= 2;
        new (&registerSpeedSampledAnimationSpeedContour) AutoRegisterCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContourFactory>(
            SpeedSampledAnimationSpeedContourNameSC);
        atexit(atexit_AnimationSpeedInformationConcreteClasses_InitSDM_registerSpeedSampledAnimationSpeedContour);
    }
    if ((S1_AnimationSpeedInformationConcreteClasses & 4) == 0)
    {
        S1_AnimationSpeedInformationConcreteClasses |= 4;
        new (&registerCollectionAnimationSpeedContour) AutoRegisterCreator<CollectionAnimationSpeedContour, AnimationSpeedContourFactory>(
            CollectionAnimationSpeedContourNameSC);
        atexit(atexit_AnimationSpeedInformationConcreteClasses_InitSDM_registerCollectionAnimationSpeedContour);
    }
}
}   // namespace ns_AnimationSpeedInformationConcreteClasses_InitSDM

// @f4 0x1416f0dd0  bscore/BSTArray.inl:219
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

namespace AnimationSpeedInformationTypes {
struct RequestedSpeed {
    float value;
};
}

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;

    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const {
        if (!size) return nullptr;
        return static_cast<const T*>(this->data);
    }
    BSTArrayConstIterator<T> end() const {
        return size ? static_cast<const T*>(this->data) + size : nullptr;
    }
    bool SetAllocSize(uint32_t count) {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase::SetAllocSize(allocator, this->capacity, count, sizeof(T));
    }
    uint32_t Add(const T& item) {
        uint32_t index = AddUninitialized();
        if (index != UINT32_MAX)
            ConstructItems(index, 1, item);
        return index;
    }
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

private:
    uint32_t AddUninitialized() {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase::AddUninitialized(allocator, this->capacity, sizeof(T));
    }
    void ConstructItems(uint32_t index, uint32_t count, const T& item) {
        T* slot = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i, ++slot)
            new (slot) T(item);
    }
};

// src: PC_PDB_2019 0x1416f0dd0
template <>
template <>
bool BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>::AppendTo<
    BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>(
    BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>& arDestArray) const
{
    const uint32_t needed = size + arDestArray.size;
    const bool reserved = arDestArray.capacity >= needed || arDestArray.SetAllocSize(needed);
    if (reserved) {
        for (const auto& item : *this)
            arDestArray.Add(item);
    }
    return reserved;
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
