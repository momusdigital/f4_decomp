#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "NiPointer.h"
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "Actor.h"
#include "BSIntrusiveRefCounted.h"
#include "ActorValue.h"
#include "AIProcess.h"
#include "types/BGSEquipSlot.h"
#include "types/Calendar.h"
#include "types/TBO_InstanceData.h"
#include "types/EquippedItemData.h"

class TESObjectCELL : public TESForm {
public:
    char cellComponents[0x20];
    unsigned short sCellFlags;
    bool HasFlag(unsigned bit) const { return ((sCellFlags >> bit) & 1) != 0; }
    TESForm* GetOwner() const;
};

struct BGSObjectInstance {
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    ~BGSObjectInstance() {
        TBO_InstanceData* data = spInstanceData;
        if (data && !data->DecRef())
            delete data;
    }
};
struct EquippedItem {
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    unsigned EquipIndex;
    NiPointer<EquippedItemData> spData;
};
template<class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    __forceinline void destroyItems(unsigned count) {
        T* item = static_cast<T*>(data);
        for (unsigned i = 0; i < count; ++i, ++item)
            item->~T();
    }
    __forceinline ~BSScrapArray() {
        if (data) {
            destroyItems(size);
            Deallocate();
            size = 0;
        }
    }
};
struct TorchCollector { BSScrapArray<EquippedItem>& items; };
extern float AIProcess_GetActorLightLevel(const AIProcess*);
extern void AIProcess_ForEachEquippedItem_lambda_5a7c05b1(AIProcess*, unsigned char, TorchCollector*);
extern void AIProcess_SetTorchEvalTimer(AIProcess*, float);
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern float Calendar_GetHour(const Calendar*);
struct SkyColor { float red, green, blue; };
struct Sky {
    char skyState[0xcc];
    SkyColor ambient;
};
class TES {
public:
    char worldState[0x98];
    Sky* pSky;
};
extern TES* tes_2;
extern float fDetectionNightEyeBonus_uValue_str, fTorchLightLevelInterior_uValue_str, fTorchLightLevelMorning_uValue_str, fTorchLightLevelNight_uValue_str, fTorchEvaluationTimer_uValue_str;
// The receiver supplies both the actor value base and the process. Actor has no declaration for this method.
// src: PC_PDB_2019 0x140d966c0
bool CalculateDarkEnoughForTorch(Actor* actor) {
    bool dark = false;
    bool keepTorch = false;
    float hour = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
    const ActorValueInfo& nightEye = *ActorValue::QInstance().pNIGHT_EYE_BONUS;
    float bonus = actor->GetActorValue(nightEye) > 0.0f ? fDetectionNightEyeBonus_uValue_str : 0.0f;
    if (actor->pParentCell && actor->pParentCell->HasFlag(0)) {
        if (!actor->pParentCell->HasFlag(5) && !actor->pParentCell->GetOwner()) {
            float light = AIProcess_GetActorLightLevel(actor->pCurrentProcess);
            if (light > 100.0f) light = 100.0f;
            light -= bonus;
            if (light >= fTorchLightLevelInterior_uValue_str) {
                BSScrapArray<EquippedItem> torchArray;
                TorchCollector collector = {torchArray};
                AIProcess_ForEachEquippedItem_lambda_5a7c05b1(actor->pCurrentProcess, 0x22, &collector);
                if (torchArray.size && !(light >= fTorchLightLevelInterior_uValue_str + 2.0 * fTorchLightLevelInterior_uValue_str)) {
                    dark = true;
                    keepTorch = true;
                }
            } else {
                dark = true;
            }
        }
    } else {
        SkyColor color = tes_2->pSky->ambient;
        if (hour > 20.0f || !(hour >= 6.0f)) {
            if (!(color.red + color.green + color.blue - bonus >= fTorchLightLevelNight_uValue_str))
                dark = true;
        } else {
            if (!(color.red + color.green + color.blue - bonus >= fTorchLightLevelMorning_uValue_str))
                dark = true;
        }
    }
    if (keepTorch)
        AIProcess_SetTorchEvalTimer(actor->pCurrentProcess, fTorchEvaluationTimer_uValue_str * 5.0f);
    else
        AIProcess_SetTorchEvalTimer(actor->pCurrentProcess, fTorchEvaluationTimer_uValue_str);
    return dark;
}
