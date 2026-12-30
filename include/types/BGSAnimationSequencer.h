// BGSAnimationSequencer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSource.h"

class BGSActionData;
struct BSAnimationGraphEvent;
class BSFixedString;

class BGSAnimationSequencer
{
public:
    static bool EvaluateSequence(BGSActionData &);
    static BGSActionData *TriggerNextAnim(const BSAnimationGraphEvent &, BSTEventSource<BSAnimationGraphEvent> *);
    unsigned int QNumSequences();
    BGSActionData *Do_TriggerNextAnim(const BSFixedString &);
    static bool AnimNameFromEndEvent(const BSFixedString &, BSFixedString &);
    void AddSequence(const BGSActionData &);
    static bool NoAnimationEvent(const BSFixedString &);
    BGSActionData *RemoveSequence(const BSFixedString &);

    unsigned int uiNumSequences;   // 0x0
    __declspec(align(8)) uint8_t ActionsM[0x30];   // BSTHashMap<BSFixedString,BGSActionData *,BSTDefaultScatterTable>, 0x8
};   // 0x38
