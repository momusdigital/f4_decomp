// Functions of game/magic/ModelReferenceEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSAnimationGraphManager.h"
#include "types/NiNode.h"
#include "types/SimpleAnimationGraphManagerHolder.h"

// @f4 0x140c74a20  game/magic/ModelReferenceEffect.cpp:90
namespace ns_ModelReferenceEffect_dtor {



class BGSArtObjectCloneTask
{
public:
    virtual ~BGSArtObjectCloneTask();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            delete this;
    }

    char taskState[0x28];
    volatile long m_uiRefCount;
};

class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;
};

namespace BSAttachTechniques {

class AttachTechniqueInput
{
public:
    virtual ~AttachTechniqueInput();

    char inputState[0x18];
};

}

class __declspec(novtable) RefAttachTechniqueInput : public BSAttachTechniques::AttachTechniqueInput
{
public:
    virtual ~RefAttachTechniqueInput() {}

    char refInputState[0x20];
    BSFixedString BoneName;
};

class ReferenceEffect
{
public:
    virtual ~ReferenceEffect();
    virtual void EffectVirtual01();
    virtual void EffectVirtual02();
    virtual void Detach();

    char effectState[0x40];
};



template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class BGSArtObject;

class ModelReferenceEffect : public ReferenceEffect,
                             public SimpleAnimationGraphManagerHolder,
                             public BSTEventSink<BSAnimationGraphEvent>
{
public:
    virtual ~ModelReferenceEffect();

    RefAttachTechniqueInput HitEffectArtData;
    void* LoadedDataSubBuffer;
    BGSArtObject* pArtObject;
    NiPointer<BGSArtObjectCloneTask> spCloneTask;
    NiPointer<NiAVObject> spArtObject3D;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x140c74a20
ModelReferenceEffect::~ModelReferenceEffect()
{
    ReferenceEffect::Detach();
}
}   // namespace ns_ModelReferenceEffect_dtor

// @f4 0x140c74af0  game/magic/ModelReferenceEffect.cpp:97
namespace ns_ModelReferenceEffect_Init {
class BGSArtObject;

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(NiPointer&& other) {
        if (this != &other) {
            if (m_pObject) {
                m_pObject->DecRefCount();
            }
            m_pObject = other.m_pObject;
            other.m_pObject = 0;
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    Handle m_handle;
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};


class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    TESFileArray* sourceFiles; // +0x08
    uint32_t formFlags; // +0x10
    uint32_t formID;    // +0x14
    uint16_t inGameFormFlags; // +0x18
    uint8_t formType;   // +0x1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual NiAVObject* Get3D() const;
    virtual void VirtualSlot141();
    virtual bool IsUsingFirstPerson3D();
};

class ReferenceEffectController {
public:
    virtual ~ReferenceEffectController();
    virtual void HandleEvent(const void* eventName);
    virtual float GetElapsedTime();
    virtual float GetScale();
    virtual void SwitchAttachedRoot(NiAVObject* root, NiAVObject* attachRoot);
    virtual const void* GetSourcePosition();
    virtual bool GetUseSourcePosition();
    virtual bool GetNoInitialFlare();
    virtual bool GetEffectPersists();
};

class BGSArtObjectCloneTask {
public:
    static void Create(NiPointer<BGSArtObjectCloneTask>& task, BGSArtObject* artObject);
    void IncRefCount();
    void DecRefCount();

    // Flags word at +0xC8.
    uint32_t& GetFlags() { return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0xC8); }
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

class TESObjectCELL;
class ReferenceEffect {
public:
    virtual ~ReferenceEffect();
    NiPointer<TESObjectREFR> GetTargetReference() {
        NiPointer<TESObjectREFR> target;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, target);
        return target;
    }
    virtual bool Init() {
        if (pController) {
            fAge = pController->GetElapsedTime();
            bFinished = !pController->GetEffectPersists();
        }
        return false;
    }

    uint32_t m_uiRefCount;                  // +0x08
    void* unk10;                            // +0x10
    TESObjectCELL* pCell;                            // +0x18
    float fAge;                             // +0x20
    float fLifetime;                        // +0x24
    void* unk28;                            // +0x28
    ReferenceEffectController* pController; // +0x30
    BSPointerHandle<TESObjectREFR> hTarget; // +0x38
    uint32_t hAimAtTarget_iBits;                         // +0x3C
    bool bFinished;                         // +0x40
};

class SimpleAnimationGraphManagerLoadingTask;

class TESRace;
class bhkWorld;
struct RefAttachTechniqueInput {
    const void* const* vtable; // +0x00
    NiNode* spRoot_m_pObject;
    NiAVObject* spAttaching_m_pObject;
    void* unk18;
    TESObjectREFR* pObject;
    TESRace* pRace;
    bhkWorld* pHavokWorld;
    void* unk38;
    void* TechniqueSuffix_pData;
};

class ModelReferenceEffect : public ReferenceEffect {
public:
    virtual bool Init();

protected:
    bool CheckArtReady();

public:
    SimpleAnimationGraphManagerHolder animationGraphHolder; // +0x48
    const void* const* eventSinkVtable;      // +0x60
    RefAttachTechniqueInput HitEffectArtData;  // +0x68
    void* LoadedDataSubBuffer;                 // +0xB0
    BGSArtObject* pArtObject;                  // +0xB8
    NiPointer<BGSArtObjectCloneTask> spCloneTask; // +0xC0
    NiAVObject* spArtObject3D;                 // +0xC8
    uint32_t uiFlags;                          // +0xD0
};

// Starts the art object's clone task once the target's 3D is loaded, tracking whether the player is in first person.
bool ModelReferenceEffect::Init() // src: PC_PDB_2019 0x140c74af0
{
    bool result = false;
    ReferenceEffect::Init();
    NiPointer<TESObjectREFR> sptarget;
    sptarget = GetTargetReference();
    if (sptarget) {
        if (sptarget->Get3D()) {
            if (sptarget == TESObjectREFR_pPlayerRefr) {
                if (sptarget->IsUsingFirstPerson3D()) {
                    uiFlags |= 2;
                } else {
                    uiFlags &= ~2u;
                }
            }
            if (pArtObject) {
                BGSArtObjectCloneTask::Create(spCloneTask, pArtObject);
                if (spCloneTask) {
                    spCloneTask->GetFlags() |= 1;
                }
                CheckArtReady();
                result = true;
            }
        }
    }
    return result;
}
}   // namespace ns_ModelReferenceEffect_Init

// @f4 0x140c75940  game/magic/ModelReferenceEffect.cpp:599
namespace ns_ModelReferenceEffect_LoadGame {
class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    bool LoadFormID(unsigned int& aiFormID);
    template <class T> bool LoadFormID(T*& form);
    template <class T> void LoadData(T* value, unsigned int size);
};
class TESForm;
class BGSArtObject;
extern void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer*, void*, unsigned int, unsigned int);
template <class T> inline void BGSLoadGameBuffer::LoadData(T* value, unsigned int size) {
    BGSLoadGameBuffer_LoadDataEndian(this, value, size, sizeof(T));
}
class BGSLoadGameSubBuffer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    char subBufferData[8];
};

class TESForm {
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(unsigned int aiSearchID);
};
template <class T> inline bool BGSLoadGameBuffer::LoadFormID(T*& form) {
    unsigned int id = 0;
    bool result = LoadFormID(id);
    form = dynamic_cast<T*>(TESForm::GetFormByNumericID(id));
    return result;
}
class TESModel {
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual const char* GetModel();
};
class BGSArtObject : public TESForm {
public:
    char pad_0008[0x88 - 0x8];
    TESModel model;   // 0x88
};

class ReferenceEffectController {
public:
    virtual ~ReferenceEffectController();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual BGSArtObject* unresolved_vfunc_12();
};
class ReferenceEffect {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    char pad_0008[0x30 - 0x8];
    ReferenceEffectController* pController;   // 0x30
    char pad_0038[0x48 - 0x38];
};

struct ModelEntry {
    char entryState[0x20];
    void* model;
};
struct ModelQueue {
    unsigned lock;
    ModelEntry *head, **tail;
};
extern void BSResource_EntryQueue_Push_NiNode(void*, void*);
struct ReleaseQueue {
    ModelQueue buckets[512];
    volatile unsigned step;
    void PushAbsolute(ModelEntry* entry, unsigned n) {
        BSResource_EntryQueue_Push_NiNode(&buckets[n % 512], entry);
    }
    void Push(ModelEntry* entry, unsigned delay) {
        PushAbsolute(entry, step + delay);
    }
};
struct ModelDatabase {
    char cacheAndStreamer[0x88700];
    ReleaseQueue queue;
};
extern ModelDatabase* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void*);

struct ModelHandle {
    ModelEntry* entry;
    ModelHandle() : entry(0) {}
    ~ModelHandle() {
        ModelEntry* current = entry;
        if (current) {
            ModelDatabase* db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(current))
                db->queue.Push(current, 511);
        }
    }
};
struct ModelArgs {
    unsigned lod, priority;
    unsigned char useLOD : 1, forceLoad : 1, loadTextures : 1, loadCollision : 1,
        background : 1, postProcess : 1;
    ModelArgs() : lod(0), priority(0) {
        useLOD = 1;
        forceLoad = 0;
        loadTextures = 1;
        loadCollision = 1;
        background = 0;
        postProcess = 1;
    }
};
extern int BSModelDB_Request(const char* apNameText, void* arResult, void* arArgs, unsigned int auiPriority);

class ModelReferenceEffect : public ReferenceEffect {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    char pad_0048[0xb0 - 0x48];
    BGSLoadGameSubBuffer LoadedDataSubBuffer;   // 0xb0
    BGSArtObject* pArtObject;   // 0xb8
    char pad_00c0[0xd0 - 0xc0];
    unsigned int uiFlags;   // 0xd0
    char pad_00d4[4];
};

// src: PC_PDB_2019 0x140c75940
void ModelReferenceEffect::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) {
    ReferenceEffect::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadFormID(pArtObject);
    LoadedDataSubBuffer.LoadGame(apLoadGameBuffer);
    if (pController) {
        BGSArtObject* pArt = pController->unresolved_vfunc_12();
        if (pArt && pArt->model.GetModel()) {
            ModelHandle handle;
            ModelArgs args;
            BSModelDB_Request(pArt->model.GetModel(), &handle, &args, 1);
        }
    }
    apLoadGameBuffer->LoadData(&uiFlags, 4);
}
}   // namespace ns_ModelReferenceEffect_LoadGame

// @f4 0x140c75c20  game/magic/ModelReferenceEffect.cpp:386
namespace ns_ModelReferenceEffect_AttachHitEffectArt {

class NiNode;
class TESRace;
class bhkWorld;
class BGSArtObject;
class BGSArtObjectCloneTask;
class TESObjectCELL;
class Actor;

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer(T* pObject = 0) : m_pObject(pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs) {
        if (m_pObject != rhs.m_pObject) {
            T* pOld = m_pObject;
            if (rhs.m_pObject) {
                rhs.m_pObject->IncRefCount();
            }
            m_pObject = rhs.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

class NiObject : public NiRefObject {
public:
    virtual void* GetRTTI() const;          // +0x10 (slot 2)
    virtual void* IsNode_pad();             // +0x18 (slot 3)
    virtual NiNode* IsNode();       // +0x20 (slot 4)
};

class NiObjectNET : public NiObject {
public:
    unsigned char pad_0010[0x18];
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* pParent;                        // +0x28
};

class NiNode : public NiAVObject {
public:
};

class BSXFlags {
public:
    unsigned char pad_0000[0x18];
    int m_uiFlags;                          // +0x18

    static BSXFlags* Find(NiObjectNET* pObject);
};

class bhkWorld {
public:
    static bool EnableCollision(NiAVObject* pObject, bool bEnable, bool bRecurse, bool bUpdate);
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class CFilter {
public:
    CFilter() : uiFilter(0) {}
    union {
        uint32_t uiFilter;
        struct {
            uint16_t usLayer;
            uint16_t usSystemGroup;
        };
    };
};

struct LOADED_REF_DATA {
    unsigned char pad_0000[0x20];
    uint16_t usFlags;                       // +0x20
};

class TESObjectREFR {
public:
    virtual void v0(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void v5(); virtual void v6(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void v50(); virtual void v51();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void v76(); virtual void v77(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void v112(); virtual void v113(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void v139();
    virtual void v140(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel(); virtual void GetVisualsRace(); virtual void GetPhysicsTransform(); virtual void GetBoundMin();
    virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides(); virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation();
    virtual void Update3D(); // slot 160 (+0x500)
    virtual void v161(); virtual void v162(); virtual void GetCurrentBiped(); virtual void SetBiped();
    virtual void AttachWeapon(); virtual void RemoveWeapon(); virtual void CreateInventoryList(); virtual void DestroyInventoryList();
    virtual void SetRunsInLow(); virtual void SetObjectReference(); virtual void MoveHavok(); virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta(); virtual void SetActionComplete(); virtual void SetMovementComplete(); virtual void Disable();
    virtual void ResetInventory();
    virtual NiAVObject* Get3D(); // slot 178 (+0x590)

    void AddLight();

    unsigned char pad_0008[0xb0];
    TESObjectCELL* pParentCell;             // +0xb8
    unsigned char pad_00c0[0x30];
    LOADED_REF_DATA* pLoadedData;           // +0xf0
    unsigned char pad_00f8[0x18];
};

class Actor : public TESObjectREFR {
public:
    CFilter GetCollisionFilter() const;

    unsigned char pad_0110[0x308];
    TESRace* pRace;                         // +0x418
};

class ReferenceEffectController {
public:
    virtual void v0(); virtual void HandleEvent(); virtual void GetElapsedTime(); virtual void GetScale();
    virtual void SwitchAttachedRoot(); virtual void GetSourcePosition(); virtual void GetUseSourcePosition(); virtual void GetNoInitialFlare();
    virtual void GetEffectPersists(); virtual void GetGoryVisuals(); virtual void RemoveHitEffect(); virtual void GetTargetReference();
    virtual void GetHitEffectArt(); virtual void GetHitEffectShader(); virtual void GetManagerHandlesSaveLoad();
    virtual NiAVObject* GetAttachRoot();    // slot 15 (+0x78)
};

class ReferenceEffect {
public:
    Actor* GetTargetActor();

    unsigned char pad_0000[0x30];
    ReferenceEffectController* pController; // +0x30
    unsigned char pad_0038[0x10];           // total 0x48
};

struct RefAttachTechniqueInput {
    void* pVftable;                         // +0x00 (0x68)
    NiPointer<NiNode> spAttachRoot;         // +0x08 (0x70)
    NiPointer<NiNode> spAttachedObject;     // +0x10 (0x78)
    unsigned char pad_0018[0x10];           // +0x18 (0x80..0x90)
    TESRace* pRace;                         // +0x28 (0x90)
    bhkWorld* pHavokWorld;                  // +0x30 (0x98)
    uint32_t uiCollisionGroup;              // +0x38 (0xa0)
    unsigned char pad_003c[0xc];            // total 0x48 (0x68..0xb0)
};

class BGSAttachTechniques {
public:
    static bool AttachItem(RefAttachTechniqueInput& rInput);
};

class ModelReferenceEffect : public ReferenceEffect {
protected:
    bool AttachHitEffectArt();

    unsigned char pad_0048[0x20];           // SimpleAnimationGraphManagerHolder + BSTEventSink (0x48..0x68)
    RefAttachTechniqueInput HitEffectArtData; // +0x68
    unsigned char pad_00b0[0x18];           // LoadedDataSubBuffer, pArtObject, spCloneTask
    NiPointer<NiAVObject> spArtObject3D;    // +0xc8
    unsigned int uiFlags;                   // +0xd0
};

// src: PC_PDB_2019 0x140c75c20
bool ModelReferenceEffect::AttachHitEffectArt() {
    // Q14: separate actor and result aggregates preserve register allocation at GetAttachRoot.
    struct ActorValue { Actor* value; };
    ActorValue actor;
    actor.value = GetTargetActor();
    NiAVObject* pAttachRoot = 0;
    if (pController) {
        pAttachRoot = pController->GetAttachRoot();
    }
    if (!pAttachRoot && actor.value) {
        pAttachRoot = actor.value->Get3D();
    }
    if (!pAttachRoot) {
        return false;
    }

    HitEffectArtData.pRace = actor.value ? actor.value->pRace : 0;
    NiNode* pChild = spArtObject3D->IsNode();
    if (pChild) {
        pChild->IncRefCount();
    }
    NiNode* pOldChild = HitEffectArtData.spAttachedObject.m_pObject;
    if (pOldChild != pChild) {
        if (pChild) {
            pChild->IncRefCount();
        }
        HitEffectArtData.spAttachedObject.m_pObject = pChild;
        if (pOldChild) {
            pOldChild->DecRefCount();
        }
    }
    if (pChild) {
        pChild->DecRefCount();
    }

    NiNode* pTargetNode = pAttachRoot->IsNode();
    if (!pTargetNode) {
        pTargetNode = pAttachRoot->pParent;
    }
    HitEffectArtData.spAttachRoot = NiPointer<NiNode>(pTargetNode);

    HitEffectArtData.pHavokWorld = (actor.value && actor.value->pParentCell) ? actor.value->pParentCell->GetHavokWorld() : 0;
    if (actor.value) {
        HitEffectArtData.uiCollisionGroup = actor.value->GetCollisionFilter().usSystemGroup;
    }

    // Q14: retain the attachment result through collision and lighting updates.
    struct ResultValue { bool value; };
    ResultValue attached;
    attached.value = BGSAttachTechniques::AttachItem(HitEffectArtData);
    if (HitEffectArtData.pHavokWorld) {
        bhkWorld::EnableCollision(HitEffectArtData.spAttachedObject, true, true, false);
    }

    if (!actor.value) {
        return attached.value;
    }
    {
        actor.value->Update3D();
        if (spArtObject3D) {
            BSXFlags* pFlags = BSXFlags::Find(spArtObject3D);
            if (pFlags ? (pFlags->m_uiFlags & 0x800) : 0) {
                if (actor.value->pLoadedData) {
                    actor.value->pLoadedData->usFlags |= 0x4000;
                }
                actor.value->AddLight();
            }
        }
    }

    return attached.value;
}

}   // namespace ns_ModelReferenceEffect_AttachHitEffectArt

// @f4 0x140c76300  game/magic/ModelReferenceEffect.cpp:639
namespace ns_ModelReferenceEffect_CreateAnimationChannels {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};


class TESForm {
public:
    enum FormType { kActor = 0x41 };
    uint8_t GetFormType() const { return formType; }

protected:
    virtual ~TESForm();

private:
    uint8_t precedingFields[0x12];
    uint8_t formType;
    uint8_t followingFields[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

extern "C" __declspec(thread) int etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(int context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

private:
    int previous;
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState
extern "C" void MemoryManager_UpdateInitState(char* manager, unsigned int* state);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

private:
    const char* data;
};

extern "C" BSFixedString FixedStrings_strWardStrengthC;

struct BSIntrusiveRefCounted {
protected:
    BSIntrusiveRefCounted() : refCount(0) {}

private:
    uint32_t refCount;
};

class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    virtual ~BSAnimationGraphChannel();

    static void* operator new(size_t size)
    {
        return GetMemoryManager().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        GetMemoryManager().Deallocate(memory, false);
    }

protected:
    explicit BSAnimationGraphChannel(const BSFixedString& channelName)
        : name(channelName), valueBits(0) {}

private:
    BSFixedString name;

protected:
    union {
        uint32_t valueBits;
        float floatValue;
    };
};

template <class Object, class Value>
class ActorWardHealthChannel {
protected:
    Object* object;
};

template <class Object, class Value, template <class, class> class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel, private Channel<Object, Value> {
public:
    BSTAnimationGraphDataChannel(const BSFixedString& name, Object* target, const Value& initialValue)
        : BSAnimationGraphChannel(name)
    {
        this->object = target;
        floatValue = initialValue;
    }

    virtual ~BSTAnimationGraphDataChannel();
};

typedef BSTAnimationGraphDataChannel<Actor, float, ActorWardHealthChannel> WardHealthChannel;
static_assert(sizeof(WardHealthChannel) == 0x28, "Ward health channel layout");

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* object;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U>
    uint32_t Add(U value);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class ReferenceEffect {
public:
    virtual ~ReferenceEffect();

protected:
    uint8_t precedingFields[0x30];
    BSPointerHandle<TESObjectREFR> hTarget;
    uint8_t followingFields[0xc];
};

class SimpleAnimationGraphManagerHolder {
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel>>& arChannelA);
    uint8_t holderData[0x10];
};

class ModelReferenceEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder {
    bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel>>& arChannelA) override;
};

// src: PC_PDB_2019 0x140c76300
bool ModelReferenceEffect::CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel>>& arChannelA)
{
    MemoryContextScope context(0x5c);
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);

    if (TESObjectREFR* target = sptarget.get()) {
        Actor* actor = target->GetFormType() == TESForm::kActor ? static_cast<Actor*>(target) : nullptr;
        if (actor)
            arChannelA.Add(new WardHealthChannel(FixedStrings_strWardStrengthC, actor, 0.0f));
    }
    return true;
}
}   // namespace ns_ModelReferenceEffect_CreateAnimationChannels
