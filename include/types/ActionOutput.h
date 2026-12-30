// ActionOutput: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

class BSFixedString;
class TESIdleForm;

class ActionOutput
{
public:
    void SetAnimEvent(const BSFixedString &);
    const BSFixedString &QAnimEvent() const;
    void SetTargetAnimEvent(const BSFixedString &);
    const BSFixedString &QTargetAnimEvent() const;
    void ClearAnimEvent();
    void SetResult(int);
    int QResult() const;
    bool IsSequence() const;
    TESIdleForm *QSequence() const;
    unsigned int QSequenceIndex() const;
    unsigned int NextSequenceIndex();
    void SetAnimObjIdle(const TESIdleForm *);
    const TESIdleForm *QAnimObjIdle() const;
    void SetSequence(TESIdleForm *, unsigned int);
    void CopyTo(ActionOutput &) const;

    BSFixedString AnimEvent;   // 0x0
    BSFixedString TargetAnimEvent;   // 0x8
    int iResult;   // 0x10
    TESIdleForm *pSequence;   // 0x18
    const TESIdleForm *pAnimObjIdle;   // 0x20
    unsigned int uiSequenceIndex;   // 0x28
};   // 0x30
