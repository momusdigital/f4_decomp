// Clouds: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/NiColor.h"
#include "types/SkyObject.h"

class BSGeometry;
class NiNode;
class NiTexture;
class Sky;
class TESWeather;

class Clouds : public SkyObject
{
public:
    virtual ~Clouds();
    void Init(NiNode *);
    virtual void Update(Sky *, float);
    void RemoveTextures();
    void ClearTransTextures();
    void SetNumLayers(int);
    void SetBaseTexturesFromWeather(const TESWeather &);

    NiPointer<BSGeometry> spClouds[32];   // 0x10
    __declspec(align(8)) uint8_t hTransTexture[0x100];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<B, 0x110
    NiPointer<NiTexture> spTransTexture[32];   // 0x210
    NiColor pColors[32];   // 0x310
    float fAlpha[32];   // 0x490
    unsigned short usNumLayers;   // 0x510
    bool bForceUpdate;   // 0x512

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ZeroGeo();
    BSGeometry *GetCloudsGeo(int) const;
};   // 0x518
