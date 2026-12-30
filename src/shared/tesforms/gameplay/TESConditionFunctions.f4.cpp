// Functions of shared/tesforms/gameplay/TESConditionFunctions in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "NiBound.h"
#include "BSReadWriteLock.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "AIProcess.h"
#include "shared/BGSEquipIndex.h"
#include "shared/ConditionCheckParams.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/BGSKeyword.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "types/BGSLocation.h"
#include "types/TESObjectCELL.h"
#include "types/BGSEquipSlot.h"
#include "Actor.h"
#include "shared/BGSPackageDataList.h"
#include "types/BaseExtraList.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSStoryEvent.h"

// @f4 0x1404c94e0  shared/tesforms/gameplay/TESConditionFunctions.cpp:1831
namespace ns_Script_CurrentFurnitureHasKeywordConditionFunction {
class Actor;
class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: RTTI (IKeywordFormBase)
// src: modding-community layout (HasKeyword in virtual slot 1)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESBoundObject;
// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    IKeywordFormBase keywordFormBase;       // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 30-byte block: a 16-byte rotation, a 16-byte position
    // and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESBoundObject* pObjectReference;       // e0
    uint64_t unke8;                         // e8  the last 8 bytes of the block
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    LOADED_REF_DATA* pLoadedData;                      // f0
    BGSInventoryList* pInventoryList;                   // f8
    ExtraDataList* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};


// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t pPostUpdateDispelList;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    // src: modding-community layout (the two flag words of ActorState)
    uint32_t uiActorStateFlags08;           // 130
    uint32_t uiActorStateFlags0C;           // 134
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t pPendingUnregistersA_pBuffer;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t pSinksA_pBuffer;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t pPendingRegistersA_pBuffer;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    BGSLocation* pEditorLocation;                  // 2f8  BGSLocation*
    AIProcess* pCurrentProcess;             // 300
};

// src: PC_PDB_2019 (NiPointer<Actor>, NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    BSScopedHandleRef() {}
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 0x140e75370 (AIProcess::GetOccupiedFurniture)
unsigned int* AIProcess_GetCurrentFurnitureHandle(void* apProcess, unsigned int* apResult);

// src: PC_PDB_2019 0x140e753a0 (AIProcess::GetOccupiedFurniture)
unsigned int* AIProcess_GetOccupiedFurniture(void* apProcess, unsigned int* apResult);

// src: PC_PDB_2019 (ConsoleLog)
class ConsoleLog
{
public:
    // src: PC_PDB_2019 0x141262e90
    void PrintLine(const char* apFormat, ...);
};

// src: PC_PDB_2019 (ConsoleLog::pinstanceS)
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// src: reasoned name (the thread's switch for printing the results of condition functions to the console)
extern __declspec(thread) bool Script_m_bSystemOutput;

// src: PC_PDB_2019 (ConditionCheckParams; 0x68 bytes, only the first member is used here)
struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;  // 00
};

// src: PC_PDB_2019 (Script)
class Script
{
public:
    static bool CurrentFurnitureHasKeywordConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2,
        float& afReturnValue);
};

// Condition function: tells whether the furniture the subject actor occupies has the keyword given as parameter.
// src: PC_PDB_2019 0x1404c94e0
bool Script::CurrentFurnitureHasKeywordConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2,
    float& afReturnValue)
{
    afReturnValue = 0.0f;

    // The first parameter is the keyword to look for.
    // Q14: the parameter is used directly where a reader would copy it into a BGSKeyword* local; with that local the
    // stack slots of the locals are laid out differently and the code differs from the game's.
    // Q14: the subject is read from arData in the test and again in the body; read once into a local before the test,
    // its load is scheduled ahead of the store of the result and the code differs.
    if (arData.pActionRef && apParam1) {
        // Only an actor can occupy furniture.
        TESObjectREFR* pRef = arData.pActionRef;
        Actor* pActor = pRef->cFormType == 0x41 ? static_cast<Actor*>(pRef) : 0;
        if (pActor && pActor->pCurrentProcess) {
            // Ask the process for the handle of the furniture the actor occupies; which of its two getters answers
            // depends on the actor state flags at bits 18 and 19. Each getter fills a buffer of its own.
            // Q14: two buffers where one would do; with one shared buffer the stack slots differ from the game's.
            unsigned int uiOtherHandle;
            unsigned int uiHandle;
            unsigned int* puiHandle;
            if (!(pActor->uiActorStateFlags0C & 0xc0000))
                puiHandle = AIProcess_GetCurrentFurnitureHandle(pActor->pCurrentProcess, &uiHandle);
            else
                puiHandle = AIProcess_GetOccupiedFurniture(pActor->pCurrentProcess, &uiOtherHandle);
            // Q14: the lookup fills a plain pointer that a second holder takes over; one holder handed straight to the
            // lookup is read back from the stack after every call, and the code differs from the game's.
            BSScopedHandleRef<TESObjectREFR> spref(
                LookupRefByHandle(*reinterpret_cast<const BSPointerHandle<TESObjectREFR>*>(puiHandle)));
            if (spref) {
                // The result is 1 when the parameter is a keyword (form type 4) and the furniture has it.
                if (static_cast<TESForm*>(apParam1)->cFormType == 4
                    && spref->keywordFormBase.HasKeyword(static_cast<BGSKeyword*>(apParam1), 0))
                    afReturnValue = 1.0f;
            }
        }
    }
    // Print the result to the console when condition results are being shown on this thread.
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("CurrentFurnitureHasKeyword>> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_CurrentFurnitureHasKeywordConditionFunction

// @f4 0x1404cc190  shared/tesforms/gameplay/TESConditionFunctions.cpp:3801
namespace ns_Script_GetWeaponAnimTypeConditionFunction {

class TESFileArray;
class TESForm : public BaseFormComponent
{
private:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;

protected:
    uint8_t formType;
};

class Actor;
class TESObjectREFR : public TESForm
{
public:
    Actor* AsActor();
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* data);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRef() == 0)
            delete data;
    }

protected:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* object, TBO_InstanceData* data) : BGSObjectInstance(object, data) {}
    T* GetObject() const { return static_cast<T*>(object); }
};

class TESObjectWEAP : public TESForm
{
public:
    int GetWeaponType() const { return weaponType; }

private:
    char weaponData[0x2cf - 0x20];
    int8_t weaponType;
};


class Actor : public TESObjectREFR
{
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& weapon) const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex index) const;
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }

private:
    char actorData[0x300 - 0x20];
    AIProcess* pCurrentProcess;
};

inline Actor* TESObjectREFR::AsActor()
{
    enum { kActorFormType = 0x41 };
    return formType == kActorFormType ? static_cast<Actor*>(this) : nullptr;
}

class ConsoleLog
{
public:
    void PrintLine(const char* format, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
};

class Script
{
public:
    static bool GetWeaponAnimTypeConditionFunction(ConditionCheckParams& params, void*, void*, float& result);
};

// src: PC_PDB_2019 0x1404cc190
bool Script::GetWeaponAnimTypeConditionFunction(ConditionCheckParams& arData, void*, void*, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (arData.actionRef) {
        Actor* actor = arData.actionRef->AsActor();
        if (actor && actor->GetCurrentProcess()) {
            TESObjectWEAP* weapon =
                actor->GetCurrentWeapon(actor->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(nullptr, nullptr)))
                    .GetObject();
            if (weapon)
                afReturnValue = static_cast<float>(weapon->GetWeaponType());
            else
                afReturnValue = 0.0f;
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Get Weapon Anim >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetWeaponAnimTypeConditionFunction

// @f4 0x1404cddf0  shared/tesforms/gameplay/TESConditionFunctions.cpp:4895
namespace ns_Script_GetVATSTargetHeightConditionFunction {
class Actor;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();         // 00

    TESFileArray* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};


// src: RTTI (NiAVObject; only the world bound at b0 is used here)
// src: modding-community layout (the world bound at b0, after the local and world transforms)
class NiAVObject
{
public:
    virtual ~NiAVObject();

    uint64_t unk08;                         // 08
    uint64_t m_kName_pData;                         // 10
    uint64_t m_spControllers_m_pObject;                         // 18
    uint64_t pExtra;                         // 20
    uint64_t m_pkParent;                         // 28
    uint64_t unk30;                         // 30
    uint64_t unk38;                         // 38
    uint64_t unk40;                         // 40
    uint64_t unk48;                         // 48
    uint64_t unk50;                         // 50
    uint64_t unk58;                         // 58
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    NiBound kWorldBound;                    // b0
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (slots 01 to 112 of the primary virtual table other than Get3D are not used here;
// each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49(); virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c();
    virtual void Virtual4d(); virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50();
    virtual void Virtual51(); virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54();
    virtual void Virtual55(); virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58();
    virtual void Virtual59(); virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c();
    virtual void Virtual5d(); virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60();
    virtual void Virtual61(); virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64();
    virtual void Virtual65(); virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68();
    virtual void Virtual69(); virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c();
    virtual void Virtual6d(); virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70();
    virtual void Virtual71(); virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74();
    virtual void Virtual75(); virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78();
    virtual void Virtual79(); virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c();
    virtual void Virtual7d(); virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80();
    virtual void Virtual81(); virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84();
    virtual void Virtual85(); virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88();
    virtual void Virtual89(); virtual void Virtual8a(); virtual void Virtual8b();
    // src: PC_PDB_2019 0x140405e50 (slot 8c)
    virtual NiAVObject* Get3D() const;
    virtual void Virtual8d(); virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90();
    virtual void Virtual91(); virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94();
    virtual void Virtual95(); virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98();
    virtual void Virtual99(); virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c();
    virtual void Virtual9d(); virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0();
    virtual void Virtuala1(); virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4();
    virtual void Virtuala5(); virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8();
    virtual void Virtuala9(); virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac();
    virtual void Virtualad(); virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0();
    virtual void Virtualb1(); virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4();
    virtual void Virtualb5(); virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8();
    virtual void Virtualb9(); virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc();
    virtual void Virtualbd(); virtual void Virtualbe(); virtual void Virtualbf(); virtual void Virtualc0();
    virtual void Virtualc1(); virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4();
    virtual void Virtualc5(); virtual void Virtualc6(); virtual void Virtualc7(); virtual void Virtualc8();
    virtual void Virtualc9(); virtual void Virtualca(); virtual void Virtualcb(); virtual void Virtualcc();
    virtual void Virtualcd(); virtual void Virtualce(); virtual void Virtualcf(); virtual void Virtuald0();
    virtual void Virtuald1(); virtual void Virtuald2(); virtual void Virtuald3(); virtual void Virtuald4();
    virtual void Virtuald5(); virtual void Virtuald6(); virtual void Virtuald7(); virtual void Virtuald8();
    virtual void Virtuald9(); virtual void Virtualda(); virtual void Virtualdb(); virtual void Virtualdc();
    virtual void Virtualdd(); virtual void Virtualde(); virtual void Virtualdf(); virtual void Virtuale0();
    virtual void Virtuale1(); virtual void Virtuale2(); virtual void Virtuale3(); virtual void Virtuale4();
    virtual void Virtuale5(); virtual void Virtuale6(); virtual void Virtuale7(); virtual void Virtuale8();
    virtual void Virtuale9(); virtual void Virtualea(); virtual void Virtualeb(); virtual void Virtualec();
    virtual void Virtualed(); virtual void Virtualee(); virtual void Virtualef(); virtual void Virtualf0();
    virtual void Virtualf1(); virtual void Virtualf2(); virtual void Virtualf3(); virtual void Virtualf4();
    virtual void Virtualf5(); virtual void Virtualf6(); virtual void Virtualf7(); virtual void Virtualf8();
    virtual void Virtualf9(); virtual void Virtualfa(); virtual void Virtualfb(); virtual void Virtualfc();
    virtual void Virtualfd(); virtual void Virtualfe(); virtual void Virtualff(); virtual void Virtual100();
    virtual void Virtual101(); virtual void Virtual102(); virtual void Virtual103(); virtual void Virtual104();
    virtual void Virtual105(); virtual void Virtual106(); virtual void Virtual107(); virtual void Virtual108();
    virtual void Virtual109(); virtual void Virtual10a(); virtual void Virtual10b(); virtual void Virtual10c();
    virtual void Virtual10d(); virtual void Virtual10e(); virtual void Virtual10f(); virtual void Virtual110();
    virtual void Virtual111(); virtual void Virtual112();

    // src: reasoned name (the reference as an actor, or null when it is no actor)
    Actor* AsActor();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
};

// src: PC_PDB_2019 (ACTOR_LOS_LOCATION)
enum ACTOR_LOS_LOCATION
{
};

// src: PC_PDB_2019 (DETECTION_PRIORITY)
enum DETECTION_PRIORITY
{
    // src: reasoned name (the priority a condition check asks with)
    DETECTION_PRIORITY_3 = 3
};

// src: PC_PDB_2019 (Actor, a TESObjectREFR; form type 41)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dab330 (slot 113)
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation) const;

    // src: PC_PDB_2019 0x140daa520
    ACTOR_LOS_LOCATION RequestLOSLocation(Actor* apTarget, DETECTION_PRIORITY aePriority);
};

inline Actor* TESObjectREFR::AsActor()
{
    return formType == 0x41 ? static_cast<Actor*>(this) : 0;
}

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    BSScopedHandleRef() {}
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BGSBodyPartDefs::LIMB_ENUM)
namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        // src: reasoned name (no limb)
        LIMB_NONE = -1
    };
}

// src: PC_PDB_2019 (VATSCommand: the handle of the targeted reference at 08, the targeted limb at 0c)
class VATSCommand
{
public:
    uint32_t uiRefCount;                      // 00  BSIntrusiveRefCounted
    uint32_t eAction;                         // 04  ActionPoints::Action
    BSPointerHandle<TESObjectREFR> hTarget;   // 08
    BGSBodyPartDefs::LIMB_ENUM eLimb;         // 0c
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<VATSCommand>)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    // src: PC_PDB_2019 0x1402bfcd0
    static void Release(T* apPtr);
};

// src: PC_PDB_2019 (BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>: the pointer at 00)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* pPtr;   // 00

private:
    BSTSmartPointer(const BSTSmartPointer&);
    BSTSmartPointer& operator=(const BSTSmartPointer&);
};

// src: PC_PDB_2019 (VATS)
class VATS
{
public:
    // src: PC_PDB_2019 0x140fe2340
    bool GetConditionFunctionAction(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& arspCommand);
};

// src: PC_PDB_2019 (VATS::pinstanceS)
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;

// src: PC_PDB_2019 (PlayerCharacter::pinstanceS, an Actor)
extern Actor* pPlayer_2;

// src: PC_PDB_2019 (ConsoleLog)
class ConsoleLog
{
public:
    // src: PC_PDB_2019 0x141262e90
    void PrintLine(const char* apFormat, ...);
};

// src: PC_PDB_2019 (ConsoleLog::pinstanceS)
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// src: reasoned name (the thread's switch for printing the results of condition functions to the console)
extern __declspec(thread) bool Script_m_bSystemOutput;


// src: PC_PDB_2019 (Script)
class Script
{
public:
    static bool GetVATSTargetHeightConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2,
        float& afReturnValue);
};

// Condition function: the height of the reference the current VATS action targets, relative to the player.
// src: PC_PDB_2019 0x1404cddf0
bool Script::GetVATSTargetHeightConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2,
    float& afReturnValue)
{
    afReturnValue = 0.0f;

    // Only while VATS has a command for condition functions.
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spcommand;
    if (BSTSingletonSDMBase_pinstanceS_VATS->GetConditionFunctionAction(spcommand)) {
        // Look the targeted reference up by its handle.
        // Q14: the looked-up pointer is held in a plain NiPointer and taken over by the owning holder only after the
        // limb is read; with the owning holder built straight from the lookup the pointer is loaded before the
        // command, and the code differs from the game's.
        NiPointer<TESObjectREFR> spref(LookupRefByHandle(spcommand.pPtr->hTarget));
        BGSBodyPartDefs::LIMB_ENUM eLimb = spcommand.pPtr->eLimb;
        BSScopedHandleRef<TESObjectREFR> sptarget(spref);
        if (sptarget) {
            // The height is measured against the player's position.
            NiAVObject* p3D = sptarget->Get3D();
            float fHeight;
            // The line-of-sight point is used only for an actor with a targeted limb.
            Actor* pActor = 0;
            if (eLimb != BGSBodyPartDefs::LIMB_NONE && sptarget->AsActor())
                pActor = sptarget->AsActor();
            if (pActor) {
                // A limb is targeted: take the height of the line-of-sight point the player has on the actor.
                ACTOR_LOS_LOCATION eLocation = pPlayer_2->RequestLOSLocation(pActor, DETECTION_PRIORITY_3);
                fHeight = pActor->CalculateLOSLocation(eLocation).z;
            } else if (p3D) {
                // Otherwise the centre of the bound of its 3D, or its position when it has no 3D.
                fHeight = p3D->kWorldBound.m_kCenter.z;
            } else {
                fHeight = sptarget->location.z;
            }
            afReturnValue = fHeight - pPlayer_2->location.z;
        }
    }
    // Print the result to the console when condition results are being shown on this thread.
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("VATS Target Height >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetVATSTargetHeightConditionFunction

// @f4 0x1404d17e0  shared/tesforms/gameplay/TESConditionFunctions.cpp:7277
namespace ns_Script_WornCoversBipedSlotConditionFunction {

struct BSAutoReadLock
{
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

class Actor;

class TESObjectREFR
{
public:
    Actor* AsActor() { return cFormType == 0x41 ? (Actor*)this : 0; }
    char pad00[0x1a];
    unsigned char cFormType;
};

class BGSInventoryList
{
public:
    char pad00[0x58];
    char kItems[0x20];
    BSReadWriteLock kLock;
};

class Actor : public TESObjectREFR
{
public:
    char pad1b[0xf8 - 0x1b];
    BGSInventoryList* pInventoryList;
};

struct ConditionCheckParams
{
    TESObjectREFR* pTargetRef;
};

// the item visitor: tests each worn item's biped slots against the slot
struct CoversSlotFunctor
{
    uint32_t* puiSlot;
    float* pfResult;
};

struct CoversSlotVisitor
{
    CoversSlotFunctor* pFunctor;
};

void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6a1dcb5(void* apItems, CoversSlotVisitor& arVisitor);

namespace Script
{
    bool WornCoversBipedSlotConditionFunction(ConditionCheckParams& arParams, void* apParam1, void* apParam2, float& afResult);
}

// src: PC_PDB_2019 0x1404d17e0
bool Script::WornCoversBipedSlotConditionFunction(ConditionCheckParams& arParams, void* apParam1, void* apParam2, float& afReturnValue)
{
    uint32_t uiSlot = (uint32_t)(uintptr_t)apParam1;
    // the result is cleared as a 32-bit integer zero: a float store lets the compiler hoist the read of the params above it
    *(uint32_t*)&afReturnValue = 0;
    TESObjectREFR* pRef = arParams.pTargetRef;
    Actor* pActor = pRef ? pRef->AsActor() : 0;
    if (pActor)
    {
        if (uiSlot >= 30)
            uiSlot -= 30;
        BGSInventoryList* pList = pActor->pInventoryList;
        CoversSlotFunctor kFunctor = { &uiSlot, &afReturnValue };
        if (pList)
        {
            CoversSlotVisitor kVisitor = { &kFunctor };
            BSAutoReadLock kLock(&pList->kLock);
            BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6a1dcb5(pList->kItems, kVisitor);
        }
    }
    return true;
}
}   // namespace ns_Script_WornCoversBipedSlotConditionFunction

// @f4 0x1404d2a30  shared/tesforms/gameplay/TESConditionFunctions.cpp:8185
namespace ns_Script_IsFurnitureEntryTypeConditionFunction {
// the per-thread switch that echoes condition results to the console
extern __declspec(thread) bool Script_m_bSystemOutput;

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;



class TESFurniture;
class Actor;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool IsFurniture() const;
    Actor* AsActor() { return cFormType == 0x41 ? (Actor*)this : 0; }

    char pad30[0xe0 - 0x30];
    TESFurniture* pBaseObject;

    TESFurniture* GetFurniture() const { return pBaseObject; }
};

// NiPointer<TESObjectREFR> as the shared symbol map names it
struct SmartPtr
{
    SmartPtr() : pObject(0) {}
    SmartPtr(SmartPtr&& rhs) : pObject(rhs.pObject) { rhs.pObject = 0; }
    ~SmartPtr()
    {
        if (pObject)
            pObject->DecRefCount();
    }

    TESObjectREFR* pObject;
};

// BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer
bool ResolveHandle(const unsigned int* phandle, SmartPtr& rptr);

// the invalid handle value
extern unsigned int BSUntypedPointerHandle_21_5_hNull;

struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
    ObjectRefHandle(unsigned int auiHandle) : uiHandle(auiHandle) {}
    ObjectRefHandle(const ObjectRefHandle& rhs) : uiHandle(rhs.uiHandle) {}

    SmartPtr get() const
    {
        SmartPtr spResult;
        ResolveHandle(&uiHandle, spResult);
        return spResult;
    }

    unsigned int uiHandle;
};

unsigned int* AIProcess_GetCurrentFurnitureHandle(void* pProcess, unsigned int* pOut);

class AIProcess
{
public:
    ObjectRefHandle GetCurrentFurniture() { unsigned int uiHandle; return ObjectRefHandle(*AIProcess_GetCurrentFurnitureHandle(this, &uiHandle)); }
};
unsigned int AIProcess_GetFurnitureMarkerID(AIProcess* pProcess);

class Actor : public TESObjectREFR
{
public:
    char pade8[0x300 - 0xe8];
    AIProcess* pCurrentProcess;

    AIProcess* GetProcess() const { return pCurrentProcess; }
};

class BSFurnitureMarker
{
public:
    char pad00[0x1c];
    unsigned int uiEntryTypes;
};

class TESFurniture
{
public:
    const BSFurnitureMarker* GetMarker(unsigned int auiIndex);
};

struct ConditionCheckParams
{
    TESObjectREFR* pSubject;
};

// the furniture reference, held while its marker is read
struct FurnitureRef
{
    FurnitureRef(SmartPtr&& arspRef) : spRef(static_cast<SmartPtr&&>(arspRef)) {}

    SmartPtr spRef;
};

namespace Script
{
    bool IsFurnitureEntryTypeConditionFunction(ConditionCheckParams& arParams, void* apParam1, void* apParam2, float& afResult);
}

// src: PC_PDB_2019 0x1404d2a30
bool Script::IsFurnitureEntryTypeConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    // the result is cleared as a 32-bit integer zero (as in the game's other condition functions)
    *(uint32_t*)&afReturnValue = 0;
    TESObjectREFR* pRef = arData.pSubject;
    Actor* pActor = pRef ? pRef->AsActor() : 0;
    AIProcess* pProcess = pActor ? pActor->GetProcess() : 0;
    const unsigned int uiMarker = pProcess ? AIProcess_GetFurnitureMarkerID(pProcess) : (unsigned int)-1;
    ObjectRefHandle hFurniture = pProcess ? pProcess->GetCurrentFurniture() : ObjectRefHandle();
    FurnitureRef kFurniture(hFurniture.get());
    TESObjectREFR* pFurnitureRef = kFurniture.spRef.pObject;
    TESFurniture* pFurniture = (pFurnitureRef && pFurnitureRef->IsFurniture()) ? pFurnitureRef->GetFurniture() : 0;
    if (pFurniture)
    {
        const BSFurnitureMarker* pMarker = pFurniture->GetMarker(uiMarker);
        if (pMarker)
        {
            afReturnValue = (pMarker->uiEntryTypes & (unsigned int)(uintptr_t)apParam1) > 0 ? 1.0f : 0.0f;
            if (Script_m_bSystemOutput)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("IsFurnitureEntryType >> %0.2f", afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_IsFurnitureEntryTypeConditionFunction

// @f4 0x1404d2ba0  shared/tesforms/gameplay/TESConditionFunctions.cpp:8221
namespace ns_Script_IsFurnitureExitTypeConditionFunction {
// the per-thread switch that echoes condition results to the console
extern __declspec(thread) bool Script_m_bSystemOutput;

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;



class TESFurniture;
class Actor;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool IsFurniture() const;
    Actor* AsActor() { return cFormType == 0x41 ? (Actor*)this : 0; }

    char pad30[0xe0 - 0x30];
    TESFurniture* pBaseObject;

    TESFurniture* GetFurniture() const { return pBaseObject; }
};

// NiPointer<TESObjectREFR> as the shared symbol map names it
struct SmartPtr
{
    SmartPtr() : pObject(0) {}
    SmartPtr(SmartPtr&& rhs) : pObject(rhs.pObject) { rhs.pObject = 0; }
    ~SmartPtr()
    {
        if (pObject)
            pObject->DecRefCount();
    }

    TESObjectREFR* pObject;
};

// BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer
bool ResolveHandle(const unsigned int* phandle, SmartPtr& rptr);

// the invalid handle value
extern unsigned int BSUntypedPointerHandle_21_5_hNull;

struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
    ObjectRefHandle(unsigned int auiHandle) : uiHandle(auiHandle) {}
    ObjectRefHandle(const ObjectRefHandle& rhs) : uiHandle(rhs.uiHandle) {}

    SmartPtr get() const
    {
        SmartPtr spResult;
        ResolveHandle(&uiHandle, spResult);
        return spResult;
    }

    unsigned int uiHandle;
};

unsigned int* AIProcess_GetOccupiedFurniture(void* pProcess, unsigned int* pOut);

class AIProcess
{
public:
    ObjectRefHandle GetCurrentFurniture() { unsigned int uiHandle; return ObjectRefHandle(*AIProcess_GetOccupiedFurniture(this, &uiHandle)); }
};
unsigned int AIProcess_GetOccupiedFurnitureMarkerID(AIProcess* pProcess);

class Actor : public TESObjectREFR
{
public:
    char pade8[0x300 - 0xe8];
    AIProcess* pCurrentProcess;

    AIProcess* GetProcess() const { return pCurrentProcess; }
};

class BSFurnitureMarker
{
public:
    char pad00[0x1c];
    unsigned int uiEntryTypes;
};

class TESFurniture
{
public:
    const BSFurnitureMarker* GetMarker(unsigned int auiIndex);
};

struct ConditionCheckParams
{
    TESObjectREFR* pSubject;
};

// the furniture reference, held while its marker is read
struct FurnitureRef
{
    FurnitureRef(SmartPtr&& arspRef) : spRef(static_cast<SmartPtr&&>(arspRef)) {}

    SmartPtr spRef;
};

namespace Script
{
    bool IsFurnitureExitTypeConditionFunction(ConditionCheckParams& arParams, void* apParam1, void* apParam2, float& afResult);
}

// src: PC_PDB_2019 0x1404d2ba0 (the game prints the entry-type label here too)
bool Script::IsFurnitureExitTypeConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    // the result is cleared as a 32-bit integer zero (as in the game's other condition functions)
    *(uint32_t*)&afReturnValue = 0;
    TESObjectREFR* pRef = arData.pSubject;
    Actor* pActor = pRef ? pRef->AsActor() : 0;
    AIProcess* pProcess = pActor ? pActor->GetProcess() : 0;
    const unsigned int uiMarker = pProcess ? AIProcess_GetOccupiedFurnitureMarkerID(pProcess) : (unsigned int)-1;
    ObjectRefHandle hFurniture = pProcess ? pProcess->GetCurrentFurniture() : ObjectRefHandle();
    FurnitureRef kFurniture(hFurniture.get());
    TESObjectREFR* pFurnitureRef = kFurniture.spRef.pObject;
    TESFurniture* pFurniture = (pFurnitureRef && pFurnitureRef->IsFurniture()) ? pFurnitureRef->GetFurniture() : 0;
    if (pFurniture)
    {
        const BSFurnitureMarker* pMarker = pFurniture->GetMarker(uiMarker);
        if (pMarker)
        {
            afReturnValue = (pMarker->uiEntryTypes & (unsigned int)(uintptr_t)apParam1) > 0 ? 1.0f : 0.0f;
            if (Script_m_bSystemOutput)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("IsFurnitureEntryType >> %0.2f", afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_IsFurnitureExitTypeConditionFunction

// @f4 0x1404d6eb0  shared/tesforms/gameplay/TESConditionFunctions.cpp:11600
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Script_GetIsWeaponOutConditionFunction {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// Reference-counted instance data of a form object.  src: PC_PDB_2019
struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

// src: PC_PDB_2019
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    T* pPtr;
};

// src: PC_PDB_2019
class EquippedItemData : public NiRefObject
{
};


// One entry of an actor's equipped-item array.  src: PC_PDB_2019
class TESForm;
struct EquippedItem
{
    TESForm* pObject;                                       // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;    // 0x08
    BGSEquipSlot* pEquipSlot;                                    // 0x10
    unsigned int uiEquipIndex;                           // 0x18
    NiPointer<EquippedItemData> spData;                   // 0x20
};

// BSTArray<T, Allocator>: the allocator block, then the element count.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear()
    {
        if (this->data)
        {
            T* pItem = static_cast<T*>(this->data);
            if (size != 0)
            {
                uint64_t count = size;
                do
                {
                    pItem->~T();
                    ++pItem;
                } while (--count);
            }
            this->Deallocate();
            size = 0;
        }
    }

    ~BSTArray()
    {
        Clear();
    }
};

// The condition data the function reads.  src: PC_PDB_2019
class TESObjectREFR;
class TESQuest;
struct ConditionCheckParams
{
    void* pActionRef;         // 0x00
    TESObjectREFR* pTargetRef;         // 0x08
    const TESQuest* pScopeQuest;  // 0x10
    const BGSStoryEvent* pScopeEvent;  // 0x18
    Actor* pScopeActor;        // 0x20
    const BGSPackageDataList* pRunningPackageData;  // 0x28
    void* pObjectTemplateItem;        // 0x30
    const void* pExtraForms[5];       // 0x38
    unsigned int uiExtraFormCount;    // 0x60
    bool bOutDispFailure;             // 0x64
};


// The functor AIProcess::ForEachEquippedItem calls for every equipped item.
// src: reasoned (the closure holds the array the items are collected into)
struct EquippedItemVisitor
{
    BSTArray<EquippedItem, BSScrapArrayAllocator>* apItems;
};

// AIProcess::ForEachEquippedItem<...>: visits every equipped item of the process.  src: PC_PDB_2019
extern void AIProcess_ForEachEquippedItem_lambda_82386431(AIProcess* apProcess, unsigned char aeFormType, EquippedItemVisitor* apVisitor);

// ConsoleLog::PrintLine.  src: PC_PDB_2019
extern void ConsoleLog_PrintLine(void* apLog, const char* apFormat, ...);

extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;         // ConsoleLog singleton  // src: PC_PDB_2019
extern const char str_Is_Weapon_Out_0_2f[];  // "Is Weapon Out >> %0.2f"  // src: STRING "Is Weapon Out >> %0.2f"
extern __declspec(thread) char Script_m_bSystemOutput;  // console output switch  // src: reasoned

// The reference the function checks, with the fields it reads.
// Offsets from the shared headers: TESObjectREFR 0x110, Actor 0x490.  src: PC_PDB_2019
struct ActorFields
{
    char pad00[0x1a];
    unsigned char cFormType;     // 0x1a
    char pad1b[0x134 - 0x1b];
    unsigned int uiStateFlags;   // 0x134 (ActorState's flags dword)
    char pad138[0x300 - 0x138];
    AIProcess* pCurrentProcess;  // 0x300
    char pad308[0x3e8 - 0x308];
    void* pSelectedSpell0;       // 0x3e8
    void* pSelectedSpell1;       // 0x3f0
};

// src: PC_PDB_2019
class Script
{
public:
    static bool GetIsWeaponOutConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// Script::GetIsWeaponOutConditionFunction  // src: PC_PDB_2019 0x1404d6eb0
bool Script::GetIsWeaponOutConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (arData.pActionRef == nullptr)
        goto LABEL_25;

    {
        ActorFields* pRef = static_cast<ActorFields*>(arData.pActionRef);
        ActorFields* pActor = pRef->cFormType == 0x41 ? pRef : nullptr;
        if (pActor == nullptr || pActor->pCurrentProcess == nullptr || (((int)(pActor->uiStateFlags >> 1)) & 7) < 3)
        {
        LABEL_25:
            afReturnValue = 0.0f;
        }
        else
        {
            BSTArray<EquippedItem, BSScrapArrayAllocator> weaponArray;
            EquippedItemVisitor visitor = { &weaponArray };
            AIProcess_ForEachEquippedItem_lambda_82386431(pActor->pCurrentProcess, 0x2B, &visitor);
            if (weaponArray.size != 0)
                afReturnValue = 2.0f;
            else if (pActor->pSelectedSpell1 != nullptr || pActor->pSelectedSpell0 != nullptr)
                afReturnValue = 0.0f;
            else
                afReturnValue = 1.0f;
        }
    }

    if (Script_m_bSystemOutput != 0)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Is_Weapon_Out_0_2f, (double)afReturnValue);

    return true;
}
}   // namespace ns_Script_GetIsWeaponOutConditionFunction
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1404d7850  shared/tesforms/gameplay/TESConditionFunctions.cpp:12027
namespace ns_Script_GetCombatTargetHasKeywordConditionFunction {
class TBO_InstanceData;
class CombatGroup;
class ConsoleLog;
class TESObjectREFR;
class Actor;

struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  virtual void F00_0();  virtual void F00_1();  virtual void F00_2();  virtual void F00_3();
  virtual void F01_0();  virtual void F01_1();  virtual void F01_2();  virtual void F01_3();
  virtual void F02_0();  virtual void F02_1();  virtual void F02_2();  virtual void F02_3();
  virtual void F03_0();  virtual void F03_1();  virtual void F03_2();  virtual void F03_3();
  virtual void F10_0();  virtual void F10_1();  virtual void F10_2();  virtual void F10_3();
  virtual void F11_0();  virtual void F11_1();  virtual void F11_2();  virtual void F11_3();
  virtual void F12_0();  virtual void F12_1();  virtual void F12_2();  virtual void F12_3();
  virtual void F13_0();  virtual void F13_1();  virtual void F13_2();  virtual void F13_3();
  virtual void F20_0();  virtual void F20_1();  virtual void F20_2();  virtual void F20_3();
  virtual void F21_0();  virtual void F21_1();  virtual void F21_2();  virtual void F21_3();
  virtual void F22_0();  virtual void F22_1();  virtual void F22_2();  virtual void F22_3();
  virtual void F23_0();  virtual void F23_1();  virtual void F23_2();  virtual void F23_3();
  virtual void F30_0();  virtual void F30_1();  virtual void F30_2();  virtual void F30_3();
  virtual void F31_0();  virtual void F31_1();  virtual void F31_2();  virtual void F31_3();
  virtual void F32_0();  virtual void F32_1();  virtual void F32_2();  virtual void F32_3();
  virtual void F33_0();  virtual void F33_1();  virtual void F33_2();  virtual void F33_3();
  virtual void F40_0();  virtual void F40_1();  virtual void F40_2();  virtual void F40_3();
  virtual void F41_0();  virtual void F41_1();  virtual void F41_2();  virtual void F41_3();
  virtual void F42_0();  virtual void F42_1();  virtual void F42_2();  virtual void F42_3();
  virtual void F43_0();  virtual void F43_1();  virtual void F43_2();  virtual void F43_3();
  virtual void F50_0();  virtual void F50_1();  virtual void F50_2();  virtual void F50_3();
  virtual void F51_0();  virtual void F51_1();  virtual void F51_2();  virtual void F51_3();
  virtual void F52_0();  virtual void F52_1();  virtual void F52_2();  virtual void F52_3();
  virtual void F53_0();  virtual void F53_1();  virtual void F53_2();  virtual void F53_3();
  virtual void F60_0();  virtual void F60_1();  virtual void F60_2();  virtual void F60_3();
  virtual void F61_0();  virtual void F61_1();  virtual void F61_2();  virtual void F61_3();
  virtual void F62_0();  virtual void F62_1();  virtual void F62_2();  virtual void F62_3();
  virtual void F63_0();  virtual void F63_1();  virtual void F63_2();  virtual void F63_3();
  virtual void F70_0();  virtual void F70_1();  virtual void F70_2();  virtual void F70_3();
  virtual void F71_0();  virtual void F71_1();  virtual void F71_2();  virtual void F71_3();
  virtual void F72_0();  virtual void F72_1();  virtual void F72_2();  virtual void F72_3();
  virtual void F73_0();  virtual void F73_1();  virtual void F73_2();  virtual void F73_3();
  virtual void F80_0();  virtual void F80_1();  virtual void F80_2();  virtual void F80_3();
  virtual void F81_0();  virtual void F81_1();  virtual void F81_2();  virtual void F81_3();
  virtual void F82_0();  virtual void F82_1();  virtual void F82_2();  virtual void F82_3();
  virtual void F83_0();  virtual void F83_1();  virtual void F83_2();  virtual void F83_3();
  virtual void F90_0();  virtual void F90_1();  virtual void F90_2();  virtual void F90_3();
  virtual void F91_0();  virtual void F91_1();  virtual void F91_2();  virtual void F91_3();
  virtual void F92_0();  virtual void F92_1();  virtual void F92_2();  virtual void F92_3();
  virtual void F93_0();  virtual void F93_1();  virtual void F93_2();  virtual void F93_3();
  virtual void F100_0();  virtual void F100_1();  virtual void F100_2();  virtual void F100_3();
  virtual void F101_0();  virtual void F101_1();  virtual void F101_2();  virtual void F101_3();
  virtual void F102_0();  virtual void F102_1();  virtual void F102_2();  virtual void F102_3();
  virtual void F103_0();  virtual void F103_1();  virtual void F103_2();  virtual void F103_3();
  virtual void F110_0();  virtual void F110_1();  virtual void F110_2();  virtual void F110_3();
  virtual void F111_0();  virtual void F111_1();  virtual void F111_2();  virtual void F111_3();
  virtual void F112_0();  virtual void F112_1();  virtual void F112_2();  virtual void F112_3();
  virtual void F113_0();  virtual void F113_1();  virtual void F113_2();  virtual void F113_3();
  virtual void F120_0();  virtual void F120_1();  virtual void F120_2();  virtual void F120_3();
  virtual void F121_0();  virtual void F121_1();  virtual void F121_2();  virtual void F121_3();
  virtual void F122_0();  virtual void F122_1();  virtual void F122_2();  virtual void F122_3();
  virtual void F123_0();  virtual void F123_1();  virtual void F123_2();  virtual void F123_3();
  virtual void F130_0();  virtual void F130_1();  virtual void F130_2();  virtual void F130_3();
  virtual void F131_0();  virtual void F131_1();  virtual void F131_2();  virtual void F131_3();
  virtual void F132_0();  virtual void F132_1();  virtual void F132_2();  virtual void F132_3();
  virtual void F133_0();  virtual void F133_1();  virtual void F133_2();  virtual void F133_3();
  virtual void F140_0();  virtual void F140_1();  virtual void F140_2();  virtual void F140_3();
  virtual void F141_0();  virtual void F141_1();  virtual void F141_2();  virtual void F141_3();
  virtual void F142_0();  virtual void F142_1();  virtual void F142_2();  virtual void F142_3();
  virtual void F143_0();  virtual void F143_1();  virtual void F143_2();  virtual void F143_3();
  virtual void F150_0();
  TESFileArray* sourceFiles;
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};

class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(const BGSKeyword *apKeyword, const TBO_InstanceData *apData) const throw();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<int>,
                      public BSTEventSink<char>, public BSTEventSink<short>, public IAnimationGraphManagerHolder,
                      public IKeywordFormBase {
public:
  Actor *AsActor() { return formType == 0x41 ? reinterpret_cast<Actor *>(this) : 0; }
};

class Actor : public TESObjectREFR {
public:
  virtual CombatGroup *GetCombatGroup() const;
};

struct CombatTarget {
  ActorHandle hActor;
  char targetData[0xcc];
};

struct CombatTargetArray {
  CombatTarget *data;
  unsigned capacity;
  unsigned pad;
  unsigned size;
};

class CombatGroup {
public:
  unsigned int uiGroupID;
  unsigned int uiGroupNum;
  CombatTargetArray TargetArray;
};

struct ConditionCheckParams {
  TESObjectREFR *pActionRef;
};

class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...) throw();
};
extern ConsoleLog *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

class Script {
public:
  static bool GetCombatTargetHasKeywordConditionFunction(ConditionCheckParams &arData, void *apParam1,
                                                         void *apParam2, float &afReturnValue);
};

// src: PC_PDB_2019 0x1404d7850
bool Script::GetCombatTargetHasKeywordConditionFunction(ConditionCheckParams &arData, void *apParam1,
                                                        void *apParam2, float &afReturnValue) {
  afReturnValue = 0.0f;
  if (arData.pActionRef) {
    Actor *pActor = arData.pActionRef->AsActor();
    if (pActor && apParam1) {
      CombatGroup *pGroup = pActor->GetCombatGroup();
      if (pGroup) {
        for (unsigned int i = 0; i < pGroup->TargetArray.size; ++i) {
          ActorHandle hTarget = pGroup->TargetArray.data[i].hActor;
          NiPointer<Actor> sptarget;
          ActorManager::GetSmartPointer(hTarget, sptarget);
          if (sptarget && sptarget->HasKeyword(static_cast<const BGSKeyword *>(apParam1), 0)) {
            afReturnValue = 1.0f;
            break;
          }
        }
      }
    }
  }
  if (Script_m_bSystemOutput)
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("GetCombatTargetHasKeyword >> %0.2f", afReturnValue);
  return true;
}
}   // namespace ns_Script_GetCombatTargetHasKeywordConditionFunction

// @f4 0x1404d8890  shared/tesforms/gameplay/TESConditionFunctions.cpp:12815
namespace ns_Script_GetCommandLocationDistanceConditionFunction {
// the per-thread switch that echoes condition results to the console
extern __declspec(thread) bool Script_m_bSystemOutput;

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;



class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    float GetDistanceFromReference(const TESObjectREFR* apRef, bool abIgnoreZ, bool abIgnoreRadius) const;
};

class Actor : public TESObjectREFR
{
};

// NiPointer<TESObjectREFR> as the shared symbol map names it
struct SmartPtr
{
    SmartPtr() : pObject(0) {}
    // the move constructor (VC11 rvalue references)
    ~SmartPtr()
    {
        if (pObject)
            pObject->DecRefCount();
    }

    SmartPtr(SmartPtr&& rhs) : pObject(rhs.pObject) { rhs.pObject = 0; }

    TESObjectREFR* pObject;
};

// BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer
bool ResolveHandle(const unsigned int* phandle, SmartPtr& rptr);

struct ObjectRefHandle
{
    SmartPtr get() const
    {
        SmartPtr ptr;
        ResolveHandle(&uiHandle, ptr);
        return ptr;
    }

    unsigned int uiHandle;
};

// the command location resolved to a reference together with the actor doing the command: the game resolves the handle,
// then asks for the actor, then moves the resolved pointer into place (arguments are evaluated right to left)
struct DistanceQuery
{
    DistanceQuery(Actor* apActor, SmartPtr&& arspTarget) : spTarget(static_cast<SmartPtr&&>(arspTarget)), pActor(apActor) {}

    SmartPtr spTarget;
    Actor* pActor;
};

class PlayerCharacter : public Actor
{
public:
    Actor* GetActorDoingPlayerCommand();

    char pad30[0x6c4 - 0x30];
    ObjectRefHandle hCommandLocation;
};

extern PlayerCharacter* pPlayer_2;


namespace Script
{
    bool GetCommandLocationDistanceConditionFunction(ConditionCheckParams& arParams, void* apParam1, void* apParam2, float& afResult);
}

// src: PC_PDB_2019 0x1404d8890
bool Script::GetCommandLocationDistanceConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afResult)
{
    // the result is cleared as a 32-bit integer zero (as in the game's other condition functions)
    *(uint32_t*)&afResult = 0;
    ObjectRefHandle hLocation = pPlayer_2->hCommandLocation;
    DistanceQuery kQuery(pPlayer_2->GetActorDoingPlayerCommand(), hLocation.get());
    if (kQuery.spTarget.pObject)
        afResult = kQuery.pActor->GetDistanceFromReference(kQuery.spTarget.pObject, false, false);
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("CommandLocationDistance: %0.f", afResult);
    return true;
}
}   // namespace ns_Script_GetCommandLocationDistanceConditionFunction

// @f4 0x1404dae10  shared/tesforms/gameplay/TESConditionFunctions.cpp:1925
#pragma push_macro("VSLOT")
namespace ns_TESConditionFunctions_lambda_f95be250_operator_call {
#define VSLOT(n) virtual void VirtualSlot##n();

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(0)
    {
        if (arRhs.pPtr)
        {
            T* pNew = arRhs.pPtr;
            RefCountPolicy<T>::Acquire(pNew);
            pPtr = pNew;
        }
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefCountPolicy<T>::Release(pPtr);
    }

    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    T* pPtr;
};

namespace BSScript
{
    class Object;
    class ObjectTypeInfo;

    // src: PC_PDB_2019 (BSScript::IComplexType)
    class IComplexType
    {
    public:
        virtual ~IComplexType();
        virtual int GetRawType() const = 0;

        unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
        unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

        unsigned int uiRefCount;   // 08
    };

    // src: PC_PDB_2019 (BSScript::TypeInfo)
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNoType = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5,
            kVar = 6,
            kStruct = 7,
            kArrayStart = 11,
            kArrayEnd = 18
        };

        bool IsArray() const
        {
            unsigned int eType = static_cast<unsigned int>(uData);
            return (eType >= kArrayStart && eType < kArrayEnd) || (uData & 1);
        }

        IComplexType* GetComplexType() const
        {
            return IsArray() ? reinterpret_cast<IComplexType*>(uData & ~1ui64) : reinterpret_cast<IComplexType*>(uData);
        }

        RawType GetRawType() const
        {
            unsigned int eType = static_cast<unsigned int>(uData);
            if (eType < kArrayEnd)
                return static_cast<RawType>(eType);
            int eComplexType = GetComplexType()->GetRawType();
            return static_cast<RawType>(eComplexType + (IsArray() ? 10 : 0));
        }

        unsigned __int64 uData;
    };

    // src: PC_PDB_2019 (BSScript::Variable)
    class Variable
    {
    public:
        Variable() : varType()
        {
            varType.uData = 0;
            value.u = 0;
        }
        ~Variable() { Cleanup(); }

        const TypeInfo& GetType() const { return varType; }
        int GetInt() const { return varType.GetRawType() == TypeInfo::kInt ? value.i : 0; }
        float GetFloat() const { return varType.GetRawType() == TypeInfo::kFloat ? value.f : 0.0f; }
        bool GetBool() const { return varType.GetRawType() == TypeInfo::kBool ? value.b : false; }

        void Cleanup();

        TypeInfo varType;   // 00
        union
        {
            int i;
            float f;
            bool b;
            unsigned __int64 u;
        } value;            // 08
    };

    // src: PC_PDB_2019 (BSScript::ObjectTypeInfo)
    class ObjectTypeInfo : public IComplexType
    {
    public:
        const BSFixedString& GetName() const { return sName; }
        unsigned int GetVariableIndex(const BSFixedString& asVarName) const;
        bool HasUserFlag(const BSFixedString& asFlagName, bool abCheckValid) const;

        BSFixedString sName;   // 10
    };

    // src: PC_PDB_2019 (BSScript::Object)
    class Object
    {
    public:
        void* pad00;                                  // 00
        BSTSmartPointer<ObjectTypeInfo> spType;       // 08
    };

    // src: PC_PDB_2019 (BSScript::IVirtualMachine, slots 0-38)
    class IVirtualMachine
    {
    public:
        unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
        unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

        virtual ~IVirtualMachine();
        VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
        VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
        VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
        VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37)
        virtual bool GetVariableValue(unsigned __int64 ahObject, const BSFixedString& asClassName, unsigned int auiIndex, Variable& arValue) const = 0;   // 130

        unsigned int uiRefCount;   // 08
    };
}

extern BSFixedString sUserFlagConditional_TESConditionFunctions;   // sUserFlagConditional

// src: PC_PDB_2019 0x1404da810 (FindAndConvertPapyrusVariableValue, same source file)
bool FindAndConvertPapyrusVariableValue(unsigned __int64 ahObj, const BSTSmartPointer<BSScript::ObjectTypeInfo>& apObjType, const BSFixedString& asVarName, BSScript::IVirtualMachine& arkVM, float& arfValue)
{
    arfValue = 0.0f;
    unsigned int uiIndex = apObjType->GetVariableIndex(asVarName);
    if (uiIndex == static_cast<unsigned int>(-1))
        return false;

    BSScript::Variable kValue;
    if (arkVM.GetVariableValue(ahObj, apObjType->GetName(), uiIndex, kValue))
    {
        switch (kValue.GetType().GetRawType())
        {
        case BSScript::TypeInfo::kInt:
            arfValue = static_cast<float>(kValue.GetInt());
            break;
        case BSScript::TypeInfo::kFloat:
            arfValue = kValue.GetFloat();
            break;
        case BSScript::TypeInfo::kBool:
            if (kValue.GetBool())
                arfValue = 1.0f;
            break;
        }
    }
    return true;
}

// The closure of the lambda FindPapyrusObjectOnRef hands to the VM's bound-object walk (captures by reference).
struct lambda_f95be250e8271d8ad375030edbfb2dd7
{
    BSContainer::ForEachResult operator()(BSScript::Object* apObj) const;

    bool& bfound;
    unsigned __int64& hobjHandle;
    const BSFixedString*& pVarName;
    BSTSmartPointer<BSScript::IVirtualMachine>& pvm;
    float& afReturnValue;
};

// src: PC_PDB_2019 0x1404dae10
BSContainer::ForEachResult lambda_f95be250e8271d8ad375030edbfb2dd7::operator()(BSScript::Object* apObj) const
{
    if (apObj)
    {
        BSTSmartPointer<BSScript::ObjectTypeInfo> pobjType = apObj->spType;
        if (pobjType->HasUserFlag(sUserFlagConditional_TESConditionFunctions, true))
        {
            bfound = FindAndConvertPapyrusVariableValue(hobjHandle, pobjType, *pVarName, *pvm, afReturnValue);
        }
    }
    return bfound ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace ns_TESConditionFunctions_lambda_f95be250_operator_call
#pragma pop_macro("VSLOT")

// @f4 0x1404dc570  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_1d513bb3 {
struct Flagged {
    uint8_t unk00[0x1a];
    uint8_t kind;              // +0x1a
    uint8_t unk1b[0x2cf - 0x1b];
    int8_t level;              // +0x2cf

    int32_t GetLevel() const { return level; }
};

struct Entry {
    Flagged* owner;  // +0x00
    uint8_t unk08[0x20];
};

template <class T>
class Iter {
public:
    explicit Iter(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    Iter& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const Iter& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

struct EntryArray {
    Iter<Entry> begin()
    {
        Entry* first = 0;
        if (size) {
            first = data;
        }
        return Iter<Entry>(first);
    }
    Iter<Entry> end()
    {
        Entry* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return Iter<Entry>(last);
    }

    Entry* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

struct Functor {
    uint32_t operator()(Entry& a_entry) const
    {
        float*& out = *value;
        float v;
        switch (a_entry.owner->GetLevel()) {
        case 5:
        case 6:
        case 7:
            v = 1.0f;
            break;
        default:
            v = 0.0f;
            break;
        }
        *out = v;
        return !(v > 0.0f);
    }
    float** value;
};

class AIProcess {
public:
    BSSpinLock* GetEquippedItemArrayLock();
    EntryArray* GetEquippedItemArray();
    uint32_t ForEachEquippedItem(uint8_t a_kind, const Functor& a_functor);
};

// AIProcess::ForEachEquippedItem<lambda> in the 2019 build's symbols (a lambda instantiation has no name to give
// it here). Runs the functor on every equipped item of that form type until it says stop, under the process lock;
// the functor writes 1.0 when the item's owner is at level 5-7 (else 0.0) and stops at the first 1.0.
uint32_t AIProcess::ForEachEquippedItem(uint8_t aeFormType, const Functor& arFunctor)
{
    BSAutoLock<BSSpinLock> guard(GetEquippedItemArrayLock());
    EntryArray* entries = GetEquippedItemArray();
    uint32_t result;
    if (entries) {
        result = 1;
        for (Entry& entry : *entries) {
            if (entry.owner->kind == aeFormType) {
                result = arFunctor(entry);
            } else {
                result = 1;
            }
            if (result != 1) {
                break;
            }
        }
    } else {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_1d513bb3

// @f4 0x1404dcbe0  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_GetItemCountFunctor {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_ForEach_GetItemCountFunctor(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_e89c6a3b(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_ForEach_GetItemCountFunctor(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_e89c6a3b(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_GetItemCountFunctor

// @f4 0x1404de3d0  game/ai/Actor.h:2414
namespace ns_Actor_IsBeingRidden {
template <class T>
struct BSReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};
class ExtraDataList {
public:
    bool HasType(unsigned char aeType) const {
        BSAutoLock<BSReadWriteLock, BSReadLockPolicy> locker(m_lock);
        return m_extra.HasExtra(aeType);
    }
    uint64_t unk00;
    BaseExtraList m_extra;              // 08
    mutable BSReadWriteLock m_lock;     // 20
};
class Actor {
public:
    virtual ~Actor();
    bool IsBeingRidden() const;
    bool IsMountable() const { return ((uiBoolFlags >> 1) & 1) != 0; }
    uint64_t SourceFiles_pArray;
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
    uint64_t pParentCell;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t data_pObjectReference;
    uint64_t unke8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    ExtraDataList* extraList;   // 100
    uint64_t unk108;
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t pSinksA_pBuffer;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    uint64_t pCurrentProcess;
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    uint64_t spMovementController_pPtr;
    uint64_t pInitialPackage;
    uint64_t pCombatController;
    uint64_t pVendorFaction;
    uint64_t AVStorage_BaseValuesA_pBuffer;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t AVStorage_ModifiersA_pBuffer;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t pExclusiveBranch;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t pCastPowerItems;
    uint64_t pSelectedPower;
    uint64_t pRace;
    uint64_t pPerks;
    uint64_t spBiped_pPtr;
    uint64_t unk430;
    uint32_t PerkArrayLock_uiLock;
    uint32_t uiBoolFlags;      // 43c
};

// src: PC_PDB_2019 0x1404de3d0
bool Actor::IsBeingRidden() const {
    if (IsMountable()) {
        if (extraList->HasType(0xa9))
            return true;
    }
    return false;
}
}   // namespace ns_Actor_IsBeingRidden

// @f4 0x1429d0fe0  shared/tesforms/gameplay/TESConditionFunctions.cpp:9099
namespace ns_init_bTestLeftSideCameras {
// src: PC_PDB_2019 0x1429d0fe0: bTestLeftSideCameras. One definition, two functions: its dynamic initializer 0x1429d0fe0 and its atexit
// destructor 0x142b6c2b0.
SettingT<INISettingCollection> bTestLeftSideCameras("bTestLeftSideCameras:Camera", false);
}   // namespace ns_init_bTestLeftSideCameras

// @f4 0x142b6c2b0
// src: PC_PDB_2019 0x1429d0fe0: bTestLeftSideCameras. One definition, two functions: its dynamic initializer 0x1429d0fe0 and its atexit
// destructor 0x142b6c2b0.
SettingT<INISettingCollection> bTestLeftSideCameras("bTestLeftSideCameras:Camera", false);
