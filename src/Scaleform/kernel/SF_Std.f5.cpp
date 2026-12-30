// Functions of Scaleform/kernel/SF_Std in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdlib.h>
#include <locale.h>

// @f4 0x14210fdc0  Scaleform/kernel/SF_Std.cpp:219
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Std.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14210fdc0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
inline char* __cdecl SFstrcpy(char* dest, UPInt destsize, const char* src)
{
    strcpy_s(dest, destsize, src);
    return dest;
}
}
namespace Scaleform {
double __cdecl SFstrtod(const char* string, char** tailptr)
{
    const char s = *localeconv()->decimal_point;
    if (s != '.')
    {
        char buffer[347 + 1];
        SFstrcpy(buffer, sizeof(buffer), string);
        for (char* c = buffer; *c != '\0'; ++c)
        {
            if (*c == '.')
            {
                *c = s;
                break;
            }
        }
        return strtod(buffer, tailptr);
    }
    return strtod(string, tailptr);
}
}
