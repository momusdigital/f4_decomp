// Functions of shared/misc/BipedAnim in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include <emmintrin.h>
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include <new>
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "NiTransform.h"
#include "NiPoint4.h"
#include <stdint.h>
#include <string.h>
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/ManagedObject.h"
#include "shared/OwnedRef.h"
#include "shared/SourceStruct.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "shared/NiTNewInterface.h"
#include "NiObjectNET.h"
#include "shared/FixedString.h"
#include "shared/RefCounted.h"
#include "NiMatrix3.h"
#include "shared/NiTFlags.h"
#include "Setting.h"
#include "types/TESEffectShader.h"
#include "types/NiNode.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/BIPOBJECT.h"
#include "types/BipedAnim.h"
#include "types/BSFadeNode.h"
#include "types/NiCollisionObject.h"
#include "types/TESModel.h"
#include "types/TESObjectARMA.h"
#include "types/NiRTTI.h"
#include "types/NiTimeController.h"
#include "types/NiProperty.h"
#include "types/BSGeometrySegmentData.h"
#include "types/TBO_InstanceData.h"
#include "shared/NiTObjectArray.h"
#include "types/BShkbAnimationGraph.h"
#include "types/BSAnimationGraphManager.h"
#include "shared/BGSEquipIndex.h"
#include "types/BSGeometry.h"
#include "types/ScrapHeap.h"
#include "shared/BGSObjectInstance.h"
#include "types/WeaponAnimationGraphManagerHolder.h"
#include "types/ModelReferenceEffect.h"
#include "enums/BIPED_OBJECT.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"

// @f4 0x1401bd4e0  bsmain/BSModelDB.h:365
namespace ns_BipedAnim_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BipedAnim_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_BipedAnim_lambda_3763db3e_ctor

// @f4 0x1401bd500  bsmain/BSModelDB.h:365
namespace ns_BipedAnim_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BipedAnim_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BipedAnim_lambda_3763db3e_operator_call(void **arEntry)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*arEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = arEntry;

    return *this->slot == 0;
}
}   // namespace ns_BipedAnim_lambda_3763db3e_operator_call

// @f4 0x1401bd540  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BipedAnim_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BipedAnim_lambda_3917b636_ctor(unsigned int* self, const unsigned int* _AeNewPriority)
{
    *self = *_AeNewPriority;
    return self;
}
}   // namespace ns_BipedAnim_lambda_3917b636_ctor

// @f4 0x1401bd550  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BipedAnim_lambda_3917b636_operator_call {
struct Form;
struct FormIndex;

struct FormRegistry
{
    FormIndex* GetFormIndex()
    {
        return reinterpret_cast<FormIndex*>(reinterpret_cast<uint8_t*>(this) + 0x200);
    }
};

struct FormVisitor
{
    uint32_t mode;
};

extern FormRegistry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(FormIndex* index, Form* form, uint32_t mode);

bool BipedAnim_lambda_3917b636_operator_call(const FormVisitor* visitor, Form* const& aHandle)
{
    Form* form = aHandle;
    if (form)
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->GetFormIndex(), form, visitor->mode);
    return false;
}
}   // namespace ns_BipedAnim_lambda_3917b636_operator_call

// @f4 0x1401bd5a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BipedAnim_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BipedAnim_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BipedAnim_lambda_4b841932_operator_call

// @f4 0x1401bd610  bsmain/Setting.h:704
namespace ns_BipedAnim_lambda_b4f61d57_operator_call {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int BipedAnim_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* apSetting)
{
    if (apSetting != NULL) {
        void* a = apSetting;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_BipedAnim_lambda_b4f61d57_operator_call

// @f4 0x1401bd670  bsmain/Setting.h:728
namespace ns_BipedAnim_lambda_8070c6ed_operator_call {
// BipedAnim_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool ReadSetting(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t BipedAnim_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::BipedAnim_lambda_8070c6ed_operator_call(void* a_key, Item* apSetting)
{
    if (apSetting) {
        *result &= checker->ReadSetting(apSetting);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BipedAnim_lambda_8070c6ed_operator_call

// @f4 0x1401bd6b0  shared/misc/BipedAnim.cpp:204
namespace ns_BIPOBJECT_ctor {
extern "C" void BGSObjectInstance_ctor_TESForm(void* self, uint32_t a, uint32_t b);

struct BIPOBJECT {
    uint64_t Parent_pObject;
    uint64_t Parent_spInstanceData;
    uint64_t pModExtra;
    uint64_t pArmorAddon;
    uint64_t pPart;
    uint64_t pSkinTexture;
    uint64_t spPartClone;
    uint64_t HandleList;
    uint64_t spObjectGraphManager;
    uint64_t spHitEffect;
    uint8_t bSkinned;
};

extern "C" BIPOBJECT* BIPOBJECT_ctor(BIPOBJECT* self)
{
    BGSObjectInstance_ctor_TESForm(self, 0, 0);
    self->pModExtra = 0;
    self->pArmorAddon = 0;
    self->pPart = 0;
    self->pSkinTexture = 0;
    self->spPartClone = 0;
    self->HandleList = 0;
    self->spObjectGraphManager = 0;
    self->spHitEffect = 0;
    self->bSkinned = 0;
    return self;
}
}   // namespace ns_BIPOBJECT_ctor

// @f4 0x1401bd8b0  shared/misc/BipedAnim.cpp:224
namespace ns_BIPOBJECT_SetModExtra {
extern "C" void* BGSObjectInstanceExtra_MakeCopy(void* param);

struct BIPOBJECT {
    uint64_t Parent_pObject;
    uint64_t Parent_spInstanceData;
    void* pModExtra;
};

extern "C" void BIPOBJECT_SetModExtra(BIPOBJECT* self, void* apExtra)
{
    void* obj = self->pModExtra;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*ReleaseFunc)(void*, int);
        ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0]);
        release(obj, 1);
        self->pModExtra = nullptr;
    }
    if (apExtra != nullptr) {
        void* result = BGSObjectInstanceExtra_MakeCopy(apExtra);
        self->pModExtra = result;
    }
}
}   // namespace ns_BIPOBJECT_SetModExtra

// @f4 0x1401bd900  shared/misc/BipedAnim.cpp:237
namespace ns_BIPOBJECT_operator_assign {
// src: PC_PDB_2019 0x1401bd900 (declaration types; members are read and written at byte offsets)

uint8_t* BGSObjectInstanceExtra_MakeCopy(uint8_t*);
uint8_t* BGSObjectInstance_operator_assign(uint8_t*, uint8_t*);

uint8_t* BIPOBJECT_operator_assign(uint8_t* self, uint8_t* arAssignFrom)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t t0;
    uint8_t* makeCopy;
    uint64_t t2;
    uint64_t t3;
    int32_t interlockedDecrement;
    uint64_t t5;
    uint64_t t6;
    int32_t interlockedDecrement2;
    uint64_t t8;
    uint64_t t9;
    int32_t interlockedDecrement3;
    uint64_t t11;
    t0 = *(uint64_t*)(arAssignFrom + 0x10);
    if ((*(uint64_t*)(self + 0x10) != (uint64_t)0)) {
        ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x10))))(*(uint64_t*)(self + 0x10), 1);
        *(uint64_t*)(self + 0x10) = (uint64_t)0;
    }
    if ((t0 != (uint64_t)0)) {
        makeCopy = BGSObjectInstanceExtra_MakeCopy((uint8_t*)t0);
        *(uint64_t*)(self + 0x10) = (uint64_t)makeCopy;
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    BGSObjectInstance_operator_assign(self, arAssignFrom);
    *(uint64_t*)(self + 0x18) = *(uint64_t*)(arAssignFrom + 0x18);
    *(uint64_t*)(self + 0x20) = *(uint64_t*)(arAssignFrom + 0x20);
    *(uint64_t*)(self + 0x28) = *(uint64_t*)(arAssignFrom + 0x28);
    t2 = ((uint64_t*)(self + 0x30))[0];
    t3 = *(uint64_t*)(arAssignFrom + 0x30);
    if ((t2 != t3)) {
        if ((t3 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
            v1 = t3;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x30) = v1;
        if ((t2 != (uint64_t)0)) {
            interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
            if ((interlockedDecrement == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))();
            }
        }
    }
    t5 = *(uint64_t*)(arAssignFrom + 0x40);
    t6 = *(uint64_t*)(self + 0x40);
    if ((t5 != t6)) {
        if ((t5 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t5 + 0x10));
            v2 = t5;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x40) = v2;
        if ((t6 != (uint64_t)0)) {
            interlockedDecrement2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t6 + 0x10));
            if ((interlockedDecrement2 == 0)) {
                ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t6)))(t6, 1);
            }
        }
    }
    t8 = *(uint64_t*)(self + 0x48);
    t9 = *(uint64_t*)(arAssignFrom + 0x48);
    if ((t8 != t9)) {
        if ((t9 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t9 + 0x8));
            v3 = t9;
        } else {
            v3 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x48) = v3;
        if ((t8 != (uint64_t)0)) {
            interlockedDecrement3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t8 + 0x8));
            if ((interlockedDecrement3 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t8) + 0x8))();
            }
        }
    }
    *(uint8_t*)(self + 0x50) = (uint8_t)*(uint8_t*)(arAssignFrom + 0x50);
    t11 = *(uint64_t*)(arAssignFrom + 0x38);
    *(uint64_t*)(arAssignFrom + 0x38) = *(uint64_t*)(self + 0x38);
    *(uint64_t*)(self + 0x38) = t11;
    return self;
}
}   // namespace ns_BIPOBJECT_operator_assign

// @f4 0x1401bda20  shared/misc/BipedAnim.cpp:273
void* UpdateAnimationBIPObjectVisitor_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1401bda30  shared/misc/BipedAnim.cpp:280
namespace ns_UpdateAnimationBIPObjectVisitor_operator_call {
void WeaponAnimationGraphManagerHolder_UpdateWeaponManager(void* target, void* value);

struct UpdateAnimationBIPObjectVisitor_operator_call_Context
{
    uint8_t unk00[0x40];
    void*   target; // 0x40
};

// Reasoned: a visitor callback; hands the value to the context's target when there is one.
bool UpdateAnimationBIPObjectVisitor_operator_call(void* const* value, void* unused, UpdateAnimationBIPObjectVisitor_operator_call_Context* arBipedObject)
{
    if (arBipedObject->target)
        WeaponAnimationGraphManagerHolder_UpdateWeaponManager(arBipedObject->target, *value);
    return true;
}
}   // namespace ns_UpdateAnimationBIPObjectVisitor_operator_call

// @f4 0x1401bda60  shared/misc/BipedAnim.cpp:318
#pragma push_macro("V1")
#pragma push_macro("V10")
namespace ns_BipedAnim_ctor {
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
};
class BGSTextureSet;
class BIPOBJECT {
public:
  BGSObjectInstance parent;
  BGSObjectInstanceExtra* modExtra;
  TESObjectARMA* armorAddon;
  TESModel* part;
  BGSTextureSet* skinTexture;
  NiAVObject* partClone;
  void *handleList;
  WeaponAnimationGraphManagerHolder* spare40;
  ModelReferenceEffect* spare48;
  bool skinned;
  BIPOBJECT()
      : parent(0, 0), modExtra(0), armorAddon(0), part(0), skinTexture(0),
        partClone(0), handleList(0), spare40(0), spare48(0), skinned(false) {}
  void Clear() throw();
};
struct NiRTTI {
  const char *pcName;
  const NiRTTI *pkBaseRTTI;
};
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  bool IsKindOf(const NiRTTI *pkRTTI) const {
    for (const NiRTTI *pkType = GetRTTI(); pkType; pkType = pkType->pkBaseRTTI)
      if (pkType == pkRTTI)
        return true;
    return false;
  }
};
extern NiRTTI NiNode_ms_RTTI;
#define V1(n) virtual void v##n();
#define V10(n) V1(n##0) V1(n##1) V1(n##2) V1(n##3) V1(n##4) V1(n##5) V1(n##6) V1(n##7) V1(n##8) V1(n##9)
class TESObjectREFR {
public:
  V10(0) V10(1) V10(2) V10(3) V10(4) V10(5) V10(6) V10(7) V10(8) V10(9)
  V10(10) V10(11) V10(12)
  V1(130) V1(131) V1(132) V1(133) V1(134) V1(135) V1(136) V1(137) V1(138)
  virtual NiAVObject *Get3D(bool abFirstPerson) const;
  char formData[0x12];
  unsigned char formType;
  char handleData[0xd];
  unsigned int uiRefCount;
};
class Actor : public TESObjectREFR {};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle() : value(0) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T> CreateHandle(T *apPtr);
};
static __forceinline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR *apRef) {
  if (apRef && (apRef->uiRefCount & 0x3ff) == 0) {
    BSPointerHandle<TESObjectREFR> null;
    null.value = BSUntypedPointerHandle_21_5_hNull;
    return null;
  }
  return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}
namespace BGSBodyPartDefs {
enum LIMB_ENUM { LIMB_NONE = -1 };
}
namespace ActorUtils {
NiAVObject *GetBodyPart3D(const Actor &arActor, NiAVObject &ar3D,
                          const BGSBodyPartDefs::LIMB_ENUM &arePart, bool abTarget);
}
class BSIntrusiveRefCounted {
public:
  unsigned int uiRefCount;
  BSIntrusiveRefCounted() : uiRefCount(0) {}
};
class BipedAnim : public BSIntrusiveRefCounted {
public:
  NiNode *pRoot;
  BIPOBJECT object[44];
  BIPOBJECT bufferedObjects[44];
  BSPointerHandle<TESObjectREFR> hActorRef;
  BipedAnim(TESObjectREFR *apRef, bool abFirst);
};

// src: PC_PDB_2019 0x1401bda60
BipedAnim::BipedAnim(TESObjectREFR *apRef, bool abFirst) : pRoot(0) {
  for (int i = 0; i < 44; ++i) {
    bufferedObjects[i].Clear();
    object[i].Clear();
  }
  hActorRef = GetHandle(apRef);
  if (apRef) {
    NiAVObject *p3D = apRef->Get3D(abFirst);
    if (p3D) {
      Actor *pActor = apRef->formType == 0x41 ? static_cast<Actor *>(apRef) : 0;
      if (pActor) {
        NiAVObject *pRootObj = ActorUtils::GetBodyPart3D(
            *pActor, *p3D, BGSBodyPartDefs::LIMB_ENUM(0x12), false);
        if (pRootObj && pRootObj->IsKindOf(&NiNode_ms_RTTI))
          pRoot = reinterpret_cast<NiNode *>(pRootObj);
      }
    }
  }
}
}   // namespace ns_BipedAnim_ctor
#pragma pop_macro("V1")
#pragma pop_macro("V10")

// @f4 0x1401bdc10  shared/misc/BipedAnim.cpp:352
namespace ns_BipedAnim_dtor {
extern "C" void BipedAnim_RemoveAllParts(void* self);
extern "C" void BIPOBJECT_dtor(void* self);


extern "C" void BipedAnim_dtor(BipedAnim* self)
{
    self->pRoot = nullptr;
    BipedAnim_RemoveAllParts(self);
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x1e50;
    int esi = 0x2b;
    do {
        rbx -= 0x58;
        BIPOBJECT_dtor(rbx);
        --esi;
    } while (esi >= 0);
    rbx = reinterpret_cast<uint8_t*>(self) + 0xf30;
    int edi = 0x2b;
    do {
        rbx -= 0x58;
        BIPOBJECT_dtor(rbx);
        --edi;
    } while (edi >= 0);
}
}   // namespace ns_BipedAnim_dtor

// @f4 0x1401bdc90  shared/misc/BipedAnim.cpp:335
namespace ns_BipedAnim_InitRoot {
extern unsigned char NiNode_ms_RTTI[];  // NiNode::ms_RTTI  // src: PDB 1.10.155

struct NiRTTI
{
    const char* m_pcName;
    NiRTTI* m_pkBaseRTTI;
};


struct NiAVObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    virtual NiRTTI* GetRTTI();
};

enum LIMB_ENUM : int
{
    LIMB_BODY = 18
};

NiAVObject* ActorUtils_GetBodyPart3D_Actor_NiAVObject(const Actor* apActor, NiAVObject* apRoot, const LIMB_ENUM* apLimb, bool abSkip);

struct BipedAnim
{
    unsigned int uiRefCount;
    unsigned char pad[4];
    NiNode* pRoot;  // src: PDB 1.10.155

    void InitRoot(const Actor* apRefr, NiAVObject& apRoot);  // src: PDB 1.10.155
};

// src: PDB 1.10.155
void BipedAnim::InitRoot(const Actor* apRefr, NiAVObject& arRoot)
{
    const Actor* actor = (apRefr->cFormType == 65) ? apRefr : nullptr;
    if (actor == nullptr)
        return;

    LIMB_ENUM limb = LIMB_BODY;
    NiAVObject* bodyPart = ActorUtils_GetBodyPart3D_Actor_NiAVObject(actor, &arRoot, &limb, false);
    if (bodyPart == nullptr)
        return;

    NiRTTI* rtti = bodyPart->GetRTTI();
    if (rtti != nullptr)
    {
        NiRTTI* nodeRTTI = reinterpret_cast<NiRTTI*>(NiNode_ms_RTTI);
        do
        {
            if (rtti == nodeRTTI)
            {
                pRoot = reinterpret_cast<NiNode*>(bodyPart);
                break;
            }
            rtti = rtti->m_pkBaseRTTI;
        } while (rtti != nullptr);
    }
}
}   // namespace ns_BipedAnim_InitRoot

// @f4 0x1401bdd20  shared/misc/BipedAnim.cpp:373

// BipedAnim::RemoveClothingAndArmor: strip every clothing/armor part from the object slots. // src: PDB 1.10.155


extern unsigned char bSkipRemovePart;  // bSkipRemovePart // src: PDB 1.10.155

void BipedAnim_RemovePart_BIPOBJECT(BipedAnim* pAnim, BIPOBJECT* pObject, bool bRemove);  // BipedAnim::RemovePart // src: PDB 1.10.155

void BipedAnim::RemoveClothingAndArmor()
{
    BIPOBJECT* object = this->object;
    for (__int64 i = 44; i != 0; --i)
    {
        if (!bSkipRemovePart)
            BipedAnim_RemovePart_BIPOBJECT(this, object, true);
        ++object;
    }
}


// @f4 0x1401bdd80  shared/misc/BipedAnim.cpp:362
namespace ns_BipedAnim_RemoveAllParts {
struct SceneNode;
struct EquipmentForm;
struct EquipmentAttachment;
struct EquipmentEffect;


class NiNode;
struct BipedAnim
{
    void* dispatch;
    NiNode* pRoot;

    enum { SlotCount = 44 };
    BIPOBJECT slots[2 * SlotCount];
    void RemoveAllParts();
};

struct BSSpinLock
{
    uint32_t OwningThread;
    volatile long depth;

    void Release()
    {
        const long previous = depth;
        const long remaining = previous - 1;
        if (remaining == 0)
        {
            OwningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, previous);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

extern BSSpinLock sPartsCriticalSection;
extern bool bSkipRemovePart;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t retries);
void BipedAnim_RemovePart_BIPOBJECT(BipedAnim* model, BIPOBJECT* slot, bool reset);

void BipedAnim::RemoveAllParts()
{
    BSSpinLock_Lock(&sPartsCriticalSection, 0);

    BIPOBJECT* slot = slots + BipedAnim::SlotCount;
    size_t remaining = BipedAnim::SlotCount;
    do
    {
        if (!bSkipRemovePart)
            BipedAnim_RemovePart_BIPOBJECT(this, slot - BipedAnim::SlotCount, true);
        BipedAnim_RemovePart_BIPOBJECT(this, slot, true);
        ++slot;
    } while (--remaining);

    sPartsCriticalSection.Release();
}
}   // namespace ns_BipedAnim_RemoveAllParts

// @f4 0x1401be4f0  shared/misc/BipedAnim.cpp:444
namespace ns_BipedAnim_RemovePart_BIPED_OBJECT {
extern bool bSkipRemovePart;
extern void BipedAnim_RemovePart_BIPOBJECT(void *owner, void *record);
// src: reasoned — processes an indexed record unless the global bypass is
// enabled.
void ProcessIndexedRecordUnlessBypassed(void *owner, int32_t aeObj) {
  if (!bSkipRemovePart) {
    BipedAnim_RemovePart_BIPOBJECT(owner, static_cast<uint8_t *>(owner) + 0x10 +
                             static_cast<int64_t>(aeObj) * 0x58);
  }
}
}   // namespace ns_BipedAnim_RemovePart_BIPED_OBJECT

// @f4 0x1401be520  shared/misc/BipedAnim.cpp:427
namespace ns_BipedAnim_RemovePart_TESModel {
extern bool bSkipRemovePart;

class TESModel;
struct BIPOBJECT
{
    char pad00[0x20];
    TESModel* pPart;          // 0x20
    char pad28[0x58 - 0x28];
};

class BipedAnim
{
public:
    void BipedAnim_RemovePart_BIPOBJECT(void* entry, bool flag);
    void BipedAnim_RemovePart_TESModel(TESModel* key, bool flag);

    char pad00[0x10];
    BIPOBJECT entries[0x2c];  // 0x10
};

void BipedAnim::BipedAnim_RemovePart_TESModel(TESModel* apModel, bool abQueue3DTasks)
{
    if (!bSkipRemovePart && apModel)
    {
        for (int i = 0; i < 0x2c; ++i)
        {
            if (entries[i].pPart == apModel && !bSkipRemovePart)
                BipedAnim_RemovePart_BIPOBJECT(&entries[i], abQueue3DTasks);
        }
    }
}
}   // namespace ns_BipedAnim_RemovePart_TESModel

// @f4 0x1401be5b0  shared/misc/BipedAnim.cpp:3652
namespace ns_BipedAnim_Revert {
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;

class BSTempEffect;

void ProcessLists_RemoveTempEffect(void* apProcessLists, BSTempEffect* apEffect);

class BSTempEffect {
public:
    virtual ~BSTempEffect() {}
    virtual void DeleteThis() {}

    volatile long m_uiRefCount;
};

struct BIPOBJECT {
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    BSTempEffect* m_pTempEffect;
    uint64_t m_unk50;
};

class NiNode;
class BipedAnim {
public:
    uint64_t m_refCount;
    NiNode* pRoot;
    BIPOBJECT object[44];

    void Revert();
};

// src: PC_PDB_2019 0x1401be5b0
void BipedAnim::Revert()
{
    for (int i = 0; i < 44; ++i) {
        BIPOBJECT* pEntry = &object[i];
        BSTempEffect* pEffect = pEntry->m_pTempEffect;
        if (pEffect) {
            ProcessLists_RemoveTempEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, pEffect);
            pEffect = pEntry->m_pTempEffect;
            if (pEffect) {
                pEntry->m_pTempEffect = 0;
                long refCount = _InterlockedDecrement(&pEffect->m_uiRefCount);
                if (refCount == 0) {
                    pEffect->DeleteThis();
                }
            }
        }
    }
}
}   // namespace ns_BipedAnim_Revert

// @f4 0x1401bfe50  shared/misc/BipedAnim.cpp:3670


// src: PC_PDB_2019 0x1401bfe50
bool BipedAnim::FadeNodeOrParentCulled(NiAVObject* apObj)
{
    bool bCulled = false;
    if (apObj)
    {
        NiNode* pNode = apObj->m_pkParent;
        bool bFoundFadeNode = false;
        while (pNode && !bCulled && !bFoundFadeNode)
        {
            bCulled = (pNode->m_uFlags & 1) != 0;
            if (!bCulled && pNode->IsFadeNode())
            {
                pNode = pNode->m_pkParent;
                bFoundFadeNode = true;
                if (pNode)
                {
                    bCulled = (pNode->m_uFlags & 1) != 0;
                }
            }
            else
            {
                pNode = pNode->m_pkParent;
            }
        }
    }
    return bCulled;
}

// @f4 0x1401c08e0  shared/misc/BipedAnim.cpp:3204
namespace ns_BipedAnim_GetGearedUpWeaponCount {
struct BipedAnim
{
    uint8_t unk0000[0xb40];
    void* slot0;
    uint8_t unk0b48[0x50];
    void* slot1;
    uint8_t unk0ba0[0x50];
    void* slot2;
    uint8_t unk0bf8[0x50];
    void* slot3;
    uint8_t unk0c50[0x50];
    void* slot4;
    uint8_t unk0ca8[0x50];
    void* slot5;
    uint8_t unk0d00[0x50];
    void* slot6;
    uint8_t unk0d58[0x50];
    void* slot7;
    uint8_t GetGearedUpWeaponCount();
};

uint8_t BipedAnim::GetGearedUpWeaponCount()
{
    uint8_t count = 0;
    if (slot0 != 0)
        count = 1;
    if (slot1 != 0)
        ++count;
    if (slot2 != 0)
        ++count;
    if (slot3 != 0)
        ++count;
    if (slot4 != 0)
        ++count;
    if (slot5 != 0)
        ++count;
    if (slot6 != 0)
        ++count;
    if (slot7 != 0)
        ++count;
    return count;
}
}   // namespace ns_BipedAnim_GetGearedUpWeaponCount

// @f4 0x1401c0ce0  shared/misc/BipedAnim.cpp:992
namespace ns_BipedAnim_RemoveBipedAmmo {
class BipedAnim;
extern "C" {
    extern uint8_t bSkipRemovePart;
    extern void BipedAnim_RemovePart_BIPOBJECT(void* rcx, void* rdx, uint8_t r8);
}

extern "C" void BipedAnim_RemoveBipedAmmo(BipedAnim* rcx)
{
    if (bSkipRemovePart == 0)
    {
        uint8_t* arg_rdx = (uint8_t*)rcx + 0xdd0;
        BipedAnim_RemovePart_BIPOBJECT(rcx, arg_rdx, 1);
    }
}
}   // namespace ns_BipedAnim_RemoveBipedAmmo

// @f4 0x1401c15b0  shared/misc/BipedAnim.cpp:1196
namespace ns_BipedAnim_GetShieldObject {
// addr: 0x1401c1650
// src: Fallout 4 PC_PDB_2019 0x1401c1650 (BipedAnim::GetBodyObject); Gamebryo (NiPointer<T>)

struct BSHandleRefObject {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct LocalTESObjectREFR {
    char pad00[0x20];
    BSHandleRefObject handleRef;
};

template <class T>
struct LocalNiPointer {
    T* m_pObject;

    ~LocalNiPointer() throw() {
        if (m_pObject) {
            BSHandleRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};


struct BIPOBJECT {
    TESForm* parent;
    char pad08[0x50];
};

struct BipedAnim {
    char pad00[0x10];
    BIPOBJECT object[44];
    char pad1e50[0x1e50 - 0x10 - 44 * 0x58];
    uint32_t hActorRef;
    BIPOBJECT* GetShieldObject();
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& handle, LocalTESObjectREFR*& out) throw();
// TESObjectREFR::GetBodyObject
int TESObjectREFR_GetShieldObject(LocalTESObjectREFR* ref) throw();

BIPOBJECT* BipedAnim::GetShieldObject() {
    BIPOBJECT* result = 0;
    LocalTESObjectREFR* pRef = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hActorRef, pRef);
    LocalNiPointer<LocalTESObjectREFR> spactorRef;
    spactorRef.m_pObject = pRef;
    int index = spactorRef.m_pObject ? TESObjectREFR_GetShieldObject(spactorRef.m_pObject) : -1;
    BIPOBJECT* body = index != -1 ? &object[index] : 0;
    if (index == -1 || (body->parent && body->parent->cFormType == 0x1d)) {
        result = body;
    } else {
        result = 0;
    }
    return result;
}
}   // namespace ns_BipedAnim_GetShieldObject

// @f4 0x1401c1650  shared/misc/BipedAnim.cpp:1216
namespace ns_BipedAnim_GetBodyObject {
// addr: 0x1401c1650
// src: Fallout 4 PC_PDB_2019 0x1401c1650 (BipedAnim::GetBodyObject); Gamebryo (NiPointer<T>)

struct BSHandleRefObject {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct LocalTESObjectREFR {
    char pad00[0x20];
    BSHandleRefObject handleRef;
};

template <class T>
struct LocalNiPointer {
    T* m_pObject;

    ~LocalNiPointer() throw() {
        if (m_pObject) {
            BSHandleRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};


struct BIPOBJECT {
    TESForm* parent;
    char pad08[0x50];
};

struct BipedAnim {
    char pad00[0x10];
    BIPOBJECT object[44];
    char pad1e50[0x1e50 - 0x10 - 44 * 0x58];
    uint32_t hActorRef;
    BIPOBJECT* GetBodyObject();
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& handle, LocalTESObjectREFR*& out) throw();
// TESObjectREFR::GetBodyObject
int TESObjectREFR_GetBodyObject(LocalTESObjectREFR* ref) throw();

BIPOBJECT* BipedAnim::GetBodyObject() {
    BIPOBJECT* result = 0;
    LocalTESObjectREFR* pRef = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hActorRef, pRef);
    LocalNiPointer<LocalTESObjectREFR> spactorRef;
    spactorRef.m_pObject = pRef;
    int index = spactorRef.m_pObject ? TESObjectREFR_GetBodyObject(spactorRef.m_pObject) : -1;
    BIPOBJECT* body = index != -1 ? &object[index] : 0;
    if (index == -1 || (body->parent && body->parent->cFormType == 0x1d)) {
        result = body;
    } else {
        result = 0;
    }
    return result;
}
}   // namespace ns_BipedAnim_GetBodyObject

// @f4 0x1401c1720  shared/misc/BipedAnim.cpp:2648
namespace ns_BipedAnim_LoadFaceBonesModel {
template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() { if (m_pObject) m_pObject->DecRefCount(); }
    void reset(T* ptr) {
        if (m_pObject != ptr) {
            T* old = m_pObject;
            if (ptr) ptr->IncRefCount();
            m_pObject = ptr;
            if (old) old->DecRefCount();
        }
    }
};

struct ModelEntry {
  char entryState[0x20];
  NiPointer<NiNode> model;
};
struct ModelQueue {
  unsigned lock;
  ModelEntry *head, **tail;
};
extern void BSResource_EntryQueue_Push_NiNode(void *, void *) throw();
struct ReleaseQueue {
  ModelQueue buckets[512];
  volatile unsigned step;
  void PushAbsolute(ModelEntry *entry, unsigned n) {
    BSResource_EntryQueue_Push_NiNode(&buckets[n % 512], entry);
  }
  void Push(ModelEntry *entry, unsigned delay) {
    PushAbsolute(entry, step + delay);
  }
};
struct ModelDatabase {
  char cacheAndStreamer[0x88700];
  ReleaseQueue queue;
};
extern ModelDatabase *BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *) throw();

struct HandleList {
  ModelEntry *entry;
  HandleList() : entry(0) {}
  ~HandleList() throw() {
    ModelEntry *current = entry;
    if (current) {
      ModelDatabase *db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(current))
        db->queue.Push(current, 511);
    }
  }
};
struct ModelArgs {
  unsigned lod, priority;
  unsigned char useLOD : 1, forceLoad : 1, loadTextures : 1, loadCollision : 1,
      background : 1, postProcess : 1;
  ModelArgs() : lod(3), priority(0) {
    useLOD = 0;
    forceLoad = 1;
    loadTextures = 1;
    loadCollision = 1;
    background = 0;
    postProcess = 1;
  }
};
extern int BSModelDB_Demand_BSResource(const char *, void *, void *) throw();


extern BSSpinLock sPartsCriticalSection;
extern const char str_empty[];
struct HandleListHead { HandleList* head; };
class BGSTextureSet;
struct BIPOBJECT {
    char parentAndInstanceData[0x18];
    TESObjectARMA* armorAddon;
    TESModel* part;
    BGSTextureSet* skinTexture;
    NiNode* partClone;
    HandleListHead modelHandles;
    char bufferedState[0x18];
};
enum BIPED_OBJECT : int;
class BipedAnim {
public:
    unsigned refCount;
    NiNode* pRoot;
    BIPOBJECT object[44], bufferedObjects[44];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hActorRef;
    void LoadFaceBonesModel(BIPED_OBJECT aBipedObject, NiPointer<NiNode>& aspModel) throw();
};
struct ModelPath {
    char buffer[260];
    char* text;
    unsigned short length, capacity;
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut.reset(static_cast<T *>(rEntry.pObject));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.m_pObject->m_uiRefCount) >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut.reset(0);
    }
  } else {
    spSmartPointerOut.reset(0);
  }
  return spSmartPointerOut.m_pObject != 0;
}

extern int Actor_GetSex(Actor const*) throw();
extern TESModel* TESObjectARMA_GetFacebonesTESModel(TESObjectARMA*, int) throw();
extern bool BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void*, const char*, size_t) throw();
extern void* BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(void*, const char*) throw();
extern void* NiPointer_NiNode_operator_assign_BipedAnim(void*, void*) throw();
extern void BSModelDB_HandleListHead_Add(void*, void*) throw();

// src: PC_PDB_2019 0x1401c1720
void BipedAnim::LoadFaceBonesModel(BIPED_OBJECT aBipedObject, NiPointer<NiNode>& aspModel) throw() {
    aspModel.reset(0);
    BSAutoLock<BSSpinLock> lock(sPartsCriticalSection);
    BIPOBJECT& part = object[aBipedObject];
    TESObjectARMA* addon = part.armorAddon;
    if (addon) {
        NiPointer<TESObjectREFR> spactorRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
        if (spactorRef.m_pObject) {
            Actor* actor = spactorRef.m_pObject->cFormType == 65 ? static_cast<Actor*>(spactorRef.m_pObject) : 0;
            if (actor) {
                TESModel* model = TESObjectARMA_GetFacebonesTESModel(addon, Actor_GetSex(actor));
                if (model) {
                    ModelPath fullFaceBonesPath;
                    fullFaceBonesPath.text = 0;
                    fullFaceBonesPath.length = fullFaceBonesPath.capacity = 0;
                    BSStringT_char_260_FixedLengthMemoryManagementPol_Set(&fullFaceBonesPath, "Meshes\\", 0);
                    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&fullFaceBonesPath, model->GetModel());
                    HandleList hres;
                    ModelArgs args;
                    if (!BSModelDB_Demand_BSResource(fullFaceBonesPath.text ? fullFaceBonesPath.text : str_empty, &hres, &args)) {
                        NiPointer_NiNode_operator_assign_BipedAnim(&aspModel, &hres.entry->model);
                        BSModelDB_HandleListHead_Add(&part.modelHandles, &hres);
                    }
                }
            }
        }
    }

}
}   // namespace ns_BipedAnim_LoadFaceBonesModel

// @f4 0x1401c1980  shared/misc/BipedAnim.cpp:3628
namespace ns_BipedAnim_SetBipObjectGraphVar_int {
struct Target;
// Apply (argument, flags) to the slot's target.
bool IAnimationGraphManagerHolder_SetGraphVariable_int(Target* target, void* argument, uint32_t flags);

// One 0x58-byte slot; its target at +0x40.
struct BIPOBJECT {
    char pad00[0x40];
    Target* spObjectGraphManager;  // 40
    char pad48[0x10];
};

struct BipedAnim {
    char pad00[0x10];
    BIPOBJECT slots[1];  // 10

    bool BipedAnim_SetBipObjectGraphVar_int(int32_t index, void* argument, int flags);
};

// Forward to slot `index`'s target, or false when it has none.
bool BipedAnim::BipedAnim_SetBipObjectGraphVar_int(int32_t aeBipedObject, void* arVariable, int aiValue)
{
    BIPOBJECT* slot = &slots[aeBipedObject];
    if (slot != NULL && slot->spObjectGraphManager != NULL)
    {
        return IAnimationGraphManagerHolder_SetGraphVariable_int(slot->spObjectGraphManager, arVariable, aiValue);
    }
    return false;
}
}   // namespace ns_BipedAnim_SetBipObjectGraphVar_int

// @f4 0x1401c19b0  shared/misc/BipedAnim.cpp:3642
namespace ns_BipedAnim_SetBipObjectGraphVar_float {
// An 0x58-byte entry with a target at +0x40.
struct BIPOBJECT {
    uint64_t Parent_pObject;
    uint64_t Parent_spInstanceData;
    uint64_t pModExtra;
    uint64_t pArmorAddon;
    uint64_t pPart;
    uint64_t pSkinTexture;
    uint64_t spPartClone;
    uint64_t HandleList;
    WeaponAnimationGraphManagerHolder* spObjectGraphManager;
    uint64_t spHitEffect;
    uint64_t unk50;
};

struct BipedAnim {
    uint64_t unk00;
    uint64_t pRoot;
    BIPOBJECT entries[1];
    bool SetBipObjectGraphVar(int index, void* argument, float value);
};

bool IAnimationGraphManagerHolder_SetGraphVariable_float(void* target, void* argument, float value);

// BipedAnim_SetBipObjectGraphVar_float: forwards to the target of an indexed entry, or fails when there is none.  src: reasoned name (placeholder kept)
bool BipedAnim::SetBipObjectGraphVar(int aeBipedObject, void* arVariable, float afValue)
{
    BIPOBJECT* entry = &entries[aeBipedObject];
    if (entry && entry->spObjectGraphManager)
        return IAnimationGraphManagerHolder_SetGraphVariable_float(entry->spObjectGraphManager, arVariable, afValue);
    return false;
}
}   // namespace ns_BipedAnim_SetBipObjectGraphVar_float

// @f4 0x1401c19e0  shared/misc/BipedAnim.cpp:2426
namespace ns_BipedAnim_AttachToSkeleton {
class NiNode;
class NiAVObject;
class BSGeometry;
struct NiRTTI {
  const char *pName;
  const NiRTTI *pBaseRTTI;
};
extern const NiRTTI BSFadeNode_ms_RTTI;
class NiObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
  __forceinline bool IsKindOf(const NiRTTI *apRTTI) const {
    for (const NiRTTI *pRTTI = GetRTTI(); pRTTI; pRTTI = pRTTI->pBaseRTTI) {
      if (pRTTI == apRTTI)
        return true;
    }
    return false;
  }
  void IncRefCount() {
    _InterlockedIncrement(reinterpret_cast<long *>(&m_uiRefCount));
  }
  void DecRefCount() {
    if (_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) == 0)
      DeleteThis();
  }
  virtual void ObjectSlot003();
  virtual NiNode *AsNode();
  virtual void ObjectSlot005();
  virtual void ObjectSlot006();
  virtual void ObjectSlot007();
  virtual BSGeometry *AsGeometry();
  virtual void ObjectSlot009();
  virtual void ObjectSlot010();
  virtual void ObjectSlot011();
  virtual void ObjectSlot012();
  virtual void ObjectSlot013();
  virtual void ObjectSlot014();
  virtual void ObjectSlot015();
  virtual void ObjectSlot016();
  virtual void ObjectSlot017();
  virtual void ObjectSlot018();
  virtual void ObjectSlot019();
  virtual void ObjectSlot020();
  virtual void ObjectSlot021();
  virtual void ObjectSlot022();
  virtual void ObjectSlot023();
  virtual void ObjectSlot024();
  virtual void ObjectSlot025();
  virtual void ObjectSlot026();
  virtual void ObjectSlot027();
  virtual void ObjectSlot028();
  virtual void ObjectSlot029();
  virtual void ObjectSlot030();
  virtual void ObjectSlot031();
  virtual void ObjectSlot032();
  virtual void ObjectSlot033();
  virtual void ObjectSlot034();
  virtual void ObjectSlot035();
  virtual void ObjectSlot036();
  virtual void ObjectSlot037();
  virtual void ObjectSlot038();
  virtual void ObjectSlot039();
};

class NiObjectNET : public NiObject {
public:
  char netData[0x18];
};
class NiAVObject : public NiObjectNET {
public:
  virtual void AVObjectSlot040();
  virtual void AVObjectSlot041();
  virtual void AVObjectSlot042();
  virtual void AVObjectSlot043();
  virtual void AVObjectSlot044();
  virtual void SetAppCulled(bool abCulled);
  virtual void AVObjectSlot046();
  virtual void AVObjectSlot047();
  virtual void AVObjectSlot048();
  virtual void AVObjectSlot049();
  virtual void AVObjectSlot050();
  virtual void AVObjectSlot051();
  virtual void AVObjectSlot052();
  virtual void AVObjectSlot053();
  virtual void AVObjectSlot054();
  virtual void AVObjectSlot055();
  virtual void AVObjectSlot056();
  virtual void AVObjectSlot057();
  NiNode *GetParent() const { return m_pParent; }
  NiNode *m_pParent;
  char transform[0x6c - 0x30];
  float fLocalScale;
  char avData[0x120 - 0x70];
};
template <class T, class TAlloc> class NiTArray {
public:
  virtual ~NiTArray();
  void Compact();
  void UpdateSize() {
    while (m_usSize > 0) {
      if (m_pBase[m_usSize - 1] != T(0))
        break;
      m_usSize--;
    }
  }
  T &GetAt(size_t i) { return m_pBase[i]; }
  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize, m_usESize, m_usGrowBy;
};
class NiNode : public NiAVObject {
public:
  virtual void AttachChild(NiAVObject *apChild, bool abFirstAvail);
  virtual void NodeSlot059();
  virtual void NodeSlot060();
  virtual void DetachChild(NiAVObject *apChild);
  NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>
      children;
};

struct Instance {
  void *dispatch;
  void *referenceData;
  NiAVObject **bones;
  unsigned capacity;
  unsigned used;
  unsigned count;
  char skinState[0x48 - 0x24];
  NiNode *rootParent;
  bool empty() const { return count == 0; }
  NiAVObject **begin() const { return empty() ? 0 : bones; }
  NiAVObject **end() const { return empty() ? 0 : bones + count; }
};
class BSGeometry : public NiAVObject {
public:
  char geometryState[0x20];
  Instance *skinInstance;
};
struct BoneVisitor {
  NiNode *&skeleton;
  Instance *&skin;
  unsigned &index;
};
extern int BipedAnim_lambda_85d514ab_operator_call(BoneVisitor *, NiAVObject **);
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);
struct ScratchBones : BSScrapArrayAllocator, BSTArrayBase {};
struct Functor {
  const void *dispatch;
  BSScrapArrayAllocator *allocator;
};
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
class BipedAnim {
public:
  static void AttachToSkeleton(NiNode *, NiAVObject *, NiNode *, bool);
};
// src: PC_PDB_2019 0x1401c19e0
void BipedAnim::AttachToSkeleton(NiNode *apSkeleton, NiAVObject *apSkin,
                                 NiNode *apParentNode, bool abShowWarnings) {
  if (!apSkin)
    return;
  NiNode *node = apSkin->AsNode();
  if (apSkin->AsGeometry()) {
    Instance *pskin = static_cast<BSGeometry *>(apSkin)->skinInstance;
    if (pskin) {
      unsigned m = 0;
      BoneVisitor visitor = {apSkeleton, pskin, m};
      NiAVObject **first = pskin->begin();
      NiAVObject **end = pskin->end();
      for (; first != end; ++first)
        if (BipedAnim_lambda_85d514ab_operator_call(&visitor, first) != 1)
          break;
      if (apParentNode) {
        pskin->rootParent = apParentNode;
        if (!apSkin->m_pParent)
          apParentNode->AttachChild(apSkin, true);
      }
    }
  }
  bool warned = false;
  if (!node)
    return;
  node->children.Compact();
  node->children.UpdateSize();
  unsigned count = node->children.m_usSize;
  ScratchBones TempBoneArray;
  TempBoneArray.heap = 0;
  TempBoneArray.data = 0;
  TempBoneArray.capacity = 0;
  BSTArrayBase_ctor(&TempBoneArray);
  {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> alloc(&TempBoneArray);
    BSTArrayBase_InitialReserve(&TempBoneArray, alloc, count, sizeof(NiPointer<NiAVObject>));
  }
  for (unsigned i = 0; i < node->children.m_usSize; ++i) {
    NiAVObject *child = node->children.GetAt(i);
    if (!child)
      continue;
    NiNode *childNode = child->AsNode();
    if (node->IsKindOf(&BSFadeNode_ms_RTTI) && childNode) {
      AttachToSkeleton(apSkeleton, child, apParentNode, true);
      continue;
    }
    if (!child->AsGeometry()) {
      if (!warned && childNode && static_cast<NiNode *>(child)->children.m_usESize)
        warned = true;
      Functor alloc = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, &TempBoneArray};
      unsigned slot = TempBoneArray.AddUninitialized(
          reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(alloc),
          TempBoneArray.capacity, sizeof(NiPointer<NiAVObject>));
      alloc.dispatch = BSTArrayBase_IAllocatorFunctor_vftable;
      if (slot != -1)
        new (static_cast<NiPointer<NiAVObject> *>(TempBoneArray.data) + slot)
            NiPointer<NiAVObject>(child);
      node->DetachChild(child);
    } else
      AttachToSkeleton(apSkeleton, child, apParentNode, abShowWarnings);
  }
  node->children.Compact();
  node->children.UpdateSize();
  if (TempBoneArray.data) {
    NiPointer<NiAVObject> *p =
        static_cast<NiPointer<NiAVObject> *>(TempBoneArray.data);
    unsigned boneCount = TempBoneArray.size;
    if (boneCount != 0) {
      for (size_t n = boneCount; n; --n, ++p)
        p->~NiPointer();
    }
    BSScrapArrayAllocator_Deallocate(&TempBoneArray);
    TempBoneArray.size = 0;
  }
  BSTArrayBase_dtor(&TempBoneArray);
}
}   // namespace ns_BipedAnim_AttachToSkeleton

// @f4 0x1401c1d50  shared/misc/BipedAnim.cpp:2571
namespace ns_BipedAnim_AddMissingBones {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class NiNode;
class BSGeometry;
class NiAVObject;

// Stand-in for NiAVObject (inherits NiRefObject -> NiObject -> NiObjectNET; PC_PDB_2019 size 0x120).
class NiAVObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;          // +0x10 (slot 2)
    virtual const NiNode* IsNodeConst() const;      // +0x18 (slot 3)
    virtual NiNode* IsNode();                       // +0x20 (slot 4)
    virtual void* IsSwitchNode();                   // +0x28 (slot 5)
    virtual void* IsFadeNode();                     // +0x30 (slot 6)
    virtual void* IsMultiBoundNode();               // +0x38 (slot 7)
    virtual BSGeometry* IsGeometry();               // +0x40 (slot 8)

    BSFixedString m_kName;                          // +0x10 (NiObjectNET)
    NiTimeController* m_spControllers;              // +0x18
    NiExtraData* m_ppkExtra;                        // +0x20
    NiNode* m_pkParent;                             // +0x28 (NiAVObject)
    NiTransform m_kLocal;                           // +0x30
    NiTransform m_kWorld;                           // +0x70
    NiPoint4 m_kWorldBound;                         // +0xb0
    NiTransform m_kPreviousWorld;                   // +0xc0
    NiCollisionObject* m_spCollisionObject;         // +0x100
    uint64_t m_uFlags;                              // +0x108
    uint64_t uiUserData;                            // +0x110
    float fFadeAmount;                              // +0x118
    uint8_t eMultType;                              // +0x11c
    uint8_t cMeshLODFadingLevel;                    // +0x11d
    uint8_t ucCurrentMeshLODLevel;                  // +0x11e
    uint8_t ucPreviousMeshLODLevel;                 // +0x11f
};

// Stand-in for NiTObjectArray<NiPointer<NiAVObject>> (PC_PDB_2019 size 0x18).
class NiAVObjectChildArray {
public:
    virtual ~NiAVObjectChildArray();
    NiAVObject** m_pBase;                           // +0x08 (+0x128 in NiNode)
    uint16_t m_usMaxSize;                           // +0x10 (+0x130 in NiNode)
    uint16_t m_usSize;                              // +0x12 (+0x132 in NiNode)
    uint16_t m_usESize;                             // +0x14 (+0x134 in NiNode)
    uint16_t m_usGrowBy;                            // +0x16 (+0x136 in NiNode)

    uint32_t GetSize() const { return m_usSize; }
    NiAVObject* GetAt(uint32_t uiIndex) const { return m_pBase[uiIndex]; }
};

// Stand-in for NiNode (PC_PDB_2019 size 0x140).
class NiNode : public NiAVObject {
public:
    NiAVObjectChildArray m_kChildren;               // +0x120
    uint32_t DirtyState;                            // +0x138
    float fMeshLODFadeAmount;                       // +0x13c

    template <class TFunctor>
    BSContainer::ForEachResult ForEachChild(const TFunctor& arFunctor) const {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (uint32_t i = 0; eResult == BSContainer::kContinue && i < m_kChildren.GetSize(); ++i) {
            NiAVObject* pChild = m_kChildren.GetAt(i);
            if (pChild) {
                eResult = arFunctor(pChild);
            }
        }
        return eResult;
    }
};

// Const iterator wrapper over BSTArray<T, BSTArrayHeapAllocator>.
template <class T>
struct BSTArrayBoneConstIterator {
    const T* pItem;
    explicit BSTArrayBoneConstIterator(const T* apItem) : pItem(apItem) {}
    bool operator!=(const BSTArrayBoneConstIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayBoneConstIterator& operator++() { ++pItem; return *this; }
    const T& operator*() const { return *pItem; }
};

template <class T>
inline BSTArrayBoneConstIterator<T> BoneArrayBegin(const BSTArray<T, BSTArrayHeapAllocator>& arArray) {
    return BSTArrayBoneConstIterator<T>(!arArray.size ? 0 : static_cast<const T*>(arArray.data));
}

template <class T>
inline BSTArrayBoneConstIterator<T> BoneArrayEnd(const BSTArray<T, BSTArrayHeapAllocator>& arArray) {
    return BSTArrayBoneConstIterator<T>(!arArray.size ? 0 : static_cast<const T*>(arArray.data) + arArray.size);
}

template <class T, class TFunctor>
inline BSContainer::ForEachResult ForEachBoneArray(
    const BSTArray<T, BSTArrayHeapAllocator>& arArray,
    const TFunctor& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (BSTArrayBoneConstIterator<T> it = BoneArrayBegin(arArray), itEnd = BoneArrayEnd(arArray); it != itEnd; ++it) {
        eResult = arFunctor(*it);
        if (eResult != BSContainer::kContinue) {
            break;
        }
    }
    return eResult;
}

namespace BSSkin {
// Stand-in for BSSkin::Instance (inherits NiObject/NiRefObject; BoneArray at +0x10).
class Instance : public NiRefObject {
public:
    BSTArray<NiAVObject*, BSTArrayHeapAllocator> BoneArray;   // +0x10
};
}

// Stand-in for BSGeometry (spSkinInstance at +0x140).
class BSGeometry : public NiAVObject {
public:
    NiPoint4 kModelBound;                           // +0x120
    NiProperty* spProperty0;                        // +0x130
    NiProperty* spProperty1;                        // +0x138
    BSSkin::Instance* spSkinInstance;               // +0x140
};

struct AddMissingBoneClosure;

// Inner lambda body (0x1401c5350): adds a bone missing from apSkeleton using apParentNode and increments m.
BSContainer::ForEachResult BipedAnim_lambda_91cfe80c_operator_call(const AddMissingBoneClosure* apClosure, NiAVObject* const& arBone);

struct AddMissingBoneClosure {
    NiNode*& rpSkeleton;
    NiNode*& rpParentNode;
    uint32_t& rm;

    AddMissingBoneClosure(NiNode*& arpSkeleton, NiNode*& arpParentNode, uint32_t& arm)
        : rpSkeleton(arpSkeleton), rpParentNode(arpParentNode), rm(arm) {}

    BSContainer::ForEachResult operator()(NiAVObject* const& arBone) const {
        return BipedAnim_lambda_91cfe80c_operator_call(this, arBone);
    }
};

class BipedAnim {
public:
    static void AddMissingBones(NiNode* apSkeleton, NiAVObject* apSkin, NiNode* apParentNode);
};

// src: PC_PDB_2019 0x1401c1d50
// Walks a skinned scene-graph subtree, adding any skin bones missing from apSkeleton, then recurses into children.
void BipedAnim::AddMissingBones(NiNode* apSkeleton, NiAVObject* apSkin, NiNode* apParentNode)
{
    if (apSkin) {
        NiNode* pNode = apSkin->IsNode();
        BSGeometry* pGeometry = apSkin->IsGeometry();
        if (pGeometry) {
            BSSkin::Instance* pSkin = pGeometry->spSkinInstance;
            if (pSkin) {
                uint32_t m = 0;
                ForEachBoneArray(pSkin->BoneArray, AddMissingBoneClosure(apSkeleton, apParentNode, m));
            }
        }
        if (pNode) {
            pNode->ForEachChild([&](NiAVObject* apChild) -> BSContainer::ForEachResult {
                AddMissingBones(apSkeleton, apChild, apParentNode);
                return BSContainer::kContinue;
            });
        }
    }
}
}   // namespace ns_BipedAnim_AddMissingBones

// @f4 0x1401c2420  shared/misc/BipedAnim.cpp:2805
namespace ns_BipedAnim_AddAddonNodes {
class NiNode;
class BSLight;
class NiLight;
class TESObjectREFR;
class BipedAnim;

enum BIPED_OBJECT { BIPED_OBJECT_NONE = -1 };

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& other);
    T* pPtr;
    operator bool() const { return pPtr != 0; }
};

class TESObjectLIGH
{
public:
    NiLight* GenDynamic(TESObjectREFR* apRefr, NiAVObject* apNode, bool abA, bool abB, bool abC, NiPointer<BSLight>* apOut, float afFade, bool abD);
};

class TESBoundObject
{
public:
    char pad00[0x1a];
    uint8_t formType;               // 0x1a
};

struct BIPOBJECT
{
    TESBoundObject* pParent;        // 0x00
    char pad08[0x58 - 0x8];
};

class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject);
    bool Flag() const { return (iFlags >> 4) & 1; }
    char pad00[0x18];
    uint32_t iFlags;                // 0x18
};

class TESObjectREFR
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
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
    virtual void v50();
    virtual void v51();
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
    virtual void v76();
    virtual void v77();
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
    virtual void v112();
    virtual void v113();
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
    virtual void v139();
    virtual void v140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void v161();
    virtual BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped();
    static bool AddAddonNodes(NiNode* apNode);
};

class BipedAnim
{
public:
    static void AddAddonNodes(NiNode* apClonedFrom, NiNode* apNode, BIPED_OBJECT aeAttachmentType, TESObjectREFR* apRequester, BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& apBiped);

    int refCount;
    int pad04;
    NiNode* pRoot;                  // 0x08
    BIPOBJECT object[42];           // 0x10
};

// src: PC_PDB_2019 0x1401c2420
void BipedAnim::AddAddonNodes(NiNode* apClonedFrom, NiNode* apNode, BIPED_OBJECT aeAttachmentType, TESObjectREFR* apRequester, BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& apBiped)
{
    BSXFlags* xflags = BSXFlags::Find((NiObjectNET*)apClonedFrom);
    if (xflags)
    {
        if (apRequester && aeAttachmentType != BIPED_OBJECT_NONE)
        {
            if (!apBiped)
                apBiped = apRequester->GetBiped();
            if (apBiped)
            {
                TESBoundObject* parent = apBiped.pPtr->object[aeAttachmentType].pParent;
                if (parent && parent->formType == 0x22)
                    ((TESObjectLIGH*)parent)->GenDynamic(apRequester, (NiAVObject*)apNode, true, true, false, 0, 0.0f, false);
            }
        }
        if (xflags->Flag())
            TESObjectREFR::AddAddonNodes(apNode);
    }
}
}   // namespace ns_BipedAnim_AddAddonNodes

// @f4 0x1401c2510  shared/misc/BipedAnim.cpp:2845
namespace ns_BipedAnim_GetLightingProperty {
typedef uint64_t (*StoredCallback1)();
typedef uint64_t (*StoredCallback2)(uint64_t);
extern uint8_t BSLightingShaderProperty_ms_RTTI[];

int64_t * BipedAnim_GetLightingProperty(int64_t *apObj)

{

  int64_t *value1;

  int64_t value2;

  int64_t *value3;

  if (apObj != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback1*>((*apObj + 0x40)))();

    if (value2 != 0) {

      value1 = (int64_t *)apObj[0x27];

      value3 = (int64_t *)0x0;

      if (value1 != (int64_t *)0x0) {

        value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x10)))((uint64_t)(value1));

        if (value2 == reinterpret_cast<uintptr_t>(BSLightingShaderProperty_ms_RTTI)) {

          value3 = value1;

        }

      }

      return value3;

    }

  }

  return (int64_t *)0x0;

}
}   // namespace ns_BipedAnim_GetLightingProperty

// @f4 0x1401c2570  shared/misc/BipedAnim.cpp:2864
namespace ns_BipedAnim_GetSkinBipedObject {
extern NiRTTI BSLightingShaderProperty_ms_RTTI;

class NiObject
{
public:
    virtual void v00(); virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void v03(); virtual void v04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void* IsGeometry();

    char pad8[0x28];
    uint64_t m_uiFlags;
};

class NiAVObject : public NiObject
{
public:
    char pad38[0x138 - 0x38];
    NiObject* m_spSkinInstance;
};

namespace BipedAnim {
NiObject* GetSkinBipedObject(NiAVObject* apObj);

// src: PC_PDB_2019 0x1401c2570
NiObject* GetSkinBipedObject(NiAVObject* apObj)
{
    if (!apObj || !apObj->IsGeometry())
        return 0;
    NiObject* pSkin = apObj->m_spSkinInstance;
    if (!pSkin || pSkin->GetRTTI() != &BSLightingShaderProperty_ms_RTTI)
        return 0;
    if ((pSkin->m_uiFlags & 0x400) > 0 || (pSkin->m_uiFlags & 0x200000) > 0)
        return pSkin;
    return 0;
}
}
}   // namespace ns_BipedAnim_GetSkinBipedObject

// @f4 0x1401c25e0  shared/misc/BipedAnim.cpp:2878
namespace ns_BipedAnim_GetSkinModelFlags {
class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual NiNode* IsNode();
};

template <class T>
struct NiTObjectArray
{
    const void* const* vtable;
    T* data;
    uint16_t capacity;
    uint16_t size;

    uint16_t GetSize() const { return size; }
    T GetAt(uint32_t index) const { return data[index]; }
};

class NiNode : public NiAVObject
{
public:
    uint8_t unk08[0x118];
    NiTObjectArray<NiAVObject*> children;
};

void* BipedAnim_GetSkinBipedObject(NiAVObject* object);

// Collects flag 2 for every object in the subtree that BipedAnim_GetSkinBipedObject accepts.
uint32_t BipedAnim_GetSkinModelFlags(NiAVObject* apObj)
{
    if (!apObj)
        return 0;
    uint32_t result = 0;
    if (BipedAnim_GetSkinBipedObject(apObj))
        result = 2;
    NiNode* node = apObj->IsNode();
    if (node)
    {
        for (uint32_t i = 0; i < node->children.GetSize(); ++i)
            result |= BipedAnim_GetSkinModelFlags(node->children.GetAt(i));
    }
    return result;
}
}   // namespace ns_BipedAnim_GetSkinModelFlags

// @f4 0x1401c2670  shared/misc/BipedAnim.cpp:3000

class NiAVObject;
void BSVisit_TraverseScenegraphAVObjects_lambda_bf3ef7aa(void* apThis, bool** appResult);

bool BipedAnim::FindSkinnedNode(NiAVObject* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	BSVisit_TraverseScenegraphAVObjects_lambda_bf3ef7aa(apThis, &pResult);
	return bResult;
}


// @f4 0x1401c26a0  shared/misc/BipedAnim.cpp:3280
void BSVisit_TraverseScenegraphAVObjects_lambda_170789d2(void* object, uint64_t** output);

uint64_t BipedAnim_FindParentExtra(void* object)
{
    uint64_t result = 0;
    uint64_t* resultPointer = &result;
    BSVisit_TraverseScenegraphAVObjects_lambda_170789d2(object, &resultPointer);
    return result;
}

// @f4 0x1401c2dd0  shared/misc/BipedAnim.cpp:3250
namespace ns_BipedAnim_GetBipedObject {
struct Block64 {  // src: reasoned
    uint64_t u0, u1, u2, u3, u4, u5, u6, u7;
};

struct TESNPC {  // src: RTTI
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t formType;
    uint8_t unk1b;
    uint32_t unk1c;
    Block64 blk020;
    Block64 blk060;
    Block64 blk0a0;
    Block64 blk0e0;
    Block64 blk120;
    Block64 blk160;
    Block64 blk1a0;
    Block64 blk1e0;
    Block64 blk220;
    Block64 blk260;
    uint64_t pFarSkin;
    uint64_t pPowerArmorFurn;
    uint64_t pDefOutfit;
    uint64_t pSleepOutfit;
    uint64_t pDefaultPackList;
    uint32_t unk2c8;
    uint16_t unk2cc;
    uint8_t unk2ce;
    int8_t unk2cf;
};


extern int32_t weaponToBipedObject[];

int32_t TESObjectREFR_GetShieldObject(void* ctx, const TESNPC* npc, BGSEquipIndex flag);

int32_t BipedAnim_GetBipedObject(TESObjectREFR* apActor, const TESNPC* apItem, BGSEquipIndex aEquipIndex) {  // src: reasoned
    if (apItem && apItem->formType == 0x2b) {
        if (aEquipIndex.uiIndex != 0) {
            return TESObjectREFR_GetShieldObject(apActor, apItem, aEquipIndex);
        }
        return weaponToBipedObject[apItem->unk2cf];
    }
    if (aEquipIndex.uiIndex != 0) {
        return TESObjectREFR_GetShieldObject(apActor, apItem, aEquipIndex);
    }
    return BO_WEAPON_HAND;
}
}   // namespace ns_BipedAnim_GetBipedObject

// @f4 0x1401c2e20  shared/misc/BipedAnim.cpp:3271
namespace ns_BipedAnim_GetBipedObjectEquipIndex {
extern uint32_t TESObjectREFR_GetShieldObject(void *object);
struct ObjectEqualityResult {
  ObjectEqualityResult(void *object, void *, uint32_t expected);
  uint32_t equal;
};

// src: reasoned construction of an object-property equality result.
ObjectEqualityResult::ObjectEqualityResult(void *apActor, void *,
                                           uint32_t aeBipedObject)
    : equal(aeBipedObject == TESObjectREFR_GetShieldObject(apActor)) {}
}   // namespace ns_BipedAnim_GetBipedObjectEquipIndex

// @f4 0x1401c31a0  shared/misc/BipedAnim.cpp:3238
namespace ns_BipedAnim_BuildObjectArray {
class TESBoundObject {
public:
    virtual ~TESBoundObject();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V28();
    virtual void V30();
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
    virtual bool IsPlayable() const;
};

class TBO_InstanceData;

class BGSObjectInstance {
public:
    bool operator==(const BGSObjectInstance& arRHS) const { return pObject == arRHS.pObject && pInstanceData == arRHS.pInstanceData; }

    TESBoundObject* pObject;
    TBO_InstanceData* pInstanceData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& arItem);
    uint32_t Find(const T& arItem) const
    {
        uint32_t uiIndex = 0xffffffff;
        for (uint32_t i = 0; i < size && uiIndex == 0xffffffff; ++i) {
            if (arItem == static_cast<T*>(data)[i])
                uiIndex = i;
        }
        return uiIndex;
    }
};

struct BIPOBJECT {
    BGSObjectInstance kItem;
    unsigned char pad10[0x48];
};

class BipedAnim {
public:
    void BuildObjectArray(BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>& arObjects);

    unsigned char pad00[0x10];
    BIPOBJECT kObjects[44];
};

// src: PC_PDB_2019 0x1401c31a0
void BipedAnim::BuildObjectArray(BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>& arObjectArray)
{
    for (int i = 0; i < 44; ++i) {
        BGSObjectInstance& rItem = kObjects[i].kItem;
        if (rItem.pObject && rItem.pObject->IsPlayable()) {
            if (arObjectArray.Find(rItem) == 0xffffffff)
                arObjectArray.Add(rItem);
        }
    }
}
}   // namespace ns_BipedAnim_BuildObjectArray

// @f4 0x1401c3470  shared/misc/BipedAnim.cpp:2241
namespace ns_BipedAnim_HideShowBufferedSkin {
class BipedAnim;
struct Node;

class NiAVObject
{
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Node* unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void* IsTriShape();
};

struct Node
{
    uint8_t unk00[0x128];
    NiAVObject** children;
    uint8_t unk130[2];
    uint16_t childCount;
};

void BipedAnim_HideShowSkinParts(void* ctx, void* leaf, uint32_t flags, uint8_t mode);

void BipedAnim_HideShowBufferedSkin(BipedAnim* ctx, NiAVObject* apObj, uint32_t aeBipedObject, bool abFirstPerson)
{
    if (apObj == 0)
        return;

    Node* node = apObj->unk20();
    if (node != 0)
    {
        for (uint32_t i = 0; i < node->childCount; ++i)
        {
            NiAVObject* child = node->children[i];
            BipedAnim_HideShowBufferedSkin(ctx, child, aeBipedObject, abFirstPerson);
        }
    }
    else
    {
        void* leaf = apObj->IsTriShape();
        BipedAnim_HideShowSkinParts(ctx, leaf, aeBipedObject, abFirstPerson);
    }
}
}   // namespace ns_BipedAnim_HideShowBufferedSkin

// @f4 0x1401c39e0  shared/misc/BipedAnim.cpp:2394


class NiAVObject;
// Consumes the value through the pointer.  src: reasoned name
extern "C" void BSVisit_TraverseScenegraphGeometries_lambda_79cae000(void* aObject, int** aValue);

// Forwards the parameter by address to the callee.
// src: reasoned name
void BipedAnim::HideHeadTri(NiAVObject* aObject, int aCount)
{
    int* pCount = &aCount;
    BSVisit_TraverseScenegraphGeometries_lambda_79cae000(aObject, &pCount);
}


// @f4 0x1401c4110  shared/misc/BipedAnim.cpp:2990
namespace ns_BipedAnim_AdjustSkinComplexion {
// src: RTTI
class Object;

int BSVisit_TraverseScenegraphGeometries_DoAdjustSkinComplexion(Object*,void*);

// src: PC_PDB_2019 0x1401c4110
enum BIPED_OBJECT
{
    BIPED_OBJECT_FIRST = 0
};

struct BIPOBJECT
{
    uint8_t data[3872];
};

struct Handle
{
    Handle(const Handle& other)
        : value(other.value)
    {
    }

    uint32_t value;
};

struct Functor
{
    Functor(BIPED_OBJECT object, BIPOBJECT* objects, Handle handle)
        : eObject(object), pObjects(objects), actorHandle(handle)
    {
    }

    BIPED_OBJECT eObject;
    BIPOBJECT* pObjects;
    Handle actorHandle;
};

// src: PC_PDB_2019 0x1401c4110
class BipedAnim
{
protected:
    void AdjustSkinComplexion(NiAVObject* apObj, BIPED_OBJECT aeBipedObject);

    uint8_t base[16];
    BIPOBJECT object;
    BIPOBJECT bufferedObjects;
    Handle hActorRef;
};

// src: PC_PDB_2019 0x1401c4110
void BipedAnim::AdjustSkinComplexion(NiAVObject* apObj, BIPED_OBJECT aeBipedObject)
{
    Functor adjustSkinComplexionFunctor(aeBipedObject, &object, hActorRef);
    BSVisit_TraverseScenegraphGeometries_DoAdjustSkinComplexion(reinterpret_cast<Object*>(apObj), &adjustSkinComplexionFunctor);
}
}   // namespace ns_BipedAnim_AdjustSkinComplexion

// @f4 0x1401c46f0  game/ai/AIProcess.h:1380
namespace ns_BipedAnim_lambda_2b709dc2_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BipedAnim_lambda_2b709dc2_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BipedAnim_lambda_2b709dc2_operator_call

// @f4 0x1401c4720  game/ai/AIProcess.h:1395
namespace ns_BipedAnim_lambda_b43830f0_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BipedAnim_lambda_b43830f0_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BipedAnim_lambda_b43830f0_operator_call

// @f4 0x1401c4740  shared/misc/BipedAnim.cpp:134
namespace ns_StripFaceBonesName {

struct AutoScrapBuffer
{
    char* pPtr;
};

extern size_t FaceBonesSuffixLenC;

void BSFixedString_ctor_2(FixedString* destination, const FixedString* source);
const char* BSFixedString_QString(const FixedString* text);
uint32_t BSFixedString_QLength(const FixedString* text);
void BSFixedString_operator_shl(FixedString* text, const char* replacement);
void MemoryManager_AutoScrapBuffer_ctor_uint64(AutoScrapBuffer* buffer, size_t size, size_t alignment);
void MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);
const char* BSstristr_BGSModelMaterialSwap(const char* text, const char* substring);

FixedString* StripFaceBonesName(FixedString* result, const FixedString* aOriginalName)
{
    BSFixedString_ctor_2(result, aOriginalName);
    const char* marker = BSstristr_BGSModelMaterialSwap(BSFixedString_QString(aOriginalName), "_faceBones");
    if (marker)
    {
        const size_t markerOffset = marker - BSFixedString_QString(aOriginalName);
        const uint32_t bufferSize = BSFixedString_QLength(aOriginalName) + 1;
        AutoScrapBuffer scratch;
        MemoryManager_AutoScrapBuffer_ctor_uint64(&scratch, bufferSize, 8);
        char* buffer = scratch.pPtr;
        memcpy_s(buffer, bufferSize, BSFixedString_QString(aOriginalName), bufferSize);

        const size_t suffixOffset = markerOffset + FaceBonesSuffixLenC;
        memmove_s(buffer + markerOffset, bufferSize - markerOffset,
                  buffer + suffixOffset, bufferSize - suffixOffset);
        BSFixedString_operator_shl(result, buffer);
        MemoryManager_AutoScrapBuffer_dtor(&scratch);
    }
    return result;
}
}   // namespace ns_StripFaceBonesName

// @f4 0x1401c4820  shared/misc/BipedAnim.cpp:166
namespace ns_StripFaceBonesNamesFromSkins {
// StripFaceBonesNamesFromSkins: starts a recursive walk of a scene object's tree (BSVisit_TraverseScenegraphGeometries_lambda_46f8217d) with a fresh visitor, and returns
// the walk's answer. The visitor is a private stand-in: it holds no state (its work is inlined in the walk).

struct WalkVisitor
{
};

int BSVisit_TraverseScenegraphGeometries_lambda_46f8217d(void* object, const WalkVisitor& visitor);   // the recursive walk

int StripFaceBonesNamesFromSkins(void* arNode)
{
    return BSVisit_TraverseScenegraphGeometries_lambda_46f8217d(arNode, WalkVisitor());
}
}   // namespace ns_StripFaceBonesNamesFromSkins

// @f4 0x1401c48f0  shared/misc/BipedAnim.cpp:186
namespace ns_ScaleSkinBones {
struct Pair {
    void* first;    // 00
    void* second;   // 08
};
void BSVisit_TraverseScenegraphGeometries_lambda_08be9c43(void* b, const Pair* pair);

void ScaleSkinBones(void* arNPC, void* arRootNode, void* arBoneScaleMap)
{
    Pair pair;
    pair.first = arNPC;
    pair.second = arBoneScaleMap;
    BSVisit_TraverseScenegraphGeometries_lambda_08be9c43(arRootNode, &pair);
}
}   // namespace ns_ScaleSkinBones

// @f4 0x1401c4940  shared/misc/BipedAnim.cpp:188
uint64_t TESNPC_ScaleSkinBones_BSSkin(uint64_t, uint64_t, uint32_t, uint32_t);

uint32_t BipedAnim_lambda_08be9c43_operator_call(uint64_t self, uint64_t apGeom)
{
    if (apGeom == 0) {
        return 0;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(apGeom + 0x140);
    if (value1 == 0) {
        return 0;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    TESNPC_ScaleSkinBones_BSSkin(value1, value2, 0, 0);
    return 0;
}

// @f4 0x1401c49c0  shared/misc/BipedAnim.cpp:566
namespace ns_BipedAnim_lambda_48165cac_operator_call {
struct Object;
struct Object2;

struct Object
{
    Object2* m0;
    unsigned char m8;
    void* m10;
    uint8_t pad9[0x7];
    Object(const Object& rhs_) { m0 = (&rhs_.m0)[0]; m8 = (&rhs_.m8)[0]; m10 = (&rhs_.m10)[0]; memcpy(pad9, (&rhs_.pad9)[0], sizeof(pad9)); }
    Object() {}
};

struct Object2
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};

__declspec(noalias) void NiNode_ForEachChild_lambda_ef41a04c(void*, void*, unsigned char);

int BipedAnim_lambda_48165cac_operator_call(Object* apArg1, void* arMod, unsigned char acIndex)
{
    StackObj20 tmp;
    tmp.m0 = arMod;
    StackObj20* arg = &tmp;
    tmp.m8 = &acIndex;
    tmp.m10 = &apArg1->m8;
    tmp.m18 = apArg1->m10;
    void* target = apArg1->m0->m0;
    NiNode_ForEachChild_lambda_ef41a04c(target, arg, acIndex);
    return BSContainer::Continue;
}
}   // namespace ns_BipedAnim_lambda_48165cac_operator_call

// @f4 0x1401c4a30  shared/misc/BipedAnim.cpp:569
namespace ns_BipedAnim_lambda_ef41a04c_operator_call {
struct Target
{
    char pad00[0x14];
    uint32_t key;           // 0x14
};

struct Context
{
    char pad00[0x1e50];
    uint32_t value;         // 0x1e50
};

struct Match
{
    char pad00[0x28];
    uint32_t key;           // 0x28
    uint8_t kind;           // 0x2c
};

struct Object;
struct Manager;

extern char BSConnectPoint_ChildOrigin_TagS;
extern Manager* TaskQueueInterface_pInstance;

Match* NiObjectNET_GetExtraData(Object* object, void* typeInfo);
void TaskQueueInterface_QueueBiped3DDetach(Manager* manager, uint32_t* value, Object* object, uint32_t flag);

struct Visitor
{
    Target* target;      // 0x00
    uint8_t* kind;                  // 0x08
    Context** context;   // 0x10
    uint8_t* flag;                  // 0x18

    int BipedAnim_lambda_ef41a04c_operator_call(Object* object);
};

int Visitor::BipedAnim_lambda_ef41a04c_operator_call(Object* apChild)
{
    Match* match = NiObjectNET_GetExtraData(apChild, &BSConnectPoint_ChildOrigin_TagS);
    if (match && match->key == target->key && match->kind == *kind)
    {
        uint32_t value = (*context)->value;
        TaskQueueInterface_QueueBiped3DDetach(TaskQueueInterface_pInstance, &value, apChild, *flag);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BipedAnim_lambda_ef41a04c_operator_call

// @f4 0x1401c4ad0  shared/misc/BipedAnim.cpp:830
namespace ns_BipedAnim_lambda_bb9b499b_operator_call {
class NiObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t IsLight() = 0;
};
uint64_t ShadowSceneNode_RemoveLight_NiLight(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
uint64_t PlayerCharacter_RemovePlayerLight(uint64_t, uint64_t, uint32_t);
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

extern uint64_t TESObjectREFR_pPlayerRefr;
extern uint64_t pPlayer_2;

uint32_t BipedAnim_lambda_bb9b499b_operator_call(uint64_t self, uint64_t apObj)
{
    uint64_t outputValue1;
    if (!(apObj == 0)) {
        const uint64_t value141 = *reinterpret_cast<const uint64_t*>(apObj);
        const uint64_t callResult251 = reinterpret_cast<NiObject*>(apObj)->IsLight();
        if (!(callResult251 == 0)) {
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(self);
            const uint64_t value451 = *reinterpret_cast<const uint64_t*>(value391);
            ShadowSceneNode_RemoveLight_NiLight(value451, callResult251);
            const uint64_t value531 = *reinterpret_cast<const uint64_t*>(self + 0x8);
            const uint64_t value571 = TESObjectREFR_pPlayerRefr;
            const uint64_t value641 = *reinterpret_cast<const uint64_t*>(value531);
            if (!(value641 != value571)) {
                outputValue1 = callResult251;
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult251)->value);
                const uint64_t value781 = *reinterpret_cast<const uint64_t*>(self + 0x10);
                const uint64_t value821 = pPlayer_2;
                const uint8_t value941 = *reinterpret_cast<const uint8_t*>(value781);
                PlayerCharacter_RemovePlayerLight(value821, reinterpret_cast<uintptr_t>(&outputValue1), static_cast<uint32_t>(value941));
                const uint64_t value1031 = outputValue1;
                if (!(value1031 == 0)) {
                    const uint32_t atomicValue1131 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value1031)->value));
                    if (!(atomicValue1131 != 0)) {
                        const uint64_t value1191 = *reinterpret_cast<const uint64_t*>(value1031);
                        reinterpret_cast<NiRefObject*>(value1031)->DeleteThis();
                    }
                }
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BipedAnim_lambda_bb9b499b_operator_call

// @f4 0x1401c4ee0  shared/misc/BipedAnim.cpp:1808
namespace ns_BipedAnim_lambda_ba6f0b0c_operator_call {
extern "C" void* NiObjectNET_GetExtraData(void* self, void* arg);
extern "C" void* BSClothExtraData_ExtraDataStr;

struct BipedAnim_lambda_ba6f0b0c_operator_call_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" bool BipedAnim_lambda_ba6f0b0c_operator_call(BipedAnim_lambda_ba6f0b0c_operator_call_Struct* self, void* apObj)
{
    void* result = NiObjectNET_GetExtraData(apObj, &BSClothExtraData_ExtraDataStr);
    uint8_t* flag = self->unk08;
    *flag = (result != nullptr) ? 1 : 0;
    return *self->unk08 != 0;
}
}   // namespace ns_BipedAnim_lambda_ba6f0b0c_operator_call

// @f4 0x1401c4f40  shared/misc/BipedAnim.cpp:1934
namespace ns_BipedAnim_lambda_8a2b0c07_operator_call {
class NiObject;
struct Object;
struct Type2_18;
struct Type3_10;
struct Type4_0;

class NiObject
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual unsigned __int64 V4();
};

struct Object
{
	Type4_0* p0;
	unsigned __int64 u8;
	Type3_10* p10;
	Type2_18* p18;
};

struct Type2_18
{
	unsigned char u0;
};

struct Type3_10
{
	unsigned int u0;
};

struct Type4_0
{
	unsigned __int64 u0;
};

unsigned __int64 BipedAnim_AttachSkinnedObject(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned char);

unsigned int BipedAnim_lambda_8a2b0c07_operator_call(Object* apThis, NiObject* apObject)
{
	if (apObject)
	{
	unsigned __int64 r0 = apObject->V4();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	unsigned __int64 r1 = BipedAnim_AttachSkinnedObject(apThis->u8, v0, 0, apThis->p10->u0, (unsigned char)apThis->p18->u0);
	apThis->p0->u0 = r1;
	}
	}
	return BSContainer::Continue;
}
}   // namespace ns_BipedAnim_lambda_8a2b0c07_operator_call

// @f4 0x1401c5120  shared/misc/BipedAnim.cpp:2396
namespace ns_BipedAnim_lambda_79cae000_operator_call {
enum BIPED_OBJECT
{
    BO_NONE = -1
};

namespace BSVisit
{
    enum BSVisitControl
    {
        Continue = 0,
        Stop = 1,
        SkipChildren = 2
    };
}


extern "C" unsigned int BSGeometrySegmentData_GetNumSegments(BSGeometrySegmentData* segmentData);


struct HideHeadTriLambda
{
    BIPED_OBJECT* aeBipedObject;
};

// src: PC_PDB_2019 0x1401c5120
BSVisit::BSVisitControl BipedAnim_lambda_79cae000_operator_call(HideHeadTriLambda* self, BSGeometry* apGeom)
{
    BSGeometrySegmentData* segmentData = apGeom->GetSegmentData();
    if (segmentData)
    {
        int object = *self->aeBipedObject;
        for (unsigned int i = 0; i < BSGeometrySegmentData_GetNumSegments(segmentData); ++i)
        {
            unsigned int subSegmentIndex = segmentData->GetSubSegmentIndex(i, object + 30);
            if (subSegmentIndex != 0xff)
                segmentData->DisableSegment(i, subSegmentIndex, false);
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BipedAnim_lambda_79cae000_operator_call

// @f4 0x1401c5610  shared/misc/BipedAnim.cpp:2627
namespace ns_BipedAnim_lambda_61e0ec46_operator_call {
struct Object;
struct Type1_0;
struct Type2_8;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

struct Type1_0
{
	unsigned __int64 u0;
};

struct Type2_8
{
	unsigned __int64 u0;
};

void BipedAnim_AddMissingBones(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int BipedAnim_lambda_61e0ec46_operator_call(Object* apThis, unsigned __int64 apChild)
{
	BipedAnim_AddMissingBones(apThis->p0->u0, apChild, apThis->p8->u0);
	return BSContainer::Continue;
}
}   // namespace ns_BipedAnim_lambda_61e0ec46_operator_call

// @f4 0x1401c5650  shared/misc/BipedAnim.cpp:3005
namespace ns_BipedAnim_lambda_bf3ef7aa_operator_call {
struct Vtbl {
    uint64_t unk_field_1[8];
    void* (__fastcall* func40)(void*);
};

struct Obj {
    Vtbl* vtable;
};

struct Result {
    uint8_t unk000[0x140];
    uint64_t unk140;
};

extern "C" bool BipedAnim_lambda_bf3ef7aa_operator_call(uint8_t** out, Obj* apObject)
{
    Result* result = static_cast<Result*>(apObject->vtable->func40(apObject));
    if (result != nullptr) {
        uint8_t* p = *out;
        *p = (result->unk140 != 0) ? 1 : 0;
    }
    uint8_t* p = *out;
    return *p != 0;
}
}   // namespace ns_BipedAnim_lambda_bf3ef7aa_operator_call

// @f4 0x1401c56a0  shared/misc/BipedAnim.cpp:3282
namespace ns_BipedAnim_lambda_170789d2_operator_call {
// The table this lookup reads and its first-stage lookup.  src: reasoned name
extern "C" uint8_t FixedStrings_strPrn[];
extern "C" void* NiObjectNET_GetExtraData(const void* pKey, void* pTable);

// Looks an entry up by key and reports whether the destination received one.
// src: reasoned name
bool BipedAnim_lambda_170789d2_operator_call(void*** pppDest, const void* apObject)
{
    *(*pppDest) = NiObjectNET_GetExtraData(apObject, FixedStrings_strPrn);
    return *(*pppDest) != NULL;
}
}   // namespace ns_BipedAnim_lambda_170789d2_operator_call

// @f4 0x1401c5700  shared/misc/BipedAnim.cpp:3610
namespace ns_BipedAnim_lambda_1de7ca08_operator_call {
// Saves the record to a stream: its pointer through slot +0x168, its value through slot +0x180, then a type-2
// trailer. Always reports success (0).
// src: reasoned name unknown; kept as the placeholder.

struct bhkNPCollisionObject {
    virtual void unk000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk018();
    virtual void unk020();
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
    virtual void SetSceneGraphObject();
    virtual void UpdateWorldData();
    virtual void Initialize();
    virtual void Convert();
    virtual void LockMotionImpl();
    virtual void WritePointer(void* value);   // +0x168
    virtual void AddToWorld();
    virtual void RemoveFromWorld();
    virtual void WriteUInt(uint32_t value);   // +0x180
};

struct Record {
    void* pointer;
    uint32_t value;
};

void bhkNPCollisionObject_SetMotionType(bhkNPCollisionObject* stream, uint32_t kind);

uint32_t BipedAnim_lambda_1de7ca08_operator_call(Record* record, bhkNPCollisionObject* apColObj)
{
    apColObj->WritePointer(record->pointer);
    apColObj->WriteUInt(record->value);
    bhkNPCollisionObject_SetMotionType(apColObj, 2);
    return BSVisit::Continue;
}
}   // namespace ns_BipedAnim_lambda_1de7ca08_operator_call

// @f4 0x1401c5760  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BipedAnim_lambda_a63eeb20_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BipedAnim_lambda_a63eeb20_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BipedAnim_lambda_a63eeb20_operator_call

// @f4 0x1401c57e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BipedAnim_lambda_9ebca2b1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BipedAnim_lambda_9ebca2b1_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BipedAnim_lambda_9ebca2b1_operator_call

// @f4 0x1401c5830  bsmain/BSQueuedResourceCollection.h:234
namespace ns_BipedAnim_lambda_7e5edb20_helper_func_cdecl {
// Same code as 0x141a02b80 (matched). Original name unknown.

bool BipedAnim_lambda_7e5edb20_helper_func_cdecl()
{
    return false;
}
}   // namespace ns_BipedAnim_lambda_7e5edb20_helper_func_cdecl

// @f4 0x1401c5840  bsmain/BSQueuedResourceCollection.h:234
namespace ns_BipedAnim_lambda_7e5edb20_operator_bool_cdecl_BSResource_RHandleType {
// src: reasoned name

extern unsigned char BipedAnim_lambda_7e5edb20_helper_func_cdecl_address[];

void* BipedAnim_lambda_7e5edb20_operator_bool_cdecl_BSResource_RHandleType()
{
    return BipedAnim_lambda_7e5edb20_helper_func_cdecl_address;
}
}   // namespace ns_BipedAnim_lambda_7e5edb20_operator_bool_cdecl_BSResource_RHandleType

// @f4 0x1401c5850  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BipedAnim_lambda_fe292b18_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1401c5860  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BipedAnim_lambda_fe292b18_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_Streamer_RescheduleEntry_BSTSmartPointer(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BipedAnim_lambda_fe292b18_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSTSmartPointer(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BipedAnim_lambda_fe292b18_operator_call

// @f4 0x1401c58e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BipedAnim_lambda_64070ba2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BipedAnim_lambda_64070ba2_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BipedAnim_lambda_64070ba2_operator_call

// @f4 0x1401c5970  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BipedAnim_lambda_c223a6b8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BipedAnim_lambda_c223a6b8_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BipedAnim_lambda_c223a6b8_operator_call

// @f4 0x1401c59c0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BipedAnim_lambda_c223a6b8_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1401c5a60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BipedAnim_lambda_f7787319_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BipedAnim_lambda_f7787319_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BipedAnim_lambda_f7787319_operator_call

// @f4 0x1401c5a80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BipedAnim_lambda_f7787319_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BipedAnim_lambda_f7787319_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BipedAnim_lambda_f7787319_helper_func_cdecl

// @f4 0x1401c5ad0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BipedAnim_lambda_0e1d8e7b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BipedAnim_lambda_0e1d8e7b_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BipedAnim_lambda_0e1d8e7b_operator_call

// @f4 0x1401c5b20  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BipedAnim_lambda_0e1d8e7b_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1401c5ba0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BipedAnim_lambda_39cb396c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BipedAnim_lambda_39cb396c_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BipedAnim_lambda_39cb396c_operator_call

// @f4 0x1401c5bf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BipedAnim_lambda_39cb396c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BipedAnim_lambda_39cb396c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BipedAnim_lambda_39cb396c_helper_func_cdecl

// @f4 0x1401c5cb0  game/ai/AIProcess.h:1441
namespace ns_BipedAnim_lambda_660359dd_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BipedAnim_lambda_660359dd_operator_call

// @f4 0x1401c5cf0  game/ai/AIProcess.h:1453
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BipedAnim_lambda_90c6c741_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}

// @f4 0x1401c5d30  shared/extradata/BGSObjectInstanceExtra.h:177
namespace ns_BipedAnim_lambda_e8e6ca59_operator_call {
// src: PC_PDB_2019 0x1401c5d30 (declaration types; members are read and written at byte offsets)

struct Item {
    uint64_t pad0[2];
    uint32_t flags;
    bool IsFlag7() const { return ((flags >> 7) & 1) != 0; }
};

struct Stack {
    uint8_t pad0[4];
    uint8_t b4;
    uint8_t pad5;
    uint8_t b6;
};

struct Args {
    Item* item;
    uint8_t* value;
    uint64_t* list;
    uint64_t extra;
};

void NiNode_ForEachChild_lambda_ef41a04c(uint64_t*, Args*);

struct Tree {
    uint64_t* head;
    void Visit(Item* item, uint8_t v, uint64_t* list, uint64_t extra)
    {
        Args args;
        args.item = item;
        args.value = &v;
        args.list = list;
        args.extra = extra;
        NiNode_ForEachChild_lambda_ef41a04c(head, &args);
    }
};

struct Owner {
    Tree* root;
    uint64_t list;
    uint64_t extra;
};

struct Outer {
    uint8_t* enabled;
    Owner* owner;
};

int BipedAnim_lambda_e8e6ca59_operator_call(Outer* self, Item* arMod, Stack* arData)
{
    if (!arData->b6) {
        if (!*self->enabled || !arMod->IsFlag7()) {
            Owner* o = self->owner;
            o->root->Visit(arMod, arData->b4, &o->list, o->extra);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BipedAnim_lambda_e8e6ca59_operator_call

// @f4 0x1401c5dc0  game/ai/AIProcess.h:1441
namespace ns_BipedAnim_lambda_2aef960e_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BipedAnim_lambda_2aef960e_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BipedAnim_lambda_2aef960e_operator_call

// @f4 0x1401c5e10  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_BipedAnim_lambda_a72887d3_operator_call {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
int BipedAnim_lambda_e8e6ca59_operator_call(void* object, void* found, uint32_t* source);

int BipedAnim_lambda_a72887d3_operator_call(void** object, uint32_t* arData)
{
    void* found = BGSObjectInstanceExtra_GetModFromID(*arData);
    if (found != NULL)
        return BipedAnim_lambda_e8e6ca59_operator_call(*object, found, arData);
    return BSContainer::Continue;
}
}   // namespace ns_BipedAnim_lambda_a72887d3_operator_call

// @f4 0x1401c5ee0  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiPointer_NiAVObject_BSScrapArrayAllocator_Add_NiAVObject {
// A reference-counted object the array keeps pointers to.
struct NiAVObject {
    void* dispatch;
    long m_uiRefCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer {
    NiAVObject* object;

    explicit ObjectPointer(NiAVObject* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->m_uiRefCount);
    }
};

// Allocator that keeps its items in the scrap heap's block.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    ObjectPointer* entries;
    uint32_t capacity;
};

// A BSTArray of ObjectPointer on the scrap allocator.
struct ObjectPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_NiPointer_NiAVObject_BSScrapArrayAllocator_Add_NiAVObject(ObjectPointerArray* array, NiAVObject* aP0)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity,
                                                  sizeof(ObjectPointer));
    if (index != uint32_t(-1))
        new (array->allocator.entries + index) ObjectPointer(aP0);
    return index;
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSScrapArrayAllocator_Add_NiAVObject

// @f4 0x1401c5f50  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BSConnectPoint {
struct EightByteArrayStorage {
    uint64_t* data;
    uint32_t capacity;
};
struct EightByteArray : EightByteArrayStorage {
    uint32_t size;
};
struct HeapAllocatorView {
    const void* dispatch;
    EightByteArray* array;
};
extern "C" const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern "C" bool BSTArrayBase_SetAllocSize(uint32_t* size, HeapAllocatorView* allocator,
                              uint32_t capacity, uint32_t requested, uint32_t elementSize);

extern "C" void AllocateSufficient_BSConnectPoint(EightByteArray* arArray, uint32_t auiNumToAdd)
{
    const uint32_t requested = arArray->size + auiNumToAdd;
    if (requested > arArray->capacity) {
        HeapAllocatorView allocator = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, arArray };
        BSTArrayBase_SetAllocSize(&arArray->size, &allocator, arArray->capacity, requested, sizeof(uint64_t));
    }
}
}   // namespace ns_AllocateSufficient_BSConnectPoint

// @f4 0x1401c5fb0  shared/misc/BipedAnim.cpp:3035
namespace ns_BipedAnim_CollectBipedAnimationProjects_6 {
extern "C" void BSFixedString_ctor(void* self);
extern "C" bool BipedAnim_RetrieveProjectForBipedSlot(void* self, uint32_t index, void* out);
extern "C" void* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Reserve(void* self);
extern "C" void BSFixedString_ctor_2(void* self, const void* other);
extern "C" void BSFixedString_dtor(void* self);


extern "C" bool BipedAnim_CollectBipedAnimationProjects_6(void* self, void* arProjectA)
{
    BSFixedString projectName;
    bool found = false;
    uint32_t i;
    BSFixedString_ctor(&projectName);
    i = 0;
    do {
        if (BipedAnim_RetrieveProjectForBipedSlot(self, i, &projectName)) {
            void* p = BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Reserve(arProjectA);
            if (p != nullptr) {
                BSFixedString_ctor_2(p, &projectName);
            }
            found = true;
        }
        ++i;
    } while (i < 0x2c);
    BSFixedString_dtor(&projectName);
    return found;
}
}   // namespace ns_BipedAnim_CollectBipedAnimationProjects_6

// @f4 0x1401c6080  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BGSObjectInstance {
void BGSObjectInstance_ctor(void* item, void* context);

struct Slot
{
    void* unk00;
    void* unk08;
};

struct SlotArray
{
    Slot* slots;
};

void BSTArray_ConstructItems_BGSObjectInstance(SlotArray* array, uint32_t aiStartIndex, uint32_t aiCount, void* aP0)
{
    Slot* slot = &array->slots[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (slot != 0)
            BGSObjectInstance_ctor(slot, aP0);
        ++slot;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BGSObjectInstance

// @f4 0x1401c6100  bscore/bstarrayalg.h:197
namespace ns_Find_BGSObjectInstance_ArrayEqualFunctor {
struct Entry
{
    uint64_t first;
    uint64_t second;
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct BGSObjectInstance
{
    uint64_t pObject;
    uint64_t spInstanceData;
};

int Find_BGSObjectInstance_ArrayEqualFunctor(Container* arArray, BGSObjectInstance* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int result = -1;
    for (; aiStartIndex < count; ++aiStartIndex)
    {
        if (result != -1)
            break;
        if (arValue->pObject == arArray->entries[aiStartIndex].first &&
            arValue->spInstanceData == arArray->entries[aiStartIndex].second)
            result = aiStartIndex;
    }
    return result;
}
}   // namespace ns_Find_BGSObjectInstance_ArrayEqualFunctor

// @f4 0x1401c6150  bscore/BSTArray.h:712
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_626d7614 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BipedAnim_lambda_626d7614_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_626d7614(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BipedAnim_lambda_626d7614_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_626d7614

// @f4 0x1401c61c0  bscore/BSTArray.h:712
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_85d514ab {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BipedAnim_lambda_85d514ab_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_85d514ab(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BipedAnim_lambda_85d514ab_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_85d514ab

// @f4 0x1401c6230  bscore/BSTArray.h:712
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_91cfe80c {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BipedAnim_lambda_91cfe80c_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_91cfe80c(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BipedAnim_lambda_91cfe80c_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_91cfe80c

// @f4 0x1401c62a0  shared/extradata/BGSObjectInstanceExtra.h:175
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_48165cac {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_a72887d3(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_48165cac(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_a72887d3(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_48165cac

// @f4 0x1401c62d0  shared/misc/BipedAnim.h:189
namespace ns_BipedAnim_ForEachBipedObject_BuildObjectArrayFunctor {


class BGSObjectInstance
{
public:
	bool operator==(const BGSObjectInstance& rhs) const { return object == rhs.object && instanceData == rhs.instanceData; }
	TESForm* object;                 // 00
	TBO_InstanceData* instanceData;  // 08
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
	unsigned Add(const T& item);
	const T& operator[](unsigned i) const { return static_cast<const T*>(this->data)[i]; }
	unsigned Find(const T& item) const
	{
		unsigned found = 0xFFFFFFFF;
		for (unsigned i = 0; i < size; ++i) {
			if (found != 0xFFFFFFFF)
				break;
			if (item == (*this)[i])
				found = i;
		}
		return found;
	}
};

struct BuildObjectArrayFunctor
{
	BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>* pArray;

	bool operator()(const BGSObjectInstance& arObject) const
	{
		if (arObject.object && arObject.object->IsBoundObject()) {
			if (pArray->Find(arObject) == 0xFFFFFFFF)
				pArray->Add(arObject);
		}
		return true;
	}
};

struct BIPOBJECT
{
	BGSObjectInstance instance;  // 00
	uint8_t unk10[0x48];
};

class BipedAnim
{
public:
	template <class F> void ForEachBipedObject(const F& visitor) const;

	uint8_t unk00[0x10];
	BIPOBJECT objects[44];  // 10
};

// src: PC_PDB_2019 0x1401c62d0
template <>
void BipedAnim::ForEachBipedObject<BuildObjectArrayFunctor>(const BuildObjectArrayFunctor& visitor) const
{
	for (int i = 0; i < 44; ++i)
		visitor(objects[i].instance);
}
}   // namespace ns_BipedAnim_ForEachBipedObject_BuildObjectArrayFunctor

// @f4 0x1401c63b0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_61e0ec46 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// The collision object of a scene-graph object.  src: RTTI

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI; layout src: modding community (CommonLibF4 NiAVObject)
class NiAVObject {
public:
    uint8_t pad00[0xb0];
    NiBound worldBound;                           // src: reasoned (+0xb0)
    uint8_t padC0[0x40];
    NiPointer<NiCollisionObject> collisionObject;  // src: modding community (CommonLibF4, +0x100)
};

// An array of scene-graph pointers.  src: modding community (Buffout 4 PDB, name); layout src: modding community
// (CommonLibF4 NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

// A scene-graph node with children.  src: RTTI; layout src: reasoned (children at +0x120)
class NiNode : public NiAVObject {
public:
    // NiNode::ForEachChild<_lambda_61e0ec467b3df0da4e0b6deaa1d5790b_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult NiNode_ForEachChild_lambda_61e0ec46(F& functor);

    uint8_t pad108[0x18];
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

// The parts an actor wears.  src: RTTI
class BipedAnim {
public:
    // BipedAnim::AddMissingBones  // src: modding community (Buffout 4 PDB)
    static void AddMissingBones(NiNode* skeleton, NiAVObject* object, NiNode* root);
};

// _lambda_61e0ec467b3df0da4e0b6deaa1d5790b_: adds the missing bones of each child (its type has no name in C++).
struct AddBones61e0ec46 {
    BSContainer::ForEachResult operator()(NiAVObject* child)
    {
        BipedAnim::AddMissingBones(skeleton, child, root);
        return BSContainer::kContinue;
    }

    NiNode*& skeleton;
    NiNode*& root;
};

// Calls the lambda on each child until it says to stop.
template <>
BSContainer::ForEachResult NiNode::NiNode_ForEachChild_lambda_61e0ec46<AddBones61e0ec46>(AddBones61e0ec46& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; result == BSContainer::kContinue && i < children.freeIndex; ++i) {
        NiAVObject* child = children.data[i].get();
        if (child) {
            result = functor(child);
        }
    }
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_61e0ec46

// @f4 0x1401c6420  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_8a2b0c07 {
class NiObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void* GetTarget();
};

struct NiNode {
    char pad000[0x128];
    NiObject** m_kChildren_m_pBase;     // 0x128
    char pad130[2];
    uint16_t m_kChildren_m_usSize;            // 0x132
};

struct Closure {
    void** result;                  // 0x00
    void* context;                  // 0x08
    uint32_t* mode;                 // 0x10
    uint8_t* flag;                  // 0x18
};

void* BipedAnim_AttachSkinnedObject(void* context, void* target, void* zero, uint32_t mode, uint8_t flag);

int NiNode_ForEachChild_lambda_8a2b0c07(NiNode* owner, Closure* aFunctor)
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= owner->m_kChildren_m_usSize)
            done = true;
        else
        {
            NiObject* child = owner->m_kChildren_m_pBase[i];
            if (child)
            {
                void* target = child->GetTarget();
                if (target)
                    *aFunctor->result = BipedAnim_AttachSkinnedObject(aFunctor->context, target, 0, *aFunctor->mode, *aFunctor->flag);
            }
            ++i;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_NiNode_ForEachChild_lambda_8a2b0c07

// @f4 0x1401c64b0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_ef41a04c {
// src: PC_PDB_2019 class and member names, with scene object layouts from the modding community.
class NiNode;


class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    NiBound m_kWorldBound;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    TESObjectREFR* m_pkUserData;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};


namespace BSContainer
{
    // src: PC_PDB_2019 enum type. The enumerator describes completing the traversal.
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: Reasoned names for the attachment key checked before queuing a detach.
class BipedAttachmentExtraData : public NiExtraData
{
public:
    const char* parentName;
    const char* attachmentName;
    uint32_t partID;
    bool firstPerson;
};

// src: PC_PDB_2019 handle type and task queue member.
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TaskQueueInterface
{
public:
    void QueueBiped3DDetach(ObjectRefHandle owner, NiAVObject* __restrict child, bool deferRemoval);
};

class BGSTextureSet;

// src: Modding community biped inventory layout. The attachment key names are reasoned.
struct BIPOBJECT
{
    TESForm* item;
    const BGSObjectInstanceExtra* modExtra;
    uint32_t slot;
    uint32_t partID;
    TESObjectARMA* addon;
    TESModel* part;
    NiPointer<NiAVObject> partClone;
    BShkbAnimationGraph* animationGraph;
    BSAnimationGraphManager* graphManager;
    BGSTextureSet* textureSet;
    NiPointer<NiAVObject> attachParent;
    NiPointer<NiAVObject> attachChild;
};

class BipedAnim
{
public:
    uint32_t refCount;
    NiPointer<NiNode> root;
    BIPOBJECT objects[44];
    BIPOBJECT bufferedObjects[44];
    ObjectRefHandle actorRef;
};

extern const BSFixedString BSConnectPoint_ChildOrigin_TagS;
extern TaskQueueInterface* TaskQueueInterface_pInstance;

// src: Reasoned names for the detach operation's captures.
struct QueueBipedDetach
{
    const BIPOBJECT& part;
    const bool& firstPerson;
    BipedAnim* const& biped;
    const bool& deferRemoval;

    BSContainer::ForEachResult operator()(NiAVObject* child) const
    {
        if (!child)
            return BSContainer::kContinue;

        const BipedAttachmentExtraData* attachment =
            static_cast<const BipedAttachmentExtraData*>(child->GetExtraData(BSConnectPoint_ChildOrigin_TagS));
        if (attachment && attachment->partID == part.partID && attachment->firstPerson == firstPerson)
            TaskQueueInterface_pInstance->QueueBiped3DDetach(biped->actorRef, child, deferRemoval);

        return BSContainer::kContinue;
    }
};

class NiNode : public NiAVObject
{
public:
    template <class Functor>
    BSContainer::ForEachResult ForEachChild(const Functor& aFunctor) const;

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

// src: PC_PDB_2019 0x1401c64b0
template <>
BSContainer::ForEachResult NiNode::ForEachChild<QueueBipedDetach>(const QueueBipedDetach& aFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t index = 0; result == BSContainer::kContinue && index < m_kChildren.m_usSize; ++index)
    {
        NiAVObject* child = m_kChildren.m_pBase[index].m_pObject;
        result = aFunctor(child);
    }
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_ef41a04c

// @f4 0x1401c6570  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_e8e6ca59 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_a72887d3(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_e8e6ca59(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_a72887d3(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_e8e6ca59

// @f4 0x1401c6590  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_a72887d3 {
// addr: 0x1401c6590

namespace BGSMod {
namespace Attachment {
class Mod
{
public:
    char m_pad00[0x10];
    unsigned int uiFormFlags;   // +0x10
};
}
}

// One typed block of a data buffer: byte size and type id packed together.
struct BSDataBufferBlock
{
    unsigned int uiSize : 24;
    unsigned int uiType : 8;
};

template <unsigned int N>
class BSTDataBuffer
{
public:
    char* pData;            // +0x00
    unsigned int uiSize;    // +0x08

    template <class T>
    unsigned int GetData(unsigned int auiType, T*& arpData) const
    {
        arpData = 0;
        if (pData)
        {
            const BSDataBufferBlock* pBlock = (const BSDataBufferBlock*)(pData + uiSize);
            if (pBlock)
            {
                unsigned int uiOffset = 0;
                for (unsigned int i = 0; i < N; ++i, ++pBlock)
                {
                    if (pBlock->uiType == auiType)
                    {
                        arpData = (T*)(pData + uiOffset);
                        return pBlock->uiSize / sizeof(T);
                    }
                    if (pBlock->uiType == 0xff)
                    {
                        break;
                    }
                    uiOffset += pBlock->uiSize;
                }
            }
        }
        return 0;
    }
};

struct ModIndexData
{
    unsigned int uiModID;       // +0x00
    unsigned char ucAttachIndex;// +0x04
    unsigned char ucRank;       // +0x05
    bool bDisabled;             // +0x06
};

struct ModIndexFunctor;

class BGSObjectInstanceExtra
{
public:
    char m_pad00[0x18];
    const BSTDataBuffer<1>* pData;  // +0x18
    unsigned short usItemIndex;     // +0x20

    void BGSObjectInstanceExtra_ForEachModIndexData_lambda_a72887d3(ModIndexFunctor& arFunctor) const;
};

BGSMod::Attachment::Mod* BGSObjectInstanceExtra_GetModFromID(unsigned int auiModID);   // BGSObjectInstanceExtra::GetModFromID

struct ApplyModFunctor
{
    BGSMod::Attachment::Mod* pMod;
    unsigned char* pucAttachIndex;
    void* pTarget;
    void* pUser;
};

void NiNode_ForEachChild_lambda_ef41a04c(void* apObject, ApplyModFunctor& arFunctor);

inline void ApplyToObject(void* apObject, void* apUser, BGSMod::Attachment::Mod* apMod, unsigned char* apucAttachIndex, void* apTarget)
{
    ApplyModFunctor functor = { apMod, apucAttachIndex, apTarget, apUser };
    NiNode_ForEachChild_lambda_ef41a04c(apObject, functor);
}

struct ModVisitor
{
    void** ppObject;    // +0x00
    void* target;       // +0x08
    void* pUser;        // +0x10

    void operator()(BGSMod::Attachment::Mod* apMod, unsigned char aucAttachIndex)
    {
        ApplyToObject(*ppObject, pUser, apMod, &aucAttachIndex, &target);
    }
};

struct FilteredModVisitor
{
    const bool* pbSkipFlagged;
    ModVisitor* pVisitor;

    void operator()(BGSMod::Attachment::Mod* apMod, const unsigned char& aucAttachIndex)
    {
        if (*pbSkipFlagged && ((unsigned char)(apMod->uiFormFlags >> 7) & 1))
        {
            return;
        }
        (*pVisitor)(apMod, aucAttachIndex);
    }
};

struct ModIndexFunctor
{
    FilteredModVisitor* pFunctor;

    void operator()(ModIndexData& arData)
    {
        BGSMod::Attachment::Mod* pMod = BGSObjectInstanceExtra_GetModFromID(arData.uiModID);
        if (pMod)
        {
            const bool bDisabled = arData.bDisabled;
            FilteredModVisitor& rFunctor = *pFunctor;
            if (!bDisabled)
                rFunctor(pMod, arData.ucAttachIndex);
        }
    }
};

// src: public PC_PDB_2019 0x1401c6590 BGSObjectInstanceExtra::ForEachModIndexData
void BGSObjectInstanceExtra::BGSObjectInstanceExtra_ForEachModIndexData_lambda_a72887d3(ModIndexFunctor& arFunctor) const
{
    if (pData)
    {
        ModIndexData* pIndexData;
        unsigned int uiCount = pData->GetData(0, pIndexData);
        for (unsigned int i = 0; i < uiCount; ++i)
        {
            arFunctor(pIndexData[i]);
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_a72887d3

// @f4 0x1401c6870  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BGSObjectInstance_ArrayEqualFunctor {

// Table of scope entries with the element count in the functor vtable slot
// that follows the allocator pointer.
struct ScopeTable {
    BGSObjectInstance* entries;
    uint64_t unused;
    uint32_t size;
};

// Returns true when no entry of the table matches the given 16-byte key.
bool IsInArray_BGSObjectInstance_ArrayEqualFunctor(ScopeTable* arArray, const BGSObjectInstance* arValue) {
    uint32_t index = 0;
    uint32_t found = 0xFFFFFFFF;
    for (; index < arArray->size && found == 0xFFFFFFFF; ++index) {
        const BGSObjectInstance& entry = arArray->entries[index];
        if (arValue->pObject == entry.pObject && arValue->spInstanceData == entry.spInstanceData) {
            found = index;
        }
    }
    return found != 0xFFFFFFFF;
}
}   // namespace ns_IsInArray_BGSObjectInstance_ArrayEqualFunctor

// @f4 0x1401c68d0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BGSObjectInstance_BSTArrayHeapAllocator_BGSObjectInstance {
struct BGSObjectInstance
{
    const TESForm* pObject;
    const TBO_InstanceData* spInstanceData;

    bool operator==(const BGSObjectInstance& other) const
    {
        return pObject == other.pObject && spInstanceData == other.spInstanceData;
    }
};

struct BindingArray
{
    const BGSObjectInstance* entries;
    void* allocator;
    uint32_t count;
};

bool IsInArray_BGSObjectInstance_BSTArrayHeapAllocator_BGSObjectInstance(const BindingArray* arArray, const BGSObjectInstance& arValue)
{
    uint32_t index = 0;
    uint32_t found = uint32_t(-1);
    const uint32_t count = arArray->count;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (found != uint32_t(-1))
                break;
            const BGSObjectInstance* entry = reinterpret_cast<const BGSObjectInstance*>(
                reinterpret_cast<const uint8_t*>(arArray->entries) + byteOffset);
            if (arValue == *entry)
                found = index;
            ++index;
            byteOffset += sizeof(BGSObjectInstance);
        } while (index < count);
    }
    return found != uint32_t(-1);
}
}   // namespace ns_IsInArray_BGSObjectInstance_BSTArrayHeapAllocator_BGSObjectInstance

// @f4 0x1401c6930  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_170789d2 {
extern void* NiObjectNET_GetExtraData(void*, void*);
extern unsigned char FixedStrings_strPrn[];

struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void* v4();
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

    int BSVisit_TraverseScenegraphAVObjects_lambda_170789d2(void*** arg);
};

int NiAVObject::BSVisit_TraverseScenegraphAVObjects_lambda_170789d2(void*** visitor)
{
    uint32_t i = 0;
    int result = 0;
    if (this) {
        **visitor = NiObjectNET_GetExtraData(this, FixedStrings_strPrn);
        result = (**visitor != nullptr);
        if (result == 2) {
            result = 0;
        } else {
            void* inner = this->v4();
            if (inner) {
                uint32_t count = *(uint16_t*)((uint8_t*)inner + 0x132);
                if (count != 0) {
                    do {
                        if (result == 1) {
                            break;
                        }
                        NiAVObject* child = *(NiAVObject**)(*(uint8_t**)((uint8_t*)inner + 0x128) + (uint64_t)i * 8);
                        result = child->BSVisit_TraverseScenegraphAVObjects_lambda_170789d2(visitor);
                        ++i;
                    } while (i < count);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_170789d2

// @f4 0x1401c69f0  bsmain/bsnodevisitation.h:431
struct TraversalVisitor;

int BipedAnim_lambda_b5488091_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_b5488091(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = BipedAnim_lambda_b5488091_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_b5488091(child, visitor);
                }
            }
        }
    }
    return result;
}

// @f4 0x1401c6ac0  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_ba6f0b0c {
void* NiObjectNET_GetExtraData(void*, void*);
extern uint8_t BSClothExtraData_ExtraDataStr;

struct Visitor {
    void* m0;
    uint8_t* pFlag;
};

class NiAVObject {
public:
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void* vf4();
};

struct Node {
    uint8_t pad0[0x128];
    NiAVObject** objects;
    uint8_t pad1[0x2];
    uint16_t count;
};

int BSVisit_TraverseScenegraphAVObjects_lambda_ba6f0b0c(NiAVObject* apAVObject, const Visitor& visitor)
{
    uint32_t i = 0;
    int result = 0;
    if (apAVObject) {
        bool found = NiObjectNET_GetExtraData(apAVObject, &BSClothExtraData_ExtraDataStr) != 0;
        visitor.pFlag[0] = found;
        result = (visitor.pFlag[0] != 0);
        if (result == 2) {
            result = 0;
        } else {
            Node* node = (Node*)apAVObject->vf4();
            if (node) {
                uint32_t count = node->count;
                if (count != 0) {
                    do {
                        if (result == 1)
                            break;
                        NiAVObject* child = node->objects[i];
                        result = BSVisit_TraverseScenegraphAVObjects_lambda_ba6f0b0c(child, visitor);
                        ++i;
                    } while (i < count);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_ba6f0b0c

// @f4 0x1401c6b80  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_bb9b499b {
struct TraversalVisitor;

int BipedAnim_lambda_bb9b499b_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_bb9b499b(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = BipedAnim_lambda_bb9b499b_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_bb9b499b(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_bb9b499b

// @f4 0x1401c6c50  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_bf3ef7aa {
// Scene graph visit: stops at the first object whose geometry has a skin.

struct Object3;

struct Geometry
{
    char pad0[0x140];
    void* skinInstance;  // +0x140
};

struct NiAVObject
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Object3* unk20();  // +0x20
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Geometry* IsGeometry();  // +0x40
};

struct Object3 : NiAVObject
{
    char pad8[0x120];
    NiAVObject** children;  // +0x128
    unsigned short capacity;          // +0x130
    unsigned short count;             // +0x132

    NiAVObject* GetAt(unsigned int index) const { return children[index]; }
};

enum BSVisitControl
{
    kContinue = 0,
    kStop = 1,
    kSkipChildren = 2
};

struct Visitor
{
    bool* found;

    BSVisitControl operator()(NiAVObject* obj) const
    {
        Geometry* geom = obj->IsGeometry();
        if (geom)
            *found = geom->skinInstance != 0;
        return *found ? kStop : kContinue;
    }
};

// src: PC_PDB_2019 0x1401c6c50
BSVisitControl BSVisit_TraverseScenegraphAVObjects_lambda_bf3ef7aa(NiAVObject* apAVObject, const Visitor& visitor)
{
    BSVisitControl result = kContinue;
    if (apAVObject) {
        result = visitor(apAVObject);
        if (result == kSkipChildren) {
            result = kContinue;
        } else {
            Object3* node = apAVObject->unk20();
            if (node) {
                unsigned int count = node->count;
                for (unsigned int i = 0; i < count && result != kStop; ++i)
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_bf3ef7aa(node->GetAt(i), visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_bf3ef7aa

// @f4 0x1401c6d20  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_08be9c43 {
extern "C" void TESNPC_ScaleSkinBones_BSSkin(void* p, void* arg, uint32_t a, uint32_t b);

struct NiNode;
struct BSGeom {
    uint8_t pad00[0x140];
    void* p140;
};
struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeom* IsGeometry();
};
struct NiNode : public NiAVObject {
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {
    void* pad00;
    void* arg;
    uint32_t operator()(BSGeom* g) const {
        if (g->p140) {
            TESNPC_ScaleSkinBones_BSSkin(g->p140, arg, 0, 0);
        }
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x1401c6d20
uint32_t Traverse(NiAVObject* apAVObject, Functor& visitor) {
    uint32_t res = 0;
    if (apAVObject) {
        BSGeom* geom = apAVObject->IsGeometry();
        if (geom) {
            res = visitor(geom);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject* child = node->children[i];
                    res = Traverse(child, visitor);
                }
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_08be9c43

// @f4 0x1401c6de0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_79cae000 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BipedAnim_lambda_79cae000_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_79cae000(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BipedAnim_lambda_79cae000_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_79cae000(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_79cae000

// @f4 0x1401c6ea0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_46f8217d {
extern "C" void* StripFaceBonesName(void* outStr, void* namePtr);
extern "C" void NiObjectNET_SetName_2(void* g, void* str);
extern "C" void BSFixedString_dtor(void* str);

struct NiNode;
struct BSGeom {
    uint8_t pad00[0x10];
    void* name;
    uint8_t pad18[0x128];
    void* p140;
};
struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeom* IsGeometry();
};
struct NiNode : public NiAVObject {
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {

    uint32_t operator()(BSGeom* g) const {
        if (g->p140) {
            uint64_t tmp;
            void* s = StripFaceBonesName(&tmp, &g->name);
            NiObjectNET_SetName_2(g, s);
            BSFixedString_dtor(&tmp);
        }
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x1401c6ea0
uint32_t Traverse(NiAVObject* apAVObject, Functor& visitor) {
    uint32_t res = 0;
    if (apAVObject) {
        BSGeom* geom = apAVObject->IsGeometry();
        if (geom) {
            res = visitor(geom);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject* child = node->children[i];
                    res = Traverse(child, visitor);
                }
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_46f8217d

// @f4 0x1401c6f90  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_DoAdjustSkinComplexion {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int DoAdjustSkinComplexion_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_DoAdjustSkinComplexion(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = DoAdjustSkinComplexion_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_DoAdjustSkinComplexion(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_DoAdjustSkinComplexion

// @f4 0x1401c7050  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_RemoveDecalsFunctor {
struct Node;
struct Leaf;

class NiAVObject {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Node* unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t count;
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;

void BGSDecalManager_RemoveAllDecalsFrom3D(void* manager, Leaf* leaf);

int BSVisit_TraverseScenegraphGeometries_RemoveDecalsFunctor(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->IsGeometry()) {
            BGSDecalManager_RemoveAllDecalsFrom3D(BSTSingletonSDMBase_pinstanceS_BGSDecalManager, leaf);
        } else if (Node* node = apAVObject->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_RemoveDecalsFunctor(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_RemoveDecalsFunctor

// @f4 0x1401c7120  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_1de7ca08 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int BipedAnim_lambda_1de7ca08_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_1de7ca08(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = BipedAnim_lambda_1de7ca08_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_1de7ca08(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_1de7ca08

// @f4 0x1401c7230  shared/tesforms/objects/BGSObjectInstance.h:63
namespace ns_BGSObjectInstanceT_TESObjectARMO_ctor_TBO_InstanceData {
void BGSObjectInstance_ctor_TESForm(void* apThis);

void* BGSObjectInstanceT_TESObjectARMO_ctor_TBO_InstanceData(void* apThis)
{
	BGSObjectInstance_ctor_TESForm(apThis);
	return apThis;
}
}   // namespace ns_BGSObjectInstanceT_TESObjectARMO_ctor_TBO_InstanceData

// @f4 0x1401c7250  shared/tesforms/objects/BGSObjectInstance.h:64
namespace ns_BGSObjectInstanceT_TESObjectWEAP_ctor_BGSObjectInstance {
struct BGSObjectInstance;

struct BGSObjectInstance
{
	unsigned __int64 pObject;
	unsigned __int64 spInstanceData;
};

void BGSObjectInstance_ctor_TESForm(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 BGSObjectInstanceT_TESObjectWEAP_ctor_BGSObjectInstance(unsigned __int64 auiArg0, BGSObjectInstance* arObjectInstance)
{
	BGSObjectInstance_ctor_TESForm(auiArg0, arObjectInstance->pObject, arObjectInstance->spInstanceData);
	return auiArg0;
}
}   // namespace ns_BGSObjectInstanceT_TESObjectWEAP_ctor_BGSObjectInstance

// @f4 0x1401c7270  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_NiPointer_NiAVObject_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_NiPointer_NiAVObject_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_NiPointer_NiAVObject_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1401c72e0  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_NiPointer_NiAVObject_BSScrapArrayAllocator_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_NiPointer_NiAVObject_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1401c7580  game/magic/ReferenceEffectControllers.h:210
namespace ns_OwnedController_ctor_BGSArtObject {
class BGSArtObject;
class OwnedController;

struct RefCountedNiObject {
    char pad00[8];
    volatile long refCount;
};

struct BSPointerHandleTESObjectREFR {
    uint64_t value;
};

extern "C" uint32_t BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(BSPointerHandleTESObjectREFR* result, TESObjectREFR* target);
extern "C" void OwnedController_SetTargetReference(OwnedController* controller, TESObjectREFR* target);
extern "C" void OwnedController_UpdateAttachRootOverride(OwnedController* controller);

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern void* OwnedController_vftable;

class ReferenceEffectController {
public:
    void* vtable;
};

class OwnedController : public ReferenceEffectController {
public:
    OwnedController(TESObjectREFR* apTarget, BGSArtObject* apArt, TESObjectREFR* apFacingTarget, NiAVObject* apAttachRootOverride);

    TESEffectShader* pShader;
    BGSArtObject* pArt;
    NiAVObject* spAttachRootOverride;
    BSPointerHandleTESObjectREFR hTarget;
    BSPointerHandleTESObjectREFR hFacingTarget;
};

// src: PC_PDB_2019 0x1401c7580
OwnedController::OwnedController(TESObjectREFR* apTarget, BGSArtObject* apArt, TESObjectREFR* apFacingTarget, NiAVObject* apAttachRootOverride)
{
    ReferenceEffectController::vtable = &OwnedController_vftable;
    pShader = nullptr;
    pArt = apArt;
    spAttachRootOverride = apAttachRootOverride;
    if (apAttachRootOverride) {
        _InterlockedIncrement(&((RefCountedNiObject*)apAttachRootOverride)->refCount);
    }
    hTarget.value = 0;
    uint32_t handleValue;
    if (apFacingTarget && (*(uint32_t*)((uint8_t*)apFacingTarget + 0x28) & 0x3ff) == 0) {
        handleValue = BSUntypedPointerHandle_21_5_hNull;
    }
    else {
        BSPointerHandleTESObjectREFR result;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&result, apFacingTarget);
        handleValue = (uint32_t)result.value;
    }
    *(uint32_t*)((uint8_t*)this + 0x24) = handleValue;
    OwnedController_SetTargetReference(this, apTarget);
    OwnedController_UpdateAttachRootOverride(this);
}
}   // namespace ns_OwnedController_ctor_BGSArtObject

// @f4 0x1401c7680  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_NiAVObject_BSScrapArrayAllocator_dtor {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);


// BSTArray<NiPointer<NiAVObject>, BSScrapArrayAllocator>
struct NiPointerNiAVObjectArray : BSScrapArrayAllocator, BSTArrayBase {
    void BSTArray_NiPointer_NiAVObject_BSScrapArrayAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: releases every item, frees the block, then runs the base destructor.
void NiPointerNiAVObjectArray::BSTArray_NiPointer_NiAVObject_BSScrapArrayAllocator_dtor()
{
    if (data) {
        NiPointer<NiAVObject>* items = (NiPointer<NiAVObject>*)data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<NiAVObject>();
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSScrapArrayAllocator_dtor

// @f4 0x1401c7780
namespace ns_BSCloningProcess_dtor {
extern "C" {
    void BSTScatterTableBase_dtor_NiObject_bool_256(void* param);
    void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void* param);
}

void BSCloningProcess_dtor(void* param) {
    BSTScatterTableBase_dtor_NiObject_bool_256((uint8_t*)param + 0x38);
    BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256((uint8_t*)param + 8);
}
}   // namespace ns_BSCloningProcess_dtor

// @f4 0x1401c77a0
namespace ns_BSModelDB_HandleListHead_HandleList_dtor {
class NiNode;


namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint64_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryBucketQueue<ModelEntry, 512> ReleaseQueue;
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

extern "C" ModelDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;

template <class T, class DB>
BSResource::RHandleType<T, DB>::~RHandleType() {
    T* pEntry = this->pEntry;
    if (pEntry) {
        DB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry))
            pDB->ReleaseQueue.Push(pEntry);
    }
}

namespace BSModelDB {
    class HandleListHead {
    public:
        class HandleList {
        public:
            BSResource::RHandleType<ModelEntry, ModelDB> hHandle;
            HandleList* pNext;
            ~HandleList();
        };
    };
}

// src: PC_PDB_2019 0x1401c77a0
BSModelDB::HandleListHead::HandleList::~HandleList() {
}
}   // namespace ns_BSModelDB_HandleListHead_HandleList_dtor

// @f4 0x1401c7810
namespace ns_OwnedController_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct OwnedController
{
	char pad00[0x18];
	NiRefObject* spAttachRootOverride;
};
void ReferenceEffectController_dtor(OwnedController* apThis);

void OwnedController_dtor(OwnedController* apThis)
{
	if (NiRefObject* p18 = apThis->spAttachRootOverride)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	ReferenceEffectController_dtor(apThis);
}
}   // namespace ns_OwnedController_dtor

// @f4 0x1401c7840  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BipedAnim {
struct WeaponAnimationGraphManagerHolder
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x8];
    long uiRefCount;
};

struct RefPointerSlot
{
    WeaponAnimationGraphManagerHolder* pointer;
};

RefPointerSlot* BSTSmartPointer_operator_assign_BipedAnim(RefPointerSlot* target, RefPointerSlot* aRhs)
{
    WeaponAnimationGraphManagerHolder* newPointer = aRhs->pointer;
    WeaponAnimationGraphManagerHolder* oldPointer = target->pointer;
    if (newPointer != oldPointer)
    {
        if (newPointer != NULL)
            _InterlockedIncrement(&newPointer->uiRefCount);
        target->pointer = newPointer;
        if (oldPointer != NULL)
        {
            if (_InterlockedDecrement(&oldPointer->uiRefCount) == 0)
                oldPointer->unknown000(1);
        }
    }
    return target;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BipedAnim

// @f4 0x1401c7880  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BipedAnim_2 {
// A reference-counted object with a virtual destructor; the count lives at +0x10.  src: modding community (BSIntrusiveRefCounted)
struct WeaponAnimationGraphManagerHolder {
    virtual ~WeaponAnimationGraphManagerHolder();
    char unknown008[0x8];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    WeaponAnimationGraphManagerHolder* object;

    RefPtr* BSTSmartPointer_operator_assign_BipedAnim_2(WeaponAnimationGraphManagerHolder* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_BipedAnim_2(WeaponAnimationGraphManagerHolder* apRhs)
{
    WeaponAnimationGraphManagerHolder* old = object;
    if (apRhs != old) {
        if (apRhs)
            _InterlockedIncrement(&apRhs->refCount);
        object = apRhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BipedAnim_2

// @f4 0x1401c78c0  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_ModelReferenceEffect_operator_assign_BipedAnim(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1401c7900  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_ModelReferenceEffect_operator_assign_BipedAnim_2 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_ModelReferenceEffect_operator_assign_BipedAnim_2(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_ModelReferenceEffect_operator_assign_BipedAnim_2

// @f4 0x1401c7940  gamebryo/corelibs/nimain/nismartpointer.h:143
namespace ns_NiPointer_NiNode_operator_assign_BipedAnim {
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiNode_operator_assign_BipedAnim(OwnedRef** destination, OwnedRef* const* arPtr) {
    auto next = *arPtr;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_NiNode_operator_assign_BipedAnim

// @f4 0x1401c7980  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_NiObject_operator_assign_BipedAnim {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiObject_operator_assign_BipedAnim(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiObject_operator_assign_BipedAnim

// @f4 0x1401c79c0  gamebryo/corelibs/nimain/nismartpointer.h:143
namespace ns_NiPointer_NiTexture_operator_assign_BipedAnim {
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiTexture_operator_assign_BipedAnim(OwnedRef** destination, OwnedRef* const* arPtr) {
    auto next = *arPtr;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_NiTexture_operator_assign_BipedAnim

// @f4 0x1401c7bc0  shared/misc/BipedAnim.cpp:3221
namespace ns_BuildObjectArrayFunctor_operator_call {
// BuildObjectArrayFunctor::operator()  // src: PDB 1.10.155

struct TESForm;
struct BIPED_OBJECT;

struct BGSObjectInstance {
    TESForm* pObject;  // src: PDB 1.10.155
};

struct BIPOBJECT {
    BGSObjectInstance Parent;  // src: PDB 1.10.155
};

struct TESFormVTbl {
    unsigned char reserved[0x170];
    unsigned char (*IsBoundObject)(TESForm* self, const BIPED_OBJECT* object);  // src: PDB 1.10.155
};

struct TESForm {
    TESFormVTbl* vtable;
};

// BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct BGSObjectInstanceArray;

bool IsInArray_BGSObjectInstance_BSTArrayHeapAllocator_BGSObjectInstance(BGSObjectInstanceArray* array, const BGSObjectInstance* item);
void BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_Add(BGSObjectInstanceArray* array, const BGSObjectInstance* item);

struct BuildObjectArrayFunctor {
    BGSObjectInstanceArray* rObjectA;  // src: PDB 1.10.155
};

char BuildObjectArrayFunctor_operator_call(BuildObjectArrayFunctor* self, const BIPED_OBJECT* formal, const BIPOBJECT* arObject)
{
    TESForm* form = arObject->Parent.pObject;
    if (form != nullptr && form->vtable->IsBoundObject(form, formal)) {
        BGSObjectInstanceArray* objects = self->rObjectA;
        if (!IsInArray_BGSObjectInstance_BSTArrayHeapAllocator_BGSObjectInstance(objects, &arObject->Parent))
            BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_Add(objects, &arObject->Parent);
    }
    return 1;
}
}   // namespace ns_BuildObjectArrayFunctor_operator_call

// @f4 0x1401c7e30  shared/misc/BipedAnim.cpp:634
namespace ns_RemoveDecalsFunctor_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;
void BGSDecalManager_RemoveAllDecalsFrom3D(void*);

int RemoveDecalsFunctor_operator_call()
{
    BGSDecalManager_RemoveAllDecalsFrom3D(BSTSingletonSDMBase_pinstanceS_BGSDecalManager);
    return BSVisit::Continue;
}
}   // namespace ns_RemoveDecalsFunctor_operator_call

// @f4 0x1401c7e50  shared/misc/BipedAnim.cpp:3299
namespace ns_Unculler_operator_call {
struct Node {
    void* vtable;
    uint8_t unk08[0x20];
    Node* next;
};

struct List {
    Node* head;
};

extern "C" void Unculler_operator_call(List* self, Node* apParent)
{
    if (apParent == nullptr) {
        return;
    }
    do {
        if (apParent == self->head) {
            break;
        }
        void** vtbl = *reinterpret_cast<void***>(apParent);
        typedef void (*Fn)(Node*, int);
        Fn fn = reinterpret_cast<Fn>(vtbl[0x168 / 8]);
        fn(apParent, 0);
        apParent = apParent->next;
    } while (apParent != nullptr);
}
}   // namespace ns_Unculler_operator_call

// @f4 0x1401c7e90
namespace ns_BSModelDB_HandleListHead_HandleList_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSModelDB;

struct HandleBucket
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
};

struct HandleRegistry
{
    unsigned char pad[0x88700];
    HandleBucket buckets[512];
    unsigned uiStep;
};

struct HandleList
{
    void* hHandle;
    HandleList* pNext;
};

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
void BSResource_EntryQueue_Push_NiNode(HandleBucket* bucket, void* entry);
void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);
void MemoryManager_Deallocate(void* cbuffer, void* object, bool freeMemory);

// BSModelDB::HandleListHead::HandleList::`scalar deleting destructor'  // src: PC_PDB_2019 0x1401c7e90
void* BSModelDB_HandleListHead_HandleList_scalar_deleting_dtor(HandleList* object, unsigned int flags)
{
    void* entry = object->hHandle;
    if (entry != nullptr)
    {
        HandleRegistry* registry =
            (HandleRegistry*)BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        {
            unsigned current = registry->uiStep;
            const unsigned* pCurrent = &current;
            const unsigned& queueStep = *pCurrent + 0x1ff;
            unsigned index = queueStep & 0x1ff;
            BSResource_EntryQueue_Push_NiNode(&registry->buckets[index], entry);
        }
    }
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSModelDB_HandleListHead_HandleList_scalar_deleting_dtor

// @f4 0x1401c7f40
namespace ns_OwnedController_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void ReferenceEffectController_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* OwnedController_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[3]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    ReferenceEffectController_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_OwnedController_scalar_deleting_dtor

// @f4 0x1401c7fb0
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void ReferenceEffectController_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ReferenceEffectController_scalar_deleting_dtor(void* object, uint32_t flags)
{
    ReferenceEffectController_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1401c8070  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTSmartPointer_BipedAnim {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace BSConnectPoint {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class Parent : public BSIntrusiveRefCounted {
};
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> BSConnectPoint_ParentPtr;

// BSTArray<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSConnectPoint_ParentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSConnectPoint_ParentPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSConnectPoint_ParentPtrArray::Add(const BSConnectPoint_ParentPtr& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSConnectPoint_ParentPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSConnectPoint_ParentPtr*>(data)[index]) BSConnectPoint_ParentPtr(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTSmartPointer_BipedAnim

// @f4 0x1401c8160  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Add {
extern "C" void* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Reserve(void* self);
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

extern "C" uint32_t BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Add(void* self, const void* arElem)
{
    void* result = BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Reserve(self);
    if (result != nullptr) {
        BSFixedString_ctor_2(result, arElem);
    }
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x38) - 1;
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Add

// @f4 0x1401c81a0  bsmain/BSModelDB.h:382
#pragma push_macro("LocalMemoryManager")
namespace ns_BSModelDB_HandleListHead_Add {
// addr: 0x1401c81a0
// src: Fallout BSModelDB::HandleListHead::Add (PC_PDB_2019 0x1401c81a0)

#define LocalMemoryManager MemoryManager
class LocalMemoryManager
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc(unsigned __int64 size);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;

inline void* LocalMemoryManager::Alloc(unsigned __int64 size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        LocalMemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}

struct LocalHandle
{
    void* pEntry;
    LocalHandle(LocalHandle& aOther)
    {
        void* pTemp = aOther.pEntry;
        aOther.pEntry = 0;
        pEntry = pTemp;
    }
};

struct HandleList
{
    LocalHandle Handle;
    HandleList* pNext;
    HandleList(LocalHandle& aHandle) : Handle(aHandle), pNext(0) {}
};

struct HandleListHead
{
    HandleList* pHead;
    void Add(LocalHandle& aHandle);
};

void BSModelDB_HandleListHead_Add(HandleListHead* self, LocalHandle& aHandle)
{
    HandleList* pHead = self->pHead;
    void* pMem = LocalMemoryManager::Alloc(sizeof(HandleList));
    HandleList* pNode = pMem ? new (pMem) HandleList(aHandle) : 0;
    if (pHead)
    {
        HandleList* pNext = pHead->pNext;
        pHead->pNext = pNode;
        pNode->pNext = pNext;
        self->pHead = pHead;
    }
    else
    {
        self->pHead = pNode;
    }
}
}   // namespace ns_BSModelDB_HandleListHead_Add
#pragma pop_macro("LocalMemoryManager")

// @f4 0x1401c8250  bshavok/BSConnectPoint.h:246
namespace ns_BSConnectPoint_Parents_Add {
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t allocSize, uint32_t required, uint32_t itemSize);


struct ParentArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

__forceinline uint32_t addSizes(uint32_t a, uint32_t b)
{
    return a + b;
}

struct BSConnectPoint {
    struct Parents {
        char niExtraData[0x18];
        ParentArray pParentA;

        void Add(const Parents& arAddParents); // src: PC_PDB_2019 0x1401c8250
    };
};

void BSConnectPoint::Parents::Add(const Parents& arAddParents)
{
    ParentArray* pParentA = &this->pParentA;
    uint32_t allocSize = pParentA->allocator.capacity;
    uint32_t required = addSizes(pParentA->base.size, arAddParents.pParentA.base.size);
    BSTArrayBase* base = &pParentA->base;

    if (required > allocSize) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&pParentA->allocator);
        BSTArrayBase_SetAllocSize(base, &functor, allocSize, required, 8);
    }

    for (uint32_t i = 0; i < arAddParents.pParentA.base.size; ++i) {
        RefCounted** sourceSlot = (RefCounted**)arAddParents.pParentA.allocator.data + i;
        uint32_t index;
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&pParentA->allocator);
            index = base->AddUninitialized(functor, pParentA->allocator.capacity, 8);
            *(const void**)&functor = BSTArrayBase_IAllocatorFunctor_vftable;
        }
        if (index != 0xFFFFFFFF) {
            RefCounted** destSlot = (RefCounted**)pParentA->allocator.data + index;
            if (destSlot) {
                *destSlot = *sourceSlot;
                if (*sourceSlot)
                    _InterlockedIncrement((long*)*sourceSlot);
            }
        }
    }
}
}   // namespace ns_BSConnectPoint_Parents_Add

// @f4 0x1401c8340  bsmain/BSModelDB.h:299
namespace ns_BSModelDB_HandleListHead_HandleList_AddTo {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

struct Item;

struct ItemPtr
{
    Item* ptr;
    Item* release() { Item* p = ptr; ptr = 0; return p; }
    ItemPtr(ItemPtr& other) throw() : ptr(other.release()) {}
};

struct HandleList
{
    HandleList(ItemPtr& s) throw() : value(s), next(0) {}
    static void* operator new(size_t size) { return Allocate(size); }
    ItemPtr value;
    HandleList* next;
};

HandleList* BSModelDB_HandleListHead_HandleList_AddTo(HandleList* apHead, ItemPtr& aHandle)
{
    HandleList* node = new HandleList(aHandle);
    if (apHead)
    {
        HandleList* old = apHead->next;
        apHead->next = node;
        node->next = old;
        return apHead;
    }
    return node;
}
}   // namespace ns_BSModelDB_HandleListHead_HandleList_AddTo

// @f4 0x1401c83d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSConnectPoint {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSConnectPoint(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSConnectPoint

// @f4 0x1401c8410  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_NiAVObject_BSScrapArrayAllocator_AddUninitialized {
struct NiPointerNiAVObject;  // NiPointer<NiAVObject>
class ScrapHeap;

// BSTArray<NiPointer<NiAVObject>, BSScrapArrayAllocator>
struct NiPointerNiAVObjectArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiAVObjectArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiAVObject>) */);
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1401c8450  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_AddUninitialized {
struct BGSObjectInstance;  // BGSObjectInstance

// BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>
struct BGSObjectInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSObjectInstanceArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSObjectInstance) */);
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1401c8530  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_NiAVObject_BSScrapArrayAllocator_Clear {
struct NiRefObject {
    virtual void DeleteThis();
    virtual void DeleteThisWithFlag();
    uint32_t m_uiRefCount;

    uint32_t DecRefCount()
    {
        uint32_t count = static_cast<uint32_t>(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));
        if (count == 0) {
            DeleteThisWithFlag();
        }
        return count;
    }
};

struct RefCountedArray {
    uint64_t field_00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSScrapArrayAllocator_Deallocate(void*);

void BSTArray_NiPointer_NiAVObject_BSScrapArrayAllocator_Clear(RefCountedArray* array, bool abFreeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            NiRefObject** entry = static_cast<NiRefObject**>(array->allocator.data);
            do {
                NiRefObject* object = *entry;
                if (object) {
                    object->DecRefCount();
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(array);
        }
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSScrapArrayAllocator_Clear

// @f4 0x1401c85b0  bsmain/BSModelDB.h:385
namespace ns_BSModelDB_HandleListHead_Clear {
// src: PC_PDB_2019 0x1401c85b0
// BSModelDB::HandleListHead::Clear (Shared/Misc/BipedAnim.cpp)
//
// Unlinks and deletes every node of the list; deleting a node releases the
// model handle it holds.

namespace BSResource
{
    struct EntryBase;

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

// One of the queues the model database parks released entries in.
struct ModelEntryQueue
{
    void* pHead;   // 0x00
    void* pTail;   // 0x08
    void* pLock;   // 0x10
};

void BSResource_EntryQueue_Push_NiNode(ModelEntryQueue* apQueue, BSResource::EntryBase* apEntry);   // BSResource::EntryQueue<...>::Push

// The database's ring of release queues and the index of the one in use.
struct ModelEntryQueueRing
{
    enum { QUEUE_COUNT = 512 };

    // A released entry goes on the queue before the current one.
    void PushReleased(BSResource::EntryBase* apEntry)
    {
        // Q14: the un-wrapped index is given a second use (the range hint), which
        // keeps the add and the wrap as two separate steps.
        unsigned int uiIndex = uiCurrentQueue + (QUEUE_COUNT - 1);
        __assume(uiIndex < 2 * QUEUE_COUNT);
        BSResource_EntryQueue_Push_NiNode(&aQueues[uiIndex % QUEUE_COUNT], apEntry);
    }

    ModelEntryQueue aQueues[QUEUE_COUNT];   // 0x0000
    unsigned int    uiCurrentQueue;         // 0x3000
};

// BSResource::EntryDB<BSModelDB::DBTraits>, as far as this function uses it.
struct ModelEntryDB
{
    unsigned char       pad_00000[0x88700];
    ModelEntryQueueRing kReleaseQueues;     // 0x88700
};

extern ModelEntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;   // BSResource::EntryDB<BSModelDB::DBTraits> instance pointer

// BSResource::RHandleType<Entry<NiPointer<NiNode>>, EntryDB<BSModelDB::DBTraits>>:
// a counted reference to a model database entry.
class ModelHandle
{
public:
    ~ModelHandle()
    {
        if (pEntry)
            Release(pEntry);
    }

    static void Release(BSResource::EntryBase* apEntry)
    {
        ModelEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
            pDB->kReleaseQueues.PushReleased(apEntry);
    }

    BSResource::EntryBase* pEntry;   // 0x0
};

namespace BSModelDB
{
    struct HandleListHead
    {
        // One link of the list: a model handle and the next link.
        struct HandleList
        {
            void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

            ModelHandle hModel;   // 0x00
            HandleList* pNext;    // 0x08
        };

        void Clear();

        HandleList* pHead;   // 0x00
    };
}

void BSModelDB::HandleListHead::Clear()
{
    while (pHead)
    {
        HandleList* pOld = pHead;
        pHead = pHead->pNext;
        delete pOld;
    }
}
}   // namespace ns_BSModelDB_HandleListHead_Clear

// @f4 0x1401c8680  gamebryo/corelibs/nimain/NiTArray.inl:400
namespace ns_NiTArray_Compact_NiTNewInterface {
// Source: disassembly of 0x1401c8680 + PDB layouts (NiTArray<NiPointer<NiAVObject>,...>, NiPointer<NiAVObject>) + NiRefObject.h


// src: PC_PDB_2019 NiTNewInterface<NiPointer<NiAVObject> > (static Allocate / Deallocate, bound in the shared map)
template <class T>
class NiTNewInterface
{
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* items);
};

// src: PC_PDB_2019 NiTArray<NiPointer<NiAVObject>,NiTNewInterface<NiPointer<NiAVObject> > > (size 0x18, vtable at +0)
template <class T, class Alloc>
class NiTArray
{
public:
    virtual ~NiTArray();
    void Compact();

    T* m_pBase;                  // +0x08
    unsigned short m_usMaxSize;  // +0x10
    unsigned short m_usSize;     // +0x12
    unsigned short m_usESize;    // +0x14
    unsigned short m_usGrowBy;   // +0x16
};

// Moves the set slots to the front, then copies them into a new block of exactly m_usESize slots and frees the old block.
// src: PC_PDB_2019 0x1401c8680
template <class T, class Alloc>
void NiTArray<T, Alloc>::Compact()
{
    if (m_usESize == m_usSize)
        return;

    if (m_usESize)
    {
        unsigned short dest = 0;   // src: reasoned (next slot to fill)
        for (unsigned short i = 0; i < m_usSize; i++)
        {
            if (m_pBase[i] != T(0))   // T(0): the empty element of the generic array
            {
                if (m_pBase[dest] != m_pBase[i])
                    m_pBase[dest] = m_pBase[i];
                dest++;
            }
        }
    }

    T* oldBase = m_pBase;   // src: reasoned (block freed at the end)
    m_usMaxSize = m_usSize = m_usESize;
    if (m_usMaxSize)
    {
        m_pBase = Alloc::Allocate(m_usMaxSize);
        for (unsigned short i = 0; i < m_usSize; i++)
            m_pBase[i] = oldBase[i];
    }
    else
    {
        m_pBase = 0;
    }
    Alloc::Deallocate(oldBase);
}

template void NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >::Compact();
}   // namespace ns_NiTArray_Compact_NiTNewInterface

// @f4 0x1401c87c0  gamebryo/corelibs/nimain/NiNode.inl:24
namespace ns_NiNode_CompactChildArray {
class NiCollisionObject;
class NiExtraDataContainer;
class NiNode;
class NiTimeController;


template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray();
    void Compact();
    void RemoveEmptySlotsAtEnd() {
        if (m_usSize > 0) {
            bool assigned;
            do {
                assigned = m_pBase[m_usSize - 1];
                if (!assigned)
                    --m_usSize;
            } while (!assigned && m_usSize > 0);
        }
    }

private:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
    void CompactChildArray();

private:
    typedef NiPointer<NiAVObject> ChildPointer;
    NiTArray<ChildPointer, NiTNewInterface<ChildPointer>> children;
    uint32_t dirtyState;
    float meshLODFadeAmount;
};

// src: PC_PDB_2019 0x1401c87c0
void NiNode::CompactChildArray() {
    static_assert(offsetof(NiNode, children) == 0x120, "child array layout");
    children.Compact();
    children.RemoveEmptySlotsAtEnd();
}
}   // namespace ns_NiNode_CompactChildArray

// @f4 0x1401c8800  gamebryo/corelibs/nimain/NiTCollection.h:42
namespace ns_NiTNewInterface_NiPointer_NiAVObject_Deallocate {
struct NiRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void NiTNewInterface_NiPointer_NiAVObject_Deallocate(NiRefObject** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        NiRefObject** cursor = items + count;
        while (--count >= 0) {
            NiRefObject* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount));
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, header, false);
    }
}
}   // namespace ns_NiTNewInterface_NiPointer_NiAVObject_Deallocate

// @f4 0x1401c88a0  gamebryo/corelibs/nimain/BSFlattenedBoneTree.h:437
struct BSFlattenedBoneRef
{
    NiAVObject* spBaseObj;
    int32_t iBone;
    void DemandBoneNode();
};

void BSFlattenedBoneTree_GetOrCreateBoneNode_int(void* target, int32_t index, bool* flag);

void BSFlattenedBoneRef::DemandBoneNode()
{
    void* target = spBaseObj;
    int32_t index = iBone;
    if (index >= 0 && target != nullptr)
    {
        bool flag = false;
        BSFlattenedBoneTree_GetOrCreateBoneNode_int(target, index, &flag);
    }
}

// @f4 0x1401c88d0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiPointer_NiAVObject_BSScrapArrayAllocator_DestructItems {
class NiRefObject { public: virtual ~NiRefObject(); virtual void DeleteThis(); volatile long refCount; };
struct RefPtrArray { void* owner; NiRefObject** data; void ReleaseRange(uint32_t index, uint32_t count); };
void RefPtrArray::ReleaseRange(uint32_t aiStartIndex, uint32_t aiCount) { NiRefObject** p = data + aiStartIndex; for (uint32_t i = 0; i < aiCount; i++) { NiRefObject* o = p[i]; if (o && _InterlockedDecrement(&o->refCount) == 0) o->DeleteThis(); } }
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSScrapArrayAllocator_DestructItems

// @f4 0x1401c8930  gamebryo/corelibs/nimain/NiObject.h:152
namespace ns_NiObject_DynamicCast_BipedAnim {
struct NiRTTI
{
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

struct NiObject
{
    virtual void slot0();
    virtual void DeleteThis();
    virtual const NiRTTI* GetType() const;
    NiObject* NiObject_DynamicCast_BipedAnim(const NiRTTI* wanted);

    bool IsKindOfType(const NiRTTI* wanted) const
    {
        for (const NiRTTI* type = GetType(); type; type = type->m_pkBaseRTTI)
            if (type == wanted)
                return true;
        return false;
    }
};

// src: New Vegas Gamebryo RTTI chain test.
NiObject* NiObject::NiObject_DynamicCast_BipedAnim(const NiRTTI* pkRTTI)
{
    return IsKindOfType(pkRTTI) ? this : 0;
}
}   // namespace ns_NiObject_DynamicCast_BipedAnim

// @f4 0x1401c8980  gamebryo/corelibs/nimain/NiObject.h:152
namespace ns_NiObject_DynamicCast_BipedAnim_2 {
typedef uint64_t (*StoredCallback1)(uint64_t);

int64_t * NiObject_DynamicCast_BipedAnim_2(int64_t pkRTTI,int64_t *pkObject)

{
  bool value1;
  int64_t value2;
  int64_t *value3;

  if (pkObject == (int64_t *)0x0) {
    return (int64_t *)0x0;
  }
  value2 = (*reinterpret_cast<const StoredCallback1*>((*pkObject + 0x10)))((uint64_t)(pkObject));
  do {
    if (value2 == 0) {
      value1 = false;
finish:
      value3 = (int64_t *)0x0;
      if (value1) {
        value3 = pkObject;
      }
      return value3;
    }
    if (value2 == pkRTTI) {
      value1 = true;
      goto finish;
    }
    value2 = *(int64_t *)(value2 + 8);
  } while( true );
}
}   // namespace ns_NiObject_DynamicCast_BipedAnim_2

// @f4 0x1401c8af0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_NiPointer_NiAVObject_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_NiPointer_NiAVObject_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_NiPointer_NiAVObject_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSScrapArrayAllocator_InitialReserve

// @f4 0x1401c8c10  shared/tesforms/gameplay/BGSTextureSet.h:79
namespace ns_BGSTextureSet_QHasMaterial {
class BGSTextureSet;
extern "C" {
    int32_t BSFixedString_QLength(void* param_rcx);
}

extern "C" bool BGSTextureSet_QHasMaterial(const BGSTextureSet* self)
{
    void* target = (void*)((uintptr_t)self + 0x78);
    int32_t result = BSFixedString_QLength(target);

    return (result != 0);
}
}   // namespace ns_BGSTextureSet_QHasMaterial

// @f4 0x1401c8dd0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSConnectPoint {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSConnectPoint(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSConnectPoint(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_BSConnectPoint

// @f4 0x1401c8e20  gamebryo/corelibs/nimain/NiAVObject.h:77
namespace ns_NiAVObject_SetLocalTransform {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};


class NiAVObject : public NiObjectNET
{
public:
    void SetLocalTransform(const NiTransform& arTrans);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
};

// src: PC_PDB_2019 0x1401c8e20
void NiAVObject::SetLocalTransform(const NiTransform& arTrans)
{
    m_kLocal = arTrans;
}
}   // namespace ns_NiAVObject_SetLocalTransform

// @f4 0x1401c8eb0  gamebryo/corelibs/nimain/BSSkinInstance.h:142
namespace ns_BSSkin_Instance_SetRootParent {
class NiAVObject;
struct Instance {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t BoneA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t BoneTransA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t spBoneData;
    void* pRootParent;
    void SetRootParent(void* value);
};

void Instance::SetRootParent(void* apParent) {
    pRootParent = apParent;
}
}   // namespace ns_BSSkin_Instance_SetRootParent

// @f4 0x1401c8ec0  gamebryo/corelibs/nimain/NiCloningProcess.h:163
struct NiCloningProcess;

struct NiCloningProcess
{
	char pad00[0x68];
	float Scale_x;
	float Scale_y;
	float Scale_z;
    void SetScale(float afArg1);
};

void NiCloningProcess::SetScale(float afArg1)
{
	Scale_z = afArg1;
	Scale_y = afArg1;
	Scale_x = afArg1;
}

// @f4 0x1401c8ed0  bsmain/BSModelDB.h:403
namespace ns_BSModelDB_HandleListHead_Swap {
// src: REASONED exchanges the selected fields after reading both values.
void ExchangeQwordFieldsAt0And0(uint64_t* a, uint64_t* arWith) {
    const uint64_t first = a[0];
    const uint64_t second = arWith[0];
    arWith[0] = first;
    a[0] = second;
}
}   // namespace ns_BSModelDB_HandleListHead_Swap

// @f4 0x1401c8ee0  gamebryo/corelibs/nimain/NiTArray.inl:448
namespace ns_NiTArray_UpdateSize {
struct Array
{
    void* vptr;
    void** base;
    unsigned short maxSize;
    unsigned short size;
    unsigned short elemSize;
    unsigned short growBy;
};

// src: PC_PDB_2019 0x1401c8ee0
void NiTArray_UpdateSize(Array* self)
{
    if (self->size <= 0) return;
    void** base = self->base;
    do {
        bool b = base[self->size - 1] != 0; if (b & b) return;
        --self->size;
    } while (self->size);
}
}   // namespace ns_NiTArray_UpdateSize

// @f4 0x1401c8f10  shared/tesforms/character/TESRace.h:586
namespace ns_TESRace_UseBipedObjectFor1stPerson {
// The interface held at 0x68 (virtual 0x38).
class BGSBipedObjectForm
{
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();    virtual void Run();
};

// Reasoned: forwards to the interface member at 0x68.
struct TESRace
{
    void TESRace_UseBipedObjectFor1stPerson();

    uint8_t           unk00[0x68];
    BGSBipedObjectForm part; // 0x68
};

void TESRace::TESRace_UseBipedObjectFor1stPerson()
{
    part.Run();
}
}   // namespace ns_TESRace_UseBipedObjectFor1stPerson

// @f4 0x1401c8f20  bscore/BSTArray.inl:276
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_begin_BipedAnim {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_NiAVObject_BSTArrayHeapAllocator_begin_BipedAnim(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_begin_BipedAnim

// @f4 0x1401c8f40  bscore/BSTArray.inl:297
extern "C" uint64_t* BSTArray_NiAVObject_BSTArrayHeapAllocator_end_BipedAnim(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x1401c8f70  Havok/common/base/types/hkrefptr.inl:127
namespace ns_hkRefPtr_hclBSWorld_val {
// Returns the pointer stored in the given slot.
void* hkRefPtr_hclBSWorld_val(void* const* slot)
{
    return *slot;
}
}   // namespace ns_hkRefPtr_hclBSWorld_val

// @f4 0x1429af5c0  shared/misc/BipedAnim.cpp:968
namespace ns_init_AmmoWornKeyword {
extern unsigned char AmmoWornKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_AmmoWornKeyword();

void init_AmmoWornKeyword()
{
    BGSDefaultObject_ctor(AmmoWornKeyword, "AmmoWornKeyword_DO", 4, "This ammo is worn on the actors body.");
    atexit_atonexit(atexit_AmmoWornKeyword);
}
}   // namespace ns_init_AmmoWornKeyword

// @f4 0x1429af600  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_BipedAnim {
extern uint8_t atexit_BSAttachTechniques_AttachTechniqueM_BipedAnim;
void* atexit_atonexit(void*);

void* init_BSAttachTechniques_AttachTechniqueM_BipedAnim(void) {
    return atexit_atonexit(&atexit_BSAttachTechniques_AttachTechniqueM_BipedAnim);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_BipedAnim

// @f4 0x1429af610  bscore/bscoremath.h:47
extern float DEG_1_BipedAnim;
extern float DEG_15_BipedAnim;

// Derives one global setting from another at startup.
void init_DEG_15_BipedAnim()
{
    DEG_15_BipedAnim = DEG_1_BipedAnim * 15.0f;
}

// @f4 0x1429af630  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BipedAnim {
extern float DEG_TO_RAD_BipedAnim;
extern float DEG_1_BipedAnim;

void init_DEG_1_BipedAnim()
{
    DEG_1_BipedAnim = DEG_TO_RAD_BipedAnim;
}
}   // namespace ns_init_DEG_1_BipedAnim

// @f4 0x1429af650  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BipedAnim {
extern unsigned char EmptyIdentifierSC_BipedAnim[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BipedAnim()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BipedAnim, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BipedAnim

// @f4 0x1429af660  shared/misc/BipedAnim.cpp:1862
namespace ns_init_SkipSegmentChecksKeyword {
// Registers the global default object named "SkipSegmentChecksKeyword_DO" and
// installs its teardown callback.  src: string in the executable

extern char SkipSegmentChecksKeyword;              // storage of the global default object
extern const char str_This_keyword_is_added_to_a_race_to_suppr[];      // description text of that object
extern void atexit_SkipSegmentChecksKeyword();            // teardown callback for the global

void* BGSDefaultObject_ctor(void* storage, const char* name, unsigned char formType, const char* description);
int atexit_atonexit(void (*function)());

void init_SkipSegmentChecksKeyword()
{
    BGSDefaultObject_ctor(&SkipSegmentChecksKeyword, "SkipSegmentChecksKeyword_DO", 4, str_This_keyword_is_added_to_a_race_to_suppr);
    atexit_atonexit(atexit_SkipSegmentChecksKeyword);
}
}   // namespace ns_init_SkipSegmentChecksKeyword

// @f4 0x1429af6a0  shared/misc/BipedAnim.cpp:116


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bLoadHelmetsInBackground;   // INISetting "bLoadHelmetsInBackground:BackgroundLoad"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bLoadHelmetsInBackground();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bLoadHelmetsInBackground:BackgroundLoad": registers it with the INISettingCollection.
// src: STRING "bLoadHelmetsInBackground:BackgroundLoad" (the key of the setting at bLoadHelmetsInBackground)
void InitINISetting_bLoadHelmetsInBackground_BackgroundLoad()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bLoadHelmetsInBackground);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bLoadHelmetsInBackground);
}

// @f4 0x1429af700  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BipedAnim {
extern float fHk2BSScaleSC_BipedAnim;
extern float fBS2HkScaleSC_BipedAnim;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BipedAnim()
{
    fBS2HkScaleSC_BipedAnim = 1.0f / fHk2BSScaleSC_BipedAnim;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BipedAnim

// @f4 0x1429af790  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BipedAnim {
extern float DEG_15_BipedAnim;
extern float fMaxAngleToConsiderForwardC_BipedAnim;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BipedAnim()
{
    fMaxAngleToConsiderForwardC_BipedAnim = DEG_15_BipedAnim;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BipedAnim

// @f4 0x1429af7b0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BipedAnim {
extern float DEG_15_BipedAnim;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BipedAnim;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BipedAnim()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BipedAnim = DEG_15_BipedAnim;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BipedAnim

// @f4 0x1429af7d0  bspathfinding/MovementDefines.h:205
extern float DEG_1_BipedAnim;
extern float fSmallAngleS_BipedAnim;

void init_Movement_Constants_fSmallAngleS_BipedAnim()
{
    fSmallAngleS_BipedAnim = DEG_1_BipedAnim;
}

// @f4 0x1429af7f0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BipedAnim {
extern float DEG_1_BipedAnim;
extern float fSmallAngleSpeedS_BipedAnim;

void init_Movement_Constants_fSmallAngleSpeedS_BipedAnim()
{
    fSmallAngleSpeedS_BipedAnim = DEG_1_BipedAnim;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BipedAnim

// @f4 0x1429af870  shared/misc/BipedAnim.cpp:122
namespace ns_init_sPartsCriticalSection {
extern uint32_t sPartsCriticalSection_uiLockCount;

void init_sPartsCriticalSection()
{
    sPartsCriticalSection_uiLockCount = 0;
}
}   // namespace ns_init_sPartsCriticalSection

// @f4 0x1429af880  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BipedAnim {
extern "C" float fBS2HkScaleSC_BipedAnim;
extern "C" float vBS2HkScaleSC_BipedAnim;
extern "C" float vBS2HkScaleSC_m128_f32_1_BipedAnim;
extern "C" float vBS2HkScaleSC_m128_f32_2_BipedAnim;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BipedAnim()
{
    float v = fBS2HkScaleSC_BipedAnim;
    vBS2HkScaleSC_BipedAnim = v;
    vBS2HkScaleSC_m128_f32_1_BipedAnim = v;
    vBS2HkScaleSC_m128_f32_2_BipedAnim = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BipedAnim

// @f4 0x1429af8b0  bshavok/bhkconvert.h:55
extern "C" float fHk2BSScaleSC_BipedAnim;
extern "C" float vHk2BSScaleSC_BipedAnim;
extern "C" float vHk2BSScaleSC_m128_f32_1_BipedAnim;
extern "C" float vHk2BSScaleSC_m128_f32_2_BipedAnim;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BipedAnim()
{
    float v = fHk2BSScaleSC_BipedAnim;
    vHk2BSScaleSC_BipedAnim = v;
    vHk2BSScaleSC_m128_f32_1_BipedAnim = v;
    vHk2BSScaleSC_m128_f32_2_BipedAnim = v;
}

// @f4 0x142b59990
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BipedAnim {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BipedAnim

// @f4 0x142b59a70
namespace ns_atexit_AmmoWornKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AmmoWornKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_AmmoWornKeyword() { BGSDefaultObject_dtor(&AmmoWornKeyword); }
}   // namespace ns_atexit_AmmoWornKeyword

// @f4 0x142b59a80
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_BipedAnim {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_BipedAnim;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_BipedAnim() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_BipedAnim); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_BipedAnim

// @f4 0x142b59a90
namespace ns_atexit_SkipSegmentChecksKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SkipSegmentChecksKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_SkipSegmentChecksKeyword() { BGSDefaultObject_dtor(&SkipSegmentChecksKeyword); }
}   // namespace ns_atexit_SkipSegmentChecksKeyword

// @f4 0x142b59aa0
namespace ns_atexit_bLoadHelmetsInBackground {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bLoadHelmetsInBackground:BackgroundLoad".
extern SettingT<INISettingCollection> bLoadHelmetsInBackground;

// Exit-time destructor of the INI setting "bLoadHelmetsInBackground:BackgroundLoad".  src: STRING "bLoadHelmetsInBackground:BackgroundLoad" (the setting's key)
void DestroyINISetting_bLoadHelmetsInBackground_BackgroundLoad()
{
    bLoadHelmetsInBackground.~SettingT();
}
}   // namespace ns_atexit_bLoadHelmetsInBackground
