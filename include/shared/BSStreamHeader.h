#pragma once
#include "f4_common.h"

// Export information written after the NIF header (NiStream::SaveHeader writes the four strings).
struct BSStreamHeader
{
    unsigned int uiVersion;
    char acAuthor[64];
    char acProcessScript[64];
    char acExportScript[64];
    char acMaxFilePath[64];
    char acExtraInfo[196];  // not identified yet
};
