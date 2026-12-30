// Functions of bnet/EntitlementsType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x142606550
int bnet_impl_StringUtil_AsciiCaseCompare(const char* str, const char* ref);

extern const char str_A[];
extern const char str_I[];
extern const char str_All[];

struct Match {
    int result;
    uint8_t matched;
};

struct Scratch {
    volatile int v;
    int a;
    int b;
    int c;
};

void* bnet_EntitlementsType_StatusStringToEnum(void* self, const char* ref)
{
    Match* match = (Match*)self;
    Scratch s;
    s.v = 0;
    int r;

    r = bnet_impl_StringUtil_AsciiCaseCompare(str_A, ref);
    if (r == 0) {
        match->matched = 1;
        (&match->result)[0] = r;
        return match;
    }

    r = bnet_impl_StringUtil_AsciiCaseCompare(str_I, ref);
    if (r == 0) {
        (&match->matched)[0] = 1;
        match->result = 1;
        return match;
    }

    r = bnet_impl_StringUtil_AsciiCaseCompare(str_All, ref);
    if (r == 0) {
        (&match->matched)[0] = 1;
        match->result = 2;
        return match;
    }

    match->matched = 0;
    return match;
}
