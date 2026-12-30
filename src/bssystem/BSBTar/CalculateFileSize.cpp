#include "f4_common.h"
#include "BSFixedString.h"
#include "shared/BSSystemFile.h"

int64_t CalculateFileSize(uint8_t *a1);

uint8_t BSSystemFile_ctor_char(uint8_t *, char *, uint32_t, uint32_t, bool, uint64_t, bool);
void BSSystemFile_dtor(uint8_t *);
uint32_t BSSystemFile_DoGetSize(uint8_t *, uint64_t *);

int64_t CalculateFileSize(uint8_t *aFile)
{
    uint32_t v1;
    char *v2;
    uint32_t EVar3;
    int64_t v4;
    uint64_t fileSize;
    uint32_t s18 [4];

    v1 = ((::BSFixedString *)(aFile + 8))->QLength();
    v4 = (uint64_t)v1 + 10;
    fileSize = 0;
    v2 = ((char *)(((::BSFixedString *)(aFile))->QString()));
    BSSystemFile_ctor_char((uint8_t *)s18,v2,BSSystemFile::AM_RDONLY,BSSystemFile::OM_NONE,false,0,false);
    EVar3 = s18[0] & 0x3fffffff;
    if (EVar3 == 0) {
        EVar3 = BSSystemFile_DoGetSize((uint8_t *)s18,&fileSize);
        s18[0] = s18[0] & 0x80000000 | EVar3;
    }
    else {
        fileSize = 0;
    }
    BSSystemFile_dtor((uint8_t *)s18);
    if (EVar3 == 0) {
        v4 = v4 + fileSize;
    }
    return v4;
}
