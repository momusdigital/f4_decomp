// Functions of shared/formcomponents/BGSMod_Container in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "types/ScrapHeap.h"

// @f4 0x14004c2f0  shared/formcomponents/BGSMod_Container.cpp:601
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The level span below the highest level that still counts as epic.
extern uint32_t iLootJoyEpicCollectionLevelsAllowedBelow_uValue_str;

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pAllocator(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    ScrapHeap* pAllocator;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A random number in [aiMin, aiMax).  src: f4decomp_symbols.json
namespace BSRandom {
int Int(int aiMin, int aiMax);
}

// A position in an index array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(const uint32_t* item) : item(item) {}
    const uint32_t& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    const uint32_t* item;
};

// A BSTArray of indices on the scrap heap.  src: PC_PDB_2019 (BSScrapArray)
class Unknown_Array {
public:
    explicit Unknown_Array(uint32_t reserve)
    {
        BSTArrayBase_ctor(&base);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, reserve, sizeof(uint32_t));
    }
    ~Unknown_Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    const uint32_t* Data() const { return static_cast<const uint32_t*>(allocator.data); }
    const uint32_t& operator[](uint32_t auiIndex) const { return Data()[auiIndex]; }

    Unknown_Iterator begin() const
    {
        const uint32_t* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        const uint32_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator(last);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The settings the pick reads.
struct Unknown_Settings {
    uint32_t unk00;
    uint16_t unk04;
    bool bPreferEpic;
};

// One entry of the table the indices point into.
struct Unknown_Entry {
    void* pObject;
    uint8_t ucLevel;
};

// The table the indices point into.
struct Unknown_Table {
    Unknown_Entry* pEntries;
};

// The captures of the lambda: the settings and the table, both by reference.
struct Unknown_Lambda {
    // Picks one index of arArray at random, from the highest-level ones when epic picks are preferred.
    uint32_t BGSMod_Container_lambda_bb911f9f_operator_call(const Unknown_Array& arArray) const;

    const Unknown_Settings& settings;
    const Unknown_Table& table;
};

// src: PC_PDB_2019 0x14004c2f0 (a lambda's operator())
uint32_t Unknown_Lambda::BGSMod_Container_lambda_bb911f9f_operator_call(const Unknown_Array& arArray) const
{
    uint32_t result = 0xffffffff;
    if (settings.bPreferEpic) {
        uint32_t maxLevel = 0;
        for (auto& index : arArray) {
            uint32_t level = table.pEntries[index].ucLevel;
            if (maxLevel <= level) {
                maxLevel = level;
            }
        }
        if (maxLevel > iLootJoyEpicCollectionLevelsAllowedBelow_uValue_str) {
            uint32_t minLevel = maxLevel - iLootJoyEpicCollectionLevelsAllowedBelow_uValue_str;
            Unknown_Array epicA(arArray.base.size);
            for (auto& index : arArray) {
                uint32_t item = index;
                if (table.pEntries[item].ucLevel >= minLevel) {
                    Unknown_Functor functor;
                    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                    functor.allocator = &epicA.allocator;
                    uint32_t added = epicA.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), epicA.allocator.capacity, sizeof(uint32_t));
                    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                    if (added != 0xffffffff) {
                        uint32_t* slot = static_cast<uint32_t*>(epicA.allocator.data) + added;
                        if (slot) {
                            *slot = item;
                        }
                    }
                }
            }
            if (epicA.base.size) {
                result = epicA[BSRandom::Int(0, epicA.base.size)];
            }
        }
    }
    if (result == 0xffffffff) {
        result = arArray[BSRandom::Int(0, arArray.base.size)];
    }
    return result;
}
