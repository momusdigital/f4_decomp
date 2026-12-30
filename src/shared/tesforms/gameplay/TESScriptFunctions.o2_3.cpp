// Functions of shared/tesforms/gameplay/TESScriptFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "ScriptLocals.h"
#include "SCRIPT_PARAMETER.h"
#include "types/bhkWorld.h"

// @f4 0x14050e120  shared/tesforms/gameplay/TESScriptFunctions.cpp:22901
namespace ns_Script_PlayImpactEffectFunction {
class BGSImpactManager;
class ConsoleLog;
class NiPoint3A;
class Script;
class TESObjectCELL;
class TESObjectREFR;

class TESObjectCELL {
public:
  bhkWorld *GetHavokWorld();
};
class BGSImpactManager {
public:
  bool PlayImpactEffect(class TESObjectREFR *apRefObject, char const *apString,
                        char const *apNodeString,
                        class NiPoint3A const &aPickDir, float afPickLength,
                        bool abApplyNodeRotation, bool abUseNodeLocalRotation);
};
class ConsoleLog {
public:
  void PrintLine(const char *, ...);
};
class TESObjectREFR {
public:
  char formAndReferenceData[0xb8];
  TESObjectCELL *parentCell;
};
class __declspec(align(16)) NiPoint3A {
public:
  float x, y, z;
};
extern NiPoint3 WorldUpS;
extern float real_44000000;
extern const char str_Unable_to_find_the_reference_or_the_refe[];
extern BGSImpactManager *BSTSingletonSDMBase_pinstanceS_BGSImpactManager;
extern ConsoleLog *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;
class Script {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *params,
                              const char *compiled, unsigned &offset,
                              TESObjectREFR *reference,
                              TESObjectREFR *container, Script *script,
                              ScriptLocals *locals, ...);
  static bool PlayImpactEffectFunction(
      const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
      TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
      ScriptLocals *apScriptLocals, float &arReturnValue, unsigned &arOffset);
};

// src: PC_PDB_2019 0x14050e120
bool Script::PlayImpactEffectFunction(
    const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
    ScriptLocals *apScriptLocals, float &arReturnValue, unsigned &arOffset) {
  char pstring[260];
  char pnodeString[128] = "";
  NiPoint3 pickDir = {-WorldUpS.x, -WorldUpS.y, -WorldUpS.z};
  float fpickLength = real_44000000;
  unsigned uiapplyNodeRotation = 0, uiuseNodeLocalRotation = 0;
  bool result;
  if (ParseParameters(apParameters, apCompiledParams, arOffset, apRefObject,
                      apContainer, apScript, apScriptLocals, pstring,
                      pnodeString, &pickDir.x, &pickDir.y, &pickDir.z,
                      &fpickLength, &uiapplyNodeRotation,
                      &uiuseNodeLocalRotation)) {
    if (apRefObject && apRefObject->parentCell &&
        apRefObject->parentCell->GetHavokWorld()) {
      NiPoint3A dir = {pickDir.x, pickDir.y, pickDir.z};
      const bool applyRotation = uiapplyNodeRotation != 0;
      const bool localRotation = uiuseNodeLocalRotation != 0;
      result = BSTSingletonSDMBase_pinstanceS_BGSImpactManager->PlayImpactEffect(apRefObject, pstring,
                                               pnodeString, dir, fpickLength,
                                               applyRotation, localRotation);
      if (!result && Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Unable to play the impact effect.");
    } else {
      result = false;
      if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Unable_to_find_the_reference_or_the_refe);
    }
  } else {
    result = false;
    if (Script_m_bSystemOutput)
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Failed to extract the parameters.");
  }
  return result;
}
}   // namespace ns_Script_PlayImpactEffectFunction
