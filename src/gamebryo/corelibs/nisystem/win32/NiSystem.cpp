// Functions of gamebryo/corelibs/nisystem/win32/NiSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <winsock2.h>
#include <Windows.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <intrin.h>

// @f4 0x1429717a0  gamebryo/corelibs/nisystem/win32/nisystem.cpp:34
extern bool bFirst;
extern LARGE_INTEGER freq_NiSystem;
extern LARGE_INTEGER initial;

// Seconds since the first call (the counter's start is taken then).
float NiGetCurrentTimeInSec()
{
    if (bFirst) {
        QueryPerformanceFrequency(&freq_NiSystem);
        QueryPerformanceCounter(&initial);
        bFirst = false;
    }
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return static_cast<float>(static_cast<double>(counter.QuadPart - initial.QuadPart) / static_cast<double>(freq_NiSystem.QuadPart));
}

// @f4 0x142971810  gamebryo/corelibs/nisystem/win32/nisystem.cpp:56
void NiStandardizeFilePath(char* pcTempPath)
{
    if (pcTempPath)
    {
        size_t length = strlen(pcTempPath);
        size_t out = 0;
        bool previousSlash = false;
        for (size_t index = 0; index < length; ++index)
        {
            char current = pcTempPath[index];
            char separator = current == '/' ? '\\' : current;
            bool isSlash = separator == '\\';
            if (!isSlash || !previousSlash || index <= 1)
            {
                pcTempPath[out++] = separator;
                previousSlash = isSlash;
            }
        }
        pcTempPath[out] = 0;
    }
}
