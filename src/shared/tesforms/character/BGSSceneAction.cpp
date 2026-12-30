// Functions of shared/tesforms/character/BGSSceneAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/VtableObject.h"
#include "fields/BGSSceneActionDialogue.h"
#include "types/TESTopic.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSSoundOutput.h"
#include "types/BGSKeyword.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSScene.h"
#include "types/BSInputEnableLayer.h"
#include "shared/BGSSceneAction.h"

// @f4 0x140597410  shared/tesforms/character/BGSSceneAction.cpp:29
namespace ns_BGSSceneAction_CreateAction {
extern __declspec(thread) uint32_t etMemContextS;

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) {
    etMemContextS = context;
  }
  ~ScopedMemoryContext() throw() { etMemContextS = saved; }
  uint32_t saved;
};

void *AllocateDefaultAlignedBytes(unsigned __int64 aSize) throw();


enum SCENE_ACTION_TYPE {
  SCENE_ACTION_DIALOGUE,
  SCENE_ACTION_PACKAGE,
  SCENE_ACTION_TIMER,
  SCENE_ACTION_PLAYER_DIALOGUE,
  SCENE_ACTION_START_SCENE,
  SCENE_ACTION_NPC_RESPONSE_DIALOGUE,
  SCENE_ACTION_RADIO
};

class BGSSceneAction {
public:
  static void *operator new(size_t size) throw() {
    return AllocateDefaultAlignedBytes(size);
  }
  BGSSceneAction() throw()
      : iActorID(0xffffffff), iStartPhase(0), iEndPhase(0), iFlags(0),
        bActive(false), bActionComplete(false), iUniqueID(0) {}
  virtual ~BGSSceneAction() throw();
  static BGSSceneAction *CreateAction(SCENE_ACTION_TYPE aeType);

  unsigned int iActorID;
  unsigned short iStartPhase;
  unsigned short iEndPhase;
  unsigned int iFlags;
  bool bActive : 1;
  bool bActionComplete : 1;
  unsigned int iUniqueID : 30;
};

class BGSSceneActionDialogue : public BGSSceneAction {
public:
  BGSSceneActionDialogue() throw();
  char data[0x78 - 0x20];
};

class BGSSceneActionPackage : public BGSSceneAction {
public:
  BGSSceneActionPackage() throw();
  char data[0x40 - 0x20];
};

class BGSSceneActionTimer : public BGSSceneAction {
public:
  BGSSceneActionTimer() throw();
  char data[0x38 - 0x20];
};

class BGSSceneActionPlayerDialogue : public BGSSceneAction {
public:
  BGSSceneActionPlayerDialogue() throw();
  char data[0xe8 - 0x20];
};

class BGSSceneActionStartScene : public BGSSceneAction {
public:
  BGSSceneActionStartScene() throw();
  char data[0x48 - 0x20];
};

class BGSSceneActionConversationBase : public BGSSceneAction {
public:
  BGSSceneActionConversationBase() throw();
  char data[0x90 - 0x20];
};

class BGSSceneActionNPCResponseDialogue : public BGSSceneActionConversationBase {
public:
  virtual ~BGSSceneActionNPCResponseDialogue() throw();
};

class BGSSceneActionRadio : public BGSSceneAction {
public:
  BGSSceneActionRadio() throw()
      : pTopic(0), pSound(0), pOutputModel(0), pSubtypeKeyword(0),
        pTopicSound(0), fSoundDuration(-1.0f), uiSoundID(0xffffffff),
        bSoundDone(false), pCurrentTopic(0), fFailTimer(0.0f) {}
  virtual ~BGSSceneActionRadio() throw();
  TESTopic *pTopic;
  BGSSoundDescriptorForm *pSound;
  BGSSoundOutput *pOutputModel;
  BGSKeyword *pSubtypeKeyword;
  BGSSoundDescriptorForm *pTopicSound;
  float fSoundDuration;
  unsigned int uiSoundID;
  bool bSoundDone;
  TESTopic *pCurrentTopic;
  float fFailTimer;
};

// src: PC_PDB_2019 0x140597410
BGSSceneAction *BGSSceneAction::CreateAction(SCENE_ACTION_TYPE aeType) {
  ScopedMemoryContext context(107);
  BGSSceneAction *paction = 0;
  switch (aeType) {
  case SCENE_ACTION_DIALOGUE:
    paction = new BGSSceneActionDialogue;
    break;
  case SCENE_ACTION_PACKAGE:
    paction = new BGSSceneActionPackage;
    break;
  case SCENE_ACTION_TIMER:
    paction = new BGSSceneActionTimer;
    break;
  case SCENE_ACTION_PLAYER_DIALOGUE:
    paction = new BGSSceneActionPlayerDialogue;
    break;
  case SCENE_ACTION_START_SCENE:
    paction = new BGSSceneActionStartScene;
    break;
  case SCENE_ACTION_NPC_RESPONSE_DIALOGUE:
    paction = new BGSSceneActionNPCResponseDialogue;
    break;
  case SCENE_ACTION_RADIO:
    paction = new BGSSceneActionRadio;
    break;
  }
  return paction;
}
}   // namespace ns_BGSSceneAction_CreateAction

// @f4 0x1405975e0  shared/tesforms/character/BGSSceneAction.cpp:66
namespace ns_BGSSceneAction_Load {
enum ChunkID
{
    CHUNK_ENAM = 0x4D414E45,
    CHUNK_ALID = 0x44494C41,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_NAM0 = 0x304D414E,
    CHUNK_INAM = 0x4D414E49,
    CHUNK_SNAM = 0x4D414E53,
};

class TESFile
{
public:
    bool NextChunk();
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool GetChunkData(void* buffer, uint32_t size);              // reads the current chunk
};

// src: RTTI (BGSSceneAction); field names reasoned from the chunks
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);                             // slot 1

    uint32_t m_actorID;         // 08 ALID
    uint16_t m_startPhase;      // 0c SNAM
    uint16_t m_endPhase;        // 0e ENAM
    uint32_t m_flags;           // 10 FNAM
    uint32_t pad14;             // 14
    uint32_t m_index : 30;      // 18 INAM
    uint32_t m_status : 2;      // 18
};

// src: RTTI (vtable slot 1 of BGSSceneAction)
bool BGSSceneAction::Load(TESFile* apFile)
{
    bool result = true;
    bool done = false;
    while (!done && result) {
        apFile->NextChunk();
        switch (apFile->GetTESChunk()) {
        case CHUNK_ENAM: {
            uint32_t iphase;
            result = apFile->GetChunkData(&iphase, 4);
            m_endPhase = (uint16_t)iphase;
            done = true;
            break;
        }
        case CHUNK_NAM0:
            break;
        case CHUNK_ALID: {
            uint32_t actorID;
            result = apFile->GetChunkData(&actorID, 4);
            m_actorID = actorID;
            break;
        }
        case CHUNK_FNAM:
            apFile->GetChunkData(&m_flags, 4);
            break;
        case CHUNK_INAM: {
            uint32_t iuniqueIDTemp;
            result = apFile->GetChunkData(&iuniqueIDTemp, 4);
            m_index = iuniqueIDTemp;
            break;
        }
        case CHUNK_SNAM: {
            uint32_t iphase;
            result = apFile->GetChunkData(&iphase, 4);
            m_startPhase = (uint16_t)iphase;
            break;
        }
        default:
            result = false;
            break;
        }
    }
    return result;
}
}   // namespace ns_BGSSceneAction_Load

// @f4 0x140597710  shared/tesforms/character/BGSSceneAction.cpp:135
struct IndexedHandle
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t index;
};

struct OwnerWithTable
{
    uint8_t unk00[0xa8];
    void* table;
};

void* TESQuest_GetAlias_uint(void* table, uint32_t index);

void BGSSceneAction_InitItem(IndexedHandle* handle, OwnerWithTable* owner)
{
    uint32_t index = handle->index;
    void* entry = TESQuest_GetAlias_uint(owner->table, index);
    uint32_t result = (entry != 0) ? index : 0xffffffff;
    handle->index = result;
}

// @f4 0x140597750  shared/tesforms/character/BGSSceneAction.cpp:156
namespace ns_BGSSceneAction_ClearData {
// BGSSceneAction virtual function slot 4.  src: RTTI (class key and vtable).
// Sets the action state word to zero.
class BGSSceneAction {
public:
    void ClearData();

    uintptr_t unk00;
    uintptr_t unk08;
    uint32_t  state;   // offset 0x10
};

void BGSSceneAction::ClearData() {
    state = 0;
}
}   // namespace ns_BGSSceneAction_ClearData

// @f4 0x140597760  shared/tesforms/character/BGSSceneAction.cpp:263
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned short uc;
	unsigned short ue;
	unsigned int u10;
};


void BGSSceneAction_Copy(BGSSceneAction* apThis, Arg1* apArg1)
{
	apThis->iActorID = apArg1->u8;
	apThis->iStartPhase = (unsigned short)apArg1->uc;
	apThis->iEndPhase = (unsigned short)apArg1->ue;
	unsigned int u102 = apArg1->u10;
	apThis->iFlags = u102;
}

// @f4 0x140597790  shared/tesforms/character/BGSSceneAction.cpp:257
namespace ns_BGSSceneAction_QIsLooping {
class BGSSceneAction;

bool BGSSceneAction_QIsLooping(const BGSSceneAction*)
{
    return false;
}
}   // namespace ns_BGSSceneAction_QIsLooping

// @f4 0x1405977a0  shared/tesforms/character/BGSSceneAction.cpp:251
namespace ns_BGSSceneAction_QFaceHeadTrackTarget {
class BGSSceneAction;

bool BGSSceneAction_QFaceHeadTrackTarget(const BGSSceneAction*)
{
    return true;
}
}   // namespace ns_BGSSceneAction_QFaceHeadTrackTarget

// @f4 0x1405977b0  shared/tesforms/character/BGSSceneAction.cpp:230
namespace ns_BGSSceneAction_IsPackageActive {
class BGSSceneAction;

bool BGSSceneAction_IsPackageActive(const BGSSceneAction*)
{
    return false;
}
}   // namespace ns_BGSSceneAction_IsPackageActive

// @f4 0x1405977c0  shared/tesforms/character/BGSSceneAction.cpp:201
struct Obj {
    uint8_t unk00[0x14];
    uint8_t bit0 : 1;
    uint8_t bit1 : 1;
};

extern void BGSLoadGameBuffer_LoadDataEndian(void* a3, uint8_t* out, uint32_t a, uint32_t b);

// src: reasoned from disassembly
void BGSSceneAction_LoadGame(Obj* obj, int unused, void* apLoadGameBuffer) {
    uint8_t v;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &v, 1, 1);
    obj->bit0 = v;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &v, 1, 1);
    obj->bit1 = v;
}

// @f4 0x140597830  shared/tesforms/character/BGSSceneAction.cpp:212
namespace ns_BGSSceneAction_SaveGame {
// src: PC_PDB_2019 0x140597830 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, bases, slots, layouts, the save helpers' layering)


// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for bool 0x140006c00, SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};


// src: PDB 1.10.155 (the virtual destructor, slots 1 to 11, SaveGame in slot 12, members and bit fields; the size,
// 0x20)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void unknownVirtual008();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual void QIsLooping();
    virtual void QFaceHeadTrackTarget();
    virtual void GetActionType();
    virtual void QActionCanEnd();
    virtual void IsPackageActive();
    virtual void LoadGame(BGSScene* apScene, BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    uint8_t unknown008[0xC];
    bool bActive : 1;
    bool bActionComplete : 1;
    uint8_t unknown015[0xB];
};

// Saves whether the action is active, then whether it is complete. The metadata argument is unused by these writes and
// the game's code shows no value for it: written 0.
void BGSSceneAction::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    bool btemp = bActive;
    apSaveGameBuffer->SaveData(&btemp, sizeof(btemp), 0);
    btemp = bActionComplete;
    apSaveGameBuffer->SaveData(&btemp, sizeof(btemp), 0);
}
}   // namespace ns_BGSSceneAction_SaveGame

// @f4 0x1405978d0  shared/tesforms/character/BGSSceneAction.cpp:222
// BGSSceneAction virtual slot 13: clears two flag bits. // src: RTTI (owner in pack.json)

void BGSSceneAction_Revert(void* self)
{
    *(unsigned char*)((char*)self + 0x14) &= 0xfc;
}

// @f4 0x1405978e0  shared/tesforms/character/BGSSceneAction.cpp:236
namespace ns_BGSSceneAction_InitLoadGame {
// src: RTTI .?AVBGSSceneAction@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSSceneAction {
public:
    virtual bool BGSSceneAction_QIsLooping();  // vtable slot 6
    virtual bool BGSSceneAction_QFaceHeadTrackTarget();  // vtable slot 7
    virtual bool BGSSceneAction_IsPackageActive();  // vtable slot 10
    virtual void InitLoadGame();  // vtable slot 14
    virtual void CleanUpActionActor();  // vtable slot 20
    virtual void UpdateAction();  // vtable slot 21
};

// Does nothing in this class.
void BGSSceneAction::InitLoadGame()
{
}
}   // namespace ns_BGSSceneAction_InitLoadGame

// @f4 0x1405978f0  shared/tesforms/character/BGSSceneAction.cpp:189
namespace ns_BGSSceneAction_ResetActionData {
class BGSSceneAction;

class BGSSceneAction
{

public:
	virtual void V0();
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
	virtual void Revert();
	virtual void InitLoadGame();
	virtual void ResetActionData();
	virtual void SetInput();
	virtual void GetActionPercentDone();
	virtual void StartAction();
	virtual void EndAction();
	virtual void CleanUpActionActor();
	char pad08[0xc];
	unsigned char u14;
};

void BGSSceneAction_ResetActionData(BGSSceneAction* apThis)
{
	apThis->u14 = apThis->u14 & 0xfc;
	apThis->CleanUpActionActor();
}
}   // namespace ns_BGSSceneAction_ResetActionData

// @f4 0x140597910  shared/tesforms/character/BGSSceneAction.cpp:179
// Two sixteen-bit bounds held inside a larger block; the fields ahead of them are not read here.
struct Bounds
{
    uint8_t earlier[0x0c];
    uint16_t lowest;
    uint16_t highest;
};

// BGSSceneAction_GetInPhaseRange  // src: unknown
//
// Whether a value lies between the two bounds, counting both ends. A value below the lower bound
// answers no without looking at the upper one.
bool BGSSceneAction_GetInPhaseRange(const Bounds* bounds, unsigned int value)
{
    bool inside = false;

    if (value >= bounds->lowest && value <= bounds->highest)
        inside = true;
    return inside;
}

// @f4 0x140597940  shared/tesforms/character/BGSSceneAction.cpp:164
// BGSSceneAction virtual slot 18: sets a flag bit. // src: RTTI (owner in pack.json)

void BGSSceneAction_StartAction(void* self)
{
    *(unsigned char*)((char*)self + 0x14) |= 1;
}

// @f4 0x140597950  shared/tesforms/character/BGSSceneAction.cpp:170
namespace ns_BGSSceneAction_EndAction {
// Updates the action's flags: clears bit 0, and sets bit 1 unless the virtual at +0x30 says otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSceneAction); virtual slots and the flags field are named by their offset
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void unknownVirtual008();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual bool QIsLooping();

    void EndAction();

    unsigned char unknown008[0xC];
    uint8_t unknown014;   // 014
};

void BGSSceneAction::EndAction()
{
    unknown014 &= ~1;
    if (!QIsLooping())
        unknown014 |= 2;
}
}   // namespace ns_BGSSceneAction_EndAction

// @f4 0x140597980  shared/tesforms/character/BGSSceneAction.cpp:241
namespace ns_BGSSceneAction_CleanUpActionActor {
// src: RTTI .?AVBGSSceneAction@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSSceneAction {
public:
    virtual bool BGSSceneAction_QIsLooping();  // vtable slot 6
    virtual bool BGSSceneAction_QFaceHeadTrackTarget();  // vtable slot 7
    virtual bool BGSSceneAction_IsPackageActive();  // vtable slot 10
    virtual void InitLoadGame();  // vtable slot 14
    virtual void CleanUpActionActor();  // vtable slot 20
    virtual void UpdateAction();  // vtable slot 21
};

// Does nothing in this class.
void BGSSceneAction::CleanUpActionActor()
{
}
}   // namespace ns_BGSSceneAction_CleanUpActionActor

// @f4 0x140597990  shared/tesforms/character/BGSSceneAction.cpp:244
namespace ns_BGSSceneAction_UpdateAction {
// src: RTTI .?AVBGSSceneAction@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSSceneAction {
public:
    virtual bool BGSSceneAction_QIsLooping();  // vtable slot 6
    virtual bool BGSSceneAction_QFaceHeadTrackTarget();  // vtable slot 7
    virtual bool BGSSceneAction_IsPackageActive();  // vtable slot 10
    virtual void InitLoadGame();  // vtable slot 14
    virtual void CleanUpActionActor();  // vtable slot 20
    virtual void UpdateAction();  // vtable slot 21
};

// Does nothing in this class.
void BGSSceneAction::UpdateAction()
{
}
}   // namespace ns_BGSSceneAction_UpdateAction

// @f4 0x1405979a0  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSSceneAction_lambda_38999ae0_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x1405979d0  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSSceneAction_lambda_38999ae0_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140597a10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSceneAction_lambda_8aa6c39b_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSSceneAction_lambda_8aa6c39b_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSSceneAction_lambda_8aa6c39b_operator_call

// @f4 0x140597a90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSceneAction_lambda_c1d7e9cd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneAction_lambda_c1d7e9cd_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSSceneAction_lambda_c1d7e9cd_operator_call

// @f4 0x140597b20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneAction_lambda_45f1d5bf_operator_call {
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

bool BGSSceneAction_lambda_45f1d5bf_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSSceneAction_lambda_45f1d5bf_operator_call

// @f4 0x140597b70  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneAction_lambda_45f1d5bf_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140597bf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneAction_lambda_933c79b9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSSceneAction_lambda_933c79b9_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSceneAction_lambda_933c79b9_operator_call

// @f4 0x140597c10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneAction_lambda_933c79b9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSSceneAction_lambda_933c79b9_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSceneAction_lambda_933c79b9_helper_func_cdecl

// @f4 0x140597c40  bscore/BSTScatterTable.h:606
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}

// @f4 0x140597d10  shared/tesforms/character/BGSSceneActionDialogue.h:57
namespace ns_BGSSceneActionDialogue_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// Array of pointers built from its two out-of-line base constructors.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    PointerArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// Base of every scene action.  src: RTTI
class BGSSceneAction {
public:
    virtual void* DeleteThis(uint32_t flags);

    BGSSceneAction() : iActorID(0xFFFFFFFF), unk0C(0), iFlags(0) {
        unk14a = 0;
        unk14b = 0;
        unk18a = 0;
    }

    uint32_t iActorID;     // +0x08
    uint32_t unk0C;  // +0x0C
    uint32_t iFlags;    // +0x10
    uint8_t unk14a : 1;  // +0x14
    uint8_t unk14b : 1;
    uint8_t unk14c : 6;
    uint32_t unk18a : 30;  // +0x18
    uint32_t unk18b : 2;
};

// Dialogue scene action.  src: RTTI
class BGSSceneActionDialogue : public BGSSceneAction {
public:
    BGSSceneActionDialogue();

    TESTopic* pTopic;               // +0x20
    float fMaxLoopTime;          // +0x28
    float fMinLoopTime;          // +0x2C
    PointerArray unk30;   // +0x30
    uint32_t fCurrentLoopTimer;     // +0x48
    BGSKeyword* pAnimFaceArchType;
    BGSKeyword* pSubtypeKeyword;
    BGSSoundOutput* pOutputModel;
    BSInputEnableLayer* pInputLayer_pPtr;
    void* unk70;
};

BGSSceneActionDialogue::BGSSceneActionDialogue()
    : pTopic(0), fMaxLoopTime(10.0f), fMinLoopTime(1.0f), fCurrentLoopTimer(0), pAnimFaceArchType(0), pSubtypeKeyword(0), pOutputModel(0), pInputLayer_pPtr(0), unk70(0) {
}
}   // namespace ns_BGSSceneActionDialogue_ctor

// @f4 0x140597da0  shared/tesforms/character/BGSSceneActionNPCResponseDialogue.h:23
extern char BGSSceneActionNPCResponseDialogue_vftable;

void BGSSceneActionConversationBase_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* BGSSceneActionNPCResponseDialogue_ctor(VtableObject* object)
{
    BGSSceneActionConversationBase_ctor(object);
    object->vtable = &BGSSceneActionNPCResponseDialogue_vftable;
    return object;
}

// @f4 0x140597e90  shared/tesforms/character/BGSSceneActionDialogue.h:60
// src: PC_PDB_2019 0x140597e90 (declaration types; members are read and written at byte offsets)

extern uint32_t BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_uiSize;
extern uint32_t BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_uiFree;
extern uint64_t BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_pTerminator;
extern uint64_t BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_pTable;
extern uint8_t BGSSceneAction_vftable[];
extern uint8_t BGSSceneActionDialogue_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
extern uint8_t* imp_memcpy_s;
uint32_t BSInputEnableLayer_DecRef(uint8_t*);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void BSCRC32_GenerateCRC_uint64(uint8_t*, uint64_t, uint32_t);
void BSTArrayBase_dtor(uint8_t*);
void BSTArrayHeapAllocator_Deallocate(uint8_t*);
void BSTArrayHeapAllocator_dtor(uint8_t*);

void BGSSceneActionDialogue_dtor(uint8_t* self)
{
    uint32_t h8;
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t t0;
    uint32_t t1;
    uint32_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    uint64_t t6;
    uint32_t decRef;
    uint64_t t8;
    uint32_t decRef2;
    *(uint64_t*)(self) = (uint64_t)BGSSceneActionDialogue_vftable;
    BSCRC32_GenerateCRC_uint64((uint8_t*)&h8, (uint64_t)self, 0);
    t0 = BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_pTable;
    if ((t0 != (uint64_t)0)) {
        t1 = BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_uiSize;
        t2 = h8;
        if ((*(uint64_t*)(((uint8_t*)(uint8_t*)t0 + (((uint64_t)(t1 - 1) & (uint64_t)t2) + (((uint64_t)(t1 - 1) & (uint64_t)t2) * (uint64_t)2)) * 8) + 0x10) != (uint64_t)0)) {
            v0 = 0;
            v1 = (t0 + ((((uint64_t)(t1 - 1) & (uint64_t)t2) + (((uint64_t)(t1 - 1) & (uint64_t)t2) * (uint64_t)2)) * (uint64_t)8));
            t3 = BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_pTerminator;
            do {
                t4 = *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10);
                if ((*(uint64_t*)((uint8_t*)(uint8_t*)v1) == (uint64_t)self)) {
                    t5 = *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10);
                    if ((t5 == t3)) {
                        if ((v0 != (uint64_t)0)) {
                            *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x10) = t3;
                            v2 = v0;
                        } else {
                            v2 = (uint64_t)0;
                        }
                        *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint64_t)0;
                    } else {
                        *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint64_t)0;
                        ((void (*)(uint64_t, uint32_t, uint64_t, uint32_t))imp_memcpy_s)(v1, 0x18, t5, 0x18);
                        *(uint64_t*)((uint8_t*)(uint8_t*)t5 + 0x10) = (uint64_t)0;
                    }
                    BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_uiFree = (BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap_uiFree + 1);
                    t6 = *(uint64_t *)&((fields::BGSSceneActionDialogue *)self)->pInputLayer_pPtr;
                    if ((t6 != (uint64_t)0)) {
                        decRef = BSInputEnableLayer_DecRef((uint8_t*)t6);
                        if ((decRef == 0)) {
                            if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
                                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
                            }
                            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t6, false);
                        }
                        v3 = t6;
                    } else {
                        v3 = (uint64_t)0;
                    }
                    if ((*(uint64_t *)&((fields::BGSSceneActionDialogue *)self)->iHeadTrackTargetA_pBuffer != (uint64_t)0)) {
                        BSTArrayHeapAllocator_Deallocate((self + 0x30));
                        ((fields::BGSSceneActionDialogue *)self)->iHeadTrackTargetA_iSize = 0;
                    }
                    BSTArrayBase_dtor((self + 0x40));
                    BSTArrayHeapAllocator_dtor((self + 0x30));
                    *(uint64_t*)(self) = (uint64_t)BGSSceneAction_vftable;
                    return;
                }
                v0 = v1;
                v1 = t4;
            } while ((v1 != t3));
            v4 = v0;
            v5 = t3;
        } else {
            v4 = (((uint64_t)(t1 - 1) & (uint64_t)t2) + (((uint64_t)(t1 - 1) & (uint64_t)t2) * (uint64_t)2));
            v5 = t0;
        }
        v6 = v5;
    } else {
        v6 = (uint64_t)0;
    }
    t8 = *(uint64_t *)&((fields::BGSSceneActionDialogue *)self)->pInputLayer_pPtr;
    if ((t8 != (uint64_t)0)) {
        decRef2 = BSInputEnableLayer_DecRef((uint8_t*)t8);
        if ((decRef2 == 0)) {
            if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t8, false);
        }
        v7 = t8;
    } else {
        v7 = (uint64_t)0;
    }
    if ((*(uint64_t *)&((fields::BGSSceneActionDialogue *)self)->iHeadTrackTargetA_pBuffer != (uint64_t)0)) {
        BSTArrayHeapAllocator_Deallocate((self + 0x30));
        ((fields::BGSSceneActionDialogue *)self)->iHeadTrackTargetA_iSize = 0;
    }
    BSTArrayBase_dtor((self + 0x40));
    BSTArrayHeapAllocator_dtor((self + 0x30));
    *(uint64_t*)(self) = (uint64_t)BGSSceneAction_vftable;
}

// @f4 0x140597fc0
namespace ns_BGSSceneActionNPCResponseDialogue_dtor {
extern "C" void* BGSSceneAction_vftable[];
extern "C" void BSTArrayBase_dtor(void* p);
extern "C" void BSTArrayHeapAllocator_dtor(void* p);

struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t pad14;

    void Clear() {
        if (alloc.data) {
            alloc.Deallocate();
            base.size = 0;
        }
    }
};

struct ExtraObj {
    void* vtbl;
    uint64_t pad08[12];
    Arr arr;

    // Releases array storage and restores the base vtable.
    // src: reasoned name
    ~ExtraObj();
};

ExtraObj::~ExtraObj() {
    arr.Clear();
    BSTArrayBase_dtor(&arr.base);
    BSTArrayHeapAllocator_dtor(&arr.alloc);
    vtbl = BGSSceneAction_vftable;
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_dtor

// @f4 0x140598010
namespace ns_BGSSceneActionPackage_dtor {
extern "C" void* BGSSceneAction_vftable[];
extern "C" void BSTArrayBase_dtor(void* p);
extern "C" void BSTArrayHeapAllocator_dtor(void* p);

struct _140598010_Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t pad14;

    void Clear() {
        if (alloc.data) {
            alloc.Deallocate();
            base.size = 0;
        }
    }
};

struct _140598010_ExtraObj {
    void* vtbl;
    uint64_t pad08[4];
    _140598010_Arr arr;

    // Releases array storage and restores the base vtable.
    // src: reasoned name
    ~_140598010_ExtraObj();
};

_140598010_ExtraObj::~_140598010_ExtraObj() {
    arr.Clear();
    BSTArrayBase_dtor(&arr.base);
    BSTArrayHeapAllocator_dtor(&arr.alloc);
    vtbl = BGSSceneAction_vftable;
}
}   // namespace ns_BGSSceneActionPackage_dtor

// @f4 0x140598080
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSceneActionDialogue {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct LinkedObject
{
    void* dispatchTable;
    void* owner;
    void* link;

    LinkedObject* BSTScatterTableEntry_scalar_deleting_dtor_BGSSceneActionDialogue(uint32_t deleteFlags);
};

LinkedObject* LinkedObject::BSTScatterTableEntry_scalar_deleting_dtor_BGSSceneActionDialogue(uint32_t deleteFlags)
{
    link = 0;
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSceneActionDialogue

// @f4 0x1405980d0
namespace ns_BGSSceneActionDialogue_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSSceneActionDialogue_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSSceneActionDialogue_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSSceneActionDialogue_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSSceneActionDialogue_scalar_deleting_dtor

// @f4 0x140598130
namespace ns_BGSSceneActionNPCResponseDialogue_scalar_deleting_dtor {
// Unnamed engine helpers called by this routine.
extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSTArrayHeapAllocator_dtor(void*);
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, int);

// Engine globals: the base-class vtable and the scene-action registration lists.
extern "C" {
extern void* BGSSceneAction_vftable;   // src: RTTI, BGSSceneAction vtable
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct BGSSceneActionNPCResponseDialogue {
    void* vtable;                       // +0x00
    uint8_t reserved[0x60];             // +0x08
    BSTArrayHeapAllocator items;        // +0x68
    uint32_t count;                     // +0x78
};

void* BGSSceneActionNPCResponseDialogue_scalar_deleting_dtor(BGSSceneActionNPCResponseDialogue* self, uint32_t flags) {
    if (self->items.data) {
        self->items.Deallocate();
        self->count = 0;
    }
    BSTArrayBase_dtor(&self->count);
    BSTArrayHeapAllocator_dtor(&self->items);
    self->vtable = &BGSSceneAction_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_scalar_deleting_dtor

// @f4 0x1405981c0
namespace ns_BGSSceneActionPackage_scalar_deleting_dtor {
struct BGSSceneActionPackage;

struct BGSSceneActionPackage
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    void* PackagesA_pBuffer; // +0x28
    uint8_t pad30[0x8];
    int PackagesA_iSize; // +0x38
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BGSSceneAction_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, BGSSceneActionPackage*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

BGSSceneActionPackage* BGSSceneActionPackage_scalar_deleting_dtor(BGSSceneActionPackage* apArg1, int apArg2)
{
    if (apArg1->PackagesA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->PackagesA_pBuffer, apArg2);
        apArg1->PackagesA_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->PackagesA_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->PackagesA_pBuffer);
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
}   // namespace ns_BGSSceneActionPackage_scalar_deleting_dtor

// @f4 0x140598250
namespace ns_BGSSceneActionRadio_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSSceneAction_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSSceneActionRadio_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSSceneAction_vftable;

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
}   // namespace ns_BGSSceneActionRadio_scalar_deleting_dtor

// @f4 0x1405982d0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSSceneActionDialogue {
struct UnkTable_1405982d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1405982d0
{
    uint64_t unk00;
    UnkTable_1405982d0 table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSSceneActionDialogue(UnkTable_1405982d0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSSceneActionDialogue(UnkOwner_1405982d0* owner, uint64_t* aKey)
{
    UnkTable_1405982d0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSSceneActionDialogue(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSSceneActionDialogue

// @f4 0x140598320  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSSceneActionDialogue {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSSceneActionDialogue(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSSceneActionDialogue(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSceneActionDialogue(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSSceneActionDialogue

// @f4 0x140598340  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSSceneActionDialogue {
struct HashMap_140598340
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSSceneActionDialogue(HashMap_140598340* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSSceneActionDialogue(HashMap_140598340* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSSceneActionDialogue(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSSceneActionDialogue

// @f4 0x1429d4eb0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneAction;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneAction(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneAction);
}

// @f4 0x1429d4ec0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneAction {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneAction;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneAction(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneAction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneAction

// @f4 0x1429d4ed0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSSceneAction[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSceneAction()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSceneAction, 0);
}

// @f4 0x142b6de40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneAction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneAction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneAction

// @f4 0x142b6de50
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneAction()
{
}
