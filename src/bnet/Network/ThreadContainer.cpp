// Functions of bnet/Network/ThreadContainer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <winsock2.h>
#include <new>
#include <memory>
#include <vector>
#include <string.h>
#include <utility>
#include <type_traits>
#include <windows.h>

// @f4 0x1425f2590
namespace ns_bnet_Network_ThreadContainer_dtor {
extern void bnet_Network_ThreadContainer_Join(void*);

struct Holder {
    ~Holder();
};

struct bnet_Network_ThreadContainer_dtor : Holder {
    ~bnet_Network_ThreadContainer_dtor();
};

bnet_Network_ThreadContainer_dtor::~bnet_Network_ThreadContainer_dtor()
{
    bnet_Network_ThreadContainer_Join(this);
}
}   // namespace ns_bnet_Network_ThreadContainer_dtor

// @f4 0x1425f4c10
namespace ns_bnet_Network_ThreadContainer_Join {
extern "C" void bnet_Thread_join(void* self);
extern "C" void bnet_Thread_dtor(void* self);
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    uint8_t unk00[0x88];
    uint64_t count;
    uint8_t* data;
};

extern "C" void bnet_Network_ThreadContainer_Join(Cls* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        uint64_t off = 0;
        do {
            bnet_Thread_join(self->data + off);
            ++i;
            off += 0x20;
        } while (i < self->count);
    }
    uint8_t* data = self->data;
    if (data != nullptr) {
        uint64_t n = self->count;
        if (n != 0) {
            uint8_t* p = data;
            do {
                if (p != nullptr) {
                    bnet_Thread_dtor(p);
                }
                p += 0x20;
                --n;
            } while (n != 0);
        }
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(data);
    }
    self->data = nullptr;
    self->count = 0;
}
}   // namespace ns_bnet_Network_ThreadContainer_Join
