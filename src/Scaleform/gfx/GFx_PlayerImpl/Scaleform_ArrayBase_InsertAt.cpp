#include <stddef.h>
#include <stdint.h>
#include "shared/RefCountedObject.h"

// The block move from the C runtime; declared here so it binds to this image.
extern "C" void* memmove(void* dst, const void* src, size_t count);

// Placement new, without pulling in the CRT headers that declare the
// import-library memmove.  src: standard
inline void* operator new(size_t, void* apWhere) throw()
{
    return apWhere;
}

inline void operator delete(void*, void*) throw()
{
}


// A pointer that adds a reference when copied.  src: reasoned name
struct RefPointer {
    RefCountedObject* object;  // +0x00

    RefPointer()
        : object(0)
    {
    }

    RefPointer(const RefPointer& aOther)
    {
        if (aOther.object)
            ++aOther.object->refCount;
        object = aOther.object;
    }
};

// One stored record.  src: reasoned name
struct LevelInfo {
    uint32_t Level;        // +0x00
    RefPointer pSprite;  // +0x08
};

// The dynamic array the records live in.  src: reasoned name
struct ElementArray {
    LevelInfo* items;   // +0x00
    size_t size;      // +0x08
    size_t capacity;  // +0x10
};

// Grows or shrinks the array block.  src: reasoned name
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_LevelInfo(ElementArray* self, ElementArray* context, size_t newSize);

// Inserts a record before the given index, shifting the rest up by one.
// src: reasoned name
void ElementArray_Insert(ElementArray* self, size_t index, const LevelInfo* val)
{
    size_t oldSize = self->size;
    size_t newSize = oldSize + 1;
    Scaleform_ArrayDataBase_ResizeNoConstruct_LevelInfo(self, self, newSize);
    if (newSize > oldSize)
    {
        LevelInfo* item = self->items + oldSize;
        size_t count = newSize - oldSize;
        while (count != 0)
        {
            new (item) LevelInfo;
            ++item;
            --count;
        }
    }
    if (index < self->size - 1)
        memmove(&self->items[index + 1], &self->items[index], (self->size - index - 1) * sizeof(LevelInfo));
    new (&self->items[index]) LevelInfo(*val);
}
