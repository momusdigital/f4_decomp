// TESTopic: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "types/DIALOGUE_DATA.h"
#include "types/TESFullName.h"

class BGSDialogueBranch;
class BGSKeyword;
class DialogueItem;
struct FORM;
struct FORM_GROUP;
class TESFile;
class TESObjectREFR;
class TESQuest;
class TESTopicInfo;

class BGSScene;
class TESTopic : public TESForm, public TESFullName
{
public:
    virtual ~TESTopic();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    virtual void SetAltered(bool);
    virtual void CreateGroupData(FORM *, FORM_GROUP *);
    void SetTopicPriority(float);
    TESTopicInfo *GetInfoByID(unsigned int, bool);
    TESQuest *GetOwnerQuest() const;
    void ClearSaidOnceInfos();
    static void AddTopicToSortedList(TESTopic *, BSSimpleList<TESTopic *> *, bool);
    static bool CompareTopics(TESTopic *, TESTopic *, bool);
    static void SortTopics(bool, BSSimpleList<TESTopic *> *);
    virtual bool IsFormTypeChild(unsigned char);
    DialogueItem *CreateDialogueItem(TESObjectREFR *, TESObjectREFR *, TESTopicInfo *, TESTopic *, BSSimpleList<DialogueItem *> *);
    bool InitDialogueItem(DialogueItem &, TESObjectREFR *, TESObjectREFR *, TESTopicInfo *, TESTopic *, BSSimpleList<DialogueItem *> *);
    static TESTopicInfo *GetMatchingInfo(const TESTopic *, bool &, TESObjectREFR *, TESObjectREFR *, bool, TESTopic *, BSSimpleList<DialogueItem *> *);
    TESTopicInfo *GetMatchingInfo(bool &, TESObjectREFR *, TESObjectREFR *, bool, TESTopic *, BSSimpleList<DialogueItem *> *, TESTopicInfo *) const;
    TESTopicInfo *GetMatchingInfo(bool &, TESObjectREFR *, TESObjectREFR *) const;
    TESTopicInfo *GetMatchingInfo(TESObjectREFR *, TESObjectREFR *) const;
    bool GetAllMatchingInfos(BSTArray<TESTopicInfo *,BSTArrayHeapAllocator> *, bool &, TESObjectREFR *, TESObjectREFR *, bool, TESTopic *) const;
    void SetJournalIndex(int);
    static void InitSDM();
    TESTopicInfo *GetMatchingInfoHelper(TESQuest *, bool &, TESObjectREFR *, TESObjectREFR *, bool, TESTopic *, BSSimpleList<DialogueItem *> *, TESTopicInfo *) const;
    bool GetAllMatchingInfosHelper(BSTArray<TESTopicInfo *,BSTArrayHeapAllocator> *, bool &, TESObjectREFR *, TESObjectREFR *, bool, TESTopic *, TESTopicInfo *) const;
    void Compact(bool);
    void InitInfoTree();

    DIALOGUE_DATA m_Data;   // 0x30
    unsigned int m_uiPriorityAndJournalIndex;   // 0x34
    BGSDialogueBranch *pOwnerBranch;   // 0x38
    TESQuest *pOwnerQuest;   // 0x40
    BGSKeyword *pSubtypeKeyword;   // 0x48
    TESTopicInfo **pTopicInfosA;   // 0x50
    void *pInfoTree;   // TESTopic::InfoTree *, 0x58
    unsigned int uiNumTopicInfos;   // 0x60
    unsigned int uiTopicInfoAllocSize;   // 0x64
    unsigned int uiFirstFileOffset;   // 0x68
    BSFixedString cFormEditorID;   // 0x70

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int QDialogueType() const;
    static int GetDialogueSubtypeFrom4CC(unsigned int);
    bool QDoAllBeforeRepeating() const;
    bool IsNonMenuTopic();
    TESTopicInfo *GetValidInfoByIndex(unsigned int) const;
    void ResetInfoIndexes();
    bool InsertInfo(TESTopicInfo *, unsigned int);
    void RemoveTopicInfo(TESTopicInfo *);
    static bool IsFormTypeDialogueChild(unsigned char);
    BGSScene *GetSceneforTopic() const;
    void SetSceneforTopic(BGSScene *);
    int GetTopicChallangeSuccess();
    void ResetChallengeInfos();
    void ResetTopics();
    static bool GetShowConversationStats();
    bool GetHasSameOwnerQuest(TESTopic *) const;
    static void KillSDM();
    void InsertTopicInfoAt(unsigned int, TESTopicInfo *);
};   // 0x78
