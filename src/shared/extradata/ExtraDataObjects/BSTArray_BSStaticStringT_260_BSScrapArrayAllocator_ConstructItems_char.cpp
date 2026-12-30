#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "types/ScrapHeap.h"


template <int N>
class BSStaticStringT {
    char buffer[N];
    char* data;
    uint16_t length;
    uint16_t capacity;

public:
    void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(const char* string, unsigned length) throw();
    explicit BSStaticStringT(const char* string) : data(0), length(0), capacity(0) {
        BSStringT_char_260_FixedLengthMemoryManagementPol_Set(string, 0);
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class P0> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1400cd170
void BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::ConstructItems<const char*>(unsigned aiStartIndex, unsigned aiCount, const char* aP0)
{
    typedef BSStaticStringT<260> T;
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}


