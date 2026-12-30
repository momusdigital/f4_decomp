// Functions of shared/distantterrain/BGSTerrainUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1407caf30  shared/distantterrain/BGSTerrainUtils.cpp:284
extern const char str_LODSettings_s_LOD[];
int BSsprintf(char* buf, size_t size, const char* fmt, ...);

namespace BSResource { class Location; }

class BSIOStreamTraits
{
public:
    void* pStream;
    unsigned int Read(void* dest, unsigned int size);
};

class BSIStream
{
public:
    BSIStream(const char* name, BSResource::Location* loc, bool flag);
    virtual ~BSIStream();
    BSIOStreamTraits traits;
    bool valid;
};

struct BGSTerrainSettings
{
    BGSTerrainSettings() throw() : bHasLOD(false), sMinX(0), sMinY(0), uiDimension(0), uiMinLevelWithData(0), uiMaxLevelWithData(0) {}
    bool bHasLOD;
    short sMinX;
    short sMinY;
    unsigned int uiDimension;
    unsigned int uiMinLevelWithData;
    unsigned int uiMaxLevelWithData;
};

class BGSTerrainUtils
{
public:
    static BGSTerrainSettings ReadSettingsFile(const char* apWorldName);
};

// src: PC_PDB_2019 0x1407caf30
BGSTerrainSettings BGSTerrainUtils::ReadSettingsFile(const char* apWorldName)
{
    char pfilename[260];
    BSsprintf(pfilename, 260, str_LODSettings_s_LOD, apWorldName);
    BGSTerrainSettings settings;
    BSIStream stream(pfilename, 0, false);
    if (stream.valid)
    {
        stream.traits.Read(&settings.sMinX, 2);
        stream.traits.Read(&settings.sMinY, 2);
        stream.traits.Read(&settings.uiDimension, 4);
        stream.traits.Read(&settings.uiMinLevelWithData, 4);
        stream.traits.Read(&settings.uiMaxLevelWithData, 4);
        settings.bHasLOD = true;
    }
    else
        settings.bHasLOD = false;
    return settings;
}
