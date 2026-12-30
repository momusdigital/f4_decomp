// BGSDefaultObject: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"

class TESFile;
class TESForm;

class BGSDefaultObject : public TESForm
{
public:
    virtual ~BGSDefaultObject();
    virtual bool Load(TESFile *);
    TESForm *QForm() const;

    TESForm *pForm;   // 0x20
    unsigned char eType;   // 0x28
    BSFixedString cFormEditorID;   // 0x30
};   // 0x38
