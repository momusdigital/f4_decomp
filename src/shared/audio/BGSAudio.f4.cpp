// Functions of shared/audio/BGSAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <ctype.h>
#include <stdlib.h>
#include "Setting.h"
#include <new>
#include "shared/BSTArrayIterator.h"
#include "types/ScrapHeap.h"
#include "types/BGSKeyword.h"

// @f4 0x14082ffa0  shared/audio/BGSAudio.cpp:103
namespace ns_PrepareKeywordArray {

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, InitialReserve and destructor.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// src: f4decomp_symbols.json
namespace BSTArrayInternal {
void SwapElements(void* apA, void* apB, void* apTemp, uint32_t auiSize);
}


// A BSTArray on the scrap heap.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray(uint32_t auiReserve)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T* GetData() { return static_cast<T*>(pBuffer); }

    BSTArrayIterator<T> begin()
    {
        T* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<T*>(pBuffer);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(pBuffer) + size;
        }
        return BSTArrayIterator<T>(last);
    }
};

// A keyword and its rank.  src: PC_PDB_2019 BSTTuple<unsigned int,BGSKeyword const *>
struct Unknown_Tuple {
    uint32_t first;
    const BGSKeyword* second;
};

typedef BSScrapArray<Unknown_Tuple> Unknown_TupleArray;

// The lambda that orders the tuples by their ranks.
struct Unknown_Compare {
    int32_t operator()(const Unknown_Tuple& arA, const Unknown_Tuple& arB) const { return arA.first - arB.first; }
};

// ArrayQuickSortRecursive<BSTTuple<unsigned int,BGSKeyword const *>, lambda, BSScrapArrayAllocator>.
// src: PC_PDB_2019 0x140830ba0
void ArrayQuickSortRecursive_lambda_4c9e77fa(Unknown_TupleArray& arArray, const Unknown_Compare& arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex);

// Sorts the keywords by the number in their editor IDs; a later keyword replaces an earlier one of the same number.
// src: PC_PDB_2019 0x14082ffa0 (PrepareKeywordArray, in an anonymous namespace)
void PrepareKeywordArray(BSScrapArray<const BGSKeyword*>& arArrayToPrep)
{
    Unknown_TupleArray rankedKeywordA(arArrayToPrep.size);
    for (const BGSKeyword* pKeyword : arArrayToPrep) {
        const char* pID = pKeyword->GetFormEditorID();
        if (!pID) {
            pID = "";
        }
        while (!isdigit(static_cast<unsigned char>(*pID)) && *pID != '\0') {
            ++pID;
        }
        int32_t iRank = atoi(pID);
        if (iRank < 0) {
            iRank = -iRank;
        }
        uint32_t uiRank = static_cast<uint32_t>(iRank);
        uint32_t index = 0xffffffff;
        for (int32_t i = 0; static_cast<uint32_t>(i) < rankedKeywordA.size && index == 0xffffffff; ++i) {
            if (rankedKeywordA.GetData()[i].first == uiRank) {
                index = i;
            }
        }
        if (index != 0xffffffff) {
            rankedKeywordA.GetData()[index].second = pKeyword;
        } else {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = &rankedKeywordA;
            uint32_t slotIndex = rankedKeywordA.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), rankedKeywordA.uiAllocSize, sizeof(Unknown_Tuple));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (slotIndex != 0xffffffff) {
                Unknown_Tuple* slot = rankedKeywordA.GetData() + slotIndex;
                if (slot) {
                    slot->first = uiRank;
                    slot->second = pKeyword;
                }
            }
        }
    }
    {
        Unknown_Compare kCompare = {};
        if (rankedKeywordA.size > 1) {
            uint32_t uiEnd = rankedKeywordA.size - 1;
            if (0 < uiEnd) {
                uint32_t i = 0;
                uint32_t j = uiEnd;
                const Unknown_Tuple& kPivot = rankedKeywordA.GetData()[0];
                while (i < j) {
                    while (i < j && kCompare(kPivot, rankedKeywordA.GetData()[j]) > 0) {
                        --j;
                    }
                    while (i < j && kCompare(kPivot, rankedKeywordA.GetData()[i]) <= 0) {
                        ++i;
                    }
                    if (i < j) {
                        Unknown_Tuple kTemp;
                        BSTArrayInternal::SwapElements(&rankedKeywordA.GetData()[i], &rankedKeywordA.GetData()[j], &kTemp, sizeof(Unknown_Tuple));
                    }
                }
                Unknown_Tuple kTemp;
                BSTArrayInternal::SwapElements(&rankedKeywordA.GetData()[0], &rankedKeywordA.GetData()[j], &kTemp, sizeof(Unknown_Tuple));
                uint32_t uiPivot = j;
                if (uiPivot > 0) {
                    ArrayQuickSortRecursive_lambda_4c9e77fa(rankedKeywordA, kCompare, 0, uiPivot - 1);
                }
                if (uiPivot < rankedKeywordA.size - 1) {
                    ArrayQuickSortRecursive_lambda_4c9e77fa(rankedKeywordA, kCompare, uiPivot + 1, uiEnd);
                }
            }
        }
    }
    if (arArrayToPrep.pBuffer) {
        arArrayToPrep.Deallocate();
        arArrayToPrep.size = 0;
    }
    for (BSTArrayIterator<Unknown_Tuple> it = rankedKeywordA.begin(), last = rankedKeywordA.end(); it != last; ++it) {
        Unknown_Functor addFunctor;
        addFunctor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        addFunctor.allocator = &arArrayToPrep;
        uint32_t index = arArrayToPrep.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(addFunctor), arArrayToPrep.uiAllocSize, sizeof(const BGSKeyword*));
        addFunctor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            const BGSKeyword** slot = arArrayToPrep.GetData() + index;
            if (slot) {
                *slot = (*it).second;
            }
        }
    }
}
}   // namespace ns_PrepareKeywordArray

// @f4 0x140831af0  shared/audio/BGSAudio.cpp:160
namespace ns_KeywordStringSearchNode_AddChild {
class BGSKeyword;

extern char MemoryManager_Instance_cbuffer[];       // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence; // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

// Scope guard name inferred from its use.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

private:
    uint32_t previous;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }

    unsigned int Add(const T& item)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned int index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != ~0u)
            new (static_cast<T*>(data) + index) T(item);
        return index;
    }
};

namespace
{
class KeywordStringSearchNode
{
public:
    explicit KeywordStringSearchNode(const BGSKeyword* keyword) :
        pKeyword(keyword), uiUnknown20(0) {}

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

    unsigned int AddChild(const BGSKeyword* apKeyword);

private:
    BSTArray<KeywordStringSearchNode*> children; // name inferred
    const BGSKeyword* pKeyword; // name inferred
    uint64_t uiUnknown20; // meaning unknown
};

// src: PC_PDB_2019 0x140831af0
unsigned int KeywordStringSearchNode::AddChild(const BGSKeyword* apKeyword)
{
    MemoryContextScope context(47);
    return children.Add(new KeywordStringSearchNode(apKeyword));
}
}
}   // namespace ns_KeywordStringSearchNode_AddChild
