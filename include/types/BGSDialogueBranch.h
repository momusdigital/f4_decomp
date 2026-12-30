// BGSDialogueBranch: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"

struct FORM;
struct FORM_GROUP;
class TESFile;
class TESQuest;
class TESTopic;

class BGSDialogueBranch : public TESForm
{
public:
    virtual ~BGSDialogueBranch();
    virtual void InitializeData();
    virtual bool Load(TESFile *);
    virtual void SetAltered(bool);
    virtual void CreateGroupData(FORM *, FORM_GROUP *);

    unsigned int uiFlags;   // 0x20
    TESQuest *pQuest;   // 0x28
    TESTopic *pStartingTopic;   // 0x30
    int eType;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int QType() const;
    TESQuest *QQuest() const;
    void SetQuest(TESQuest *);
    void SetStartingTopic(TESTopic *);
    bool QFlagIsSet(int) const;
};   // 0x40
