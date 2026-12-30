// Functions of bnet/Network/NetworkLoopArrayAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <winsock2.h>
#include <new>
#include <memory>
#include <vector>
#include <string.h>
#include <stdint.h>
#include <algorithm>
#include <xutility>

// @f4 0x1425f24b0
void bnet_ConnectionInfo_Server_dtor();
void eh_vector_destructor_iterator(void*, int, int, void (*)());

void bnet_Network_NetworkLoopArrayAllocator_dtor(void* apArg1)
{
    eh_vector_destructor_iterator(apArg1, 0xa68, 0x14, bnet_ConnectionInfo_Server_dtor);
}

// @f4 0x1425f3e70
class LargeArrayElement
{
public:
    virtual ~LargeArrayElement();
    char data[0xd588];
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// src: reasoned name (destroys each element in place, then frees the block)
void LargeArray_DestroyAndFree(void* owner, LargeArrayElement* elements, size_t count)
{
    if (count) {
        LargeArrayElement* element = elements;
        size_t remaining = count;
        do {
            if (element)
                element->~LargeArrayElement();
            ++element;
        } while (--remaining);
    }
    bnet_impl_detail_ToValue_ctor_helper(elements);
}
