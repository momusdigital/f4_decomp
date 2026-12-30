// Functions of game/magic/SummonCreatureEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "Actor.h"
#include <new>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "Setting.h"
#include <atomic>
#include "shared/Collector.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "BSFixedString.h"
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/IAnimationStreamWrite.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "BSTEventSink.h"
#include "shared/Form.h"
#include "types/NiControllerManager.h"
#include "NiObjectNET.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadGameSubBuffer.h"
#include "types/NiNode.h"
#include "types/SimpleAnimationGraphManagerHolder.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ReferenceEffect.h"
#include "types/NiCamera.h"
#include "enums/BSContainer.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c85120  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SummonCreatureEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool SummonCreatureEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_SummonCreatureEffect_lambda_3917b636_operator_call

// @f4 0x140c85170  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SummonCreatureEffect_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SummonCreatureEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_SummonCreatureEffect_lambda_4b841932_operator_call

// @f4 0x140c851c0  game/magic/SummonCreatureEffect.cpp:399
namespace ns_SummonCreatureEffect_ctor {
void ActiveEffect_ctor(char*);
extern char SummonCreatureEffect_vftable[];
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* SummonCreatureEffect_ctor(char* self)
{
    ActiveEffect_ctor(self);
    *reinterpret_cast<char**>(self) = SummonCreatureEffect_vftable;
    *reinterpret_cast<uint32_t*>((self + 0xB0)) = 0;
    *reinterpret_cast<char**>((self + 0xB8)) = 0;
    *reinterpret_cast<uint16_t*>((self + 0xC0)) = static_cast<uint16_t>(0);
    *((self + 0xC2)) = static_cast<uint8_t>(0);
    float value2 = NiPoint3_ZERO;
    *reinterpret_cast<float*>((self + 0x98)) = value2;
    float value3 = NiPoint3_ZERO_y;
    *reinterpret_cast<float*>((self + 0x9C)) = value3;
    float value4 = NiPoint3_ZERO_z;
    *reinterpret_cast<float*>((self + 0xA0)) = value4;
    float value5 = NiPoint3_ZERO;
    *reinterpret_cast<float*>((self + 0xA4)) = value5;
    float value6 = NiPoint3_ZERO_y;
    *reinterpret_cast<float*>((self + 0xA8)) = value6;
    float value7 = NiPoint3_ZERO_z;
    *reinterpret_cast<float*>((self + 0xAC)) = value7;
    return self;
}
}   // namespace ns_SummonCreatureEffect_ctor

// @f4 0x140c85270  game/magic/SummonCreatureEffect.cpp:406
namespace ns_SummonCreatureEffect_dtor {
extern const unsigned char SummonCreatureEffect_vftable[];

// SummonPlacementEffect: reference-counted effect object held by NiPointer.
struct SummonPlacementEffect
{
    virtual void Unk00();      // vtable slot 0
    virtual void DeleteThis(); // vtable slot 1
    volatile long m_uiRefCount; // +0x08
};

// ActiveEffect: reference-counted magic effect base class.
// src: PDB 1.10.155
struct ActiveEffect
{
    void *__vftable;                       // +0x00
    char m_pad08[0xB0];                    // +0x08
    SummonPlacementEffect *spSummonVisual; // +0xB8 (NiPointer object pointer)
};

void ActiveEffect_ClearTarget(ActiveEffect *self); // ActiveEffect::ClearTarget
void ActiveEffect_dtor(ActiveEffect *self); // ActiveEffect::~ActiveEffect

// src: PDB 1.10.155
void SummonCreatureEffect_dtor(ActiveEffect *self) // SummonCreatureEffect::~SummonCreatureEffect
{
    self->__vftable = (void *)SummonCreatureEffect_vftable;
    ActiveEffect_ClearTarget(self);
    SummonPlacementEffect *pObject = self->spSummonVisual;
    if (pObject != nullptr &&
        _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
        pObject->DeleteThis();
    ActiveEffect_dtor(self);
}
}   // namespace ns_SummonCreatureEffect_dtor

// @f4 0x140c852c0  game/magic/SummonCreatureEffect.cpp:412
void ActiveEffect_ClearTargetImpl(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void SummonCreatureEffect_ClearTargetImpl(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0xB8));
    if (value1 != 0) {
        *reinterpret_cast<char**>((value1 + 0x30)) = 0;
    }
    char* value2 = *reinterpret_cast<char**>((self + 0x58));
    if (value2 != 0) {
        char* value3 = *reinterpret_cast<char**>(value2);
        (*reinterpret_cast<void (***)(char*, char*)>(value2))[5](value2, self);
    }
    ActiveEffect_ClearTargetImpl(self);
}

// @f4 0x140c85310  game/magic/SummonCreatureEffect.cpp:430
namespace ns_SummonCreatureEffect_Instantiate {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The thread's current allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// Switches the thread's allocation context for a scope.  src: reasoned name
struct AllocationContextScope {
    uint32_t saved;

    AllocationContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~AllocationContextScope() { etMemContextS = saved; }
};

// src: reasoned name
struct Owner;
// src: reasoned name
struct Source;
// src: reasoned name
struct Settings;
// The created object (0xc8 bytes).  src: reasoned name
struct Created;

Created* SummonCreatureEffect_ctor(void* memory, Owner* owner, Source* source, Settings* settings) throw();

// Creates the object in allocation context 0x5c.
Created* SummonCreatureEffect_Instantiate(Owner* apCaster, Source* apSpell, Settings* apEffect)
{
    AllocationContextScope scope(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xc8, 0, false);
    return memory ? SummonCreatureEffect_ctor(memory, apCaster, apSpell, apEffect) : 0;
}
}   // namespace ns_SummonCreatureEffect_Instantiate

// @f4 0x140c85720  game/magic/SummonCreatureEffect.cpp:505
namespace ns_SummonCreatureEffect_Finish {
struct ReferenceEffect {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
};
struct vc1 {
    virtual void s0();
    virtual void* s1();
};

extern unsigned char BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager[];
extern unsigned char TaskQueueInterface_pInstance[];
__int64 BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(__int64, __int64);
__int64 BGSDynamicPersistenceManager_DemoteReference(__int64, __int64, __int64, int);
__int64 MagicTarget_GetTargetAsActor(__int64);
void TaskQueueInterface_QueueSet3DNull(__int64, __int64);
void Actor_Kill(__int64, int, float, unsigned char, unsigned char);
int Actor_GetProcessLevel(__int64);
void Actor_CleanupCommandedActor(__int64, __int64);
void AIProcess_FadeAndDelete(__int64, __int64);

void SummonCreatureEffect_Finish(__int64 self)
{
    __int64 v1004;
    __int64 v1005;
    __int64 targetAsActor;
    __int64 v1019;
    unsigned int v1020;
    __int64 v1036;
    unsigned int v1037;
    unsigned int v1038;
    __int64 v1039;
    unsigned int processLevel;
    __int64 v1053;
    unsigned int v1054;
    __int64 v1055;
    unsigned char v1060;
    float v1069;
    unsigned char v1070;
    unsigned int v1071;
    __int64 v1072;
    __int64 v1086;
    __int64 v1087;
    __int64 v1101;
    __int64 v1102;
    __int64 v1116;
    __int64 v1117;
    __int64 v1131;
    unsigned char v1132;
    __int64 v1133;
    __int64 v1147;
    __int64 v1148;
    __int64 v1162;
    unsigned int v1163;
    __int64 v1164;
    __int64 v1165;
    __int64 v1178;
    __int64 v1194;
    unsigned char t7;
    __int64 t37;
    unsigned int t39;
    int count;
    v1004 = (__int64)((__int64)(self));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 88));
    if (v1005 != (__int64)0) {
        targetAsActor = (__int64)MagicTarget_GetTargetAsActor((__int64)(v1005));
        v1019 = (__int64)(targetAsActor);
    } else {
        v1019 = (unsigned int)((unsigned int)0);
    }
    v1020 = (unsigned int)(*(int*)((char*)(v1004) + 176));
    {
        int v_lh0;
        __int64 spsummonedCreature;
        __int64 v1021;
        __int64 v1022;
        v1021 = (__int64)((__int64)&spsummonedCreature);
        v1022 = (__int64)((__int64)&v_lh0);
        v_lh0 = (int)(v1020);
        spsummonedCreature = (__int64)((__int64)0);
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2((__int64)(v1022), (__int64)(v1021));
        v1036 = (__int64)(spsummonedCreature);
    }
    if (v1036 != (__int64)0) {
        if (v1019 != (__int64)0) {
            v1037 = (unsigned int)(*(int*)((char*)(v1036) + 16));
            v1038 = (unsigned int)(v1037 >> (unsigned char)5);
            t7 = (unsigned char)((unsigned char)(v1038) & (unsigned char)1);
            if (t7 == (unsigned char)0) {
                if ((__int64)*(__int64*)((char*)(v1036) + 768) != (__int64)0) {
                    v1039 = (__int64)(v1036);
                    processLevel = (int)Actor_GetProcessLevel((__int64)(v1039));
                    if (processLevel == (unsigned int)0) {
                        v1053 = (__int64)(*(__int64*)((char*)(v1036)));
                        v1054 = (unsigned int)((unsigned int)0);
                        v1055 = (__int64)(v1036);
                        v1060 = (unsigned char)((unsigned char (*)(__int64, int))(*(__int64*)((char*)(v1053) + 1536)))((__int64)(v1055), (int)((int)(v1054)));
                        if (v1060 == (unsigned char)0) {
                            v1069 = (float)((float)0);
                            v1070 = (unsigned char)((unsigned char)1);
                            v1071 = (unsigned int)((unsigned int)0);
                            v1072 = (__int64)(v1036);
                            Actor_Kill((__int64)(v1072), (int)((int)(v1071)), (float)(v1069), (unsigned char)(v1070), (unsigned char)(v1060));
                        }
                        v1086 = (__int64)(*(__int64*)((char*)(v1036) + 768));
                        v1087 = (__int64)(v1036);
                        AIProcess_FadeAndDelete((__int64)(v1086), (__int64)(v1087));
                        v1101 = (__int64)(v1004);
                        v1102 = (__int64)(v1036);
                        Actor_CleanupCommandedActor((__int64)(v1102), (__int64)(v1101));
                        goto LocalL;
                    }
                }
                v1116 = (__int64)(v1004);
                v1117 = (__int64)(v1036);
                Actor_CleanupCommandedActor((__int64)(v1117), (__int64)(v1116));
                v1131 = (__int64)(*(__int64*)((char*)(v1036)));
                v1132 = (unsigned char)((unsigned char)1);
                v1133 = (__int64)(v1036);
                ((void (*)(__int64, unsigned char))(*(__int64*)((char*)(v1131) + 320)))((__int64)(v1133), (unsigned char)(v1132));
                v1147 = (__int64)((__int64)(*(__int64*)TaskQueueInterface_pInstance));
                v1148 = (__int64)(v1036);
                TaskQueueInterface_QueueSet3DNull((__int64)(v1147), (__int64)(v1148));
            }
            LocalL:;
            v1162 = (__int64)((__int64)(*(__int64*)BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager));
            v1163 = (unsigned int)((unsigned int)0);
            v1164 = (__int64)(v1019);
            v1165 = (__int64)(v1036);
            BGSDynamicPersistenceManager_DemoteReference((__int64)(v1162), (__int64)(v1165), (__int64)(v1164), (int)((int)(v1163)));
        }
    }
    v1178 = (__int64)(*(__int64*)((char*)(v1004) + 184));
    if (v1178 != (__int64)0) {
        ((ReferenceEffect*)(v1178))->s42();
    }
    if (v1036 != (__int64)0) {
        v1194 = (__int64)(v1036 + (__int64)32);
        t37 = (__int64)((__int64)&*(int*)((char*)(v1194) + 8));
        count = _InterlockedDecrement((long*)(t37));
        t39 = (unsigned int)((unsigned int)(count) & (unsigned int)1023);
        if (t39 == (unsigned int)0) {
            ((void (*)(__int64))(*(void***)v1194)[1])(v1194);
        }
    }
}
}   // namespace ns_SummonCreatureEffect_Finish

// @f4 0x140c85880  game/magic/SummonCreatureEffect.cpp:556
namespace ns_SummonCreatureEffect_Update {
class BSHandleRefObject : public NiRefObject {
public:
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  T* operator->() const { return ptr; }
  operator T*() const { return ptr; }
  NiPointer() throw() : ptr(0) {}

  void Release() throw() {
    T* old = ptr;
    ptr = 0;
    if (old) old->Release();
  }
  void Set(T *value) throw() {
    if (ptr != value) {
      T *old = ptr;
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class Actor;
class ActiveEffect;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
class NiNode;
class TESObjectCELL { public: NiNode* Get3D() const throw(); };
class TESObjectREFR : public TESForm, public BSHandleRefObject {
    char eventSources[0xb8 - 0x30];
public:
    TESObjectCELL* pParentCell;
    char referenceData[0x10a - 0xc0];
    unsigned char eModelState;
    bool IsDead(bool notEssential) throw() {
        struct Methods { void* earlierSlots[192]; bool (*IsDead)(TESObjectREFR*, bool) throw(); };
        return (*reinterpret_cast<Methods**>(this))->IsDead(this, notEssential);
    }
};
class AIProcess { public: void SetCommandingActor(ActorHandle, Actor*, ActiveEffect*) throw(); };
class Actor : public TESObjectREFR {
    char actorData[0x300 - sizeof(TESObjectREFR)];
public:
    AIProcess* pCurrentProcess;
    void UpdateCommandedActor(Actor*, ActiveEffect*) throw();
    bool IsBeingRidden() const throw();
    ActorHandle GetCommandingActor() const throw();
    ActorHandle GetActorHandle() throw();
    void StartBeingSummoned() throw();
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  // @f4-second-body 0x140023870
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

class NiNode {
    char sceneGraphData[0x120];
public:
    struct ChildArray {
        void* vtable;
        NiNode** data;
        unsigned short capacity, size;
        NiNode* GetAt(unsigned short index) const { return index < size ? data[index] : 0; }
    } m_kChildren;
};
class SummonPlacementEffect : public NiRefObject {
    char referenceEffect[0x80 - sizeof(NiRefObject)];
public:
    class NiAVObject* spArtObject3D;
    void* LoadedDataSubBuffer;
    class BGSArtObjectCloneTask* spCloneTask;
    bool bAnimationComplete;
    void Release() throw() { DecRefCount(); }
};
extern void AttachPlacementVisual(SummonPlacementEffect*, NiNode*) throw();
extern float fMagicSummonMaxAppearTime_uValue_str;
class MagicTarget { public: Actor* GetTargetAsActor() throw(); };
class ActiveEffect {
public:
    virtual ~ActiveEffect();
    char effectControllerAndSource[0x58 - 8];
    MagicTarget* pTarget;
    class TESBoundObject* pSource;
    void* pHitEffects;
    class MagicItem* pDisplacementSpell;
    float fElapsedSeconds, fDuration, fMagnitude;
    unsigned uiFlags, eConditionStatus;
    unsigned short usUniqueID;
    int eCastingSource;
    void Dispel(bool) throw();
    bool IsExpired() const throw();
};
class SummonCreatureEffect : public ActiveEffect {
    NiPoint3 AppearLocation, AppearRotation;
    ActorHandle hSummonedCreature;
    NiPointer<SummonPlacementEffect> spSummonVisual;
    bool bPlacement, bSummonStarted, bSummonVisualPlaced;
public:
    virtual void Update(float);
    void DoSummon() throw();
};
// src: PC_PDB_2019 0x140c85880
void SummonCreatureEffect::Update(float) {
    Actor* owner = pTarget ? pTarget->GetTargetAsActor() : 0;
    if (!spSummonVisual.ptr && !bSummonVisualPlaced) {
        Dispel(false);
        return;
    }
    if (spSummonVisual.ptr && !spSummonVisual.ptr->spArtObject3D && !bSummonVisualPlaced)
        return;
    if (!bSummonVisualPlaced) {
        bSummonVisualPlaced = true;
        NiNode* root = owner->pParentCell->Get3D();
        NiNode* parent = root ? root->m_kChildren.GetAt(4) : 0;
        AttachPlacementVisual(spSummonVisual.ptr, parent);
    } else if (spSummonVisual.ptr && spSummonVisual.ptr->bAnimationComplete) {
        spSummonVisual.Set(0);
    }

    NiPointer<Actor> spsummonedCreature;
    ActorManager::GetSmartPointer(ActorHandle(hSummonedCreature), spsummonedCreature);

    if (owner && (!bPlacement || (spsummonedCreature && !spsummonedCreature->IsDead(false)))) {
        if (!(fElapsedSeconds < fMagicSummonMaxAppearTime_uValue_str) && !bPlacement)
            DoSummon();
        if (spsummonedCreature && !spsummonedCreature->IsDead(false)) {
            if (bSummonStarted) {
                spsummonedCreature->UpdateCommandedActor(owner, this);
                if (spsummonedCreature->IsBeingRidden() && IsExpired())
                    fElapsedSeconds *= 0.9f;
            } else {
                if (spsummonedCreature->pCurrentProcess &&
                    spsummonedCreature->GetCommandingActor().value == BSUntypedPointerHandle_21_5_hNull.value) {
                    ActorHandle hownerActor = owner->GetActorHandle();
                    spsummonedCreature->pCurrentProcess->SetCommandingActor(
                        hownerActor, spsummonedCreature, this);
                }
                if (spsummonedCreature->eModelState == 2) {
                    spsummonedCreature->StartBeingSummoned();
                    bSummonStarted = true;
                }
            }
        }
    } else {
        Dispel(false);
    }
    spsummonedCreature.Release();
}
}   // namespace ns_SummonCreatureEffect_Update

// @f4 0x140c86750  game/magic/SummonCreatureEffect.cpp:830
namespace ns_SummonCreatureEffect_FinishLoadGame {
class BGSLoadFormBuffer;
struct SummonCreatureEffect;
struct SummonPlacementEffect;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct NiRefObject;

class MagicTarget;
struct SummonCreatureEffect
{
    uint8_t pad0[0x58];
    MagicTarget* pTarget; // +0x58
    uint8_t pad60[0x50];
    int hSummonedCreature_iBits; // +0xb0
    uint8_t padb4[0x4];
    SummonPlacementEffect* spSummonVisual_m_pObject; // +0xb8
    uint8_t padc0[0x2];
    unsigned char bSummonVisualPlaced; // +0xc2
};

struct SummonPlacementEffect
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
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
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual void Update();
    virtual void Get3D();
    virtual void GetManagerHandlesSaveLoad();
    virtual void GetClearWhenCellIsUnloaded();
    virtual void GetType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void* FinishLoadGame(void*);
};

struct Object3
{
    uint8_t pad0[0x300];
    void* m300; // +0x300
};

struct Object4
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};

struct Object5
{
    uint8_t pad0[0x300];
    void* m300; // +0x300
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int BSUntypedPointerHandle_21_5_hNull;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
int BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(void*, Object4*);
void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);
void* ActiveEffect_FinishLoadGame(void*, void*);
Object4* MagicTarget_GetTargetAsActor(void*);
void* Actor_InitCommandedActor(void*, Object4*, void*);
void* AIProcess_SetCommandingActor(void*, void*, void*, void*);
void* ProcessLists_AddTempEffect(void*, void*);

void SummonCreatureEffect_FinishLoadGame(SummonCreatureEffect* apThis, BGSLoadFormBuffer* apLoadGameBuffer)
{
    Object3* spsummonedCreature;
    int tmp2;
    int tmp3;
    Object6* value18;
    void* result;
    Object4* result2;
    int value5;
    void* result3;
    void* result4;
    void* result5;
    void* value9;
    int result6;
    void* result7;
    void* value14;
    void* result8;
    NiRefObject* sub;
    long result9;
    void* result10;
    result = ActiveEffect_FinishLoadGame(apThis, apLoadGameBuffer);
    Object4* value4;
    if (apThis->pTarget != 0)
    {
        result2 = MagicTarget_GetTargetAsActor(apThis->pTarget);
        value4 = result2;
    }
    else
    {
        value4 = 0;
    }
    tmp2 = apThis->hSummonedCreature_iBits;
    value5 = apThis->hSummonedCreature_iBits;
    spsummonedCreature = 0;
    result3 = BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&tmp2, &spsummonedCreature);
    void* value17;
    if (apThis->spSummonVisual_m_pObject != 0)
    {
        result4 = apThis->spSummonVisual_m_pObject->FinishLoadGame(apLoadGameBuffer);
        result5 = ProcessLists_AddTempEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, apThis->spSummonVisual_m_pObject);
        if (value4 != 0)
        {
            apThis->bSummonVisualPlaced = 0;
        }
        if (spsummonedCreature == 0)
        {
            return;
        }
        if (spsummonedCreature->m300 == 0)
        {
            value18 = (Object6*)spsummonedCreature;
            goto L_ed;
        }
        Object5* value12;
        if (value4 != 0 && (value4->m28 & 0x3ff) == 0)
        {
            tmp3 = BSUntypedPointerHandle_21_5_hNull;
            value12 = (Object5*)spsummonedCreature;
        }
        else
        {
            value9 = spsummonedCreature;
            result6 = BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&tmp3, value4);
            value12 = (Object5*)value9;
        }
        result7 = AIProcess_SetCommandingActor(value12->m300, &tmp3, value12, apThis);
        value17 = value12;
    }
    else
    {
        if (spsummonedCreature == 0)
        {
            return;
        }
        value14 = spsummonedCreature;
        result8 = Actor_InitCommandedActor(spsummonedCreature, value4, apThis);
        value17 = value14;
    }
    value18 = (Object6*)value17;
    L_ed: ;
    sub = (NiRefObject*)&value18->m20;
    result9 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
    if (((result9 - 1) & 0x3ff) == 0)
    {
        result10 = sub->DeleteThis();
    }
}
}   // namespace ns_SummonCreatureEffect_FinishLoadGame

// @f4 0x140c86870  game/magic/SummonCreatureEffect.cpp:862
namespace ns_SummonCreatureEffect_HandleEvent {
// Handles an animation event: summons when the event is the one held in a global string.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 BSFixedString.h (RTTI names it as a template argument); compared by its data pointer
class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const char* data;
};

extern BSFixedString PlaceActorTagC;   // the event that summons

// src: RTTI (SummonCreatureEffect)
class SummonCreatureEffect
{
public:
    virtual ~SummonCreatureEffect();
    void HandleEvent(const BSFixedString& event);
    void DoSummon();   // summons
};

void SummonCreatureEffect::HandleEvent(const BSFixedString& arEvent)
{
    if (arEvent == PlaceActorTagC)
        DoSummon();
}
}   // namespace ns_SummonCreatureEffect_HandleEvent

// @f4 0x140c86890  game/ai/AIProcess.h:1380
void* SummonCreatureEffect_lambda_ea480e74_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x140c868a0  game/ai/AIProcess.h:1380
namespace ns_SummonCreatureEffect_lambda_ea480e74_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* object);

// Passes the object held in the slot to BSTArray_EquippedItem_BSScrapArrayAllocator_Add and reports success.
int SummonCreatureEffect_lambda_ea480e74_operator_call(void** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_SummonCreatureEffect_lambda_ea480e74_operator_call

// @f4 0x140c868d0  game/ai/AIProcess.h:1395
namespace ns_SummonCreatureEffect_lambda_be62b537_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int SummonCreatureEffect_lambda_be62b537_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_SummonCreatureEffect_lambda_be62b537_operator_call

// @f4 0x140c868f0  game/magic/SummonCreatureEffect.cpp:141
namespace ns_SummonPlacementEffect_ctor_NiPoint3 {
struct ActiveEffectReferenceEffectController;
struct WorldReference;

struct ControllerDispatch
{
    void* inheritedMethods[12];
    WorldReference* (*getReference)(ActiveEffectReferenceEffectController*);
};

struct ActiveEffectReferenceEffectController
{
    const ControllerDispatch* dispatch;
};

struct ReferenceEffect
{
    const void* dispatch;
    uint8_t effectState[0x28];
    ActiveEffectReferenceEffectController* controller;
    uint32_t handle;
    uint32_t allocationId;
    uint16_t flags;
};

struct AnimationGraphHolder
{
    const void* dispatch;
    void* graphManager;
    void* graphState;
};

ReferenceEffect* ReferenceEffect_ctor_ReferenceEffectController(ReferenceEffect* effect, ActiveEffectReferenceEffectController* controller);
AnimationGraphHolder* SimpleAnimationGraphManagerHolder_ctor(AnimationGraphHolder* holder);

extern const char SummonPlacementEffect_vftable_ReferenceEffect;
extern const char SummonPlacementEffect_vftable_SimpleAnimationGraphManagerHolder;
extern const char SummonPlacementEffect_vftable_BSTEventSink;

struct NiPoint3
{
    float x;
    float y;
    float z;
};

class BGSArtObjectCloneTask;
struct SummonPlacementEffect
{
    ReferenceEffect effect;
    AnimationGraphHolder animation;
    const void* listenerDispatch;
    WorldReference* reference;
    NiPoint3 position;
    NiAVObject* preview;
    void* placementNode;
    BGSArtObjectCloneTask* pendingRequest;
    bool isPlaced;

    __forceinline SummonPlacementEffect(const NiPoint3& point, ActiveEffectReferenceEffectController* controller)
    {
        ReferenceEffect_ctor_ReferenceEffectController(&effect, controller);
        SimpleAnimationGraphManagerHolder_ctor(&animation);
        effect.dispatch = &SummonPlacementEffect_vftable_ReferenceEffect;
        animation.dispatch = &SummonPlacementEffect_vftable_SimpleAnimationGraphManagerHolder;
        listenerDispatch = &SummonPlacementEffect_vftable_BSTEventSink;
        position.x = point.x;
        position.y = point.y;
        position.z = point.z;
        preview = 0;
        placementNode = 0;
        pendingRequest = 0;
        isPlaced = false;
        reference = controller->dispatch->getReference(controller);
    }

    SummonPlacementEffect* SummonPlacementEffect_ctor_NiPoint3(const NiPoint3& point, ActiveEffectReferenceEffectController& controller);
};

SummonPlacementEffect* SummonPlacementEffect::SummonPlacementEffect_ctor_NiPoint3(const NiPoint3& arLocation,
                                                          ActiveEffectReferenceEffectController& arController)
{
    this->SummonPlacementEffect::SummonPlacementEffect(arLocation, &arController);
    return this;
}
}   // namespace ns_SummonPlacementEffect_ctor_NiPoint3

// @f4 0x140c869a0  game/magic/SummonCreatureEffect.cpp:147
namespace ns_SummonPlacementEffect_dtor {
struct SummonPlacementEffect;
struct Object2;
struct NiAVObject;
struct BGSArtObjectCloneTask;

struct SummonPlacementEffect
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    unsigned char m48; // +0x48
    uint8_t pad49[0x17];
    void* m60; // +0x60
    uint8_t pad68[0x18];
    NiAVObject* spArtObject3D_m_pObject; // +0x80
    uint8_t pad88[0x8];
    BGSArtObjectCloneTask* spCloneTask_m_pObject; // +0x90
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

class NiNode;
struct NiAVObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
    uint8_t padc[0x1c];
    NiNode* m_pkParent; // +0x28
};

struct BGSArtObjectCloneTask
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int iRefCount; // +0x30
};


extern unsigned char BSTEventSink_BSAnimationGraphEvent_vftable[];
extern unsigned char SummonPlacementEffect_vftable_ReferenceEffect[];
extern unsigned char SummonPlacementEffect_vftable_SimpleAnimationGraphManagerHolder[];
extern unsigned char SummonPlacementEffect_vftable_BSTEventSink[];
extern void* TaskQueueInterface_pInstance;
extern void* pIOManager_2;
void* IAnimationGraphManagerHolder_ClearAnimationGraphManager(Object2*);
void* SimpleAnimationGraphManagerHolder_dtor(void*);
void ReferenceEffect_dtor(void*);
void* TaskQueueInterface_QueueNodeDetach(void*, void*);
void* IOManager_TryCancelTask(void*, void*, int);

void SummonPlacementEffect_dtor(SummonPlacementEffect* apThis)
{
    apThis->m0 = SummonPlacementEffect_vftable_ReferenceEffect;
    Object2* sub = (Object2*)&apThis->m48;
    sub->m0 = SummonPlacementEffect_vftable_SimpleAnimationGraphManagerHolder;
    sub->m18 = SummonPlacementEffect_vftable_BSTEventSink;
    IAnimationGraphManagerHolder_ClearAnimationGraphManager(sub);
    if (apThis->spArtObject3D_m_pObject != 0)
    {
        if (apThis->spArtObject3D_m_pObject->m_pkParent != 0)
        {
            TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, apThis->spArtObject3D_m_pObject);
        }
        if (apThis->spArtObject3D_m_pObject != 0)
        {
            NiAVObject* value4 = apThis->spArtObject3D_m_pObject;
            apThis->spArtObject3D_m_pObject = 0;
            long count0 = _InterlockedDecrement((long*)&value4->m_uiRefCount);
            if (count0 == 0)
            {
                value4->DeleteThis();
            }
        }
    }
    if (apThis->spCloneTask_m_pObject != 0)
    {
        IOManager_TryCancelTask(pIOManager_2, apThis->spCloneTask_m_pObject, 0);
    }
    if (apThis->spCloneTask_m_pObject != 0)
    {
        BGSArtObjectCloneTask* value7 = apThis->spCloneTask_m_pObject;
        apThis->spCloneTask_m_pObject = 0;
        if (_InterlockedDecrement((long*)&value7->iRefCount) == 0)
        {
            value7->vf0(1);
        }
    }
    if (apThis->spCloneTask_m_pObject != 0)
    {
        BGSArtObjectCloneTask* value9 = apThis->spCloneTask_m_pObject;
        if (_InterlockedDecrement((long*)&apThis->spCloneTask_m_pObject->iRefCount) == 0)
        {
            value9->vf0(1);
        }
    }
    if (apThis->spArtObject3D_m_pObject != 0)
    {
        NiAVObject* value11 = apThis->spArtObject3D_m_pObject;
        if (_InterlockedDecrement((long*)&apThis->spArtObject3D_m_pObject->m_uiRefCount) == 0)
        {
            value11->DeleteThis();
        }
    }
    apThis->m60 = BSTEventSink_BSAnimationGraphEvent_vftable;
    SimpleAnimationGraphManagerHolder_dtor(&apThis->m48);
    ReferenceEffect_dtor(apThis);
}
}   // namespace ns_SummonPlacementEffect_dtor

// @f4 0x140c86ad0  game/magic/SummonCreatureEffect.cpp:214
namespace ns_SummonPlacementEffect_Init {
uint64_t BGSArtObjectCloneTask_Create(uint64_t, uint64_t);
uint64_t SummonPlacementEffect_CheckArtReady(uint64_t);
class ReferenceEffectController {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual float GetElapsedTime() = 0;
};
class DispatchInterface_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t GetEffectPersists() = 0;
};

uint8_t SummonPlacementEffect_Init(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
        const float callResult1 = reinterpret_cast<ReferenceEffectController*>(value1)->GetElapsedTime();
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x30);
        *reinterpret_cast<float*>(self + 0x20) = callResult1;
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value4);
        const uint64_t callResult2 = reinterpret_cast<DispatchInterface_24*>(value4)->GetEffectPersists();
        *reinterpret_cast<uint8_t*>(self + 0x40) = static_cast<uint8_t>(static_cast<uint8_t>(callResult2) == 0);
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(self + 0x68);
        if (!(value9 == 0)) {
            BGSArtObjectCloneTask_Create(self + 0x90, value9);
            SummonPlacementEffect_CheckArtReady(self);
            return 1;
        }
        return 0;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x68);
    if (!(value2 == 0)) {
        const uint64_t callResult1 = BGSArtObjectCloneTask_Create(self + 0x90, value2);
        const uint64_t callResult2 = SummonPlacementEffect_CheckArtReady(self);
        return 1;
    }
    return 0;
}
}   // namespace ns_SummonPlacementEffect_Init

// @f4 0x140c86b40  game/magic/SummonCreatureEffect.cpp:292
namespace ns_SummonPlacementEffect_Update {
// addr: 0x140c86b40
// src: Fallout 4 PC_PDB_2019 0x140c86b40 (SummonPlacementEffect::Update)

struct NiRefObject {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct LocalTESObjectREFR {
    char pad00[0x20];
    NiRefObject handleRef;
};

struct BSAnimationUpdateData {
    float fTime;
    char pad04[4];
    uint32_t uiData0;
    uint32_t uiData1;
    uint32_t uiData2;
    uint32_t uiData3;
    bool bFlag0;
    bool bFlag1;
    bool bFlag2;
    bool bFlag3;
    bool bFlag4;
    bool bFlag5;
};

class ReferenceEffectController;
struct SummonPlacementEffect {
    void* vtbl;
    char pad08[8];
    float fLifetime;
    char pad14[0xc];
    float fAge;
    char pad24[0xc];
    ReferenceEffectController* pController;
    uint32_t hTarget;
    char pad3c[0xc];
    char animHolder[0x18];
};

// SummonPlacementEffect::CheckArtReady
bool SummonPlacementEffect_CheckArtReady(SummonPlacementEffect* self) throw();
// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& handle, LocalTESObjectREFR*& out) throw();
// IAnimationGraphManagerHolder::UpdateAnimationGraphManager
bool IAnimationGraphManagerHolder_UpdateAnimationGraphManager_BSAnimationUpdateData(void* holder, const BSAnimationUpdateData& arUpdateData) throw();

// SummonPlacementEffect::Update
bool SummonPlacementEffect_Update(SummonPlacementEffect* self, float afTimeDelta) {
    bool result = true;
    if (SummonPlacementEffect_CheckArtReady(self)) {
        self->fAge += afTimeDelta;
        LocalTESObjectREFR* sptarget = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->hTarget, sptarget);
        BSAnimationUpdateData updateData;
        updateData.fTime = afTimeDelta;
        updateData.uiData0 = 0;
        updateData.uiData1 = 0;
        updateData.uiData2 = 0;
        updateData.uiData3 = 0;
        updateData.bFlag0 = false;
        updateData.bFlag1 = false;
        updateData.bFlag2 = false;
        updateData.bFlag3 = true;
        updateData.bFlag4 = true;
        updateData.bFlag5 = true;
        IAnimationGraphManagerHolder_UpdateAnimationGraphManager_BSAnimationUpdateData(self->animHolder, updateData);
        if (!self->pController || !(self->fLifetime + 2.0f >= self->fAge)) {
            result = false;
        }
        if (sptarget) {
            NiRefObject* ref = &sptarget->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
    return result;
}
}   // namespace ns_SummonPlacementEffect_Update

// @f4 0x140c86c20  game/magic/SummonCreatureEffect.cpp:316
namespace ns_SummonPlacementEffect_SaveGame {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};


// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019
class BGSSaveGameBuffer;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static void SaveControllerManager(NiControllerManager* apManager, BGSSaveGameBuffer* apSaveGameBuffer, float afTime);
};




typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    uint8_t GetVersion() const;
    uint32_t StartVariableSizedValue();
    void SaveVariableSizedValue(uint32_t auiSize, uint32_t auiPosition);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

class BGSArtObject;


// src: PC_PDB_2019 (NiPointer<NiAVObject>)
struct NiAVObjectPointer
{
    NiAVObject* m_pObject;
};

// src: PC_PDB_2019
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019
class BGSSaveLoadGame
{
public:
    // src: reasoned name (flag bit 2 of the save/load manager)
    bool GetSaveAnimationGraphs() const { return (m_flags >> 2) & 1; }

    uint8_t pad000[0x360];
    uint32_t m_flags;       // 360
};

extern BGSSaveLoadGame* pSaveLoadGame;  // the save/load manager


// src: PC_PDB_2019
class AnimationStreamSaveGame : public IAnimationStreamWrite
{
public:
    AnimationStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer) : pSaveGameBuffer(apSaveGameBuffer) {}
    virtual ~AnimationStreamSaveGame();

    BGSSaveGameBuffer* pSaveGameBuffer;     // 08
};



// src: PC_PDB_2019 (BSTEventSink<BSAnimationGraphEvent>)
class AnimationGraphEventSink
{
public:
    virtual ~AnimationGraphEventSink();
};

// src: PC_PDB_2019 (vtable slots from the code)
class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void vt01();
    virtual void vt02();
    virtual void vt03();
    virtual void vt04();
    virtual void vt05();
    virtual void vt06();
    virtual void vt07();
    virtual void vt08();
    virtual void vt09();
    virtual void vt10();
    virtual void vt11();
    virtual void vt12();
    virtual void vt13();
    virtual void vt14();
    virtual void vt15();
    virtual void vt16();
    virtual void vt17();
    virtual void vt18();
    virtual void vt19();
    virtual void vt20();
    virtual void vt21();
    virtual void vt22();
    virtual void vt23();
    virtual void vt24();
    virtual void vt25();
    virtual void vt26();
    virtual void vt27();
    virtual void vt28();
    virtual void vt29();
    virtual void vt30();
    virtual void vt31();
    virtual void vt32();
    virtual void vt33();
    virtual void vt34();
    virtual void vt35();
    virtual void vt36();
    virtual void vt37();
    virtual void vt38();
    virtual void vt39();
    virtual void vt40();
    virtual void vt41();
    virtual void vt42();
    virtual void vt43();
    virtual void vt44();
    virtual void vt45();
    virtual void vt46();
    virtual void vt47();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);    // slot 48

    uint8_t pad08[0x30 - 0x08];
};

// src: PC_PDB_2019
class ReferenceEffect : public BSTempEffect
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    uint8_t pad30[0x48 - 0x30];
};

// src: PC_PDB_2019
class BGSArtObjectCloneTask;
class SummonPlacementEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder, public AnimationGraphEventSink
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    BGSArtObject* pArtObject;                   // 68
    NiPoint3 FixedLocation;                     // 70
    NiAVObjectPointer spArtObject3D;            // 80
    void* LoadedDataSubBuffer;                  // 88 BGSLoadGameSubBuffer
    BGSArtObjectCloneTask* spCloneTask;                          // 90 NiPointer<BGSArtObjectCloneTask>
    bool bAnimationComplete;                    // 98
};

// src: PC_PDB_2019 0x140c86c20
void SummonPlacementEffect::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    ReferenceEffect::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID((const TESForm*)pArtObject, 0);
    apSaveGameBuffer->Write(bAnimationComplete);
    apSaveGameBuffer->Write(FixedLocation);
    {
        __declspec(align(8)) char saveStreamStorage[sizeof(AnimationStreamSaveGame)];
        AnimationStreamSaveGame* saveStream = new (saveStreamStorage) AnimationStreamSaveGame(apSaveGameBuffer);
        const uint8_t ucversion = apSaveGameBuffer->GetVersion();
        apSaveGameBuffer->Write(ucversion);
        const uint32_t uistart = apSaveGameBuffer->StartVariableSizedValue();
        const uint32_t uiposition = apSaveGameBuffer->m_size;
        SaveAnimationGraphManager(*saveStream, pSaveLoadGame->GetSaveAnimationGraphs());
        apSaveGameBuffer->SaveVariableSizedValue(apSaveGameBuffer->m_size - uiposition, uistart);
        saveStream->AnimationStreamSaveGame::~AnimationStreamSaveGame();
    }
}
}   // namespace ns_SummonPlacementEffect_SaveGame

// @f4 0x140c86d80  game/magic/SummonCreatureEffect.cpp:334
namespace ns_SummonPlacementEffect_LoadGame {


class TESForm {
public:
    virtual ~TESForm() throw();
    static TESForm* GetFormByNumericID(uint32_t formID) throw();
};

class BGSArtObject : public TESForm {
public:
    virtual ~BGSArtObject() throw();
};


class BGSArtObjectCloneTask {};

class TESModel {
public:
    virtual void v0() throw() {}
    virtual void GetFormComponentType() throw() {}
    virtual void InitializeDataComponent() throw() {}
    virtual void ClearDataComponent() throw() {}
    virtual void InitComponent() throw() {}
    virtual void v5() throw() {}
    virtual void v6() throw() {}
    virtual const char* GetModel() const throw();
};

class BaseObject {
public:
    uint8_t pad00[0x88];
    TESModel model;
};

class ReferenceEffectController {
public:
    virtual void v0() throw() {}
    virtual void HandleEvent() throw() {}
    virtual void GetElapsedTime() throw() {}
    virtual void GetScale() throw() {}
    virtual void SwitchAttachedRoot() throw() {}
    virtual void GetSourcePosition() throw() {}
    virtual void GetUseSourcePosition() throw() {}
    virtual void GetNoInitialFlare() throw() {}
    virtual void GetEffectPersists() throw() {}
    virtual void GetGoryVisuals() throw() {}
    virtual void RemoveHitEffect() throw() {}
    virtual void GetTargetReference() throw() {}
    virtual BaseObject* GetBaseObject() throw();
};

namespace BSResource {
enum ErrorCode {
    kNone = 0
};
struct EntryBase {};
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* entry) throw();
};
template <class T, class CArgs>
class Entry : public EntryBase {};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

template <class Traits>
class EntryDB;

template <class EntryT, class DB>
class RHandleType;

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* entry) throw();
    uint8_t pad00[24];
};
}

namespace BSModelDB {
struct DBTraits {
    struct ArgsType {
        uint64_t unk00;
        uint8_t bit0 : 1;
        uint8_t bit1 : 1;
        uint8_t bit2 : 1;
        uint8_t bit3 : 1;
        uint8_t bit4 : 1;
        uint8_t bit5 : 1;
    };
};

typedef BSResource::EntryDB<DBTraits> DBType;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<DBTraits, DBType>::CArgs> EntryType;
typedef BSResource::RHandleType<EntryType, DBType> HandleType;

BSResource::ErrorCode Request(const char* name, HandleType& handle, const DBTraits::ArgsType& args, uint32_t priority) throw();
}

namespace BSResource {
template <class Traits>
class EntryDB {
public:
    void ReleaseEntry(BSModelDB::EntryType* entry) throw() {
        if (EntryDBBaseUtil::ReleaseEntryAction(entry)) {
            uint64_t s = static_cast<uint32_t>(queueIndex + 0x1ffu);
            queues[static_cast<size_t>(s) & 0x1ffu].Push(entry);
        }
    }

    uint8_t pad00[0x88700];
    EntryQueue<BSModelDB::EntryType> queues[512];
    volatile uint32_t queueIndex;
};
}

extern "C" BSModelDB::DBType* BSTSingletonSDMBase_pinstanceS_BSModelDB;

namespace BSResource {
template <class EntryT, class DB>
class RHandleType {
public:
    RHandleType() : entry(0) {}
    ~RHandleType() throw() {
        if (entry != 0) {
            BSTSingletonSDMBase_pinstanceS_BSModelDB->ReleaseEntry(entry);
        }
    }
    EntryT* entry;
};
}

class ReferenceEffect {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) throw();
    uint8_t pad08[0x28];
    ReferenceEffectController* target;
    uint8_t pad38[0x10];
};



class SummonPlacementEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent> {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) throw();

    BGSArtObject* pArtObject;
    NiPoint3 FixedLocation;
    NiPointer<NiAVObject> spArtObject3D;
    BGSLoadGameSubBuffer LoadedDataSubBuffer;
    NiPointer<BGSArtObjectCloneTask> spCloneTask;
    bool bAnimationComplete;
};

// src: PC_PDB_2019 0x140c86d80
void SummonPlacementEffect::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) throw() {
    ReferenceEffect::LoadGame(apLoadGameBuffer);
    uint32_t formID = 0;
    apLoadGameBuffer->LoadFormID(formID);
    pArtObject = dynamic_cast<BGSArtObject*>(TESForm::GetFormByNumericID(formID));
    apLoadGameBuffer->LoadDataEndian(&bAnimationComplete, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&FixedLocation, 12, 4);
    LoadedDataSubBuffer.LoadGame(apLoadGameBuffer);

    if (target != 0) {
        BaseObject* base = target->GetBaseObject();
        if (base != 0) {
            if (base->model.GetModel() != 0) {
                BSModelDB::HandleType handle;
                BSModelDB::DBTraits::ArgsType args;
                args.unk00 = 0;
                args.bit0 = 1;
                args.bit1 = 0;
                args.bit2 = 1;
                args.bit3 = 1;
                args.bit4 = 0;
                args.bit5 = 1;
                BSModelDB::Request(base->model.GetModel(), handle, args, 1);
            }
        }
    }
}
}   // namespace ns_SummonPlacementEffect_LoadGame

// @f4 0x140c86ee0  game/magic/SummonCreatureEffect.cpp:354
namespace ns_SummonPlacementEffect_FinishLoadGame {
struct SummonPlacementEffect;
struct Object2;
struct NiAVObject;

class BGSArtObjectCloneTask;
struct SummonPlacementEffect
{
    uint8_t pad0[0x48];
    unsigned char m48;
    uint8_t pad49[0x27];
    int FixedLocation_x;
    int FixedLocation_y;
    int FixedLocation_z;
    uint8_t pad7c[0x4];
    NiAVObject* spArtObject3D_m_pObject;
    unsigned char m88;
    uint8_t pad89[0x7];
    BGSArtObjectCloneTask* spCloneTask_m_pObject;
};

struct Object2
{
    void* m0;
};

struct NiAVObject
{
    uint8_t pad0[0x60];
    int m_kLocal_m_Translate_x;
    int m_kLocal_m_Translate_y;
    int m_kLocal_m_Translate_z;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

struct LocalBuffer
{
    unsigned char data[0x50];
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BGSLoadFormBuffer_vftable[];
extern unsigned char AnimationStreamLoadGame_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern float real_bf800000;

void ReferenceEffect_FinishLoadGame(void*, void*, void*, void*);
void* BGSLoadFormData_ctor(void*);
void* BGSLoadGameBuffer_ctor(void*);
void* BGSLoadGameBuffer_dtor(void*);
void* BGSLoadGameSubBuffer_CreateLoadFormData(Object2*, void*, int);
unsigned char IAnimationGraphManagerHolder_LoadAnimationGraphManager(void*, void*);
void* TESObjectREFR_LoadControllerManager(void*, void*, float);
void* AnimationStreamLoadGame_dtor(void*);
void* NiControllerManager_GetNiControllerManager(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void SummonPlacementEffect_FinishLoadGame(SummonPlacementEffect* apThis, void* apLoadGameBuffer, void* apArg1, void* apArg2)
{
    LocalBuffer lfb;
    StackObj20 loadStream;

    ReferenceEffect_FinishLoadGame(apThis, apLoadGameBuffer, apArg1, apArg2);
    if (((Object2*)((uint8_t*)apThis + 0x88))->m0 != 0)
    {
        Object2* sub = (Object2*)((uint8_t*)apThis + 0x88);
        BGSLoadGameBuffer_ctor(&lfb);
        BGSLoadFormData_ctor((uint8_t*)&lfb + 0x28);
        ((void**)&lfb)[0] = BGSLoadFormBuffer_vftable;
        BGSLoadGameSubBuffer_CreateLoadFormData(sub, &lfb, 0);

        loadStream.m0 = AnimationStreamLoadGame_vftable;
        loadStream.m8 = &lfb;
        if (!IAnimationGraphManagerHolder_LoadAnimationGraphManager((uint8_t*)apThis + 0x48, &loadStream))
        {
            NiAVObject* artObject3D = apThis->spArtObject3D_m_pObject;
            if (artObject3D != 0)
            {
                artObject3D->m_kLocal_m_Translate_x = apThis->FixedLocation_x;
                artObject3D->m_kLocal_m_Translate_y = apThis->FixedLocation_y;
                artObject3D->m_kLocal_m_Translate_z = apThis->FixedLocation_z;
                void* controllerManager = NiControllerManager_GetNiControllerManager(apThis->spArtObject3D_m_pObject);
                if (controllerManager != 0)
                {
                    TESObjectREFR_LoadControllerManager(controllerManager, &lfb, real_bf800000);
                }
            }
        }
        AnimationStreamLoadGame_dtor(&loadStream);
        BGSLoadGameBuffer_dtor(&lfb);
    }

    Object2* sub = (Object2*)((uint8_t*)apThis + 0x88);
    void* buffer = sub->m0;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, buffer, 0);
    sub->m0 = 0;
}
}   // namespace ns_SummonPlacementEffect_FinishLoadGame

// @f4 0x140c87010  game/magic/SummonCreatureEffect.cpp:187
typedef uint64_t vfunc_t(...);

class BSAudioManager;
class BSSoundHandle;
namespace BSISoundDescriptor {
struct ExtraResolutionData;
}
namespace BGSAnimSoundStateManager { BSFixedString const & QStopTag(); }
uint32_t SummonPlacementEffect_ProcessEvent(uint8_t *self,uint8_t *a1, uint8_t *a2);
class BSAudioManager {
public:
    void GetSoundHandleByName(BSSoundHandle &, char const *, float, unsigned int, BSISoundDescriptor::ExtraResolutionData *);
    float GetListenerDistance(NiPoint3 const &) const;
};
class BSSoundHandle {
public:
    bool Play();
    void SetObjectToFollow(NiAVObject *);
};

extern int64_t FixedStrings_strEndAnim;

uint64_t BSAudioManager_QInstance();

struct SoundHandle {
    uint32_t id;
    uint8_t flag;
    uint8_t state;
    SoundHandle() : id(0xffffffff), flag(0), state(0) {}
};

uint32_t SummonPlacementEffect_ProcessEvent(uint8_t *self,uint8_t *arEventC, uint8_t *a2)
{
    int64_t *v1;
    int64_t v2;
    uint32_t v3;
    uint8_t *v4;
    uint8_t *instance;
    char *v6;
    float v7;

    v1 = *(int64_t **)(self + -0x30);
    if (v1 != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(*v1 + 8)))(v1,arEventC + 8);
    }
    if (*(int64_t *)(arEventC + 8) == FixedStrings_strEndAnim) {
        *(uint64_t *)(self + -0x30) = 0;
        self[0x38] = (uint8_t)0x1;
    }
    v4 = ((uint8_t *)&(BGSAnimSoundStateManager::QStopTag()));
    if (*(int64_t *)v4 == *(int64_t *)(arEventC + 8)) {
        v3 = ((BSFixedString *)((uint8_t *)(arEventC + 0x10)))->QLength();
        if (v3 != 0) {
            v2 = *(int64_t *)(self + 0x20);
            if (v2 != 0) {
                instance = (uint8_t *)BSAudioManager_QInstance();
                v7 = ((BSAudioManager *)(instance))->GetListenerDistance(*(NiPoint3 const *)((uint8_t *)(v2 + 0xa0)));
            }
            else {
                v7 = 0.0f;
            }
            SoundHandle home_8;
            v6 = ((char *)(((BSFixedString *)((uint8_t *)(arEventC + 0x10)))->QString()));
            instance = (uint8_t *)BSAudioManager_QInstance();
            ((BSAudioManager *)(instance))->GetSoundHandleByName(*(BSSoundHandle *)((uint8_t *)&home_8), (char const *)(v6), v7, 0x10, (BSISoundDescriptor::ExtraResolutionData *)((uint8_t *)0x0));
            ((BSSoundHandle *)((uint8_t *)&home_8))->SetObjectToFollow((NiAVObject *)(*(uint8_t **)(self + 0x20)));
            ((BSSoundHandle *)((uint8_t *)&home_8))->Play();
            return 0;
        }
        return 0;
    }
    return 0;
}

// @f4 0x140c87140  game/magic/SummonCreatureEffect.cpp:241
namespace ns_SummonPlacementEffect_CheckArtReady {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 0 };

class NiAVObject : public NiRefObject {
public:
  char pad_0010[0x50];
  NiPoint3 kLocalTranslate;
};
class NiNode : public NiAVObject {};

template <class T> class NiPointer {
public:
  __forceinline NiPointer &operator=(T *apObject) {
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

class BGSArtObjectCloneTask {
public:
  virtual ~BGSArtObjectCloneTask();
  bool PollAvailableState() const;
  char pad_0008[0x28];
  long uiRefCount;
  char pad_0034[0x8c];
  NiPointer<NiNode> spClone;
};

class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
protected:
  void ClearAnimationGraphManager();
  bool SetAnimationGraphTargets(NiAVObject &arNodeToAnimate, bool abMapBonesC);
  void *pad_0008[2];
};
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
protected:
  bool CreateBackgroundSimpleManager(NiAVObject &ar3DForInfo, IO_TASK_PRIORITY aePriority);
  bool HasAnimationLoadingTask() const;
  bool IsAnimationLoadingComplete() const;
  void ClearAnimationLoadingTask();
};
class BSAnimationGraphEventSink {
public:
  virtual ~BSAnimationGraphEventSink();
};

class BGSArtObject;
class SummonPlacementEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder, public BSAnimationGraphEventSink {
protected:
  bool CheckArtReady();
public:
  BGSArtObject* pArtObject;
  NiPoint3 FixedLocation;
  NiPointer<NiAVObject> spArtObject3D;
  void *LoadedDataSubBuffer;
  BGSArtObjectCloneTask *spCloneTask;
  bool bAnimationComplete;
};

// src: PC_PDB_2019 0x140c87140
bool SummonPlacementEffect::CheckArtReady() {
  bool bReady = !spCloneTask && spArtObject3D;
  if (spCloneTask && spCloneTask->PollAvailableState()) {
    if (!HasAnimationLoadingTask()) {
      if (spCloneTask->spClone) {
        ClearAnimationGraphManager();
        if (CreateBackgroundSimpleManager(*spCloneTask->spClone, IO_TASK_PRIORITY_DEFAULT))
          return bReady;
      } else {
        return bReady;
      }
    } else {
      if (!HasAnimationLoadingTask() || !IsAnimationLoadingComplete())
        return bReady;
      if (spCloneTask->spClone)
        SetAnimationGraphTargets(*spCloneTask->spClone, true);
    }
    spArtObject3D = spCloneTask->spClone;
    spArtObject3D->kLocalTranslate = FixedLocation;
    ClearAnimationLoadingTask();
    BGSArtObjectCloneTask *pTask = spCloneTask;
    if (pTask) {
      spCloneTask = 0;
      if (_InterlockedDecrement(&pTask->uiRefCount) == 0)
        delete pTask;
    }
    return true;
  }
  return bReady;
}
}   // namespace ns_SummonPlacementEffect_CheckArtReady

// @f4 0x140c872d0  game/magic/SummonCreatureEffect.cpp:170
namespace ns_SummonPlacementEffect_SetupAnimEventSinks {
template<class T> class BSTEventSource { public: void RegisterSink(BSTEventSink<T>* sink); };

struct BShkbAnimationGraph {
    char pad[0x68];
    BSTEventSource<BSAnimationGraphEvent> eventSource;
};
template<class T> struct BSTSmartPointer { T* pPtr; };

struct SimpleAnimationGraphManagerHolder {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8();
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& arspAnimGraph);
    char pad[0x10];
};

struct SummonPlacementEffect : ReferenceEffect, SimpleAnimationGraphManagerHolder, BSTEventSink<BSAnimationGraphEvent> {
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& arspAnimGraph);
};

// src: PC_PDB_2019 0x140c872d0
bool SummonPlacementEffect::SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& arspAnimGraph)
{
    BShkbAnimationGraph* graph = arspAnimGraph.pPtr;
    if (graph) {
        graph->eventSource.RegisterSink(this);
        return true;
    }
    return false;
}
}   // namespace ns_SummonPlacementEffect_SetupAnimEventSinks

// @f4 0x140c87320  game/magic/SummonCreatureEffect.cpp:118
namespace ns_AttachPlacementVisual {
// What an update pass hands to the scene graph.  src: modding community (NiUpdateData)
struct NiUpdateData {
    NiUpdateData() : time(0.0f), camera(0), unk10(0), flags(0) {}
    float time;
    NiCamera* camera;
    uint64_t unk10;
    uint32_t flags;
};

void NiAVObject_Update(NiAVObject* object, NiUpdateData& data);
void TaskQueueInterface_QueueNodeAttach(void* manager, NiAVObject* object, void* target, bool first, bool second);

extern void* TaskQueueInterface_pInstance;

struct NodeOwner;

// Returns the scene node of owner.
inline NiAVObject* GetNode(NodeOwner* owner) {
    return *reinterpret_cast<NiAVObject**>(reinterpret_cast<char*>(owner) + 0x80);
}

// Updates owner's node, then hands it with target to the manager.
void AttachPlacementVisual(NodeOwner* apVisual, void* apParentNode) {
    if (apVisual && apParentNode) {
        NiUpdateData updateData;
        NiAVObject_Update(GetNode(apVisual), updateData);
        TaskQueueInterface_QueueNodeAttach(TaskQueueInterface_pInstance, GetNode(apVisual), apParentNode, true, false);
    }
}
}   // namespace ns_AttachPlacementVisual

// @f4 0x140c873b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SummonCreatureEffect_lambda_b22b85ad_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool SummonCreatureEffect_lambda_b22b85ad_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_SummonCreatureEffect_lambda_b22b85ad_operator_call

// @f4 0x140c87430  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SummonCreatureEffect_lambda_edbebc45_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool SummonCreatureEffect_lambda_edbebc45_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_SummonCreatureEffect_lambda_edbebc45_operator_call

// @f4 0x140c874b0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool SummonCreatureEffect_lambda_d42c98c6_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140c87540  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SummonCreatureEffect_lambda_754e3c5e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SummonCreatureEffect_lambda_754e3c5e_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_SummonCreatureEffect_lambda_754e3c5e_operator_call

// @f4 0x140c87590  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SummonCreatureEffect_lambda_754e3c5e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SummonCreatureEffect_lambda_754e3c5e_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_SummonCreatureEffect_lambda_754e3c5e_helper_func_cdecl

// @f4 0x140c87610  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SummonCreatureEffect_lambda_f69d6173_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool SummonCreatureEffect_lambda_f69d6173_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_SummonCreatureEffect_lambda_f69d6173_operator_call

// @f4 0x140c87630  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool SummonCreatureEffect_lambda_f69d6173_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}

// @f4 0x140c87660  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SummonCreatureEffect_lambda_71689667_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SummonCreatureEffect_lambda_71689667_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_SummonCreatureEffect_lambda_71689667_operator_call

// @f4 0x140c876b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SummonCreatureEffect_lambda_71689667_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SummonCreatureEffect_lambda_71689667_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_SummonCreatureEffect_lambda_71689667_helper_func_cdecl

// @f4 0x140c87790  game/ai/AIProcess.h:1441
namespace ns_SummonCreatureEffect_lambda_11ed4f80_operator_call {
// BSTArray<EquippedItem, BSScrapArrayAllocator>::Add (callee of this comparer).
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, const void* item);

// An instance-data object begins with the array it belongs to.  // src: reasoned
struct EquippedInstanceData {
    void* pArray;
};

// The two fields of an equipped item this comparer reads.  // src: PDB 1.10.155
struct ComparableForm {
    unsigned char vtableLowByte;   // low byte of the form's vtable pointer
    unsigned char pad[0x19];
    unsigned char cFormType;       // offset 0x1a
};

struct ComparableItem {
    const ComparableForm* pObject;
    const EquippedInstanceData* pInstanceData;
};

// Form-type comparer for equipped items.  // src: PDB 1.10.155
__int64 SummonCreatureEffect_lambda_11ed4f80_operator_call(const ComparableItem* self, const ComparableItem* arEquippedItem)
{
    const ComparableForm* form1 = self->pObject;
    const ComparableForm* form2 = arEquippedItem->pObject;
    if (form2->cFormType == form1->vtableLowByte)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(self->pInstanceData->pArray, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_SummonCreatureEffect_lambda_11ed4f80_operator_call

// @f4 0x140c877d0  game/ai/AIProcess.h:1453
namespace ns_SummonCreatureEffect_lambda_6909323b_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int SummonCreatureEffect_lambda_6909323b_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_SummonCreatureEffect_lambda_6909323b_operator_call

// @f4 0x140c87810  game/ai/AIProcess.h:1441
namespace ns_SummonCreatureEffect_lambda_2a6320d0_operator_call {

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

uint32_t SummonCreatureEffect_lambda_2a6320d0_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_SummonCreatureEffect_lambda_2a6320d0_operator_call

// @f4 0x140c87850  shared/tempeffects/BSTempEffect.h:89
void ITempEffectFactory_RegisterFactory(uint8_t kind, void* object);
extern char ConcreteTempEffectFactory_SummonPlacementEffect_11_vftable[];

// src: reasoned name (a constructor body written out: stores the vtable ConcreteTempEffectFactory_SummonPlacementEffect_11_vftable, then registers the object with
// ITempEffectFactory_RegisterFactory under kind 11).
void** ConcreteTempEffectFactory_SummonPlacementEffect_11_ctor(void** object)
{
    object[0] = ConcreteTempEffectFactory_SummonPlacementEffect_11_vftable;
    ITempEffectFactory_RegisterFactory(11, object);
    return object;
}

// @f4 0x140c878c0  game/magic/SummonCreatureEffect.cpp:74
namespace ns_SummonPlacementEffect_ctor_SummonCreatureEffect {
void SimpleAnimationGraphManagerHolder_ctor(char*);
void ReferenceEffect_ctor(char*);
extern char SummonPlacementEffect_vftable_ReferenceEffect[];
extern char SummonPlacementEffect_vftable_SimpleAnimationGraphManagerHolder[];
extern char SummonPlacementEffect_vftable_BSTEventSink[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* SummonPlacementEffect_ctor_SummonCreatureEffect(char* self)
{
    ReferenceEffect_ctor(self);
    SimpleAnimationGraphManagerHolder_ctor((self + 0x48));
    *reinterpret_cast<char**>(self) = SummonPlacementEffect_vftable_ReferenceEffect;
    *reinterpret_cast<char**>((self + 0x48)) = SummonPlacementEffect_vftable_SimpleAnimationGraphManagerHolder;
    *reinterpret_cast<char**>((self + 0x60)) = SummonPlacementEffect_vftable_BSTEventSink;
    *reinterpret_cast<char**>((self + 0x68)) = 0;
    *reinterpret_cast<char**>((self + 0x80)) = 0;
    *reinterpret_cast<char**>((self + 0x88)) = 0;
    *reinterpret_cast<char**>((self + 0x90)) = 0;
    *((self + 0x98)) = static_cast<uint8_t>(0);
    return self;
}
}   // namespace ns_SummonPlacementEffect_ctor_SummonCreatureEffect

// @f4 0x140c87930  shared/tempeffects/BSTempEffect.h:96
namespace ns_ConcreteTempEffectFactory_SummonPlacementEffect_11_dtor {
uint64_t ITempEffectFactory_UnregisterFactory(uint8_t);

extern unsigned char ConcreteTempEffectFactory_SummonPlacementEffect_11_vftable[];
extern unsigned char ITempEffectFactory_vftable[];

uint64_t ConcreteTempEffectFactory_SummonPlacementEffect_11_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteTempEffectFactory_SummonPlacementEffect_11_vftable);
    ITempEffectFactory_UnregisterFactory(11);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ITempEffectFactory_vftable);
    return reinterpret_cast<uintptr_t>(ITempEffectFactory_vftable);
}
}   // namespace ns_ConcreteTempEffectFactory_SummonPlacementEffect_11_dtor

// @f4 0x140c879a0  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_SummonPlacementEffect_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x140c87a20
namespace ns_ConcreteTempEffectFactory_SummonPlacementEffect_11_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char ITempEffectFactory_vftable[];
extern unsigned char ConcreteTempEffectFactory_SummonPlacementEffect_11_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* ITempEffectFactory_UnregisterFactory(unsigned char, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ConcreteTempEffectFactory_SummonPlacementEffect_11_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = ConcreteTempEffectFactory_SummonPlacementEffect_11_vftable;
    ITempEffectFactory_UnregisterFactory(0xb, apArg2);
    apArg1->m0 = ITempEffectFactory_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ConcreteTempEffectFactory_SummonPlacementEffect_11_scalar_deleting_dtor

// @f4 0x140c87a90
namespace ns_BSPathing_CheckLineOfSightFilter_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AUCheckLineOfSightFilter@BSPathing@@)
class BSPathing {
public:
    struct CheckLineOfSightFilter {
    public:
        virtual ~CheckLineOfSightFilter() {}
    };
};

// src: RTTI (slot 0 of BSPathing::CheckLineOfSightFilter's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSPathing::CheckLineOfSightFilter* object, unsigned int flags)
{
    object->BSPathing::CheckLineOfSightFilter::~CheckLineOfSightFilter();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSPathing_CheckLineOfSightFilter_scalar_deleting_dtor

// @f4 0x140c87ae0
namespace ns_CheckLineOfSightFilterMisc_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AUCheckLineOfSightFilter@BSPathing@@)
class BSPathing {
public:
    struct CheckLineOfSightFilter {
    public:
        virtual ~CheckLineOfSightFilter() {}
    };
};

// src: RTTI (.?AUCheckLineOfSightFilterMisc@@)
struct CheckLineOfSightFilterMisc : public BSPathing::CheckLineOfSightFilter {
public:
    virtual ~CheckLineOfSightFilterMisc() {}
};

// src: RTTI (slot 0 of CheckLineOfSightFilterMisc's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CheckLineOfSightFilterMisc* object, unsigned int flags)
{
    object->CheckLineOfSightFilterMisc::~CheckLineOfSightFilterMisc();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CheckLineOfSightFilterMisc_scalar_deleting_dtor

// @f4 0x140c87b30
namespace ns_SummonCreatureEffect_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class SummonPlacementEffect
{
public:
    virtual ~SummonPlacementEffect();
    virtual void DeleteThis();

    uint32_t m_uiRefCount;      // 0x08
};

class Handle
{
public:
    ~Handle() throw()
    {
        SummonPlacementEffect* p = object;
        if (p && _InterlockedDecrement((long*)&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }

    SummonPlacementEffect* object;
};

class Base_ActiveEffect_dtor
{
public:
    virtual ~Base_ActiveEffect_dtor() throw();

    char pad08[0xb8 - 0x8];
};

class SummonCreatureEffect : public Base_ActiveEffect_dtor
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    virtual ~SummonCreatureEffect() throw();
    void ActiveEffect_ClearTarget() throw();
    void* SummonCreatureEffect_scalar_deleting_dtor(uint32_t flags);

    Handle object;    // 0xb8
};

inline SummonCreatureEffect::~SummonCreatureEffect() throw()
{
    ActiveEffect_ClearTarget();
}

void* SummonCreatureEffect::SummonCreatureEffect_scalar_deleting_dtor(uint32_t flags)
{
    this->SummonCreatureEffect::~SummonCreatureEffect();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_SummonCreatureEffect_scalar_deleting_dtor

// @f4 0x140c87bb0
namespace ns_SummonPlacementEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class SummonPlacementEffect;

void SummonPlacementEffect_dtor(SummonPlacementEffect* object);  // SummonPlacementEffect's destructor

// src: RTTI (slot 0 of SummonPlacementEffect's vtable, .?AVSummonPlacementEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SummonPlacementEffect* object, unsigned int flags)
{
    SummonPlacementEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_SummonPlacementEffect_scalar_deleting_dtor

// @f4 0x140c87c20  bscore/BSTArray.inl:602
struct Data24 {
	uint32_t data0;
	uint32_t data4;
	uint32_t data8;
	uint32_t dataC;
	uint32_t data10;
	uint32_t data14;
	uint32_t data18;
	uint32_t data1C;
	uint32_t data20;
};

struct Array24 {
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;
};

uint32_t BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_Add_SummonCreatureEffect(Array24* array, Data24* element)
{
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
	uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 0x24);
	Data24* dest = (Data24*)array->allocator.data + index;
	if (dest) {
		*dest = *element;
	}
	return index;
}

// @f4 0x140c87cb0  shared/tempeffects/BSTempEffect.h:104
class MemoryManager;
class SummonPlacementEffect;
enum class TEMP_EFFECT_TYPE : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern SummonPlacementEffect* SummonPlacementEffect_ctor_SummonCreatureEffect(void* storage);

template <class Effect, TEMP_EFFECT_TYPE Type>
class ConcreteTempEffectFactory;

template <>
class ConcreteTempEffectFactory<SummonPlacementEffect, static_cast<TEMP_EFFECT_TYPE>(11)> {
public:
    virtual ~ConcreteTempEffectFactory();
    virtual SummonPlacementEffect* Create();
};

// src: RTTI identifies the factory specialization. Create describes the guarded construction.
SummonPlacementEffect* ConcreteTempEffectFactory<SummonPlacementEffect, static_cast<TEMP_EFFECT_TYPE>(11)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0xa0;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return SummonPlacementEffect_ctor_SummonCreatureEffect(storage);
    }
    return nullptr;
}

// @f4 0x140c87d00  game/magic/SummonCreatureEffect.cpp:71
namespace ns_SummonPlacementEffect_GetRTTI {
struct NiRTTI;
extern const NiRTTI SummonPlacementEffect_ms_RTTI;

class SummonPlacementEffect {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* SummonPlacementEffect::GetRTTI() const
{
    return &SummonPlacementEffect_ms_RTTI;
}
}   // namespace ns_SummonPlacementEffect_GetRTTI

// @f4 0x140c87d10  game/magic/SummonCreatureEffect.cpp:81
namespace ns_SummonPlacementEffect_GetType {
class SummonPlacementEffect;

unsigned int SummonPlacementEffect_GetType(const SummonPlacementEffect*)
{
    return 0xbu;
}
}   // namespace ns_SummonPlacementEffect_GetType

// @f4 0x140c87d20  game/magic/SummonCreatureEffect.cpp:88
namespace ns_SummonPlacementEffect_QAnimationComplete {
struct SummonPlacementEffect
{
    uint8_t SummonPlacementEffect_QAnimationComplete() const;

    uint8_t unk00[0x98];
    uint8_t bAnimationComplete; // 0x98
};

// Returns the field at 0x98.
uint8_t SummonPlacementEffect::SummonPlacementEffect_QAnimationComplete() const
{
    return bAnimationComplete;
}
}   // namespace ns_SummonPlacementEffect_QAnimationComplete

// @f4 0x140c87d30  game/magic/ActiveEffect.h:342
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* ActiveEffect_QHitEffectController(UnkObject* self) {
    return &self->unk10;
}

// @f4 0x140c87d40  game/magic/SummonCreatureEffect.cpp:87
namespace ns_SummonPlacementEffect_QObject {
class NiAVObject;
struct SummonPlacementEffect {
    uint8_t pad0[0x80];
    NiAVObject* spArtObject3D;
    NiAVObject* QObject();
};

NiAVObject* SummonPlacementEffect::QObject()
{
    return spArtObject3D;
}
}   // namespace ns_SummonPlacementEffect_QObject

// @f4 0x140c87d50  game/magic/SummonCreatureEffect.h:57
namespace ns_SummonCreatureEffect_QSummonedCreature {
// SummonCreatureEffect_QSummonedCreature: returns the 32-bit handle at +0xB0 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct SummonCreatureEffect {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t HitEffectController_pEffect;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t PersistentSound;  // 30
    uint64_t unk38;  // 38
    uint64_t spSourceNode;  // 40
    uint64_t pSpell;  // 48
    uint64_t pEffect;  // 50
    uint64_t pTarget;  // 58
    uint64_t pSource;  // 60
    uint64_t pHitEffects;  // 68
    uint64_t pDisplacementSpell;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint32_t hSummonedCreature;  // B0

    Handle SummonCreatureEffect_QSummonedCreature();
};

Handle SummonCreatureEffect::SummonCreatureEffect_QSummonedCreature()
{
    return Handle(hSummonedCreature);
}
}   // namespace ns_SummonCreatureEffect_QSummonedCreature

// @f4 0x140c87d60  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_SummonPlacementEffect_Release {
// NiPointer_SummonPlacementEffect_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class SummonPlacementEffect {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_SummonPlacementEffect_Release(SummonPlacementEffect* a_object);
};

void Object::NiPointer_SummonPlacementEffect_Release(SummonPlacementEffect* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->DeleteThis();
    }
}
}   // namespace ns_NiPointer_SummonPlacementEffect_Release

// @f4 0x140c87d80  game/magic/SummonCreatureEffect.h:62
// src: REASONED copies the observed fields in order.
void CopyDword0To98And4To9CAnd8ToA0(uint32_t* dest, const uint32_t* src) {
    dest[38] = src[0];
    dest[39] = src[1];
    dest[40] = src[2];
}

// @f4 0x142a98c70  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SummonCreatureEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SummonCreatureEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SummonCreatureEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SummonCreatureEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SummonCreatureEffect

// @f4 0x142a98ca0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SummonCreatureEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a98cb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SummonCreatureEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SummonCreatureEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SummonCreatureEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SummonCreatureEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SummonCreatureEffect

// @f4 0x142a98cc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SummonCreatureEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SummonCreatureEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SummonCreatureEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SummonCreatureEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SummonCreatureEffect

// @f4 0x142a98cd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SummonCreatureEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SummonCreatureEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SummonCreatureEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SummonCreatureEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SummonCreatureEffect

// @f4 0x142a98ce0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SummonCreatureEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SummonCreatureEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SummonCreatureEffect);
}

// @f4 0x142a98cf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_SummonCreatureEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_SummonCreatureEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_SummonCreatureEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_SummonCreatureEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_SummonCreatureEffect

// @f4 0x142a98d00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SummonCreatureEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SummonCreatureEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SummonCreatureEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SummonCreatureEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SummonCreatureEffect

// @f4 0x142a98d10  game/magic/SummonCreatureEffect.cpp:107
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t SummonPlacementEffect_ms_RTTI;
extern uint8_t ReferenceEffect_ms_RTTI;
}

// src: string SummonPlacementEffect; registers this Gamebryo type.
void RegisterType_SummonPlacementEffect()
{
    NiRTTI_ctor(&SummonPlacementEffect_ms_RTTI, "SummonPlacementEffect", &ReferenceEffect_ms_RTTI);
}

// @f4 0x142a98d30  bscore/bscoremath.h:47
extern float DEG_1_SummonCreatureEffect;
extern float DEG_15_SummonCreatureEffect;

// Static initializer: DEG_15_SummonCreatureEffect = DEG_1_SummonCreatureEffect * 15.
void init_DEG_15_SummonCreatureEffect()
{
    DEG_15_SummonCreatureEffect = DEG_1_SummonCreatureEffect * 15.0f;
}

// @f4 0x142a98d50  bscore/bscoremath.h:44
namespace ns_init_DEG_1_SummonCreatureEffect {
extern float DEG_TO_RAD_SummonCreatureEffect;
extern float DEG_1_SummonCreatureEffect;

void init_DEG_1_SummonCreatureEffect()
{
    DEG_1_SummonCreatureEffect = DEG_TO_RAD_SummonCreatureEffect;
}
}   // namespace ns_init_DEG_1_SummonCreatureEffect

// @f4 0x142a98d70  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_SummonCreatureEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_SummonCreatureEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_SummonCreatureEffect, 0);
}

// @f4 0x142a98d80  game/magic/SummonCreatureEffect.cpp:63
namespace ns_init_PlaceActorTagC {
class BSFixedString;

extern BSFixedString PlaceActorTagC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PlaceActorTagC();

// src: The initializer's string literal supplies the name.
void InitializePlaceActorFixedString()
{
    BSFixedString_ctor_char(&PlaceActorTagC, "PlaceActor");
    atexit_atonexit(atexit_PlaceActorTagC);
}
}   // namespace ns_init_PlaceActorTagC

// @f4 0x142a98db0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_SummonCreatureEffect;
extern float fBS2HkScaleSC_SummonCreatureEffect;

float init_bhkConvert_fBS2HkScaleSC_SummonCreatureEffect()
{
    fBS2HkScaleSC_SummonCreatureEffect = 1.0f / fHk2BSScaleSC_SummonCreatureEffect;
    return 1.0f / fHk2BSScaleSC_SummonCreatureEffect;
}

// @f4 0x142a98dd0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SummonCreatureEffect {
extern float DEG_15_SummonCreatureEffect;
extern float fMaxAngleToConsiderForwardC_SummonCreatureEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_SummonCreatureEffect()
{
    fMaxAngleToConsiderForwardC_SummonCreatureEffect = DEG_15_SummonCreatureEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SummonCreatureEffect

// @f4 0x142a98df0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_SummonCreatureEffect {
extern float DEG_15_SummonCreatureEffect;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_SummonCreatureEffect;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_SummonCreatureEffect()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_SummonCreatureEffect = DEG_15_SummonCreatureEffect;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_SummonCreatureEffect

// @f4 0x142a98e10  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_SummonCreatureEffect {
extern float DEG_1_SummonCreatureEffect;
extern float fSmallAngleS_SummonCreatureEffect;

void init_Movement_Constants_fSmallAngleS_SummonCreatureEffect()
{
    fSmallAngleS_SummonCreatureEffect = DEG_1_SummonCreatureEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_SummonCreatureEffect

// @f4 0x142a98e30  bspathfinding/MovementDefines.h:208
extern float DEG_1_SummonCreatureEffect;
extern float fSmallAngleSpeedS_SummonCreatureEffect;

void init_Movement_Constants_fSmallAngleSpeedS_SummonCreatureEffect()
{
    fSmallAngleSpeedS_SummonCreatureEffect = DEG_1_SummonCreatureEffect;
}

// @f4 0x142a98e50  game/magic/SummonCreatureEffect.cpp:112
namespace ns_init_sDefaultSummonEffectFactory {
extern unsigned char sDefaultSummonEffectFactory[];
void ITempEffectFactory_RegisterFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sDefaultSummonEffectFactory();

void init_sDefaultSummonEffectFactory()
{
    ITempEffectFactory_RegisterFactory(0xb, sDefaultSummonEffectFactory);
    atexit_atonexit(atexit_sDefaultSummonEffectFactory);
}
}   // namespace ns_init_sDefaultSummonEffectFactory

// @f4 0x142a98e80  game/magic/SummonCreatureEffect.cpp:387
namespace ns_init_summonCreatureRegistrar {
extern unsigned char summonCreatureRegistrar[];

void ActiveEffect_CheckTargetActorsOnly();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void SummonCreatureEffect_Instantiate();

void init_summonCreatureRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(summonCreatureRegistrar, EffectArchetypes::SUMMON_CREATURE, SummonCreatureEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace ns_init_summonCreatureRegistrar

// @f4 0x142a98eb0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_SummonCreatureEffect {
extern float fBS2HkScaleSC_SummonCreatureEffect;
extern float vBS2HkScaleSC_SummonCreatureEffect;
extern float vBS2HkScaleSC_m128_f32_1_SummonCreatureEffect;
extern float vBS2HkScaleSC_m128_f32_2_SummonCreatureEffect;

void init_bhkConvert_vBS2HkScaleSC_SummonCreatureEffect()
{
	vBS2HkScaleSC_SummonCreatureEffect = fBS2HkScaleSC_SummonCreatureEffect;
	vBS2HkScaleSC_m128_f32_1_SummonCreatureEffect = fBS2HkScaleSC_SummonCreatureEffect;
	vBS2HkScaleSC_m128_f32_2_SummonCreatureEffect = fBS2HkScaleSC_SummonCreatureEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_SummonCreatureEffect

// @f4 0x142a98ee0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_SummonCreatureEffect;
extern float vHk2BSScaleSC_SummonCreatureEffect;
extern float vHk2BSScaleSC_m128_f32_1_SummonCreatureEffect;
extern float vHk2BSScaleSC_m128_f32_2_SummonCreatureEffect;

void init_bhkConvert_vHk2BSScaleSC_SummonCreatureEffect()
{
	vHk2BSScaleSC_SummonCreatureEffect = fHk2BSScaleSC_SummonCreatureEffect;
	vHk2BSScaleSC_m128_f32_1_SummonCreatureEffect = fHk2BSScaleSC_SummonCreatureEffect;
	vHk2BSScaleSC_m128_f32_2_SummonCreatureEffect = fHk2BSScaleSC_SummonCreatureEffect;
}

// @f4 0x142bd6230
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

// @f4 0x142bd6290
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SummonCreatureEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SummonCreatureEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SummonCreatureEffect

// @f4 0x142bd62a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SummonCreatureEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SummonCreatureEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SummonCreatureEffect

// @f4 0x142bd62b0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SummonCreatureEffect()
{
}

// @f4 0x142bd62c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SummonCreatureEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SummonCreatureEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SummonCreatureEffect

// @f4 0x142bd62d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_SummonCreatureEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_SummonCreatureEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_SummonCreatureEffect

// @f4 0x142bd62e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SummonCreatureEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SummonCreatureEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SummonCreatureEffect

// @f4 0x142bd62f0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlaceActorTagC;
void BSFixedString_dtor(void *object);

void atexit_PlaceActorTagC() { BSFixedString_dtor(&PlaceActorTagC); }

// @f4 0x142bd6300
namespace ns_atexit_sDefaultSummonEffectFactory {
extern unsigned char ITempEffectFactory_vftable[];
extern unsigned char ConcreteTempEffectFactory_SummonPlacementEffect_11_vftable[];
extern void* sDefaultSummonEffectFactory;
void ITempEffectFactory_UnregisterFactory(unsigned char);

void* atexit_sDefaultSummonEffectFactory()
{
    sDefaultSummonEffectFactory = ConcreteTempEffectFactory_SummonPlacementEffect_11_vftable;
    ITempEffectFactory_UnregisterFactory(0xb);
    sDefaultSummonEffectFactory = ITempEffectFactory_vftable;
    return ITempEffectFactory_vftable;
}
}   // namespace ns_atexit_sDefaultSummonEffectFactory
