// Functions of Havok/common/base/reflection/registry/hkTypeInfoRegistry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1ef0  Havok/common/base/reflection/registry/hkTypeInfoRegistry.cpp:12
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkTypeInfoRegistry_m_next;
    extern float hkSingletonRegisterhkTypeInfoRegistry;
}

void init_hkSingletonRegisterhkTypeInfoRegistry() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkTypeInfoRegistry_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkTypeInfoRegistry;
}
