// BGSCameraPath: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include "shared/TESCondition.h"
#include "types/PATH_DATA.h"

class BGSCameraShot;
class NiFormArray;
class TESFile;
class TESForm;
class TESObjectREFR;

class BGSCameraPath : public TESForm
{
public:
    virtual ~BGSCameraPath();
    virtual void InitializeData();
    virtual void ClearData();
    virtual TESForm *CreateDuplicateForm(bool, void *);
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    bool InitParents(bool);
    void FixNextPaths(NiFormArray *);
    bool CheckParents(NiFormArray *);
    NiFormArray *CreateChildArray();
    bool GetZoomDefault();
    BGSCameraPath *GetCameraPathToPlay(TESObjectREFR *, TESObjectREFR *);
    void InsertChildAtIndex(unsigned int, BGSCameraPath *);
    void RemoveChildAtIndex(unsigned int);

    TESCondition Conditions;   // 0x20
    BSSimpleList<BGSCameraShot *> ShotList;   // 0x28
    PATH_DATA data;   // 0x38
    NiFormArray *pChildPaths;   // 0x40
    BGSCameraPath *pParentPath;   // 0x48
    BGSCameraPath *pPrevPath;   // 0x50
};   // 0x58
