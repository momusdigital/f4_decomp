// QuestMenuUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSInstancedQuestObjective;

class QuestMenuUtils
{
public:
    static void SetDisplayingMiscObjectives(bool);
    static bool IsValidForJournal(const BGSInstancedQuestObjective &);
    static void ToggleQuestActiveStatus(unsigned int, unsigned int, int);
};   // 0x1
