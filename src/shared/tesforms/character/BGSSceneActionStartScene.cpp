// Functions of shared/tesforms/character/BGSSceneActionStartScene in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "shared/ManagedObject.h"
#include "shared/Member18_Object.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/TableEntry.h"
#include "shared/TESCondition.h"
#include "types/BGSScene.h"
#include "types/STARTSCENEACTIONDATA.h"
#include "types/BGSSceneActionStartScene.h"
#include "types/BGSLoadFormBuffer.h"
#include "enums/BSContainer.h"
#include "enums/SCENE_ACTION_TYPE.h"

// @f4 0x1402c8390  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSceneActionStartScene_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneActionStartScene_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionStartScene_lambda_3917b636_operator_call

// @f4 0x1402c83e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionStartScene_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneActionStartScene_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSSceneActionStartScene_lambda_4b841932_operator_call

// @f4 0x1402c8560  shared/tesforms/character/BGSSceneActionStartScene.cpp:263
namespace ns_BGSSceneActionStartScene_InitItem {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    bool IsInitialized() const { return (m_flags >> 3) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t m_flags;           // 10
    uint32_t m_formID;          // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;         // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                          // looks a form up by its form ID

class TESQuest : public TESForm
{
};

class BGSScene : public TESForm
{
public:
    uint8_t pad20[0xa8 - 0x20];
    TESQuest* m_parentQuest;    // a8
};

template <class T>
__forceinline bool FixupForm(T*& form, TESForm* owner)
{
    uint32_t formID = (uint32_t)(uintptr_t)form;
    if (formID && owner) {
        TESForm::AddCompileIndex(formID, owner->GetFile(-1));
        form = dynamic_cast<T*>(TESForm_GetFormByNumericID(formID));
        return form != 0;
    }
    return true;
}

class SceneConditions
{
public:
    void TESCondition_InitItem(TESQuest* quest);                          // binds the conditions to the quest
};

struct StartSceneData
{
    BGSScene* m_scene;              // 00
    uint64_t unk08;                 // 08
    TESQuest* m_quest;              // 10
    SceneConditions m_conditions;   // 18
};

// stand-in: BSTArray<StartSceneData*> (the template is not in include/ yet)
class StartSceneDataArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    StartSceneData** data_() const { return static_cast<StartSceneData**>(data); }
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

// src: RTTI (BGSSceneActionStartScene)
class BGSSceneActionStartScene : public BGSSceneAction
{
public:
    virtual void InitItem(BGSScene* scene);                       // slot 2

    StartSceneDataArray m_scenes;   // 20
};

// src: RTTI (vtable slot 2 of BGSSceneActionStartScene)
void BGSSceneActionStartScene::InitItem(BGSScene* apParentScene)
{
    BGSSceneAction_InitItem(apParentScene);
    for (uint32_t i = 0; i < m_scenes.size; ++i) {
        StartSceneData* data = m_scenes.data_()[i];
        uint32_t iid = (uint32_t)(uintptr_t)data->m_scene;
        TESForm::AddCompileIndex(iid, apParentScene->GetFile(-1));
        if (iid) {
            TESForm* form = TESForm_GetFormByNumericID(iid);
            if (form && form->m_formType == 0x7e) {
                BGSScene* target = (BGSScene*)form;
                data->m_scene = target;
                data->m_quest = target->m_parentQuest;
                if (!target->IsInitialized() && target != apParentScene)
                    FixupForm(data->m_quest, target);
                data->m_conditions.TESCondition_InitItem(data->m_quest);
            } else {
                data->m_scene = 0;
            }
        }
    }
}
}   // namespace ns_BGSSceneActionStartScene_InitItem

// @f4 0x1402c8850  shared/tesforms/character/BGSSceneActionStartScene.cpp:113
extern "C" {
    void BGSSceneAction_ClearData(void* param_rcx);
    void ClearArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator(void* param_rcx, uint8_t param_rdx);
}

void BGSSceneActionStartScene_ClearData(void* self) {
    void* rbx = self;

    BGSSceneAction_ClearData(rbx);

    ClearArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator((uint8_t*)rbx + 0x20, 1);
}

// @f4 0x1402c89d0  shared/tesforms/character/BGSSceneActionStartScene.cpp:256
namespace ns_BGSSceneActionStartScene_GetActionType {
class BGSSceneActionStartScene;

unsigned int BGSSceneActionStartScene_GetActionType(const BGSSceneActionStartScene*)
{
    return SAT_START_SCENE;
}
}   // namespace ns_BGSSceneActionStartScene_GetActionType

// @f4 0x1402c8d10  shared/tesforms/character/BGSSceneActionStartScene.cpp:208
void BGSSceneAction_EndAction(BGSSceneActionStartScene* apThis);

void BGSSceneActionStartScene_EndAction(BGSSceneActionStartScene* apThis)
{
	apThis->pScene = 0;
	apThis->usSceneStartPhase = 0;
	BGSSceneAction_EndAction(apThis);
}

// @f4 0x1402c8d30  shared/tesforms/character/BGSSceneActionStartScene.cpp:217
void BGSSceneAction_ResetActionData();

void BGSSceneActionStartScene_ResetActionData(void)
{
    BGSSceneAction_ResetActionData();
    return;
}

// @f4 0x1402c8d40  shared/tesforms/character/BGSSceneActionStartScene.cpp:224
namespace ns_BGSSceneActionStartScene_LoadGame {

TESForm* TESForm_GetFormByNumericID(uint32_t id);
void BGSLoadGameBuffer_LoadFormID(void* stream, uint32_t* out);
void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* buf, uint32_t size, uint32_t align);

inline uint32_t ReadFormID(void* stream)
{
    uint32_t id = 0;
    BGSLoadGameBuffer_LoadFormID(stream, &id);
    return id;
}

class BGSSceneActionStartScene;
void BGSSceneAction_LoadGame(BGSSceneActionStartScene* self, void* arg, void* stream);

// src: RTTI (owner of vtable slot 11: loads the scene form id and two small fields)
class BGSSceneActionStartScene
{
public:
    char pad0[0x38];
    BGSScene* scene;        // 0x38
    uint16_t value;         // 0x40
    uint8_t flag;           // 0x42
    void BGSSceneActionStartScene_LoadGame(BGSScene* arg, BGSLoadFormBuffer* stream);
};

void BGSSceneActionStartScene::BGSSceneActionStartScene_LoadGame(BGSScene* apParentScene, BGSLoadFormBuffer* apLoadGameBuffer)
{
    scene = dynamic_cast<BGSScene*>(TESForm_GetFormByNumericID(ReadFormID(apLoadGameBuffer)));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &value, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &flag, 1, 1);
    BGSSceneAction_LoadGame(this, apParentScene, apLoadGameBuffer);
}
}   // namespace ns_BGSSceneActionStartScene_LoadGame

// @f4 0x1402c8df0  shared/tesforms/character/BGSSceneActionStartScene.cpp:234
struct ByteBufferWriter_1402c8df0 {
    void* vtable;
    char* data;
    uint32_t size;
    uint32_t position;
};

struct Source_1402c8df0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
    uint16_t unk40;
    uint8_t unk42;
};

void BGSSaveGameBuffer_SaveFormID_TESForm(ByteBufferWriter_1402c8df0* buffer, void* value, int flags);
void BGSSaveGameBuffer_ExpandBuffer(ByteBufferWriter_1402c8df0* buffer, uint32_t newSize);
void BGSSceneAction_SaveGame(Source_1402c8df0* source, ByteBufferWriter_1402c8df0* buffer);

void BGSSceneActionStartScene_SaveGame(Source_1402c8df0* source, ByteBufferWriter_1402c8df0* buffer)
{
    BGSSaveGameBuffer_SaveFormID_TESForm(buffer, source->unk38, 0);

    uint32_t position = buffer->position + 2;
    uint16_t word = source->unk40;
    if (position > buffer->size)
        BGSSaveGameBuffer_ExpandBuffer(buffer, position);
    *(uint16_t*)(buffer->data + buffer->position) = word;
    buffer->position = position;

    uint8_t byte = source->unk42;
    ++position;
    if (position > buffer->size)
        BGSSaveGameBuffer_ExpandBuffer(buffer, position);
    buffer->data[buffer->position] = byte;
    buffer->position = position;

    BGSSceneAction_SaveGame(source, buffer);
}

// @f4 0x1402c8e90  shared/tesforms/character/BGSSceneActionStartScene.cpp:244
void BGSSceneAction_Revert(BGSSceneActionStartScene* apThis);

void BGSSceneActionStartScene_Revert(BGSSceneActionStartScene* apThis)
{
	apThis->pScene = 0;
	apThis->usSceneStartPhase = 0;
	BGSSceneAction_Revert(apThis);
}

// @f4 0x1402c8eb0  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSSceneActionStartScene_lambda_44aa3296_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x1402c8ee0  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSSceneActionStartScene_lambda_44aa3296_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1402c8f20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSceneActionStartScene_lambda_34023c4f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneActionStartScene_lambda_34023c4f_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionStartScene_lambda_34023c4f_operator_call

// @f4 0x1402c8fa0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSceneActionStartScene_lambda_8dd4b20e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneActionStartScene_lambda_8dd4b20e_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionStartScene_lambda_8dd4b20e_operator_call

// @f4 0x1402c9030  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionStartScene_lambda_f2162899_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneActionStartScene_lambda_f2162899_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSSceneActionStartScene_lambda_f2162899_operator_call

// @f4 0x1402c9080  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionStartScene_lambda_f2162899_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneActionStartScene_lambda_f2162899_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSSceneActionStartScene_lambda_f2162899_helper_func_cdecl

// @f4 0x1402c9100  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionStartScene_lambda_fa2e78c4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSSceneActionStartScene_lambda_fa2e78c4_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSceneActionStartScene_lambda_fa2e78c4_operator_call

// @f4 0x1402c9120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionStartScene_lambda_fa2e78c4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSSceneActionStartScene_lambda_fa2e78c4_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSceneActionStartScene_lambda_fa2e78c4_helper_func_cdecl

// @f4 0x1402c9150  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSScene_BGSSceneActionStartScene: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSScene_BGSSceneActionStartScene(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1402c9170  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSScene_BSIntToType_BGSSceneActionStartScene {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_BGSScene_BSIntToType_BGSSceneActionStartScene(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BGSScene_BSIntToType_BGSSceneActionStartScene

// @f4 0x1402c9190  bscore/bstarrayalg.h:137
namespace ns_ClearArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator {
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;


struct TESQuest; // src: PDB 1.10.155


// BSTArray<STARTSCENEACTIONDATA*, BSTArrayHeapAllocator> // src: PDB 1.10.155
struct StartSceneActionArray : BSTArrayHeapAllocator, BSTArrayBase
{
    STARTSCENEACTIONDATA** Items() { return (STARTSCENEACTIONDATA**)data; }
};

extern "C" void TESCondition_dtor(void* pCondition);    // TESCondition::~TESCondition // src: PDB 1.10.155
extern "C" void MemoryManager_UpdateInitState(void*, void*);        // MemoryManager::UpdateInitState
extern "C" void MemoryManager_Deallocate(void*, void*, bool);  // MemoryManager::Deallocate

// ClearArray<STARTSCENEACTIONDATA, BSTArrayHeapAllocator> // src: PDB 1.10.155
// Frees every entry of the action's start-scene array.
void ClearArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator(StartSceneActionArray* arArray, bool abFreeMemory)
{
    unsigned int iSize = arArray->size;

    STARTSCENEACTIONDATA** pBuffer = (iSize == 0) ? nullptr : arArray->Items();

    STARTSCENEACTIONDATA** pEnd;
    if (iSize == 0)
    {
        pEnd = nullptr;
    }
    else
    {
        pEnd = (STARTSCENEACTIONDATA**)((char*)arArray->data + iSize * sizeof(void*));
    }

    for (; pBuffer != pEnd; ++pBuffer)
    {
        STARTSCENEACTIONDATA* pEntry = *pBuffer;
        if (pEntry != nullptr)
        {
            TESCondition_dtor(&pEntry->SceneConditions);
            if (MemoryManager_Instance_uiinitFence != 2u)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pEntry, false);
        }
    }

    if (arArray->data != nullptr)
    {
        if (abFreeMemory)
        {
            arArray->Deallocate();
        }
        arArray->size = 0;
    }
}
}   // namespace ns_ClearArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator

// @f4 0x1402c9290  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_STARTSCENEACTIONDATA {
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

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A condition on a form.  src: RTTI
class TESConditionItem;
class TESCondition {
public:
    // TESCondition::~TESCondition  // src: modding community (Buffout 4 PDB)
    void TESCondition_dtor();

    TESConditionItem* head;
};

// The data of a scene action that starts a scene.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct STARTSCENEACTIONDATA {
    ~STARTSCENEACTIONDATA() { conditions.TESCondition_dtor(); }

    static void operator delete(void* memory) { GetMemoryManager().Deallocate(memory, false); }

    uint8_t pad00[0x18];
    TESCondition conditions;  // src: reasoned (+0x18)
};

// Deletes every item of the array.
template <>
template <>
BSContainer::ForEachResult BSTArray<STARTSCENEACTIONDATA*, BSTArrayHeapAllocator>::ForEach<
    BSContainer::ArrayElementDeleter<STARTSCENEACTIONDATA> >(BSContainer::ArrayElementDeleter<STARTSCENEACTIONDATA>& functor)
{
    for (STARTSCENEACTIONDATA*& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_STARTSCENEACTIONDATA

// @f4 0x1402c9390  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESQuest_DEFINED")
namespace ns_TESForm_InitItemTT_TESQuest_TESForm_DefaultFormIDResolver_TESQuest {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESQuest_DEFINED
#define F4_FORM_REFERENCE_TESQuest_DEFINED
class TESQuest : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESQuest_TESForm_DefaultFormIDResolver_TESQuest(FormReference<TESQuest>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<TESQuest*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESQuest_TESForm_DefaultFormIDResolver_TESQuest
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESQuest_DEFINED")

// @f4 0x1402c9420  bscore/BSTArray.inl:43
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}

// @f4 0x1402c9460  shared/tesforms/character/BGSSceneActionStartScene.h:33
namespace ns_STARTSCENEACTIONDATA_ctor {
struct STARTSCENEACTIONDATA;

struct STARTSCENEACTIONDATA
{
	unsigned __int64 pScene;
	unsigned short usSceneStartPhase;
	char pad0a[0x6];
	unsigned __int64 pParentQuest;
	Member18_Object k18;
};

void TESCondition_ctor(void*);

STARTSCENEACTIONDATA* STARTSCENEACTIONDATA_ctor(STARTSCENEACTIONDATA* apThis, unsigned __int64 apParent)
{
	TESCondition_ctor(&apThis->k18);
	apThis->pParentQuest = apParent;
	apThis->pScene = 0;
	apThis->usSceneStartPhase = 0;
	return apThis;
}
}   // namespace ns_STARTSCENEACTIONDATA_ctor

// @f4 0x1402c94a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator_dtor {
struct STARTSCENEACTIONDATA;  // STARTSCENEACTIONDATA
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<STARTSCENEACTIONDATA*, BSTArrayHeapAllocator>
struct STARTSCENEACTIONDATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void STARTSCENEACTIONDATAPtrArray::BSTArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator_dtor

// @f4 0x1402c9560  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_STARTSCENEACTIONDATA_operator_call {
extern "C" void TESCondition_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" int BSContainer_ArrayElementDeleter_STARTSCENEACTIONDATA_operator_call(void* self, void* apThing)
{
    if (apThing != nullptr) {
        TESCondition_dtor(reinterpret_cast<uint8_t*>(apThing) + 0x18);
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apThing, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_STARTSCENEACTIONDATA_operator_call

// @f4 0x1402c95b0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESQuest_operator_call {
// src: RTTI
class TESQuest : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESQuest.
TESQuest* TESForm_DefaultFormIDResolver_TESQuest_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<TESQuest*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESQuest_operator_call

// @f4 0x1402c95e0
namespace ns_BGSSceneActionStartScene_scalar_deleting_dtor {
struct BGSSceneActionStartScene;

struct BGSSceneActionStartScene
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* ScenesA_pBuffer; // +0x20
    uint8_t pad28[0x8];
    int ScenesA_iSize; // +0x30
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BGSSceneAction_vftable[];
extern unsigned char BGSSceneActionStartScene_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* ClearArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator(void*, unsigned char);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* BGSSceneActionStartScene_scalar_deleting_dtor(BGSSceneActionStartScene* apArg1, int apArg2)
{
    apArg1->m0 = BGSSceneActionStartScene_vftable;
    ClearArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator(&apArg1->ScenesA_pBuffer, 1);
    if (apArg1->ScenesA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->ScenesA_pBuffer);
        apArg1->ScenesA_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->ScenesA_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->ScenesA_pBuffer);
    apArg1->m0 = BGSSceneAction_vftable;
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
}   // namespace ns_BGSSceneActionStartScene_scalar_deleting_dtor

// @f4 0x1402c9690
namespace ns_STARTSCENEACTIONDATA_scalar_deleting_dtor {
extern "C" void TESCondition_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void* STARTSCENEACTIONDATA_scalar_deleting_dtor(void* self, uint32_t flags)
{
    void* obj = self;
    TESCondition_dtor(static_cast<uint8_t*>(self) + 0x18);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
    }
    return obj;
}
}   // namespace ns_STARTSCENEACTIONDATA_scalar_deleting_dtor

// @f4 0x1402c96f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator_Add {
struct STARTSCENEACTIONDATA;  // STARTSCENEACTIONDATA

// BSTArray<STARTSCENEACTIONDATA*, BSTArrayHeapAllocator>
struct STARTSCENEACTIONDATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator_Add(STARTSCENEACTIONDATA* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t STARTSCENEACTIONDATAPtrArray::BSTArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator_Add(STARTSCENEACTIONDATA* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(STARTSCENEACTIONDATA*));
    if (index != (uint32_t)-1) {
        new (&static_cast<STARTSCENEACTIONDATA**>(data)[index]) STARTSCENEACTIONDATA*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator_Add

// @f4 0x1402c9750  bscore/BSTArray.inl:731
namespace ns_BSTArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator_AddUninitialized {
struct STARTSCENEACTIONDATA;  // STARTSCENEACTIONDATA

// BSTArray<STARTSCENEACTIONDATA*, BSTArrayHeapAllocator>
struct STARTSCENEACTIONDATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t STARTSCENEACTIONDATAPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(STARTSCENEACTIONDATA*));
}
}   // namespace ns_BSTArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1402c9790  bscore/BSTArray.inl:1188
namespace ns_BSTArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator_Clear {
struct STARTSCENEACTIONDATA;  // STARTSCENEACTIONDATA

// BSTArray<STARTSCENEACTIONDATA*, BSTArrayHeapAllocator>
struct STARTSCENEACTIONDATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void STARTSCENEACTIONDATAPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator_Clear

// @f4 0x1402c97e0  bscore/BSTScatterTable.h:301
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSScene_float_BSTScatterTableHeapAllocator(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSScene_float_BSTScatterTableHeapAllocator(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}

// @f4 0x1402c9840  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSScene_float_BSTScatterTableHeapAllocator {
struct BGSScene;

struct SceneEntry
{
    BGSScene* key;
    float value;
    SceneEntry* next;
};

struct SceneTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x8];
    SceneEntry* sentinel;
    uint8_t pad18[0x8];
    SceneEntry* entries;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

// src: PC_PDB_2019 0x1402c9840
bool BSTScatterTableBase_GetAtImpl_BGSScene_float(const SceneTable* table, BGSScene* const& aKey, float& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)aKey, 0);
    SceneEntry* result = 0;
    SceneEntry* buckets = table->entries;
    if (buckets) {
        SceneEntry* entry = &buckets[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSScene_float_BSTScatterTableHeapAllocator

// @f4 0x1402c9910  shared/tesforms/character/BGSScene.h:475
namespace ns_BGSScene_GetMaxDialogueDistanceRaw {
// src: RTTI (class key)
class BGSScene;


// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the max-dialogue-distance-raw hash table.  src: reasoned (key, value, next: 24 bytes)
struct MaxDialogueDistanceRawEntry {
    const BGSScene* key;
    float value;
    MaxDialogueDistanceRawEntry* next;
};

// A hash table from scene to max dialogue distance raw.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct MaxDialogueDistanceRawMap {
    MaxDialogueDistanceRawEntry* Find(const BGSScene* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        MaxDialogueDistanceRawEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    MaxDialogueDistanceRawEntry* sentinel;
    uint64_t pad20;
    MaxDialogueDistanceRawEntry* entries;
};

// The max dialogue distance raw of each scene.  src: reasoned (read by GetMaxDialogueDistanceRaw)
extern MaxDialogueDistanceRawMap BGSScene_PlayerDialogueDistanceOverrideMap;

// src: RTTI
class BGSScene {
public:
    float GetMaxDialogueDistanceRaw() const;
};

// The max dialogue distance raw of this scene.  src: modding community (Buffout 4 PDB)
float BGSScene::GetMaxDialogueDistanceRaw() const
{
    float result = 0.0f;
    MaxDialogueDistanceRawEntry* entry = BGSScene_PlayerDialogueDistanceOverrideMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_BGSScene_GetMaxDialogueDistanceRaw

// @f4 0x1402c9990  bscore/BSTScatterTable.h:1634
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_BGSScene_Hash_BGSSceneActionStartScene(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, 0);
    return hash;
}

// @f4 0x1429c0630  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionStartScene {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionStartScene();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionStartScene() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionStartScene);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionStartScene

// @f4 0x1429c0660  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSceneActionStartScene(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429c0670  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionStartScene {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionStartScene;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionStartScene(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionStartScene);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionStartScene

// @f4 0x1429c0680  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionStartScene {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionStartScene;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionStartScene(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionStartScene);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionStartScene

// @f4 0x1429c0690  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionStartScene {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionStartScene;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionStartScene(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionStartScene);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionStartScene

// @f4 0x1429c06a0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSSceneActionStartScene {
extern float DEG_1_BGSSceneActionStartScene;
extern float real_41700000;
extern float DEG_15_BGSSceneActionStartScene;

void init_DEG_15_BGSSceneActionStartScene()
{
	DEG_15_BGSSceneActionStartScene = real_41700000 * DEG_1_BGSSceneActionStartScene;
}
}   // namespace ns_init_DEG_15_BGSSceneActionStartScene

// @f4 0x1429c06c0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSSceneActionStartScene {
extern float DEG_TO_RAD_BGSSceneActionStartScene;
extern float DEG_1_BGSSceneActionStartScene;

void init_DEG_1_BGSSceneActionStartScene()
{
    DEG_1_BGSSceneActionStartScene = DEG_TO_RAD_BGSSceneActionStartScene;
}
}   // namespace ns_init_DEG_1_BGSSceneActionStartScene

// @f4 0x1429c06e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSSceneActionStartScene[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSceneActionStartScene()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSceneActionStartScene, 0);
}

// @f4 0x1429c06f0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSceneActionStartScene {
extern float fHk2BSScaleSC_BGSSceneActionStartScene;
extern float fBS2HkScaleSC_BGSSceneActionStartScene;

float init_bhkConvert_fBS2HkScaleSC_BGSSceneActionStartScene()
{
    fBS2HkScaleSC_BGSSceneActionStartScene = 1.0f / fHk2BSScaleSC_BGSSceneActionStartScene;
    return 1.0f / fHk2BSScaleSC_BGSSceneActionStartScene;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSceneActionStartScene

// @f4 0x1429c0710  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionStartScene {
extern float DEG_15_BGSSceneActionStartScene;
extern float fMaxAngleToConsiderForwardC_BGSSceneActionStartScene;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionStartScene()
{
    fMaxAngleToConsiderForwardC_BGSSceneActionStartScene = DEG_15_BGSSceneActionStartScene;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionStartScene

// @f4 0x1429c0730  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSSceneActionStartScene {
extern float DEG_1_BGSSceneActionStartScene;
extern float fSmallAngleS_BGSSceneActionStartScene;

void init_Movement_Constants_fSmallAngleS_BGSSceneActionStartScene()
{
    fSmallAngleS_BGSSceneActionStartScene = DEG_1_BGSSceneActionStartScene;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSSceneActionStartScene

// @f4 0x1429c0750  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionStartScene {
extern float DEG_1_BGSSceneActionStartScene;
extern float fSmallAngleSpeedS_BGSSceneActionStartScene;

void init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionStartScene()
{
    fSmallAngleSpeedS_BGSSceneActionStartScene = DEG_1_BGSSceneActionStartScene;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionStartScene

// @f4 0x1429c0770  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSceneActionStartScene {
extern "C" float fBS2HkScaleSC_BGSSceneActionStartScene;
extern "C" float vBS2HkScaleSC_BGSSceneActionStartScene;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSSceneActionStartScene;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSSceneActionStartScene;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSSceneActionStartScene()
{
    float v = fBS2HkScaleSC_BGSSceneActionStartScene;
    vBS2HkScaleSC_BGSSceneActionStartScene = v;
    vBS2HkScaleSC_m128_f32_1_BGSSceneActionStartScene = v;
    vBS2HkScaleSC_m128_f32_2_BGSSceneActionStartScene = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSceneActionStartScene

// @f4 0x1429c07a0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSceneActionStartScene {
extern "C" float fHk2BSScaleSC_BGSSceneActionStartScene;
extern "C" float vHk2BSScaleSC_BGSSceneActionStartScene;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSSceneActionStartScene;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSSceneActionStartScene;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSSceneActionStartScene()
{
    float v = fHk2BSScaleSC_BGSSceneActionStartScene;
    vHk2BSScaleSC_BGSSceneActionStartScene = v;
    vHk2BSScaleSC_m128_f32_1_BGSSceneActionStartScene = v;
    vHk2BSScaleSC_m128_f32_2_BGSSceneActionStartScene = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSceneActionStartScene

// @f4 0x142b62360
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

// @f4 0x142b623c0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionStartScene()
{
}

// @f4 0x142b623d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionStartScene {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionStartScene()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionStartScene

// @f4 0x142b623e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionStartScene {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionStartScene()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionStartScene
