// Functions of shared/havok/FOIslandActivationListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include <intrin.h>
#include "BSTArray.h"
#include <atomic>
#include <stdint.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "shared/Collector.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "AIProcess.h"
#include "hknpCollisionTypes.h"
#include "shared/TESDataHandler.h"
#include "shared/Form.h"
#include "NiExtraData.h"
#include "NiTransform.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/NiNode.h"
#include "Actor.h"
#include "types/TaskQueueInterface.h"
#include "types/NiTimeController.h"
#include "NiPointer.h"
#include "enums/BSContainer.h"
#include "types/hknpEventType.h"

// @f4 0x140631ee0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FOIslandActivationListener_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FOIslandActivationListener_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_FOIslandActivationListener_lambda_3917b636_operator_call

// @f4 0x140631f30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FOIslandActivationListener_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool FOIslandActivationListener_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_FOIslandActivationListener_lambda_4b841932_operator_call

// @f4 0x140632080  shared/havok/FOIslandActivationListener.cpp:243
namespace ns_FOIslandActivationListener_AddToWorld {
// addr: 0x140632080
// src: STRING, PC_PDB_2019 0x140632080

extern "C" __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;  // per-thread physics lock state
extern const char str_FOIslandActivationListener[];                          // "FOIslandActivationListener"

extern "C" void hknpBSWorld_markForWrite(void* apWorld);  // markForWrite
extern "C" void hknpBSWorld_unmarkForWrite(void* apWorld);  // unmarkForWrite
extern "C" void hknpBSWorld_unmarkForRead(void* apWorld);  // unmarkForRead
extern "C" void* hknpWorld_getEventSignal(void* apWorld, unsigned int aeEventType);
extern "C" void* hkSignal2_subscribe_hknpEventHandlerInput_hknpEvent(void* apSignal, const void* apMethod, const char* apName);
extern "C" void* hkSignal2_hknpWorld_hknpBodyId_subscribe_void_cdecl_hknpWorld_hknpBodyId(void* apSignal, const void* apMethod, const char* apName);
extern "C" void FOIslandActivationListener_onBodyActivationEvent();  // onBodyActivationEvent
extern "C" void FOIslandActivationListener_onBodyAddedSignal();  // onBodyAddedSignal
extern "C" void FOIslandActivationListener_onBodyRemovedSignal();  // onBodyRemovedSignal

struct bhkWorld  // src: PC_PDB_2019 0x140632080
{
    unsigned char pad00[0x60];
    void* spWorldNP;  // +0x60, physics world
};

struct hknpBSWorld
{
    unsigned char pad00[0x4d8];
    void* m_bodyAdded;    // +0x4d8
    void* m_bodyRemoved;  // +0x4e0
};

// FOIslandActivationListener::AddToWorld
void FOIslandActivationListener_AddToWorld(bhkWorld* apWorld)
{
    if (apWorld == nullptr)
        return;

    hknpBSWorld* pWorld = (hknpBSWorld*)apWorld->spWorldNP;
    if (pWorld == nullptr)
        return;

    hknpBSWorld* pUnlockWorld = pWorld;
    int unlockMode = 1;
    if (bhkAutoWorldMark_UseEmptyMarks == 0)
    {
        hknpBSWorld_markForWrite(pWorld);
    }
    else
    {
        pUnlockWorld = nullptr;
        unlockMode = 2;
    }

    void* pSignal = hknpWorld_getEventSignal(pWorld, hknpEventType::BODY_ACTIVATION);
    hkSignal2_subscribe_hknpEventHandlerInput_hknpEvent(pSignal, (const void*)&FOIslandActivationListener_onBodyActivationEvent, str_FOIslandActivationListener);
    hkSignal2_hknpWorld_hknpBodyId_subscribe_void_cdecl_hknpWorld_hknpBodyId(&pWorld->m_bodyAdded, (const void*)&FOIslandActivationListener_onBodyAddedSignal, str_FOIslandActivationListener);
    hkSignal2_hknpWorld_hknpBodyId_subscribe_void_cdecl_hknpWorld_hknpBodyId(&pWorld->m_bodyRemoved, (const void*)&FOIslandActivationListener_onBodyRemovedSignal, str_FOIslandActivationListener);

    if (pUnlockWorld != nullptr)
    {
        if (unlockMode == 0)
        {
            hknpBSWorld_unmarkForRead(pUnlockWorld);
            return;
        }
        hknpBSWorld_unmarkForWrite(pUnlockWorld);
    }
}
}   // namespace ns_FOIslandActivationListener_AddToWorld

// @f4 0x1406322d0  game/ai/AIProcess.h:1380
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* apObject);

int FOIslandActivationListener_lambda_c8eeca76_operator_call(void** appObject)
{
	BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*appObject);
	return 1;
}

// @f4 0x140632300  game/ai/AIProcess.h:1395
namespace ns_FOIslandActivationListener_lambda_b2d8878c_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apObject);

int FOIslandActivationListener_lambda_b2d8878c_operator_call(void** appObject)
{
	BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*appObject);
	return BSContainer::Continue;
}
}   // namespace ns_FOIslandActivationListener_lambda_b2d8878c_operator_call

// @f4 0x140632530  shared/havok/FOIslandActivationListener.cpp:63
namespace ns_FOIslandActivationListener_ReferenceActivated {
class NiNode;
class TESObjectCELL;
class BSPortalGraph;

class NiAVObject {
public:
    struct Methods {
        void *inherited[6];
        NiNode *(*IsFadeNode)(NiAVObject *);
    } *methods;
    char pad08[0x20];
    NiNode *parent;
    char pad30[0x108 - 0x30];
    unsigned long long flags;
    NiNode *IsFadeNode() { return methods->IsFadeNode(this); }
    bool GetFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};

class TESObjectREFR;
class NiNode : public NiAVObject {
};

class TESObjectCELL {
public:
    NiNode *ActorNode() const;
    NiNode *DynamicNode() const;
    static void QueueAttachChild(TESObjectREFR *apRef, NiNode *apParent, bool aMultiboundTest);
};

class BSPortalGraph {
public:
    void DetachAlwaysRenderChild(NiAVObject *pkChild);
};

enum ENUM_FORM_ID { STAT_ID = 0x24, SCOL_ID = 0x25, ACHR_ID = 0x41 };
struct TESBoundObject {
    char pad[0x1a];
    unsigned char formType;
    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)formType; }
};

struct LOADED_REF_DATA {
    char pad[0x20];
    unsigned short flags;
    bool GetFlag(unsigned bit) const { return (flags >> bit) & 1; }
    void SetFlag(unsigned short mask) { flags |= mask; }
};

class Actor;
class TESObjectREFR {
public:
    struct Methods {
        void *inherited[13];
        bool (*AddChange)(TESObjectREFR *, unsigned);
        void *inherited2[140 - 14];
        NiAVObject *(*Get3D)(TESObjectREFR *);
    } *methods;
    char pad08[0x12];
    unsigned char formType;
    char pad1b[0xb8 - 0x1b];
    TESObjectCELL *parentCell;
    char padc0[0xe0 - 0xc0];
    TESBoundObject *objectReference;
    char pade8[0xf0 - 0xe8];
    LOADED_REF_DATA *loadedData;

    bool AddChange(unsigned changeFlags) { return methods->AddChange(this, changeFlags); }
    NiAVObject *Get3D() { return methods->Get3D(this); }
    Actor *AsActor();
    bool GetEditorDead() const;
    bool GetMotionBlur() const;
    void SetMultiBoundRef(TESObjectREFR *apRef);
    bool IsLoadedFlag(unsigned bit) const { return loadedData ? loadedData->GetFlag(bit) : false; }
};

class Actor : public TESObjectREFR {
public:
    char pad[0x300 - sizeof(TESObjectREFR)];
    AIProcess *currentProcess;
    bool ShouldBeRagdolled() const;
};

inline Actor *TESObjectREFR::AsActor() {
    return formType == ACHR_ID ? static_cast<Actor *>(this) : 0;
}

struct BSShaderManager_St_t {
    char pad[0x238];
    BSPortalGraph *portalGraph;
};
extern BSShaderManager_St_t *BSShaderManager_St;
extern int BSShaderManager_iObjectMotionBlurCount;

extern void AIProcess_SetEditorDeadActorActive(AIProcess *self, bool abVal);

namespace FOIslandActivationListener {
void ReferenceActivated(TESObjectREFR &arRefr, bool abAddChangeToRefr);
}

// src: PC_PDB_2019 0x140632530
void FOIslandActivationListener::ReferenceActivated(TESObjectREFR &arRefr, bool abAddChangeToRefr) {
    ENUM_FORM_ID eType = arRefr.objectReference->GetFormType();
    if (eType == STAT_ID || eType == SCOL_ID)
        return;
    Actor *pActor = arRefr.AsActor();
    if (abAddChangeToRefr && (!pActor || pActor->ShouldBeRagdolled()))
    {
        if (arRefr.IsLoadedFlag(15))
            arRefr.AddChange(6);
        else
            arRefr.AddChange(4);
    }
    if (arRefr.IsLoadedFlag(5) || arRefr.IsLoadedFlag(13)) {
        arRefr.loadedData->SetFlag(0x80);
        return;
    }
    if (pActor && pActor->GetEditorDead() && pActor->currentProcess)
        AIProcess_SetEditorDeadActorActive(pActor->currentProcess, true);
    bool bIsActor = arRefr.AsActor() != 0;
    NiNode *pParent = 0;
    if (arRefr.parentCell)
        pParent = bIsActor ? arRefr.parentCell->ActorNode() : arRefr.parentCell->DynamicNode();
    NiAVObject *p3D = arRefr.Get3D();
    if (pParent && p3D) {
        if (pParent != p3D->parent) {
            if (!bIsActor && BSShaderManager_St->portalGraph)
                BSShaderManager_St->portalGraph->DetachAlwaysRenderChild(p3D);
            TESObjectCELL::QueueAttachChild(&arRefr, pParent, true);
        }
        if (p3D->GetFlag(14)) {
            NiNode *pFade = p3D->IsFadeNode();
            if (pFade)
                pFade->flags |= 0x10000000;
        }
        arRefr.SetMultiBoundRef(0);
    }
    if (arRefr.GetMotionBlur())
        ++BSShaderManager_iObjectMotionBlurCount;
}
}   // namespace ns_FOIslandActivationListener_ReferenceActivated

// @f4 0x1406326f0  shared/havok/FOIslandActivationListener.cpp:140
namespace ns_FOIslandActivationListener_ReferenceDeactivated {
class NiObjectNET;
class NiAVObject;
class TESObjectCELL;
class TESObjectREFR;
class bhkNPCollisionObject;
class bhkWorld;

struct hknpMotionPropertiesId
{
    enum Preset
    {
        kPreset_Invalid = 0,
        kPreset_Keyframed = 2
    };
};


class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);
    void SetMotionType(hknpMotionPropertiesId::Preset aePreset) const;
};

namespace TESHavokUtilities
{
    void ClearTelekinesisObject(bhkNPCollisionObject* apObject);
    void ClearNonSelfDamagingThrownObject(bhkNPCollisionObject* apObject);
    void PopTemporaryMass(bhkNPCollisionObject* apObject);
    void ClearPlayerGrabThrownObject(bhkNPCollisionObject* apObject);
}

class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    virtual void ObjSlot1();
    virtual void ObjSlot2();
    virtual void ObjSlot3();
    virtual NiNode* IsNode();         // +0x20 (slot 4)
    virtual void ObjSlot5();
    virtual NiAVObject* IsFadeNode(); // +0x30 (slot 6)

    bool HasControllerWithFlag100() const;
};

class NiAVObject : public NiObjectNET
{
public:
    uint8_t aObjectData[0x20]; // +0x08..+0x27
    NiNode* m_pkParent;        // +0x28
    uint8_t aAvData[0xd8];     // +0x30..+0x107
    uint64_t m_uFlags;         // +0x108
};


class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject);

    static int GetFlag(NiObjectNET* apObject, int aiMask)
    {
        BSXFlags* pFlags = Find(apObject);
        return pFlags ? (pFlags->m_iValue & aiMask) : 0;
    }

    uint8_t aHeader[0x18];
    int32_t m_iValue; // +0x18
};

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };

    struct FindInactiveCollision
    {
        bool* pbAllDeactivated;
    };

    template <class T>
    BSVisitControl TraverseScenegraphNPCollision(NiAVObject* apObject, const T& arVisitor);
}

class bhkWorld
{
public:
    static bool SetMotion(
        NiAVObject* apObject,
        hknpMotionPropertiesId::Preset aePreset,
        bool abRecurse,
        bool abForce,
        bool abAllowActivate);
};


struct LOADED_REF_DATA
{
    uint8_t aHeader[0x20];
    uint16_t uiFlags; // +0x20
};

class TESObjectCELL : public TESForm
{
public:
    NiNode* DynamicNode() const;
    void AttachReference3D(TESObjectREFR* apRef, bool abOnTop, bool abQueueAttach);
};


extern "C" void AIProcess_SetEditorDeadActorActive(AIProcess* apProcess, bool abActive);

class TESObjectREFR : public TESForm
{
public:
    // TESForm occupies slots 0..73 (+0x000..+0x248)
    // Get3D: slot 140 (+0x460), IsExplosion: slot 180 (+0x5a0),
    // IsProjectile: slot 182 (+0x5b0), EventSuccessfullyProcessed: slot 214 (+0x6b0)
    virtual void RefVFunc74();
    virtual void RefVFunc75();
    virtual void RefVFunc76();
    virtual void RefVFunc77();
    virtual void RefVFunc78();
    virtual void RefVFunc79();
    virtual void RefVFunc80();
    virtual void RefVFunc81();
    virtual void RefVFunc82();
    virtual void RefVFunc83();
    virtual void RefVFunc84();
    virtual void RefVFunc85();
    virtual void RefVFunc86();
    virtual void RefVFunc87();
    virtual void RefVFunc88();
    virtual void RefVFunc89();
    virtual void RefVFunc90();
    virtual void RefVFunc91();
    virtual void RefVFunc92();
    virtual void RefVFunc93();
    virtual void RefVFunc94();
    virtual void RefVFunc95();
    virtual void RefVFunc96();
    virtual void RefVFunc97();
    virtual void RefVFunc98();
    virtual void RefVFunc99();
    virtual void RefVFunc100();
    virtual void RefVFunc101();
    virtual void RefVFunc102();
    virtual void RefVFunc103();
    virtual void RefVFunc104();
    virtual void RefVFunc105();
    virtual void RefVFunc106();
    virtual void RefVFunc107();
    virtual void RefVFunc108();
    virtual void RefVFunc109();
    virtual void RefVFunc110();
    virtual void RefVFunc111();
    virtual void RefVFunc112();
    virtual void RefVFunc113();
    virtual void RefVFunc114();
    virtual void RefVFunc115();
    virtual void RefVFunc116();
    virtual void RefVFunc117();
    virtual void RefVFunc118();
    virtual void RefVFunc119();
    virtual void RefVFunc120();
    virtual void RefVFunc121();
    virtual void RefVFunc122();
    virtual void RefVFunc123();
    virtual void RefVFunc124();
    virtual void RefVFunc125();
    virtual void RefVFunc126();
    virtual void RefVFunc127();
    virtual void RefVFunc128();
    virtual void RefVFunc129();
    virtual void RefVFunc130();
    virtual void RefVFunc131();
    virtual void RefVFunc132();
    virtual void RefVFunc133();
    virtual void RefVFunc134();
    virtual void RefVFunc135();
    virtual void RefVFunc136();
    virtual void RefVFunc137();
    virtual void RefVFunc138();
    virtual void RefVFunc139();
    virtual NiAVObject* Get3D(); // slot 140 (+0x460)
    virtual void RefVFunc141();
    virtual void RefVFunc142();
    virtual void RefVFunc143();
    virtual void RefVFunc144();
    virtual void RefVFunc145();
    virtual void RefVFunc146();
    virtual void RefVFunc147();
    virtual void RefVFunc148();
    virtual void RefVFunc149();
    virtual void RefVFunc150();
    virtual void RefVFunc151();
    virtual void RefVFunc152();
    virtual void RefVFunc153();
    virtual void RefVFunc154();
    virtual void RefVFunc155();
    virtual void RefVFunc156();
    virtual void RefVFunc157();
    virtual void RefVFunc158();
    virtual void RefVFunc159();
    virtual void RefVFunc160();
    virtual void RefVFunc161();
    virtual void RefVFunc162();
    virtual void RefVFunc163();
    virtual void RefVFunc164();
    virtual void RefVFunc165();
    virtual void RefVFunc166();
    virtual void RefVFunc167();
    virtual void RefVFunc168();
    virtual void RefVFunc169();
    virtual void RefVFunc170();
    virtual void RefVFunc171();
    virtual void RefVFunc172();
    virtual void RefVFunc173();
    virtual void RefVFunc174();
    virtual void RefVFunc175();
    virtual void RefVFunc176();
    virtual void RefVFunc177();
    virtual void RefVFunc178();
    virtual void RefVFunc179();
    virtual TESObjectREFR* IsExplosion(); // slot 180 (+0x5a0)
    virtual void RefVFunc181();
    virtual TESObjectREFR* IsProjectile(); // slot 182 (+0x5b0)
    virtual void RefVFunc183();
    virtual void RefVFunc184();
    virtual void RefVFunc185();
    virtual void RefVFunc186();
    virtual void RefVFunc187();
    virtual void RefVFunc188();
    virtual void RefVFunc189();
    virtual void RefVFunc190();
    virtual void RefVFunc191();
    virtual void RefVFunc192();
    virtual void RefVFunc193();
    virtual void RefVFunc194();
    virtual void RefVFunc195();
    virtual void RefVFunc196();
    virtual void RefVFunc197();
    virtual void RefVFunc198();
    virtual void RefVFunc199();
    virtual void RefVFunc200();
    virtual void RefVFunc201();
    virtual void RefVFunc202();
    virtual void RefVFunc203();
    virtual void RefVFunc204();
    virtual void RefVFunc205();
    virtual void RefVFunc206();
    virtual void RefVFunc207();
    virtual void RefVFunc208();
    virtual void RefVFunc209();
    virtual void RefVFunc210();
    virtual void RefVFunc211();
    virtual void RefVFunc212();
    virtual void RefVFunc213();
    virtual void EventSuccessfullyProcessed(); // slot 214 (+0x6b0)

    bool GetMotionBlur() const;
    bool GetEditorDead() const;
    bool GetHasMandatoryAnimUpdate() const;
    static bool IsAshPile(const TESForm& arForm);

    Actor* AsActor()
    {
        return (cFormType == 0x41) ? reinterpret_cast<Actor*>(this) : 0;
    }

    uint8_t aRefHeader[0x98];      // +0x20..+0xb7
    TESObjectCELL* pParentCell;    // +0xb8
    uint8_t aRefMiddle[0x30];      // +0xc0..+0xef
    LOADED_REF_DATA* pLoadedData;  // +0xf0
};


extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern int32_t BSShaderManager_iObjectMotionBlurCount;

namespace FOIslandActivationListener
{
    // src: PC_PDB_2019 0x1406326f0
    void ReferenceDeactivated(TESObjectREFR* apRefr, const hknpBody& arBody)
    {
        bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::Getbhk(arBody);
        TESHavokUtilities::ClearTelekinesisObject(pCollisionObject);
        TESHavokUtilities::ClearNonSelfDamagingThrownObject(pCollisionObject);
        TESHavokUtilities::PopTemporaryMass(pCollisionObject);
        TESHavokUtilities::ClearPlayerGrabThrownObject(pCollisionObject);

        if (apRefr)
        {
            if (apRefr->pLoadedData)
                apRefr->pLoadedData->uiFlags &= ~0x80u;

            NiAVObject* pRoot = apRefr->Get3D();
            bool ballRefrBodiesDeactivated = true;

            if (apRefr->AsActor() || BSXFlags::GetFlag(pRoot, 8))
            {
                BSVisit::FindInactiveCollision kVisitor;
                kVisitor.pbAllDeactivated = &ballRefrBodiesDeactivated;
                BSVisit::TraverseScenegraphNPCollision(pRoot, kVisitor);
            }

            if (ballRefrBodiesDeactivated)
            {
                if (apRefr->IsProjectile())
                    apRefr->EventSuccessfullyProcessed();

                TESObjectCELL* pParentCell = apRefr->pParentCell;
                if (pParentCell && pRoot)
                {
                    NiNode* pParent = pRoot->m_pkParent;
                    if (pParent == pParentCell->DynamicNode())
                        pParentCell->AttachReference3D(apRefr, false, !BSTSingletonSDMBase_pinstanceS_TESDataHandler->bClearingData);
                }

                if (apRefr->GetMotionBlur())
                    BSShaderManager_iObjectMotionBlurCount = 0;

                Actor* pActor = apRefr->AsActor();
                if (pActor && pActor->GetEditorDead() && pActor->pCurrentProcess)
                    AIProcess_SetEditorDeadActorActive(pActor->pCurrentProcess, false);

                if (TaskQueueInterface_pInstance && pRoot && !apRefr->AsActor() && !apRefr->IsExplosion())
                {
                    LOADED_REF_DATA* pLoaded = apRefr->pLoadedData;
                    uint8_t uiFlagBit = pLoaded ? (static_cast<uint8_t>(pLoaded->uiFlags >> 5) & 1) : 0;
                    if (uiFlagBit == 0)
                    {
                        TaskQueueInterface* pTaskQueue = TaskQueueInterface_pInstance;
                        pTaskQueue->QueueCellTransformChildTask(pRoot->IsNode());
                    }
                }

                if (TESObjectREFR::IsAshPile(*apRefr))
                    bhkWorld::SetMotion(pRoot, hknpMotionPropertiesId::kPreset_Invalid, true, false, true);

                if (pRoot && (static_cast<uint8_t>(pRoot->m_uFlags >> 14) & 1))
                {
                    NiAVObject* pFadeNode = pRoot->IsFadeNode();
                    if (pFadeNode &&
                        (static_cast<uint8_t>(pFadeNode->m_uFlags >> 28) & 1) &&
                        !pFadeNode->HasControllerWithFlag100() &&
                        !apRefr->GetHasMandatoryAnimUpdate())
                    {
                        pFadeNode->m_uFlags &= ~0x10000000ULL;
                    }
                }
            }
        }

        if ((arBody.m_collisionFilterInfo & 0x7F) == 0x14)
        {
            if (!apRefr || !apRefr->AsActor())
            {
                bhkNPCollisionObject* pCol = bhkNPCollisionObject::Getbhk(arBody);
                if (pCol)
                    pCol->SetMotionType(hknpMotionPropertiesId::kPreset_Keyframed);
            }
        }
    }
}
}   // namespace ns_FOIslandActivationListener_ReferenceDeactivated

// @f4 0x1406329a0  shared/havok/FOIslandActivationListener.cpp:174
uint64_t bhkNPCollisionObject_IsActive(uint64_t);

bool FOIslandActivationListener_lambda_6675c7e1_operator_call(uint64_t self, uint64_t apColObj)
{
    const uint64_t callResult1 = bhkNPCollisionObject_IsActive(apColObj);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint8_t*>(value2) = static_cast<uint8_t>(static_cast<uint8_t>(callResult1) == 0);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value4);
    return value5 == static_cast<uint8_t>(0);
}

// @f4 0x1406329f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FOIslandActivationListener_lambda_719bdeb7_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FOIslandActivationListener_lambda_719bdeb7_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_FOIslandActivationListener_lambda_719bdeb7_operator_call

// @f4 0x140632a70  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FOIslandActivationListener_lambda_b3e6d007_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x140632b40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FOIslandActivationListener_lambda_83319cae_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool FOIslandActivationListener_lambda_83319cae_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_FOIslandActivationListener_lambda_83319cae_operator_call

// @f4 0x140632b90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FOIslandActivationListener_lambda_83319cae_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FOIslandActivationListener_lambda_83319cae_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_FOIslandActivationListener_lambda_83319cae_helper_func_cdecl

// @f4 0x140632c10  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool FOIslandActivationListener_lambda_bd5e99aa_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140632c30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FOIslandActivationListener_lambda_bd5e99aa_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FOIslandActivationListener_lambda_bd5e99aa_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_FOIslandActivationListener_lambda_bd5e99aa_helper_func_cdecl

// @f4 0x140632ca0  game/ai/AIProcess.h:1441
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}

// @f4 0x140632ce0  game/ai/AIProcess.h:1453
namespace ns_FOIslandActivationListener_lambda_e1f805ad_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int FOIslandActivationListener_lambda_e1f805ad_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_FOIslandActivationListener_lambda_e1f805ad_operator_call

// @f4 0x140632d20  game/ai/AIProcess.h:1441
namespace ns_FOIslandActivationListener_lambda_328840f6_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FOIslandActivationListener_lambda_328840f6_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_FOIslandActivationListener_lambda_328840f6_operator_call

// @f4 0x140632d90  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_6675c7e1 {
class NiAVObject;
class NiNode;
class bhkNPCollisionObject;

// src: Reasoned declarations for the scene graph virtual interface.
class NiObject : public NiRefObject {
public:
    virtual const void* GetRTTI() const;
    virtual NiAVObject* IsNiAVObject();
    virtual NiNode* IsNiNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsNPCollisionObject();
};


// src: Reasoned layout of the named scene graph object.
class NiObjectNET : public NiObject {
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtra;
};



// src: PC_PDB_2019 (scene graph pointer types).
class NiCollisionObject : public NiObject {};


// src: PC_PDB_2019
class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

// src: Reasoned layout of the child pointer array.
template <class T>
class NiTArray {
public:
    virtual ~NiTArray();

    const T& GetAt(unsigned int index) const { return m_pBase[index]; }
    unsigned int GetSize() const { return m_usSize; }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usEffectiveSize;
    uint16_t m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren;
};

// src: PC_PDB_2019 0x141d80eb0
class bhkNPCollisionObject : public NiCollisionObject {
public:
    bool IsActive() const;
};

namespace BSVisit {
// src: Reasoned names for traversal control and the visitor's captured flag.
enum BSVisitControl {
    kContinue,
    kStop,
    kSkipChildren
};

struct FindInactiveCollision {
    bool& hasInactiveCollision;

    BSVisitControl operator()(const bhkNPCollisionObject* collision) const
    {
        const bool inactive = !collision->IsActive();
        hasInactiveCollision = inactive;
        return hasInactiveCollision ? kContinue : kStop;
    }
};

template <class Visitor>
BSVisitControl TraverseScenegraphNPCollision(NiAVObject* apAVObject, const Visitor& visitor);

// src: PC_PDB_2019 0x140632d90
template <>
BSVisitControl TraverseScenegraphNPCollision(
    NiAVObject* apAVObject, const FindInactiveCollision& visitor)
{
    const BSVisitControl continueTraversal = kContinue;
    BSVisitControl result = continueTraversal;
    if (apAVObject) {
        NiCollisionObject* collision = apAVObject->m_spCollisionObject;
        if (collision && collision->IsNPCollisionObject()) {
            result = visitor(static_cast<bhkNPCollisionObject*>(collision));
        }
        if (result == kSkipChildren) {
            result = continueTraversal;
        } else {
            NiNode* node = apAVObject->IsNiNode();
            if (node) {
                unsigned int childCount = node->m_kChildren.GetSize();
                for (unsigned int childIndex = 0; childIndex < childCount && result != kStop; ++childIndex) {
                    result = TraverseScenegraphNPCollision(node->m_kChildren.GetAt(childIndex), visitor);
                }
            }
        }
    }
    return result;
}
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_6675c7e1

// @f4 0x140632e80  Havok/common/base/types/hkSignalSlots.hxx:77
namespace ns_hkSignal2_hknpWorld_hknpBodyId_subscribe_void_cdecl_hknpWorld_hknpBodyId {
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern void* (__stdcall *imp_TlsGetValue)(unsigned long);
extern const void* const hkSlot_vftable;
extern const void* const hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyId_vftable;

struct hknpWorld;

struct hkSlot
{
    const void* vtable;
    uint64_t next;
    void* owner;
    void (*method)(hknpWorld*, hknpBodyId);
};

struct hkSignalAllocatorVTable
{
    void* entry0;
    void* (__cdecl* allocate)(void*, uint32_t);
};

struct hkSignalAllocator
{
    hkSignalAllocatorVTable* vtable;
};

struct hkThreadAllocator
{
    int8_t pad0[0x58];
    hkSignalAllocator* allocator;
};

template <class T1, class T2>
class hkSignal2
{
public:
    struct Slot;

    Slot* subscribe(void (*method)(T1, T2), const char* name);
};

// src: PC_PDB_2019 0x140632e80
hkSignal2<hknpWorld*, hknpBodyId>::Slot* hkSignal2<hknpWorld*, hknpBodyId>::subscribe(void (*method)(hknpWorld*, hknpBodyId), char const* name)
{
    hkThreadAllocator* threadAllocator = (hkThreadAllocator*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkSignalAllocator* allocator = threadAllocator->allocator;
    hkSlot* slot;
    slot = (hkSlot*)allocator->vtable->allocate(allocator, 0x20);
    if (0 != slot)
    {
        slot->vtable = &hkSlot_vftable;
        (&slot->next)[0] = *(uint64_t*)this & 0xfffffffffffffffcull;
        slot->owner = 0;
        *(uint64_t*)this = (*(unsigned int*)this & 3) | (uint64_t)slot;
        slot->vtable = &hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyId_vftable;
        slot->method = method;
        return (Slot*)slot;
    }
    return 0;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpBodyId_subscribe_void_cdecl_hknpWorld_hknpBodyId

// @f4 0x140632f00  Havok/common/base/types/hkSignalSlots.hxx:114
void hkSignal_unsubscribeInternal(void* object, void* result, void* context, uint64_t* value, int count);

void* hkSignal2_unsubscribe_hknpEventHandlerInput_hknpEvent(void* object, void* result, uint64_t value)
{
    hkSignal_unsubscribeInternal(object, result, 0, &value, 8);
    return result;
}

// @f4 0x140632f30  Havok/common/base/types/hkSignalSlots.hxx:114
namespace ns_hkSignal2_unsubscribe_hknpWorld {
void hkSignal_unsubscribeInternal(void* object, void* result, void* context, uint64_t* value, int count);

void* hkSignal2_unsubscribe_hknpWorld(void* object, void* result, uint64_t method)
{
    hkSignal_unsubscribeInternal(object, result, 0, &method, 8);
    return result;
}
}   // namespace ns_hkSignal2_unsubscribe_hknpWorld

// @f4 0x140632fc0  Havok/common/base/types/hkSignalSlots.hxx:37
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyId_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyId_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyId_operator_new

// @f4 0x140632ff0  Havok/common/base/types/hkSignalSlots.hxx:37
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyId_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyId_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyId_operator_delete

// @f4 0x140633030  Havok/common/base/types/hkSignalSlots.hxx:19
namespace ns_hkSignal2_Slot_operator_delete_hknpBodyId {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_Slot_operator_delete_hknpBodyId(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSignal2_Slot_operator_delete_hknpBodyId

// @f4 0x140633070
namespace ns_hkSignal2_GlobalSlot_scalar_deleting_dtor_hknpBodyId {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);


// src: Havok (hkMemoryRouter)
struct hkMemoryRouter
{
    uint8_t            unk00[0x58];
    hkMemoryAllocator* heap; // 0x58
};

extern uint32_t hkMemoryRouter_s_memoryRouter; // TLS slot of the thread's memory router

// src: RTTI
struct hkSlot
{
    // Only installs the vtable.
    hkSlot() {}
    virtual void unk00();

    void* hkSignal2_GlobalSlot_scalar_deleting_dtor(uint32_t flags);

    uint8_t unk08[0x18];
};

// The deleting destructor of a global signal slot, written out by hand.
void* hkSlot::hkSignal2_GlobalSlot_scalar_deleting_dtor(uint32_t flags)
{
    this->hkSlot::hkSlot();
    if (flags & 1)
    {
        static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->blockFree(this, 0x20);
    }
    return this;
}
}   // namespace ns_hkSignal2_GlobalSlot_scalar_deleting_dtor_hknpBodyId

// @f4 0x1406330b0
namespace ns_hkSignal2_Slot_scalar_deleting_dtor_hknpBodyId {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal2_Slot_scalar_deleting_dtor_hknpBodyId(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkSignal2_Slot_scalar_deleting_dtor_hknpBodyId

// @f4 0x140633120  Havok/common/base/types/hkSignalSlots.hxx:40
// The function-pointer slot of the signal.  src: RTTI (GlobalSlot)
typedef void (*SlotFn)(void* world, uint32_t bodyId);

// The signal's global slot.  src: RTTI (GlobalSlot / hkSignal2)
struct Signal2
{
    uint8_t pad000[0x18];
    SlotFn  m_pSlot;   // +0x18
};

// Invokes the slot with the world and body id.  src: reasoned name
void hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyId_call(Signal2* self, void* world, uint32_t bodyId)
{
    self->m_pSlot(world, bodyId);
    goto done;
done:
    ;
}

// @f4 0x140633140  Havok/common/base/types/hkSignalSlots.hxx:41
struct Object
{
    uint8_t unknown000[0x18];
    uint64_t unknown018;
};

int hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyId_matchMethod(Object* object, uint64_t* value, uint32_t kind)
{
    if (kind == 8 && *value == object->unknown018)
        return 1;
    return 0;
}

// @f4 0x1429d9200  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FOIslandActivationListener();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FOIslandActivationListener() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FOIslandActivationListener);
}

// @f4 0x1429d9230  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_FOIslandActivationListener(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d9240  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FOIslandActivationListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FOIslandActivationListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FOIslandActivationListener);
}

// @f4 0x1429d9250  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_FOIslandActivationListener {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_FOIslandActivationListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_FOIslandActivationListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_FOIslandActivationListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_FOIslandActivationListener

// @f4 0x1429d9260  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FOIslandActivationListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FOIslandActivationListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FOIslandActivationListener);
}

// @f4 0x1429d9270  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FOIslandActivationListener {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FOIslandActivationListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FOIslandActivationListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FOIslandActivationListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FOIslandActivationListener

// @f4 0x1429d9280  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_FOIslandActivationListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_FOIslandActivationListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_FOIslandActivationListener);
}

// @f4 0x1429d9290  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FOIslandActivationListener {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FOIslandActivationListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FOIslandActivationListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FOIslandActivationListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FOIslandActivationListener

// @f4 0x1429d92a0  bscore/bscoremath.h:47
extern float DEG_1_FOIslandActivationListener;
extern float real_41700000;
extern float DEG_15_FOIslandActivationListener;

void init_DEG_15_FOIslandActivationListener()
{
    DEG_15_FOIslandActivationListener = real_41700000 * DEG_1_FOIslandActivationListener;
}

// @f4 0x1429d92c0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_FOIslandActivationListener {
extern float DEG_TO_RAD_FOIslandActivationListener;
extern float DEG_1_FOIslandActivationListener;

void init_DEG_1_FOIslandActivationListener()
{
    DEG_1_FOIslandActivationListener = DEG_TO_RAD_FOIslandActivationListener;
}
}   // namespace ns_init_DEG_1_FOIslandActivationListener

// @f4 0x1429d92e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_FOIslandActivationListener[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_FOIslandActivationListener()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_FOIslandActivationListener, 0);
}

// @f4 0x1429d92f0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_FOIslandActivationListener {
extern float fHk2BSScaleSC_FOIslandActivationListener;
extern float fBS2HkScaleSC_FOIslandActivationListener;

float init_bhkConvert_fBS2HkScaleSC_FOIslandActivationListener()
{
    fBS2HkScaleSC_FOIslandActivationListener = 1.0f / fHk2BSScaleSC_FOIslandActivationListener;
    return 1.0f / fHk2BSScaleSC_FOIslandActivationListener;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_FOIslandActivationListener

// @f4 0x1429d9310  bspathfinding/MovementDefines.h:247
extern float DEG_15_FOIslandActivationListener;
extern float fMaxAngleToConsiderForwardC_FOIslandActivationListener;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_FOIslandActivationListener()
{
    fMaxAngleToConsiderForwardC_FOIslandActivationListener = DEG_15_FOIslandActivationListener;
}

// @f4 0x1429d9330  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_FOIslandActivationListener {
extern float DEG_15_FOIslandActivationListener;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_FOIslandActivationListener;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_FOIslandActivationListener()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_FOIslandActivationListener = DEG_15_FOIslandActivationListener;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_FOIslandActivationListener

// @f4 0x1429d9350  bspathfinding/MovementDefines.h:205
extern float DEG_1_FOIslandActivationListener;
extern float fSmallAngleS_FOIslandActivationListener;

void init_Movement_Constants_fSmallAngleS_FOIslandActivationListener()
{
    fSmallAngleS_FOIslandActivationListener = DEG_1_FOIslandActivationListener;
}

// @f4 0x1429d9370  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FOIslandActivationListener {
extern float DEG_1_FOIslandActivationListener;
extern float fSmallAngleSpeedS_FOIslandActivationListener;

void init_Movement_Constants_fSmallAngleSpeedS_FOIslandActivationListener()
{
    fSmallAngleSpeedS_FOIslandActivationListener = DEG_1_FOIslandActivationListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FOIslandActivationListener

// @f4 0x1429d9390  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_FOIslandActivationListener;
extern float vBS2HkScaleSC_FOIslandActivationListener;
extern float vBS2HkScaleSC_m128_f32_1_FOIslandActivationListener;
extern float vBS2HkScaleSC_m128_f32_2_FOIslandActivationListener;

void init_bhkConvert_vBS2HkScaleSC_FOIslandActivationListener()
{
	vBS2HkScaleSC_FOIslandActivationListener = fBS2HkScaleSC_FOIslandActivationListener;
	vBS2HkScaleSC_m128_f32_1_FOIslandActivationListener = fBS2HkScaleSC_FOIslandActivationListener;
	vBS2HkScaleSC_m128_f32_2_FOIslandActivationListener = fBS2HkScaleSC_FOIslandActivationListener;
}

// @f4 0x1429d93c0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_FOIslandActivationListener {
extern float fHk2BSScaleSC_FOIslandActivationListener;
extern float vHk2BSScaleSC_FOIslandActivationListener;
extern float vHk2BSScaleSC_m128_f32_1_FOIslandActivationListener;
extern float vHk2BSScaleSC_m128_f32_2_FOIslandActivationListener;

void init_bhkConvert_vHk2BSScaleSC_FOIslandActivationListener()
{
	vHk2BSScaleSC_FOIslandActivationListener = fHk2BSScaleSC_FOIslandActivationListener;
	vHk2BSScaleSC_m128_f32_1_FOIslandActivationListener = fHk2BSScaleSC_FOIslandActivationListener;
	vHk2BSScaleSC_m128_f32_2_FOIslandActivationListener = fHk2BSScaleSC_FOIslandActivationListener;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_FOIslandActivationListener

// @f4 0x142b70190
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142b701f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FOIslandActivationListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FOIslandActivationListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FOIslandActivationListener

// @f4 0x142b70200
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_FOIslandActivationListener()
{
}

// @f4 0x142b70210
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FOIslandActivationListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FOIslandActivationListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FOIslandActivationListener

// @f4 0x142b70220
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FOIslandActivationListener()
{
}

// @f4 0x142b70230
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_FOIslandActivationListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_FOIslandActivationListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_FOIslandActivationListener

// @f4 0x142b70240
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FOIslandActivationListener()
{
}
