// BGSRelationship: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"

class BGSAssociationType;
class BGSLoadFormBuffer;
class TESFile;
class TESNPC;

class BGSRelationship : public TESForm
{
public:
    // src: PC_PDB_2019
    enum RELATIONSHIP_LEVEL
    {
        LOVER,
        ALLY,
        CONFIDANT,
        FRIEND,
        ACQUAINTANCE,
        RIVAL,
        FOE,
        ENEMY,
        ARCHNEMESIS,
        RELATIONSHIP_COUNT,
    };

    virtual ~BGSRelationship();
    virtual void InitializeData();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    static int GetRelationshipLevel(const TESNPC *, const TESNPC *);
    int GetRelationshipLevel() const;
    static BGSRelationship *SetRelationshipLevel(TESNPC *, TESNPC *, int);
    void SetRelationshipLevel(int);
    const char *GetParentAssociationLabel() const;
    const char *GetChildAssociationLabel() const;
    bool GetFamilyRelationship() const;
    static int NumericValueToRelationship(int);
    static int GetRelationshipLevelValue(const TESNPC *, const TESNPC *);
    static int GetRelationshipFavorPointsValue(const TESNPC *, const TESNPC *);
    static int GetRelationshipValue(int);
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
    static const BGSRelationship *GetRelationship(const TESNPC *, const TESNPC *);

    TESNPC *pNPC1;   // 0x20
    TESNPC *pNPC2;   // 0x28
    BGSAssociationType *pAssocType;   // 0x30
    unsigned int uiPackedData;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetSecret() const;
    void SetSecret(bool);
    const BGSAssociationType *QAssociationType() const;
    static int GetFavorPointsValue(int);
    static unsigned __int64 GetRelationshipKey(unsigned int, unsigned int);
    static unsigned __int64 GetRelationshipKey(const TESNPC *, const TESNPC *);
    static void ClearRelationshipMap();
};   // 0x40
