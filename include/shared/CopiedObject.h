#pragma once
#include "f4_common.h"
#include "shared/WordPair.h"

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};
