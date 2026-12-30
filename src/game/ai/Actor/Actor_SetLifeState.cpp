#include "f4_common.h"
#include "AIProcess.h"
#include "ActorState.h"
#include "BSPointerHandle.h"
#include "MagicTarget.h"
#include "Setting.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "BSTSingletonImplicit.h"
#include "types/ActorMover.h"

class BGSAction;
class ExtraDataList;
class TESClass;



template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

template <class T>
inline NiPointer<T> GetSmartPointerFromHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle) {
    NiPointer<T> sp;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, sp);
    return sp;
}
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

// src: PC_PDB_2019 (ActionInput)
class TESObjectREFR;
class ActionInput {
public:
    enum ACTIONPRIORITY {
        kPriority_Queued = 0,
        kPriority_Try = 1,
        kPriority_Force = 2
    };

    struct Data {
        Data(float afValue) { Data* ap[1] = { this }; ap[0]->fValue = afValue; }

        float fValue;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data akData);

public:
    TESObjectREFR* pSource;
    TESObjectREFR* pTarget;
    BGSAction* pAction;
    unsigned int uiPriority;
    float fValue;
};

// The animation request fields of an action.  src: PC_PDB_2019 (BGSActionData)
struct BGSActionDataFields {
    BGSActionDataFields() : uiAnimationFlags(0.0f), uiResult(0), uiFlags(0) {
        pProcess[0] = 0;
        pProcess[1] = 0;
    }

    BSFixedString strAnimEvent;
    BSFixedString strTargetAnimEvent;
    float uiAnimationFlags;
    void* pProcess[2];
    unsigned int uiResult;
    unsigned int uiPad54;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (BGSActionData)
class BGSActionData : public ActionInput, public BGSActionDataFields {
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data akData = Data(0.0f))
        : ActionInput(aePriority, apSource, apAction, apTarget, akData) {}
    virtual ~BGSActionData() {}
};

// src: PC_PDB_2019 (TESActionData)
class TESActionData : public BGSActionData {
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* const& apAction, TESObjectREFR* apTarget)
        : BGSActionData(aePriority, apSource, apAction, apTarget) {}
    virtual ~TESActionData() {}
    virtual bool DoIt();
};

// src: PC_PDB_2019 BGSDefaultObjectManager
class BGSDefaultObjectManager : public TESForm {
public:
    TESForm* pObjectArray[394];
    bool pObjectInitArray[394];
};


// src: PC_PDB_2019 (TESActorBase)
class TESActorBase {
public:
    unsigned char pad000[0x240];
    TESClass* pClass;   // 0x240
};


namespace TESObjectACTIDefs {
// src: PC_PDB_2019 (TESObjectACTIDefs::RadioReceiverData)
struct RadioReceiverData {
    RadioReceiverData() : pStation(0), uiFrequency(0), fVolume(1.0f), bActive(true), bInRange(false) {}

    void* pStation;
    unsigned int uiFrequency;
    float fVolume;
    bool bActive;
    bool bInRange;
};
}

enum ACTOR_LIFE_STATE {
    ACTOR_LIFE_ALIVE = 0,
    ACTOR_LIFE_DYING = 1,
    ACTOR_LIFE_DEAD = 2,
    ACTOR_LIFE_UNCONSCIOUS = 3,
    ACTOR_LIFE_REANIMATE = 4,
    ACTOR_LIFE_RECYCLE = 5,
    ACTOR_LIFE_RESTRAINED = 6,
    ACTOR_LIFE_ESSENTIAL_DOWN = 7,
    ACTOR_LIFE_BLEEDOUT = 8
};

struct MemoryContextTracker {
    explicit MemoryContextTracker(uint32_t auiContext) : uiSavedContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextTracker() { etMemContextS = uiSavedContext; }

    uint32_t uiSavedContext;
};

extern bool bEssentialTakeNoDamage_uValue_str;
// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual void unresolved_vfunc_140();
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual void unresolved_vfunc_180();
    virtual void unresolved_vfunc_181();
    virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183();
    virtual void unresolved_vfunc_184();
    virtual void unresolved_vfunc_185();
    virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187();
    virtual void unresolved_vfunc_188();
    virtual void unresolved_vfunc_189();
    virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual void unresolved_vfunc_192();
    virtual void unresolved_vfunc_193();
    virtual void unresolved_vfunc_194();
    virtual void unresolved_vfunc_195();
    virtual void unresolved_vfunc_196();
    virtual void unresolved_vfunc_197();
    virtual void unresolved_vfunc_198();
    virtual void unresolved_vfunc_199();
    virtual void unresolved_vfunc_200();
    virtual void unresolved_vfunc_201();
    virtual void unresolved_vfunc_202();
    virtual void unresolved_vfunc_203();
    virtual void unresolved_vfunc_204();
    virtual void unresolved_vfunc_205();
    virtual void unresolved_vfunc_206();
    virtual void unresolved_vfunc_207();
    virtual void unresolved_vfunc_208();
    virtual void unresolved_vfunc_209();
    virtual void unresolved_vfunc_210();
    virtual void unresolved_vfunc_211();
    virtual void unresolved_vfunc_212();
    virtual void unresolved_vfunc_213();
    virtual void unresolved_vfunc_214();
    virtual void unresolved_vfunc_215();
    virtual void unresolved_vfunc_216();
    virtual void unresolved_vfunc_217();
    virtual void unresolved_vfunc_218();
    virtual void unresolved_vfunc_219();
    virtual void unresolved_vfunc_220();
    virtual void unresolved_vfunc_221();
    virtual void unresolved_vfunc_222();
    virtual void unresolved_vfunc_223();
    virtual void unresolved_vfunc_224();
    virtual void unresolved_vfunc_225();
    virtual void unresolved_vfunc_226();
    virtual void unresolved_vfunc_227();
    virtual void unresolved_vfunc_228();
    virtual void unresolved_vfunc_229();
    virtual void unresolved_vfunc_230();
    virtual void unresolved_vfunc_231();
    virtual void unresolved_vfunc_232();
    virtual void unresolved_vfunc_233();
    virtual void unresolved_vfunc_234();
    virtual void unresolved_vfunc_235();
    virtual void unresolved_vfunc_236();
    virtual void unresolved_vfunc_237();
    virtual void unresolved_vfunc_238();
    virtual void unresolved_vfunc_239();
    virtual void unresolved_vfunc_240();
    virtual void unresolved_vfunc_241();
    virtual void unresolved_vfunc_242();
    virtual void unresolved_vfunc_243();
    virtual void unresolved_vfunc_244();
    virtual void unresolved_vfunc_245();
    virtual void unresolved_vfunc_246();
    virtual void unresolved_vfunc_247();
    virtual void unresolved_vfunc_248();
    virtual void unresolved_vfunc_249();
    virtual void unresolved_vfunc_250();
    virtual void unresolved_vfunc_251();
    virtual void unresolved_vfunc_252();
    virtual void unresolved_vfunc_253();
    virtual bool unresolved_vfunc_254();

    ActorMover* GetCurrentActorMover() const;
    bool IsInCombatWithActor(Actor* apTarget) const;
    bool GetShouldAttackActor(Actor* apTarget, char acOverride);
    void SetLifeState(ACTOR_LIFE_STATE aeLifeState);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESObjectREFR_GetHandle();
    bool IsEssential() const { return (uiFlags >> 18) & 1; }
    bool CanGoDown() const { return bEssentialTakeNoDamage_uValue_str ? IsEssential() : false; }

    unsigned char pad138[0x300 - 0x138];
    AIProcess* pCurrentProcess;   // 0x300
    unsigned char pad308[0x43c - 0x308];
    unsigned int uiFlags;   // 0x43c
};

class SubtitleManager {
public:
    void HideSubtitle(TESObjectREFR* apRef);
};

class PlayerCamera {
public:
    void StartBleedoutMode();
    void StopBleedoutMode(bool abInstant);
};

namespace RadioManager {
void UnregisterRadioReceiver(TESObjectREFR& arRef);
}
namespace SendHUDMessage {
void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}
namespace TESObjectREFR_Events {
void SendEnterBleedout(const NiPointer<TESObjectREFR>& arRef);
}
class AiFormulas {
public:
    static float CalcBleedoutHealth(ActorValueOwner* apOwner, TESActorBase* apBase, TESClass* apClass);
};

extern bool bEssentialTakeNoDamage_uValue_str;
extern float fBleedoutRate_uValue_str;
extern float fEssentialDeathTime_uValue_str;
extern float fEssentialCompanionDeathTime_uValue_str;
extern const char* sBleedingOutMessage_uValue_str;
extern SubtitleManager* BSTSingletonSDMBase_pinstanceS_SubtitleManager;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern Actor* TESObjectREFR_pPlayerRefr;
extern Actor* pPlayer_2;

void AIProcess_CloseEyesInstantly(AIProcess* apProcess, Actor& arActor);
void ExtraDataList_EndCreatureAwakeSound(ExtraDataList* apList);
bool TESObjectREFR_GetCurrentReceiverData(const TESObjectREFR* apRef, TESObjectACTIDefs::RadioReceiverData& arData);
int AIProcess_GetFadeState(const AIProcess* apProcess);
void AIProcess_FadeIn(AIProcess* apProcess, Actor* apActor, bool abInstant);
void AIProcess_SetDyingFromBleedout(AIProcess* apProcess, bool abDying);
void AIProcess_SetEssentialDownTimer(AIProcess* apProcess, float afTime);
void ActorMover_ClearPath(ActorMover* apMover);
void Actor_SetBleedoutRate(Actor* apActor, float afHealth);
void TESObjectREFR_DisableInputForPlayer(TESObjectREFR* apRef, const char* apReason, unsigned int auiFlags);
void TESObjectREFR_ReenableInputForPlayer(TESObjectREFR* apRef);

// src: PC_PDB_2019 0x140d98580
void Actor::SetLifeState(ACTOR_LIFE_STATE aeLifeState) {
    if (CanGoDown()) {
        if (aeLifeState == ACTOR_LIFE_DYING || aeLifeState == ACTOR_LIFE_DEAD)
            aeLifeState = ACTOR_LIFE_ESSENTIAL_DOWN;
    }
    if (nLifeState == ACTOR_LIFE_ALIVE && (aeLifeState == ACTOR_LIFE_DYING || aeLifeState == ACTOR_LIFE_DEAD || aeLifeState == ACTOR_LIFE_ESSENTIAL_DOWN)) {
        MemoryContextTracker kTracker(0x4a);
        ActorMover_ClearPath(GetCurrentActorMover());
    }
    if (aeLifeState == ACTOR_LIFE_DEAD) {
        if (pCurrentProcess)
            AIProcess_CloseEyesInstantly(pCurrentProcess, *this);
        ExtraDataList_EndCreatureAwakeSound(spExtraList.pPtr);
        TESObjectACTIDefs::RadioReceiverData kData;
        if (TESObjectREFR_GetCurrentReceiverData(this, kData))
            RadioManager::UnregisterRadioReceiver(*this);
        BSTSingletonSDMBase_pinstanceS_SubtitleManager->HideSubtitle(this);
    }
    if (aeLifeState != ACTOR_LIFE_ALIVE && pCurrentProcess && pCurrentProcess->ucProcessLevel == 0) {
        int iFade = AIProcess_GetFadeState(pCurrentProcess);
        if (iFade == 3 || iFade == 4)
            AIProcess_FadeIn(pCurrentProcess, this, false);
    }
    if (nLifeState != aeLifeState)
        AddChange(0x400);
    ACTOR_LIFE_STATE eOldState = static_cast<ACTOR_LIFE_STATE>(nLifeState);
    static_cast<ActorState*>(this)->nLifeState = aeLifeState;
    ACTOR_LIFE_STATE eNewState = static_cast<ACTOR_LIFE_STATE>(this->nLifeState);
    if (eOldState != eNewState && (eOldState != ACTOR_LIFE_DEAD || eNewState == ACTOR_LIFE_DYING) && eNewState != ACTOR_LIFE_DEAD) {
        bool bWasBleedout = eOldState == ACTOR_LIFE_ESSENTIAL_DOWN || eOldState == ACTOR_LIFE_BLEEDOUT;
        bool bBleedout = eNewState == ACTOR_LIFE_ESSENTIAL_DOWN || eNewState == ACTOR_LIFE_BLEEDOUT;
        if (eNewState == ACTOR_LIFE_DYING && bWasBleedout && pCurrentProcess)
            AIProcess_SetDyingFromBleedout(pCurrentProcess, true);
        if (bWasBleedout != bBleedout) {
            if (bWasBleedout && pCurrentProcess)
                AIProcess_SetEssentialDownTimer(pCurrentProcess, 2.0f);
            TESActionData actionData(ActionInput::kPriority_Queued, this, reinterpret_cast<BGSAction* const&>(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pObjectArray[bBleedout ? 68 : 69]), 0);
            if (!actionData.DoIt() && this != TESObjectREFR_pPlayerRefr) {
                if (pCurrentProcess)
                    AIProcess_SetDyingFromBleedout(pCurrentProcess, false);
            } else {
                if (bBleedout) {
                    NiPointer<TESObjectREFR> spthis = GetSmartPointerFromHandle(TESObjectREFR_GetHandle());
                    TESObjectREFR_Events::SendEnterBleedout(spthis);
                    if (eNewState == ACTOR_LIFE_ESSENTIAL_DOWN) {
                        TESActorBase* pBase = reinterpret_cast<TESActorBase*>(data.pObjectReference);
                        float fDivisor = fBleedoutRate_uValue_str;
                        Actor_SetBleedoutRate(this, AiFormulas::CalcBleedoutHealth(this, pBase, pBase->pClass) / fDivisor);
                    }
                    if (unresolved_vfunc_254() && (IsInCombatWithActor(pPlayer_2) || GetShouldAttackActor(pPlayer_2, -1)) && pCurrentProcess)
                        AIProcess_SetEssentialDownTimer(pCurrentProcess, fEssentialDeathTime_uValue_str);
                    else if (pCurrentProcess)
                        AIProcess_SetEssentialDownTimer(pCurrentProcess, fEssentialCompanionDeathTime_uValue_str);
                }
                if (this == TESObjectREFR_pPlayerRefr) {
                    if (bBleedout) {
                        BSTSingletonSDMBase_pinstanceS_PlayerCamera->StartBleedoutMode();
                        SendHUDMessage::ShowHUDMessage(sBleedingOutMessage_uValue_str, 0, true, true);
                        TESObjectREFR_DisableInputForPlayer(this, "Player bleedout", 0x424);
                    } else {
                        BSTSingletonSDMBase_pinstanceS_PlayerCamera->StopBleedoutMode(false);
                        TESObjectREFR_ReenableInputForPlayer(this);
                    }
                }
            }
        }
    }
}
