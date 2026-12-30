// IRendererResourceManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSDynamicLines;
class BSDynamicTriShape;
class BSLines;
class BSMeshLODTriShape;
class BSMultiStreamInstanceTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiColorA;
class NiDefaultAVObjectPalette;
class NiNode;
class NiPick;
class NiPoint2;
class NiPoint3;
class NiShadeProperty;
class NiStream;
class NiTexture;

class IRendererResourceManager
{
public:
    virtual ~IRendererResourceManager();
    virtual void *CreateTriShape(NiStream &, unsigned __int64, unsigned int, unsigned int, char *&);
    virtual BSTriShape *CreateTriShape(unsigned int, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, unsigned short *);
    virtual BSTriShape *CreateTriShape(unsigned int, unsigned short *, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, NiPoint3 *, NiPoint3 *, NiPoint3 *, NiColorA *, NiColorA *, unsigned char *, NiColorA *, NiColorA *, float *, bool);
    virtual void *CreateTriShapeRendererData(void *, unsigned __int64, unsigned short *, unsigned int);
    virtual BSSubIndexTriShape *CreateSubIndexTriShape(unsigned int, unsigned int, unsigned short *, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, NiPoint3 *, NiPoint3 *, NiPoint3 *, NiColorA *, NiColorA *, unsigned char *, NiColorA *, NiColorA *, float *);
    virtual void IncRefTriShape(void *);
    virtual void DecRefTriShape(void *);
    virtual BSDynamicTriShape *CreateDynamicTriShape(unsigned int, unsigned int, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, unsigned short *);
    virtual BSDynamicTriShape *CreateDynamicTriShape(unsigned int, unsigned int, unsigned short *, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, NiPoint3 *, NiPoint3 *, NiPoint3 *, NiColorA *, NiColorA *, unsigned char *, NiColorA *, NiColorA *, float *);
    virtual void IncRefDynamicTriShape(void *);
    virtual void DecRefDynamicTriShape(void *);
    virtual void ConvertBSTriShapeToBSDynamicTriShape(NiNode *, NiDefaultAVObjectPalette *);
    virtual void ApplyMaterials(NiAVObject *);
    virtual void SetTriShapeStreamDynamicFlags(unsigned int);
    virtual void *CreateParticleShape();
    virtual void IncRefParticleShape(void *);
    virtual void DecRefParticleShape(void *);
    virtual BSLines *CreateLineShape(unsigned int, unsigned short *, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, NiPoint3 *, NiPoint3 *, NiPoint3 *, NiColorA *, NiColorA *, unsigned char *, NiColorA *, NiColorA *, float *);
    virtual BSDynamicLines *CreateDynamicLineShape(unsigned int, unsigned int, unsigned short *, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, NiPoint3 *, NiPoint3 *, NiPoint3 *, NiColorA *, NiColorA *, unsigned char *, NiColorA *, NiColorA *, float *);
    virtual void *CreateDynamicLineShape(NiStream &, unsigned __int64, unsigned int, unsigned int);
    virtual BSDynamicLines *CreateDynamicLineShape(unsigned int, unsigned int, unsigned int, NiPoint3 *, NiPoint2 *, NiColorA *, unsigned short *);
    virtual void IncRefLines(void *);
    virtual void DecRefLines(void *);
    virtual void IncRefDynamicLines(void *);
    virtual void DecRefDynamicLines(void *);
    virtual void LoadTexture(NiTexture *);
    virtual void CreateStreamingTexture(NiTexture *, const void *, void *);
    virtual bool ReadStreamingTextureData(NiTexture *, void *);
    virtual bool CreateStreamingTextureArraySlice(NiTexture *, const void *, void *, unsigned int);
    virtual bool ReadStreamingTextureDataToArraySlice(NiTexture *, void *, unsigned int);
    virtual void FinishStreamingTexture(NiTexture *);
    virtual void IncRefTexture(void *);
    virtual void DecRefTexture(void *);
    virtual void GetTextureWidthHeight(NiTexture *, unsigned int &, unsigned int &);
    virtual unsigned int GetTextureFormat(NiTexture *);
    virtual bool UpdateTextureToDesiredMipLevel(NiTexture *, unsigned int &);
    virtual void LoadUpgradeTextureData(NiTexture *);
    virtual bool UpdateStreamingTextureToDesiredMipLevel(NiTexture *, unsigned int &, void *, void *);
    virtual void FinishStreamingTextureUpgade(NiTexture *);
    virtual void *CreateVertexBuffer(unsigned int &, void *, unsigned int, unsigned __int64);
    virtual void DecRefVertexBuffer(void *);
    virtual NiShadeProperty *CreateDefaultEffectShaderProperty(bool, bool);
    virtual BSMeshLODTriShape *CreateMeshLODTriShape(BSTriShape *, unsigned int *, unsigned int);
    virtual BSMeshLODTriShape *CreateMeshLODTriShape(unsigned int *, unsigned int, unsigned __int64, unsigned int, unsigned int, void *);
    virtual unsigned int UpdateIndexBufferForInstancing(BSMultiStreamInstanceTriShape *, unsigned int);
    virtual bool FindIntersectionsTriShapeFastPath(const NiPoint3 &, const NiPoint3 &, NiPick &, BSTriShape *);
    virtual void CreateTangentSpace(unsigned int, unsigned short *, unsigned int, NiPoint3 *, NiPoint2 *, NiPoint3 *, NiPoint3 *, NiPoint3 *);
    virtual float GetShaderFrameCount();
    virtual float GetShaderTimerDelta();
    virtual void GetFadeNodeSettings();
    virtual void GetCameraVectors(NiPoint3 &, NiPoint3 &, NiPoint3 &);
};   // 0x8
