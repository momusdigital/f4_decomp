// TESResponse: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedKeywordValue.h"
#include "types/BGSLocalizedStringIL.h"

class BGSCameraPath;
class BGSKeyword;
class BGSSoundDescriptorForm;
class BGSVoiceType;
class TESFile;
class TESForm;
class TESIdleForm;
class TESTopic;
class TESTopicInfo;

class TESResponse
{
public:
    void Copy(TESResponse *);
    void Load(TESFile *);
    void InitItem(TESForm *);
    const char *GetResponseText() const;
    bool GetAudioFullPath(char *, BGSVoiceType *, TESTopic *, TESTopicInfo *);
    int GetAudioFullPath(char *, const BGSVoiceType *, const TESTopic *, const TESTopicInfo *, bool, bool, const char *) const;
    BGSKeyword *GetAnimFaceArchType() const;
    TESIdleForm *GetSpeakerIdle() const;
    void SetSpeakerIdle(TESIdleForm *);
    TESIdleForm *GetListenerIdle() const;
    void SetListenerIdle(TESIdleForm *);
    BGSSoundDescriptorForm *GetVoiceSound() const;
    void SetVoiceSound(BGSSoundDescriptorForm *);
    BGSCameraPath *GetCameraPath() const;
    void SetCameraPath(BGSCameraPath *);
    unsigned int GetCameraTargetAlias() const;
    void SetCameraTargetAlias(unsigned int);
    unsigned int GetCameraLocationAlias() const;
    void SetCameraLocationAlias(unsigned int);
    bool GetStopOnSceneEnd() const;
    void SetStopOnSceneEnd(bool);

    BGSLocalizedStringIL ResponseText;   // 0x0
    TESResponse *pNext;   // 0x8
    __declspec(align(4)) uint8_t Data[0x4];   // TESResponse::RespData, 0x10
    BGSTypedKeywordValue<15> FaceArchetype;   // 0x14

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadResponseText(TESFile &);
    static void GetAudioQuestTopicCombined(const TESTopic *, char *, unsigned int);
    void GetAudioFilename(char *, const TESTopic *, const TESTopicInfo *, bool) const;
    void SetAnimFaceArchType(BGSKeyword *);
    TESResponse *QNext() const;
    void KillSDM();
};   // 0x18
