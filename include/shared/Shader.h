#pragma once
#include "f4_common.h"

struct Shader {
    uint32_t header;
    uint32_t pad04;
    void* dxShader;
    uint32_t size;
    uint32_t pad14;
    uint64_t f18;
    void* f20;
    uint64_t pad28;
    uint64_t f30;
    void* f38;
    uint64_t pad40;
    uint64_t f48;
    void* f50;
    uint64_t pad58;
    uint64_t f60;
    uint8_t f68[0x20];
    uint8_t bytecode[1];
};
