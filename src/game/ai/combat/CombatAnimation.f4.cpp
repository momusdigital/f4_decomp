// Functions of game/ai/combat/CombatAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSTSingletonImplicit.h"
#include "NiPointer.h"
#include "types/BGSAction.h"

// @f4 0x140ff9600  game/ai/combat/CombatAnimation.cpp:80
namespace ns_CombatAnimation_ctor_ANIM {
class BGSAction:public TESForm {};class TESIdleForm;
class BSFixedString {public:const char* pString;BSFixedString();~BSFixedString();};
class ActionInput {
public:
    enum ACTIONPRIORITY {CombatPriority=2};
    struct Data {union {float fData;int iData;unsigned int uiData;};};
    virtual ~ActionInput();
    TESObjectREFR* spRef;TESObjectREFR* spTargetRef;BGSAction* pAction;ACTIONPRIORITY ePriority;Data ActionData;
protected:ActionInput(ACTIONPRIORITY,TESObjectREFR*,BGSAction*,TESObjectREFR*,Data);
};
class ActionOutput {
public:BSFixedString AnimEvent,TargetAnimEvent;int iResult;TESIdleForm* pSequence;const TESIdleForm* pAnimObjIdle;unsigned int uiSequenceIndex;
    ActionOutput():iResult(0),pSequence(0),pAnimObjIdle(0),uiSequenceIndex(0){}
};
class BGSActionData:public ActionInput,public ActionOutput {
public:unsigned int uiFlags;
    BGSActionData(ACTIONPRIORITY priority,TESObjectREFR* actor,BGSAction* action,TESObjectREFR* target,Data data):ActionInput(priority,actor,action,target,data),uiFlags(0){}
};
class TESActionData:public BGSActionData {
public:
    virtual ~TESActionData();
    TESActionData(ACTIONPRIORITY priority,TESObjectREFR* actor,BGSAction* action,TESObjectREFR* target,Data data):BGSActionData(priority,actor,action,target,data){}
};
class ScrapHeap;
class BSScrapArrayAllocator {
public:ScrapHeap* pScrapHeap;void* pBuffer;unsigned int uiAllocSize;
    BSScrapArrayAllocator():pScrapHeap(0),pBuffer(0),uiAllocSize(0){}
};
void BSTArrayBase_ctor(BSTArrayBase*);
template<class T>class BSScrapArray:public BSScrapArrayAllocator,public BSTArrayBase {
public:BSScrapArray(){BSTArrayBase_ctor(this);}
};
namespace AnimationSystemUtils {class UtilsClipData;}
class BGSDefaultObjectManager {public:unsigned char formState[32];TESForm* pObjectArray[394];};
extern int pCombatAnimationActionArray[];
class CombatAnimation {
public:
    enum ANIM {UnknownAnimation=0};enum STATE {InitialState=0};
    TESActionData ActionData;BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;STATE eState;
    CombatAnimation(Actor* apActor,ANIM aeAnim,ActionInput::Data aActionData);
};
// src: PC_PDB_2019 0x140ff9600
CombatAnimation::CombatAnimation(Actor* apActor,ANIM aeAnim,ActionInput::Data aActionData):ActionData(ActionInput::CombatPriority,apActor,0,0,aActionData),eState(InitialState) {
    int index=pCombatAnimationActionArray[aeAnim];
    ActionData.pAction=static_cast<BGSAction*>(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pObjectArray[index]);
}
}   // namespace ns_CombatAnimation_ctor_ANIM

// @f4 0x140ff96c0  game/ai/combat/CombatAnimation.cpp:91
namespace ns_CombatAnimation_ctor_BGSAction {
void BSTArrayBase_ctor(BSTArrayBase* base);

class BGSAction;
class TESIdleForm;

class BSFixedString
{
public:
    BSFixedString();

    void* pData;
};

class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_DEFAULT
    };

    struct Data
    {
        unsigned int uiData;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aActionData);

public:
    char inputState[0x20];
};

class ActionOutput
{
public:
    ActionOutput() : eResult(0), pSequence(0), pIdleForm(0), uiSequenceIndex(0) {}

    BSFixedString AnimationEvent;
    BSFixedString TargetAnimationEvent;
    int eResult;
    TESIdleForm* pSequence;
    TESIdleForm* pIdleForm;
    unsigned int uiSequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aActionData)
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aActionData), uiFlags(0)
    {
    }
    virtual ~BGSActionData();

    unsigned int uiFlags;
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aActionData)
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aActionData)
    {
    }
    virtual ~TESActionData();
};

class ScrapHeap;

class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pAllocator(0), data(0), capacity(0) {}

    ScrapHeap* pAllocator;
    void* data;
    unsigned int capacity;
};

template <class T>
class BSScrapArray
{
public:
    BSScrapArray() { BSTArrayBase_ctor(&base); }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

namespace AnimationSystemUtils {
struct UtilsClipData;
}


class CombatAnimation
{
public:
    enum STATE
    {
        STATE_NONE
    };

    CombatAnimation(Actor* apActor, BGSAction* apAction, ActionInput::Data aActionData);

    TESActionData ActionData;
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    STATE eState;
};

// src: PC_PDB_2019 0x140ff96c0
CombatAnimation::CombatAnimation(Actor* apActor, BGSAction* apAction, ActionInput::Data aActionData)
    : ActionData(static_cast<ActionInput::ACTIONPRIORITY>(2), apActor, apAction, 0, aActionData),
      eState(STATE_NONE)
{
}
}   // namespace ns_CombatAnimation_ctor_BGSAction

// @f4 0x140ff9750  game/ai/combat/CombatAnimation.cpp:100
namespace ns_CombatAnimation_ctor_TESObjectREFR_ANIM {
class ActionInput {
public:
    struct Data {union {float fData;int iData;unsigned int uiData;};Data():fData(0) {}};
    enum ACTIONPRIORITY {};
    virtual ~ActionInput();
    NiPointer<TESObjectREFR> spRef,spTargetRef;
    BGSAction* pAction;
    ACTIONPRIORITY ePriority;
    Data ActionData;
protected:ActionInput(ACTIONPRIORITY,TESObjectREFR*,BGSAction*,TESObjectREFR*,Data);
};
class BSFixedString {const char* data;public:BSFixedString();};
class TESIdleForm;
class ActionOutput {
public:
    BSFixedString AnimEvent,TargetAnimEvent;
    int iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned int uiSequenceIndex;
    ActionOutput():iResult(0),pSequence(0),pAnimObjIdle(0),uiSequenceIndex(0) {}
};
class BGSActionData:public ActionInput,public ActionOutput {
public:
    unsigned int uiFlags;
    BGSActionData(ACTIONPRIORITY priority,TESObjectREFR* actor,BGSAction* action,TESObjectREFR* target,Data data)
        :ActionInput(priority,actor,action,target,data),uiFlags(0) {}
};
class TESActionData:public BGSActionData {
public:
    TESActionData(ACTIONPRIORITY priority,TESObjectREFR* actor,BGSAction* action,TESObjectREFR* target,Data data)
        :BGSActionData(priority,actor,action,target,data) {}
    virtual ~TESActionData();
};
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
    BSScrapArrayAllocator():pScrapHeap(0),pBuffer(0),uiAllocSize(0) {}
};
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
class ArrayBaseConstructor:public BSTArrayBase {public:ArrayBaseConstructor(){BSTArrayBase_ctor(this);}};
template<class T> class BSScrapArray:public BSScrapArrayAllocator,public ArrayBaseConstructor {};
namespace AnimationSystemUtils {class UtilsClipData;}
class BGSDefaultObjectManager:public TESForm {public:TESForm* pObjectArray[394];bool pObjectInitArray[394];};
extern int pCombatAnimationActionArray[];
class CombatAnimation {
public:
    enum ANIM {};
    enum STATE {};
    TESActionData ActionData;
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    STATE eState;
    CombatAnimation(Actor*,TESObjectREFR*,ANIM,ActionInput::Data);
};
// src: PC_PDB_2019 0x140ff9750
CombatAnimation::CombatAnimation(Actor* apActor,TESObjectREFR* apTarget,ANIM aeAnim,ActionInput::Data aActionData)
    :ActionData(static_cast<ActionInput::ACTIONPRIORITY>(2),apActor,0,apTarget,aActionData),eState(static_cast<STATE>(0)) {
    int index=pCombatAnimationActionArray[aeAnim];
    BGSDefaultObjectManager& manager=BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
    ActionData.pAction=static_cast<BGSAction*>(manager.pObjectArray[index]);
}
}   // namespace ns_CombatAnimation_ctor_TESObjectREFR_ANIM

// @f4 0x140ff9810  game/ai/combat/CombatAnimation.cpp:112
namespace ns_CombatAnimation_ctor_TESObjectREFR_BGSAction {
// src: PC_PDB_2019 0x140ff9810
// CombatAnimation::CombatAnimation: the combat AI's animation request, an action (priority 2) by the actor on the
// target, plus an empty scrap array for the clips it selects.

class ScrapHeap;

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;    // 00
};

void BSTArrayBase_ctor(BSTArrayBase* apArray);  // BSTArrayBase::BSTArrayBase

// src: PC_PDB_2019 (ActionInput)
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
    };

    // src: PC_PDB_2019 (ActionInput::Data)
    struct Data
    {
        union
        {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData);

    TESObjectREFR* pSource;         // 08
    TESObjectREFR* pTarget;         // 10
    BGSAction* pAction;             // 18
    ACTIONPRIORITY ePriority;       // 20
    Data kData;                     // 24
};

// Reasoned: the animation events and sequence an action resolved to, as a second base without a vtable (the
// constructor builds these before TESActionData's vtable store); field names describe their roles.
class TESIdleForm;
class ActionOutput
{
public:
    ActionOutput() : uiResult(0), pSequence(0), pAnimData(0), uiSequenceIndex(0) {}

    BSFixedString strAnimEvent;         // 00
    BSFixedString strTargetAnimEvent;   // 08
    unsigned int uiResult;              // 10
    TESIdleForm* pSequence;                    // 18
    TESIdleForm* pAnimData;                    // 20
    unsigned int uiSequenceIndex;       // 28
};

// src: PC_PDB_2019 (TESActionData)
class TESActionData : public ActionInput, public ActionOutput
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData) :
        ActionInput(aePriority, apSource, apAction, apTarget, aData),
        uiFlags(0)
    {
    }
    virtual ~TESActionData();

    unsigned int uiFlags;   // 58
};

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}

    ScrapHeap* pScrapHeap;      // 00
    void* pData;                // 08
    unsigned int uiCapacity;    // 10
};

// src: PC_PDB_2019 (BSScrapArray<T>: allocator then the element count)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }
};

namespace AnimationSystemUtils {
    struct UtilsClipData;
}

class CombatAnimation
{
public:
    enum STATE
    {
    };

    CombatAnimation(Actor* apActor, TESObjectREFR* apTarget, BGSAction* apAction, ActionInput::Data aActionData);

    TESActionData ActionData;                                       // 00
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;     // 60
    STATE eState;                                                   // 80
};

CombatAnimation::CombatAnimation(Actor* apActor, TESObjectREFR* apTarget, BGSAction* apAction, ActionInput::Data aActionData) :
    ActionData(ActionInput::ACTIONPRIORITY(2), apActor, apAction, apTarget, aActionData),
    eState(STATE(0))
{
}
}   // namespace ns_CombatAnimation_ctor_TESObjectREFR_BGSAction
