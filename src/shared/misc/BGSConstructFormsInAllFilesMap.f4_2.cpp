// Functions of shared/misc/BGSConstructFormsInAllFilesMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x140178c50  shared/misc/BGSConstructFormsInAllFilesMap.cpp:1164
// Destructor: runs the cleanup of its own state, releases three arrays in reverse order,
// then the base part that sits after the first word.

void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();
void BGSConstructFormsInAllFilesMap_Clear(void* self) throw();

class Base_BSTScatterTableBase_dtor_BGSConstructFormsInFileMap {
public:
    ~Base_BSTScatterTableBase_dtor_BGSConstructFormsInFileMap() throw();
    uint8_t unk[0x28];
};

struct CueArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    ~CueArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

class Holder {
public:
    ~Holder() throw();
    uint64_t unk00;
    Base_BSTScatterTableBase_dtor_BGSConstructFormsInFileMap part;  // +0x08
    CueArray arrays[3];       // +0x30
};

Holder::~Holder() throw()
{
    BGSConstructFormsInAllFilesMap_Clear(this);
}
