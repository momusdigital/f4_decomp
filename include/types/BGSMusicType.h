// BGSMusicType: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "types/BSIMusicType.h"

class TESFile;

class BGSMusicType : public TESForm, public BSIMusicType
{
public:
    virtual ~BGSMusicType();
    virtual void DoUpdate();
    virtual void DoPrepare();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool);
    virtual void DoApplyDuckingAttenuation(unsigned short);
    virtual void DoClearDucking();
    virtual void ClearData();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();

    BSFixedString cFormEditorID;   // 0x70
};   // 0x78
