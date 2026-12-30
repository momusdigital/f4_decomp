// Functions of Umbra/TomeUserIdMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x1428a4190
struct Array { unsigned int* data; int count; int capacity; int Umbra_TomeUserIdMap_getIndex(unsigned int value) const; };
int Array::Umbra_TomeUserIdMap_getIndex(unsigned int value) const { for(int i=0;i<count;++i) if(data[i]==value) return i; return -1; }

// @f4 0x1428a4840
struct ObjectB
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

uint32_t Umbra_TomeUserIdMap_getSize(ObjectB* self)
{
    return self->unk08;
}

// @f4 0x1428a4e50
struct Object {
    uint32_t* values;
};

// Returns entry index of the array the object points to.
uint32_t Umbra_TomeUserIdMap_getUserId(Object* object, int32_t index)
{
    return object->values[index];
}
