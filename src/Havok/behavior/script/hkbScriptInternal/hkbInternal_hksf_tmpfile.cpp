#include "f4_common.h"
#include <stdio.h>

extern "C" __declspec(dllimport) char* __cdecl _tempnam(const char* dir, const char* prefix);
extern "C" __declspec(dllimport) errno_t __cdecl fopen_s(FILE** stream, const char* filename, const char* mode);

struct HksFile {
    FILE* m_file;
};

void* hkbInternal_allocateFile();

HksFile* hkbInternal_hksf_tmpfile()
{
    HksFile* context = (HksFile*)hkbInternal_allocateFile();
    char* name = _tempnam(0, 0);
    fopen_s(&context->m_file, name, "wbD+");
    return context;
}
