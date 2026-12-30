// Functions of bnet/RefCount in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <algorithm>
#include <cstring>

// @f4 0x1425e9720
extern void* bnet_impl_RefCount_vftable[]; // ??_7RefCount@_impl@bnet@@6B@

namespace bnet
{
    namespace _impl
    {
        // src: RTTI (bnet::_impl::RefCount: a vtable and an atomic count)
        struct RefCount
        {
            void bnet_impl_RefCount_dtor(); // destructor body

            void**        vtable; // 0x00
            volatile long count;  // 0x08
        };

        // Reinstalls the vtable and reads the count atomically (a fence on the way out).
        void RefCount::bnet_impl_RefCount_dtor()
        {
            vtable = bnet_impl_RefCount_vftable;
            _InterlockedOr(&count, 0);
        }
    }
}
