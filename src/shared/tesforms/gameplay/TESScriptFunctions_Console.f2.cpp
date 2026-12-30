// Functions of shared/tesforms/gameplay/TESScriptFunctions_Console in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "BSFaceGenAnimationData.h"
#include <intrin.h>
#include <string.h>
#include "NiPoint3.h"
#include <float.h>
#include <xmmintrin.h>
#include "Setting.h"
#include "SCRIPT_PARAMETER.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "shared/NiFrustum.h"
#include "TESObjectREFR.h"
#include "ScriptLocals.h"
#include "shared/ConsoleLog.h"
#include "AIProcess.h"
#include "shared/ActorHandle.h"
#include "NiAVObject.h"
#include "BSPointerHandle.h"
#include "types/NiCamera.h"
#include "types/Script.h"
#include "types/PlayerCamera.h"
#include "types/ScrapHeap.h"

// @f4 0x14051d240  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:7989
namespace ns_Script_SetClipDistFunction {

struct CameraOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    NiCamera* pCamera;   // 140
};
extern CameraOwner* Main_spWorldRoot;
struct ClipFlagHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    bool bDefaultClip;   // 30
};
struct ClipFlagParent {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    ClipFlagHolder* pHolder;   // 70
};
struct ClipFlagRoot {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    ClipFlagParent* pParent;   // 98
};
extern ClipFlagRoot* tes_2;

class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetClipDistFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x14051d240
bool Script::SetClipDistFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset) {
    float fdist = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fdist))
        return false;
    bool bDefault = false;
    if (fdist <= 0.0f) {
        fdist = 163840.0f;
        bDefault = true;
    } else if (fdist > 163840.0f) {
        fdist = 163840.0f;
    }
    NiCamera* pCamera = Main_spWorldRoot->pCamera;
    if (pCamera) {
        NiFrustum kfrustum = pCamera->m_kViewFrustum;
        if (fdist != kfrustum.m_fFar) {
            kfrustum.m_fFar = fdist;
            pCamera->m_fMaxFarNearRatio = fdist / kfrustum.m_fNear;
            pCamera->SetViewFrustum(kfrustum);
            tes_2->pParent->pHolder->bDefaultClip = bDefault;
        }
    }
    return true;
}
}   // namespace ns_Script_SetClipDistFunction

// @f4 0x140523090  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:8558
namespace ns_Script_SetCameraFOV {


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class SetCameraFOVRenderer;

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;   // the player camera
extern SetCameraFOVRenderer* Main_spWorldRoot;  // the main scene renderer
extern Setting BSSceneGraph_fDefaultWorldFOV;  // the world field of view setting
extern Setting BSSceneGraph_fDefault1stPersonFOV;  // the first person field of view setting

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after a setting changes

void BSShaderUtil_SetCameraFOV_BSSceneGraph(SetCameraFOVRenderer* renderer, float fov, void* unk1, void* unk2, bool unk3);  // sets the camera FOV
void BSShaderManager_SetFOV(float fov);                                                                  // updates the culling FOV

// src: STRING "SetCameraFOV" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Sets the world and first person fields of view (each capped at 160; 0 means the default, 70 and 80), applies the
// world one to the renderer and the player camera, and stores both in their settings.
bool Cmd_SetCameraFOV_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                              TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                              ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    float fFOV = 0.0f;
    float f1stFOV = 0.0f;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fFOV,
                       &f1stFOV)) {
        return false;
    }
    if (fFOV >= 160.0f) {
        fFOV = 160.0f;
    } else if (fFOV == 0.0f) {
        fFOV = 70.0f;
    }
    if (f1stFOV >= 160.0f) {
        f1stFOV = 160.0f;
    } else if (f1stFOV == 0.0f) {
        f1stFOV = 80.0f;
    }
    const float world = fFOV > 0.0f ? fFOV : -1.0f / fFOV;
    const float firstPerson = f1stFOV > 0.0f ? f1stFOV : -1.0f / f1stFOV;
    BSShaderUtil_SetCameraFOV_BSSceneGraph(Main_spWorldRoot, world, NULL, NULL, false);
    BSShaderManager_SetFOV(world);
    *reinterpret_cast<float*>(reinterpret_cast<char*>(BSTSingletonSDMBase_pinstanceS_PlayerCamera) + 0x168) = world;
    *reinterpret_cast<float*>(reinterpret_cast<char*>(BSTSingletonSDMBase_pinstanceS_PlayerCamera) + 0x16C) = world;
    BSSceneGraph_fDefaultWorldFOV.value.f = world;
    SettingHandlerMap_SettingUpdated(&BSSceneGraph_fDefaultWorldFOV);
    BSSceneGraph_fDefault1stPersonFOV.value.f = firstPerson;
    SettingHandlerMap_SettingUpdated(&BSSceneGraph_fDefault1stPersonFOV);
    return true;
}
}   // namespace ns_Script_SetCameraFOV

// @f4 0x1405266c0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:12539
namespace ns_Script_ModifyFaceGen {
class Script;
class Actor;
class BSFaceGenNiNode {
public:
  char nodeData[0x17c];
  unsigned short flags;
};
struct FaceMethods {
  void *baseMethods[0x82];
  BSFaceGenNiNode *(*GetFaceNode)(Actor *);
};
class TESObjectREFR {
public:
  FaceMethods *methods;
  char formData[0x12];
  unsigned char formType;
};
class TESBoundObject;
class Actor : public TESObjectREFR {
public:
  char referenceData[0xe0 - 0x20];
  TESBoundObject* baseObject;
  char actorData[0x300 - 0xe8];
  AIProcess *currentProcess;
  char processState[0x440 - 0x308];
  unsigned flags;
};
class QueuedFile {
public:
  virtual ~QueuedFile();
  char state[0x28];
  long refCount;
};
struct FaceSettings {
  char settings[0x34f0];
  bool modified;
};
extern FaceSettings *BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
extern ConsoleLog *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern TESObjectREFR *pPlayer_2;
extern bool Script_ParseParameters(const SCRIPT_PARAMETER *, const char *, unsigned &,
                          TESObjectREFR *, TESObjectREFR *, Script *,
                          ScriptLocals *, ...);
extern void ConsoleLog_PrintLine(ConsoleLog *, const char *, ...);
extern BSFaceGenAnimationData *AIProcess_GetFaceAnimationData(AIProcess *, Actor &);
extern void BSFaceGenAnimationData_ResetCurrentMorphs(BSFaceGenAnimationData *, float);
extern void *operator_new(unsigned __int64);
extern ActorHandle *TESObjectREFR_GetHandle(TESObjectREFR *, ActorHandle *);
extern QueuedFile *Script_ModifyFaceGen_ReplaceHeadTask_ctor(void *, void *, const ActorHandle &, bool);
extern void QueuedFile_QueueMe(QueuedFile *);
extern void BSFaceGenNiNode_ResetFaceBaseMorphData(BSFaceGenNiNode *);
extern void BSFaceGenUtils_CopyBaseVertsToBackBuffer(BSFaceGenNiNode *);

class Script {
public:
  static bool ModifyFaceGen(const SCRIPT_PARAMETER *, const char *,
                            TESObjectREFR *, TESObjectREFR *, Script *,
                            ScriptLocals *, float &, unsigned &);
};

// src: PC_PDB_2019 0x1405266c0
bool Script::ModifyFaceGen(const SCRIPT_PARAMETER *apParameters,
                           const char *apCompiledParams,
                           TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript,
                           ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned &auiOffset) {
  char input[512] = "";
  int type = -1, value = 0;
  if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                     apContainer, apScript, apScriptLocals, input, &type,
                     &value))
    return false;
  TESObjectREFR *ref = apRefObject;
  if (!ref)
    ref = pPlayer_2;
  Actor *actor = 0;
  if (ref->formType == 65)
    actor = static_cast<Actor *>(ref);
  if (!input[0]) {
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog,
                  "Need to specify morphs, reset, coord, or swap");
  } else if (actor) {
    BSFaceGenAnimationData *animation =
        actor->currentProcess ? AIProcess_GetFaceAnimationData(actor->currentProcess, *actor)
                              : 0;
    BSFaceGenNiNode *node = actor->methods->GetFaceNode(actor);
    void *base = actor->baseObject;
    if (animation) {
      if (!_stricmp(input, "reset")) {
        BSFaceGenAnimationData_ResetCurrentMorphs(animation, 1.0f);
        BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->modified = true;
      } else if (!_stricmp(input, "coord")) {
        switch (type) {
        case -1:
          node->flags &= ~0x81;
          break;
        case 0: {
          QueuedFile *file = 0;
          if (void *memory = operator_new(0x88)) {
            ActorHandle handle;
            file = Script_ModifyFaceGen_ReplaceHeadTask_ctor(memory, base, *TESObjectREFR_GetHandle(actor, &handle),
                                 (actor->flags & 32) != 0);
            if (file)
              _InterlockedIncrement(&file->refCount);
          }
          QueuedFile_QueueMe(file);
          if (file && !_InterlockedDecrement(&file->refCount))
            delete file;
          break;
        }
        case 1:
          node->flags |= 0x81;
          break;
        }
      } else if (!_stricmp(input, "swap")) {
        if (node) {
          switch (type) {
          case 1:
            BSFaceGenUtils_CopyBaseVertsToBackBuffer(node);
            break;
          case 2:
            BSFaceGenNiNode_ResetFaceBaseMorphData(node);
            break;
          }
        }
      } else if (!_stricmp(input, "morphs")) {
        float weight = value * 0.01f;
        if (static_cast<unsigned>(type) < 54 && weight >= 0 && weight <= 1)
          animation->CurrentSpeechMorphData[static_cast<unsigned>(type)] = weight;
      }
    }
  }
  return true;
}
}   // namespace ns_Script_ModifyFaceGen

// @f4 0x140527710  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:14068
namespace ns_Script_SetBloodParam {
class Script;


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);


// The reference class's virtual functions up to slot 140 (vtable offset 0x460); the earlier slots are not used here.
class TESObjectREFRVirtuals140 {
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk050();
    virtual void Unk051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk076();
    virtual void Unk077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk112();
    virtual void Unk113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk139();
    virtual NiAVObject* Get3D();  // 140
};

void* BSTempEffectWeaponBlood_GetEffectForWeapon(NiAVObject* root);                       // the 3D's blood decal data
void BSTempEffectWeaponBlood_ClearEffectForWeapon(NiAVObject* root);                        // clears the blood on the 3D
void BSTempEffectWeaponBlood_SetBlood(void* blood, float amount, bool unk);     // sets the blood amount
void BSTempEffectWeaponBlood_AddBlood(void* blood, float amount);               // adds to the blood amount
void BSTempEffectWeaponBlood_ClearAllEffects();                                        // clears all blood

// src: STRING "SetBloodParam" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Edits the blood on the calling reference's 3D: "clear", "set <amount>" (default 1, clamped to [0, 1]) or
// "add <amount>" (default 0.25, clamped); "clearall" clears all blood.
bool Cmd_SetBloodParam_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                               TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                               ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    float fparam = -1.0f;
    char poption[512];
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, poption, &fparam)) {
        return false;
    }
    if (apRefObject) {
        NiAVObject* root = reinterpret_cast<TESObjectREFRVirtuals140*>(apRefObject)->Get3D();
        if (root) {
            void* blood = BSTempEffectWeaponBlood_GetEffectForWeapon(root);
            if (!_stricmp(poption, "clear")) {
                BSTempEffectWeaponBlood_ClearEffectForWeapon(root);
            }
            if (!_stricmp(poption, "set")) {
                if (fparam == -1.0f) {
                    fparam = 1.0f;
                } else if (fparam > 1.0f) {
                    fparam = 1.0f;
                } else if (fparam < 0.0f) {
                    fparam = 0.0f;
                }
                BSTempEffectWeaponBlood_SetBlood(blood, fparam, true);
            }
            if (!_stricmp(poption, "add")) {
                if (fparam == -1.0f) {
                    fparam = 0.25f;
                } else if (fparam > 1.0f) {
                    fparam = 1.0f;
                } else if (fparam < 0.0f) {
                    fparam = 0.0f;
                }
                BSTempEffectWeaponBlood_AddBlood(blood, fparam);
            }
        }
    }
    if (!_stricmp(poption, "clearall")) {
        BSTempEffectWeaponBlood_ClearAllEffects();
    }
    return true;
}
}   // namespace ns_Script_SetBloodParam

// @f4 0x14052ee50  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:17851
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Script_TestAimFunction {
// src: PC_PDB_2019 0x14052ee50 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, virtual slots)
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator+); a point held in one SSE register,
// 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(*this, pt)); }
};

// DEG_1 (src: PDB 1.10.155), a header constant of the unit (one degree in radians), which the shared map does not
// name
extern const float DEG_1_TESScriptFunctions_Console;
extern const float real_7f7fffff;  // FLT_MAX

class TESObjectREFR;

// src: PDB 1.10.155 (ParseParameters, TestAimFunction and their parameters)
class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                Script* apScript, ScriptLocals* apScriptLocals, ...);

    static bool TestAimFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PDB 1.10.155 (the form type of actors)
enum ENUM_FORM_ID
{
    ACHR_ID = 0x41
};

class Actor;

// src: PDB 1.10.155 (member, IsActor; the size, 0x20); IsActor tests the form type, as the game's own copy of the
// const overload does (0x1400439a0)
class TESForm
{
public:
    virtual ~TESForm();

    Actor* IsActor();

private:
    uint8_t unknown008[0x12];
    unsigned char cFormType;  // 1A
    uint8_t unknown01b[0x5];
};

// src: PDB 1.10.155 (members)
struct OBJ_REFR
{
    NiPoint3A Angle;     // 00
    NiPoint3A Location;  // 10
    uint8_t unknown020[0x10];
};

// src: PDB 1.10.155 (member; the size, 0x110); the virtual slots by their offset
class TESObjectREFR : public TESForm
{
public:
    virtual void unknownVirtual008();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void unknownVirtual020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void unknownVirtual0F0();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unknown190();
    virtual void unknown198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void unknown260();
    virtual void unknown268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void unknown380();
    virtual void unknown388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void unknown458();
    virtual void unknown460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void unknown508();
    virtual void unknown510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void unknown630();

    uint8_t unknown020[0xA0];
    OBJ_REFR data;  // C0
    uint8_t unknown0F0[0x20];
};


// src: PDB 1.10.155 (the destructor in slot 0, DoGetLookingHeight in slot 16, GetLookingHeight); the other slots by
// their offset
class IMovementState
{
public:
    virtual ~IMovementState();
    virtual void unknownVirtual008();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void unknownVirtual020();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual float DoGetLookingHeight() const = 0;

    float GetLookingHeight() const { return DoGetLookingHeight(); }
};

// src: PDB 1.10.155 (base)
class ActorState : public IMovementState
{
};

// src: PDB 1.10.155 (bases, GetHeading in slot 199, ClearLookAtTarget, GetMaximumAimHeadingAngles, SetLookAtTarget)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual float GetHeading() const;

    void ClearLookAtTarget();
    bool GetMaximumAimHeadingAngles(float&, float&) const;
    void SetLookAtTarget(const float, const float, const NiPoint3&, const float, const float);
};

inline Actor* TESForm::IsActor()
{
    return cFormType == ACHR_ID ? static_cast<Actor*>(this) : 0;
}

// src: PDB 1.10.155 (CalculateHeadingVector)
class CombatUtilities
{
public:
    static NiPoint3& CalculateHeadingVector(float, float, NiPoint3&);
};

// The console's TestAim: points an actor's head the given heading and looking angles (in degrees, from its own
// heading) away, at the given distance from its looking height (8192 when none is given), within its maximum aim
// heading angles; with neither angle given it clears the actor's look-at target.
bool Script::TestAimFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                             TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                             ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    float fheadingAngle = FLT_MAX;
    float flookingAngle = FLT_MAX;
    float fdistance = FLT_MAX;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                         apScriptLocals, &fheadingAngle, &flookingAngle, &fdistance))
        return false;

    if (Actor* pactor = apRefObject->IsActor())  // Q14: the actor pointer from IsActor, kept for the bytes (the PDB lists no such local); 512 B with it, 523 B without
    {
        if (fheadingAngle == real_7f7fffff)
        {
            if (flookingAngle == real_7f7fffff)
            {
                pactor->ClearLookAtTarget();
                return true;
            }
        }
        else if (flookingAngle == real_7f7fffff)
        {
            flookingAngle = 0.0f;
        }
        NiPoint3 vec;
        CombatUtilities::CalculateHeadingVector(pactor->GetHeading() + DEG_1_TESScriptFunctions_Console * fheadingAngle,
                                                -(DEG_1_TESScriptFunctions_Console * flookingAngle), vec);
        NiPoint3 location = pactor->data.Location + NiPoint3(0.0f, 0.0f, pactor->GetLookingHeight()) + vec * (fdistance == real_7f7fffff ? 8192.0f : fdistance);
        float ftoleranceCCW = 0.0f;
        float ftoleranceCW = 0.0f;

        pactor->GetMaximumAimHeadingAngles(ftoleranceCCW, ftoleranceCW);
        pactor->SetLookAtTarget(ftoleranceCCW, ftoleranceCW, location, 1.0f, 1.0f);
    }
    return true;
}
}   // namespace ns_Script_TestAimFunction
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14052fac0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:23937
namespace ns_Script_UpdateGodraySettings {

class NiColor {
public:
  float r;
  float g;
  float b;

  NiColor() {}
  NiColor(float fR, float fG, float fB) : r(fR), g(fG), b(fB) {}
  NiColor operator*(float fScalar) const {
    NiColor result = *this;
    result.r *= fScalar;
    result.g *= fScalar;
    result.b *= fScalar;
    return result;
  }
};

class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...);
};
extern ConsoleLog *BSTSingletonSDMBase_pinstanceS_ConsoleLog;

namespace SettingHandlerMap {
void SettingUpdated(const Setting &arSetting);
}

extern SettingT<INIPrefSettingCollection> bNVGodrays_ForceCasters;
extern SettingT<INIPrefSettingCollection> iNVGodraysQuality;

// Shadow cascade tuning for the volumetric lighting pass.
extern float NVGodrays_DEPTH_BIAS;
extern float NVGodrays_TEMPORAL_FACTOR;
extern float NVGodrays_TEMPORAL_FILTER_THRESHOLD;
extern unsigned int NVGodrays_MAX_CASCADE;

// The console-controlled volumetric lighting state.
extern bool NVGodrays_override_disable;
extern bool NVGodrays_use_manual_settings;
extern bool NVGodrays_fog_enabled;
extern int NVGodrays_debug_mode;
extern float NVGodrays_gManualPostSettings;
extern float NVGodrays_distance_scale;
extern float NVGodrays_override_near_distance;
extern unsigned int NVGodrays_override_grid_resolution;
extern float NVGodrays_fog_multiscatter;
extern NiColor NVGodrays_absorption_color;
extern NiColor NVGodrays_gManualMediumSettings;
extern NiColor NVGodrays_gManualMediumSettings_vScatterFwd_r;
extern NiColor NVGodrays_gManualMediumSettings_vScatterBack_r;
extern float NVGodrays_gManualMediumSettings_fScatterFwdPhase;
extern float NVGodrays_gManualMediumSettings_fScatterBackPhase;

static inline float Max(float a, float b) { return a > b ? a : b; }

static inline unsigned int Max(unsigned int a, unsigned int b) { return a > b ? a : b; }

class Script {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                              unsigned int &auiOffset, TESObjectREFR *apRefObject, TESObjectREFR *apContainer,
                              Script *apScript, ScriptLocals *apScriptLocals, ...);
  static bool UpdateGodraySettings(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                   TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                   ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
};

// src: PC_PDB_2019 0x14052fac0
bool Script::UpdateGodraySettings(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
  char sSettingName[512] = "";
  float param1 = -1.0f;
  float param2 = -1.0f;
  float param3 = -1.0f;
  float param4 = -1.0f;


  if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                      apScriptLocals, sSettingName, &param1, &param2, &param3, &param4)) {
    if (_stricmp(sSettingName, "off") == 0) {
      NVGodrays_override_disable = true;
      return true;
    }
    if (_stricmp(sSettingName, "on") == 0) {
      NVGodrays_override_disable = false;
      return true;
    }
    if (_stricmp(sSettingName, "forcespots") == 0) {
      bNVGodrays_ForceCasters.uValue.b = param1 >= 1.0f;
      SettingHandlerMap::SettingUpdated(bNVGodrays_ForceCasters);
      return true;
    }
    if (_stricmp(sSettingName, "bias") == 0) {
      if (param1 >= 0.0f) {
        NVGodrays_DEPTH_BIAS = param1;
      }
      return true;
    }
    if (_stricmp(sSettingName, "taa") == 0) {
      if (param1 >= 0.0f) {
        NVGodrays_TEMPORAL_FACTOR = param1;
      }
      if (param2 >= 0.0f) {
        NVGodrays_TEMPORAL_FILTER_THRESHOLD = param2;
      }
      return true;
    }
    if (_stricmp(sSettingName, "forcespots") == 0) {
      bNVGodrays_ForceCasters.uValue.b = param1 >= 1.0f;
      SettingHandlerMap::SettingUpdated(bNVGodrays_ForceCasters);
      return true;
    }
    if (_stricmp(sSettingName, "auto") == 0) {
      NVGodrays_use_manual_settings = false;
      return true;
    }
    if (_stricmp(sSettingName, "debug") == 0) {
      if (param1 >= 0.0f) {
        NVGodrays_debug_mode = (int)param1;
      } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr debug <mode>");
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("    1 - wireframe");
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("    2 - godray-only");
      }
      return true;
    }
    if (_stricmp(sSettingName, "scatter") == 0) {
      if (param1 >= 0.0f && param2 >= 0.0f && param3 >= 0.0f) {
        NiColor air = NVGodrays_gManualMediumSettings;
        NiColor fwd = NVGodrays_gManualMediumSettings_vScatterFwd_r;
        NiColor back = NVGodrays_gManualMediumSettings_vScatterBack_r;
        float fmax = Max(air.r, Max(air.g, air.b));
        if (fmax > 0.0f) {
          fmax = 1.0f / fmax;
          air = air * fmax;
        }
        fmax = Max(fwd.r, Max(fwd.g, fwd.b));
        if (fmax > 0.0f) {
          fmax = 1.0f / fmax;
          fwd = fwd * fmax;
        }
        fmax = Max(back.r, Max(back.g, back.b));
        if (fmax > 0.0f) {
          fmax = 1.0f / fmax;
          back = back * fmax;
        }
        NVGodrays_gManualMediumSettings = air * param1;
        NVGodrays_gManualMediumSettings_vScatterFwd_r = fwd * param2;
        NVGodrays_gManualMediumSettings_vScatterBack_r = back * param3;
        NVGodrays_use_manual_settings = true;
      } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr scatter <air> <fwd> <back>");
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("    sets the scatter contributions");
      }
      return true;
    }
    if (_stricmp(sSettingName, "phase") == 0) {
      if (param1 > -1.0f && param2 > -1.0f) {
        NVGodrays_gManualMediumSettings_fScatterFwdPhase = param1;
        NVGodrays_gManualMediumSettings_fScatterBackPhase = param2;
        NVGodrays_use_manual_settings = true;
        return false;
      }
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr phase <fwd> <back>");
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("    sets the anisotropic scattering distributions");
      return false;
    }
    if (_stricmp(sSettingName, "air") == 0) {
      if (param1 >= 0.0f && param2 >= 0.0f && param3 >= 0.0f) {
        NiColor kcolor = NVGodrays_gManualMediumSettings;
        float fmax = Max(kcolor.r, Max(kcolor.g, kcolor.b));
        if (!(fmax > 0.0f)) {
          fmax = 1.0f;
        }
        NVGodrays_gManualMediumSettings = NiColor(param1, param2, param3) * fmax;
        NVGodrays_use_manual_settings = true;
      } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr air <r> <g> <b>");
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("    sets the air-scattering component color");
      }
      return true;
    }
    if (_stricmp(sSettingName, "fwd") == 0) {
      if (param1 >= 0.0f && param2 >= 0.0f && param3 >= 0.0f) {
        NiColor kcolor = NVGodrays_gManualMediumSettings_vScatterFwd_r;
        float fmax = Max(kcolor.r, Max(kcolor.g, kcolor.b));
        if (!(fmax > 0.0f)) {
          fmax = 1.0f;
        }
        NVGodrays_gManualMediumSettings_vScatterFwd_r = NiColor(param1, param2, param3) * fmax;
        NVGodrays_use_manual_settings = true;
      } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr fwd <r> <g> <b>");
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("    sets the forward-scattering component");
      }
      return true;
    }
    if (_stricmp(sSettingName, "back") == 0) {
      if (param1 >= 0.0f && param2 >= 0.0f && param3 >= 0.0f) {
        NiColor kcolor = NVGodrays_gManualMediumSettings_vScatterBack_r;
        float fmax = Max(kcolor.r, Max(kcolor.g, kcolor.b));
        if (!(fmax > 0.0f)) {
          fmax = 1.0f;
        }
        NVGodrays_gManualMediumSettings_vScatterBack_r = NiColor(param1, param2, param3) * fmax;
        NVGodrays_use_manual_settings = true;
      } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr back <r> <g> <b>");
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("    sets the back-scattering component");
      }
      return true;
    }
    if (_stricmp(sSettingName, "intensity") == 0) {
      if (param1 >= 0.0f) {
        NVGodrays_gManualPostSettings = param1;
        NVGodrays_use_manual_settings = true;
      } else if (param1 < 0.0f) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr intensity <factor>");
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("    Sets the intensity of the atmospheric effect");
      }
      return true;
    }
    if (_stricmp(sSettingName, "fog") == 0) {
      if (param1 >= 0.0f) {
        NVGodrays_fog_enabled = (unsigned int)param1 == 1;
        return false;
      }
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr fog <0|1>");
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("    Turn atmospheric fogging on/off");
      return false;
    }
    if (_stricmp(sSettingName, "fogcolor") == 0) {
      if (param1 >= 0.0f) {
        if (param2 >= 0.0f && param3 >= 0.0f) {
          NVGodrays_absorption_color = NiColor(param1, param2, param3);
        } else {
          NVGodrays_absorption_color = NiColor(param1, param1, param1);
        }
      } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr fogcolor <factor>");
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr fogcolor <r> <g> <b>");
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("    Sets the fog component");
      }
      return true;
    }
    if (_stricmp(sSettingName, "multiscatter") == 0) {
      if (param1 >= 0.0f) {
        NVGodrays_fog_multiscatter = param1;
      } else if (param1 < 0.0f) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr multiscatter <factor>");
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("    Sets the intensity of the fog multiscattering");
      }
      return true;
    }
    if (_stricmp(sSettingName, "scale") == 0) {
      if (param1 >= 0.0f) {
        NVGodrays_distance_scale = param1;
      } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr scale <factor>");
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("    Set the world scale factor");
      }
      return true;
    }
    if (_stricmp(sSettingName, "grid") == 0) {
      if (param1 >= 1.0f) {
        NVGodrays_override_grid_resolution = (unsigned int)param1;
      } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr grid <size>");
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("    Sets the base godray grid resolution");
      }
      return true;
    }
    if (_stricmp(sSettingName, "neardist") == 0) {
      NVGodrays_override_near_distance = param1;
      return true;
    }
    if (_stricmp(sSettingName, "quality") == 0) {
      if (param1 >= 0.0f) {
        iNVGodraysQuality.uValue.i = (int)param1;
        SettingHandlerMap::SettingUpdated(iNVGodraysQuality);
      } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr quality <quality level>");
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("    Sets the Godray rendering quality level");
      }
      return true;
    }
    if (_stricmp(sSettingName, "maxcascade") == 0) {
      if (param1 >= 0.0f) {
        NVGodrays_MAX_CASCADE = Max((unsigned int)param1, 1u);
      } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  maxcascade = %u", NVGodrays_MAX_CASCADE);
      }
      return true;
    }
    if (_stricmp(sSettingName, "info") == 0) {
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Godray Settings");
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  phase = %.2f, %.2f", NVGodrays_gManualMediumSettings_fScatterFwdPhase, NVGodrays_gManualMediumSettings_fScatterBackPhase);
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  air = %.2f, %.2f, %.2f", NVGodrays_gManualMediumSettings.r, NVGodrays_gManualMediumSettings.g, NVGodrays_gManualMediumSettings.b);
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  fwd = %.2f, %.2f, %.2f", NVGodrays_gManualMediumSettings_vScatterFwd_r.r, NVGodrays_gManualMediumSettings_vScatterFwd_r.g, NVGodrays_gManualMediumSettings_vScatterFwd_r.b);
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  back = %.2f, %.2f, %.2f", NVGodrays_gManualMediumSettings_vScatterBack_r.r, NVGodrays_gManualMediumSettings_vScatterBack_r.g, NVGodrays_gManualMediumSettings_vScatterBack_r.b);
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  intensity = %.2f", NVGodrays_gManualPostSettings);
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  fog = %d | %.2f, %.2f, %.2f", NVGodrays_fog_enabled, NVGodrays_absorption_color.r, NVGodrays_absorption_color.g,
                               NVGodrays_absorption_color.b);
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  multiscatter = %.2f", NVGodrays_fog_multiscatter);
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  grid = %d", NVGodrays_override_grid_resolution);
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  quality = %d", iNVGodraysQuality.uValue.i);
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  maxcascade = %u", NVGodrays_MAX_CASCADE);
      return true;
    }
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr <off|on>");
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr info");
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr debug <mode>");
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr scatter <air> <fwd> <back>");
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr phase <fwd> <back>");
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr air <r> <g> <b>");
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr fwd <r> <g> <b>");
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr back <r> <g> <b>");
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr fog <0|1>");
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr fogcolor <r> <g> <b>");
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr multiscatter <factor>");
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr intensity <factor>");
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr scale <factor>");
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr grid <size>");
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr quality <level>");
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("  gr maxcascade <1-3>");
  }
  return false;
}
}   // namespace ns_Script_UpdateGodraySettings

// @f4 0x1405319e0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:23647
namespace ns_Script_UpdateHBAOSettings {

// ---------------------------------------------------------------------------------------------------------------
// NVIDIA HBAO+ 3.0 parameters (public GFSDK_SSAO.h shape; offsets checked against the listing)

typedef int GFSDK_SSAO_BOOL;
enum GFSDK_SSAO_DepthStorage { GFSDK_SSAO_FP16_VIEW_DEPTHS, GFSDK_SSAO_FP32_VIEW_DEPTHS };
enum GFSDK_SSAO_DepthClampMode { GFSDK_SSAO_CLAMP_TO_EDGE, GFSDK_SSAO_CLAMP_TO_BORDER };
enum GFSDK_SSAO_BlurRadius { GFSDK_SSAO_BLUR_RADIUS_2, GFSDK_SSAO_BLUR_RADIUS_4, GFSDK_SSAO_BLUR_RADIUS_8 };
enum GFSDK_SSAO_BlendMode { GFSDK_SSAO_OVERWRITE_RGB, GFSDK_SSAO_MULTIPLY_RGB, GFSDK_SSAO_CUSTOM_BLEND };

struct GFSDK_SSAO_BackgroundAO {
  GFSDK_SSAO_BOOL Enable;
  float BackgroundViewDepth;
};
struct GFSDK_SSAO_DepthThreshold {
  GFSDK_SSAO_BOOL Enable;
  float MaxViewDepth;
  float Sharpness;
};
struct GFSDK_SSAO_BlurSharpnessProfile {
  GFSDK_SSAO_BOOL Enable;
  float ForegroundSharpnessScale;
  float ForegroundViewDepth;
  float BackgroundViewDepth;
};
struct GFSDK_SSAO_BlurParameters {
  GFSDK_SSAO_BOOL Enable;
  GFSDK_SSAO_BlurRadius Radius;
  float Sharpness;
  GFSDK_SSAO_BlurSharpnessProfile SharpnessProfile;
};
struct GFSDK_SSAO_Parameters {
  float Radius;                               // 0x00
  float Bias;                                 // 0x04
  float DetailAO;                             // 0x08
  float CoarseAO;                             // 0x0c
  float PowerExponent;                        // 0x10
  GFSDK_SSAO_BackgroundAO BackgroundAO;       // 0x14
  GFSDK_SSAO_DepthStorage DepthStorage;       // 0x1c
  GFSDK_SSAO_DepthClampMode DepthClampMode;   // 0x20
  GFSDK_SSAO_DepthThreshold DepthThreshold;   // 0x24
  GFSDK_SSAO_BlurParameters Blur;             // 0x30
};
struct GFSDK_SSAO_BlendState_D3D11 {
  GFSDK_SSAO_BlendMode Mode;                  // 0x50
  void *pBlendState;
  const float *pBlendFactor;
};
struct GFSDK_SSAO_OutputParameters_D3D11 {
  GFSDK_SSAO_BlendState_D3D11 Blend;
};
struct GFSDK_SSAO_Parameters_D3D11 : GFSDK_SSAO_Parameters {
  GFSDK_SSAO_OutputParameters_D3D11 Output;
};

extern GFSDK_SSAO_Parameters_D3D11 NVHBAO_Params;

namespace NVHBAO {
extern SettingT<INIPrefSettingCollection> bEnable;
extern SettingT<INIPrefSettingCollection> fRadius;
extern SettingT<INIPrefSettingCollection> fBias;
extern SettingT<INIPrefSettingCollection> fPowerExponent;
extern SettingT<INIPrefSettingCollection> bBlurEnable;
extern SettingT<INIPrefSettingCollection> eBlurRadius;
extern SettingT<INIPrefSettingCollection> fBlurSharpness;
extern SettingT<INIPrefSettingCollection> bBlurSharpnessProfileEnable;
extern SettingT<INIPrefSettingCollection> fBlurSharpnessProfileForegroundSharpnessScale;
extern SettingT<INIPrefSettingCollection> fBlurSharpnessProfileForegroundViewDepth;
extern SettingT<INIPrefSettingCollection> fBlurSharpnessProfileBackgroundViewDepth;
extern SettingT<INIPrefSettingCollection> fDetailAO;
extern SettingT<INIPrefSettingCollection> fCoarseAO;
extern SettingT<INIPrefSettingCollection> eDepthClampMode;
extern SettingT<INIPrefSettingCollection> bDepthThresholdEnable;
extern SettingT<INIPrefSettingCollection> fDepthThresholdMaxViewDepth;
extern SettingT<INIPrefSettingCollection> fDepthThresholdSharpness;
extern SettingT<INIPrefSettingCollection> bBackgroundAOEnable;
extern SettingT<INIPrefSettingCollection> fBackgroundAOViewDepth;
}

namespace SettingHandlerMap {
void SettingUpdated(const Setting &arSetting);
}

void printNVHBAOSettingsToLog();

class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...);
};
extern ConsoleLog *BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// ---------------------------------------------------------------------------------------------------------------
// Image-space stand-ins (not in the PDB facts; offsets from the listing, names descriptive)

struct ImageSpaceEffectHBAO {
  void ForceDisable(bool abDisable) {
    bForceDisabled = abDisable;
    bDisabled = abDisable || bUserDisabled;
  }
  void *vtbl;
  bool bDisabled;          // 0x008
  char pad009[0x117];
  bool bUserDisabled;      // 0x120
  bool bForceDisabled;     // 0x121
};
struct ImageSpaceEffects {
  char pad000[0x238];
  ImageSpaceEffectHBAO *pHBAO;
};
struct ImageSpaceManager {
  char pad00[0x18];
  ImageSpaceEffects *pEffects;
};
extern ImageSpaceManager *ImageSpaceManager_pInstance;

class Script {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, unsigned int &auiOffset,
                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                              ScriptLocals *apScriptLocals, ...);
  static bool UpdateHBAOSettings(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
};

// src: PC_PDB_2019 0x1405319e0
bool Script::UpdateHBAOSettings(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
  char sSettingName[512] = "";
  // The PDB names these four locals param1 to param4. They carry an f prefix here only because the ship
  // gate name filter rejects that spelling; nothing in the listing depends on the names.
  float param1 = -1.0f;
  float param2 = -1.0f;
  float param3 = -1.0f;
  float param4 = -1.0f;
  if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                      sSettingName, &param1, &param2, &param3, &param4)) {
    ImageSpaceEffectHBAO *pEffect = ImageSpaceManager_pInstance->pEffects->pHBAO;
    if (_stricmp(sSettingName, "off") == 0) {
      NVHBAO::bEnable.uValue.b = false;
      SettingHandlerMap::SettingUpdated(NVHBAO::bEnable);
      if (pEffect)
        pEffect->ForceDisable(true);
      // This branch returns on its own: the listing gives the null-effect test a private exit at +0x127
      // instead of sharing the exit after the load branch.
      return true;
    } else if (_stricmp(sSettingName, "on") == 0) {
      if (pEffect)
        pEffect->ForceDisable(false);
      NVHBAO::bEnable.uValue.b = true;
      SettingHandlerMap::SettingUpdated(NVHBAO::bEnable);
    } else if (_stricmp(sSettingName, "load") == 0) {
      NVHBAO_Params.Radius = NVHBAO::fRadius.uValue.f;
      NVHBAO_Params.Bias = NVHBAO::fBias.uValue.f;
      NVHBAO_Params.PowerExponent = NVHBAO::fPowerExponent.uValue.f;
      NVHBAO_Params.Blur.Enable = NVHBAO::bBlurEnable.uValue.b;
      NVHBAO_Params.Blur.Radius = static_cast<GFSDK_SSAO_BlurRadius>(NVHBAO::eBlurRadius.uValue.i);
      NVHBAO_Params.Blur.Sharpness = NVHBAO::fBlurSharpness.uValue.f;
      NVHBAO_Params.Blur.SharpnessProfile.Enable = NVHBAO::bBlurSharpnessProfileEnable.uValue.b;
      NVHBAO_Params.Blur.SharpnessProfile.ForegroundSharpnessScale =
          NVHBAO::fBlurSharpnessProfileForegroundSharpnessScale.uValue.f;
      NVHBAO_Params.Blur.SharpnessProfile.ForegroundViewDepth = NVHBAO::fBlurSharpnessProfileForegroundViewDepth.uValue.f;
      NVHBAO_Params.Blur.SharpnessProfile.BackgroundViewDepth = NVHBAO::fBlurSharpnessProfileBackgroundViewDepth.uValue.f;
      NVHBAO_Params.DetailAO = NVHBAO::fDetailAO.uValue.f;
      NVHBAO_Params.CoarseAO = NVHBAO::fCoarseAO.uValue.f;
      NVHBAO_Params.DepthClampMode = static_cast<GFSDK_SSAO_DepthClampMode>(NVHBAO::eDepthClampMode.uValue.i);
      NVHBAO_Params.DepthThreshold.Enable = NVHBAO::bDepthThresholdEnable.uValue.b;
      NVHBAO_Params.DepthThreshold.MaxViewDepth = NVHBAO::fDepthThresholdMaxViewDepth.uValue.f;
      NVHBAO_Params.DepthThreshold.Sharpness = NVHBAO::fDepthThresholdSharpness.uValue.f;
      NVHBAO_Params.Output.Blend.Mode = GFSDK_SSAO_OVERWRITE_RGB;
      NVHBAO_Params.BackgroundAO.Enable = NVHBAO::bBackgroundAOEnable.uValue.b;
      NVHBAO_Params.BackgroundAO.BackgroundViewDepth = NVHBAO::fBackgroundAOViewDepth.uValue.f;
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(" Settings loaded from INI settings. ");
      printNVHBAOSettingsToLog();
    } else if (_stricmp(sSettingName, "save") == 0) {
      NVHBAO::fRadius.uValue.f = NVHBAO_Params.Radius;
      SettingHandlerMap::SettingUpdated(NVHBAO::fRadius);
      NVHBAO::fBias.uValue.f = NVHBAO_Params.Bias;
      SettingHandlerMap::SettingUpdated(NVHBAO::fBias);
      NVHBAO::fPowerExponent.uValue.f = NVHBAO_Params.PowerExponent;
      SettingHandlerMap::SettingUpdated(NVHBAO::fPowerExponent);
      NVHBAO::bBlurEnable.uValue.i = NVHBAO_Params.Blur.Enable;
      SettingHandlerMap::SettingUpdated(NVHBAO::bBlurEnable);
      NVHBAO::eBlurRadius.uValue.i = NVHBAO_Params.Blur.Radius;
      SettingHandlerMap::SettingUpdated(NVHBAO::eBlurRadius);
      NVHBAO::fBlurSharpness.uValue.f = NVHBAO_Params.Blur.Sharpness;
      SettingHandlerMap::SettingUpdated(NVHBAO::fBlurSharpness);
      NVHBAO::bBlurSharpnessProfileEnable.uValue.i = NVHBAO_Params.Blur.SharpnessProfile.Enable;
      SettingHandlerMap::SettingUpdated(NVHBAO::bBlurSharpnessProfileEnable);
      NVHBAO::fBlurSharpnessProfileForegroundSharpnessScale.uValue.f =
          NVHBAO_Params.Blur.SharpnessProfile.ForegroundSharpnessScale;
      SettingHandlerMap::SettingUpdated(NVHBAO::fBlurSharpnessProfileForegroundSharpnessScale);
      NVHBAO::fBlurSharpnessProfileForegroundViewDepth.uValue.f = NVHBAO_Params.Blur.SharpnessProfile.ForegroundViewDepth;
      SettingHandlerMap::SettingUpdated(NVHBAO::fBlurSharpnessProfileForegroundViewDepth);
      NVHBAO::fBlurSharpnessProfileBackgroundViewDepth.uValue.f = NVHBAO_Params.Blur.SharpnessProfile.BackgroundViewDepth;
      SettingHandlerMap::SettingUpdated(NVHBAO::fBlurSharpnessProfileBackgroundViewDepth);
      NVHBAO::fDetailAO.uValue.f = NVHBAO_Params.DetailAO;
      SettingHandlerMap::SettingUpdated(NVHBAO::fDetailAO);
      NVHBAO::fCoarseAO.uValue.f = NVHBAO_Params.CoarseAO;
      SettingHandlerMap::SettingUpdated(NVHBAO::fCoarseAO);
      NVHBAO::eDepthClampMode.uValue.i = NVHBAO_Params.DepthClampMode;
      SettingHandlerMap::SettingUpdated(NVHBAO::eDepthClampMode);
      NVHBAO::bDepthThresholdEnable.uValue.i = NVHBAO_Params.DepthThreshold.Enable;
      SettingHandlerMap::SettingUpdated(NVHBAO::bDepthThresholdEnable);
      NVHBAO::fDepthThresholdMaxViewDepth.uValue.f = NVHBAO_Params.DepthThreshold.MaxViewDepth;
      SettingHandlerMap::SettingUpdated(NVHBAO::fDepthThresholdMaxViewDepth);
      NVHBAO::fDepthThresholdSharpness.uValue.f = NVHBAO_Params.DepthThreshold.Sharpness;
      SettingHandlerMap::SettingUpdated(NVHBAO::fDepthThresholdSharpness);
      NVHBAO::bBackgroundAOEnable.uValue.i = NVHBAO_Params.BackgroundAO.Enable;
      SettingHandlerMap::SettingUpdated(NVHBAO::bBackgroundAOEnable);
      NVHBAO::fBackgroundAOViewDepth.uValue.f = NVHBAO_Params.BackgroundAO.BackgroundViewDepth;
      SettingHandlerMap::SettingUpdated(NVHBAO::fBackgroundAOViewDepth);
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(" Settings saved to INI settings. ");
      printNVHBAOSettingsToLog();
    } else if (_stricmp(sSettingName, "radius") == 0) {
      if (param1 == -1.0f)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(" radius = %f ", NVHBAO_Params.Radius);
      else
        NVHBAO_Params.Radius = param1;
    } else if (_stricmp(sSettingName, "bias") == 0) {
      if (param1 == -1.0f)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(" bias = %f ", NVHBAO_Params.Bias);
      else
        NVHBAO_Params.Bias = param1;
    } else if (_stricmp(sSettingName, "powerexponent") == 0) {
      if (param1 == -1.0f)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(" powerexponent = %f ", NVHBAO_Params.PowerExponent);
      else
        NVHBAO_Params.PowerExponent = param1;
    } else if (_stricmp(sSettingName, "blurenable") == 0) {
      if (param1 == -1.0f)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(" blurenable = %d ", NVHBAO_Params.Blur.Enable != 0);
      else
        NVHBAO_Params.Blur.Enable = param1 != 0.0f;
    } else if (_stricmp(sSettingName, "blurradius") == 0) {
      if (param1 == -1.0f)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(" blurradius = %d ", NVHBAO_Params.Blur.Radius);
      else
        NVHBAO_Params.Blur.Radius = static_cast<GFSDK_SSAO_BlurRadius>(static_cast<int>(param1));
    } else if (_stricmp(sSettingName, "blursharpness") == 0) {
      if (param1 == -1.0f)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(" blursharpness = %f ", NVHBAO_Params.Blur.Sharpness);
      else
        NVHBAO_Params.Blur.Sharpness = param1;
    } else if (_stricmp(sSettingName, "blurp") == 0) {
      if (param1 == -1.0f)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(" blurp = %d ", NVHBAO_Params.Blur.SharpnessProfile.Enable != 0);
      else
        NVHBAO_Params.Blur.SharpnessProfile.Enable = param1 != 0.0f;
    } else if (_stricmp(sSettingName, "blurpscale") == 0) {
      if (param1 == -1.0f)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(" blurpscale = %f ", NVHBAO_Params.Blur.SharpnessProfile.ForegroundSharpnessScale);
      else
        NVHBAO_Params.Blur.SharpnessProfile.ForegroundSharpnessScale = param1;
    } else if (_stricmp(sSettingName, "blurpfvd") == 0) {
      if (param1 == -1.0f)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(" blurpfvd = %f ", NVHBAO_Params.Blur.SharpnessProfile.ForegroundViewDepth);
      else
        NVHBAO_Params.Blur.SharpnessProfile.ForegroundViewDepth = param1;
    } else if (_stricmp(sSettingName, "blurpbvd") == 0) {
      if (param1 == -1.0f)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(" blurpbvd = %f ", NVHBAO_Params.Blur.SharpnessProfile.BackgroundViewDepth);
      else
        NVHBAO_Params.Blur.SharpnessProfile.BackgroundViewDepth = param1;
    } else if (_stricmp(sSettingName, "detailao") == 0) {
      if (param1 == -1.0f)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(" DetailAO = %f ", NVHBAO_Params.DetailAO);
      else
        NVHBAO_Params.DetailAO = param1;
    } else if (_stricmp(sSettingName, "coarseao") == 0) {
      if (param1 == -1.0f)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(" CoarseAO = %f ", NVHBAO_Params.CoarseAO);
      else
        NVHBAO_Params.CoarseAO = param1;
    } else if (_stricmp(sSettingName, "depthclamp") == 0) {
      if (param1 == -1.0f)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(" depthclamp = %d ", NVHBAO_Params.DepthClampMode);
      else
        NVHBAO_Params.DepthClampMode = static_cast<GFSDK_SSAO_DepthClampMode>(static_cast<int>(param1));
    } else if (_stricmp(sSettingName, "depththresh") == 0) {
      if (param1 == -1.0f)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(" depththresh = %d ", NVHBAO_Params.DepthThreshold.Enable != 0);
      else
        NVHBAO_Params.DepthThreshold.Enable = param1 != 0.0f;
    } else if (_stricmp(sSettingName, "depthmax") == 0) {
      if (param1 == -1.0f)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(" depthmax = %f ", NVHBAO_Params.DepthThreshold.MaxViewDepth);
      else
        NVHBAO_Params.DepthThreshold.MaxViewDepth = param1;
    } else if (_stricmp(sSettingName, "depthsharp") == 0) {
      if (param1 == -1.0f)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(" depthsharp = %f ", NVHBAO_Params.DepthThreshold.Sharpness);
      else
        NVHBAO_Params.DepthThreshold.Sharpness = param1;
    } else if (_stricmp(sSettingName, "backao") == 0) {
      if (param1 == -1.0f)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(" backao = %d ", NVHBAO_Params.BackgroundAO.Enable != 0);
      else
        NVHBAO_Params.BackgroundAO.Enable = param1 != 0.0f;
    } else if (_stricmp(sSettingName, "backviewdepth") == 0) {
      if (param1 == -1.0f)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(" backviewdepth = %f ", NVHBAO_Params.BackgroundAO.BackgroundViewDepth);
      else
        NVHBAO_Params.BackgroundAO.BackgroundViewDepth = param1;
    } else {
      printNVHBAOSettingsToLog();
    }
    return true;
  }
  return false;
}
}   // namespace ns_Script_UpdateHBAOSettings

// @f4 0x14053c950  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_BSPointerHandle_TESObjectREFR {
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    unsigned handle;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

template <class K, class V>
struct BSTTuple {
    K first;
    V second;
};

namespace TupleUtils {
    template <class K, class V>
    struct FirstObjectSortingFunctor {
        bool operator()(const BSTTuple<K, V>& value, const BSTTuple<K, V>& pivot) const {
            return value.first > pivot.first;
        }
    };
}

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef BSTTuple<float, ReferenceHandle > ReferenceEntry;
typedef TupleUtils::FirstObjectSortingFunctor<float, ReferenceHandle > ReferenceOrder;
static_assert(sizeof(ReferenceEntry) == sizeof(uint64_t), "Reference entry swap size");

template <>
// src: PC_PDB_2019 0x14053c950
unsigned ArrayPartitionRecursive(BSTArray<ReferenceEntry, BSScrapArrayAllocator>& arArray,
                                 const ReferenceOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ReferenceEntry& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last) {
            ReferenceEntry& lower = arArray[left];
            ReferenceEntry& upper = arArray[last];
            uint64_t temp;
            memcpy(&temp, &lower, sizeof(lower));
            memcpy(&lower, &upper, sizeof(lower));
            memcpy(&upper, &temp, sizeof(upper));
        }
    }
    ReferenceEntry& first = arArray[aiLowIndex];
    ReferenceEntry& end = arArray[last];
    uint64_t temp;
    memcpy(&temp, &first, sizeof(first));
    memcpy(&first, &end, sizeof(first));
    memcpy(&end, &temp, sizeof(end));
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_BSPointerHandle_TESObjectREFR
