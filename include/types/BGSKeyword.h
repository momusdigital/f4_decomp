// BGSKeyword: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"

class BGSAttractionRule;
class TESFile;

class BGSKeyword : public TESForm
{
public:
    // src: PC_PDB_2019
    enum KeywordType
    {
        NO_TYPE,
        ComponentTechLevel,
        AttachPoint,
        ComponentProperty,
        InstantiationFilter,
        ModAssociation,
        Sound,
        AnimArchetype,
        FunctionCall,
        RecipeFilter,
        AttractionType,
        DialogueSubtype,
        QuestTarget,
        AnimFlavor,
        AnimGender,
        AnimFaceArchetype,
        QuestGroup,
        AnimInjured,
        DispelEffect,
        TYPE_COUNT,
    };

    virtual ~BGSKeyword();
    virtual void ClearData();
    virtual bool Load(TESFile *);
    bool QRestrictedKeyword() const;
    bool IsType(int) const;
    virtual void InitItemImpl();
    const char *GetDisplayName() const;
    static BGSAttractionRule *GetAttractionRuleForKeyword(const BGSKeyword *);
    static unsigned short GetIndexForTypedKeyword(const BGSKeyword *, int);
    static BGSKeyword *GetTypedKeywordByIndex(int, unsigned short);
    virtual bool SetFormEditorID(const char *);
    virtual const char *GetFormEditorID() const;

    BSFixedString cFormEditorID;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void KillSDM();
    static void ClearTypedKeywordArrays();
};   // 0x28
