// TESModel: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BaseFormComponent.h"

class BGSModelMaterialSwap;
class BaseFormComponent;
class QueuedFile;
class TESFile;
class TESForm;

class BSFixedString;
class TESModel : public BaseFormComponent
{
public:
    virtual ~TESModel();
    virtual const char *GetModel() const;
    virtual void SetModel(const char *);
    virtual BGSModelMaterialSwap *GetAsModelMaterialSwap();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *);
    static void LoadFlags(TESModel *, TESFile *);
    static unsigned int GetModelLength(TESForm *);
    unsigned int GetModelLength() const;
    static const char *GetModel(TESForm *);
    static void LoadModelChunk(TESModel *, TESFile *);
    static void LoadModelChildDataChunk(TESModel *, TESFile *);
    static void LoadModelChildDataChunkIntoArrays(void *&, unsigned char &, unsigned char &, unsigned int *&, unsigned char &, void *&, unsigned char &, TESFile *);
    bool GetFacebonesModelAvailability();
    char QFlags();
    void QueueAddons(QueuedFile *, unsigned int) const;
    void QueueChildData(QueuedFile *, unsigned int) const;

    BSFixedString cModel;   // 0x8
    void *pTexturesA;   // BSResource::ID *, 0x10
    void *pMaterialsA;   // BSResource::ID *, 0x18
    unsigned int *pAddonsA;   // 0x20
    unsigned char uiNumTextures;   // 0x28
    unsigned char uiNumTexturesSRGB;   // 0x29
    unsigned char uiNumAddons;   // 0x2a
    unsigned char NumMaterials;   // 0x2b
    unsigned char cFlags;   // 0x2c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const BSFixedString &QModelAsFixedString() const;
    static void GetDistantModelName(char *, TESForm *);
    void GetDistantModelName(char *);
};   // 0x30
