// TESTexture: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BaseFormComponent.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"

class BaseFormComponent;
class TESFile;

class TESForm;
class TESObjectREFR;
class TESTexture : public BaseFormComponent
{
public:
    virtual ~TESTexture();
    virtual unsigned int GetMaxAllowedSize();
    virtual const char *GetAsNormalFile(BSStringT<char,-1,DynamicMemoryManagementPol> &) const;
    virtual const char *GetDefaultPath() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *);
    void SetTextureName(const char *);
    static void GetAsNormalFile(const char *, char *);
    static const char *GetAsNormalFile(BSStringT<char,-1,DynamicMemoryManagementPol> &, const char *);
    static void LoadTextureChunk(TESTexture *, TESFile *);

    BSFixedString TextureName;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool CompareComponent(BaseFormComponent *);
    static unsigned int GetTextureNameLength(TESForm *);
    unsigned int GetTextureNameLength() const;
    static const char *GetTextureName(TESForm *, TESObjectREFR *);
    const char *GetTextureName() const;
    static const char *NormalFileToRegularFile(BSStringT<char,-1,DynamicMemoryManagementPol> &, const char *);
    static const char *GetMessageIconName(TESForm *, TESObjectREFR *);
};   // 0x10
