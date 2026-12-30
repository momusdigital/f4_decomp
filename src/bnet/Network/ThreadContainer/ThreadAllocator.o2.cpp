// Functions of bnet/Network/ThreadContainer/ThreadAllocator in the original source (src: PDB 1.10.155).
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

// @f4 0x1425f2580
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void bnet_Network_ThreadContainer_ThreadOptions_dtor(void*);

void bnet_Network_ThreadContainer_ThreadAllocator_dtor(Object* apArg1)
{
    bnet_Network_ThreadContainer_ThreadOptions_dtor(&apArg1->m10);
}

// @f4 0x1425f3ed0
extern "C" void bnet_Thread_dtor(void* self);
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

extern "C" void bnet_Network_ThreadContainer_ThreadAllocator_DeleteArray(void* a, void* b, uint64_t count)
{
    if (count != 0) {
        uint8_t* p = static_cast<uint8_t*>(b);
        do {
            if (p != nullptr) {
                bnet_Thread_dtor(p);
            }
            p += 0x20;
            --count;
        } while (count != 0);
    }
    void (*fn)(void*) = reinterpret_cast<void (*)(void*)>(bnet_impl_detail_ToValue_ctor_helper);
    fn(b);
}
