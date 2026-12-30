#include "f4_common.h"
#include <pshpack4.h>

struct Entry
{
    uint32_t unknown000;
    uint64_t unknown004;
};

#include <poppack.h>

struct Object
{
    Entry* entries;
};

void BSTArray_ConstructDefaultItems_BSProceduralGeometry(Object* object, uint32_t aiStartIndex, uint32_t aiCount)
{
    uint64_t elementIndex = aiStartIndex;
    Entry* entry = object->entries + elementIndex;
    if (aiCount != 0)
    {
        uint64_t remaining = aiCount;
        uint64_t zero = 0;
        do
        {
            if (entry != nullptr)
            {
                entry->unknown000 = 0xffffffff;
                entry->unknown004 = zero;
            }
            ++entry;
        } while (--remaining != 0);
    }
}
