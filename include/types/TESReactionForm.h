// TESReactionForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BaseFormComponent.h"

class BGSSaveFormBuffer;
class BaseFormComponent;
struct GROUP_REACTION;
class TESForm;

class BGSLoadFormBuffer;
class TESReactionForm : public BaseFormComponent
{
public:
    virtual ~TESReactionForm();
    virtual void CopyComponent(BaseFormComponent *);
    virtual void InitComponent(TESForm *);
    void FreeReactionList();
    void SetReaction(TESForm *, int);
    int GetReaction(TESForm *);
    void ModReaction(TESForm *, int);
    int GetFactionCombatRelation(TESForm *);
    void SetFightReaction(TESForm *, int);
    void SaveGame(BGSSaveFormBuffer *);

    BSSimpleList<GROUP_REACTION *> m_reactionList;   // 0x8
    unsigned char m_cGroupFormType;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int GetLowestReaction(TESForm **, void *, __int64);
    int GetHighestReaction(TESForm **, void *, __int64);
    void LoadGame(BGSLoadFormBuffer *);
    void RemoveReactionItem(GROUP_REACTION *);
};   // 0x20
