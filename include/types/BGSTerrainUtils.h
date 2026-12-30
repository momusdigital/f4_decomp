// BGSTerrainUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct BGSTerrainSettings;

class BGSTerrainUtils
{
public:
    static void BuildObjectSpecTextureAtlasFileName(char *, const unsigned int, const char *);
    static BGSTerrainSettings ReadSettingsFile(const char *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void BuildMeshTemporaryFileName(char *, const unsigned int, const char *, const short, const short, const unsigned int);
    static void BuildMeshFileName(char *, const unsigned int, const char *, const short, const short, const unsigned int);
    static const char *GetLandNoiseTextureFileName();
    static const char *GetLandDetailNormalTextureFileName();
    static unsigned int QObjectDetailLevelForDimension(const unsigned int &);
    static void BuildLocalTerrainMeshFileName(char *, const unsigned int, const char *, const short, const short);
    static void BuildObjectMeshFileName(char *, const unsigned int, const char *, const short, const short, const unsigned int);
    static void BuildObjectDiffuseTextureAtlasFileName(char *, const unsigned int, const char *);
    static void BuildObjectNormalTextureAtlasFileName(char *, const unsigned int, const char *);
    static void BuildTreeTextureFileName(char *, const unsigned int, const char *);
    static void BuildTreeTypeListFileName(char *, const unsigned int, const char *);
    static void BuildObjectDiffuseSourceTextureAtlasFileName(char *, const unsigned int, const char *);
    static void BuildObjectNormalSourceTextureAtlasFileName(char *, const unsigned int, const char *);
    static void BuildObjectSpecSourceTextureAtlasFileName(char *, const unsigned int, const char *);
    static void BuildVisDataFileName(char *, const unsigned int, const char *, const short, const short);
};   // 0x1
