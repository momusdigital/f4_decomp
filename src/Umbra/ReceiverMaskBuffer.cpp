// Functions of Umbra/ReceiverMaskBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <cstdint>
#include <algorithm>

// @f4 0x1428a8460
extern "C" void Umbra_ImpReceiverMaskBuffer_operator_assign(uint64_t a, uint64_t b);

extern "C" uint64_t Umbra_ReceiverMaskBuffer_ctor(uint64_t self, uint64_t param)
{
    uint64_t a = 0;
    uint64_t b;
    if (param == 0) {
        b = 0;
    } else {
        b = (param + 1) & 0xFFFFFFFFFFFFFFFEULL;
    }
    if (self != 0) {
        a = (self + 1) & 0xFFFFFFFFFFFFFFFEULL;
    }
    Umbra_ImpReceiverMaskBuffer_operator_assign(a, b);
    return self;
}

// @f4 0x1428a84a0
void memset_2(char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* Umbra_ReceiverMaskBuffer_ctor_2(char* arg0)
{
    memset_2(arg0, 0, 0x8800);
    return arg0;
}

// @f4 0x1428a9320
extern "C" void Umbra_ImpReceiverMaskBuffer_operator_assign(uint64_t a, uint64_t b);

extern "C" uint64_t Umbra_ReceiverMaskBuffer_operator_assign(uint64_t self, uint64_t param)
{
    uint64_t a = 0;
    uint64_t b;
    if (param == 0) {
        b = 0;
    } else {
        b = (param + 1) & 0xFFFFFFFFFFFFFFFEULL;
    }
    if (self != 0) {
        a = (self + 1) & 0xFFFFFFFFFFFFFFFEULL;
    }
    Umbra_ImpReceiverMaskBuffer_operator_assign(a, b);
    return self;
}

// @f4 0x1428aefc0
int Umbra_ReceiverMaskBuffer_getWidth(void* self) { return 128; }
