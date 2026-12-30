// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x141634e60  bscore/BSTArray.inl:155
// An interned string.  src: RTTI / modding community
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// A 72-byte record with four strings.
struct StringRecord {
    uint64_t unk00;
    BSFixedString unk08;
    uint64_t unk10;
    BSFixedString unk18;
    uint64_t unk20;
    BSFixedString unk28;
    BSFixedString unk30;
    uint64_t unk38;
    uint64_t unk40;
};


void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);

// A scrap-heap array of string records.  src: modding community (BSScrapArray)
struct StringRecordArray : BSScrapArrayAllocator, BSTArrayBase {
    ~StringRecordArray();
};

// src: reasoned name (the destructor of a BSScrapArray of these records)
// Destroys every record, returns the block to the scrap heap and empties the array.
StringRecordArray::~StringRecordArray()
{
    if (data) {
        StringRecord* records = static_cast<StringRecord*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            records[i].~StringRecord();
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
