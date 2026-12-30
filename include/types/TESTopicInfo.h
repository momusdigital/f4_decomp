// TESTopicInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/TESCondition.h"
#include "types/ResponseListWrapper.h"
#include "types/TOPIC_INFO_DATA.h"

class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSScene;
class BGSSoundOutput;
class ResponseListWrapper;
class TESActorBase;
class TESGlobal;
class TESObjectREFR;
class TESTopic;

class BGSSaveGameBuffer;
class BSFixedString;
class BSFixedStringCS;
class TESCondition;
class TESTopicInfo : public TESForm
{
public:
    virtual ~TESTopicInfo();
    static void KillSDM();
    virtual void InitItemImpl();
    virtual void ClearData();
    void RemoveInfoFromTopic(TESTopic *);
    virtual void GetFormDetailedString(char *, unsigned int) const;
    void SetInfoIndex(unsigned short);
    void GetInfoDisplayText(BSStringT<char,-1,DynamicMemoryManagementPol> &, bool);
    bool CheckChildInfoSaid(const TESTopicInfo &);
    void SetChildInfoSaid(const TESTopicInfo &);
    void ClearChildInfoSaidData();
    bool QHasCustomOutputModel() const;
    TESTopicInfo *GetParentInfoGroup() const;
    void SetParentInfoGroup(TESTopicInfo *);
    const char *GetOverrideFilename() const;
    unsigned int GetForcedAlias() const;
    void SetForcedAlias(unsigned int);
    int GetChallengeLevel() const;
    void SetChallengeLevel(int);
    int GetSuccessLevel() const;
    void SetSuccessLevel(int);
    const char *GetPrompt() const;
    TESActorBase *GetSpeaker() const;
    void SetSpeaker(TESActorBase *);
    unsigned int GetGreetDistance() const;
    void SetGreetDistance(unsigned int);
    BGSScene *GetScene() const;
    unsigned int GetSceneStartPhaseIndex() const;
    void SetScene(BGSScene *);
    void SetSceneStartPhase(BGSScene *, const char *, unsigned int);
    void SetScenePhaseIndex(unsigned int);
    BGSSoundOutput *GetSoundOutputModel() const;
    void SetSoundOutputModel(BGSSoundOutput *);
    void GetQuestStages(unsigned short &, unsigned short &) const;
    bool CheckCondition(bool &, TESObjectREFR *, TESObjectREFR *);
    bool CheckCondition(TESObjectREFR *, TESObjectREFR *);
    void SetAllSaidTrackingData();
    void StartScene(TESObjectREFR *);
    static void LoadGameStaticData(BGSLoadGameBuffer *);
    static void RevertStaticData(BGSLoadGameBuffer *);
    virtual void LoadGame(BGSLoadFormBuffer *);
    ResponseListWrapper *GetResponseList(ResponseListWrapper *);

    TESTopic *pParentTopic;   // 0x20
    TESGlobal *pResetGlobal;   // 0x28
    TESTopicInfo *pDataInfo;   // 0x30
    TESCondition objConditions;   // 0x38
    unsigned short iInfoIndex;   // 0x40
    unsigned char ucSubtitlePriority;   // 0x42
    bool bSaidOnce;   // 0x43
    TOPIC_INFO_DATA m_Data;   // 0x44
    ResponseListWrapper m_ListResponses;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int GetTopicType();
    unsigned short GetInfoIndex() const;
    TESCondition *GetInfoConditions();
    bool QDoAllBeforeRepeating() const;
    bool QHasTimeUntilReset() const;
    bool QHasSaidOnceBeforeRepeat() const;
    void SetHasPlayerHeardAlready(bool);
    int QSubtitlePriority() const;
    void SetOverrideFilename(const char *);
    bool IsRepeatableSpeechChallenge() const;
    void SetPrompt(const char *);
    TESTopicInfo *QDataInfo() const;
    void SetQuestStages(unsigned short, unsigned short);
    void CloneResponseList(ResponseListWrapper &);
    void ResetSaidOnceFlags();
    static void SaveGameStaticData(BGSSaveGameBuffer *);
    static bool GetPlayerAddressDataForName(const BSFixedString &, BSFixedStringCS &, BSFixedString &);
};   // 0x50
