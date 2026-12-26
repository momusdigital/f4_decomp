// src/f4staging/f4blk_1426e0000_6_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x1426e62d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1426e62d0 {
#define BSTARRAY_SPECIAL_MEMBERS

class ScrapHeap;

namespace BSStringPool { struct Entry; }

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* pScrapHeap;   // guessed name
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pItems = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i) {
            pItems[i].~T();
        }
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace BSScript {

namespace BoundScript {
enum DiffType {
};

class SimpleValue {
public:
    ~SimpleValue();
    void AsArray(BSScrapArray<SimpleValue>& arArray) const;

    unsigned int eType : 16;
    DiffType eDiffType : 16;
    __int64 data[2];   // the value itself (pdb: __int64[16B])
};
}

namespace ObjBindPolicyInternal {
class CalculatePropertySizeFunctor {
    unsigned int CalculatePropertySize(const BSFixedString& asKey, const BoundScript::SimpleValue& akValue) const;
    unsigned int CalculateSingleValueSize(const BoundScript::SimpleValue& akValue) const;

    unsigned int uiSize;
};

// src: PC_PDB_2019 0x1426e62d0
unsigned int CalculatePropertySizeFunctor::CalculatePropertySize(const BSFixedString& asKey,
                                                                 const BoundScript::SimpleValue& akValue) const
{
    // the key's length plus 4
    unsigned int uiPropertySize = (unsigned int)strlen(asKey.QString()) + 4;
    switch (akValue.eType) {
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17: {
        // 11-17 are the array types (element type + 10): 4 more for the count, then the elements
        uiPropertySize += 4;
        BSScrapArray<BoundScript::SimpleValue> translatedArray;
        akValue.AsArray(translatedArray);
        switch (akValue.eType) {
        case 12:
        case 17:
            // string (12) and struct (17) arrays: each element has its own size
            for (uint32_t i = 0; i < translatedArray.size; ++i) {
                uiPropertySize += CalculateSingleValueSize(translatedArray[i]);
            }
            break;
        default: {
            // every element has the size of the first
            uint32_t uiCount = translatedArray.size;
            if (uiCount != 0) {
                uiPropertySize += uiCount * CalculateSingleValueSize(translatedArray[0]);
            }
            break;
        }
        }
        break;
    }
    default:
        uiPropertySize += CalculateSingleValueSize(akValue);
        break;
    }
    return uiPropertySize;
}
}

}
}   // namespace f4m_1426e62d0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
