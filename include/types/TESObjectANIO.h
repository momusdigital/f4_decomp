// TESObjectANIO: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "types/BGSModelMaterialSwap.h"

class TESObjectANIO : public TESForm, public BGSModelMaterialSwap
{
public:
    virtual ~TESObjectANIO();
    virtual void InitItemImpl();
    virtual const char *GetFormEditorID() const;
    virtual bool SetFormEditorID(const char *);

    BSFixedString cFormEditorID;   // 0x60
    BSFixedString UnloadEventName;   // 0x68
};   // 0x70
