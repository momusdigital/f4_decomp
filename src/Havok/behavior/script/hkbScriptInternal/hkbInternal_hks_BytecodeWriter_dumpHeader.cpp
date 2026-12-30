#include "f4_common.h"
#include <string.h>

namespace hkbInternal {
namespace hks {
class BytecodeWriter;
}
}
namespace hkbInternal {
namespace hks {
class BytecodeWriter {
protected:
    void dumpInt(int);
    void dumpBlock(void const *, unsigned __int64);
    void dumpHeader();
};
}
}

extern const char HKS_DUMP_SIGNATURE[];
extern uint8_t str_TNIL;
extern uint8_t str_TUI64;

inline int IsLittle(uint8_t *self)
{
    if (*(int *)(self + 0x1c) == 0) {
        return 1;
    }
    return 0;
}

// src: PC_PDB_2019 0x141a1dba0
void hkbInternal::hks::BytecodeWriter::dumpHeader()
{
    uint8_t *self = (uint8_t *)this;
    char headerBuffer[14];

    memcpy(headerBuffer, HKS_DUMP_SIGNATURE, 4);
    headerBuffer[4] = 0x51;
    headerBuffer[5] = 0x0e;
    headerBuffer[6] = IsLittle(self);
    headerBuffer[7] = 4;
    headerBuffer[8] = 8;
    headerBuffer[9] = 4;
    headerBuffer[10] = 4;
    headerBuffer[11] = 0;
    headerBuffer[12] = 3;
    headerBuffer[13] = *(int *)(*(int64_t *)(*(int64_t *)self + 0x10) + 0x1c0) != 0;
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)(headerBuffer), 0xe);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(0xd);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(0);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(5);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)(&str_TNIL), 5);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(1);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(9);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TBOOLEAN")), 9);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(2);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(0xf);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TLIGHTUSERDATA")), 0xf);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(3);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(8);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TNUMBER")), 8);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(4);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(8);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TSTRING")), 8);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(5);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(7);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TTABLE")), 7);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(6);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(10);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TFUNCTION")), 10);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(7);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(10);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TUSERDATA")), 10);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(8);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(8);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TTHREAD")), 8);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(9);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(0xb);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TIFUNCTION")), 0xb);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(10);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(0xb);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TCFUNCTION")), 0xb);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(0xb);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(6);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)(&str_TUI64), 6);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(0xc);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(8);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TSTRUCT")), 8);
    return;
}
