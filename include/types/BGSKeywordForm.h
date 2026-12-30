// BGSKeywordForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"

class BGSKeyword;
class BaseFormComponent;
class TBO_InstanceData;
class TESFile;
class TESForm;

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual ~BGSKeywordForm();
    virtual BGSKeyword *GetDefaultKeyword() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *);
    void Load(TESFile *);
    virtual void InitComponent(TESForm *);
    const BGSKeywordForm *GetInstanceKeywordData(const TBO_InstanceData *) const;
    virtual bool HasKeyword(const BGSKeyword *, const TBO_InstanceData *) const;
    static BGSKeywordForm *GetFormAsKeywordForm(TESForm *);
    static const BGSKeywordForm *GetFormAsKeywordFormConst(const TESForm *);
    void ClearAllKeywords();
    void AddKeyword(BGSKeyword *);

    BGSKeyword **pKeywordsA;   // 0x10
    unsigned int uiNumKeywords;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void RemoveKeyword(BGSKeyword *);
};   // 0x20
