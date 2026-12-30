#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

int BSsprintf(char *, unsigned __int64, char const *, ...);
namespace BSFaceGenUtils { char const * GetAsTRIFile(char * apDest, char const * apModel); }

extern uint8_t str_empty;
extern uint8_t str_tri;

// src: PC_PDB_2019 0x14068adb0
char const * BSFaceGenUtils::GetAsTRIFile(char * apDest, char const * apModel)
{
    char * a2 = (char *)apModel;
    char *v1;
    char s118 [272];

    if (a2 != (char *)0x0) {
        strcpy_s(s118,0x104,a2);
        v1 = strrchr(s118,0x2e);
        if (v1 != (char *)0x0) {
            *v1 = '\0';
            ::BSsprintf(apDest, 0x104, (char const *)("%s%s%s"), s118, &str_empty, &str_tri);
            return (char const *)(apDest);
        }
    }
    return (char const *)((char *)0x0);
}
