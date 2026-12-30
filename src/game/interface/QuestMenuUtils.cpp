// Functions of game/interface/QuestMenuUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "types/QuestMenuUtils.h"
#include "enums/BSContainer.h"

// @f4 0x140c4b790  shared/tesforms/character/BGSBaseAlias.h:166
struct BGSBaseAlias {
    virtual void Slot0() = 0;
    virtual void Load() = 0;
    virtual void InitItem() = 0;
    virtual void QType() = 0;
    virtual void QExternalQuest() = 0;
    virtual void ClearExternalQuest() = 0;
    virtual void Notify() = 0;
};

// QuestMenuUtils_lambda_e73b3edf_operator_call: notify the optional object, then report success.
int QuestMenuUtils_lambda_e73b3edf_operator_call(void* self, BGSBaseAlias* apAlias)
{
    if (apAlias) apAlias->Notify();
    return BSContainer::Continue;
}

// @f4 0x140c4b7c0  shared/tesforms/character/BGSBaseAlias.h:166
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t QuestMenuUtils_lambda_e73b3edf_helper_func_cdecl(char* apAlias)
{
    if (apAlias != 0) {
        char* value1 = *reinterpret_cast<char**>(apAlias);
        (*reinterpret_cast<void (***)(char*)>(apAlias))[6](apAlias);
    }
    return BSContainer::Continue;
}

// @f4 0x140c4b7f0  game/interface/QuestMenuUtils.cpp:21
// Does nothing (an empty override or callback).
void QuestMenuUtils_SetDisplayingMiscObjectives()
{
}

// @f4 0x140c4b800  game/interface/QuestMenuUtils.cpp:32
struct RaceData {
    uint8_t unk00[0xf7];
    uint8_t type;
};

struct BGSQuestObjective {
    void* strDisplayText;
    RaceData* race;
};

struct BGSInstancedQuestObjective {
    bool QuestMenuUtils_IsValidForJournal();

    BGSQuestObjective* pObjective;
    uint32_t uiInstanceID;
    uint32_t eInstanceState;
};

// True for the odd states the actor's race allows.
bool BGSInstancedQuestObjective::QuestMenuUtils_IsValidForJournal() {
    uint32_t current = eInstanceState;
    if ((current == 1 || current == 3 || current == 5 || current == 7) && current != 7) {
        if (pObjective->race->type == 6 && current - 2 <= 3) {
            return false;
        }
        return true;
    }
    return false;
}

// @f4 0x140c4b840  game/interface/QuestMenuUtils.cpp:41
typedef int QUEST_TYPE;

struct TESQuest {
    char pad_0000[0x50];
    unsigned int instanceId;   // +0x50
    char pad_0054[0xf4 - 0x54];
    unsigned short flags;      // +0xf4
    bool IsEnabled() const { return (flags & 1) != 0; }
    bool IsCompleted() const { return (flags >> 1) & 1; }
};

bool TESQuest_GetActive(TESQuest* quest);                  // TESQuest::GetActive
void TESQuest_SetActive(TESQuest* quest, bool active);     // TESQuest::SetActive
TESQuest* PipboyQuestData_GetQuestFromInfo(unsigned int questId);        // PipboyQuestData::GetQuestFromInfo


// src: PC_PDB_2019 0x140c4b840
void QuestMenuUtils::ToggleQuestActiveStatus(unsigned int auiQuestId, unsigned int auiInstanceId, QUEST_TYPE aeQuestType)
{
    TESQuest* quest = PipboyQuestData_GetQuestFromInfo(auiQuestId);
    if (quest && quest->instanceId == auiInstanceId && quest->IsEnabled() && !quest->IsCompleted()) {
        TESQuest_SetActive(quest, !TESQuest_GetActive(quest));
    }
}
