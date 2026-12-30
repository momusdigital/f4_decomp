// Functions of game/script/bindings/BGSTESObjectREFRBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <windows.h>
#include "TESForm.h"
#include <functional>
#include "NiAVObject.h"
#include "shared/HandleManager.h"
#include "BSScrapArray.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "Actor.h"
#include "shared/BGSLocalizedString.h"
#include "ACTOR_VALUE_MODIFIER.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "TESObjectREFR.h"
#include "types/TESFullName.h"
#include "types/TESDescription.h"
#include "types/BSAnimationGraphEvent.h"

// @f4 0x141403320  game/script/bindings/BGSTESObjectREFRBindings.cpp:3806
namespace ns_GameScript_latentMem_ObjectReference_ApplyHavokImpulse {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PC_PDB_2019 0x141403320

// Papyrus native ObjectReference.ApplyHavokImpulse: normalises the direction and queues a delayed impulse functor.

struct ICachedErrorMessage {
    void* vtable;
};

struct CachedErrorMessageImpl : ICachedErrorMessage {
    const char* message;
    BSFixedString name;
};

struct TESObjectREFR;
struct IVirtualMachine {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void ReturnVariable(unsigned int stackId, const void* value);
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void LogError(const ICachedErrorMessage& message, unsigned int stackId, int severity);
    int refCount;
    bool GameScript_latentMem_ObjectReference_ApplyHavokImpulse(unsigned int stackId, TESObjectREFR* self, float x, float y, float z, float magnitude);
};


struct TESObjectREFR {
    virtual void Slot00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot05();
    virtual void Slot06();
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
    virtual void Slot50();
    virtual void Slot51();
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
    virtual void Slot76();
    virtual void Slot77();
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
    virtual void Slot112();
    virtual void Slot113();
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
    virtual void Slot139();
    virtual NiAVObject* Get3D();
};

struct ApplyHavokImpulseFunctor {
    void* vtable;
    int refCount;
    unsigned int stackId;
    unsigned int handle;
    float x;
    float y;
    float z;
    float magnitude;
    IVirtualMachine* vm;
};

struct FunctorPointer {
    ApplyHavokImpulseFunctor* ptr;
    explicit FunctorPointer(ApplyHavokImpulseFunctor* p) throw() : ptr(p)
    {
        if (ptr)
            _InterlockedIncrement(reinterpret_cast<long*>(&ptr->refCount));
    }
    ~FunctorPointer() throw()
    {
        ApplyHavokImpulseFunctor* object = ptr;
        if (object) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
                reinterpret_cast<void (**)(ApplyHavokImpulseFunctor*, int)>(object->vtable)[0](object, 1u);
        }
    }
};

extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
extern unsigned long long BSScript_Variable_QNoneValue_noneVar;
extern unsigned long long noneVar_uiValue;
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern void atexit_BSScript_Variable_QNoneValue_noneVar();
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char str_Cannot_apply_a_zero_length_force_vector;
extern char GameScript_ApplyHavokImpulseFunctor_vftable;
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern NiPoint3 NiPoint3_ZERO;
extern float real_358637bd;

void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage* message) throw();
void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* message) throw();
void BSFixedString_ctor(BSFixedString* name) throw();
void BSFixedString_dtor(BSFixedString* name) throw();
void BSScript_IVirtualMachine_PostErrorToLogger_char_50_uint(IVirtualMachine* vm, const char* text, unsigned int stackId, int severity) throw();
void MemoryManager_UpdateInitState(void* heap, void* flags) throw();
void* MemoryManager_Allocate(void* heap, size_t size, size_t align, bool flag) throw();
void atexit_atonexit(void (*function)()) throw();
unsigned int* TESObjectREFR_GetHandle(TESObjectREFR* self, unsigned int* handle) throw();
bool GameVM_QueuePostRenderCall(void* gameVM, const FunctorPointer& functor) throw();

bool IVirtualMachine::GameScript_latentMem_ObjectReference_ApplyHavokImpulse(unsigned int auiStackID, TESObjectREFR* self, float arg1, float arg2, float arg3, float arg4)
{
    bool failed;
    failed = true;
    bool result = true;
    if (self->Get3D()) {
        if (arg1 == NiPoint3_ZERO.x && arg2 == NiPoint3_ZERO.y && arg3 == NiPoint3_ZERO.z) {
            BSScript_IVirtualMachine_PostErrorToLogger_char_50_uint(this, &str_Cannot_apply_a_zero_length_force_vector, auiStackID, 2);
        } else {
            float length = sqrtf(arg1*arg1 + arg2*arg2 + arg3*arg3);
            float nx;
            float ny;
            float nz;
            if (length > real_358637bd) {
                float inverse = 1.0f / length;
                nx = arg1 * inverse;
                ny = inverse * arg2;
                nz = inverse * arg3;
            } else {
                ny = 0.0f;
                nx = 0.0f;
                nz = 0.0f;
            }
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false);
            ApplyHavokImpulseFunctor* functor;
            if (memory) {
                functor = static_cast<ApplyHavokImpulseFunctor*>(memory);
                unsigned int handleStorage;
                unsigned int* handle = TESObjectREFR_GetHandle(self, &handleStorage);
                functor->refCount = 0;
                (&functor->stackId)[0] = auiStackID;
                functor->vtable = &GameScript_ApplyHavokImpulseFunctor_vftable;
                functor->handle = *handle;
                (&functor->x)[0] = nx;
                functor->y = ny;
                functor->z = nz;
                (&functor->magnitude)[0] = arg4;
                *&functor->vm = this;
                if (this) {
                    _InterlockedIncrement(reinterpret_cast<long*>(&this->refCount));
                }
            } else {
                functor = 0;
            }
            result = GameVM_QueuePostRenderCall(BSTSingletonSDMBase_pinstanceS_GameVM, FunctorPointer(functor));
            failed = false;
        }
    } else {
        CachedErrorMessageImpl message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message.message = "Object has no 3D";
        BSFixedString_ctor(&message.name);
        this->LogError(message, auiStackID, 2);
        BSFixedString_dtor(&message.name);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
    if (failed) {
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar = 0;
        *reinterpret_cast<int*>(&BSScript_Variable_QNoneValue_noneVar) = 0;
        noneVar_uiValue = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    this->ReturnVariable(auiStackID, &BSScript_Variable_QNoneValue_noneVar);
    }
    return result;
}
}   // namespace ns_GameScript_latentMem_ObjectReference_ApplyHavokImpulse

// @f4 0x141403ea0  game/script/bindings/BGSTESObjectREFRBindings.cpp:4164
namespace ns_GameScript_mem_ObjectReference_CalculateEncounterLevel {
namespace BSScript
{
	class IVirtualMachine;
}


enum LEV_CREA_MODIFIER
{
};

class ExtraLevCreaModifier
{
public:
	static float GetMultiplier(LEV_CREA_MODIFIER aeModifier);
};

namespace GameScript
{
	namespace
	{
		// src: PC_PDB_2019 0x141403ea0
		unsigned int mem_ObjectReference_CalculateEncounterLevel(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, unsigned int arg1)
		{
			const float level = floorf(static_cast<float>(apSelf->GetCalcLevel(false)) * ExtraLevCreaModifier::GetMultiplier(static_cast<LEV_CREA_MODIFIER>(arg1)));
			return static_cast<unsigned int>(!(level >= 1.0f) ? 1.0f : level);
		}
	}
}
}   // namespace ns_GameScript_mem_ObjectReference_CalculateEncounterLevel

// @f4 0x141406a60  game/script/bindings/BGSTESObjectREFRBindings.cpp:5216
namespace ns_GameScript_mem_ObjectReference_GetHeadingAngle {
// BSScript::IVirtualMachine: script VM interface.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;  // +0x00
};

// BSScript::ICachedErrorMessage holding a C string.  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;         // +0x00
    const char* message;         // +0x08
    BSFixedString sCachedValue;  // +0x10
};

// TESObjectREFR orientation and location fields.  // src: PDB 1.10.155
struct TESObjectREFR
{
    char _pad0[0xc8];
    float angleZ;      // data.Angle.z, +0xc8
    char _pad1[4];
    float location[4]; // data.Location, +0xd0
};

// vftable of CachedErrorMessageImpl<char const *>.  // src: PDB 1.10.155
extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Cannot_get_the_heading_angle_to_a_None_o[];  // "Cannot get the heading angle to a None object"
extern const float real_43340000;   // 180.0
extern const float real_43b40000;   // 360.0
extern const float real_c3340000;   // -180.0
extern float RAD_TO_DEG_BGSTESObjectREFRBindings;         // RAD_TO_DEG

extern "C" {
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* apThis);      // ICachedErrorMessage ctor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* apThis);      // ICachedErrorMessage dtor
void BSFixedString_ctor(BSFixedString* apThis);           // BSFixedString ctor
void BSFixedString_dtor(BSFixedString* apThis);           // BSFixedString dtor
float NiPoint3_GetZAngleFromVector(const __m128* apVector);         // NiPoint3::GetZAngleFromVector
float fmodf_2(float aValue, float aModulus);   // fmodf
}

// GameScript::`anonymous namespace'::mem_ObjectReference_GetHeadingAngle
// Returns the heading angle, in degrees, from one reference toward another.
// src: PC_PDB_2019 0x141406a60
extern "C" float mem_ObjectReference_GetHeadingAngle(
    IVirtualMachine* apVM,
    unsigned int auiStackID,
    TESObjectREFR* apSelf,
    TESObjectREFR* arg1)
{
    union {
        __m128 direction;
        CachedErrorMessage error;
    } kheadingToTarget;

    TESObjectREFR* self = apSelf;
    unsigned int stackID = auiStackID;
    IVirtualMachine* vm = apVM;
    __m128 zeroVec = _mm_setzero_ps();
    float zero = _mm_cvtss_f32(zeroVec);

    if (arg1 != nullptr)
    {
        __m128 delta = _mm_sub_ps(_mm_load_ps(arg1->location), _mm_load_ps(apSelf->location));
        float dx = delta.m128_f32[0];
        float dy = delta.m128_f32[1];
        kheadingToTarget.direction.m128_f32[0] = dx;
        kheadingToTarget.direction.m128_f32[1] = dy;
        kheadingToTarget.direction.m128_f32[2] = delta.m128_f32[2];
        if (dx == zero && dy == zero)
            return zero;

        float angle = NiPoint3_GetZAngleFromVector(&kheadingToTarget.direction);
        float halfTurn = real_43340000;
        angle = angle - self->angleZ;
        angle = angle * RAD_TO_DEG_BGSTESObjectREFRBindings;
        if (angle > halfTurn)
            return fmodf_2(angle - real_c3340000, real_43b40000) - halfTurn;
        if (angle < real_c3340000)
            return fmodf_2(angle - real_c3340000, real_43b40000) + halfTurn;
        return angle;
    }

    BSScript_ICachedErrorMessage_ctor(&kheadingToTarget.error);
    kheadingToTarget.error.vftable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    kheadingToTarget.error.message = str_Cannot_get_the_heading_angle_to_a_None_o;
    BSFixedString_ctor(&kheadingToTarget.error.sCachedValue);

    // PostCachedErrorToLogger lives at vtable slot 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, int))vm->__vftable[60])(
        vm, &kheadingToTarget.error, stackID, 2);

    BSFixedString_dtor(&kheadingToTarget.error.sCachedValue);
    BSScript_ICachedErrorMessage_dtor(&kheadingToTarget.error);
    return zero;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetHeadingAngle

// @f4 0x141407970  game/script/bindings/BGSTESObjectREFRBindings.cpp:5609
namespace ns_GameScript_mem_ObjectReference_GetValuePercentage {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct IVirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct ActorValueOwner {
    virtual void Slot00() {}
    virtual float GetCurrentValue(void* actorValue) { return 0.0f; }
    virtual float GetBaseValue(void* actorValue) { return 0.0f; }
};

struct ObjectReferenceStandIn {
    unsigned char field_00[0x58];
    ActorValueOwner valueOwner;
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern float real_3f800000;

// Papyrus native: returns the current value of an actor value as a fraction of its base value.
float GameScript_mem_ObjectReference_GetValuePercentage(IVirtualMachine* apVM, unsigned int auiStackID, ObjectReferenceStandIn* apSelf, void* arg1)
{
    float result = 0.0f;
    if (arg1 != 0) {
        ActorValueOwner* owner = &apSelf->valueOwner;
        float baseValue = owner->GetBaseValue(arg1);
        if (baseValue != 0.0f) {
            result = owner->GetCurrentValue(arg1) / baseValue;
        } else {
            result = real_3f800000;
        }
    } else {
        CachedErrorMessageImpl errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        errorMessage.message = "Cannot GetValuePercentage with None ActorValue";
        BSFixedString_ctor(&errorMessage.name);
        apVM->LogError(&errorMessage, auiStackID, 2);
        BSFixedString_dtor(&errorMessage.name);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
    return result;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetValuePercentage

// @f4 0x141407cc0  game/script/bindings/BGSTESObjectREFRBindings.cpp:5741
namespace ns_BGSTESObjectREFRBindings_lambda_a27eebe4_operator_call {
class TESObjectREFR;
template<class I> class BSPointerHandleSmartPointer {
public:
    BSPointerHandleSmartPointer(TESObjectREFR* p) : m_ptr(p) {}
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer& o) : m_ptr(o.m_ptr) {}
    ~BSPointerHandleSmartPointer() { }
    TESObjectREFR* m_ptr;
};
template<class T, class A> class BSTArray {
public:
    template<class U> unsigned int Add(U);
};
struct Arg {};
class Cond { void* vptr; public:
    float get() { return ((float(*)(Cond*))(*(void***)this)[3])(this); }
    float check(Arg* a) { return ((float(*)(Cond*, Arg*))(*(void***)this)[1])(this, a); }
};
class TESObjectREFR {
public:
    char pad0[0x28];
    volatile long refCount;
    char pad1[0x2b];
    Cond cond;   // +0x58
};
class State { public: void* array; char pad[8]; unsigned int mode; }; // mode +0x10
class Holder { public: TESObjectREFR* refr; };
class Lambda {
public:
    State* state;       // +0x00
    Holder* holder;     // +0x08
    int* counter1;      // +0x10
    int* counter2;      // +0x18
};

struct WC { int* p; };

// src: PC_PDB_2019 0x141407cc0
int BGSTESObjectREFRBindings_lambda_a27eebe4_operator_call(Lambda* self, Arg* arInfo)
{
    Holder* holder = self->holder;
    WC c1w = { self->counter1 };
    State* st = self->state;
    TESObjectREFR* refr = holder->refr;
    Cond* cond = &refr->cond;
    int result = 1;
    float v1 = cond->get();
    if (v1 != 0.0f) {
        ++*c1w.p;
        if (st->mode != 0) {
            float v2 = cond->check(arInfo);
            float diff = v2 - v1;
            if (st->mode == 1) {
                if (diff == 0.0f) goto ok;
            } else {
                if (diff != 0.0f) goto ok;
            }
        }
    } else goto ok;
    if (self->state->mode >= 2) { ++*self->counter2; goto ok; }
    {
        TESObjectREFR* refr2 = self->holder->refr;
        if (refr2) _InterlockedIncrement(&refr2->refCount);
        typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > Handle;
        Handle h(refr2);
        ((BSTArray<TESObjectREFR*, BSScrapArrayAllocator>*)self->state->array)->Add(h);
        result = 0;
    }
ok:
    return result;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_a27eebe4_operator_call

// @f4 0x14140fdb0  game/script/bindings/BGSTESObjectREFRBindings.cpp:8884
namespace ns_GameScript_mem_ObjectReference_SetValue {
class ActorValueInfo;
class TESFile;




// src: PC_PDB_2019 (memory manager members)
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (string types in the formatting symbols)
class DynamicMemoryManagementPol
{
public:
    static void Deallocate(char* string)
    {
        if (string)
            MemoryManager::GetSingleton()->Deallocate(string, false);
    }
};

template <class Char, int MaxLength, class MemoryPolicy>
class BSStringT
{
public:
    BSStringT() : pString(nullptr), usLength(0), usMaxLength(0) {}

    Char* GetBuffer() const { return pString; }


private:
    Char* pString;
    unsigned short usLength;
    unsigned short usMaxLength;
};

class BSString : public BSStringT<char, -1, DynamicMemoryManagementPol>
{};

int FormatBSString(BSString* string, const char* format, ...);

// src: PC_PDB_2019 (actor value form layout)
namespace ActorValue
{
enum AVType : int;
}

class ActorValueOwner;
class ActorValueInfo : public TESForm, public TESFullName, public TESDescription
{
public:
    bool IsEnumerated() const
    {
        return (uFlags / 4u) % 2u != 0;
    }

    std::function<void(Actor*, const ActorValueInfo&, float, float, Actor*)> pModifiedCallback;
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
    const ActorValueInfo* pDependentActorValues[15];
    std::function<float(const ActorValueOwner*, const ActorValueInfo&)> pDerivationFunction;
    const char* sEnumNames[10];
    BGSLocalizedString strAbbreviation;
    int iOldActorValue;
    unsigned int uFlags;
    ActorValue::AVType eAVType;
    unsigned int uiNumDependentActorValues;
    unsigned int uiEnumCount;
};

// src: PC_PDB_2019 (actor value accessor symbols)

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& info) const;
    virtual float GetBaseActorValue(const ActorValueInfo& info) const;
    virtual void SetBaseActorValue(const ActorValueInfo& info, float value);
    virtual void ModBaseActorValue(const ActorValueInfo& info, float amount);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER modifier, const ActorValueInfo& info, float amount);
    virtual float GetModifier(ACTOR_VALUE_MODIFIER modifier, const ActorValueInfo& info) const;
    virtual void RestoreActorValue(const ActorValueInfo& info, float amount);
    virtual void SetActorValue(const ActorValueInfo& info, float value);
};



struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
struct Event;
}



// src: PC_PDB_2019 (base classes through ActorValueOwner)
class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner
{};

namespace BSScript
{
// src: PC_PDB_2019 (cached error message interface)
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();

    virtual const BSFixedString& GetErrorMessage() const = 0;
};

namespace Internal
{
// src: RTTI (cached message template)
template <class Message>
class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    explicit CachedErrorMessageImpl(Message message) : message(message) {}

    virtual const BSFixedString& GetErrorMessage() const;

private:
    Message message;
    BSFixedString cachedText;
};
}

class ErrorLogger
{
public:
    enum Severity
    {
        kError = 2 // src: reasoned name (severity for invalid native calls)
    };
};

// src: PC_PDB_2019 (virtual machine logger signature)
class IVirtualMachine
{
private:
    // Unmapped interface entries before the stack-aware logger.
    virtual ~IVirtualMachine();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual void Reserved23();
    virtual void Reserved24();
    virtual void Reserved25();
    virtual void Reserved26();
    virtual void Reserved27();
    virtual void Reserved28();
    virtual void Reserved29();
    virtual void Reserved30();
    virtual void Reserved31();
    virtual void Reserved32();
    virtual void Reserved33();
    virtual void Reserved34();
    virtual void Reserved35();
    virtual void Reserved36();
    virtual void Reserved37();
    virtual void Reserved38();
    virtual void Reserved39();
    virtual void Reserved40();
    virtual void Reserved41();
    virtual void Reserved42();
    virtual void Reserved43();
    virtual void Reserved44();
    virtual void Reserved45();
    virtual void Reserved46();
    virtual void Reserved47();
    virtual void Reserved48();
    virtual void Reserved49();
    virtual void Reserved50();
    virtual void Reserved51();
    virtual void Reserved52();
    virtual void Reserved53();
    virtual void Reserved54();
    virtual void Reserved55();
    virtual void Reserved56();
    virtual void Reserved57();
    virtual void Reserved58();
    virtual void Reserved59();

public:
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message, unsigned int stackID,
                                        ErrorLogger::Severity severity) const;
};
}

void GameScript_LogOPError(const ActorValueInfo* info, const char* message,
                   BSScript::IVirtualMachine* vm, unsigned int stackID);

// src: reasoned name (storage for a deferred string diagnostic)
struct LiteralErrorMessage
{
    const void* dispatchTable;
    const char* message;
    const char* cachedText;
};

extern const char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_empty[];
extern "C" void BSScript_ICachedErrorMessage_ctor(LiteralErrorMessage* error);
extern "C" void BSScript_ICachedErrorMessage_dtor(LiteralErrorMessage* error);
extern "C" void BSFixedString_ctor(const char** text);
extern "C" void BSFixedString_dtor(const char** text);

namespace GameScript
{
namespace
{
// src: PC_PDB_2019 0x14140fdb0
void mem_ObjectReference_SetValue(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                                  TESObjectREFR* apSelf, const ActorValueInfo* arg1, float arg2)
{
    if (arg1)
    {
        if (arg1->IsEnumerated() &&
            (arg2 != static_cast<float>(static_cast<int>(arg2)) ||
             arg2 >= static_cast<float>(arg1->uiEnumCount)))
        {
            BSString strerror;
            FormatBSString(&strerror, "- attempt made to set illegal value (%.2f).", arg2);
            char* message = strerror.GetBuffer();
            GameScript_LogOPError(arg1, message ? message : str_empty, apVM, auiStackID);
            DynamicMemoryManagementPol::Deallocate(message);
            return;
        }

        return apSelf->SetActorValue(*arg1, arg2);
    }
    else
    {
        LiteralErrorMessage error;
        BSScript_ICachedErrorMessage_ctor(&error);
        error.dispatchTable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        error.message = "Cannot SetValue with None ActorValue";
        BSFixedString_ctor(&error.cachedText);
        apVM->PostCachedErrorToLogger(reinterpret_cast<const BSScript::ICachedErrorMessage&>(error), auiStackID,
                                     BSScript::ErrorLogger::kError);
        BSFixedString_dtor(&error.cachedText);
        BSScript_ICachedErrorMessage_dtor(&error);
    }
}
}
}
}   // namespace ns_GameScript_mem_ObjectReference_SetValue

// @f4 0x14141bc40  game/script/bindings/BGSTESObjectREFRBindings.cpp:5776
namespace ns_GameScript_GetWorkshopResourceObjectsLinkedRefChildVisitor_CheckItem_lambda_de9c7ddf {
class ActorValueInfo;

// src: PC_PDB_2019 (ActorValueOwner)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo);
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    char pad000[0x58];
    ActorValueOwner kActorValueOwner;
};

// Adds the ref to the result list.  src: reasoned (lambda in BGSTESObjectREFRBindings.cpp)
struct AddResourceObjectFunctor
{
    void* pResults;
};

namespace GameScript
{
// Visits linked-ref children of a workshop and keeps the resource objects.  src: PC_PDB_2019 (`anonymous namespace'::GetWorkshopResourceObjectsLinkedRefChildVisitor)
class GetWorkshopResourceObjectsLinkedRefChildVisitor
{
public:
    enum RESOURCE_FILTER
    {
        kAll = 0,
        kDamaged = 1,
        kUndamaged = 2
    };

    template <class F> bool CheckItem(TESObjectREFR& arItem, const ActorValueInfo& arInfo, const F& arFunctor);

    void* pVTable;
    void* pUnknown08;
    RESOURCE_FILTER eFilter;
};

// src: PC_PDB_2019 0x14141bc40
template <>
bool GetWorkshopResourceObjectsLinkedRefChildVisitor::CheckItem<AddResourceObjectFunctor>(TESObjectREFR& arItem, const ActorValueInfo& arInfo, const AddResourceObjectFunctor& arFunctor)
{
    bool bResult = false;
    ActorValueOwner& rOwner = arItem.kActorValueOwner;
    float fBaseValue = rOwner.GetBaseActorValue(arInfo);
    if (fBaseValue != 0.0f)
    {
        bResult = true;
        if (eFilter != kAll)
        {
            float fDamage = rOwner.GetActorValue(arInfo) - fBaseValue;
            if (eFilter == kDamaged)
                bResult = fDamage != 0.0f;
            else
                bResult = fDamage == 0.0f;
        }
    }
    return bResult;
}
} // namespace GameScript
}   // namespace ns_GameScript_GetWorkshopResourceObjectsLinkedRefChildVisitor_CheckItem_lambda_de9c7ddf

// @f4 0x14141bcd0  game/script/bindings/BGSTESObjectREFRBindings.cpp:5776
namespace ns_GameScript_GetWorkshopResourceObjectsLinkedRefChildVisitor_CheckItem_lambda_d3f89d16 {
class ActorValueInfo;

struct ActorValueOwner
{
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& info) const;
    virtual float GetBaseActorValue(const ActorValueInfo& info) const;
};

class TESFileArray;
struct TESObjectREFR
{
    const void* formVtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    const void* handleRefVtable;
    uint32_t m_uiRefCount;
    const void* activeGraphEventSink;
    const void* animationEventSink;
    const void* inventoryEventSink;
    const void* animationManagerHolder;
    const void* keywordInterface;
    ActorValueOwner values;
};

struct GetWorkshopResourceObjectsLinkedRefChildVisitor
{
    uintptr_t unk00;
    uintptr_t unk08;
    uint32_t uiOption;

    bool GameScript_GetWorkshopResourceObjectsLinkedRefChildVisitor_CheckItem_lambda_d3f89d16(const TESObjectREFR& ref, const ActorValueInfo& info,
                       uint32_t* const& count) const;
};

bool GetWorkshopResourceObjectsLinkedRefChildVisitor::GameScript_GetWorkshopResourceObjectsLinkedRefChildVisitor_CheckItem_lambda_d3f89d16(const TESObjectREFR& arItem, const ActorValueInfo& arInfo,
                                     uint32_t* const& arFunctor) const
{
    const float base = arItem.values.GetBaseActorValue(arInfo);
    bool matches = base != 0.0f;
    if (matches) {
        ++*arFunctor;
        if (uiOption) {
            const float change = arItem.values.GetActorValue(arInfo) - base;
            matches = uiOption == 1 ? change != 0.0f : change == 0.0f;
        }
    }
    return matches;
}
}   // namespace ns_GameScript_GetWorkshopResourceObjectsLinkedRefChildVisitor_CheckItem_lambda_d3f89d16
