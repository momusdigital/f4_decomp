// TESObjectLAND: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "shared/QueuedFile.h"
#include "shared/TESChildCell.h"
#include "types/OBJ_LAND.h"

class BSGeometry;
struct COORD_DATA;
struct FORM;
struct FORM_GROUP;
struct LANDS8;
class NiBound;
class NiColorA;
class NiPoint2;
class NiPoint3;
class QueuedFile;
class TESFile;
class TESGrassAreaParam;
class TESLandTexture;
class TESObjectCELL;
class TESWorldSpace;
struct hknpBSMaterialProperties;

struct CHAR_NORM;
struct tagRECT;
class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    virtual ~TESObjectLAND();
    virtual bool Load(TESFile *);
    virtual void SetFormID(unsigned int, bool);
    virtual void CreateGroupData(FORM *, FORM_GROUP *);
    void FillLands8(LANDS8 *, bool, bool *);
    TESLandTexture *GetMainTexture(unsigned char, unsigned short);
    TESLandTexture *GetMainTexture(const NiPoint3 &);
    TESLandTexture *GetTexture(unsigned char, unsigned short);
    int GetTextureIndex(unsigned char, TESLandTexture *);
    int GetFirstFreeIndex(unsigned char, const TESLandTexture &);
    float GetDefaultTexturePercent(int, int) const;
    float GetTexturePercent(unsigned char, unsigned short, unsigned short);
    void SetTexturePercent(unsigned char, unsigned short, unsigned short, float);
    void AdjustTextureArrays();
    static void RemoveTextureFromArrays(unsigned char, unsigned short, void *, bool);
    void RemoveTextureFromArrays(unsigned char, unsigned short, bool);
    void SetNewDefaultTexture(unsigned char, unsigned short);
    void AddTexturePercent(unsigned char, unsigned short, TESLandTexture *, float);
    void AddTexturePercentAll(unsigned char, unsigned short, TESLandTexture *, float);
    bool FreeLowUseTextures(unsigned char, float);
    void OutputToFile(const char *);
    void DrawLandBorder(bool, unsigned int);
    void GetCellXY(int &, int &) const;
    int GetCellX() const;
    int GetCellY() const;
    float GetWorldCellX() const;
    float GetWorldCellY() const;
    TESWorldSpace *GetWorldSpace();
    virtual TESObjectCELL *GetSaveParentCell() const;
    void SetCell(TESObjectCELL *);
    bool LoadVertices(bool, bool);
    bool LoadVerticesIntoArrays();
    bool UnLoadVertices();
    void Attach3D(bool);
    void Detach3D();
    bool ShouldQuadBeCulled(unsigned int, bool) const;
    void UpdateCullState();
    bool GetCoordData(COORD_DATA *, const int, const int, int *, int *) const;
    bool GetCoordData(COORD_DATA *, const NiPoint3 &, unsigned int) const;
    void GetVertexLocation(unsigned int, unsigned int, int *, int *, NiPoint3 &) const;
    void PreloadGrassData(QueuedFile *);
    int GetGrassParameters(int, int, TESGrassAreaParam *, unsigned int) const;
    bool GetLandHeight(int, int, float &);
    bool GetLandHeight(const NiPoint3 &, float &);
    bool GetLandHeight(const COORD_DATA &, float &);
    float GetMinBlockHeight(int);
    NiPoint2 GetMinMaxBlockHeight(int);
    NiPoint2 GetMinMaxLandHeight();
    bool GetLandColor(const NiPoint3 &, NiColorA &);
    bool GetLandColor(const COORD_DATA &, NiColorA &);
    void GetColorA(int, int, NiColorA &) const;
    void SetColorA(int, int, const NiColorA &);
    BSGeometry *GetGeometry(const unsigned int);
    BSGeometry *GetGeometry(const NiPoint3 &);
    void GetLandData(const COORD_DATA &, float &, NiPoint3 &, NiPoint3 &, NiColorA &) const;
    bool GetLandNormal(const COORD_DATA &, NiPoint3 &, NiPoint3 &);
    bool GetLandNormal(const NiPoint3 &, NiPoint3 &, NiPoint3 &);
    bool IsLoaded();
    void MarkLoaded(bool);
    void RunGeometryEnum(const NiBound &, void *, void *);
    void RunGeometryEnum(const NiPoint3 &, float, void *, void *);
    NiPoint3 GetWorldOffsetForBlock(int);
    bool CreateLandscape();
    static void MergeMatchingTextures(TESLandTexture *, TESLandTexture **, void *);
    void CreateCellHfCollision(float *, unsigned short *, hknpBSMaterialProperties *, unsigned int, bool);
    bool IsLandMarkedHiRes() const;
    void MakeLandTriStrips(unsigned char);
    void GetVertex(int, int, NiPoint3 &) const;
    void GetNormal(int, int, NiPoint3 &) const;
    void RunGeometryEnumBlock(int, const NiBound &, void *, void *);
    static void RemoveFromLandShaderBuffers(TESObjectLAND *);
    static void CullLandShaderBuffers();
    static void CreateGeometry(void *, unsigned int);

    OBJ_LAND Data;   // 0x28
    TESObjectCELL *pParentCell;   // 0x30
    NiPointer<QueuedFile> spQueuedTextures;   // 0x38
    void *pLoadedData;   // TESObjectLAND::LoadedLandData *, 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void AssignTexture(const COORD_DATA &, TESLandTexture *);
    void AssignTexture(const NiPoint3 &, TESLandTexture *);
    static TESLandTexture *GetDefaultTexture();
    TESLandTexture *GetDefaultTexture(unsigned char);
    void GetWorldCellXY(float &, float &) const;
    bool VertexInRect(tagRECT *, const NiPoint3 &);
    bool HasVertices() const;
    static unsigned short *GetDefTriListBLOCK();
    static void InitializeStatics();
    static void KillStatics();
    void InitDistantTextureBlending();
    void SetVertex(int, int, const NiPoint3 &);
    void SetNormal(int, int, const NiPoint3 &);
    void SetNormal(int, int, const CHAR_NORM &);
    static void UpdateGPUShaderBuffers();
    static void ClearLandShaderBuffers();
    static void DebugOutputLandShaderData();
};   // 0x48
