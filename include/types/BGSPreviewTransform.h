// BGSPreviewTransform: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BGSTransform;

class NiAVObject;
class TESFile;
class TESForm;
class BGSPreviewTransform : public BaseFormComponent
{
public:
    virtual ~BGSPreviewTransform();

    BGSTransform *pTransform;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Load(TESFile *);
    static BGSTransform *GetPreviewTransform(TESForm *);
    static void ApplyPreviewTransform(TESForm *, NiAVObject *);
    BGSTransform *QTransform() const;
};   // 0x10
