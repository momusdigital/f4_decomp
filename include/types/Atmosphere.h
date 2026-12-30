// Atmosphere: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/SkyObject.h"

class BSFogProperty;
class BSTriShape;
class NiNode;
class Sky;

class Atmosphere : public SkyObject
{
public:
    virtual ~Atmosphere();
    void Init(NiNode *, BSFogProperty *);
    virtual void Update(Sky *, float);

    NiPointer<BSTriShape> spAtmosphere;   // 0x10
    NiPointer<BSFogProperty> spFog;   // 0x18
    NiPointer<NiNode> spSkyQuadNode;   // 0x20
    NiPointer<BSTriShape> spSkyQuad;   // 0x28
    bool bUpdateFogDistance;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    BSFogProperty *GetFog() const;
    BSTriShape *GetAthmosphereGeo() const;
    BSTriShape *GetSkyQuadGeo() const;
    void UpdateFogDistance(bool);
};   // 0x38
