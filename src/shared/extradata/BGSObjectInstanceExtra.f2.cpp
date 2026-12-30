// Functions of shared/extradata/BGSObjectInstanceExtra in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1400414d0  shared/tesforms/character/BGSBodyPartData.h:75
struct ValueOwner
{
    virtual ~ValueOwner();
    virtual float GetFormComponentType(void* info);
};

struct Actor
{
    uint8_t unk00[0x58];
    ValueOwner values;
};

class ActorValueInfo;
struct BGSBodyPart
{
    uint8_t unk000[0x100];
    ActorValueInfo* Data_pActorValue;
};

struct ResultList
{
    void* unk00;
    void* unk08;
    uint8_t unk10[8];
    uint32_t unk18;
};

void DoUpdate_BSScrapArray(ResultList* list, void* source, BGSBodyPart* item, float value);

struct SlotVisitor
{
    Actor** subject;
    bool* force;
    ResultList* list;
    void** source;
};

struct BGSBodyPartData
{
    uint8_t unk00[0x58];
    BGSBodyPart* slots[26];

    void BGSBodyPartData_ForEachPart_lambda_efe74f4e(SlotVisitor& visitor);
};

void BGSBodyPartData::BGSBodyPartData_ForEachPart_lambda_efe74f4e(SlotVisitor& arFunctor)
{
    for (int i = 0; i < 26; ++i)
    {
        BGSBodyPart* item = slots[i];
        if (item && item->Data_pActorValue)
        {
            float value = (*arFunctor.subject)->values.GetFormComponentType(item->Data_pActorValue);
            if (value < 100.0f || *arFunctor.force)
            {
                DoUpdate_BSScrapArray(arFunctor.list, *arFunctor.source, item, value);
                if (arFunctor.list->unk08)
                    arFunctor.list->unk18 = 0;
            }
        }
    }
}
