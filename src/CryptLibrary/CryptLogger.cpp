// Functions of CryptLibrary/CryptLogger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x1426426e0
typedef void (*LogSink)(const char* text);
typedef int (*VsprintfSink)(char* buffer, size_t sizeInBytes, size_t count, const char* format, va_list argptr);

extern VsprintfSink imp_vsnprintf_s;
extern LogSink CryptLibrary_CryptLogger_sLogFct;


// src: PC_PDB_2019 0x1426426e0
void CryptLibrary_CryptLogger_Log(const char* format, ...)
{
    char buffer[0x400];

    if (CryptLibrary_CryptLogger_sLogFct != nullptr) {
        imp_vsnprintf_s(buffer, 0x400, 0x400, format, (va_list)((uint8_t*)&format + 8));
        CryptLibrary_CryptLogger_sLogFct(buffer);
    }
}
