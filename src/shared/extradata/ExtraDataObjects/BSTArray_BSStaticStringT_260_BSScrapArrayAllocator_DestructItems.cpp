#include "BSTArray.h"
#include "BSScrapArray.h"
#include "shared/BSStaticStringT.h"

class ScrapHeap;


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x1400d9610
void BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSStaticStringT<260> String;
    String* first = static_cast<String*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~String();
}
