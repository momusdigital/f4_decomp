// BGSFeaturedItemMessage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BGSMessage;
class TESFile;
class TESForm;

class BGSFeaturedItemMessage : public BaseFormComponent
{
public:
    virtual ~BGSFeaturedItemMessage();
    void Load(TESFile *);
    static BGSMessage *GetFeaturedItemMessage(TESForm *);

    BGSMessage *pFeaturedItemMessage;   // 0x8
};   // 0x10
