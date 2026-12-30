#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "ActorState.h"
#include "ActorValueOwner.h"
#include "AIProcess.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "MagicTarget.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include "NiTransform.h"
#include "NiObjectNET.h"
#include "types/BGSLocation.h"
#include "types/BSAnimationGraphEvent.h"

class BGSInventoryList;
class BSFadeNode;
class BSGeometry;
class ExtraDataList;
class NiCamera;
class NiCollisionObject;
class NiExtraDataContainer;
class NiNode;
class NiRTTI;
class NiSwitchNode;
class NiTimeController;
class TESObjectCELL;
struct ActorCPMEvent;
struct BSActiveGraphIfInactiveEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
struct LOADED_REF_DATA;
class BSTransformDeltaEvent;
class MovementMessageUpdateRequestImmediate;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; struct PerkValueChangedEvent; }



class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;                        // 0x28
    NiTransform m_kLocal;                      // 0x30
    NiTransform m_kWorld;                      // 0x70
    NiBound m_kWorldBound;                     // 0xb0
    NiTransform m_kPreviousWorld;              // 0xc0
    NiCollisionObject* m_spCollisionObject;    // 0x100
    unsigned __int64 m_uFlags;                 // 0x108: NiTFlags<unsigned __int64,NiAVObject>
};

class NiNode : public NiAVObject
{
};

class BSFadeNode : public NiNode
{
public:
    bool ShouldUpdate(NiCamera* apCamera, float afThreshold);
};

// src: PC_PDB_2019 layout; the virtual slots before Get3D are placeholders that keep the offsets.
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void UnknownVirtual250(); virtual void UnknownVirtual258(); virtual void UnknownVirtual260(); virtual void UnknownVirtual268();
    virtual void UnknownVirtual270(); virtual void UnknownVirtual278(); virtual void UnknownVirtual280(); virtual void UnknownVirtual288();
    virtual void UnknownVirtual290(); virtual void UnknownVirtual298(); virtual void UnknownVirtual2A0(); virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(); virtual void UnknownVirtual2B8(); virtual void UnknownVirtual2C0(); virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0(); virtual void UnknownVirtual2D8(); virtual void UnknownVirtual2E0(); virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0(); virtual void UnknownVirtual2F8(); virtual void UnknownVirtual300(); virtual void UnknownVirtual308();
    virtual void UnknownVirtual310(); virtual void UnknownVirtual318(); virtual void UnknownVirtual320(); virtual void UnknownVirtual328();
    virtual void UnknownVirtual330(); virtual void UnknownVirtual338(); virtual void UnknownVirtual340(); virtual void UnknownVirtual348();
    virtual void UnknownVirtual350(); virtual void UnknownVirtual358(); virtual void UnknownVirtual360(); virtual void UnknownVirtual368();
    virtual void UnknownVirtual370(); virtual void UnknownVirtual378(); virtual void UnknownVirtual380(); virtual void UnknownVirtual388();
    virtual void UnknownVirtual390(); virtual void UnknownVirtual398(); virtual void UnknownVirtual3A0(); virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0(); virtual void UnknownVirtual3B8(); virtual void UnknownVirtual3C0(); virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(); virtual void UnknownVirtual3D8(); virtual void UnknownVirtual3E0(); virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0(); virtual void UnknownVirtual3F8(); virtual void UnknownVirtual400(); virtual void UnknownVirtual408();
    virtual void UnknownVirtual410(); virtual void UnknownVirtual418(); virtual void UnknownVirtual420(); virtual void UnknownVirtual428();
    virtual void UnknownVirtual430(); virtual void UnknownVirtual438(); virtual void UnknownVirtual440(); virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    // MSVC places the later-declared overload first: Get3D(bool) at 0x458, Get3D() at 0x460.
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abBackground) const;   // parameter name is a guess

    bool GetQuestObject() const;

    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
};

// src: PC_PDB_2019 layout (only the members up to pCurrentProcess are declared)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    bool CanSkipActorUpdate();

    unsigned int m_uFlags;   // 0x2d0: NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;   // 0x2d4
    NiPoint3 EditorLocCoord;   // 0x2d8
    NiPoint3 EditorLocRot;   // 0x2e4
    TESForm* pEditorLocForm;   // 0x2f0
    BGSLocation* pEditorLocation;   // 0x2f8
    AIProcess* pCurrentProcess;   // 0x300
};

struct PACKAGE_DATA
{
    unsigned int uiUnknown0;   // meaning unknown
    char cPackType;            // name is a guess: the package type (5 and 6 are tested here)
};

class TESPackage : public TESForm
{
public:
    PACKAGE_DATA PackData;   // 0x20
};

int AIProcess_GetProcedureIndexRunning(const AIProcess* apProcess);            // AIProcess::GetProcedureIndexRunning
bool AIProcess_GetForceNextUpdate(const AIProcess* apProcess);           // AIProcess::GetForceNextUpdate
void AIProcess_SetForceNextUpdate(AIProcess* apProcess, bool abValue);   // AIProcess::SetIsSummonedCreature
NiCamera* Main_WorldRootCamera();                                // Main::MenuRootCamera
extern float real_3f4ccccd;

// src: PC_PDB_2019 0x140d740d0
bool Actor::CanSkipActorUpdate()
{
    if (GetQuestObject())
        return false;

    TESPackage* pPackage = pCurrentProcess->CurrentPackage.pPackage;
    if (pPackage != nullptr
        && (pPackage->PackData.cPackType != 5 || AIProcess_GetProcedureIndexRunning(pCurrentProcess) == 0)
        && (pPackage->PackData.cPackType != 6 || AIProcess_GetProcedureIndexRunning(pCurrentProcess) == 0))
    {
        return false;
    }

    if (AIProcess_GetForceNextUpdate(pCurrentProcess))
    {
        AIProcess_SetForceNextUpdate(pCurrentProcess, false);
        return false;
    }

    NiAVObject* p3D = Get3D();
    if (p3D != nullptr)
    {
        BSFadeNode* pFadeNode;
        return static_cast<bool>((p3D->m_uFlags >> 14) & 1)
            && (pFadeNode = p3D->IsFadeNode()) != nullptr
            && !pFadeNode->ShouldUpdate(Main_WorldRootCamera(), real_3f4ccccd);
    }
    return false;
}
