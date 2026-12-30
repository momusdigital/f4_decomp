#include "f4_common.h"
#include "TESForm.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "types/ConstructFormData.h"

// src: PC_PDB_2019 0x141b107a0
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

// src: PC_PDB_2019 0x1403f4df0
class TESObjectREFR : public TESForm {
public:
    bool GetPermanentlyPersistent() const;
    // src: reasoned name for the in-game temporary flag
    unsigned char GetTemporaryBit() const
    {
        return static_cast<unsigned char>((sInGameFormFlags >> 1) & 1);
    }
};


// src: PC_PDB_2019 0x14017b730

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    // src: reasoned names from the scatter table layout
    void* allocatorState;
    Entry* entries;
};

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
    typedef Hash HashPolicy;
    typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {};

    template <class Functor>
    bool SetAt(typename Traits::Entry* entries, unsigned int hash, const typename Traits::KeyType& key,
        const typename Traits::ValueType& value, Functor& previousValue);

private:
    // src: reasoned names from the scatter table layout
    unsigned int kernelState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    typename Traits::Entry* sentinel;
};

// src: PC_PDB_2019 0x14017f450
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, private Traits::AllocatorType {
public:
    void SetAt(const typename Traits::KeyType& key, const typename Traits::ValueType& value)
    {
        const unsigned int hash = Traits::HashPolicy::Hash(key);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        while (!BSTScatterTableKernel<Traits>::SetAt(this->entries, hash, key, value, previousValue))
            Rehash();
    }

private:
    void Rehash();
};

// src: PC_PDB_2019 0x140176560
template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<Key, Value,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap {
protected:
    void SetAt(const Key& key, const Value& value)
    {
        table.SetAt(key, value);
    }

private:
    // src: reasoned name for the map state outside the scatter table
    void* mapState;
    Table<Key, Value> table;
};

class BGSConstructFormsMap : public BSTHashMap<unsigned int, ConstructFormData, BSTDefaultScatterTable> {
public:
    void AddForm(TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);

private:
    // src: reasoned names for initialization paths selected by form properties
    enum {
        kPersistentForms = 2,
        kOtherForms = 4,
        kNavMeshFormType = 0x4c  // src: PC_PDB_2019 0x140747490
    };

    unsigned int iFlags;
};

// src: PC_PDB_2019 0x140176560
void BGSConstructFormsMap::AddForm(TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags)
{
    unsigned int iformID = apForm ? apForm->iFormID : aiFormID;
    const ConstructFormData formData = { apForm, aiFlags };
    SetAt(iformID, formData);
    if (!apForm)
    {
        iFlags |= kOtherForms | kPersistentForms;
        return;
    }
    TESObjectREFR * reference = apForm->IsReference();
    const TESForm & form = * apForm;
    const auto t538 = form.cFormType;
    if (!(!(reference && reference->GetPermanentlyPersistent() && !reference->GetTemporaryBit())))
    {
        iFlags |= kPersistentForms;
        return;
    }
    if (reference || t538 == kNavMeshFormType)
    {
        iFlags |= kOtherForms;
    }
}
