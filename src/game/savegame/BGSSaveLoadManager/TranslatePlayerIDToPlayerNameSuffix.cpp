#include "f4_common.h"
#include <string.h>

inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// src: PC_PDB_2019 0x140cf33f0

class BSFixedString {
public:
    BSFixedString(const char* text);
    BSFixedString& operator=(const BSFixedString& other);
    BSFixedString& operator=(const char* text);
    void* pData;
};

extern "C" BSFixedString BSFixedString_QEmptyString_empty;
extern "C" unsigned int BSFixedString_QEmptyString_local_static_guard;
extern "C" void atexit_BSFixedString_QEmptyString_empty();
extern "C" char str_empty[];
extern "C" char str_empty_34[];
extern "C" char str_empty_11[];
extern "C" char str_empty_35[];
extern "C" const char* sModdedString_uValue_str;
extern "C" const char* sSurvivalString_uValue_str;
extern "C" unsigned int ModdedSaveFlag;
extern "C" unsigned int SurvivalSaveFlag;

namespace {
void TranslatePlayerIDToPlayerNameSuffix(unsigned __int64 aPlayerID, BSFixedString& arNameSuffix)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(&atexit_BSFixedString_QEmptyString_empty);
    }

    arNameSuffix = BSFixedString_QEmptyString_empty;

    uint64_t highFlags = aPlayerID >> 32;
    if (!highFlags)
        return;

    char ptemp[0x104];
    memset(ptemp, 0, 0x104);
    strcat_s(ptemp, 0x104, str_empty_34);

    bool hasFirst = false;
    if (highFlags & ModdedSaveFlag)
    {
        strcat_s(ptemp, 0x104, sModdedString_uValue_str);
        hasFirst = true;
    }

    if (highFlags & SurvivalSaveFlag)
    {
        if (hasFirst)
            strcat_s(ptemp, 0x104, str_empty_11);
        strcat_s(ptemp, 0x104, sSurvivalString_uValue_str);
    }

    strcat_s(ptemp, 0x104, str_empty_35);
    arNameSuffix = ptemp;
}
} // namespace
