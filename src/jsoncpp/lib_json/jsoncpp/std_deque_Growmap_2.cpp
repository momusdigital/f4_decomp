#include "f4_common.h"
#include <deque>

void* operator_new(size_t size);
void operator_delete_BGSAIWorldLocation(void* memory);

struct DequeElement {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

inline void* operator new(size_t size)
{
    return operator_new(size);
}

inline void operator delete(void* memory)
{
    operator_delete_BGSAIWorldLocation(memory);
}

// src: string in the executable ("deque<T> too long")
template void std::deque<DequeElement>::_Growmap(size_t);
