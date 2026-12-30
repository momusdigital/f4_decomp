// BGSMaterialObject: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "types/BSMaterialObject.h"
#include "types/TESModel.h"

class TESFile;

class BGSMaterialObject : public TESForm, public TESModel, public BSMaterialObject
{
public:
    virtual ~BGSMaterialObject();
    virtual bool Load(TESFile *);
    void UpdatePropertiesFromModel();
    void LoadPropertiesFromFileData();
    static void ReleaseAllProperties();

    __declspec(align(8)) uint8_t FileDataA[0x18];   // BSTArray<BGSMaterialObject::FILE_DATA,BSTArrayHeapAllocator>, 0xa0
};   // 0xb8
