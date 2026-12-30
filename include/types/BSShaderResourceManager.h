// BSShaderResourceManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IRendererResourceManager.h"

class BSMeshLODTriShape;
class BSTriShape;
class NiColorA;
class NiPick;
class NiPoint2;
class NiPoint3;
class NiStream;
class NiTexture;

class BSShaderResourceManager : public IRendererResourceManager
{
public:
    virtual ~BSShaderResourceManager();
    virtual BSTriShape *CreateTriShape(unsigned int, unsigned short *, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, NiPoint3 *, NiPoint3 *, NiPoint3 *, NiColorA *, NiColorA *, unsigned char *, NiColorA *, NiColorA *, float *, bool);
    virtual BSTriShape *CreateTriShape(unsigned int, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, unsigned short *);
    virtual void *CreateTriShape(NiStream &, unsigned __int64, unsigned int, unsigned int, char *&);
    virtual void LoadTexture(NiTexture *);
    virtual bool UpdateStreamingTextureToDesiredMipLevel(NiTexture *, unsigned int &, void *, void *);
    virtual BSMeshLODTriShape *CreateMeshLODTriShape(unsigned int *, unsigned int, unsigned __int64, unsigned int, unsigned int, void *);
    virtual BSMeshLODTriShape *CreateMeshLODTriShape(BSTriShape *, unsigned int *, unsigned int);
    virtual void CreateTangentSpace(unsigned int, unsigned short *, unsigned int, NiPoint3 *, NiPoint2 *, NiPoint3 *, NiPoint3 *, NiPoint3 *);
    virtual bool FindIntersectionsTriShapeFastPath(const NiPoint3 &, const NiPoint3 &, NiPick &, BSTriShape *);
};   // 0x8
