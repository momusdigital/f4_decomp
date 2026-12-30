#include "BaseFormComponent.h"
#include "TESObjectREFR.h"
#include "NiAVObject.h"
#include "types/ExtraDataList.h"
#include "types/DestructibleObjectStage.h"
#include "types/DestructibleObjectData.h"

class DamageTypeArray;
// TESObjectREFR virtual slot 140 (0x460): Get3D; the shared header omits the virtual table.
struct TESObjectREFRSlots {
  char slots0to139[0x460];
  NiAVObject *(*Get3D)(TESObjectREFR *);
};
static inline NiAVObject *Get3D(TESObjectREFR *r) {
  return (*reinterpret_cast<const TESObjectREFRSlots *const *>(r))->Get3D(r);
}
inline float Ceiling(float fValue) {
  float fWhole = static_cast<float>(static_cast<int>(fValue));
  return fWhole - fValue >= 0.0f ? fWhole : fWhole + 1.0f;
}
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
  DestructibleObjectData *pData;
  bool UpdateCurrentDamageStage(TESObjectREFR *apRef, bool abForceUpdate);
  static void UpdateDamageStageNodes(NiAVObject *apRoot, unsigned aiStageIndex);
};
// src: PC_PDB_2019 0x14013c030
bool BGSDestructibleObjectForm::UpdateCurrentDamageStage(TESObjectREFR *apRef,
                                                         bool abForceUpdate) {
  if (!Get3D(apRef))
    return false;
  float fHealth = apRef->spExtraList.pPtr->GetObjectHealth();
  unsigned uiStage;
  if (fHealth == -1.0f) {
    uiStage = 0;
  } else {
    uiStage = 0;
    fHealth = fHealth * 100.0f / pData->iHealth;
    unsigned char ucPercent =
        static_cast<unsigned char>(static_cast<unsigned>(Ceiling(fHealth)));
    for (unsigned i = 0; i < pData->cNumStages; ++i) {
      DestructibleObjectStage *pStage =
          (pData && i < pData->cNumStages) ? pData->pStagesArray[i] : 0;
      if (pStage->cHealthPercentage < ucPercent)
        break;
      if (pStage->cModelDamageStage)
        uiStage = pStage->cModelDamageStage;
    }
  }
  if (uiStage || abForceUpdate) {
    UpdateDamageStageNodes(Get3D(apRef), uiStage);
    return true;
  }
  return false;
}
