// Functions of bssystem/BSSystemDir in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <wchar.h>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x141b56a10  bssystem/BSSystemDir.cpp:17
// Builds the file list from a search pattern and returns the error code.
// src: reasoned name (0x141b56c00, FindFirstFileA based directory scan)
extern "C" int32_t BSSystemDir_DoOpen(void* self, const char* pattern);

// A directory listing built from a search pattern.  src: reasoned name
struct FileList
{
    uint8_t unknown000[0x254];   // 0x000
    int32_t error;               // 0x254
    uint64_t totalSize;          // 0x258

    FileList(const char* pattern);
};

// src: reasoned name
FileList::FileList(const char* apcPath)
{
    int32_t result = BSSystemDir_DoOpen(this, apcPath);
    this->totalSize = 0;
    this->error = result;
}

// @f4 0x141b56a40  bssystem/BSSystemDir.cpp:22
void BSSystemDir_DoClose();

void BSSystemDir_dtor(void)
{
    BSSystemDir_DoClose();
    return;
}

// @f4 0x141b56a50  bssystem/BSSystemDir.cpp:33
// Minimal stand-in declarations for types not yet in the shared headers; only the
// members this function uses. BSSystemFile::ErrorCode values used here: 0 = no error,
// 3 = the directory already exists (Win32 ERROR_ALREADY_EXISTS, as mapped by
// BSTranslateFileError).
class BSSystemFile {
public:
    enum ErrorCode {
        kError_None = 0,
        kError_AlreadyExists = 3,
    };
};

// src: PC_PDB_2019 (symbol map: ?BSstrempty@@YA_NPEBD@Z)
bool BSstrempty(char const* apString);

class BSSystemDir {
public:
    // src: PC_PDB_2019 (symbol map: ?MakeDir@BSSystemDir@@SA?AW4ErrorCode@BSSystemFile@@PEBD@Z)
    static BSSystemFile::ErrorCode MakeDir(char const* apPath);
    static bool MakePartialDirPath(char const* apPath, unsigned __int64 aStartLoc);
};

// The separator byte the loop writes back over each null it placed ('\\', 0x5c).
extern const char BSSystemDir_cSep;

// src: PC_PDB_2019 0x141b56a50
// Creates every directory along apPath from aStartLoc onward, one component at a time.
// A component that already exists is not an error; a drive-root colon is skipped.
bool BSSystemDir::MakePartialDirPath(char const* apPath, unsigned __int64 aStartLoc)
{
    char buffer[260];
    bool bResult = true;

    if (aStartLoc != 0) {
        strcpy_s(buffer, 260, apPath);
    }

    char* pWrite = buffer + aStartLoc;
    apPath += aStartLoc;
    BSSystemFile::ErrorCode eError = BSSystemFile::kError_None;

    while (bResult) {
        char c = *apPath++;
        if (c == '\0') {
            break;
        }
        if (c == '/' || c == '\\') {
            *pWrite = '\0';
            if (!BSstrempty(buffer) && pWrite[-1] != ':') {
                eError = MakeDir(buffer);
            }
            if (eError == BSSystemFile::kError_None || eError == BSSystemFile::kError_AlreadyExists) {
                bResult = true;
            } else {
                bResult = false;
            }
            *pWrite = BSSystemDir_cSep;
        } else {
            *pWrite = c;
        }
        ++pWrite;
    }
    return bResult;
}

// @f4 0x141b56b30  bssystem/BSSystemDir.cpp:81
void BSSystemDir_MakePartialDirPath(void*, int);

void BSSystemDir_MakeEntireDirPath(void* apPath)
{
    BSSystemDir_MakePartialDirPath(apPath, 0);
}
