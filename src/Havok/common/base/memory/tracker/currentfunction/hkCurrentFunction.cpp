// Functions of Havok/common/base/memory/tracker/currentfunction/hkCurrentFunction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <limits.h>
#include <stdint.h>

// @f4 0x141ac78b0  Havok/common/base/memory/tracker/currentfunction/hkCurrentFunction.cpp:269
void hkGetMsvcClassName();

void hkCurrentFunctionUtil_getClassName(void)
{
    hkGetMsvcClassName();
    return;
}

// @f4 0x141ac78c0  Havok/common/base/memory/tracker/currentfunction/hkCurrentFunction.cpp:222
// src: reasoned name — copies the part of a string before its last ':' into a buffer.
// hkString_strLen is a strlen-style helper; hkString_strNcpy is a strncpy-style helper.
extern "C" {
int hkString_strLen(const char* str, const char* ignored);
void hkString_strNcpy(char* dst, const char* src, unsigned int count);
}

void hkGetMsvcClassName(const char* type, char* typeOut)
{
    char* p = (char*)type + hkString_strLen(type, typeOut) - 1;
    while (p >= type && *p != ':')
        --p;
    --p;
    hkString_strNcpy(typeOut, type, (unsigned int)(p - type));
    typeOut[p - type] = 0;
}
