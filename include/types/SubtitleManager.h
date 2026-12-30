// SubtitleManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"

class BSFixedStringCS;
struct SubtitleInfo;
class TESObjectREFR;
class TESTopicInfo;

class SubtitleManager : public BSTSingletonSDM<SubtitleManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    void ShowSubtitle(TESObjectREFR *, const BSFixedStringCS &, TESTopicInfo *, bool);
    void HideSubtitle(TESObjectREFR *);
    void KillSubtitles();
    bool DisplayNextSubtitle();
    void ApplyDistanceCheck();

    BSTArray<SubtitleInfo,BSTArrayHeapAllocator> SubtitlePriorityArray;   // 0x8
    __declspec(align(4)) uint8_t hCurrentSpeaker[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x20
    __declspec(align(8)) uint8_t SubtitleDisplayData[0x28];   // BSTValueEventSource<HUDSubtitleDisplayEvent>, 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void UpdateSubtitles();
    bool GetGeneralSubtitlesEnabled() const;
    bool GetDialogueSubtitlesEnabled() const;
    void SetGeneralSubtitlesEnabled(bool);
    void SetDialogueSubtitlesEnabled(bool);
};   // 0x50
