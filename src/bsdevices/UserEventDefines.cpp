// Functions of bsdevices/UserEventDefines in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x141b27770  bsdevices/UserEventDefines.cpp:18
namespace ns_UserEvents_FlagToString {
struct Entry {
    int flag; // +0x0
    const char* str; // +0x8
};

extern int S1_UserEventDefines;
extern Entry kFlagReferenceMapC_UserEventDefines[];
extern unsigned char sUnknownFlagC_UserEventDefines[];
extern unsigned char atexit_UserEvents_FlagToString_sUnknownFlagC[];
void BSFixedString_ctor_char(void*, const char*);
void BSFixedString_operator_assign(void*, void*);
void BSFixedString_operator_shl(void*, const char*);
extern "C" int __cdecl atexit(void (*)());

bool UserEvents_FlagToString(int aeFlag, void* arsString)
{
    int initState;
    initState = S1_UserEventDefines;
    if ((initState & 1) == 0)
    {
        S1_UserEventDefines = initState | 1;
        BSFixedString_ctor_char(&sUnknownFlagC_UserEventDefines, "<UNKNOWN>");
        atexit((void (*)())&atexit_UserEvents_FlagToString_sUnknownFlagC);
    }
    BSFixedString_operator_assign(arsString, &sUnknownFlagC_UserEventDefines);
    bool found = false;
    uint32_t i = 0;
    do
    {
        if (i >= 0xc)
        {
            goto tail_p2;
        }
        found = (kFlagReferenceMapC_UserEventDefines[i].flag == aeFlag);
        if (found)
        {
            BSFixedString_operator_shl(arsString, kFlagReferenceMapC_UserEventDefines[i].str);
        }
        ++i;
    } while (!found);
    tail_p2:
    return found;
}
}   // namespace ns_UserEvents_FlagToString

// @f4 0x142bfd6e0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUnknownFlagC_UserEventDefines;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_FlagToString_sUnknownFlagC() { BSFixedString_dtor(&sUnknownFlagC_UserEventDefines); }
