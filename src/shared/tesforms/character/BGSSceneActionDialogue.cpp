// Functions of shared/tesforms/character/BGSSceneActionDialogue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/BGSMovableStatic.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/HashEntry.h"
#include "shared/HashTable.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/ScrapBuffer.h"
#include "BSTArray_inst.h"
#include "shared/BGSSceneAction.h"
#include "types/BGSSoundOutput.h"
#include "types/BGSKeyword.h"
#include "types/BSInputEnableLayer.h"
#include "enums/BSContainer.h"
#include "enums/SCENE_ACTION_TYPE.h"

// @f4 0x140598410  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSceneActionDialogue_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSSceneActionDialogue_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionDialogue_lambda_3917b636_operator_call

// @f4 0x140598460  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionDialogue_lambda_4b841932_operator_call {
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

bool BGSSceneActionDialogue_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSSceneActionDialogue_lambda_4b841932_operator_call

// @f4 0x1405984b0  shared/tesforms/character/BGSSceneActionDialogue.cpp:57
namespace ns_BGSSceneActionDialogue_Load {
enum ChunkID
{
    CHUNK_HTID = 0x44495448,
    CHUNK_VENC = 0x434E4556,
    CHUNK_DATA = 0x41544144,
    CHUNK_ONAM = 0x4D414E4F,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_DMIN = 0x4E494D44,
    CHUNK_CRIS = 0x53495243,
    CHUNK_DMAX = 0x58414D44,
};

class TESFile
{
public:
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool TESFile_NextChunk();                                         // moves to the next chunk
    bool TESFile_GetChunkData_uint(void* buffer, uint32_t size);              // reads the current chunk

    uint8_t pad000[0x2b8];
    uint32_t m_chunkSize;   // 2b8
};


// stand-in: BSTArray<uint32_t> (the template is not in include/ yet)
class HeadTrackingIDArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void BSTArray_unsigned_int_BSTArrayHeapAllocator_SetSize(uint32_t count);                           // resizes the array to count elements

    uint32_t* data_() const { return static_cast<uint32_t*>(data); }
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);                             // slot 1

    bool BGSSceneAction_Load(TESFile* file);                            // BGSSceneAction::Load (slot 1), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionDialogue)
class BGSSceneActionDialogue : public BGSSceneAction
{
public:
    virtual bool Load(TESFile* file);                             // slot 1

    void BGSSceneActionDialogue_SetMaxDialogueFOV(float value);                              // CRIS first value
    void BGSSceneActionDialogue_SetFOVChangeRate(float value);                              // CRIS second value

    TESForm* m_topic;                   // 20 DATA
    float m_maxDistance;                // 28 DMAX
    float m_minDistance;                // 2c DMIN
    HeadTrackingIDArray m_headTrackIDs; // 30 HTID
    uint64_t unk48;                     // 48
    TESForm* m_pnam;                    // 50 PNAM
    TESForm* m_venc;                    // 58 VENC
    TESForm* m_onam;                    // 60 ONAM
};

// src: RTTI (vtable slot 1 of BGSSceneActionDialogue)
bool BGSSceneActionDialogue::Load(TESFile* apFile)
{
    bool result = BGSSceneAction_Load(apFile);
    bool done = false;
    while (!done && result) {
        apFile->TESFile_NextChunk();
        switch (apFile->TESFile_GetTESChunk()) {
        case CHUNK_ANAM:
            done = true;
            break;
        case CHUNK_DATA: {
            uint32_t formID = 0;
            result = apFile->TESFile_GetChunkData_uint(&formID, 4);
            m_topic = (TESForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_HTID: {
            const uint32_t count = apFile->m_chunkSize >> 2;
            if (count) {
                ScrapBuffer buffer;
                buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(count * sizeof(uint32_t), 8);
                uint32_t* ids = (uint32_t*)buffer.m_data;
                apFile->TESFile_GetChunkData_uint(ids, count * sizeof(uint32_t));
                m_headTrackIDs.BSTArray_unsigned_int_BSTArrayHeapAllocator_SetSize(count);
                for (uint32_t i = 0; i < count; ++i)
                    m_headTrackIDs.data_()[i] = ids[i];
                buffer.MemoryManager_AutoScrapBuffer_dtor();
            }
            break;
        }
        case CHUNK_VENC: {
            uint32_t formID = 0;
            apFile->TESFile_GetChunkData_uint(&formID, 4);
            m_venc = (TESForm*)(uintptr_t)(formID == 2 ? 0 : formID);
            break;
        }
        case CHUNK_ONAM: {
            uint32_t formID = 0;
            if (apFile->TESFile_GetChunkData_uint(&formID, 4))
                m_onam = (TESForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_PNAM: {
            uint32_t formID = 0;
            apFile->TESFile_GetChunkData_uint(&formID, 4);
            m_pnam = (TESForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_DMIN:
            apFile->TESFile_GetChunkData_uint(&m_minDistance, 4);
            break;
        case CHUNK_DMAX:
            apFile->TESFile_GetChunkData_uint(&m_maxDistance, 4);
            break;
        case CHUNK_CRIS: {
            float fov[2] = { 0.0f, 0.0f };
            apFile->TESFile_GetChunkData_uint(fov, sizeof(fov));
            if (fov[0] > 0.0f) {
                BGSSceneActionDialogue_SetMaxDialogueFOV(fov[0]);
                BGSSceneActionDialogue_SetFOVChangeRate(fov[1]);
            }
            break;
        }
        }
    }
    return result;
}
}   // namespace ns_BGSSceneActionDialogue_Load

// @f4 0x140598740  shared/tesforms/character/BGSSceneActionDialogue.cpp:146
namespace ns_BGSSceneActionDialogue_InitItem {


// A topic as this code reads it: its type at +0x1A and its quest at +0x40.
class TESQuest;
struct TESTopic {
    char unk00[0x1A];        // 00
    uint8_t cFormType;        // 1A
    char unk1B[0x25];        // 1B
    TESQuest* pOwnerQuest;             // 40
};

// The quest the action belongs to: its owner at +0xA8.
struct BGSScene {
    char unk00[0xA8];        // 00
    TESQuest* pParentQuest;             // A8
};

// A dialogue scene action as this fixup reads it: form ids until they are resolved.
struct BGSSceneActionDialogue {
    char unk00[0x20];             // 00
    TESTopic* pTopic;            // 20
    char unk28[0x28];             // 28
    BGSKeyword* pAnimFaceArchType;         // 50
    BGSKeyword* pSubtypeKeyword;         // 58
    BGSSoundOutput* pOutputModel;        // 60
};

void BGSSceneAction_InitItem(BGSSceneActionDialogue* action, BGSScene* quest);   // the base action's fixup
void* TESForm_GetFile(BGSScene* form, int32_t unk);            // the form's id map
void TESForm_AddCompileIndex(uint32_t* formID, void* map);               // remaps a form id
TESForm* TESForm_GetFormByNumericID(uint32_t formID);                       // looks a form up
void TESTopic_SetSceneforTopic(TESTopic* topic, BGSScene* quest);      // attaches the topic to the quest

// Resolves a stored form id to a form of the wanted kind (NULL for none or another kind).
template <class T>
__forceinline T* A8740Resolve(BGSScene* quest, uint32_t& formID)
{
    TESForm_AddCompileIndex(&formID, TESForm_GetFile(quest, -1));
    return dynamic_cast<T*>(TESForm_GetFormByNumericID(formID));
}

// src: reasoned name (a dialogue scene action's fixup after loading; the real name is not known yet).
// Resolves the topic (type 0x4E, attached to the quest), the sound output and the two keywords from their ids.
void BGSSceneActionDialogue_InitItem(BGSSceneActionDialogue* action, BGSScene* apParentScene)
{
    BGSSceneAction_InitItem(action, apParentScene);
    uint32_t iid = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(action->pTopic));
    TESForm_AddCompileIndex(&iid, TESForm_GetFile(apParentScene, -1));
    if (iid) {
        TESTopic* topic = reinterpret_cast<TESTopic*>(TESForm_GetFormByNumericID(iid));
        if (topic && topic->cFormType == 0x4E) {
            action->pTopic = topic;
            topic->pOwnerQuest = apParentScene->pParentQuest;
            TESTopic_SetSceneforTopic(action->pTopic, apParentScene);
        } else {
            action->pTopic = NULL;
        }
    }
    BGSSoundOutput* sound = action->pOutputModel;
    uint32_t formID;
    if (sound) {
        formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sound));
        if (formID && apParentScene) {
            sound = A8740Resolve<BGSSoundOutput>(apParentScene, formID);
        }
        action->pOutputModel = sound;
    }
    formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(action->pSubtypeKeyword));
    if (formID && apParentScene) {
        action->pSubtypeKeyword = A8740Resolve<BGSKeyword>(apParentScene, formID);
    }
    formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(action->pAnimFaceArchType));
    if (formID && apParentScene) {
        action->pAnimFaceArchType = A8740Resolve<BGSKeyword>(apParentScene, formID);
    }
    action->pOutputModel = sound;
}
}   // namespace ns_BGSSceneActionDialogue_InitItem

// @f4 0x1405988d0  shared/tesforms/character/BGSSceneActionDialogue.cpp:50
namespace ns_BGSSceneActionDialogue_KillSDM {
// One registered buffer slot: its heap block, its allocator state and a live flag.
struct TrackedSlot {
    void* block;
    void* allocator;
    uint64_t liveFlag;
};

extern "C" {
extern TrackedSlot* BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_pTable;
extern uint64_t BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_uiSize;
extern uint32_t BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_uiLastFree;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSTScatterTableKernel_NoOpFunctor_BGSSceneActionDialogue(TrackedSlot* slot, void* allocator);
void MemoryManager_UpdateInitState(void* destination, void* state);
void MemoryManager_Deallocate(void* destination, void* source, void* unused);
}

// Releases every registered buffer slot and resets the tracking globals.
void BGSSceneActionDialogue_KillSDM()
{
    TrackedSlot* slot = BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_pTable;
    if (slot == 0)
        goto finish;

    {
        unsigned int remaining = (unsigned int)BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_uiSize;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->liveFlag != 0) {
                    BSTScatterTableKernel_NoOpFunctor_BGSSceneActionDialogue(slot, &slot->allocator);
                    slot->liveFlag = 0;
                }
                ++slot;
            } while (remaining != 0);
            slot = BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_pTable;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, slot, 0);
        BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_pTable = 0;
    }

finish:
    BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_uiSize = 0;
    BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_uiLastFree = 0;
}
}   // namespace ns_BGSSceneActionDialogue_KillSDM

// @f4 0x140598980  shared/tesforms/character/BGSSceneActionDialogue.cpp:871
namespace ns_BGSSceneActionDialogue_Copy {
class BGSSceneAction {
public:
    virtual void Copy(BGSSceneAction* source);

    void* subject;
    uint32_t actionKind;
    uint32_t actionFlags;
    void* scene;
};


class TESTopic;
class BGSKeyword;
class BGSSoundOutput;
class BGSSceneActionDialogue : public BGSSceneAction {
public:
    void BGSSceneActionDialogue_Copy(BGSSceneActionDialogue* source);
    void CopyHeadTrackArray(BSTArray<unsigned int, BSTArrayHeapAllocator>& array);
    float GetMaxDialogueFOV() const;
    void SetMaxDialogueFOV(float value);
    float GetFOVChangeRate() const;
    void SetFOVChangeRate(float value);

    TESTopic* dialogueTarget;                                             // 0x20
    uint32_t startFrame;                                              // 0x28
    uint32_t endFrame;                                                // 0x2c
    BSTArray<unsigned int, BSTArrayHeapAllocator> headTracks;         // 0x30
    uint32_t dialogueFlags;                                           // 0x48
    uint32_t trackFlags;                                              // 0x4c
    BGSKeyword* cameraHandle;                                               // 0x50
    BGSKeyword* cameraRef;                                                  // 0x58
    BGSSoundOutput* targetRef;                                                  // 0x60
};

void BGSSceneActionDialogue::BGSSceneActionDialogue_Copy(BGSSceneActionDialogue* apCopy)
{
    BGSSceneAction::Copy(apCopy);
    this->dialogueTarget = apCopy->dialogueTarget;
    BSTArray<unsigned int, BSTArrayHeapAllocator>* tracks = &this->headTracks;
    if (tracks->data != 0) {
        tracks->Deallocate();
        tracks->size = 0;
    }
    apCopy->CopyHeadTrackArray(*tracks);
    this->startFrame = apCopy->startFrame;
    this->endFrame = apCopy->endFrame;
    this->cameraHandle = apCopy->cameraHandle;
    this->SetMaxDialogueFOV(apCopy->GetMaxDialogueFOV());
    this->SetFOVChangeRate(apCopy->GetFOVChangeRate());
    this->cameraRef = apCopy->cameraRef;
    this->targetRef = apCopy->targetRef;
}
}   // namespace ns_BGSSceneActionDialogue_Copy

// @f4 0x140598a30  shared/tesforms/character/BGSSceneActionDialogue.cpp:890
namespace ns_BGSSceneActionDialogue_CopyHeadTrackArray {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140598a30Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<unsigned int, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140598a30 (parameter type)
class Unknown140598a30Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const uint32_t& item)
    {
        Unknown140598a30Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            uint32_t* slot = static_cast<uint32_t*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

class TESTopic;
class BGSKeyword;
class BGSSoundOutput;


class BSInputEnableLayer;

// A scene action in which an actor speaks a topic.  src: PC_PDB_2019 BGSSceneActionDialogue
class BGSSceneActionDialogue : public BGSSceneAction {
public:
    void CopyHeadTrackArray(Unknown140598a30Array& aiCopyTo);

    TESTopic* pTopic;
    float fMaxLoopTime;
    float fMinLoopTime;
    Unknown140598a30Array iHeadTrackTargetA;
    float fCurrentLoopTimer;
    BGSKeyword* pAnimFaceArchType;
    BGSKeyword* pSubtypeKeyword;
    BGSSoundOutput* pOutputModel;
    BSInputEnableLayer* pInputLayer;
    uint32_t iHeadTargetValue;
    float fHeadTrackChangeTimer;
};

// src: PC_PDB_2019 0x140598a30
void BGSSceneActionDialogue::CopyHeadTrackArray(Unknown140598a30Array& aiCopyTo)
{
    for (uint32_t i = 0; i < iHeadTrackTargetA.size; ++i) {
        uint32_t* items = static_cast<uint32_t*>(iHeadTrackTargetA.data);
        aiCopyTo.Add(items[i]);
    }
}
}   // namespace ns_BGSSceneActionDialogue_CopyHeadTrackArray

// @f4 0x140598ae0  shared/tesforms/character/BGSSceneActionDialogue.cpp:212
namespace ns_BGSSceneActionDialogue_OnDelete {
struct BGSSceneActionDialogue_OnDelete_Array
{
    void Free()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }
    BSTArrayHeapAllocator allocator; // +0x00
    BSTArrayBase          base;      // +0x10 (size)
};

// Reasoned: frees the array at 0x30 and empties it.
struct BGSSceneActionDialogue
{
    void BGSSceneActionDialogue_OnDelete();

    uint8_t             unk00[0x30];
    BGSSceneActionDialogue_OnDelete_Array array; // 0x30
};

void BGSSceneActionDialogue::BGSSceneActionDialogue_OnDelete()
{
    array.Free();
}
}   // namespace ns_BGSSceneActionDialogue_OnDelete

// @f4 0x140598b10  shared/tesforms/character/BGSSceneActionDialogue.cpp:857
namespace ns_BGSSceneActionDialogue_GetActionType {
class BGSSceneActionDialogue;

int BGSSceneActionDialogue_GetActionType(const BGSSceneActionDialogue*)
{
    return SAT_DIALOGUE;
}
}   // namespace ns_BGSSceneActionDialogue_GetActionType

// @f4 0x140598b20  shared/tesforms/character/BGSSceneActionDialogue.cpp:865
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskWordAt12By1(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[9]) & 0x1;
}

// @f4 0x14059a1b0  shared/tesforms/character/BGSSceneActionDialogue.cpp:740
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t BGSSceneAction_LoadGame(uint64_t, uint64_t, uint64_t);
uint64_t BSInputEnableManager_GetLayerFromIDAlways(uint64_t, uint32_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

uint64_t BGSSceneActionDialogue_LoadGame(uint64_t self, uint64_t apParentScene, uint64_t apLoadGameBuffer)
{
    uint32_t outputValue1;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x48, 4, 4);
    outputValue1 = 0xffffffffu;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, reinterpret_cast<uintptr_t>(&outputValue1), 4, 4);
    const uint32_t value4 = outputValue1;
    if (value4 == 0xffffffffu) {
        const uint64_t callResult3 = BGSSceneAction_LoadGame(self, apParentScene, apLoadGameBuffer);
        return callResult3;
    }
    const uint64_t value5 = BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
    const uint64_t callResult3 = BSInputEnableManager_GetLayerFromIDAlways(value5, value4, self + 0x68);
    const uint64_t callResult4 = BGSSceneAction_LoadGame(self, apParentScene, apLoadGameBuffer);
    return callResult4;
}

// @f4 0x14059a240  shared/tesforms/character/BGSSceneActionDialogue.cpp:752
namespace ns_BGSSceneActionDialogue_SaveGame {
// addr: 0x14059a240
// src: reasoned name, PC_PDB_2019 0x14059a240, BGSSceneActionDialogue SaveGame

struct SaveBufferLayout
{
    void* pVTable;           // +0x00
    char* pBuffer;           // +0x08
    uint32_t uiCapacity;     // +0x10
    uint32_t uiPosition;     // +0x14
};

class BGSSaveGameBuffer : public SaveBufferLayout
{
public:
    template <class T>
    void Put(T aValue, uint32_t auiSize)
    {
        uint32_t uiNewPos = uiPosition + auiSize;
        if (uiNewPos > uiCapacity)
            ExpandBuffer(uiNewPos);
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPos;
    }

    void SaveData(const void* apData, uint32_t auiSize, uint32_t auiType, uint32_t auiMeta)
    {
        if (auiSize == 4)
            Put(*static_cast<const uint32_t*>(apData), auiSize);
        else
            SaveDataEndian(apData, auiSize, auiType, auiMeta);
    }

    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiType, uint32_t auiMeta);

protected:
    void ExpandBuffer(uint32_t auiSize);
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};


struct SceneActionLayout
{
};

class BGSSceneAction : public SceneActionLayout
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class BGSSceneActionDialogue : public BGSSceneAction
{
public:
    char pad8[0x40];
    float fCurrentLoopTimer;          // +0x48
    char pad4C[0x1C];
    BSInputEnableLayer* pInputLayer;  // +0x68

    virtual void BGSSceneActionDialogue_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// Saves the loop timer and input layer, then the base action state.
void BGSSceneActionDialogue::BGSSceneActionDialogue_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Put(fCurrentLoopTimer, sizeof(float));
    uint32_t uilayerID;
    if (!pInputLayer)
        uilayerID = 0xFFFFFFFF;
    else
        uilayerID = pInputLayer->uiLayerID;
    apSaveGameBuffer->SaveData(&uilayerID, sizeof(uilayerID), 1, 0);
    BGSSceneAction::SaveGame(apSaveGameBuffer);
}
}   // namespace ns_BGSSceneActionDialogue_SaveGame

// @f4 0x14059a2f0  shared/tesforms/character/BGSSceneActionDialogue.cpp:764
namespace ns_BGSSceneActionDialogue_Revert {
// src: RTTI (BGSSceneActionDialogue : BGSSceneAction). Virtual slot 13: resets the dialogue state (+0x48), drops
// its shared block (+0x68: released by BSInputEnableLayer_DecRef, freed to the MemoryManager on the last reference), clears
// flag 0x4000 (+0x10), then runs the BGSSceneAction version (Revert). Real slot name unknown.

extern int MemoryManager_Instance_uiinitFence;               // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

struct SharedBlock;
int BSInputEnableLayer_DecRef(SharedBlock* block) throw();   // drops a reference, returns the remaining count

inline void FreeBlock(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(block, false);
}

// A counted handle to the shared block.
struct SharedRef
{
    void Reset()
    {
        if (SharedBlock* block = ptr) {
            ptr = 0;
            if (BSInputEnableLayer_DecRef(block) == 0)
                FreeBlock(block);
        }
    }

    SharedBlock* ptr;
};

// src: RTTI (BGSSceneAction)
class BGSSceneAction
{
public:
    virtual void Unk00();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual void QIsLooping();
    virtual void QFaceHeadTrackTarget();
    virtual void GetActionType();
    virtual void QActionCanEnd();
    virtual void IsPackageActive();
    virtual void LoadGame();
    virtual void SaveGame();
    virtual void Reset(void* scene);   // slot 13

    void Revert(void* scene);   // BGSSceneAction::Reset

    char unk08[0x10 - 0x08];
    uint32_t flags;   // 10
};

// src: RTTI (BGSSceneActionDialogue)
class BGSSceneActionDialogue : public BGSSceneAction
{
public:
    virtual void Reset(void* scene);

    char unk18[0x48 - 0x18];
    uint32_t state;                  // 48
    char unk4c[0x68 - 0x4c];
    SharedRef shared;       // 68
};

void BGSSceneActionDialogue::Reset(void* scene)
{
    state = 0;
    shared.Reset();
    flags &= ~0x4000u;
    Revert(scene);
}
}   // namespace ns_BGSSceneActionDialogue_Revert

// @f4 0x14059a580  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSSceneActionDialogue_lambda_48cb9cd1_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x14059a5b0  shared/tesforms/character/BGSBaseAlias.h:166
namespace ns_BGSSceneActionDialogue_lambda_48cb9cd1_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSSceneActionDialogue_lambda_48cb9cd1_helper_func_cdecl(BGSBaseAlias* apAlias)
{
    if (apAlias != NULL) {
        apAlias->close();
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSSceneActionDialogue_lambda_48cb9cd1_helper_func_cdecl

// @f4 0x14059a5f0  game/ai/AIProcess.h:1380
namespace ns_BGSSceneActionDialogue_lambda_47f8af81_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSSceneActionDialogue_lambda_47f8af81_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSceneActionDialogue_lambda_47f8af81_operator_call

// @f4 0x14059a620  game/ai/AIProcess.h:1395
namespace ns_BGSSceneActionDialogue_lambda_ee3735f9_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSSceneActionDialogue_lambda_ee3735f9_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSceneActionDialogue_lambda_ee3735f9_operator_call

// @f4 0x14059a660  shared/tesforms/character/BGSSceneActionDialogue.cpp:268
namespace ns_BGSSceneActionDialogue_lambda_2633b694_operator_call {
class BSFixedString {
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

int32_t FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class TESForm {
public:
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v05();
    virtual void v06();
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
    virtual void v32();
    virtual void v33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID();

    uint8_t unk08[0xc];
    uint32_t formID;
};

struct TopicInfo {
    uint8_t unk00[0x18];
    uint32_t flags;
};

struct DialogueAction {
    void BGSSceneActionDialogue_lambda_2633b694_operator_call(BSFixedString* text);

    TESForm** speaker;
    TopicInfo* info;
};

// Builds the debug text for a dialogue action.
void DialogueAction::BGSSceneActionDialogue_lambda_2633b694_operator_call(BSFixedString* arsStringOut) {
    uint32_t index = info->flags & 0x3fffffff;
    TESForm* form = *speaker;
    uint32_t formID = form->formID;
    char sbuffer[0x100];
    FormatTextBuffer(sbuffer, sizeof(sbuffer), "%s (%08X) dialogue action %u", form->GetFormEditorID(), formID, index);
    *arsStringOut = sbuffer;
}
}   // namespace ns_BGSSceneActionDialogue_lambda_2633b694_operator_call

// @f4 0x14059a6f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSceneActionDialogue_lambda_7a3e9d57_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSSceneActionDialogue_lambda_7a3e9d57_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionDialogue_lambda_7a3e9d57_operator_call

// @f4 0x14059a770  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneActionDialogue_lambda_55243d44_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x14059a800  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionDialogue_lambda_4a20d651_operator_call {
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

bool BGSSceneActionDialogue_lambda_4a20d651_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSSceneActionDialogue_lambda_4a20d651_operator_call

// @f4 0x14059a850  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionDialogue_lambda_4a20d651_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneActionDialogue_lambda_4a20d651_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSSceneActionDialogue_lambda_4a20d651_helper_func_cdecl

// @f4 0x14059a8d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionDialogue_lambda_90ad7b1c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSSceneActionDialogue_lambda_90ad7b1c_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSceneActionDialogue_lambda_90ad7b1c_operator_call

// @f4 0x14059a8f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionDialogue_lambda_90ad7b1c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSSceneActionDialogue_lambda_90ad7b1c_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSceneActionDialogue_lambda_90ad7b1c_helper_func_cdecl

// @f4 0x14059a960  game/ai/AIProcess.h:1441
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

// @f4 0x14059a9a0  game/ai/AIProcess.h:1453
namespace ns_BGSSceneActionDialogue_lambda_73eded0c_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSSceneActionDialogue_lambda_73eded0c_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSceneActionDialogue_lambda_73eded0c_operator_call

// @f4 0x14059a9e0  game/ai/AIProcess.h:1441
namespace ns_BGSSceneActionDialogue_lambda_7955090d_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSSceneActionDialogue_lambda_7955090d_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSceneActionDialogue_lambda_7955090d_operator_call

// @f4 0x14059aa10  bsdevices/BSInputEnableManager.h:157
namespace ns_BSInputEnableManager_AllocateNewLayer_lambda_2633b694 {
extern void* BSInputEnableManager_DebugNameFunctor_lambda_2633b694_vftable[];

// Reasoned: BSInputEnableManager::DebugNameFunctor<lambda> object: vtable plus the captured name.
struct BSInputEnableManager_AllocateNewLayer_lambda_2633b694_Functor
{
    void** vtable;  // 0x00
    void*  capture; // 0x08
};

void BSInputEnableManager_AllocateNewLayerImpl(void* a, void* b, BSInputEnableManager_AllocateNewLayer_lambda_2633b694_Functor* functor);

// Reasoned: forwards with a debug-name functor that captures the third argument.
void BSInputEnableManager_AllocateNewLayer_lambda_2633b694(void* a, void* arpNewLayer, void* arFunctor)
{
    BSInputEnableManager_AllocateNewLayer_lambda_2633b694_Functor functor;
    functor.vtable = BSInputEnableManager_DebugNameFunctor_lambda_2633b694_vftable;
    functor.capture = arFunctor;
    BSInputEnableManager_AllocateNewLayerImpl(a, arpNewLayer, &functor);
}
}   // namespace ns_BSInputEnableManager_AllocateNewLayer_lambda_2633b694

// @f4 0x14059aa50  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSSceneActionDialogue {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSSceneActionDialogue(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSSceneActionDialogue

// @f4 0x14059ab10  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSSceneActionDialogue_FOVDATA_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSSceneActionDialogue(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSSceneActionDialogue_FOVDATA_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSSceneActionDialogue_FOVDATA_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSceneActionDialogue(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSceneActionDialogue_FOVDATA_NoOpPreviousValueFunctor

// @f4 0x14059ac80  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSceneActionDialogue_FOVDATA_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSSceneActionDialogue(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSSceneActionDialogue_FOVDATA_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSSceneActionDialogue_FOVDATA_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSceneActionDialogue_FOVDATA_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSSceneActionDialogue(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSceneActionDialogue_FOVDATA_BSTScatterTableKernel

// @f4 0x14059ae90  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSSceneActionDialogue {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSSceneActionDialogue(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSSceneActionDialogue(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSSceneActionDialogue(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSSceneActionDialogue

// @f4 0x14059afa0  bsdevices/BSInputEnableManager.h:148
namespace ns_BSInputEnableManager_DebugNameFunctor_lambda_2633b694_operator_call {
class PinnedArrayAllocator;
void BGSSceneActionDialogue_lambda_2633b694_operator_call(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSInputEnableManager_DebugNameFunctor_lambda_2633b694_operator_call();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSInputEnableManager_DebugNameFunctor_lambda_2633b694_operator_call()
{
    BGSSceneActionDialogue_lambda_2633b694_operator_call(allocator);
}
}   // namespace ns_BSInputEnableManager_DebugNameFunctor_lambda_2633b694_operator_call

// @f4 0x14059afb0
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSInputEnableManager_DebugNameFunctor_lambda_2633b694_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSInputEnableManager_DebugNameFunctor_scalar_deleting_dtor_lambda_2633b694(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSInputEnableManager_DebugNameFunctor_lambda_2633b694_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

// @f4 0x14059b000  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSceneActionDialogue {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSSceneActionDialogue(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSceneActionDialogue

// @f4 0x14059b0a0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSceneActionDialogue {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSSceneActionDialogue(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSceneActionDialogue

// @f4 0x14059b0e0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSceneActionDialogue {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BGSSceneActionDialogue(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSceneActionDialogue

// @f4 0x14059b180  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSceneActionDialogue {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSSceneActionDialogue()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSceneActionDialogue

// @f4 0x14059b190  shared/tesforms/character/BGSSceneActionDialogue.h:143
namespace ns_BGSSceneActionDialogue_QCameraSpeakerTarget {
// Reasoned: true while bit 21 of the flags at 0x10 is clear.
struct BGSSceneActionDialogue
{
    bool BGSSceneActionDialogue_QCameraSpeakerTarget() const;
    bool IsFlag21() const { return (bool)flag21; }

    uint8_t  unk00[0x10];
    uint32_t unkLow : 21; // 0x10
    uint32_t flag21 : 1;
    uint32_t unkHigh : 10;
};

bool BGSSceneActionDialogue::BGSSceneActionDialogue_QCameraSpeakerTarget() const
{
    return IsFlag21() ? false : true;
}
}   // namespace ns_BGSSceneActionDialogue_QCameraSpeakerTarget

// @f4 0x14059b1a0  shared/tesforms/character/BGSSceneActionDialogue.h:141
namespace ns_BGSSceneActionDialogue_QDialogueAnimFaceArchType {
struct BGSSceneActionDialogue {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pTopic;
    uint64_t unk28;
    uint64_t iHeadTrackTargetA_pBuffer;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    BGSKeyword* pAnimFaceArchType;
    BGSKeyword* QDialogueAnimFaceArchType();
};

BGSKeyword* BGSSceneActionDialogue::QDialogueAnimFaceArchType() {
    return pAnimFaceArchType;
}
}   // namespace ns_BGSSceneActionDialogue_QDialogueAnimFaceArchType

// @f4 0x14059b1b0  shared/tesforms/character/BGSSceneActionDialogue.h:124
struct Record_14059b1b0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char BGSSceneActionDialogue_QFaceTargetComplete(const Record_14059b1b0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 22);
    return static_cast<unsigned char>(bits & 0x1ULL);
}

// @f4 0x14059b1c0  shared/tesforms/character/BGSSceneActionDialogue.h:116
namespace ns_BGSSceneActionDialogue_QHeadtrackPlayer {
struct BGSSceneActionDialogue
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int iFlags;
    unsigned char QHeadtrackPlayer() const;
};
unsigned char BGSSceneActionDialogue::QHeadtrackPlayer() const
{
    unsigned char bits = static_cast<unsigned char>(iFlags >> 17);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_BGSSceneActionDialogue_QHeadtrackPlayer

// @f4 0x14059b1d0  shared/tesforms/character/BGSSceneActionDialogue.h:120
namespace ns_BGSSceneActionDialogue_QKeepHeadtrackTarget {
struct BGSSceneActionDialogue
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int iFlags;
    unsigned char QKeepHeadtrackTarget() const;
};
unsigned char BGSSceneActionDialogue::QKeepHeadtrackTarget() const
{
    unsigned char bits = static_cast<unsigned char>(iFlags >> 12);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_BGSSceneActionDialogue_QKeepHeadtrackTarget

// @f4 0x14059b1e0  shared/tesforms/character/BGSSceneActionDialogue.h:134
namespace ns_BGSSceneActionDialogue_QLockPlayerControls {
struct BGSSceneActionDialogue
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int iFlags;
    unsigned char QLockPlayerControls() const;
};
unsigned char BGSSceneActionDialogue::QLockPlayerControls() const
{
    unsigned char bits = static_cast<unsigned char>(iFlags >> 20);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_BGSSceneActionDialogue_QLockPlayerControls

// @f4 0x14059b1f0  shared/tesforms/character/BGSSceneActionDialogue.h:109
// src: reasoned name - the object whose level field this accessor returns.
class LevelHolder
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    float unk28;
};

float BGSSceneActionDialogue_QMaxLoopTime(LevelHolder* object)
{
    return object->unk28;
}

// @f4 0x14059b200  shared/tesforms/character/BGSSceneActionDialogue.h:111
namespace ns_BGSSceneActionDialogue_QMinLoopTime {
// The object whose value this accessor exposes; only the fields before the
// returned one are named here.
struct BGSSceneActionDialogue
{
    void* vtable;      // 00
    uint64_t unk08;    // 08
    uint64_t unk10;    // 10
    uint64_t unk18;    // 18
    uint64_t pTopic;    // 20
    uint32_t fMaxLoopTime;    // 28
    float fMinLoopTime;       // 2C
    float QMinLoopTime();
};

float BGSSceneActionDialogue::QMinLoopTime()
{
    return fMinLoopTime;
}
}   // namespace ns_BGSSceneActionDialogue_QMinLoopTime

// @f4 0x14059b210  shared/tesforms/character/BGSSceneActionDialogue.h:98
namespace ns_BGSSceneActionDialogue_QSoundOutputModel {
class BGSSoundOutput;
struct BGSSceneActionDialogue {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pTopic;
    uint64_t unk28;
    uint64_t iHeadTrackTargetA_pBuffer;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t pAnimFaceArchType;
    uint64_t pSubtypeKeyword;
    BGSSoundOutput* pOutputModel;
    BGSSoundOutput* QSoundOutputModel();
};

BGSSoundOutput* BGSSceneActionDialogue::QSoundOutputModel() {
    return pOutputModel;
}
}   // namespace ns_BGSSceneActionDialogue_QSoundOutputModel

// @f4 0x14059b220  shared/tesforms/character/BGSSceneActionDialogue.h:128
namespace ns_BGSSceneActionDialogue_QStartedTalking {
struct BGSSceneActionDialogue
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int iFlags;
    unsigned char QStartedTalking() const;
};
unsigned char BGSSceneActionDialogue::QStartedTalking() const
{
    unsigned char bits = static_cast<unsigned char>(iFlags >> 14);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_BGSSceneActionDialogue_QStartedTalking

// @f4 0x14059b230  shared/tesforms/character/BGSSceneActionDialogue.h:138
struct BGSSceneActionDialogue {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pTopic;
    uint64_t unk28;
    uint64_t iHeadTrackTargetA_pBuffer;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t pAnimFaceArchType;
    BGSKeyword* pSubtypeKeyword;
    BGSKeyword* QSubtypeKeyword();
};

BGSKeyword* BGSSceneActionDialogue::QSubtypeKeyword() {
    return pSubtypeKeyword;
}

// @f4 0x14059b240  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_BGSSceneActionDialogue;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437149e0.
void* BSTScatterTableKernel_QTerminatorAddr_BGSSceneActionDialogue()
{
    return &BSTScatterTableKernel_deadbeef_BGSSceneActionDialogue;
}

// @f4 0x14059b250  shared/tesforms/character/BGSSceneActionDialogue.h:131
uint8_t BGSSceneActionDialogue_QUseSubtype(const BGSMovableStatic* object)
{
    return (static_cast<uint8_t>(object->formFlags >> 10) & 1) != 0;
}

// @f4 0x14059b260  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSSceneActionDialogue {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: reasoned
struct ActorInventoryMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, ActorInventoryMapTag> ActorInventoryScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BGSSceneActionDialogue_FOVDATA_BSTScatterTableHeapAllocator(
    ActorInventoryScatterTable* table,
    ActorInventoryScatterTable::Entry* entries,
    uint32_t hash,
    ActorInventoryScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, ActorInventoryMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, ActorInventoryMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSSceneActionDialogue_FOVDATA_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSSceneActionDialogue

// @f4 0x14059b390  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSSceneActionDialogue_FOVDATA_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSSceneActionDialogue(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSSceneActionDialogue_FOVDATA_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSceneActionDialogue(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSceneActionDialogue_FOVDATA_BSTScatterTableHeapAllocator

// @f4 0x14059b4e0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSceneActionDialogue_FOVDATA_BSTScatterTableHeapAllocator {
struct HashMap_14059b4e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSSceneActionDialogue_FOVDATA_NoOpPreviousValueFunctor(HashMap_14059b4e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSSceneActionDialogue(HashMap_14059b4e0* map);

void BSTScatterTableBase_SetAtImpl_BGSSceneActionDialogue_FOVDATA_BSTScatterTableHeapAllocator(HashMap_14059b4e0* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSceneActionDialogue_FOVDATA_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSSceneActionDialogue(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSceneActionDialogue_FOVDATA_BSTScatterTableHeapAllocator

// @f4 0x14059b580  shared/tesforms/character/BGSSceneActionDialogue.h:174
namespace ns_BGSSceneActionDialogue_SetFOVChangeRate {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class BGSSceneActionDialogue;

// src: PC_PDB_2019 (layout from the code)
struct FOVDATA
{
    float fFOV;                 // 00
    float fChangeRate;          // 04
};

typedef BSTScatterTableTraits<BGSSceneActionDialogue*, FOVDATA, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue*, FOVDATA,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    FOVDataTraits;

extern BSTScatterTable<FOVDataTraits> BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_at_8;        // dialogue action -> camera FOV data

// src: PC_PDB_2019
class BGSSceneActionDialogue
{
public:
    void SetFOVChangeRate(float afChange);
};

// src: PC_PDB_2019 0x14059b580
void BGSSceneActionDialogue::SetFOVChangeRate(float afChange)
{
    FOVDATA fovdata;
    if (BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_at_8.GetAt(this, fovdata) && fovdata.fFOV > 0.0f) {
        fovdata.fChangeRate = afChange;
        BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_at_8.SetAt(this, fovdata);
    }
}
}   // namespace ns_BGSSceneActionDialogue_SetFOVChangeRate

// @f4 0x1429d4ee0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionDialogue {
void atexit_atonexit(void (*callback)());
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionDialogue();
extern uint64_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;

// Clears the first quadword of each 16-byte entry in the table, walking
// downward through 0x200000 entries, then hands the completion callback
// to the registrar.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionDialogue() {
    int remaining = 0x1fffff;
    uint64_t* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do {
        --remaining;
        *entry = 0;
        entry += 2;
    } while (remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionDialogue);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionDialogue

// @f4 0x1429d4f10  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSceneActionDialogue(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d4f20  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x1429d4f70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionDialogue {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionDialogue;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionDialogue(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionDialogue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionDialogue

// @f4 0x1429d4f80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionDialogue {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionDialogue;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionDialogue(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionDialogue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionDialogue

// @f4 0x1429d4f90  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionDialogue;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionDialogue(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionDialogue);
}

// @f4 0x1429d4fa0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionDialogue {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionDialogue;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionDialogue(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionDialogue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionDialogue

// @f4 0x1429d4fb0  shared/tesforms/character/BGSSceneActionDialogue.cpp:45
namespace ns_init_BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap {
extern uint8_t atexit_BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap;
void* atexit_atonexit(void*);

void* init_BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap(void) {
    return atexit_atonexit(&atexit_BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap);
}
}   // namespace ns_init_BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap

// @f4 0x1429d4fc0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSSceneActionDialogue {
extern float DEG_1_BGSSceneActionDialogue;
extern float real_41700000;
extern float DEG_15_BGSSceneActionDialogue;

void init_DEG_15_BGSSceneActionDialogue()
{
	DEG_15_BGSSceneActionDialogue = real_41700000 * DEG_1_BGSSceneActionDialogue;
}
}   // namespace ns_init_DEG_15_BGSSceneActionDialogue

// @f4 0x1429d4fe0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BGSSceneActionDialogue;
extern float DEG_1_BGSSceneActionDialogue;

void init_DEG_1_BGSSceneActionDialogue()
{
    DEG_1_BGSSceneActionDialogue = DEG_TO_RAD_BGSSceneActionDialogue;
}

// @f4 0x1429d5000  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSSceneActionDialogue {
extern unsigned char EmptyIdentifierSC_BGSSceneActionDialogue[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSceneActionDialogue()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSceneActionDialogue, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSSceneActionDialogue

// @f4 0x1429d5010  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSceneActionDialogue {
extern float fHk2BSScaleSC_BGSSceneActionDialogue;
extern float fBS2HkScaleSC_BGSSceneActionDialogue;

float init_bhkConvert_fBS2HkScaleSC_BGSSceneActionDialogue()
{
    fBS2HkScaleSC_BGSSceneActionDialogue = 1.0f / fHk2BSScaleSC_BGSSceneActionDialogue;
    return 1.0f / fHk2BSScaleSC_BGSSceneActionDialogue;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSceneActionDialogue

// @f4 0x1429d5030  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionDialogue {
extern float DEG_15_BGSSceneActionDialogue;
extern float fMaxAngleToConsiderForwardC_BGSSceneActionDialogue;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionDialogue()
{
    fMaxAngleToConsiderForwardC_BGSSceneActionDialogue = DEG_15_BGSSceneActionDialogue;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionDialogue

// @f4 0x1429d5050  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_BGSSceneActionDialogue;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionDialogue;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionDialogue()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionDialogue = DEG_15_BGSSceneActionDialogue;
}

// @f4 0x1429d5070  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSSceneActionDialogue {
extern float DEG_1_BGSSceneActionDialogue;
extern float fSmallAngleS_BGSSceneActionDialogue;

void init_Movement_Constants_fSmallAngleS_BGSSceneActionDialogue()
{
    fSmallAngleS_BGSSceneActionDialogue = DEG_1_BGSSceneActionDialogue;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSSceneActionDialogue

// @f4 0x1429d5090  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionDialogue {
extern float DEG_1_BGSSceneActionDialogue;
extern float fSmallAngleSpeedS_BGSSceneActionDialogue;

void init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionDialogue()
{
    fSmallAngleSpeedS_BGSSceneActionDialogue = DEG_1_BGSSceneActionDialogue;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionDialogue

// @f4 0x1429d50b0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSceneActionDialogue {
extern float fBS2HkScaleSC_BGSSceneActionDialogue;
extern float vBS2HkScaleSC_BGSSceneActionDialogue;
extern float vBS2HkScaleSC_m128_f32_1_BGSSceneActionDialogue;
extern float vBS2HkScaleSC_m128_f32_2_BGSSceneActionDialogue;

void init_bhkConvert_vBS2HkScaleSC_BGSSceneActionDialogue()
{
	vBS2HkScaleSC_BGSSceneActionDialogue = fBS2HkScaleSC_BGSSceneActionDialogue;
	vBS2HkScaleSC_m128_f32_1_BGSSceneActionDialogue = fBS2HkScaleSC_BGSSceneActionDialogue;
	vBS2HkScaleSC_m128_f32_2_BGSSceneActionDialogue = fBS2HkScaleSC_BGSSceneActionDialogue;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSceneActionDialogue

// @f4 0x1429d50e0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_BGSSceneActionDialogue;
extern float vHk2BSScaleSC_BGSSceneActionDialogue;
extern float vHk2BSScaleSC_m128_f32_1_BGSSceneActionDialogue;
extern float vHk2BSScaleSC_m128_f32_2_BGSSceneActionDialogue;

void init_bhkConvert_vHk2BSScaleSC_BGSSceneActionDialogue()
{
	vHk2BSScaleSC_BGSSceneActionDialogue = fHk2BSScaleSC_BGSSceneActionDialogue;
	vHk2BSScaleSC_m128_f32_1_BGSSceneActionDialogue = fHk2BSScaleSC_BGSSceneActionDialogue;
	vHk2BSScaleSC_m128_f32_2_BGSSceneActionDialogue = fHk2BSScaleSC_BGSSceneActionDialogue;
}

// @f4 0x142b6de60
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionDialogue {
// Object whose reference count is kept in the low ten bits of a flags word.
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 0x08

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// One slot of the global table.
struct TableSlot
{
    NiRefObject* object;
    uint64_t data;

    ~TableSlot()
    {
        if (object)
            object->DecRef();
    }
};

extern TableSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// Releases the global table's slots at exit, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionDialogue()
{
    int i = 0x1fffff;
    TableSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --slot;
        slot->~TableSlot();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionDialogue

// @f4 0x142b6dec0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionDialogue {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionDialogue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionDialogue

// @f4 0x142b6ded0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionDialogue {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionDialogue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionDialogue

// @f4 0x142b6dee0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionDialogue {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionDialogue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionDialogue

// @f4 0x142b6def0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionDialogue()
{
}

// @f4 0x142b6df00
namespace ns_atexit_BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_at_8;
void BSTScatterTableBase_dtor_BGSSceneActionDialogue(void *object);

void atexit_BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap() { BSTScatterTableBase_dtor_BGSSceneActionDialogue(&BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_at_8); }
}   // namespace ns_atexit_BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap
