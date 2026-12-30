// BGSHeadPart: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "SEX.h"
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "shared/TESCondition.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/TESFullName.h"
#include "types/TESModel.h"
#include "types/TESModelTri.h"

class BGSColorForm;
class BGSListForm;
class BGSTextureSet;
class TESFile;
class TESRace;

class TESCondition;
class BGSHeadPart : public TESForm, public TESFullName, public BGSModelMaterialSwap
{
public:
    // src: PC_PDB_2019
    enum HeadPartType
    {
        HeadPartMisc,
        HeadPartFace,
        HeadPartEyes,
        HeadPartHair,
        HeadPartFacialHair,
        HeadPartScar,
        HeadPartEyebrows,
        HeadPartMeatcaps,
        HeadPartTeeth,
        HeadPartHeadRear,
        HeadPartCount,
    };

    virtual ~BGSHeadPart();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    bool GetIsValidForRace(TESRace *) const;
    static bool GetMustHeadPartBeUnique(int);
    static const char *QHeadPartTypeName(int);
    int QType() const;
    virtual bool SetFormEditorID(const char *);

    char cFlags;   // 0x70
    int eType;   // 0x74
    BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> ExtraParts;   // 0x78
    BGSTextureSet *pTextureSet;   // 0x90
    TESModel ChargenModel;   // 0x98
    TESModelTri MorphsA[3];   // 0xc8
    BGSColorForm *pColorForm;   // 0x158
    BGSListForm *pValidRaces;   // 0x160
    TESCondition ChargenConditions;   // 0x168
    BSFixedString cFormEditorID;   // 0x170

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsPlayable();
    void SetPlayable(bool);
    static int GetUniqueHeadPartTypeAtIndex(unsigned int);
    bool GetIsValidForSex(SEX);
    bool QUseBodyTexture() const;
    const TESCondition &QChargenConditions() const;
    bool IsHeadPartInList(BGSHeadPart *) const;
    void CopyExtraPartsTo(BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> &);
};   // 0x178
