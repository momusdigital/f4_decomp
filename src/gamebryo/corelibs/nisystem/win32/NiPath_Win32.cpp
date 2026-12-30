// Functions of gamebryo/corelibs/nisystem/win32/NiPath_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>
#include <windows.h>
#include "types/NiPath.h"

// @f4 0x141b3e620  gamebryo/corelibs/nisystem/win32/NiPath_Win32.cpp:60
namespace ns_NiPath_IsRelative {
// src: reasoned classification of paths without a root or drive prefix.
bool IsRelativeFilePath(const char *pcPath) {
  if (strlen(pcPath) < 2)
    return true;
  char first = pcPath[0];
  if (first == '\\' || first == '/')
    return false;
  int upper = toupper(first);
  if (pcPath[1] == ':' && static_cast<uint8_t>(upper - 'A') <= 'Z' - 'A')
    return false;
  return true;
}
}   // namespace ns_NiPath_IsRelative

// @f4 0x141b3e680  gamebryo/corelibs/nisystem/win32/NiPath_Win32.cpp:94
extern "C" __declspec(dllimport) char* __cdecl _getcwd(char* buffer, int size);

// src: CRT import (_getcwd); true when the working directory fits the buffer. Name unknown.
bool NiPath_GetCurrentWorkingDirectory(char* buffer, int size)
{
    return _getcwd(buffer, size) != 0;
}

// @f4 0x141b3e6a0  gamebryo/corelibs/nisystem/win32/NiPath_Win32.cpp:99
namespace ns_NiPath_GetExecutableDirectory {
// Resolves the running executable's directory into the caller's buffer.
// src: reasoned name from the routine's behaviour (module file name, strip the last path component).
extern "C" __declspec(dllimport) void* GetModuleHandleA(const char*);
extern "C" __declspec(dllimport) unsigned long GetModuleFileNameA(void*, char*, unsigned long);

void NiPath_Standardize(char* path);

bool GetExecutableDirectory(char* pcPath, size_t auiDestSize)
{
    void* module = GetModuleHandleA(NULL);
    size_t length = GetModuleFileNameA(module, pcPath, (unsigned long)auiDestSize);
    if (length == 0 || length == auiDestSize)
        return false;

    char* separator = strrchr(pcPath, '\\');
    if (separator == NULL)
        separator = strrchr(pcPath, '/');
    if (separator == NULL)
        return false;

    separator[1] = '\0';
    NiPath_Standardize(pcPath);
    return true;
}
}   // namespace ns_NiPath_GetExecutableDirectory

// @f4 0x141b3e730  gamebryo/corelibs/nisystem/win32/NiPath_Win32.cpp:22

// src: PC_PDB_2019 0x141b3e730
const char* NiPath::StripAbsoluteBase(const char* pcAbsolutePath) {
    if (_strnicmp(pcAbsolutePath, "\\\\", 2) == 0)
        return strchr(pcAbsolutePath + 2, '\\') + 1;
    if (_strnicmp(pcAbsolutePath, "\\", 1) == 0)
        return pcAbsolutePath + 1;

    const char drive = static_cast<char>(toupper(pcAbsolutePath[0]));
    if (pcAbsolutePath[1] == ':' && drive >= 'A' && drive <= 'Z') {
        // Q14: Advance past the drive prefix before checking the optional root separator.
        pcAbsolutePath += 2;
        if (*pcAbsolutePath == '\\')
            return pcAbsolutePath + 1;
        return pcAbsolutePath;
    }
    return pcAbsolutePath;
}
