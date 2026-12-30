// BGSTransform: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"

class NiAVObject;
class TESFile;

class BGSTransform : public TESForm
{
public:
    virtual ~BGSTransform();
    virtual bool Load(TESFile *);
    void ApplyTo3D(NiAVObject *);

    __declspec(align(8)) uint8_t Data[0x24];   // BGSTransform::TransformData, 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void *QData() const;
};   // 0x48
