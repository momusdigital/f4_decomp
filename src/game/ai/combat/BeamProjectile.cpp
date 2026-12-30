// Functions of game/ai/combat/BeamProjectile in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "BSTArray.h"
#include "NiAVObject.h"
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include <cstdint>
#include <BSTArray.h>
#include <cstdlib>
#include <cstring>
#include "shared/BSTArrayIterator.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/SharedObject.h"
#include "NiObjectNET.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "NiTransform.h"
#include "Setting.h"
#include "types/NiRTTI.h"
#include "types/NiTimeController.h"
#include "types/NiNode.h"
#include "types/BeamProjectile.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "types/bhkNPCollisionObject.h"
#include "TESObjectREFR.h"
#include "types/ActorCause.h"
#include "types/EffectSetting.h"
#include "shared/QueuedFile.h"
#include "types/BSMagicShaderParticles.h"
#include "TESForm.h"
#include "types/CombatController.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/BSVisit.h"

// @f4 0x140fa4180  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BeamProjectile_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BeamProjectile_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BeamProjectile_lambda_3917b636_operator_call

// @f4 0x140fa41d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BeamProjectile_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BeamProjectile_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BeamProjectile_lambda_4b841932_operator_call

// @f4 0x140fa4e60  game/ai/combat/BeamProjectile.cpp:573
bool BeamProjectile_GetCastResultValid(const void* self)
{
    return *reinterpret_cast<const uint64_t*>(static_cast<const unsigned char*>(self) + 0x370) != 0xffffffffffffffffULL;
}

// @f4 0x140fa4e80  game/ai/combat/BeamProjectile.cpp:478
namespace ns_BeamProjectile_ProcessEvent {
extern "C" float BeamProjectile_FindBeamLength(void* self, void* arg);
extern "C" void ScaleBeamUtil_ScaleYRotation(void* self, float value);


extern "C" int BeamProjectile_ProcessEvent(BeamProjectile* self)
{
    BeamProjectile* obj = reinterpret_cast<BeamProjectile*>(reinterpret_cast<uint8_t*>(self) - 0x270);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void* (__fastcall *Fn460)(void*);
    void* result = reinterpret_cast<Fn460>(vtable[0x460 / 8])(obj);
    float f = BeamProjectile_FindBeamLength(obj, result);
    if (f > 0.0f && result != nullptr) {
        float value = obj->fRange / f;
        ScaleBeamUtil_ScaleYRotation(result, value);
    }
    return Continue;
}
}   // namespace ns_BeamProjectile_ProcessEvent

// @f4 0x140fa4ee0  game/ai/combat/BeamProjectile.cpp:88
namespace ns_BeamProjectile_IsBeamProjectile {
class BeamProjectile;

bool BeamProjectile_IsBeamProjectile(const BeamProjectile*)
{
    return true;
}
}   // namespace ns_BeamProjectile_IsBeamProjectile

// @f4 0x140fa4ef0  game/ai/combat/BeamProjectile.cpp:77
namespace ns_BeamProjectile_InitializeImpl {
// Stand-in for the projectile base returned by GetProjectileBase.
struct ProjectileBase
{
    char unk00[0xc0];
    unsigned int iFlags; // Data.iFlags // src: PDB 1.10.155
};

// Stand-in for BeamProjectile; only the flag field this function touches.
struct BeamProjectile
{
    char unk00[0x260];
    unsigned __int64 uiFlags; // src: PDB 1.10.155

    char InitializeImpl(); // src: PDB 1.10.155
};

ProjectileBase* Projectile_GetProjectileBase(BeamProjectile* projectile);

char BeamProjectile::InitializeImpl()
{
    this->uiFlags |= 0x2009u;

    ProjectileBase* base = Projectile_GetProjectileBase(this);
    unsigned char invertedFlag = (unsigned char)~(base->iFlags >> 12);
    if ((invertedFlag & 1) != 0)
        this->uiFlags |= 0x20u;
    else
        this->uiFlags &= ~0x20uLL;

    unsigned __int64 uiFlags = this->uiFlags;
    char result = (char)((unsigned char)uiFlags >> 4);
    if ((result & 1) == 0)
        this->uiFlags = uiFlags | 2;
    return result;
}
}   // namespace ns_BeamProjectile_InitializeImpl

// @f4 0x140fa4f60  game/ai/combat/BeamProjectile.cpp:579
namespace ns_BeamProjectile_Relaunch {
// An object with a byte flag at +0x37e.  src: reasoned name
struct BeamProjectile {
    char unknown000[0x37e];
    uint8_t bDealtDamage;

    void BeamProjectile_Relaunch();
};

void Projectile_Relaunch(BeamProjectile* object);

// Runs the shared step, then sets the flag to 0.
void BeamProjectile::BeamProjectile_Relaunch()
{
    Projectile_Relaunch(this);
    bDealtDamage = 0;
}
}   // namespace ns_BeamProjectile_Relaunch

// @f4 0x140fa4f90  game/ai/combat/BeamProjectile.cpp:121
namespace ns_BeamProjectile_PostLoad3D {
// src: RTTI (BeamProjectile vtable, slot 206)
class BeamProjectile
{
public:
    void CullModel(NiAVObject* model);
};

// src: reasoned name. Hides the given 3D model by app-culling it.
void BeamProjectile::CullModel(NiAVObject* ap3D)
{
    if (ap3D)
        ap3D->SetAppCulled(true);
}
}   // namespace ns_BeamProjectile_PostLoad3D

// @f4 0x140fa4fb0  game/ai/combat/BeamProjectile.cpp:129
namespace ns_BeamProjectile_Handle3DLoaded {
class BeamProjectile;
struct Local8;

class BeamProjectile
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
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
	virtual void V50();
	virtual void V51();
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
	virtual void V76();
	virtual void V77();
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
	virtual void V112();
	virtual void V113();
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
	virtual void V139();
	virtual unsigned __int64 V140();
};

struct Local8
{
	BeamProjectile* p0;
};

void BSVisit_TraverseScenegraphNodes_RegisterProceduralGeomFunctor(unsigned __int64, void*);

void BeamProjectile_Handle3DLoaded(BeamProjectile* apThis)
{
	Local8 kLocal8;
	unsigned __int64 r0 = apThis->V140();
	kLocal8.p0 = apThis;
	BSVisit_TraverseScenegraphNodes_RegisterProceduralGeomFunctor(r0, &kLocal8);
}
}   // namespace ns_BeamProjectile_Handle3DLoaded

// @f4 0x140fa5210  game/ai/combat/BeamProjectile.cpp:141
extern "C" void BSVisit_TraverseScenegraphNodes_lambda_bd5d6023(void* self, void* arg);
extern "C" void Projectile_Set3D(void* self, void* arg, uint8_t flag);

extern "C" void BeamProjectile_Set3D(void* self, void* arg, uint8_t flag)
{
    void* result = reinterpret_cast<void*(*)(void*)>((*reinterpret_cast<void***>(self))[0x460 / 8])(self);
    if (result != nullptr && result != arg) {
        void* local = self;
        BSVisit_TraverseScenegraphNodes_lambda_bd5d6023(result, &local);
    }
    Projectile_Set3D(self, arg, flag);
}

// @f4 0x140fa55a0  game/ai/combat/BeamProjectile.cpp:93
namespace ns_BeamProjectile_GetKillOnCollision {
class BeamProjectile;

bool BeamProjectile_GetKillOnCollision(const BeamProjectile*)
{
    return false;
}
}   // namespace ns_BeamProjectile_GetKillOnCollision

// @f4 0x140fa55b0  game/ai/combat/BeamProjectile.cpp:415
namespace ns_BeamProjectile_AddImpact {
struct ImpactCreation;
struct Object2;
struct BeamProjectile;

struct ImpactCreation
{
    float ContactPoint_x;
    float ContactPoint_y;
    float ContactPoint_z;
    uint8_t padc[0x14];
    void* pCollidee;
    int CollisionFilter;
    int CollisionBodyId;
    uint8_t pad30[0x5];
    unsigned char bBackface;
};

struct Object2
{
    uint8_t pad0[0xc0];
    unsigned int mc0;
};

struct BeamProjectile
{
    uint8_t pad0[0x110];
    void* ImpactsA_pBuffer;
    uint8_t pad118[0x8];
    int ImpactsA_iSize;
    uint8_t pad124[0x154];
    unsigned char m278;
    uint8_t pad279[0x105];
    unsigned char bDealtDamage;
};

struct StackObj20
{
    void* m0;
    float m8;
    float mc;
    float m10;
};

extern "C" int BSUntypedPointerHandle_21_5_hNull;
extern "C" void BSTEventSource_BeamProjectileImpactEvent_Notify(void*, void*);
extern "C" void Projectile_ImpactData_dtor(void*);
extern "C" Object2* Projectile_GetProjectileBase(void*);
extern "C" unsigned char Projectile_IsValidImpact(void*, int, void*, int);
extern "C" int Projectile_AddImpact(void*, ImpactCreation*);
extern "C" void Projectile_CheckExplosion(void*, float);

unsigned int BeamProjectile_AddImpact(BeamProjectile* apArg1, ImpactCreation* arCData)
{
    StackObj20 tmp;
    auto t1 = arCData->CollisionFilter;
    unsigned char result = Projectile_IsValidImpact(arCData->pCollidee, t1, apArg1, arCData->CollisionBodyId);
    if (result != 0)
    {
        Object2* result2 = Projectile_GetProjectileBase(apArg1);
        unsigned char flag = (unsigned char)(result2->mc0 >> 0xc);
        void* value10 = apArg1->ImpactsA_pBuffer;
        if ((1 & flag) != 0 && apArg1->ImpactsA_pBuffer != 0)
        {
            void* value9 = apArg1->ImpactsA_pBuffer;
            if (apArg1->ImpactsA_iSize != 0)
            {
                int value3 = apArg1->ImpactsA_iSize;
                void* value5 = apArg1->ImpactsA_pBuffer;
                void* cur = value5;
                unsigned __int64 cur2 = (unsigned int)value3;
                do
                {
                    Projectile_ImpactData_dtor(cur);
                    cur = (uint8_t*)cur + 0x60;
                    cur2 = cur2 - 1;
                } while ((cur2) != 0);
                value9 = cur;
            }
            apArg1->ImpactsA_iSize = 0;
            value10 = value9;
        }
        float value11 = arCData->ContactPoint_x;
        float value12 = arCData->ContactPoint_y;
        tmp.m0 = apArg1;
        tmp.m8 = value11;
        float value13 = arCData->ContactPoint_z;
        tmp.mc = value12;
        tmp.m10 = value13;
        BSTEventSource_BeamProjectileImpactEvent_Notify(&apArg1->m278, &tmp);
        int rv = Projectile_AddImpact(apArg1, arCData);
        unsigned int result5 = (unsigned int)rv;
        if (rv != -1 && arCData->bBackface == 0)
        {
            Projectile_CheckExplosion(apArg1, 0.0f);
        }
        Object2* result7 = Projectile_GetProjectileBase(apArg1);
        unsigned char flag2 = (unsigned char)(result7->mc0 >> 0xc);
        if ((flag2 & 1) != 0 && result5 != (unsigned int)-1)
        {
            if (apArg1->bDealtDamage != 0)
            {
                (*(int*)((uint8_t*)apArg1->ImpactsA_pBuffer + ((uint64_t)result5 * 3) * 32 + 0x20)) = BSUntypedPointerHandle_21_5_hNull;
            }
            (&apArg1->bDealtDamage)[0] = 1;
        }
        return result5;
    }
    return (unsigned int)-1;
}
}   // namespace ns_BeamProjectile_AddImpact

// @f4 0x140fa5700  game/ai/combat/BeamProjectile.cpp:521
namespace ns_BeamProjectile_ShouldUseDesiredTarget {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct BeamShooterReference {
    uint8_t unk00[0x20];
    NiRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference: releasing it drops the handle reference count)
struct BeamShooterPointer {
    BeamShooterReference* object;

    BeamShooterPointer() : object(0) {}
    ~BeamShooterPointer()
    {
        if (object) {
            NiRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

// src: modding community (ObjectRefHandle: a 32-bit handle to a reference)
struct BeamRefHandle {
    uint32_t value;

    BeamRefHandle(const BeamRefHandle& other) : value(other.value) {}
};

extern BeamShooterReference* TESObjectREFR_pPlayerRefr;  // the player's reference

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BeamRefHandle& handle, BeamShooterPointer& reference) throw();  // LookupREFRByHandle

// src: reasoned layout from this function: a global holding two projectiles while its mode (+0x40) is 1
struct BeamProjectileTracker {
    uint8_t unk00[0x40];
    int mode;           // 40
    uint8_t unk44[0x14];
    void* projectileA;  // 58
    void* projectileB;  // 60
};

extern BeamProjectileTracker* BSTSingletonSDMBase_pinstanceS_VATS;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;  // the null reference handle

// src: RTTI (.?AVBeamProjectile@@, a Projectile); fields from this function
struct BeamProjectile {
    uint8_t unk000[0x1a8];
    BeamRefHandle hShooter;    // 1A8
    uint32_t hDesiredTarget;          // 1AC (a second handle)
    uint8_t unk1B0[0x260 - 0x1b0];
    uint64_t uiFlags;        // 260

    bool IsFlag29() const
    {
        return (uiFlags >> 29) & 1;
    }
};

// src: RTTI (slot 233 of BeamProjectile's vtable); the function's name is not known. True when the projectile is
// flagged (bit 29 of +0x260); otherwise when it has a second handle, the tracker holds it (in mode 1) and its shooter
// is the player.
bool BeamProjectile_ShouldUseDesiredTarget(BeamProjectile* projectile)
{
    bool result = projectile->IsFlag29();
    if (!result && projectile->hDesiredTarget != BSUntypedPointerHandle_21_5_hNull) {
        BeamProjectileTracker* tracker = BSTSingletonSDMBase_pinstanceS_VATS;
        if (tracker->mode == 1 && (projectile == tracker->projectileA || projectile == tracker->projectileB)) {
            BeamShooterPointer spshooter;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(BeamRefHandle(projectile->hShooter), spshooter);
            result = spshooter.object && spshooter.object == TESObjectREFR_pPlayerRefr;
        }
    }
    return result;
}
}   // namespace ns_BeamProjectile_ShouldUseDesiredTarget

// @f4 0x140fa57c0  game/ai/combat/BeamProjectile.cpp:486
void Projectile_SaveGame();

void BeamProjectile_SaveGame(void)
{
    Projectile_SaveGame();
    return;
}

// @f4 0x140fa57d0  game/ai/combat/BeamProjectile.cpp:493
void Projectile_LoadGame();

void BeamProjectile_LoadGame(void)
{
    Projectile_LoadGame();
    return;
}

// @f4 0x140fa57e0  game/ai/combat/BeamProjectile.cpp:500
void Projectile_InitLoadGame();

void BeamProjectile_InitLoadGame(void)
{
    Projectile_InitLoadGame();
    return;
}

// @f4 0x140fa57f0  game/ai/combat/BeamProjectile.cpp:507
void Projectile_FinishLoadGame();

void BeamProjectile_FinishLoadGame(void)
{
    Projectile_FinishLoadGame();
    return;
}

// @f4 0x140fa5800  game/ai/combat/BeamProjectile.cpp:514
void Projectile_Revert();

void BeamProjectile_Revert(void)
{
    Projectile_Revert();
    return;
}

// @f4 0x140fa5810  game/ai/combat/BeamProjectile.cpp:446
namespace ns_BeamProjectile_ScaleBeam3D {
class NiAVObject;
extern "C" float BeamProjectile_FindBeamLength(void* self);
extern "C" void ScaleBeamUtil_ScaleYRotation(void* self, float value);

extern "C" void BeamProjectile_ScaleBeam3D(BeamProjectile* self, NiAVObject* ap3D)
{
    float result = BeamProjectile_FindBeamLength(self);
    if (result > 0.0f && ap3D != nullptr) {
        float value = self->fRange;
        value /= result;
        ScaleBeamUtil_ScaleYRotation(ap3D, value);
    }
}
}   // namespace ns_BeamProjectile_ScaleBeam3D

// @f4 0x140fa5860  game/ai/combat/BeamProjectile.cpp:458
namespace ns_BeamProjectile_FindBeamLength {
extern uint32_t S2_BeamProjectile;
extern void atexit_BeamProjectile_FindBeamLength_stbeamEnd();

void BSFixedString_ctor_char(void*, const char*);
int atexit_atonexit(void (*func)());

class NiAVObject;
extern BSFixedString stbeamEnd;

class BeamProjectileBase
{
public:
    virtual NiAVObject* GetModel();
};

class BeamProjectile : public BeamProjectileBase
{
protected:
    float FindBeamLength(NiAVObject* obj);
private:
    uint8_t pad08[0x370];
public:
    float fBaseModelLength;
};

struct GetModelVTable {
    char pad[0x460];
    NiAVObject* (*pfnGetModel)(BeamProjectile*);
};

struct BSUtilities {
    static NiAVObject* GetObjectByName(NiAVObject* root, const BSFixedString& name, bool arg3, bool arg4);
};

// src: PC_PDB_2019 0x140fa5860
float BeamProjectile::FindBeamLength(NiAVObject* __formal)
{
    float length = fBaseModelLength;
    if (!(length > 0.0f)) {
        if (!(S2_BeamProjectile & 1)) {
            S2_BeamProjectile |= 1;
            BSFixedString_ctor_char(&stbeamEnd, "BeamEnd");
            atexit_atonexit(atexit_BeamProjectile_FindBeamLength_stbeamEnd);
        }
        GetModelVTable* vt = *(GetModelVTable**)this;
        NiAVObject* model = vt->pfnGetModel(this);
        NiAVObject* beamEnd = BSUtilities::GetObjectByName(model, stbeamEnd, true, true);
        if (beamEnd) {
            length = *(float*)((uint8_t*)beamEnd + 0x64);
            fBaseModelLength = length;
        }
    }
    return length;
}
}   // namespace ns_BeamProjectile_FindBeamLength

// @f4 0x140fa5920  game/ai/combat/BeamProjectile.cpp:147
namespace ns_BeamProjectile_lambda_bd5d6023_operator_call {


struct BSProceduralGeomEvent;


class BSProceduralLightningController : public NiTimeController {
public:
    BSTEventSource<BSProceduralGeomEvent> eventSource;
};

struct Pad64 {
    uint64_t u0;
    uint64_t u1;
    uint64_t u2;
    uint64_t u3;
    uint64_t u4;
    uint64_t u5;
    uint64_t u6;
    uint64_t u7;
};

class Projectile {
public:
    virtual ~Projectile();

    Pad64 unk08;
    Pad64 unk48;
    Pad64 unk88;
    Pad64 unkc8;
    Pad64 unk108;
    Pad64 unk148;
    Pad64 unk188;
    Pad64 unk1c8;
    Pad64 unk208;
    uint64_t pAmmoSource;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t uiFlags;
    uint64_t unk268;
};

class BeamProjectile : public Projectile, public BSTEventSink<BSProceduralGeomEvent> {
};

extern const NiRTTI BSProceduralLightningController_ms_RTTI;  // BSProceduralLightningController::Ni_RTTI
BSProceduralLightningController* NiObjectNET_GetController(NiObjectNET* obj, const NiRTTI* rtti);
void BSTEventSource_BSProceduralGeomEvent_UnregisterSink(BSTEventSource<BSProceduralGeomEvent>* source, BSTEventSink<BSProceduralGeomEvent>* sink);

enum BSVisitControl {
    kContinue = 0,
    kStop = 1
};

// Scenegraph visitor that detaches a BeamProjectile event sink from procedural lightning controllers.
struct UnregisterLightningSinkFunctor {
    BeamProjectile* beam;

    BSVisitControl operator()(NiAVObject* obj);
};

// src: reasoned
BSVisitControl UnregisterLightningSinkFunctor::operator()(NiAVObject* obj) {
    BSProceduralLightningController* controller = NiObjectNET_GetController(obj, &BSProceduralLightningController_ms_RTTI);
    if (controller) {
        BSTEventSource_BSProceduralGeomEvent_UnregisterSink(&controller->eventSource, beam);
    }
    return kContinue;
}
}   // namespace ns_BeamProjectile_lambda_bd5d6023_operator_call

// @f4 0x140fa5980  game/ai/combat/BeamProjectile.cpp:162
namespace ns_ScaleBeamUtil_ScaleParticleSystem {
// Gamebryo's run-time type information: a class name and the base class's RTTI.  src: modding community
class NiRTTI {
public:
    const NiRTTI* GetBaseRTTI() const { return pBaseRTTI; }

    const char* pcName;           // 0x00
    const NiRTTI* pBaseRTTI;      // 0x08
};

// src: RTTI; only what this function needs
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;                                                // slot 2

    bool IsKindOf(const NiRTTI* apRTTI) const
    {
        const NiRTTI* pRTTI = GetRTTI();
        while (pRTTI) {
            if (pRTTI == apRTTI)
                return true;
            pRTTI = pRTTI->GetBaseRTTI();
        }
        return false;
    }

    static NiObject* DynamicCast(const NiRTTI* apRTTI, NiObject* apObject)
    {
        return apObject && apObject->IsKindOf(apRTTI) ? apObject : 0;
    }
};

extern NiRTTI NiParticleSystem_ms_RTTI;      // NiParticleSystem::ms_RTTI (reasoned)
extern NiRTTI NiPSysCylinderEmitter_ms_RTTI;      // the RTTI of the modifiers whose size is scaled (reasoned)

// A particle modifier with a size factor at 0x7c (reasoned).
class NiPSysModifier : public NiObject {
public:
    char acUnknown10[0x7c - 0x10];
    float fScale;                 // 0x7c
};

// A Gamebryo pointer list node and list.  src: modding community
struct NiTListItem {
    NiTListItem* pNext;           // 0x00
    NiTListItem* pPrev;           // 0x08
    NiPSysModifier* pElement;     // 0x10
};

class BSGeometry : public NiObject {
public:
    char acUnknown10[0x160 - 0x10];
};

class NiParticleSystem : public BSGeometry {
public:
    unsigned int GetModifierCount() const { return uiModifierCount; }

    // Gamebryo's list walk: the element at the position, and the position moves on.
    typedef void* NiTListIterator;

    NiTListIterator GetHeadPos() const { return pModifierHead; }

    static NiPSysModifier* const& GetNext(NiTListIterator& arPos)
    {
        NiPSysModifier* const& rElement = static_cast<NiTListItem*>(arPos)->pElement;
        arPos = static_cast<NiTListItem*>(arPos)->pNext;
        return rElement;
    }

    NiPSysModifier* GetModifierAt(unsigned int auiIndex) const
    {
        if (auiIndex >= uiModifierCount)
            return 0;
        unsigned int i = 0;
        NiTListIterator kPos = GetHeadPos();
        while (kPos) {
            NiPSysModifier* pModifier = GetNext(kPos);
            if (i++ == auiIndex)
                return pModifier;
        }
        return 0;
    }

    char acUnknown160[0x170 - 0x160];
    NiTListItem* pModifierHead;   // 0x170
    NiTListItem* pModifierTail;   // 0x178
    unsigned int uiModifierCount; // 0x180
};

namespace ScaleBeamUtil {
    void ScaleParticleSystem(BSGeometry& arGeometry, float afScale);
}

// Scales the size of a beam's particles.  src: PC_PDB_2019 0x140fa5980
void ScaleBeamUtil::ScaleParticleSystem(BSGeometry& arGeometry, float afScale)
{
    NiParticleSystem* pSystem = static_cast<NiParticleSystem*>(NiObject::DynamicCast(&NiParticleSystem_ms_RTTI, &arGeometry));
    if (pSystem) {
        for (unsigned int i = 0; i < pSystem->GetModifierCount(); ++i) {
            NiPSysModifier* pModifier = static_cast<NiPSysModifier*>(NiObject::DynamicCast(&NiPSysCylinderEmitter_ms_RTTI, pSystem->GetModifierAt(i)));
            if (pModifier)
                pModifier->fScale *= afScale;
        }
    }
}
}   // namespace ns_ScaleBeamUtil_ScaleParticleSystem

// @f4 0x140fa5c00  game/ai/combat/BeamProjectile.cpp:210
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_ScaleBeamUtil_UpdateBound {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


// src: reasoned layout (NiBound, 0x10 bytes: center and radius; the radius slot also has an int view, as the game
// copies it with an integer load and store)
class NiBound
{
public:
    NiPoint3 m_kCenter;   // 0x0
    union
    {
        float m_fRadius;
        int m_iRadius;
    };                    // 0xc
};


// src: PC_PDB_2019 (BSGeometry; only the model bound is used here)
class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;   // 0x120
};

namespace ScaleBeamUtil
{
    void UpdateBound(BSGeometry& arGeometry, float afScale);
}

// Moves the geometry's model bound into world space (rotation and translation only) and scales its radius for the beam.
// src: PC_PDB_2019 0x140fa5c00
void ScaleBeamUtil::UpdateBound(BSGeometry& arGeometry, float afScale)
{
    arGeometry.m_uFlags |= 0x2000;
    NiBound geomBound(arGeometry.kModelBound);
    geomBound.m_kCenter = arGeometry.m_kWorld.m_Rotate * geomBound.m_kCenter + arGeometry.m_kWorld.m_Translate;
    geomBound.m_fRadius *= afScale;
    // Q14: center and radius assigned one by one (a whole-NiBound assignment moves the x store ahead of y)
    arGeometry.m_kWorldBound.m_kCenter = geomBound.m_kCenter;
    arGeometry.m_kWorldBound.m_fRadius = geomBound.m_fRadius;
}
}   // namespace ns_ScaleBeamUtil_UpdateBound
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x140fa5d10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BeamProjectile_lambda_f53c9304_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BeamProjectile_lambda_f53c9304_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BeamProjectile_lambda_f53c9304_operator_call

// @f4 0x140fa5d90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BeamProjectile_lambda_7c6265b1_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BeamProjectile_lambda_7c6265b1_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BeamProjectile_lambda_7c6265b1_operator_call

// @f4 0x140fa5e20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BeamProjectile_lambda_6882efea_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BeamProjectile_lambda_6882efea_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BeamProjectile_lambda_6882efea_operator_call

// @f4 0x140fa5e40  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BeamProjectile_lambda_6882efea_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140fa5e90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BeamProjectile_lambda_63f82da8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BeamProjectile_lambda_63f82da8_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BeamProjectile_lambda_63f82da8_operator_call

// @f4 0x140fa5ee0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BeamProjectile_lambda_63f82da8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BeamProjectile_lambda_63f82da8_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BeamProjectile_lambda_63f82da8_helper_func_cdecl

// @f4 0x140fa5fb0  bscore/bstarrayalg.h:197
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_BSProceduralGeomEvent_ArrayEqualFunctor(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}

// @f4 0x140fa6000  bscore/bstarrayalg.h:220
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSProceduralGeomEvent(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}

// @f4 0x140fa6050  bscore/bstarrayalg.h:305
struct Entry;

struct EntryArray {
    Entry** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    uint32_t Find(Entry* const& entry) const
    {
        uint32_t found = uint32_t(-1);
        for (uint32_t index = 0; index < count && found == uint32_t(-1); ++index) {
            if (entries[index] == entry)
                found = index;
        }
        return found;
    }

    uint32_t IsInArray_BSProceduralGeomEvent(Entry* const& entry) const;
};

uint32_t EntryArray::IsInArray_BSProceduralGeomEvent(Entry* const& entry) const
{
    return Find(entry) != uint32_t(-1) ? 1 : 0;
}

// @f4 0x140fa60b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSProceduralGeomEvent {
struct BSTEventSinkBSProceduralGeomEvent;  // BSTEventSink<BSProceduralGeomEvent>

// BSTArray<BSTEventSink<BSProceduralGeomEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSProceduralGeomEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSProceduralGeomEventPtrArray& arArray, BSTEventSinkBSProceduralGeomEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSProceduralGeomEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSProceduralGeomEvent

// @f4 0x140fa6110  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_ScaleBeamUtil {
class NiNode;
class BSGeometry;

class NiAVObject
{
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual NiNode* GetAsNiNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* GetAsBSGeometry();
};

class NiNode : public NiAVObject
{
public:
    char pad[0x128 - sizeof(void*)];
    NiAVObject** m_kChildren_data;      // 0x128
    unsigned short m_kChildren_size;    // 0x130
    unsigned short m_kChildren_count;   // 0x132
};

class BSGeometry : public NiAVObject
{
public:
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void* IsParticlesGeom();
};

namespace BSVisit {
enum BSVisitControl
{
    kContinue = 0,
    kSkip = 1,
    kStop = 2
};
}

namespace ScaleBeamUtil {
void UpdateBound(BSGeometry& geom, float scale);
struct UpdateGeometryBoundFunc
{
    float fScale;

    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry)
    {
        if (!apGeometry->IsParticlesGeom())
            UpdateBound(*apGeometry, fScale);
        return BSVisit::kContinue;
    }
};
}

namespace BSVisit {

template <class F>
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, F& visitor);

// src: PC_PDB_2019 0x140fa6110
template <>
BSVisitControl TraverseScenegraphGeometries<ScaleBeamUtil::UpdateGeometryBoundFunc>(NiAVObject* apAVObject, ScaleBeamUtil::UpdateGeometryBoundFunc& visitor)
{
    BSVisitControl control = kContinue;
    if (apAVObject)
    {
        BSGeometry* geom = apAVObject->GetAsBSGeometry();
        if (geom)
        {
            control = visitor(geom);
        }
        else
        {
            NiNode* node = apAVObject->GetAsNiNode();
            if (node)
            {
                unsigned int count = node->m_kChildren_count;
                for (unsigned int i = 0; i < count; ++i)
                {
                    if (control == kSkip)
                        break;
                    NiAVObject* child = node->m_kChildren_data[i];
                    control = TraverseScenegraphGeometries<ScaleBeamUtil::UpdateGeometryBoundFunc>(child, visitor);
                }
            }
        }
    }
    return control;
}

}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_ScaleBeamUtil

// @f4 0x140fa61e0  bsmain/bsnodevisitation.h:92
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_bd5d6023 {
// src: PC_PDB_2019 0x140fa61e0

class NiNode;

class NiAVObject {
public:
    virtual ~NiAVObject() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void vf03() = 0;
    virtual NiNode* IsNode() = 0;
};

class NiNode : public NiAVObject {
public:
    uint8_t pad08[0x120];
    NiAVObject** m_pBase;
    uint16_t m_usSize;
    uint16_t m_usFirstFree;
};

struct BSProceduralGeomEventSink {
    virtual ~BSProceduralGeomEventSink() = 0;
};

struct BeamProjectileBase {
    virtual ~BeamProjectileBase() = 0;
    uint8_t pad08[0x268];
};

struct BeamProjectile : public BeamProjectileBase, public BSProceduralGeomEventSink {
};

extern "C" {
extern NiRTTI BSProceduralLightningController_ms_RTTI;
NiTimeController* NiObjectNET_GetController(const NiAVObject* apObj, const NiRTTI* apRTTI);
void BSTEventSource_BSProceduralGeomEvent_UnregisterSink(void* apSource, BSProceduralGeomEventSink* apSink);
}

namespace BSVisit {

enum BSVisitControl {
    kContinue = 0,
    kStop = 1
};

struct UnregisterBeamSinkVisitor {
    BeamProjectile* pBeam;
};

// src: PC_PDB_2019 0x140fa61e0
BSVisitControl TraverseScenegraphNodes(NiAVObject* ap3D, UnregisterBeamSinkVisitor const& visitor) {
    BSVisitControl eResult = kContinue;
    if (ap3D) {
        NiNode* pNode = ap3D->IsNode();
        if (pNode) {
            NiTimeController* pCtrl = NiObjectNET_GetController(pNode, &BSProceduralLightningController_ms_RTTI);
            if (pCtrl) {
                BSTEventSource_BSProceduralGeomEvent_UnregisterSink(reinterpret_cast<uint8_t*>(pCtrl) + 0x48, visitor.pBeam);
            }
            uint16_t usCount = pNode->m_usFirstFree;
            for (uint32_t i = 0; i < usCount && eResult != kStop; ++i) {
                NiAVObject* pChild = pNode->m_pBase[i];
                if (pChild) {
                    eResult = TraverseScenegraphNodes(pChild, visitor);
                }
            }
        }
    }
    return eResult;
}

} // namespace BSVisit
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_bd5d6023

// @f4 0x140fa62b0  bsmain/bsnodevisitation.h:55
namespace ns_BSVisit_TraverseScenegraphNodes_RegisterProceduralGeomFunctor {
extern "C" const char BSProceduralLightningController_ms_RTTI[];
void* NiObjectNET_GetController(void* object, const void* typeInfo);

struct Context {
    uint8_t pad[0x270];
    uint8_t state[1];       // +0x270
};

struct Child;

struct NodeTarget {
    uint8_t pad[0x48];
    uint8_t slot[1];        // +0x48
};

struct Node {
    virtual void v00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v03();
    virtual Node* GetRoot();            // vtable +0x20
    uint8_t pad[0x120];
    Child** children;                   // +0x128
    uint8_t pad2[2];
    uint16_t childCount;                // +0x132
};

struct Child;

void BSTEventSource_BSProceduralGeomEvent_RegisterSink(void* slot, void* state);
int BSVisit_TraverseScenegraphNodes_RegisterProceduralGeomFunctor(Node* start, Context** ctx);

struct Child {
};

int BSVisit_TraverseScenegraphNodes_RegisterProceduralGeomFunctor(Node* ap3D, Context** visitor)
{
    int result = 0;
    if (ap3D) {
        Node* root = ap3D->GetRoot();
        if (root) {
            NodeTarget* target = (NodeTarget*)NiObjectNET_GetController(root, BSProceduralLightningController_ms_RTTI);
            if (target) {
                Context* c = *visitor;
                BSTEventSource_BSProceduralGeomEvent_RegisterSink(target->slot, c ? c->state : 0);
            }
            uint16_t count = root->childCount;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                if (root->children[i])
                    result = BSVisit_TraverseScenegraphNodes_RegisterProceduralGeomFunctor((Node*)root->children[i], visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_RegisterProceduralGeomFunctor

// @f4 0x140fa6380  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BeamProjectileImpactEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BeamProjectileImpactEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BeamProjectileImpactEvent

// @f4 0x140fa63d0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BeamProjectileImpactEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140FA63D0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140FA63D0();
};

// Starts unlocked with empty lists.
LockedLists140FA63D0::LockedLists140FA63D0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BeamProjectileImpactEvent_ctor

// @f4 0x140fa6440  bsmain/Setting.h:1022
namespace ns_SettingT_INISettingCollection_ctor_BeamProjectile {
void SettingT_INISettingCollection_InitCollection();
extern __declspec(thread) uint32_t etMemContextS;
extern char SettingT_INISettingCollection_vftable[];
extern char* SettingT_INISettingCollection_pCollection;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* SettingT_INISettingCollection_ctor_BeamProjectile(char* self, char* apID, uint8_t acValue)
{
    *reinterpret_cast<char**>((self + 0x10)) = apID;
    *reinterpret_cast<uint32_t*>((self + 0x8)) = 0;
    *((self + 0x8)) = acValue;
    *reinterpret_cast<char**>(self) = SettingT_INISettingCollection_vftable;
    uint32_t value1 = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    char* value3 = SettingT_INISettingCollection_pCollection;
    char* value4 = *reinterpret_cast<char**>(value3);
    (*reinterpret_cast<void (***)(char*, char*)>(value3))[1](value3, self);
    etMemContextS = value1;
    return self;
}
}   // namespace ns_SettingT_INISettingCollection_ctor_BeamProjectile

// @f4 0x140fa64e0
uint64_t BGSObjectInstance_ctor(uint64_t, uint64_t);

uint64_t ProjectileLaunchData_ctor_BeamProjectile(uint64_t self, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(self) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>((self + 0x30) - 0x2c) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>((self + 0x30) - 0x28) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>((arg2 + 0x30) - 0x24);
    *reinterpret_cast<uint32_t*>((self + 0x30) - 0x24) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>((arg2 + 0x30) - 0x20);
    *reinterpret_cast<uint32_t*>((self + 0x30) - 0x20) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>((arg2 + 0x30) - 0x1c);
    *reinterpret_cast<uint32_t*>((self + 0x30) - 0x1c) = value11;
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>((arg2 + 0x30) - 0x18);
    *reinterpret_cast<uint64_t*>((self + 0x30) - 0x18) = value13;
    const uint64_t value15 = *reinterpret_cast<const uint64_t*>((arg2 + 0x30) - 0x10);
    *reinterpret_cast<uint64_t*>((self + 0x30) - 0x10) = value15;
    const uint64_t value17 = *reinterpret_cast<const uint64_t*>((arg2 + 0x30) - 0x8);
    *reinterpret_cast<uint64_t*>((self + 0x30) - 0x8) = value17;
    BGSObjectInstance_ctor((self + 0x30), (arg2 + 0x30));
    const uint64_t value20 = *reinterpret_cast<const uint64_t*>(arg2 + 0x40);
    *reinterpret_cast<uint64_t*>(self + 0x40) = value20;
    const uint32_t value22 = *reinterpret_cast<const uint32_t*>(arg2 + 0x48);
    *reinterpret_cast<uint32_t*>(self + 0x48) = value22;
    const uint32_t value24 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4c);
    *reinterpret_cast<uint32_t*>(self + 0x4c) = value24;
    const uint32_t value26 = *reinterpret_cast<const uint32_t*>(arg2 + 0x50);
    *reinterpret_cast<uint32_t*>(self + 0x50) = value26;
    const uint32_t value28 = *reinterpret_cast<const uint32_t*>(arg2 + 0x54);
    *reinterpret_cast<uint32_t*>(self + 0x54) = value28;
    const uint64_t value30 = *reinterpret_cast<const uint64_t*>(arg2 + 0x58);
    *reinterpret_cast<uint64_t*>(self + 0x58) = value30;
    const uint64_t value32 = *reinterpret_cast<const uint64_t*>(arg2 + 0x60);
    *reinterpret_cast<uint64_t*>(self + 0x60) = value32;
    const uint64_t value34 = *reinterpret_cast<const uint64_t*>(arg2 + 0x68);
    *reinterpret_cast<uint64_t*>(self + 0x68) = value34;
    const uint32_t value36 = *reinterpret_cast<const uint32_t*>(arg2 + 0x70);
    *reinterpret_cast<uint32_t*>(self + 0x70) = value36;
    const uint64_t value38 = *reinterpret_cast<const uint64_t*>(arg2 + 0x78);
    *reinterpret_cast<uint64_t*>(self + 0x78) = value38;
    const uint32_t value40 = *reinterpret_cast<const uint32_t*>(arg2 + 0x80);
    *reinterpret_cast<uint32_t*>(self + 0x80) = value40;
    const uint32_t value42 = *reinterpret_cast<const uint32_t*>(arg2 + 0x84);
    *reinterpret_cast<uint32_t*>(self + 0x84) = value42;
    const uint32_t value44 = *reinterpret_cast<const uint32_t*>(arg2 + 0x88);
    *reinterpret_cast<uint32_t*>(self + 0x88) = value44;
    const uint32_t value46 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8c);
    *reinterpret_cast<uint32_t*>(self + 0x8c) = value46;
    const uint32_t value48 = *reinterpret_cast<const uint32_t*>(arg2 + 0x90);
    *reinterpret_cast<uint32_t*>(self + 0x90) = value48;
    const uint8_t value50 = *reinterpret_cast<const uint8_t*>(arg2 + 0x94);
    *reinterpret_cast<uint8_t*>(self + 0x94) = static_cast<uint8_t>(static_cast<uint32_t>(value50));
    const uint8_t value52 = *reinterpret_cast<const uint8_t*>(arg2 + 0x95);
    *reinterpret_cast<uint8_t*>(self + 0x95) = static_cast<uint8_t>(static_cast<uint32_t>(value52));
    const uint8_t value54 = *reinterpret_cast<const uint8_t*>(arg2 + 0x96);
    *reinterpret_cast<uint8_t*>(self + 0x96) = static_cast<uint8_t>(static_cast<uint32_t>(value54));
    const uint8_t value56 = *reinterpret_cast<const uint8_t*>(arg2 + 0x97);
    *reinterpret_cast<uint8_t*>(self + 0x97) = static_cast<uint8_t>(static_cast<uint32_t>(value56));
    const uint8_t value58 = *reinterpret_cast<const uint8_t*>(arg2 + 0x98);
    *reinterpret_cast<uint8_t*>(self + 0x98) = static_cast<uint8_t>(static_cast<uint32_t>(value58));
    const uint8_t value60 = *reinterpret_cast<const uint8_t*>(arg2 + 0x99);
    *reinterpret_cast<uint8_t*>(self + 0x99) = static_cast<uint8_t>(static_cast<uint32_t>(value60));
    const uint8_t value62 = *reinterpret_cast<const uint8_t*>(arg2 + 0x9a);
    *reinterpret_cast<uint8_t*>(self + 0x9a) = static_cast<uint8_t>(static_cast<uint32_t>(value62));
    const uint8_t value64 = *reinterpret_cast<const uint8_t*>(arg2 + 0x9b);
    *reinterpret_cast<uint8_t*>(self + 0x9b) = static_cast<uint8_t>(static_cast<uint32_t>(value64));
    const uint8_t value66 = *reinterpret_cast<const uint8_t*>(arg2 + 0x9c);
    *reinterpret_cast<uint8_t*>(self + 0x9c) = static_cast<uint8_t>(static_cast<uint32_t>(value66));
    const uint8_t value68 = *reinterpret_cast<const uint8_t*>(arg2 + 0x9d);
    *reinterpret_cast<uint8_t*>(self + 0x9d) = static_cast<uint8_t>(static_cast<uint32_t>(value68));
    const uint8_t value70 = *reinterpret_cast<const uint8_t*>(arg2 + 0x9e);
    *reinterpret_cast<uint8_t*>(self + 0x9e) = static_cast<uint8_t>(static_cast<uint32_t>(value70));
    return self;
}

// @f4 0x140fa6880  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BeamProjectileImpactEvent {
struct BSTEventSinkBeamProjectileImpactEvent;  // BSTEventSink<BeamProjectileImpactEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BeamProjectileImpactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBeamProjectileImpactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BeamProjectileImpactEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBeamProjectileImpactEventPtrArray::BSTArray_dtor_BeamProjectileImpactEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BeamProjectileImpactEvent

// @f4 0x140fa68f0
namespace ns_BSTEventSource_BeamProjectileImpactEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BeamProjectileImpactEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BeamProjectileImpactEvent_dtor

// @f4 0x140fa6990
namespace ns_BeamProjectile_dtor {
extern "C" void* BSTEventSink_BSProceduralGeomEvent_vftable;
extern "C" void BSTEventSource_BeamProjectileImpactEvent_dtor(void* self);
extern "C" void Projectile_dtor(void* self);

struct TBO_InstanceData {
    void* vtable;
    volatile long refCount;
};

struct BeamProjectile {
    uint8_t unk00[0x270];
    void* vtable270;
    uint8_t unk278[0x90];
    TBO_InstanceData* LaunchData_FromWeapon_spInstanceData;
};

extern "C" void BeamProjectile_dtor(BeamProjectile* self)
{
    TBO_InstanceData* p = self->LaunchData_FromWeapon_spInstanceData;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
        }
    }
    self->vtable270 = &BSTEventSink_BSProceduralGeomEvent_vftable;
    BSTEventSource_BeamProjectileImpactEvent_dtor(reinterpret_cast<uint8_t*>(self) + 0x278);
    Projectile_dtor(self);
}
}   // namespace ns_BeamProjectile_dtor

// @f4 0x140fa69e0  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hknpBSWorld_operator_assign_BeamProjectile(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x140fa6ac0  game/ai/combat/BeamProjectile.cpp:49
namespace ns_RegisterProceduralGeomFunctor_operator_call {


struct BSProceduralGeomEvent;


class BSProceduralLightningController : public NiTimeController {
public:
    BSTEventSource<BSProceduralGeomEvent> eventSource;
};

struct Pad64 {
    uint64_t u0;
    uint64_t u1;
    uint64_t u2;
    uint64_t u3;
    uint64_t u4;
    uint64_t u5;
    uint64_t u6;
    uint64_t u7;
};

class Projectile {
public:
    virtual ~Projectile();

    Pad64 unk08;
    Pad64 unk48;
    Pad64 unk88;
    Pad64 unkc8;
    Pad64 unk108;
    Pad64 unk148;
    Pad64 unk188;
    Pad64 unk1c8;
    Pad64 unk208;
    uint64_t pAmmoSource;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t uiFlags;
    uint64_t unk268;
};

class BeamProjectile : public Projectile, public BSTEventSink<BSProceduralGeomEvent> {
};

extern const NiRTTI BSProceduralLightningController_ms_RTTI;  // BSProceduralLightningController::Ni_RTTI
BSProceduralLightningController* NiObjectNET_GetController(NiObjectNET* obj, const NiRTTI* rtti);
void BSTEventSource_BSProceduralGeomEvent_RegisterSink(BSTEventSource<BSProceduralGeomEvent>* source, BSTEventSink<BSProceduralGeomEvent>* sink);


namespace BSVisit {
enum BSVisitControl {
    kContinue = 0,
    kStop = 1
};
}

namespace {
struct RegisterProceduralGeomFunctor {
    BeamProjectile* beam;

    BSVisit::BSVisitControl operator()(NiNode* apNode);
};

// src: PC_PDB_2019 0x140fa6ac0
BSVisit::BSVisitControl RegisterProceduralGeomFunctor::operator()(NiNode* apNode) {
    BSProceduralLightningController* controller = NiObjectNET_GetController(apNode, &BSProceduralLightningController_ms_RTTI);
    if (controller) {
        BSTEventSource_BSProceduralGeomEvent_RegisterSink(&controller->eventSource, beam);
    }
    return BSVisit::kContinue;
}
}
}   // namespace ns_RegisterProceduralGeomFunctor_operator_call

// @f4 0x140fa6b20  game/ai/combat/BeamProjectile.cpp:244
namespace ns_ScaleBeamUtil_UpdateGeometryBoundFunc_operator_call {
extern "C" void ScaleBeamUtil_UpdateBound(void* self, float value);

struct Vtbl {
    uint8_t unk00[0x88];
    void* (__fastcall* fn88)(void* self);
};

struct Obj {
    Vtbl* vtable;
};

extern "C" uint32_t ScaleBeamUtil_UpdateGeometryBoundFunc_operator_call(float* self, Obj* apGeometry)
{
    void* result = apGeometry->vtable->fn88(apGeometry);
    if (result == nullptr) {
        ScaleBeamUtil_UpdateBound(apGeometry, *self);
    }
    return BSVisit::Continue;
}
}   // namespace ns_ScaleBeamUtil_UpdateGeometryBoundFunc_operator_call

// @f4 0x140fa6bc0
namespace ns_BSTEventSink_BSProceduralGeomEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSProceduralGeomEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VBSProceduralGeomEvent@@@@)
template <>
class BSTEventSink<BSProceduralGeomEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSProceduralGeomEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSProceduralGeomEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSProceduralGeomEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BSProceduralGeomEvent_scalar_deleting_dtor

// @f4 0x140fa6c10
namespace ns_BeamProjectile_scalar_deleting_dtor {
// Reference: saved FNV nialphacontroller.cpp retained-entry/base/delete workflow; target also tears down an embedded event sink and uses aligned MemoryManager release.
struct TBO_InstanceData {virtual ~TBO_InstanceData();long count;};inline void Release(TBO_InstanceData* p){if(p && !_InterlockedDecrement(&p->count))delete p;}
struct Member {void* field0;void BSTEventSource_BeamProjectileImpactEvent_dtor();};struct MemoryManager {void MemoryManager_UpdateInitState(int*);void Deallocate(void*,bool);};extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;extern const unsigned char BSTEventSink_BSProceduralGeomEvent_vftable[];
// src: original RTTI BSTEventSink<BSProceduralGeomEvent> at offset270; concrete outer type remains unknown.
class TESFileArray;
class TESBoundObject;
class BGSInventoryList;
class NiLight;
class BGSExplosion;
class MagicItem;
class TESAmmo;
class BGSProjectile;
struct BeamProjectile {
void* field0;
TESFileArray* SourceFiles;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* mLock;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
TESObjectCELL* pParentCell;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
TESBoundObject* data_pObjectReference;
void* fielde8;
LOADED_REF_DATA* pLoadedData;
BGSInventoryList* pInventoryList;
ExtraDataList* spExtraList;
void* field108;
void* ImpactsA_pBuffer;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
void* field140;
void* field148;
void* field150;
void* field158;
void* field160;
void* field168;
bhkNPCollisionObject* spCollisionObject;
TESObjectREFR* spDroppedRefr;
void* field180;
void* field188;
void* field190;
NiLight* spLight;
ActorCause* spActorCause;
void* field1a8;
void* hSndHandle;
void* hSndCountdown;
BGSExplosion* pExplosion;
MagicItem* pSpell;
void* field1d0;
EffectSetting* pAVEffect;
QueuedFile* spProjectileDBFiles;
void* hMuzzleFlashDBHandle;
NiNode* spMuzzleFlashArt;
BSMagicShaderParticles* pParticles;
void* field200;
NiAVObject* spTargetLimbObj;
NiAVObject* pClonePoolKey;
void* field218;
void* field220;
void* field228;
void* field230;
TESForm* WeaponSource_pObject;
TBO_InstanceData* WeaponSource_spInstanceData;
TESAmmo* pAmmoSource;
void* field250;
void* field258;
void* uiFlags;
void* field268;
const void* sinkVtable;Member member278;
void* pSinksA_pBuffer;
void* field288;
void* field290;
void* pPendingRegistersA_pBuffer;
void* field2a0;
void* field2a8;
void* pPendingUnregistersA_pBuffer;
void* field2b8;
void* field2c0;
void* field2c8;
void* field2d0;
void* field2d8;
void* field2e0;
BGSProjectile* LaunchData_pProjectileBase;
TESObjectREFR* LaunchData_pShooter;
CombatController* LaunchData_pShooterCombatController;
TESForm* LaunchData_FromWeapon_pObject;
TBO_InstanceData* LaunchData_FromWeapon_spInstanceData;void Projectile_dtor();BeamProjectile* BeamProjectile_scalar_deleting_dtor(unsigned);};
BeamProjectile* BeamProjectile::BeamProjectile_scalar_deleting_dtor(unsigned flags){Release(LaunchData_FromWeapon_spInstanceData);sinkVtable=BSTEventSink_BSProceduralGeomEvent_vftable;member278.BSTEventSource_BeamProjectileImpactEvent_dtor();Projectile_dtor();if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(this,true);}return this;}
}   // namespace ns_BeamProjectile_scalar_deleting_dtor

// @f4 0x140fa6ca0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_BSProceduralGeomEvent_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_BSProceduralGeomEvent_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_BSTEventSink_BSProceduralGeomEvent_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_BSProceduralGeomEvent_BSTArrayHeapAllocator_Add

// @f4 0x140fa6d00  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSProceduralGeomEvent {
struct BSTEventSinkBSProceduralGeomEvent;  // BSTEventSink<BSProceduralGeomEvent>

// BSTArray<BSTEventSink<BSProceduralGeomEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSProceduralGeomEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSProceduralGeomEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSProceduralGeomEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSProceduralGeomEvent

// @f4 0x140fa6d50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BeamProjectileImpactEvent {
struct BSTEventSinkBeamProjectileImpactEvent;  // BSTEventSink<BeamProjectileImpactEvent>

// BSTArray<BSTEventSink<BeamProjectileImpactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBeamProjectileImpactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBeamProjectileImpactEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BeamProjectileImpactEvent

// @f4 0x140fa6e00  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSProceduralGeomEvent {
struct BSTEventSinkBSProceduralGeomEvent;  // BSTEventSink<BSProceduralGeomEvent>

// BSTArray<BSTEventSink<BSProceduralGeomEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSProceduralGeomEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSProceduralGeomEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSProceduralGeomEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSProceduralGeomEvent

// @f4 0x140fa6e30  bscore/bstevent.h:207
namespace ns_BSTEventSource_BeamProjectileImpactEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BeamProjectileImpactEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BeamProjectileImpactEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BeamProjectileImpactEvent_Notify

// @f4 0x140fa7170  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSProceduralGeomEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(pSink);
        }
    } else {
        if (sinks.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(pSink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSProceduralGeomEvent_RegisterSink

// @f4 0x140fa7320  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSProceduralGeomEvent {
void BSTArray_RemoveFast_BSProceduralGeomEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSProceduralGeomEvent

// @f4 0x140fa73e0  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSProceduralGeomEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSProceduralGeomEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_BSProceduralGeomEvent_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_BSProceduralGeomEvent(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_BSProceduralGeomEvent_UnregisterSink

// @f4 0x142ab4870  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BeamProjectile();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BeamProjectile() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BeamProjectile);
}

// @f4 0x142ab48a0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BeamProjectile()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab48b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BeamProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BeamProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BeamProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BeamProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BeamProjectile

// @f4 0x142ab48c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BeamProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BeamProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BeamProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BeamProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BeamProjectile

// @f4 0x142ab48d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BeamProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BeamProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BeamProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BeamProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BeamProjectile

// @f4 0x142ab48e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BeamProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BeamProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BeamProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BeamProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BeamProjectile

// @f4 0x142ab48f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BeamProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BeamProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BeamProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BeamProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BeamProjectile

// @f4 0x142ab4900  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BeamProjectile {
extern float DEG_1_BeamProjectile;
extern float DEG_15_BeamProjectile;

// Derives one global setting from another at startup.
void init_DEG_15_BeamProjectile()
{
    DEG_15_BeamProjectile = DEG_1_BeamProjectile * 15.0f;
}
}   // namespace ns_init_DEG_15_BeamProjectile

// @f4 0x142ab4920  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BeamProjectile;
extern float DEG_1_BeamProjectile;

void init_DEG_1_BeamProjectile()
{
    DEG_1_BeamProjectile = DEG_TO_RAD_BeamProjectile;
}

// @f4 0x142ab4940  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BeamProjectile[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BeamProjectile()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BeamProjectile, 0);
}

// @f4 0x142ab4950  game/ai/combat/BeamProjectile.cpp:60
namespace ns_init_cBeamMaxRaycastResults {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting cBeamMaxRaycastResults;   // INISetting "cBeamProjectileMaxRaycastResults:Combat"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_cBeamMaxRaycastResults();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "cBeamProjectileMaxRaycastResults:Combat": registers it with the INISettingCollection.
// src: STRING "cBeamProjectileMaxRaycastResults:Combat" (the key of the setting at cBeamMaxRaycastResults)
void InitINISetting_cBeamProjectileMaxRaycastResults_Combat()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&cBeamMaxRaycastResults);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_cBeamMaxRaycastResults);
}
}   // namespace ns_init_cBeamMaxRaycastResults

// @f4 0x142ab49b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BeamProjectile {
extern float fHk2BSScaleSC_BeamProjectile;
extern float fBS2HkScaleSC_BeamProjectile;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BeamProjectile()
{
    fBS2HkScaleSC_BeamProjectile = 1.0f / fHk2BSScaleSC_BeamProjectile;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BeamProjectile

// @f4 0x142ab49d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BeamProjectile {
extern float DEG_15_BeamProjectile;
extern float fMaxAngleToConsiderForwardC_BeamProjectile;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BeamProjectile()
{
    fMaxAngleToConsiderForwardC_BeamProjectile = DEG_15_BeamProjectile;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BeamProjectile

// @f4 0x142ab49f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BeamProjectile {
extern float DEG_1_BeamProjectile;
extern float fSmallAngleS_BeamProjectile;

void init_Movement_Constants_fSmallAngleS_BeamProjectile()
{
    fSmallAngleS_BeamProjectile = DEG_1_BeamProjectile;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BeamProjectile

// @f4 0x142ab4a10  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BeamProjectile {
extern float DEG_1_BeamProjectile;
extern float fSmallAngleSpeedS_BeamProjectile;

void init_Movement_Constants_fSmallAngleSpeedS_BeamProjectile()
{
    fSmallAngleSpeedS_BeamProjectile = DEG_1_BeamProjectile;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BeamProjectile

// @f4 0x142ab4a30  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BeamProjectile {
extern float fBS2HkScaleSC_BeamProjectile;
extern float vBS2HkScaleSC_BeamProjectile;
extern float vBS2HkScaleSC_m128_f32_1_BeamProjectile;
extern float vBS2HkScaleSC_m128_f32_2_BeamProjectile;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BeamProjectile()
{
    vBS2HkScaleSC_BeamProjectile = fBS2HkScaleSC_BeamProjectile;
    vBS2HkScaleSC_m128_f32_1_BeamProjectile = fBS2HkScaleSC_BeamProjectile;
    vBS2HkScaleSC_m128_f32_2_BeamProjectile = fBS2HkScaleSC_BeamProjectile;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BeamProjectile

// @f4 0x142ab4a60  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_BeamProjectile;
extern float vHk2BSScaleSC_BeamProjectile;
extern float vHk2BSScaleSC_m128_f32_1_BeamProjectile;
extern float vHk2BSScaleSC_m128_f32_2_BeamProjectile;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BeamProjectile()
{
    vHk2BSScaleSC_BeamProjectile = fHk2BSScaleSC_BeamProjectile;
    vHk2BSScaleSC_m128_f32_1_BeamProjectile = fHk2BSScaleSC_BeamProjectile;
    vHk2BSScaleSC_m128_f32_2_BeamProjectile = fHk2BSScaleSC_BeamProjectile;
}

// @f4 0x142be83b0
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

// @f4 0x142be8410
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BeamProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BeamProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BeamProjectile

// @f4 0x142be8420
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BeamProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BeamProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BeamProjectile

// @f4 0x142be8430
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BeamProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BeamProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BeamProjectile

// @f4 0x142be8440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BeamProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BeamProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BeamProjectile

// @f4 0x142be8450
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BeamProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BeamProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BeamProjectile

// @f4 0x142be8460
namespace ns_atexit_cBeamMaxRaycastResults {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* cBeamMaxRaycastResults;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "cBeamProjectileMaxRaycastResults:Combat" (the key of the setting at cBeamMaxRaycastResults)
void DestroyINISetting_cBeamProjectileMaxRaycastResults_Combat()
{
	cBeamMaxRaycastResults = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&cBeamMaxRaycastResults));
	Setting_dtor(&cBeamMaxRaycastResults);
}
}   // namespace ns_atexit_cBeamMaxRaycastResults

// @f4 0x142be84a0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char stbeamEnd;
void BSFixedString_dtor(void *object);

void atexit_BeamProjectile_FindBeamLength_stbeamEnd() { BSFixedString_dtor(&stbeamEnd); }
