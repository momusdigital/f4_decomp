// Functions of shared/tesforms/character/BGSSceneActionPackage in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>
#include "CHUNK_ID.h"
#include <new>
#include <intrin.h>
#include <type_traits>
#include <stddef.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "Actor.h"
#include "types/TESPackage.h"
#include "types/BGSScene.h"
#include "enums/BSContainer.h"
#include "enums/SCENE_ACTION_TYPE.h"

// @f4 0x14059b9a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSceneActionPackage_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSSceneActionPackage_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionPackage_lambda_3917b636_operator_call

// @f4 0x14059b9f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionPackage_lambda_4b841932_operator_call {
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

bool BGSSceneActionPackage_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSSceneActionPackage_lambda_4b841932_operator_call

// @f4 0x14059ba40  shared/tesforms/character/BGSSceneActionPackage.cpp:34
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSSceneActionPackage_Load {
#define BSTARRAY_SPECIAL_MEMBERS


class TESPackage;

// src: PC_PDB_2019 0x1401316e0, 0x140131730, 0x1401317f0
class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* data, unsigned int size);
};

// src: RTTI and symbols for the array and its insertion members
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 0x140583ac0
    unsigned int Add(T&& value)
    {
        const unsigned int index = AddUninitialized();
        new (static_cast<T*>(this->data) + index) T(static_cast<T&&>(value));
        return index;
    }

private:
    // src: PC_PDB_2019 0x14005f300
    unsigned int AddUninitialized() throw() // Q14: The allocator does not throw during insertion.
    {
        return BSTArrayBase::AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
    }
};

// src: PC_PDB_2019 0x1405975e0
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* apFile);

private:
    // src: reasoned scene action state and base size
    unsigned int actionIndex;
    unsigned int actorAliasID;
    unsigned int flags;
    unsigned int startPhase;
    unsigned int endPhase;
    unsigned int reservedActionState;
};

// src: PC_PDB_2019 0x14059ba40
class BGSSceneActionPackage : public BGSSceneAction
{
public:
    virtual bool Load(TESFile* apFile);

private:
    unsigned int iCurrentPackIndex;
    BSTArray<TESPackage*, BSTArrayHeapAllocator> PackagesA;
};

// src: reasoned names from the ANAM and PNAM record tags
static const unsigned int kActionBoundaryChunk = 0x4D414E41;
static const unsigned int kPackageChunk = 0x4D414E50;

// src: PC_PDB_2019 0x14059ba40
bool BGSSceneActionPackage::Load(TESFile* apFile)
{
    bool loaded = BGSSceneAction::Load(apFile);
    unsigned int chunk = kPackageChunk;
    while (chunk != kActionBoundaryChunk && loaded)
    {
        apFile->NextChunk();
        chunk = static_cast<unsigned int>(apFile->GetTESChunk());
        switch (chunk)
        {
        case kActionBoundaryChunk:
            break;
        case kPackageChunk:
        {
            unsigned int iid = 0;
            loaded = apFile->GetChunkData(&iid, sizeof(iid));
            PackagesA.Add(reinterpret_cast<TESPackage*>(static_cast<uintptr_t>(iid)));
            break;
        }
        default:
            return loaded;
        }
    }
    return loaded;
}
}   // namespace ns_BGSSceneActionPackage_Load
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14059bb30  shared/tesforms/character/BGSSceneActionPackage.cpp:65
namespace ns_BGSSceneActionPackage_InitItem {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;         // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                          // looks a form up by its form ID

class TESPackage : public TESForm
{
public:
    int32_t TESPackage_QInterruptOverrideType();                                      // package type
};

class BGSScene : public TESForm
{
};

// stand-in: BSTArray<TESPackage*> (the template is not in include/ yet)
class PackageArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    TESPackage** data_() const { return static_cast<TESPackage**>(data); }

    void RemoveAt(uint32_t index)
    {
        if (size == 1) {
            if (data)
                size = 0;
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(TESPackage*));
            --size;
        }
    }
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);
    virtual void InitItem(BGSScene* scene);                       // slot 2

    void BGSSceneAction_InitItem(BGSScene* scene);                          // BGSSceneAction::InitItem (slot 2), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionPackage)
class BGSSceneActionPackage : public BGSSceneAction
{
public:
    virtual void InitItem(BGSScene* scene);                       // slot 2

    uint64_t unk20;                 // 20
    PackageArray m_packages;        // 28
};

// src: RTTI (vtable slot 2 of BGSSceneActionPackage)
void BGSSceneActionPackage::InitItem(BGSScene* apParentScene)
{
    BGSSceneAction_InitItem(apParentScene);
    for (uint32_t i = 0; i < m_packages.size; ++i) {
        uint32_t iid = (uint32_t)(uintptr_t)m_packages.data_()[i];
        TESForm::AddCompileIndex(iid, apParentScene->GetFile(-1));
        if (iid) {
            TESForm* form = TESForm_GetFormByNumericID(iid);
            if (form && form->m_formType == 0x52 && ((TESPackage*)form)->TESPackage_QInterruptOverrideType() != 4)
                m_packages.data_()[i] = (TESPackage*)form;
            else
                iid = 0;
        }
        if (!iid) {
            m_packages.RemoveAt(i);
            --i;
        }
    }
}
}   // namespace ns_BGSSceneActionPackage_InitItem

// @f4 0x14059bc40  shared/tesforms/character/BGSSceneActionPackage.cpp:381
namespace ns_BGSSceneActionPackage_GetActionType {
// src: RTTI .?AVBGSSceneActionPackage@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSSceneActionPackage {
public:
    virtual uint32_t BGSSceneActionPackage_GetActionType();  // vtable slot 8
};

// Returns the constant 1 for this class.
uint32_t BGSSceneActionPackage::BGSSceneActionPackage_GetActionType()
{
    return SAT_PACKAGE;
}
}   // namespace ns_BGSSceneActionPackage_GetActionType

// @f4 0x14059bf50  shared/tesforms/character/BGSSceneActionPackage.cpp:170
class DispatchInterface14059bf50_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BGSSceneActionPackage_EndAction(uint64_t self)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14059bf50_c*>(self)->Invoke();
    if (static_cast<uint8_t>(callResult1) != 0) {
        return callResult1;
    }
    *reinterpret_cast<uint8_t*>(self + 0x14) = (*reinterpret_cast<const uint8_t*>(self + 0x14) | 2);
    return callResult1;
}

// @f4 0x14059c0e0  shared/tesforms/character/BGSSceneActionPackage.cpp:178
namespace ns_BGSSceneActionPackage_CleanUpActionActor {
struct BGSSceneActionPackage;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct NiRefObject;

struct BGSSceneActionPackage
{
    uint8_t pad0[0x8];
    int iActorID; // +0x8
    uint8_t padc[0x4];
    unsigned int iFlags; // +0x10
    unsigned char m14; // +0x14
    uint8_t pad15[0xb];
    unsigned int iCurrentPackIndex; // +0x20
    uint8_t pad24[0x4];
    void* PackagesA_pBuffer; // +0x28
    uint8_t pad30[0x8];
    int PackagesA_iSize; // +0x38
};

class TESQuest;

struct Object3
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object4
{
    uint8_t pad0[0x300];
    Object5* m300; // +0x300
    uint8_t pad308[0x134];
    int m43c; // +0x43c
};

struct Object5
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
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


void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
unsigned char BGSScene_IsScenePackageActionActive(void*, void*, Object4*);
void* TESQuest_GetAliasedRef(void*, void*, int);
void* AIProcess_CheckforNewPackage(void*, Object4*, unsigned char);

void BGSSceneActionPackage_CleanUpActionActor(BGSSceneActionPackage* apThis, BGSScene* apParentScene)
{
    char tmp;
    Object3* spref;
    apThis->m14 &= -2;
    void* result = TESQuest_GetAliasedRef(apParentScene->pParentQuest, &tmp, apThis->iActorID);
    spref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(result, &spref);
    void* value3 = 0;
    if (apThis->PackagesA_iSize != 0)
    {
        value3 = ((void**)apThis->PackagesA_pBuffer)[(unsigned int)apThis->iCurrentPackIndex];
    }
    Object4* value18 = 0;
    void* value19 = spref;
    if (spref != 0)
    {
        Object4* value13 = 0;
        Object6* value14 = (Object6*)spref;
        if (value3 != 0)
        {
            Object4* value11 = (Object4*)(spref->m1a == 0x41 ? spref : 0);
            void* value12 = spref;
            if ((spref->m1a == 0x41 ? spref : 0) != 0)
            {
                Object4* sub = (Object4*)(spref->m1a == 0x41 ? spref : 0);
                void* value9 = spref;
                void* value10 = sub->m300;
                if (sub->m300 != 0 && sub->m300->m20 == value3)
                {
                    void* value5 = spref;
                    void* value6 = sub->m300;
                    unsigned char result3 = BGSScene_IsScenePackageActionActive(apParentScene, value3, sub);
                    if (result3 == 0)
                    {
                        sub->m43c &= -2;
                        if ((((uint8_t)(apThis->iFlags >> 7) & 1)) == 0)
                        {
                            AIProcess_CheckforNewPackage(value6, sub, 1);
                        }
                    }
                    value9 = value5;
                    value10 = value6;
                }
                value11 = sub;
                value12 = value9;
            }
            value13 = value11;
            value14 = (Object6*)value12;
        }
        NiRefObject* sub2 = (NiRefObject*)&value14->m20;
        long result5 = _InterlockedExchangeAdd((long*)&sub2->m_uiRefCount, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            sub2->DeleteThis();
        }
        value18 = value13;
        value19 = value14;
    }
}
}   // namespace ns_BGSSceneActionPackage_CleanUpActionActor

// @f4 0x14059c1d0  shared/tesforms/character/BGSSceneActionPackage.cpp:305
struct LoadContext;
struct SaveStream;

void BGSLoadGameBuffer_LoadDataEndian(SaveStream* stream, void* destination, uint32_t size, uint32_t count) throw();

// src: RTTI
struct BGSSceneActionPackage {
    void LoadGame(LoadContext* context, SaveStream* stream) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t index;
    uint32_t unk24;
    uint64_t PackagesA_pBuffer;
    uint64_t unk30;
    uint32_t count;
};

void BGSSceneAction_LoadGame(BGSSceneActionPackage* package, LoadContext* context, SaveStream* stream) throw();

// Reads the selected index, keeps it inside the list, then lets the base loader continue.
void BGSSceneActionPackage::LoadGame(LoadContext* context, SaveStream* stream) throw()
{
    BGSLoadGameBuffer_LoadDataEndian(stream, &index, 4, 4);
    if (index >= count) {
        index = count - 1;
    }
    BGSSceneAction_LoadGame(this, context, stream);
}

// @f4 0x14059c240  shared/tesforms/character/BGSSceneActionPackage.cpp:321
struct SceneWriteBuffer;
void BGSSaveGameBuffer_ExpandBuffer(SceneWriteBuffer* buffer, uint32_t capacity);

struct SceneWriteBuffer
{
    void* allocator;
    uint8_t* data;
    uint32_t capacity;
    uint32_t length;

    void WritePackageId(uint32_t id)
    {
        const uint32_t newLength = length + sizeof(id);
        if (newLength > capacity)
            BGSSaveGameBuffer_ExpandBuffer(this, newLength);
        memcpy(data + length, &id, sizeof(id));
        length = newLength;
    }
};

struct SceneActionPackage
{
    std::aligned_storage<0x20, 8>::type actionState;
    uint32_t packageId;
};

void BGSSceneAction_SaveGame(const SceneActionPackage* action, SceneWriteBuffer* buffer);

void BGSSceneActionPackage_SaveGame(const SceneActionPackage* action, SceneWriteBuffer* buffer)
{
    buffer->WritePackageId(action->packageId);
    BGSSceneAction_SaveGame(action, buffer);
}

// @f4 0x14059c2b0  shared/tesforms/character/BGSSceneActionPackage.cpp:331
namespace ns_BGSSceneActionPackage_Revert {
// Resets the package action: the value at +0x20 to zero, then the scene action's own reset.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSceneAction)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    void Revert();   // the scene action's own reset at slot 0B
    void BGSSceneAction_ResetActionData();   // the scene action's own reset at slot 0D
};

// src: RTTI (BGSSceneActionPackage); the fields are named by their offset
class BGSSceneActionPackage : public BGSSceneAction
{
public:
    void Revert();

    unsigned char unknown008[0x18];
    uint32_t iCurrentPackIndex;   // 020
};

void BGSSceneActionPackage::Revert()
{
    iCurrentPackIndex = 0;
    BGSSceneAction::Revert();
}
}   // namespace ns_BGSSceneActionPackage_Revert

// @f4 0x14059c370  shared/tesforms/character/BGSSceneActionPackage.cpp:226
namespace ns_BGSSceneActionPackage_CalculateCurrentScenePackage {
class Actor;
class BGSScene;
class TESPackage;
class TESFile;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BGSSceneAction_59c370
{
public:
    virtual void dtr_BGSSceneAction();
    virtual bool Load(TESFile* apFile);
    virtual void InitItem(BGSScene* apScene);
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy(BGSSceneAction_59c370* apAction);
    virtual bool QIsLooping();
    virtual bool QFaceHeadTrackTarget(const BGSScene* apScene);
    virtual int GetActionType();
    virtual bool QActionCanEnd();
    virtual bool IsPackageActive(BGSScene* apScene, TESPackage* apPackage, Actor* apActor);
    virtual void LoadGame(BGSScene* apScene, void* apBuffer);
    virtual void SaveGame(void* apBuffer);
    virtual void Revert(void* apBuffer);
    virtual void InitLoadGame(BGSScene* apScene, void* apBuffer);
    virtual void ResetActionData(BGSScene* apScene);
    virtual void SetInput();
    virtual float GetActionPercentDone(const BGSScene* apScene);
    virtual void StartAction(BGSScene* apScene);
    virtual void EndAction(BGSScene* apScene);
    virtual void CleanUpActionActor(BGSScene* apScene);
    virtual void UpdateAction(BGSScene* apScene);

    uint8_t pad08[0x18];
};

class BGSSceneActionPackage : public BGSSceneAction_59c370
{
public:
    struct CalculateCurrentScenePackageFunctor
    {
        BSContainer::ForEachResult operator()(TESPackage* apPackage);

        uint32_t iIndex;
        Actor* pActor;
    };

    struct PackagesArray : BSTArrayHeapAllocator, BSTArrayBase
    {
        TESPackage** begin()
        {
            TESPackage** p;
            if (size == 0)
                p = nullptr;
            else
                p = static_cast<TESPackage**>(data);
            return p;
        }

        TESPackage** end()
        {
            TESPackage** p;
            if (size == 0)
                p = nullptr;
            else
                p = static_cast<TESPackage**>(data) + size;
            return p;
        }
    };

    void CalculateCurrentScenePackage(BGSScene* apParentScene, Actor* apActor);

    uint32_t iCurrentPackIndex;
    uint8_t pad24[4];
    PackagesArray PackagesA;
};

extern "C" BSContainer::ForEachResult BGSSceneActionPackage_CalculateCurrentScenePackageFunctor_operator_call(BGSSceneActionPackage::CalculateCurrentScenePackageFunctor* func, TESPackage* package);

// src: PC_PDB_2019 0x14059c370
void BGSSceneActionPackage::CalculateCurrentScenePackage(BGSScene* apParentScene, Actor* apActor)
{
    CalculateCurrentScenePackageFunctor func;
    func.iIndex = 0;
    func.pActor = apActor;

    TESPackage** packageBegin;
    if (PackagesA.size == 0)
        packageBegin = nullptr;
    else
        packageBegin = static_cast<TESPackage**>(PackagesA.data);

    TESPackage** packageEnd;
    if (PackagesA.size == 0)
        packageEnd = nullptr;
    else
        packageEnd = static_cast<TESPackage**>(PackagesA.data) + PackagesA.size;

    for (TESPackage** package = packageBegin; package != packageEnd; ++package)
    {
        if (BGSSceneActionPackage_CalculateCurrentScenePackageFunctor_operator_call(&func, *package) != BSContainer::kContinue)
            break;
    }

    uint32_t index = func.iIndex;
    if (index < PackagesA.size)
    {
        iCurrentPackIndex = index;
    }
    else
    {
        EndAction(apParentScene);
        if (PackagesA.size != 0)
            iCurrentPackIndex = PackagesA.size - 1;
        else
            iCurrentPackIndex = 0;
    }
}
}   // namespace ns_BGSSceneActionPackage_CalculateCurrentScenePackage

// @f4 0x14059c430  shared/tesforms/character/BGSSceneActionPackage.cpp:251
namespace ns_BGSSceneActionPackage_CalculateCurrentScenePackageFunctor_operator_call {
class AIProcess;
enum COMMAND_TYPE {};
enum SCENE_ACTION_TYPE {};
class TESObjectREFR;
uint32_t BGSSceneActionPackage_CalculateCurrentScenePackageFunctor_operator_call(uint8_t *self,uint8_t *a1);
class AIProcess {
public:
    void SetCurrentPackage(TESPackage *, Actor *);
    int GetProcedureIndexRunning() const;
    void SetupNewPackage();
    void SetCommandType(COMMAND_TYPE);
    void StartNewPackage(Actor *, TESPackage *);
    void ClearCurrentDataforProcess(Actor *);
};
class TESObjectREFR {
public:
    void SetCurrentSceneActionComplete(SCENE_ACTION_TYPE);
};

extern uint8_t* Procedure_Action;

inline bool bit_3(uint32_t f) { return (f >> 3) & 1; }

uint32_t BGSSceneActionPackage_CalculateCurrentScenePackageFunctor_operator_call(uint8_t *self,uint8_t *apPackage)
{
    int64_t v1;
    uint8_t *v2;
    uint8_t *this_00;
    bool v3;
    bool v4;
    int v5;

    v3 = false;
    if (((apPackage != (uint8_t *)0x0) && (v2 = *(uint8_t **)(self + 8), v2 != (uint8_t *)0x0)) && (*(int64_t *)(v2 + 0x300) != 0)) {
        v4 = ((TESPackage *)(apPackage))->QualifyAsCurrentPackage((Actor *)(v2));
        if (v4) {
            *(uint32_t *)(*(int64_t *)(self + 8) + 0x43c) = *(uint32_t *)(*(int64_t *)(self + 8) + 0x43c) | 1;
            v2 = *(uint8_t **)(self + 8);
            this_00 = *(uint8_t **)(v2 + 0x300);
            if (*(uint8_t **)(this_00 + 0x20) != apPackage) {
                if (!bit_3(*(uint32_t *)(v2 + 0x440))) {
                    ((Actor *)(v2))->EndInterruptPackage(false);
                }
                ((TESPackage *)(apPackage))->InitializeChosenPackage((Actor *)(*(uint8_t **)(self + 8)));
                ((AIProcess *)(this_00))->SetCurrentPackage((TESPackage *)(apPackage), (Actor *)(*(uint8_t **)(self + 8)));
                ((AIProcess *)(this_00))->ClearCurrentDataforProcess((Actor *)(*(uint8_t **)(self + 8)));
                ((AIProcess *)(this_00))->SetupNewPackage();
                ((AIProcess *)(this_00))->StartNewPackage((Actor *)(*(uint8_t **)(self + 8)), (TESPackage *)(apPackage));
                ((AIProcess *)(this_00))->SetCommandType((COMMAND_TYPE)(0));
            }
            v1 = *(int *)(apPackage + 0xc0);
            v5 = ((AIProcess *)(this_00))->GetProcedureIndexRunning();
            if (*(int *)((&Procedure_Action)[v1] + (int64_t)v5 * 4) == 0x37) {
                ((TESObjectREFR *)(*(uint8_t **)(self + 8)))->SetCurrentSceneActionComplete((SCENE_ACTION_TYPE)(1));
                v3 = true;
            }
            else {
                ((Actor *)((uint8_t *)*(uint8_t **)(self + 8)))->RememberPackageStartLocation();
                v3 = true;
            }
            goto LAB;
        }
    }
    *(int *)self = *(int *)self + 1;
LAB:
    return (uint32_t)!v3;
}
}   // namespace ns_BGSSceneActionPackage_CalculateCurrentScenePackageFunctor_operator_call

// @f4 0x14059c570  game/ai/AIProcess.h:1380
namespace ns_BGSSceneActionPackage_lambda_1f804ed9_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSSceneActionPackage_lambda_1f804ed9_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSceneActionPackage_lambda_1f804ed9_operator_call

// @f4 0x14059c5a0  game/ai/AIProcess.h:1395
namespace ns_BGSSceneActionPackage_lambda_d2792d0b_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSSceneActionPackage_lambda_d2792d0b_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSceneActionPackage_lambda_d2792d0b_operator_call

// @f4 0x14059c5c0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSSceneActionPackage_lambda_8ed7416c_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x14059c5f0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSSceneActionPackage_lambda_8ed7416c_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x14059c630  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSSceneActionPackage_lambda_92f6ab0c_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x14059c6b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSceneActionPackage_lambda_40c67d7b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneActionPackage_lambda_40c67d7b_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionPackage_lambda_40c67d7b_operator_call

// @f4 0x14059c740  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionPackage_lambda_c070f5e4_operator_call {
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

bool BGSSceneActionPackage_lambda_c070f5e4_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSSceneActionPackage_lambda_c070f5e4_operator_call

// @f4 0x14059c790  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionPackage_lambda_c070f5e4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneActionPackage_lambda_c070f5e4_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSSceneActionPackage_lambda_c070f5e4_helper_func_cdecl

// @f4 0x14059c810  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionPackage_lambda_c19683e3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSSceneActionPackage_lambda_c19683e3_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSceneActionPackage_lambda_c19683e3_operator_call

// @f4 0x14059c830  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSSceneActionPackage_lambda_c19683e3_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x14059c8a0  game/ai/AIProcess.h:1441
namespace ns_BGSSceneActionPackage_lambda_af92aadb_operator_call {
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
}   // namespace ns_BGSSceneActionPackage_lambda_af92aadb_operator_call

// @f4 0x14059c8e0  game/ai/AIProcess.h:1453
namespace ns_BGSSceneActionPackage_lambda_b0645568_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSSceneActionPackage_lambda_b0645568_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSceneActionPackage_lambda_b0645568_operator_call

// @f4 0x14059c920  game/ai/AIProcess.h:1441
namespace ns_BGSSceneActionPackage_lambda_dea8bf51_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSSceneActionPackage_lambda_dea8bf51_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSceneActionPackage_lambda_dea8bf51_operator_call

// @f4 0x14059c9c0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_TESPackage {
struct Item;
struct Context;

uint32_t BGSSceneActionPackage_CalculateCurrentScenePackageFunctor_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_TESPackage(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSSceneActionPackage_CalculateCurrentScenePackageFunctor_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_TESPackage

// @f4 0x14059cb30  shared/ai/ActorValue.h:271
// ActorValue_QWAITING_FOR_PLAYER: the pointer at +0x278 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    void*    value;  // 278
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QWAITING_FOR_PLAYER()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}

// @f4 0x1429d5110  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionPackage {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionPackage();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionPackage() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionPackage);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionPackage

// @f4 0x1429d5140  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSceneActionPackage(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d5150  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPackage {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPackage;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPackage(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPackage

// @f4 0x1429d5160  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPackage {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPackage;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPackage(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPackage

// @f4 0x1429d5170  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPackage {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPackage;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPackage(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPackage

// @f4 0x1429d5180  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPackage;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPackage(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPackage);
}

// @f4 0x1429d5190  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSSceneActionPackage {
extern float DEG_1_BGSSceneActionPackage;
extern float real_41700000;
extern float DEG_15_BGSSceneActionPackage;

void init_DEG_15_BGSSceneActionPackage()
{
	DEG_15_BGSSceneActionPackage = real_41700000 * DEG_1_BGSSceneActionPackage;
}
}   // namespace ns_init_DEG_15_BGSSceneActionPackage

// @f4 0x1429d51b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSSceneActionPackage {
extern float DEG_TO_RAD_BGSSceneActionPackage;
extern float DEG_1_BGSSceneActionPackage;

void init_DEG_1_BGSSceneActionPackage()
{
    DEG_1_BGSSceneActionPackage = DEG_TO_RAD_BGSSceneActionPackage;
}
}   // namespace ns_init_DEG_1_BGSSceneActionPackage

// @f4 0x1429d51d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSSceneActionPackage[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSceneActionPackage()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSceneActionPackage, 0);
}

// @f4 0x1429d51e0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BGSSceneActionPackage;
extern float fBS2HkScaleSC_BGSSceneActionPackage;

float init_bhkConvert_fBS2HkScaleSC_BGSSceneActionPackage()
{
    fBS2HkScaleSC_BGSSceneActionPackage = 1.0f / fHk2BSScaleSC_BGSSceneActionPackage;
    return 1.0f / fHk2BSScaleSC_BGSSceneActionPackage;
}

// @f4 0x1429d5200  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionPackage {
extern float DEG_15_BGSSceneActionPackage;
extern float fMaxAngleToConsiderForwardC_BGSSceneActionPackage;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionPackage()
{
    fMaxAngleToConsiderForwardC_BGSSceneActionPackage = DEG_15_BGSSceneActionPackage;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionPackage

// @f4 0x1429d5220  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionPackage {
extern float DEG_15_BGSSceneActionPackage;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionPackage;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionPackage()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionPackage = DEG_15_BGSSceneActionPackage;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionPackage

// @f4 0x1429d5240  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSSceneActionPackage {
extern float DEG_1_BGSSceneActionPackage;
extern float fSmallAngleS_BGSSceneActionPackage;

void init_Movement_Constants_fSmallAngleS_BGSSceneActionPackage()
{
    fSmallAngleS_BGSSceneActionPackage = DEG_1_BGSSceneActionPackage;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSSceneActionPackage

// @f4 0x1429d5260  bspathfinding/MovementDefines.h:208
extern float DEG_1_BGSSceneActionPackage;
extern float fSmallAngleSpeedS_BGSSceneActionPackage;

void init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionPackage()
{
    fSmallAngleSpeedS_BGSSceneActionPackage = DEG_1_BGSSceneActionPackage;
}

// @f4 0x1429d5280  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSceneActionPackage {
extern float fBS2HkScaleSC_BGSSceneActionPackage;
extern float vBS2HkScaleSC_BGSSceneActionPackage;
extern float vBS2HkScaleSC_m128_f32_1_BGSSceneActionPackage;
extern float vBS2HkScaleSC_m128_f32_2_BGSSceneActionPackage;

void init_bhkConvert_vBS2HkScaleSC_BGSSceneActionPackage()
{
	vBS2HkScaleSC_BGSSceneActionPackage = fBS2HkScaleSC_BGSSceneActionPackage;
	vBS2HkScaleSC_m128_f32_1_BGSSceneActionPackage = fBS2HkScaleSC_BGSSceneActionPackage;
	vBS2HkScaleSC_m128_f32_2_BGSSceneActionPackage = fBS2HkScaleSC_BGSSceneActionPackage;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSceneActionPackage

// @f4 0x1429d52b0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSceneActionPackage {
extern float fHk2BSScaleSC_BGSSceneActionPackage;
extern float vHk2BSScaleSC_BGSSceneActionPackage;
extern float vHk2BSScaleSC_m128_f32_1_BGSSceneActionPackage;
extern float vHk2BSScaleSC_m128_f32_2_BGSSceneActionPackage;

void init_bhkConvert_vHk2BSScaleSC_BGSSceneActionPackage()
{
	vHk2BSScaleSC_BGSSceneActionPackage = fHk2BSScaleSC_BGSSceneActionPackage;
	vHk2BSScaleSC_m128_f32_1_BGSSceneActionPackage = fHk2BSScaleSC_BGSSceneActionPackage;
	vHk2BSScaleSC_m128_f32_2_BGSSceneActionPackage = fHk2BSScaleSC_BGSSceneActionPackage;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSceneActionPackage

// @f4 0x142b6df10
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionPackage {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionPackage()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionPackage

// @f4 0x142b6df70
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPackage()
{
}

// @f4 0x142b6df80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPackage

// @f4 0x142b6df90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPackage

// @f4 0x142b6dfa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPackage
