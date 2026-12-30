// Functions of shared/tesforms/objects/BGSTalkingActivator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "AIProcess.h"
#include "BSHandleRefObject.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSKeyword.h"
#include "types/BGSStoryTeller.h"
#include "types/MenuTopicManager.h"
#include "enums/DIALOGUE_SUBTYPE.h"
#include "enums/DIALOGUE_TYPE.h"

// @f4 0x1403060d0  shared/tesforms/objects/BGSTalkingActivator.cpp:156
namespace ns_BGSTalkingActivator_Activate {
class Actor;
class TESObjectREFR;
class TESBoundObject;
class BGSVoiceType;
struct TESQuest {
    char questData[0xf6];
    unsigned char priority;
};
class TESTopic {
public:
    char topicData[0x40];
    TESQuest* pOwnerQuest;
};
class TESTopicInfo {
public:
    char formData[0x20];
    TESTopic* pParentTopic;
};
struct RefHandle {
    unsigned handle;
    RefHandle() {}
    RefHandle(const RefHandle& other) : handle(other.handle) {}
};
struct ReferenceOps {
    void (*formOperations[0x52])();
    bool (*SetDialogueWithPlayer)(TESObjectREFR*, bool, bool, TESTopicInfo*);
    void (*dialogueOperations[14])();
    void (*StopCurrentDialogue)(TESObjectREFR*, bool);
};
class TESObjectREFR {
public:
    ReferenceOps* ops;
    char formData[0x18];
    BSHandleRefObject handleRef;
    RefHandle GetHandle();
};
class Actor : public TESObjectREFR {
public:
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }
    char actorData[0x2d0];
    AIProcess* pCurrentProcess;
    char combatData[0x74];
    RefHandle hDialogueItemTarget;
};
class PlayerCharacter : public Actor {
public:
    char playerData[0xa80];
    unsigned char dialogueFlags;
};
template<class T>
class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->handleRef.DecRefCount(); }
};

extern float AIProcess_GetGreetingTimer(AIProcess const *self);
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void * aHandle, void * spSmartPointerOut);
extern class TESTopicInfo * BGSStoryTeller_GetRunningQuestTopicInfo(BGSStoryTeller *self, int aeType, int aeSubtype, class TESObjectREFR * apActor, class TESObjectREFR * apTarget, class TESTopic * apPrevTopic, class BGSDialogueBranch * apBranch, class BGSKeyword * apKeyword);
extern void AIProcess_SetGreetingTimer(AIProcess* self, float greetingTimer);
extern bool AIProcess_ProcessGreet_DIALOGUE_TYPE(AIProcess *self, class Actor * apActor, int aeType, int aeSubtype, class TESObjectREFR * apTarget, class BGSDialogueBranch * apBranch, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);

extern void AIProcess_SetTarget(AIProcess* self, Actor* apActor, RefHandle ahRef);
extern PlayerCharacter* pPlayer_2;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern unsigned BSUntypedPointerHandle_21_5_hNull;

class BGSTalkingActivator {
public:
    virtual bool Activate(TESObjectREFR*, TESObjectREFR*, TESBoundObject*, int);
    char activatorData[0x140];
    TESObjectREFR* pTempRef;
    BGSVoiceType* pVoiceType;
};

// src: PC_PDB_2019 0x1403060d0
bool BGSTalkingActivator::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject*, int)
{
    bool activated = false;
    if (apItemActivated && !(AIProcess_GetGreetingTimer(pPlayer_2->GetCurrentProcess()) > 0.0f)) {
        apItemActivated->ops->StopCurrentDialogue(apItemActivated, false);
        unsigned handle = BSUntypedPointerHandle_21_5_hNull;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&handle, &spactor);
        int subtype = 0x58;
        TESTopicInfo* playerInfo = BGSStoryTeller_GetRunningQuestTopicInfo(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, DT_MISCELLANEOUS, DST_MISC_GREETING, pPlayer_2, apItemActivated, 0, 0, 0);
        if (playerInfo) {
            subtype = 0x76;
            TESTopicInfo* itemInfo = BGSStoryTeller_GetRunningQuestTopicInfo(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, DT_MISCELLANEOUS, DST_MISC_GREETING, apItemActivated, pPlayer_2, 0, 0, 0);
            if (itemInfo && itemInfo->pParentTopic->pOwnerQuest->priority > playerInfo->pParentTopic->pOwnerQuest->priority)
                subtype = 0x58;
        }
        AIProcess* process = pPlayer_2->GetCurrentProcess();
        PlayerCharacter* player = pPlayer_2;
        AIProcess_SetTarget(process, player, apItemActivated->GetHandle());
        AIProcess_SetGreetingTimer(pPlayer_2->GetCurrentProcess(), 2.0f);
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->b3rdPersonCameraReady = true;
        if (apActionRef && apActionRef == TESObjectREFR_pPlayerRefr && !AIProcess_ProcessGreet_DIALOGUE_TYPE(pPlayer_2->GetCurrentProcess(), pPlayer_2, 7, subtype, apItemActivated, 0, false, false, false, false)) {
            apItemActivated->ops->SetDialogueWithPlayer(apItemActivated, true, false, 0);
            activated = true;
        } else {
            PlayerCharacter* speaker = pPlayer_2;
            speaker->hDialogueItemTarget = apItemActivated->GetHandle();
            apItemActivated->ops->StopCurrentDialogue(apItemActivated, false);
            pPlayer_2->dialogueFlags |= 0x40;
        }
    }
    return activated;
}
}   // namespace ns_BGSTalkingActivator_Activate

// @f4 0x1403068c0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSTalkingActivator_28_33_0_ctor {
// The constructor of ConcreteObjectFormFactory<BGSTalkingActivator, 28, 33, 0>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 28 (0x1c); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSTalkingActivator;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSTalkingActivator, 28, 33, 0>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSTalkingActivator_28_33_0_ctor

// @f4 0x140306930
namespace ns_ConcreteObjectFormFactory_BGSTalkingActivator_28_33_0_dtor {
// The destructor of ConcreteFormFactory<BGSTalkingActivator, 28>: clears the factory slot of form type 28 (0x1c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSTalkingActivator;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSTalkingActivator_28_33_0_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSTalkingActivator_28_33_0_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSTalkingActivator, 28>::ConcreteObjectFormFactory_BGSTalkingActivator_28_33_0_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSTalkingActivator_28_33_0_dtor

// @f4 0x142b637d0
namespace ns_atexit_sTalkingActivatorFactory {
// Destroys the global ConcreteFormFactory<BGSTalkingActivator, 28>: clears the factory slot of form type 28 (0x1c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSTalkingActivator;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSTalkingActivator (form type 28).
extern ConcreteFormFactory<BGSTalkingActivator, 28> sTalkingActivatorFactory;

// Destroys the global factory at shutdown.
void atexit_sTalkingActivatorFactory()
{
    sTalkingActivatorFactory.ConcreteFormFactory<BGSTalkingActivator, 28>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sTalkingActivatorFactory
