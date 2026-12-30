// Functions of game/ai/combat/CombatBehaviorSearch in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <cstdint>
#include "BSTArray.h"
#include <stdint.h>
#include "shared/AStarNode.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "shared/BehaviorThread.h"
#include "shared/Blob.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyCovered.h"
#include "shared/CombatPathingSearchPolicyDistract.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/CombatPathingSearchPolicyTunnel.h"
#include "shared/CombatPathingSearchPolicyWithdraw.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/IPathBuilderFactoryBase.h"
#include "shared/OpNot.h"
#include "shared/BSPathingRequest.h"
#include "shared/CombatObjectBase.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/BehaviorFrame.h"
#include "shared/BehaviorFrames.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/CombatBehaviorContextSearch.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatPathingGoalPolicySearch.h"
#include "types/CombatPathingGoalPolicyInvestigateLocation.h"
#include "enums/BSCRC32.h"

// @f4 0x1411b6760  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_SaveGame {
void CombatObjectT_Save_CombatObject(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_SaveGame(void* apUnused, char* apThread, void* apSaveGameBuffer)
{
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThread) + *reinterpret_cast<unsigned int*>(apThread + 0x120)));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_SaveGame

// @f4 0x1411b6780  game/ai/combat/CombatBehaviorTreeNode.inl:59
struct Context;
struct Arg;

void CombatBehaviorSearchInvestigateDoor_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorSearchInvestigateDoor(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorSearchInvestigateDoor_SaveGame(blob->base + blob->offset, arg);
}

// @f4 0x1411b67a0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorSearchInvestigateFromCover {
// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)

// class key unknown (no RTTI)
class CombatBehaviorIdle {
public:
    // CombatBehaviorIdle::SaveGame  // src: modding community (Buffout 4 PDB)
    void SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save_CombatObject(BGSSaveGameBuffer* buffer, CombatObject* object);
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorSearchInvestigateFromCover {
public:
    CombatBehaviorIdle combatBehaviorIdle00;
    CombatObject* combatObject08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorSearchInvestigateFromCover's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>::SaveGame(CombatBehaviorThread* apThread, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatBehaviorSearchInvestigateFromCover* object = apThread->GetObject<CombatBehaviorSearchInvestigateFromCover>();
    object->combatBehaviorIdle00.SaveGame(apSaveGameBuffer);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_CombatObject(apSaveGameBuffer, object->combatObject08);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorSearchInvestigateFromCover

// @f4 0x1411b67e0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_SaveGame {
struct Context;
struct Arg;

void CombatBehaviorSearchLocation_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_SaveGame(Context* context, Blob* apThread, Arg* apSaveGameBuffer)
{
    CombatBehaviorSearchLocation_SaveGame(apThread->base + apThread->offset, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_SaveGame

// @f4 0x1411b6800  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_SaveGame {
struct SaveContext;
struct SaveStream;
struct SavedObject;

struct SavedObjectRecord
{
    SavedObject* object;
    SavedObject* parent;
    SavedObject* owner;
    SavedObject* target;
    SavedObject* attachment;
    float angle;
};

struct SaveRecordLocation
{
    uint32_t offset;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;

    const SavedObjectRecord& Record() const
    {
        const SaveRecordLocation& location =
            *reinterpret_cast<const SaveRecordLocation*>(reinterpret_cast<const uint8_t*>(this) + 0x120);
        return *reinterpret_cast<const SavedObjectRecord*>(Stack_pBuffer + location.offset);
    }
};

void CombatObjectT_Save_CombatObject(SaveStream* stream, SavedObject* object);
void AITimer_SaveGame(const float* angle, SaveStream* stream);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_SaveGame(SaveContext* context, const CombatBehaviorThread& apThread, SaveStream* apSaveGameBuffer)
{
    const SavedObjectRecord& record = apThread.Record();
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, record.object);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, record.parent);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, record.owner);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, record.target);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, record.attachment);
    AITimer_SaveGame(&record.angle, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_SaveGame

// @f4 0x1411b6870  game/ai/combat/CombatBehaviorTreeNode.inl:59
void CombatObjectT_Save_CombatObject(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_SaveGame(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save_CombatObject(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}

// @f4 0x1411b6890  game/ai/combat/CombatPath.inl:175
namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyInvestigateLocation {
struct CombatPathingRequest {
    virtual void* DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, CombatPathingRequest** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    CombatPathingRequest* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_SaveGame_CombatPathingGoalPolicyInvestigateLocation(Holder* holder)
{
    Handler stream;
    PathingStreamSaveGame_ctor(&stream);
    CombatPathingRequest* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->uiRefCount);
    stream.vtable->invoke(&stream, &reference);
    CombatPathingRequest* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->uiRefCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&stream);
}
}   // namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411b68f0  game/ai/combat/CombatPath.inl:175
namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicySearch {
struct CombatPathingRequest {
    virtual void* DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, CombatPathingRequest** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    CombatPathingRequest* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_SaveGame_CombatPathingGoalPolicySearch(Holder* holder)
{
    Handler stream;
    PathingStreamSaveGame_ctor(&stream);
    CombatPathingRequest* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->uiRefCount);
    stream.vtable->invoke(&stream, &reference);
    CombatPathingRequest* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->uiRefCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&stream);
}
}   // namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicySearch

// @f4 0x1411b6950  game/ai/combat/CombatPath.inl:175
namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicySearchWander {
struct CombatPathingRequest {
    virtual void* DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, CombatPathingRequest** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    CombatPathingRequest* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_SaveGame_CombatPathingGoalPolicySearchWander(Holder* holder)
{
    Handler stream;
    PathingStreamSaveGame_ctor(&stream);
    CombatPathingRequest* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->uiRefCount);
    stream.vtable->invoke(&stream, &reference);
    CombatPathingRequest* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->uiRefCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&stream);
}
}   // namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicySearchWander

// @f4 0x1411b6a70  game/ai/combat/CombatPath.inl:196
namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearch {
struct SaveBuffer;
struct SavedRoute;
struct SavedPathingState;

struct CombatPathingRequest
{
    virtual void Destroy(uint32_t flags);
    long uiRefCount;
};

struct PathingObjectPtr
{
    CombatPathingRequest* object;

    void Acquire(CombatPathingRequest* source)
    {
        object = source;
        if (source)
            _InterlockedIncrement(&source->uiRefCount);
    }

    void Release()
    {
        CombatPathingRequest* source = object;
        if (source && _InterlockedDecrement(&source->uiRefCount) == 0)
            source->Destroy(1);
    }
};

struct PathingStream
{
    typedef void (*WriteObject)(PathingStream*, PathingObjectPtr*);
    static const size_t WriteObjectSlot = 0x60 / sizeof(WriteObject);
    const WriteObject* vtable;
    SaveBuffer* buffer;
};

void PathingStreamSaveGame_ctor(PathingStream* stream, SaveBuffer* buffer);
void PathingStreamSaveGame_dtor(PathingStream& stream);
void CombatPathingGoalPolicySearch_SaveGame(SavedRoute* route, SaveBuffer* buffer);
void CombatPathingSearchPolicyStandard_SaveGame(SavedPathingState* state, SaveBuffer* buffer);

struct PathingSaveRecord
{
    static const size_t RouteOffset = 8;
    static const size_t StateOffset = 0x58;
    CombatPathingRequest* object;

    void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearch(SaveBuffer* buffer);
};

void PathingSaveRecord::CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearch(SaveBuffer* apSaveGameBuffer)
{
    {
        PathingStream stream;
        PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
        PathingObjectPtr savedObject;
        savedObject.Acquire(object);
        stream.vtable[PathingStream::WriteObjectSlot](&stream, &savedObject);
        savedObject.Release();
        PathingStreamSaveGame_dtor(stream);
    }

    char* storage = reinterpret_cast<char*>(this);
    CombatPathingGoalPolicySearch_SaveGame(reinterpret_cast<SavedRoute*>(storage + RouteOffset), apSaveGameBuffer);
    return CombatPathingSearchPolicyStandard_SaveGame(reinterpret_cast<SavedPathingState*>(storage + StateOffset), apSaveGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearch

// @f4 0x1411b6b90  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyInvestigateLocation(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorSearch(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyInvestigateLocation(self + 208, arg);
    CombatPathDestinationLocation_SaveGame(self + 304, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}

// @f4 0x1411b6c70  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearch(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathingGoalPolicySearch(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearch(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}

// @f4 0x1411b6d40  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// The reference-counted path data handed out by the path manager.
struct SharedPath
{
    void BSPathingSolution_dtor(); // destructor

    volatile long refCount; // 0x00
};

struct Buffer;

// A stream wrapped around the buffer for the length of the call.
struct Stream
{
    void PathingStreamSaveGame_ctor(Buffer* buffer); // constructor
    void PathingStreamSaveGame_dtor();                         // destructor

    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void DoWriteNumericID();
    virtual void DoWritePathingRequest();
    virtual void Transfer(SharedPath** path); // slot 13

    uint64_t field08;
};

struct PathManager
{
    void CombatPathManager_GetPath(void* owner, SharedPath** path);
};

extern PathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

struct Request
{
    void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearchWander(Buffer* buffer);
};

struct Path
{
    void CombatSharedPathT_CombatCoveredPath_SaveGame(Buffer* buffer);
    void CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathingGoalPolicySearchWander(Buffer* buffer);

    uint8_t           unk00[0xB8];
    uint32_t          state;   // 0xB8
    uint8_t           unkBC[0x14];
    Request request; // 0xD0
};

// Transfers the base path and its request through the buffer, then, for a path in state 8, the shared path
// the path manager holds for it.
void Path::CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathingGoalPolicySearchWander(Buffer* apSaveGameBuffer)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(apSaveGameBuffer);
    request.CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearchWander(apSaveGameBuffer);
    if (state == 8)
    {
        // The stream's constructor has no name to call it by yet, so it is run by address on raw storage.
        uint64_t storage[sizeof(Stream) / sizeof(uint64_t)];
        Stream* stream = reinterpret_cast<Stream*>(storage);
        stream->PathingStreamSaveGame_ctor(apSaveGameBuffer);
        SharedPath* sppath = NULL;
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->CombatPathManager_GetPath(this, &sppath);
        stream->Transfer(&sppath);
        SharedPath* released = sppath;
        if (released && _InterlockedDecrement(&released->refCount) == 0)
        {
            released->BSPathingSolution_dtor();
            MemoryManager_Deallocate(&MemoryManager::GetSingleton(), released, false);
        }
        stream->PathingStreamSaveGame_dtor();
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411b6e10  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatSharedPathT_CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyInvestigateLocation(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyInvestigateLocation(self + 152, arg);
    CombatPathDestinationLocation_SaveGame(self + 248, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}

// @f4 0x1411b6ef0  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatSharedPathT_CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearch(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatSharedPathT_CombatPathingGoalPolicySearch(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearch(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}

// @f4 0x1411b6fc0  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatSharedPathT_CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearchWander(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatSharedPathT_CombatPathingGoalPolicySearchWander(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearchWander(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}

// @f4 0x1411b7090  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyInvestigateLocation(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyInvestigateLocation(self + 120, arg);
    CombatPathDestinationLocation_SaveGame(self + 216, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}

// @f4 0x1411b7160  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearch(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatCoveredPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearch(self + 120, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}

// @f4 0x1411b7230  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearchWander(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatCoveredPath_CombatPathingGoalPolicySearchWander_CombatPathDestinationNone(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearchWander(self + 120, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}

// @f4 0x1411b7300  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyInvestigateLocation(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyInvestigateLocation(self + 64, arg);
    CombatPathDestinationLocation_SaveGame(self + 160, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}

// @f4 0x1411b73d0  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearch(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathingGoalPolicySearch_CombatPathDestinationNone(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearch(self + 64, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}

// @f4 0x1411b74a0  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearchWander(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathingGoalPolicySearchWander_CombatPathDestinationNone(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearchWander(self + 64, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}

// @f4 0x1411b7570  game/ai/combat/combatpathingrequestgeneric.inl:62
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyInvestigateLocation {
// Save-game buffer used by the combat pathing request. // src: PDB 1.10.155
struct BGSSaveGameBuffer {
    void* vtable;              // +0x00
    char* pBuffer;             // +0x08
    unsigned int iBufferSize;  // +0x10
    unsigned int iBufferPosition; // +0x14
};

extern "C" {
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* apSaveGameBuffer, unsigned int auiRequiredSize); // BGSSaveGameBuffer::ExpandBuffer  // src: PDB 1.10.155
void CombatPathingGoalPolicyFindCover_SaveGame(void* apGoalData, BGSSaveGameBuffer* apSaveGameBuffer); // CombatPathingGoalPolicyFindCover::SaveGame  // src: PDB 1.10.155
void CombatPathingRequest_SaveGame(void* apThis, BGSSaveGameBuffer* apSaveGameBuffer); // CombatPathingRequest::SaveGame  // src: PDB 1.10.155
void CombatPathingSearchPolicyStandard_SaveGame(void* apSearchData, BGSSaveGameBuffer* apSaveGameBuffer); // CombatPathingSearchPolicyStandard::SaveGame  // src: PDB 1.10.155
}

// Layout of the combat pathing request used here. // src: PDB 1.10.155
struct CombatPathingRequestGeneric {
    char pad0[0x168];
    void* GoalData;           // +0x168
    char pad1[0x30];
    float fLOSDistance;       // +0x1a0
    char pad2[4];
    void* SearchData;         // +0x1a8
};

struct BufferPosition {
    unsigned int value;
    operator unsigned int() const { return value; }
};

// CombatPathingRequestGeneric<...>::SaveGame  // src: PDB 1.10.155
void __fastcall CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyInvestigateLocation(CombatPathingRequestGeneric* apThis, BGSSaveGameBuffer* apSaveGameBuffer)
{
    CombatPathingRequest_SaveGame(apThis, apSaveGameBuffer);
    CombatPathingGoalPolicyFindCover_SaveGame(&apThis->GoalData, apSaveGameBuffer);
    float fLOSDistance = apThis->fLOSDistance;
    BufferPosition newPosition = { apSaveGameBuffer->iBufferPosition + 4u };
    if (newPosition > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newPosition);
    *(float*)(apSaveGameBuffer->pBuffer + apSaveGameBuffer->iBufferPosition) = fLOSDistance;
    apSaveGameBuffer->iBufferPosition = newPosition;
    CombatPathingSearchPolicyStandard_SaveGame(&apThis->SearchData, apSaveGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411b75f0  game/ai/combat/combatpathingrequestgeneric.inl:62
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicySearch {
struct Object;



struct Object
{
	char pad00[0x168];
	CombatPathingGoalPolicySearch k168;
	CombatPathingSearchPolicyStandard k1b8;
};

void CombatPathingRequest_SaveGame();
void CombatPathingGoalPolicySearch_SaveGame(void*, unsigned __int64);
void CombatPathingSearchPolicyStandard_SaveGame(void*, unsigned __int64);

void CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicySearch(Object* apThis, unsigned __int64 apSaveGameBuffer)
{
	CombatPathingRequest_SaveGame();
	CombatPathingGoalPolicySearch_SaveGame(&apThis->k168, apSaveGameBuffer);
	CombatPathingSearchPolicyStandard_SaveGame(&apThis->k1b8, apSaveGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicySearch

// @f4 0x1411b7630  game/ai/combat/combatpathingrequestgeneric.inl:62
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicySearchWander {
extern "C" void CombatPathingRequest_SaveGame(void* self, void* arg);
extern "C" void CombatPathingGoalPolicySearchWander_SaveGame(void* self, void* arg);
extern "C" void CombatPathingSearchPolicyStandard_SaveGame(void* self, void* arg);

extern "C" void CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicySearchWander(void* self, void* apSaveGameBuffer)
{
    uint8_t* p = static_cast<uint8_t*>(self);
    CombatPathingRequest_SaveGame(self, apSaveGameBuffer);
    CombatPathingGoalPolicySearchWander_SaveGame(p + 0x168, apSaveGameBuffer);
    CombatPathingSearchPolicyStandard_SaveGame(p + 0x198, apSaveGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicySearchWander

// @f4 0x1411b7670  game/ai/combat/CombatBlackboard.inl:623
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextSearch {
struct BGSSaveGameBuffer {
    uint8_t field_00[0x14];
    uint32_t iBufferPosition;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, BGSSaveGameBuffer* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorContextSearch(Owner* owner, BGSSaveGameBuffer* apSaveGameBuffer)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(apSaveGameBuffer, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
        uint32_t start = apSaveGameBuffer->iBufferPosition;
        entry->vtable->write(entry, apSaveGameBuffer, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, apSaveGameBuffer->iBufferPosition - start, mark);
    }
}
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextSearch

// @f4 0x1411b7730  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
};

struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};


class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_e3f70b05(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_e3f70b05(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_e3f70b05(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyInvestigateLocation {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};


template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411b7730
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING) {
        if (!spRequest->CheckSearchCompleted(this)) {
            eState = STATE_FAILED;
        }
        this->pCoverSearch->FinishedSearch();
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1411b7a00  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
};

struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};


class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_e3f70b05(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_e3f70b05(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_e3f70b05(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyInvestigateLocation {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411b7a00
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING) {
        if (!spRequest->CheckSearchCompleted(this)) {
            eState = STATE_FAILED;
        }
        this->pCoverSearch->FinishedSearch();
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard

// @f4 0x1411b7cd0  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};


class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_e3f70b05(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_e3f70b05(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_e3f70b05(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicySearch {
public:
    uint8_t unk00[0x3c];
    NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};


template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411b7cd0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->GoalLocation;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel

// @f4 0x1411b7f80  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};


class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_e3f70b05(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_e3f70b05(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_e3f70b05(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicySearch {
public:
    uint8_t unk00[0x3c];
    NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411b7f80
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->GoalLocation;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard

// @f4 0x1411b8230  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;


struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};


class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_2ebd2f63(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_2ebd2f63(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_2ebd2f63(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicySearchWander {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};



template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411b8230
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel

// @f4 0x1411b83a0  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;


struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};


class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_2ebd2f63(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_2ebd2f63(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_2ebd2f63(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicySearchWander {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};


template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411b83a0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard

// @f4 0x1411b8c20  game/ai/combat/CombatBehaviorSearch.cpp:655
struct CombatPathingGoalPolicyInvestigateLocation_SetData_Ref {
    void* vtable;
    long refCount;
};

struct CombatPathingGoalPolicyInvestigateLocation_SetData_Obj {
    uint64_t unk00;
    CombatPathingGoalPolicyInvestigateLocation_SetData_Ref* ref;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    float unk38;
};

extern "C" void CombatPathingGoalPolicyInvestigateLocation_SetData(CombatPathingGoalPolicyInvestigateLocation_SetData_Obj* self, CombatPathingGoalPolicyInvestigateLocation_SetData_Ref* ref, float value)
{
    CombatPathingGoalPolicyInvestigateLocation_SetData_Ref* old = self->ref;
    if (old != ref) {
        if (ref != nullptr) {
            _InterlockedIncrement(&ref->refCount);
        }
        self->ref = ref;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(old);
                reinterpret_cast<void(*)(CombatPathingGoalPolicyInvestigateLocation_SetData_Ref*)>(vtbl[1])(old);
            }
        }
    }
    self->unk38 = value;
}

// @f4 0x1411b8d40  game/ai/combat/CombatBehaviorSearch.h:77
namespace ns_CombatBehaviorSearchAction_SetSearchPriority {
struct CombatSearchOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct CombatSearchOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    CombatSearchOffsetEntry* entries;
};

struct CombatSearchContext
{
    char unk000[0x128];
    CombatSearchOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) CombatSearchContext* CombatBehaviorController_pCurrentThread;
extern float AITimer_fTimer;


class CombatBehaviorSearchAction : public CombatBehaviorContextSearch
{
public:
    void SetSearchPriority(unsigned int auiPriority);
};

// src: PC_PDB_2019 0x1411b8d40
void CombatBehaviorSearchAction::SetSearchPriority(unsigned int auiPriority)
{
    CombatSearchContext* context = CombatBehaviorController_pCurrentThread;
    CombatSearchOffsetTable* table = context->table;
    uint64_t index = context->index;
    CombatSearchOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (CombatSearchOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    char* entry = table->base + entries[(uint32_t)index].offset;
    *(uint32_t*)(entry + 0x2c) = auiPriority;
    float value = AITimer_fTimer;
    *(uint32_t*)(entry + 0x28) = *(uint32_t*)&value;
}
}   // namespace ns_CombatBehaviorSearchAction_SetSearchPriority

// @f4 0x1411b8db0  game/ai/combat/CombatPathBuilder.h:273
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint16_t unk24;
};

void CombatNavmeshSearchNode_SetUserData(UnkObject* self, uint16_t value) {
    self->unk24 = value;
}

// @f4 0x1411b8dc0  game/ai/combat/CombatBehaviorSearch.cpp:657
uint64_t CombatCoverSearch_SetRequest(uint64_t, uint64_t);
uint64_t CombatPathingGoalPolicyLocation_SetupGoal(uint64_t, uint64_t);

void CombatPathingGoalPolicyInvestigateLocation_Setup(uint64_t self, uint64_t apSearch)
{
    *reinterpret_cast<uint64_t*>(self) = apSearch;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(apSearch + 0x170);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    CombatCoverSearch_SetRequest(value3, value2);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint64_t*>(self + 0x10) = apSearch;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value5 + 0x170);
    CombatPathingGoalPolicyLocation_SetupGoal(self + 0x10, value7);
    return;
}

// @f4 0x1411b8e10  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatBehaviorSearch {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorSearch(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 304, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorSearch

// @f4 0x1411b8e20  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch {
// CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch: passes itself to CombatPathDestinationNone_SetupRequest of its part at +0x140.
// src: reasoned (name unknown)
struct Object;

struct Part {
    uint64_t unk00;  // 00

    void CombatPathDestinationNone_SetupRequest(Object* a_owner);
};

struct Object {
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
    Part part;  // 140

    void CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch();
};

void Object::CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch()
{
    part.CombatPathDestinationNone_SetupRequest(this);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411b8e30  game/ai/combat/CombatPath.h:269
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorSearch_2(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 288, rcx);
}

// @f4 0x1411b8e40  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatBehaviorSearch {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatBehaviorSearch(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 248, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatBehaviorSearch

// @f4 0x1411b8e50  game/ai/combat/CombatPath.h:269
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 264, rcx);
}

// @f4 0x1411b8e60  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 232, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411b8e70  game/ai/combat/CombatPath.h:269
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 216, rcx);
}

// @f4 0x1411b8e80  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 232, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411b8e90  game/ai/combat/CombatPath.h:269
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 200, rcx);
}

// @f4 0x1411b8ea0  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 160, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411b8eb0  game/ai/combat/CombatPath.h:269
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 176, rcx);
}

// @f4 0x1411b8ec0  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 144, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411b8ed0  game/ai/combat/CombatPath.h:302
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatPathingGoalPolicyInvestigateLocation()
{
}

// @f4 0x1411b8ee0  game/ai/combat/CombatPath.h:302
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatPathingGoalPolicySearch()
{
}

// @f4 0x1411b8ef0  game/ai/combat/CombatPath.h:302
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatPathingGoalPolicySearchWander()
{
}

// @f4 0x1411b8f00  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorSearch()
{
}

// @f4 0x1411b8f10  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch()
{
}

// @f4 0x1411b8f20  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorSearch_2()
{
}

// @f4 0x1411b8f30  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatBehaviorSearch()
{
}

// @f4 0x1411b8f40  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch()
{
}

// @f4 0x1411b8f50  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander()
{
}

// @f4 0x1411b8f60  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation()
{
}

// @f4 0x1411b8f70  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch()
{
}

// @f4 0x1411b8f80  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander()
{
}

// @f4 0x1411b8f90  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation()
{
}

// @f4 0x1411b8fa0  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch()
{
}

// @f4 0x1411b8fb0  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander()
{
}

// @f4 0x1411b8fc0  game/ai/combat/combatpathingrequestgeneric.inl:30
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyInvestigateLocation {
// Callees (names from the pack's call graph; real names from the 1.10.155 PDB).
bool CombatPathingRequest_SetupSearch(void* self, void* apSearch);      // CombatPathingRequest::SetupSearch
void* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyInvestigateLocation(void* apSearch);                 // CombatNavmeshSearch::GetGoalPolicy<InvestigateLocation>
void CombatPathingGoalPolicyInvestigateLocation_operator_assign(void* goal, void* goalData);      // CombatPathingGoalPolicyInvestigateLocation::operator=
void* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(void* apSearch);                 // CombatNavmeshSearch::GetSearchPolicy<Standard>


// CombatPathingSearchPolicyStandard  // src: PDB 1.10.155
class CombatNavmeshSearch;
class CombatPathingRequest;
struct CombatPathingSearchPolicyStandard
{
    CombatNavmeshSearch* pSearch;     // from CombatPathingSearchPolicy
    CombatPathingRequest* pRequest;
    int64_t flags;     // bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat
};

// CombatPathingRequestGeneric<InvestigateLocation,Standard>  // src: PDB 1.10.155
struct Request
{
    char base[0x168];
    CombatPathingGoalPolicyInvestigateLocation GoalData;
    CombatPathingSearchPolicyStandard SearchData;
};

// CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::SetupSearch  // src: PDB 1.10.155
bool CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyInvestigateLocation(Request* self, void* apSearch)
{
    bool result = CombatPathingRequest_SetupSearch(self, apSearch);
    if (result)
    {
        CombatPathingGoalPolicyInvestigateLocation* goal = (CombatPathingGoalPolicyInvestigateLocation*)CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyInvestigateLocation(apSearch);
        if (goal)
            CombatPathingGoalPolicyInvestigateLocation_operator_assign(goal, &self->GoalData);

        CombatPathingSearchPolicyStandard* search = (CombatPathingSearchPolicyStandard*)CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(apSearch);
        if (search)
        {
            search->pSearch = self->SearchData.pSearch;
            search->pRequest = self->SearchData.pRequest;
            search->flags = self->SearchData.flags;
        }
    }
    return result;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411b9040  game/ai/combat/combatpathingrequestgeneric.inl:30
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicySearch {
// The object whose state is applied.  src: reasoned name
struct StateOwner {
    char pad000[0x168];
    void* handle168;    // +0x168
    char pad170[0x48];
    void* value1b8;     // +0x1b8
    void* value1c0;     // +0x1c0
    void* value1c8;     // +0x1c8
};

// Checks whether this owner may be updated.  src: traced callee
extern "C" bool CombatPathingRequest_SetupSearch(StateOwner* self);

// Returns the source object carried by the request, or NULL.  src: traced callee
extern "C" void* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicySearch(void* request);

// Binds a handle to the owner's slot.  src: traced callee
extern "C" void CombatPathingGoalPolicySearch_operator_assign(void* handle, void* slot);

// Returns the target record carried by the request, or NULL.  src: traced callee
extern "C" void* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(void* request);

// Copies the owner's transform into the request's target record.  src: reasoned name
bool CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicySearch(StateOwner* self, void* apSearch)
{
    bool ok = CombatPathingRequest_SetupSearch(self);
    if (ok) {
        void* handle = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicySearch(apSearch);
        if (handle != NULL)
            CombatPathingGoalPolicySearch_operator_assign(handle, &self->handle168);

        void** target = static_cast<void**>(CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(apSearch));
        if (target != NULL) {
            target[0] = self->value1b8;
            target[1] = self->value1c0;
            target[2] = self->value1c8;
        }
    }
    return ok;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicySearch

// @f4 0x1411b90c0  game/ai/combat/combatpathingrequestgeneric.inl:30
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicySearchWander {

struct Owner {
    uint8_t unk000[0x168];
    uint8_t unk168[0x30];
    CombatPathingSearchPolicyStandard unk198;
};

bool CombatPathingRequest_SetupSearch(Owner* owner, void* target);
void* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicySearchWander(void* target);
void CombatPathingGoalPolicySearchWander_operator_assign(void* object, void* data);
CombatPathingSearchPolicyStandard* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(void* target);

bool CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicySearchWander(Owner* owner, void* apSearch)
{
    bool result = CombatPathingRequest_SetupSearch(owner, apSearch);
    if (result)
    {
        void* object = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicySearchWander(apSearch);
        if (object)
            CombatPathingGoalPolicySearchWander_operator_assign(object, owner->unk168);
        CombatPathingSearchPolicyStandard* destination = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(apSearch);
        if (destination)
            *destination = owner->unk198;
    }
    return result;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicySearchWander

// @f4 0x1411b93e0  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatBehaviorSearch {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyInvestigateLocation(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorSearch(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyInvestigateLocation(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorSearch

// @f4 0x1411b93f0  game/ai/combat/CombatPath.h:271
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicySearch(void*, void*);

void* CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicySearch(rcx + 208, rcx);
}

// @f4 0x1411b9400  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatBehaviorSearch_2 {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicySearchWander(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorSearch_2(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicySearchWander(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorSearch_2

// @f4 0x1411b9410  game/ai/combat/CombatPath.h:271
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyInvestigateLocation(void*, void*);

void* CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatBehaviorSearch(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyInvestigateLocation(rcx + 152, rcx);
}

// @f4 0x1411b9420  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicySearch(void*, void*);

void* CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicySearch(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411b9430  game/ai/combat/CombatPath.h:271
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicySearchWander(void*, void*);

void* CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicySearchWander(rcx + 152, rcx);
}

// @f4 0x1411b9440  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyInvestigateLocation(void*, void*);

void* CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyInvestigateLocation(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411b9450  game/ai/combat/CombatPath.h:271
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicySearch(void*, void*);

void* CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicySearch(rcx + 120, rcx);
}

// @f4 0x1411b9460  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicySearchWander(void*, void*);

void* CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicySearchWander(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411b9470  game/ai/combat/CombatPath.h:271
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyInvestigateLocation(void*, void*);

void* CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyInvestigateLocation(rcx + 64, rcx);
}

// @f4 0x1411b9480  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicySearch(void*, void*);

void* CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicySearch(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411b9490  game/ai/combat/CombatPath.h:271
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicySearchWander(void*, void*);

void* CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicySearchWander(rcx + 64, rcx);
}

// @f4 0x1411b94a0  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel {
class AttachOwner;

// src: reasoned name. The object asked whether the owner may attach (virtual slot 9).
class CombatPathingRequest {
public:
    virtual void Unk00();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual bool Accepts(AttachOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. The owner: an attached object at +0x118, the checker at +0x170, a listener at +0x1d8.
struct AttachOwnerView {
    char unk000[0x118];
    void* attached;            // 118
    char unk120[0x50];
    CombatPathingRequest* checker;    // 170
    char unk178[0x60];
    void* listener;            // 1D8
};

void CombatCoverSearch_StartedSearch(void* listener);  // tells the listener

// Whether the owner already has its attached object.
inline bool HasAttached(AttachOwnerView* owner)
{
    return owner->attached != 0;
}

// src: reasoned name (one instance of a template). True when the owner already has its object; otherwise, when the
// checker accepts the owner, tells the listener and returns true.
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel(AttachOwnerView* owner)
{
    bool has = HasAttached(owner);
    if (!has && owner->checker->Accepts(reinterpret_cast<AttachOwner*>(owner))) {
        CombatCoverSearch_StartedSearch(owner->listener);
        has = true;
    }
    return has;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1411b9500  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard {
struct Owner;

struct CombatPathingRequest
{
    virtual void Unknown00();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual bool Provide(Owner* owner);   // 0x48
};

struct Owner
{
    char pad000[0x118];
    void* current;               // 0x118
    char pad120[0x170 - 0x120];
    CombatPathingRequest* source;    // 0x170
    char pad178[0x1d8 - 0x178];
    void* target;                // 0x1d8

    bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard();
};

void CombatCoverSearch_StartedSearch(void* target);

bool Owner::CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard()
{
    bool result = current != 0;
    if (!result && source->Provide(this))
    {
        CombatCoverSearch_StartedSearch(target);
        result = true;
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard

// @f4 0x1411b9560  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    CombatPathingRequest* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel

// @f4 0x1411b95b0  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard {
struct CombatPathingRequest {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    CombatPathingRequest* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard

// @f4 0x1411b9600  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    CombatPathingRequest* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel

// @f4 0x1411b9650  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicySearchWander {
struct CombatPathingRequest {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    CombatPathingRequest* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicySearchWander(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicySearchWander

// @f4 0x1411b96b0  game/ai/combat/CombatBehaviorTreeNode.inl:199
namespace ns_CombatBehaviorTreeNodeExecuteFunction_Update_CombatBehaviorContextSearch {
struct CombatCoverLocation;

struct TableEntry
{
    uint64_t unk00;
    uint32_t offset;
    uint32_t unk0c;
};

struct SharedData
{
    uint8_t* base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    uint64_t inlineOrPtr;
};

struct SearchContext
{
    uint64_t unk00[0x25];
    SharedData* shared;
    uint32_t index;
};

extern "C" __declspec(thread) SearchContext* CombatBehaviorController_pCurrentThread;

struct CombatBehaviorThread
{
    uint64_t unk00[0x27];
    const CombatBehaviorTreeNode* pCurrentNode;
};

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

struct ExecuteNode
{
    uint64_t unk00[5];
    void (*function)(void* context, CombatCoverLocation* cover);
};

void CombatBehaviorTreeNodeExecuteFunction_Update(ExecuteNode* self, CombatBehaviorThread* apThread)
{
    uint32_t index = CombatBehaviorController_pCurrentThread->index;
    const CombatBehaviorTreeNode* currentNode = apThread->pCurrentNode;
    SharedData* shared = CombatBehaviorController_pCurrentThread->shared;

    TableEntry* table = (shared->flags & 0x80000000)
        ? reinterpret_cast<TableEntry*>(&shared->inlineOrPtr)
        : reinterpret_cast<TableEntry*>(shared->inlineOrPtr);

    uint32_t offset = table[index].offset;
    self->function(shared->base + offset, nullptr);

    if (currentNode == apThread->pCurrentNode)
        CombatBehaviorThread_Ascend(apThread);
}
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_Update_CombatBehaviorContextSearch

// @f4 0x1411b9730  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSearch_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_Update(BehaviorThread* apThread)
{
    CombatBehaviorSearch_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_Update

// @f4 0x1411b9740  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSearchCenter_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_Update(BehaviorThread* apThread)
{
    CombatBehaviorSearchCenter_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_Update

// @f4 0x1411b9750  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorSearchInvestigateDoor {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSearchInvestigateDoor_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorSearchInvestigateDoor(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorSearchInvestigateDoor(BehaviorThread* apThread)
{
    CombatBehaviorSearchInvestigateDoor_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorSearchInvestigateDoor

// @f4 0x1411b9760  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorSearchInvestigateFromCover {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorIdle_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorSearchInvestigateFromCover(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorSearchInvestigateFromCover(BehaviorThread* apThread)
{
    CombatBehaviorIdle_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorSearchInvestigateFromCover

// @f4 0x1411b9770  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSearchLocation_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_Update(BehaviorThread* apThread)
{
    CombatBehaviorSearchLocation_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_Update

// @f4 0x1411b9780  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSearchTakeCover_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_Update(BehaviorThread* apThread)
{
    CombatBehaviorSearchTakeCover_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_Update

// @f4 0x1411b9790  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSearchWander_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_Update(BehaviorThread* apThread)
{
    CombatBehaviorSearchWander_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_Update

// @f4 0x1411b97a0  game/ai/combat/CombatBehaviorTreeNode.inl:167
namespace ns_CombatBehaviorTreeNodeUpdateFunction_Update {
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pActiveNode;
    char pad140[8];
    int eStatus;
    void Ascend();
    void Descend(unsigned int auiChild);
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
template<class Context, class F> class CombatBehaviorMemberFunc {
public:
    F Function;
};
template<class E, class Op> class CombatBehaviorUnaryExpression {
public:
    E Operand;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class E> class CombatBehaviorTreeNodeUpdateFunction : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual void Update(CombatBehaviorThread* apThread) const;
};
// src: PC_PDB_2019 0x1411b97a0
template<>
void CombatBehaviorTreeNodeUpdateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextSearch, bool (CombatBehaviorContextSearch::*)()>, OpNot> > >::Update(CombatBehaviorThread* apThread) const {
    const void* pNode = apThread->pActiveNode;
    if (!(!(CurrentBehaviorContext<CombatBehaviorContextSearch>()->*Value.Expression.Operand.Function)()) && pNode == apThread->pActiveNode)
        apThread->Ascend();
}
}   // namespace ns_CombatBehaviorTreeNodeUpdateFunction_Update

// @f4 0x1411b9830  game/ai/combat/CombatBehaviorTreeNode.inl:271
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextSearch {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_Search_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextSearch

// @f4 0x1411b9860  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorSearch {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatBehaviorSearch(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorSearch

// @f4 0x1411b9890  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411b98c0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorSearch_2 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatBehaviorSearch_2(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorSearch_2

// @f4 0x1411b98f0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatBehaviorSearch {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatBehaviorSearch(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatBehaviorSearch

// @f4 0x1411b9920  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411b9950  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411b9980  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411b99b0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411b99e0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411b9a10  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411b9a40  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411b9a70  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411b9aa0  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextSearch {

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextSearch(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextSearch(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextSearch

// @f4 0x1411b9ab0  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_Actor_ActorState {

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate_Actor_ActorState(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeConditionalNode_Validate_Actor_ActorState(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_Actor_ActorState

// @f4 0x1411b9ac0  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatGroup {

struct Object
{
    bool CombatBehaviorTreeConditionalNode_Validate_CombatGroup(const CombatBehaviorTreeNode* other) const;
};

// Whether the other object is in state 1.
bool Object::CombatBehaviorTreeConditionalNode_Validate_CombatGroup(const CombatBehaviorTreeNode* apNode) const
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatGroup

// @f4 0x1411b9ad0  game/ai/combat/CombatBehaviorTreeNode.inl:319
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_Validate {

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_Validate(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_Validate(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_Validate

// @f4 0x1411b9ae0  game/ai/combat/CombatBehaviorTreeNode.h:89
class CombatBehaviorSearch;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}

// @f4 0x1411b9af0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_Validate {
class CombatBehaviorSearchCenter;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchCenter>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchCenter>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_Validate

// @f4 0x1411b9b00  game/ai/combat/CombatBehaviorTreeNode.h:89
class CombatBehaviorSearchInvestigateDoor;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorSearchInvestigateDoor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}

// @f4 0x1411b9b10  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorSearchInvestigateFromCover {
class CombatBehaviorSearchInvestigateFromCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorSearchInvestigateFromCover(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorSearchInvestigateFromCover

// @f4 0x1411b9b20  game/ai/combat/CombatBehaviorTreeNode.h:89
class CombatBehaviorSearchLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchLocation>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchLocation>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}

// @f4 0x1411b9b30  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_Validate {
class CombatBehaviorSearchTakeCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchTakeCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchTakeCover>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_Validate

// @f4 0x1411b9b40  game/ai/combat/CombatBehaviorTreeNode.h:89
class CombatBehaviorSearchWander;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchWander>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchWander>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}

// @f4 0x142abf530  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorSearch {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorSearch();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorSearch() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorSearch);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorSearch

// @f4 0x142abf560  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorSearch()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abf570  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorSearch {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorSearch();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorSearch()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorSearch);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorSearch

// @f4 0x142abf580  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorSearch();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorSearch()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorSearch);
}

// @f4 0x142abf590  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorSearch {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorSearch();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorSearch()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorSearch);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorSearch

// @f4 0x142abf5a0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorSearch();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorSearch()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorSearch);
}

// @f4 0x142abf5b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorSearch {
extern float DEG_1_CombatBehaviorSearch;
extern float DEG_15_CombatBehaviorSearch;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorSearch()
{
    DEG_15_CombatBehaviorSearch = DEG_1_CombatBehaviorSearch * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorSearch

// @f4 0x142abf5d0  bscore/bscoremath.h:56
extern float DEG_1_CombatBehaviorSearch;
extern float DEG_180_CombatBehaviorSearch;

// Derives one global setting from another at startup.
void init_DEG_180_CombatBehaviorSearch()
{
    DEG_180_CombatBehaviorSearch = DEG_1_CombatBehaviorSearch * 180.0f;
}

// @f4 0x142abf5f0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorSearch {
extern float DEG_TO_RAD_CombatBehaviorSearch;
extern float DEG_1_CombatBehaviorSearch;

void init_DEG_1_CombatBehaviorSearch()
{
    DEG_1_CombatBehaviorSearch = DEG_TO_RAD_CombatBehaviorSearch;
}
}   // namespace ns_init_DEG_1_CombatBehaviorSearch

// @f4 0x142abf610  bscore/bscoremath.h:58
extern float DEG_1_CombatBehaviorSearch;
extern float DEG_360_CombatBehaviorSearch;

// Derives one global setting from another at startup.
void init_DEG_360_CombatBehaviorSearch()
{
    DEG_360_CombatBehaviorSearch = DEG_1_CombatBehaviorSearch * 360.0f;
}

// @f4 0x142abf630  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorSearch[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorSearch()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorSearch, 0);
}

// @f4 0x142abf640  game/ai/combat/CombatBehaviorSearch.cpp:143
namespace ns_init_SearchTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeSearch {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeSearch SearchTree;
// vtable of CombatBehaviorTreeSearch (src: RTTI)
extern const void* const CombatBehaviorTreeSearch_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_SearchTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "Search": dynamic initializer of the global CombatBehaviorTreeSearch
void InitCombatBehaviorTreeSearch()
{
    CombatBehaviorTree_ctor(&SearchTree, "Search");
    SearchTree.vtable = CombatBehaviorTreeSearch_vftable;
    atexit_atonexit(atexit_SearchTree);
}
}   // namespace ns_init_SearchTree

// @f4 0x142abf680  game/ai/combat/CombatBehaviorSearch.cpp:672
extern "C" int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyInvestigateLocation();
extern "C" void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyInvestigateLocation(void *obj, int typeId);
extern "C" void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyInvestigateLocation(void *obj, int typeId);
extern "C" void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyInvestigateLocation(void *obj);
extern "C" void atexit_atonexit(void *obj);

extern "C" void *autoRegisterCombatPathingRequestInvestigateLocation;
extern "C" void *autoRegisterCombatPathingRequestInvestigateLocation_at_8;
extern "C" void *autoRegisterCombatPathingRequestInvestigateLocation_at_10;
extern "C" void *autoRegisterCombatPathingRequestInvestigateLocation_at_18;
extern "C" void *autoRegisterCombatPathingRequestInvestigateLocation_at_20;
extern "C" void *autoRegisterCombatPathingRequestInvestigateLocation_at_28;

extern "C" char AutoRegisterCombatPathingRequestGeneric_vftable_75;
extern "C" char AutoRegisterCombatPathingRequestGeneric_vftable_76;
extern "C" char AutoRegisterCombatPathingRequestGeneric_vftable_77;
extern "C" char AutoRegisterCombatPathingRequestGeneric_vftable_78;
extern "C" char AutoRegisterCombatPathingRequestGeneric_vftable_79;
extern "C" char AutoRegisterCombatPathingRequestGeneric_vftable_80;
extern "C" char atexit_autoRegisterCombatPathingRequestInvestigateLocation;

// src: reasoned name - static initializer that registers the investigate-location combat pathing request types.
void InitInvestigateLocationPathingRegistrations()
{
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyInvestigateLocation(&autoRegisterCombatPathingRequestInvestigateLocation, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyInvestigateLocation());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyInvestigateLocation(&autoRegisterCombatPathingRequestInvestigateLocation_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyInvestigateLocation());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyInvestigateLocation(&autoRegisterCombatPathingRequestInvestigateLocation_at_10);

    autoRegisterCombatPathingRequestInvestigateLocation = &AutoRegisterCombatPathingRequestGeneric_vftable_75;
    autoRegisterCombatPathingRequestInvestigateLocation_at_8 = &AutoRegisterCombatPathingRequestGeneric_vftable_76;
    autoRegisterCombatPathingRequestInvestigateLocation_at_10 = &AutoRegisterCombatPathingRequestGeneric_vftable_77;
    autoRegisterCombatPathingRequestInvestigateLocation_at_18 = &AutoRegisterCombatPathingRequestGeneric_vftable_78;
    autoRegisterCombatPathingRequestInvestigateLocation_at_20 = &AutoRegisterCombatPathingRequestGeneric_vftable_79;
    autoRegisterCombatPathingRequestInvestigateLocation_at_28 = &AutoRegisterCombatPathingRequestGeneric_vftable_80;

    atexit_atonexit(&atexit_autoRegisterCombatPathingRequestInvestigateLocation);
}

// @f4 0x142abf720  game/ai/combat/CombatBehaviorSearch.cpp:247
namespace ns_init_autoRegisterCombatPathingRequestSearch {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearch();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicySearch(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicySearch(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearch(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingRequestSearch();

extern StaticSlot autoRegisterCombatPathingRequestSearch;
extern StaticSlot autoRegisterCombatPathingRequestSearch_at_8;
extern StaticSlot autoRegisterCombatPathingRequestSearch_at_10;
extern StaticSlot autoRegisterCombatPathingRequestSearch_at_18;
extern StaticSlot autoRegisterCombatPathingRequestSearch_at_20;
extern StaticSlot autoRegisterCombatPathingRequestSearch_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_66;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_67;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearch_CombatPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearch_CombatCoveredPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_68;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_69;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestSearch() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicySearch(&autoRegisterCombatPathingRequestSearch, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearch());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicySearch(&autoRegisterCombatPathingRequestSearch_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearch());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearch(&autoRegisterCombatPathingRequestSearch_at_10);
    autoRegisterCombatPathingRequestSearch.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_66;
    autoRegisterCombatPathingRequestSearch_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_67;
    autoRegisterCombatPathingRequestSearch_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearch_CombatPath;
    autoRegisterCombatPathingRequestSearch_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearch_CombatCoveredPath;
    autoRegisterCombatPathingRequestSearch_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_68;
    autoRegisterCombatPathingRequestSearch_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_69;
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestSearch);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestSearch

// @f4 0x142abf7c0  game/ai/combat/CombatBehaviorSearch.cpp:517
namespace ns_init_autoRegisterCombatPathingRequestSearchWander {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearchWander();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicySearchWander(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicySearchWander(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearchWander(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingRequestSearchWander();

extern StaticSlot autoRegisterCombatPathingRequestSearchWander;
extern StaticSlot autoRegisterCombatPathingRequestSearchWander_at_8;
extern StaticSlot autoRegisterCombatPathingRequestSearchWander_at_10;
extern StaticSlot autoRegisterCombatPathingRequestSearchWander_at_18;
extern StaticSlot autoRegisterCombatPathingRequestSearchWander_at_20;
extern StaticSlot autoRegisterCombatPathingRequestSearchWander_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_70;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_71;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearchWander_CombatPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_72;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_73;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_74;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestSearchWander() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicySearchWander(&autoRegisterCombatPathingRequestSearchWander, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearchWander());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicySearchWander(&autoRegisterCombatPathingRequestSearchWander_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearchWander());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearchWander(&autoRegisterCombatPathingRequestSearchWander_at_10);
    autoRegisterCombatPathingRequestSearchWander.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_70;
    autoRegisterCombatPathingRequestSearchWander_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_71;
    autoRegisterCombatPathingRequestSearchWander_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearchWander_CombatPath;
    autoRegisterCombatPathingRequestSearchWander_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_72;
    autoRegisterCombatPathingRequestSearchWander_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_73;
    autoRegisterCombatPathingRequestSearchWander_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_74;
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestSearchWander);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestSearchWander

// @f4 0x142abf860  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorSearch {
extern float fHk2BSScaleSC_CombatBehaviorSearch;
extern float fBS2HkScaleSC_CombatBehaviorSearch;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorSearch()
{
    fBS2HkScaleSC_CombatBehaviorSearch = 1.0f / fHk2BSScaleSC_CombatBehaviorSearch;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorSearch

// @f4 0x142abf880  bspathfinding/MovementDefines.h:247
extern float DEG_15_CombatBehaviorSearch;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorSearch;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorSearch()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorSearch = DEG_15_CombatBehaviorSearch;
}

// @f4 0x142abf8a0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorSearch {
extern float DEG_1_CombatBehaviorSearch;
extern float fSmallAngleS_CombatBehaviorSearch;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorSearch()
{
    fSmallAngleS_CombatBehaviorSearch = DEG_1_CombatBehaviorSearch;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorSearch

// @f4 0x142abf8c0  bspathfinding/MovementDefines.h:208
extern float DEG_1_CombatBehaviorSearch;
extern float fSmallAngleSpeedS_CombatBehaviorSearch;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorSearch()
{
    fSmallAngleSpeedS_CombatBehaviorSearch = DEG_1_CombatBehaviorSearch;
}

// @f4 0x142abf8e0  game/ai/combat/CombatBehaviorSearch.cpp:353
namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint32_t value, uint32_t seed);
}


extern "C" {
extern uint32_t CombatSearchLockData_GetClassType_local_static_guard;
extern uint32_t CombatSearchLockData_GetClassType_uiclassType;
extern void* registerCombatSearchLockData;
extern const void* AutoRegisterFactory_vftable_CombatSearchLockData;
extern const void* AutoRegisterCreator_vftable_CombatSearchLockData;
void atexit_registerCombatSearchLockData();
int atexit(void (*func)(void));
uint32_t BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t& outCrc, const char* str, int caseMode, uint32_t seed);
BSTFactoryManager& BSTSingletonImplicit_QInstance_BSPathingLockData();
bool BSTScatterTableKernel_SetAt_PathingLockData(BSTScatterTable* table, void* entries, uint32_t hash, const uint32_t& key, void* const& value, NoOpPreviousValueFunctor& functor);
void BSTScatterTableBase_Rehash_BSPathingLockData(BSTScatterTable* table);
}

static inline uint32_t HashUInt32(uint32_t val) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, val, 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const uint32_t& key, void* const& value) {
    uint32_t hash = HashUInt32(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_PathingLockData(table, table->entries, hash, key, value, functor)) {
        BSTScatterTableBase_Rehash_BSPathingLockData(table);
    }
}

// Dynamic initializer for AutoRegisterCreator<CombatSearchLockData>.
// src: PC_PDB_2019 0x142abf8e0
int InitCombatSearchLockDataCreator() {
    {
        uint32_t key;
        if ((CombatSearchLockData_GetClassType_local_static_guard & 1) == 0) {
            CombatSearchLockData_GetClassType_local_static_guard |= 1;
            uint32_t crc = 0;
            BSCRC32_GenerateCRC_char_ForceCaseMode(crc, "CombatSearchLockData", BSCRC32::FORCE_CASE_NONE, 0);
            CombatSearchLockData_GetClassType_uiclassType = crc;
            key = crc;
        } else {
            key = CombatSearchLockData_GetClassType_uiclassType;
        }
        registerCombatSearchLockData = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_CombatSearchLockData));
        void* creator = &registerCombatSearchLockData;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_BSPathingLockData();
        InsertEntry(&mgr.table, key, creator);
        registerCombatSearchLockData = const_cast<void*>(static_cast<const void*>(&AutoRegisterCreator_vftable_CombatSearchLockData));
    }
    return atexit(atexit_registerCombatSearchLockData);
}

// @f4 0x142abf9f0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorSearch {
extern float fBS2HkScaleSC_CombatBehaviorSearch;
extern float vBS2HkScaleSC_CombatBehaviorSearch;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorSearch;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorSearch;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorSearch()
{
	vBS2HkScaleSC_CombatBehaviorSearch = fBS2HkScaleSC_CombatBehaviorSearch;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorSearch = fBS2HkScaleSC_CombatBehaviorSearch;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorSearch = fBS2HkScaleSC_CombatBehaviorSearch;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorSearch

// @f4 0x142abfa20  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_CombatBehaviorSearch;
extern float vHk2BSScaleSC_CombatBehaviorSearch;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorSearch;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorSearch;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorSearch()
{
	vHk2BSScaleSC_CombatBehaviorSearch = fHk2BSScaleSC_CombatBehaviorSearch;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorSearch = fHk2BSScaleSC_CombatBehaviorSearch;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorSearch = fHk2BSScaleSC_CombatBehaviorSearch;
}

// @f4 0x142bed140
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorSearch {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorSearch()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorSearch

// @f4 0x142bed1a0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorSearch()
{
}

// @f4 0x142bed1b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorSearch {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorSearch()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorSearch

// @f4 0x142bed1c0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorSearch()
{
}

// @f4 0x142bed1d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorSearch {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorSearch()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorSearch

// @f4 0x142bed1e0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SearchTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_SearchTree() { CombatBehaviorTree_dtor(&SearchTree); }

// @f4 0x142bed1f0
namespace ns_atexit_autoRegisterCombatPathingRequestInvestigateLocation {

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathingRequestInvestigateLocation;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingRequestInvestigateLocation()
{
    autoRegisterCombatPathingRequestInvestigateLocation.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestInvestigateLocation

// @f4 0x142bed230
namespace ns_atexit_autoRegisterCombatPathingRequestSearch {

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathingRequestSearch;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingRequestSearch()
{
    autoRegisterCombatPathingRequestSearch.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestSearch

// @f4 0x142bed270
namespace ns_atexit_autoRegisterCombatPathingRequestSearchWander {

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathingRequestSearchWander;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingRequestSearchWander()
{
    autoRegisterCombatPathingRequestSearchWander.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestSearchWander

// @f4 0x142bed2b0
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_CombatBehaviorContextSearch;
void BSTArray_DestructItems_CombatStaticBlackboardMemberBase(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextSearch()
{
    if (BSTSingletonImplicit_instance_CombatBehaviorContextSearch.heap.data) {
        BSTArray_DestructItems_CombatStaticBlackboardMemberBase(&BSTSingletonImplicit_instance_CombatBehaviorContextSearch, 0, BSTSingletonImplicit_instance_CombatBehaviorContextSearch.base.size);
        BSTSingletonImplicit_instance_CombatBehaviorContextSearch.heap.Deallocate();
        BSTSingletonImplicit_instance_CombatBehaviorContextSearch.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextSearch.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextSearch.heap);
}

// @f4 0x142bed310
namespace ns_atexit_registerCombatSearchLockData {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingLockData_vftable;
extern void* registerCombatSearchLockData;

void atexit_registerCombatSearchLockData()
{
    registerCombatSearchLockData = &IBSTCreator_BSPathingLockData_vftable;
}
}   // namespace ns_atexit_registerCombatSearchLockData

// @f4 0x142bed320
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextSearch;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextSearch() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextSearch); }

// @f4 0x142bed330
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_Actor_ActorState {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_Actor_ActorState;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_Actor_ActorState() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_Actor_ActorState); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_Actor_ActorState

// @f4 0x142bed340
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatGroup;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatGroup() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatGroup); }

// @f4 0x142bed350
namespace ns_atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorContextSearch {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorContextSearch;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorContextSearch() { BSFixedString_dtor(&CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorContextSearch); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorContextSearch

// @f4 0x142bed360
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearch() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_GetClassType_type); }

// @f4 0x142bed370
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchCenter {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchCenter;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchCenter() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchCenter); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchCenter

// @f4 0x142bed380
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateDoor;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateDoor() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateDoor); }

// @f4 0x142bed390
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateFromCover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateFromCover;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateFromCover() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateFromCover); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateFromCover

// @f4 0x142bed3a0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchLocation;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchLocation() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchLocation); }

// @f4 0x142bed3b0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchTakeCover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchTakeCover;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchTakeCover() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchTakeCover); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchTakeCover

// @f4 0x142bed3c0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchWander;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchWander() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchWander); }

// @f4 0x142bed3d0
namespace ns_atexit_CombatBehaviorTreeNodeUpdateFunction_type {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeUpdateFunction_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeUpdateFunction_type() { BSFixedString_dtor(&CombatBehaviorTreeNodeUpdateFunction_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeUpdateFunction_type
