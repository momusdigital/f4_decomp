// BGSShaderParticleGeometryData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "Setting.h"
#include "TESForm.h"
#include "types/TESTexture.h"

class BSGeometry;
class NiCamera;
class NiPoint3;
class TESFile;

class BGSShaderParticleGeometryData : public TESForm
{
public:
    virtual ~BGSShaderParticleGeometryData();
    float QDataF(int) const;
    unsigned int QDataU(int) const;
    virtual bool Load(TESFile *);
    virtual void InitializeData();
    virtual void ClearData();
    void CreateShaderGeometry(float, float, NiPointer<BSGeometry> &) const;
    static void UpdateShaderGeometry(BSGeometry *, NiCamera *, float, float, float, float, float);
    static void GetWindVector(float, float, NiPoint3 &);

    BSTArray<SETTING_VALUE,BSTArrayHeapAllocator> Data;   // 0x20
    TESTexture rParticleTexture;   // 0x38
    BSFixedString MaterialName;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetData(int, unsigned int);
    void SetData(int, float);
    static bool IsFloatData(int);
    static bool IsUIntData(int);
    static unsigned int QDefaultBoxSize();
};   // 0x50
