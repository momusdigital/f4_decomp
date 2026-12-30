#include "f4_common.h"
#include "shared/ConditionCheckParams.h"
#include "TESForm.h"
#include "types/ExtraDataList.h"
#include "shared/TESCondition.h"
typedef uint64_t vfunc_t(...);

class BGSConstructibleObject;
namespace BGSMod {
namespace Attachment {
class Mod;
}
}
namespace BSCRC32 { void GenerateCRC(unsigned int &, unsigned __int64, unsigned int); }
void RobotModMenu_lambda_7a8aad27_operator_call(uint64_t *a1,uint8_t *a2);
namespace BGSMod {
namespace Attachment {
class Mod {
public:
    bool CanBeUsedOnForm(::TESForm *, ::ExtraDataList const &) const;
};
}
}
class BGSConstructibleObject {
public:
    static ::BGSConstructibleObject * FindRecipe(::TESForm const *);
};

extern int BuildABot_SelectionDirectionalExcludedMods_uiSize;
extern uint8_t * BuildABot_SelectionDirectionalExcludedMods_pTerminator;
extern int64_t BuildABot_SelectionDirectionalExcludedMods_pTable;
extern uint8_t * pPlayer_2;
extern uint64_t nsUIUtils_pModdedObject;
extern uint64_t nsUIUtils_pModdedInstanceData;

uint8_t ConditionCheckParams_ctor_TESForm(uint8_t *, uint8_t *, uint8_t *, uint8_t *);

void RobotModMenu_lambda_7a8aad27_operator_call(uint64_t *self,uint8_t *apMod)
{
    uint8_t *v1;
    bool v2;
    uint8_t *v3;
    int64_t *v4;
    uint8_t *v5;
    uint32_t home_10 [2];
    uint8_t params[112];
    uint8_t robotParams[112];

    if (apMod != (uint8_t *)0x0) {
        v3 = ((uint8_t *)(::BGSConstructibleObject::FindRecipe((::TESForm const *)(apMod))));
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)*self + 0x218)))(*self);
        ConditionCheckParams_ctor_TESForm(params,pPlayer_2,pPlayer_2,(uint8_t *)0x0);
        v2 = ((::TESCondition *)((uint8_t *)(v3 + 0x58)))->IsTrueForAllButFunction(*(::ConditionCheckParams *)(params), 0x11c0);
        if (v2) {
            ::BSCRC32::GenerateCRC(*(unsigned int *)(home_10), (uint64_t)apMod, 0);
            if (((BuildABot_SelectionDirectionalExcludedMods_pTable != 0) && (v4 = (int64_t *)((uint64_t)(BuildABot_SelectionDirectionalExcludedMods_uiSize - 1U & home_10[0]) * 0x10 + BuildABot_SelectionDirectionalExcludedMods_pTable), v4 != (int64_t *)0x0)) && (v4[1] != 0)) {
                do {
                    if ((uint8_t *)*v4 == apMod) goto LAB;
                    v4 = (int64_t *)v4[1];
                } while ((v4 != (int64_t *)0x0) && (v4 != (int64_t *)BuildABot_SelectionDirectionalExcludedMods_pTerminator));
            }
            v2 = true;
        }
        else {
LAB:
            v2 = false;
        }
        ConditionCheckParams_ctor_TESForm (robotParams,*(uint8_t **)self[1],*(uint8_t **)self[1],(uint8_t *)0x0);
        if ((v2) && (v2 = ((::TESCondition *)((uint8_t *)(v3 + 0x58)))->IsTrueForAllButFunction(*(::ConditionCheckParams *)(robotParams), 0x11c0), v2)) {
            v2 = true;
        }
        else {
            v2 = false;
        }
        nsUIUtils_pModdedObject = 0;
        nsUIUtils_pModdedInstanceData = 0;
        if (((v2) || ((*(uint8_t **)self[2] != (uint8_t *)0x0 && (*(uint8_t **)self[2] == apMod)))) && (v3 = ((uint8_t *)(::BGSConstructibleObject::FindRecipe((::TESForm const *)(apMod)))), v3 != (uint8_t *)0x0)) {
            v1 = *(uint8_t **)(*(int64_t *)self[1] + 0x100);
            v5 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)*self + 0xf0)))(*self);
            v2 = ((::BGSMod::Attachment::Mod *)(apMod))->CanBeUsedOnForm((::TESForm *)(v5), *(::ExtraDataList const *)(v1));
            if (v2) {
                *(uint8_t *)self[3] = 1;
            }
        }
    }
    return;
}
