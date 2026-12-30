#include "f4_common.h"

void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

struct PlacementTag;
inline void* operator new(size_t, PlacementTag* p) { return p; }
inline void operator delete(void*, PlacementTag*) {}

struct BGSGamebryoSequenceTrigger
{
    char data[24];
    BGSGamebryoSequenceTrigger(const BGSGamebryoSequenceTrigger* src);
};

struct LocalArray
{
    BGSGamebryoSequenceTrigger* data;       // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c

    void hkArrayBase_BGSGamebryoSequenceTrigger_pushBack(void* allocator, const BGSGamebryoSequenceTrigger* value);
};


void LocalArray::hkArrayBase_BGSGamebryoSequenceTrigger_pushBack(void* alloc, const BGSGamebryoSequenceTrigger* t)
{
    if (size == (int)(capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, this, 24);
    new ((PlacementTag*)&data[size]) BGSGamebryoSequenceTrigger(t);
    ++size;
}
