#include "BSTArray.h"
#include <new>
#include "types/ScrapHeap.h"

class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};


template<unsigned short N>
class BSStaticStringT {
    char buffer[N];
    char* data;
    unsigned short size;
    unsigned short capacity;
    bool BSStringT_char_260_FixedLengthMemoryManagementPol_Set(const char*, size_t);

public:
    BSStaticStringT(const BSStaticStringT& other) : data(0), size(0), capacity(0)
    {
        BSStringT_char_260_FixedLengthMemoryManagementPol_Set(other.data ? other.data : "", 0);
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1404327d0
void BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::ConstructItems<const BSStaticStringT<260>&>(
    unsigned aiStartIndex, unsigned aiCount, const BSStaticStringT<260>& aP0)
{
    BSStaticStringT<260>* next = static_cast<BSStaticStringT<260>*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSStaticStringT<260>(aP0);
}
