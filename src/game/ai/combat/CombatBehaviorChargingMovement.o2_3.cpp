// Functions of game/ai/combat/CombatBehaviorChargingMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <cstring>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string.h>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "shared/AStarNode.h"
#include "shared/ActorHandle.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/BehaviorThread.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyCovered.h"
#include "shared/CombatPathingSearchPolicyDistract.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/CombatPathingSearchPolicyTunnel.h"
#include "shared/CombatPathingSearchPolicyWithdraw.h"
#include "shared/HashMap.h"
#include "shared/IPathBuilderFactoryBase.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "shared/SourceStruct.h"
#include "shared/BSPathingRequest.h"
#include "shared/CombatObjectBase.h"
#include "TESForm.h"
#include "shared/BSPathingSolution.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/HashEntry.h"
#include "shared/HashTable.h"
#include "shared/BehaviorFrame.h"
#include "shared/BehaviorFrames.h"
#include "fields/CombatBehaviorThread.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatObjectSharedSaveLoadManager.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorContextChargingMovement.h"
#include "BSFixedString.h"

// @f4 0x14087b390  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_SaveGame {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct CombatBehaviorThread
{
    void* Stack_pBuffer;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* StackFrameArray_ExtendedBuffer_Core_Buffer;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t uiStackPosition;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorAdvance_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_SaveGame(void* unused, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    CombatBehaviorAdvance_SaveGame(static_cast<char*>(apThread->Stack_pBuffer) + apThread->uiStackPosition, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_SaveGame

// @f4 0x14087b3b0  game/ai/combat/CombatBehaviorTreeNode.inl:59
void CombatBehaviorAnimate_SaveGame(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_SaveGame(void* apUnused, char* apThis, void* apArg)
{
	CombatBehaviorAnimate_SaveGame(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}

// @f4 0x14087b3d0  game/ai/combat/CombatBehaviorTreeNode.inl:59
void CombatBehaviorBackoff_SaveGame(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_SaveGame(void* apUnused, char* apThis, void* apArg)
{
	CombatBehaviorBackoff_SaveGame(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}

// @f4 0x14087b3f0  game/ai/combat/CombatBehaviorTreeNode.inl:59
void CombatBehaviorChargePast_SaveGame(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_SaveGame(void* apUnused, char* apThis, void* apArg)
{
	CombatBehaviorChargePast_SaveGame(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}

// @f4 0x14087b410  game/ai/combat/CombatBehaviorTreeNode.inl:59
void CombatBehaviorCircle_SaveGame(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_SaveGame(void* apUnused, char* apThis, void* apArg)
{
	CombatBehaviorCircle_SaveGame(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}

// @f4 0x14087b430  game/ai/combat/CombatBehaviorTreeNode.inl:59
void CombatBehaviorFallback_SaveGame(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_SaveGame(void* apUnused, char* apThis, void* apArg)
{
	CombatBehaviorFallback_SaveGame(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}

// @f4 0x14087b450  game/ai/combat/CombatBehaviorTreeNode.inl:59
void CombatBehaviorFlipDynamicObject_SaveGame(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFlipDynamicObject(void* apUnused, char* apThis, void* apArg)
{
	CombatBehaviorFlipDynamicObject_SaveGame(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}

// @f4 0x14087b470  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_SaveGame()
{
}

// @f4 0x14087b480  game/ai/combat/CombatBehaviorTreeNode.inl:59
void CombatBehaviorIdle_SaveGame(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_SaveGame(void* apUnused, char* apThis, void* apArg)
{
	CombatBehaviorIdle_SaveGame(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}

// @f4 0x14087b4a0  game/ai/combat/CombatBehaviorTreeNode.inl:59
void CombatBehaviorRepeat_SaveGame(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_SaveGame(void* apUnused, char* apThis, void* apArg)
{
	CombatBehaviorRepeat_SaveGame(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}

// @f4 0x14087b4c0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_SaveGame {
struct CombatBehaviorThread {
    unsigned __int64 Stack_pBuffer;
    char m_pad_0x8[0x118];
    unsigned uiStackPosition;
};

extern "C" void CombatBehaviorAdvance_SaveGame(unsigned __int64, void*);
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_SaveGame(int, CombatBehaviorThread* apThread, void* apSaveGameBuffer) { CombatBehaviorAdvance_SaveGame(apThread->uiStackPosition + apThread->Stack_pBuffer, apSaveGameBuffer); }
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_SaveGame

// @f4 0x14087b4e0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_SaveGame {
struct CombatBehaviorThread {
    unsigned __int64 Stack_pBuffer;
    char m_pad_0x8[0x118];
    unsigned uiStackPosition;
};

extern "C" void CombatBehaviorSequence_SaveGame(unsigned __int64, void*);
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_SaveGame(int, CombatBehaviorThread* apThread, void* apSaveGameBuffer) { CombatBehaviorSequence_SaveGame(apThread->uiStackPosition + apThread->Stack_pBuffer, apSaveGameBuffer); }
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_SaveGame

// @f4 0x14087b500  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorSetBlackboardFlag()
{
}

// @f4 0x14087b510  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_SaveGame {
struct CombatBehaviorThread {
    unsigned __int64 Stack_pBuffer;
    char m_pad_0x8[0x118];
    unsigned uiStackPosition;
};

extern "C" void CombatBehaviorSideswipe_SaveGame(unsigned __int64, void*);
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_SaveGame(int, CombatBehaviorThread* apThread, void* apSaveGameBuffer) { CombatBehaviorSideswipe_SaveGame(apThread->uiStackPosition + apThread->Stack_pBuffer, apSaveGameBuffer); }
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_SaveGame

// @f4 0x14087b530  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_SaveGame {
class SaveWriter;

// src: reasoned name. The marked entry of the stack: two references at +8 and +0x10.
struct MarkedRefEntry {
    void* unk00;   // 00
    void* first;   // 08
    void* second;  // 10
};

// src: reasoned name. A byte stack of entries with the offset of a marked entry at +0x120.
struct CombatBehaviorThread {
    char* Stack_pBuffer;           // 000
    char pad008[0x118];   // 008
    uint32_t uiStackPosition;  // 120
};

void CombatObjectT_Save_CombatObject(SaveWriter* writer, void* reference);  // writes a reference

// src: reasoned name (one instance of a save template; the first parameter is unused). Writes both references of
// the marked entry.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_SaveGame(void* owner, CombatBehaviorThread* apThread, SaveWriter* apSaveGameBuffer)
{
    MarkedRefEntry* entry = reinterpret_cast<MarkedRefEntry*>(apThread->Stack_pBuffer + apThread->uiStackPosition);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, entry->first);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, entry->second);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_SaveGame

// @f4 0x14087b570  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_SaveGame {
struct CombatBehaviorThread {
    unsigned __int64 Stack_pBuffer;
    char m_pad_0x8[0x118];
    unsigned uiStackPosition;
};

extern "C" void CombatBehaviorSurround_SaveGame(unsigned __int64, void*);
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_SaveGame(int, CombatBehaviorThread* apThread, void* apSaveGameBuffer) { CombatBehaviorSurround_SaveGame(apThread->uiStackPosition + apThread->Stack_pBuffer, apSaveGameBuffer); }
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_SaveGame

// @f4 0x14087b590  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_SaveGame {
struct CombatBehaviorThread {
    unsigned __int64 Stack_pBuffer;
    char m_pad_0x8[0x118];
    unsigned uiStackPosition;
};

extern "C" void CombatBehaviorWithdraw_SaveGame(unsigned __int64, void*);
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_SaveGame(int, CombatBehaviorThread* apThread, void* apSaveGameBuffer) { CombatBehaviorWithdraw_SaveGame(apThread->uiStackPosition + apThread->Stack_pBuffer, apSaveGameBuffer); }
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_SaveGame

// @f4 0x14087b5b0  game/ai/combat/CombatPath.inl:175
namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyCharge {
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
void CombatPathRequest_SaveGame_CombatPathingGoalPolicyCharge(Holder* holder)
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
}   // namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyCharge

// @f4 0x14087b610  game/ai/combat/CombatPath.inl:175
namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyWithdraw {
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
void CombatPathRequest_SaveGame_CombatPathingGoalPolicyWithdraw(Holder* holder)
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
}   // namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyWithdraw

// @f4 0x14087beb0  game/ai/combat/combatpathingrequestgeneric.inl:62
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyCharge {
struct Stream;
void CombatObjectT_Save_CombatObject(Stream* stream, void* value) throw();

class CombatPathingGoalPolicy
{
public:
    void CombatPathingGoalPolicyFindTargetLocation_SaveGame(Stream* stream) throw();
    char data[0x30];
};

class CombatPathingSearchPolicy
{
public:
    void CombatPathingSearchPolicyStandard_SaveGame(Stream* stream) throw();
    char data[0x18];
};

class CombatChargingSearchData;
class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicy
{
public:
    void Save(Stream* stream)
    {
        CombatPathingGoalPolicyFindTargetLocation_SaveGame(stream);
        CombatObjectT_Save_CombatObject(stream, target);
    }
    CombatChargingSearchData* target;               // +0x30
};

class CombatTargetLocationSearch;
class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicy
{
public:
    void Save(Stream* stream)
    {
        CombatPathingSearchPolicyStandard_SaveGame(stream);
        CombatObjectT_Save_CombatObject(stream, a);
        CombatObjectT_Save_CombatObject(stream, b);
    }
    CombatTargetLocationSearch* a;                    // +0x18
    CombatChargingSearchData* b;                    // +0x20
};

class CombatPathingRequest
{
public:
    void CombatPathingRequest_SaveGame(Stream* stream) throw();
    char pad000[0x168];
};

template <class G, class S>
class CombatPathingRequestGeneric : public CombatPathingRequest
{
public:
    void SaveGame(Stream* stream);

    G goalPolicy;       // 0x168
    S searchPolicy;     // 0x1a0
};

template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::SaveGame(Stream* apSaveGameBuffer)
{
    CombatPathingRequest::CombatPathingRequest_SaveGame(apSaveGameBuffer);
    goalPolicy.Save(apSaveGameBuffer);
    searchPolicy.Save(apSaveGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyCharge

// @f4 0x14087bf30  game/ai/combat/combatpathingrequestgeneric.inl:62
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyWithdraw {
uint64_t CombatPathingRequest_SaveGame();
uint64_t CombatPathingGoalPolicyWithdraw_SaveGame(uint64_t, uint64_t);
uint64_t CombatPathingSearchPolicyStandard_SaveGame(uint64_t, uint64_t);
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyWithdraw(uint64_t self, uint64_t apSaveGameBuffer)
{
    CombatPathingRequest_SaveGame();
    CombatPathingGoalPolicyWithdraw_SaveGame(self + 0x168, apSaveGameBuffer);
    CombatPathingSearchPolicyStandard_SaveGame(self + 0x190, apSaveGameBuffer);
    const float value561 = *reinterpret_cast<const float*>(self + 0x1a8);
    const uint32_t value641 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x14);
    const uint32_t value701 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x10);
    if (!((value641 + 4) <= value701)) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, (value641 + 4));
    }
    const uint32_t value851 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x14);
    const uint64_t value881 = *reinterpret_cast<const uint64_t*>(apSaveGameBuffer + 0x8);
    *reinterpret_cast<float*>(static_cast<uint64_t>(value851) + value881) = value561;
    *reinterpret_cast<uint32_t*>(apSaveGameBuffer + 0x14) = (value641 + 4);
    return value881;
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyWithdraw

// @f4 0x14087bfb0  game/ai/combat/CombatSharedPath.inl:589
namespace ns_CombatSharedPathT_CombatCoveredPath_SaveGame {

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref.m_pointer);
    return ref;
}


// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public CombatObject
{
};


// src: symbol map (CombatObjectT<T, Manager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    static void Save(SaveBuffer* apSaveGameBuffer, T* apObject);
    static void SavePointer(SaveBuffer* apSaveGameBuffer, T* apObject);
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;
typedef CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatSharedObjectSaved;

// src: symbol map (NiPointer<T>)
template <class T>
struct NiPointer
{
    T* m_pObject;
};

class BSTSmartPointerIntrusiveRefCount;

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pointer;
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};


// src: PC_PDB_2019 (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void DoWriteNumericID();
    virtual void DoWritePathingRequest();
    // src: reasoned name (slot 13, writes a pathing solution)
    virtual void WritePathingSolution(const BSTSmartPointer<BSPathingSolution>& arPath);
};

// src: PC_PDB_2019 (PathingStreamSaveGame)
class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    // src: symbol map (PathingStreamSaveGame::~PathingStreamSaveGame); out of line, called explicitly
    void PathingStreamSaveGame_dtor();

    BGSSaveGameBuffer* pBuffer;
};

// src: PC_PDB_2019 (AITimer)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fStartTime;
    float fTargetTime;
};

// src: symbol map (CombatFlagsT<int>)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T iFlags;
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObjectSaved
{
public:
    enum STATE
    {
    };

    uint8_t pad10[0x70 - 0x10];
};

// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad70[0x78 - 0x70];
};

class CombatMovementRequest : public CombatSharedObjectSaved
{
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveGameBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }

    BSTSmartPointer<BSPathingSolution> spPath;              // 78
    NiPointer<CombatPath> spMeetPartnerPath;                // 80
    NiPointer<CombatPath> spPartnerPath;                    // 88
    NiPointer<CombatPath> spPartnerFollowPath;              // 90
    NiPointer<CombatMovementRequest> spMovementRequest;     // 98
    BSTArray<ActorHandle> PartnerArray;                     // a0
    CombatPath::STATE eInternalState;                       // b8
    CombatFlagsT<int> InternalFlags;                        // bc
    AITimer UpdateTimer;                                    // c0
    float fPathLength;                                      // c8
    float fFollowPathLength;                                // cc
};

// src: PC_PDB_2019 0x14087bfb0
template <>
void CombatSharedPathT<CombatCoveredPath>::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatCoveredPath::SaveGame(apSaveGameBuffer);
    PathingStreamSaveGame stream(apSaveGameBuffer);
    BSPathingStreamWrite& writer = stream;
    writer.WritePathingSolution(spPath);
    CombatObjectSaved::Save(apSaveGameBuffer, spMeetPartnerPath.m_pObject);
    CombatObjectSaved::Save(apSaveGameBuffer, spPartnerPath.m_pObject);
    CombatObjectSaved::Save(apSaveGameBuffer, spPartnerFollowPath.m_pObject);
    CombatSharedObjectSaved::SavePointer(apSaveGameBuffer, spMovementRequest.m_pObject);
    const BSTArray<ActorHandle>* partners = &PartnerArray;
    const uint32_t count = partners ? PartnerArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        SaveActor(apSaveGameBuffer, (*partners)[i]);
    apSaveGameBuffer->SaveDataEndian(&eInternalState, 4, 4, 0);
    InternalFlags.SaveGame(apSaveGameBuffer);
    UpdateTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fPathLength);
    apSaveGameBuffer->Write(fFollowPathLength);
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_SaveGame

// @f4 0x14087c1b0  game/ai/combat/CombatSharedPath.inl:589
namespace ns_CombatSharedPathT_CombatPath_SaveGame {

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref.m_pointer);
    return ref;
}


// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public CombatObject
{
};


// src: symbol map (CombatObjectT<T, Manager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    static void Save(SaveBuffer* apSaveGameBuffer, T* apObject);
    static void SavePointer(SaveBuffer* apSaveGameBuffer, T* apObject);
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;
typedef CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatSharedObjectSaved;

// src: symbol map (NiPointer<T>)
template <class T>
struct NiPointer
{
    T* m_pObject;
};

class BSTSmartPointerIntrusiveRefCount;

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pointer;
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};


// src: PC_PDB_2019 (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void DoWriteNumericID();
    virtual void DoWritePathingRequest();
    // src: reasoned name (slot 13, writes a pathing solution)
    virtual void WritePathingSolution(const BSTSmartPointer<BSPathingSolution>& arPath);
};

// src: PC_PDB_2019 (PathingStreamSaveGame)
class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    // src: symbol map (PathingStreamSaveGame::~PathingStreamSaveGame); out of line, called explicitly
    void PathingStreamSaveGame_dtor();

    BGSSaveGameBuffer* pBuffer;
};

// src: PC_PDB_2019 (AITimer)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fStartTime;
    float fTargetTime;
};

// src: symbol map (CombatFlagsT<int>)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T iFlags;
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObjectSaved
{
public:
    enum STATE
    {
    };

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad10[0x40 - 0x10];
};

class CombatMovementRequest : public CombatSharedObjectSaved
{
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveGameBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }

    BSTSmartPointer<BSPathingSolution> spPath;              // 40
    NiPointer<CombatPath> spMeetPartnerPath;                // 48
    NiPointer<CombatPath> spPartnerPath;                    // 50
    NiPointer<CombatPath> spPartnerFollowPath;              // 58
    NiPointer<CombatMovementRequest> spMovementRequest;     // 60
    BSTArray<ActorHandle> PartnerArray;                     // 68
    CombatPath::STATE eInternalState;                       // 80
    CombatFlagsT<int> InternalFlags;                        // 84
    AITimer UpdateTimer;                                    // 88
    float fPathLength;                                      // 90
    float fFollowPathLength;                                // 94
};

// src: PC_PDB_2019 0x14087c1b0
template <>
void CombatSharedPathT<CombatPath>::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatPath::SaveGame(apSaveGameBuffer);
    PathingStreamSaveGame stream(apSaveGameBuffer);
    BSPathingStreamWrite& writer = stream;
    writer.WritePathingSolution(spPath);
    CombatObjectSaved::Save(apSaveGameBuffer, spMeetPartnerPath.m_pObject);
    CombatObjectSaved::Save(apSaveGameBuffer, spPartnerPath.m_pObject);
    CombatObjectSaved::Save(apSaveGameBuffer, spPartnerFollowPath.m_pObject);
    CombatSharedObjectSaved::SavePointer(apSaveGameBuffer, spMovementRequest.m_pObject);
    const BSTArray<ActorHandle>* partners = &PartnerArray;
    const uint32_t count = partners ? PartnerArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        SaveActor(apSaveGameBuffer, (*partners)[i]);
    apSaveGameBuffer->SaveDataEndian(&eInternalState, 4, 4, 0);
    InternalFlags.SaveGame(apSaveGameBuffer);
    UpdateTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fPathLength);
    apSaveGameBuffer->Write(fFollowPathLength);
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace ns_CombatSharedPathT_CombatPath_SaveGame

// @f4 0x14087c9b0  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel {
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
    const T& operator[](uint32_t i) const { return data[i]; }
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

class CombatPathingGoalPolicyWithdraw {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};



template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x14087c9b0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyWithdraw> >::Search()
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
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel

// @f4 0x14087cb20  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw {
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

class CombatPathingGoalPolicyWithdraw {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};


template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x14087cb20
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >::Search()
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
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw

// @f4 0x14087d190  bscore/BSTArray.inl:451
namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_SetAllocSize {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // sets the capacity for count items

// src: reasoned name (one instance of a BSTArray template). Passes the current capacity and the wanted count of
// 0x28-byte items to 0x141b10f40 with a heap-allocator functor.
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_SetAllocSize(HeapArrayForResize* array, uint32_t aiAllocSize)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_SetAllocSize(&(*array), allocator, capacity, aiAllocSize, 0x28);
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14087d210  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTSmallArray_CombatDelegateBase_2_BSTScatterTableHeapAllocator {


extern HashEntry* BSTScatterTableKernel_GetNewEntry_CombatDelegateBase(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTSmallArray_CombatDelegateBase_2_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatDelegateBase(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTSmallArray_CombatDelegateBase_2_BSTScatterTableHeapAllocator

// @f4 0x14087d360  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2 {


extern HashEntry* BSTScatterTableKernel_GetNewEntry_CombatObjectBase_512(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatObjectBase_512(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2

// @f4 0x14087d4b0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTTuple_uchar_bool_BSTScatterTableHeapAllocator {
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSTTuple_uchar_bool_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTTuple_uchar_bool_BSTScatterTableHeapAllocator

// @f4 0x14087d640  bscore/bstbtree.h:259
struct TreeKey {
    uint64_t low;
    uint64_t high;
};

struct TreeNode {
    TreeKey keys[84];
    TreeNode* children[85];
    uint32_t keyCount;
};

struct TreeSplit {
    TreeKey key;
    TreeNode* right;
    TreeSplit() : right(0) {}
};

struct TreePosition {
    uint8_t* slot;
    uint32_t added;
    TreePosition(uint8_t* where) : slot(where), added(1) {}
};

struct Tree;
void* BSTObjectArenaHeapAlloc_Allocate(Tree* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement(Tree* tree, TreeNode* node, uint32_t& splitNeeded,
                   TreeSplit& split, const TreeKey& key, const uint64_t& value,
                   TreePosition& position, bool replace);

struct Tree {
    uint32_t count;
    uint32_t capacity;
    TreeNode* root;
    TreeNode* freeList;

    TreeNode* AllocNode() {
        TreeNode* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode*)BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
            capacity += 0x54;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(Tree* tree, const TreeKey& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode* oldRoot = tree->root;
    TreeSplit split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement(tree, oldRoot, splitNeeded, split, key, value, position, false);
    if (splitNeeded) {
        TreeNode* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}

// @f4 0x14087d780  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmallArray_CombatBehaviorChargingMovement_2 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTSmallArray_CombatDelegateBase_2_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_CombatDelegateBase(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmallArray_CombatBehaviorChargingMovement_2(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTSmallArray_CombatDelegateBase_2_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_CombatDelegateBase(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmallArray_CombatBehaviorChargingMovement_2

// @f4 0x14087d810  bscore/BSTScatterTable.h:1077
struct Cache;
struct Engine;

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t value, uint32_t flags);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Engine* self, Cache* cache, uint32_t key, const uint32_t* id, void* extra, void* result);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Engine* self);

static inline Cache* CacheOf(Engine* self)
{
    return *(Cache**)((uint8_t*)self + 0x3018);
}

void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(Engine* self, const uint32_t* id, void* extra)
{
    uint8_t result;
    uint32_t scratch;
    BSCRC32_GenerateCRC_2(&scratch, *id, 0);
    uint32_t key = scratch;
    if (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(self, CacheOf(self), key, id, extra, &result)) {
        do {
            BSTScatterTableBase_Rehash_CombatObjectBase_512(self);
        } while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(self, CacheOf(self), key, id, extra, &result));
    }
}

// @f4 0x14087d8a0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTTuple_CombatBehaviorChargingMovement_2 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTTuple_uchar_bool_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSTTuple_uchar(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTTuple_CombatBehaviorChargingMovement_2(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTTuple_uchar_bool_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSTTuple_uchar(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTTuple_CombatBehaviorChargingMovement_2

// @f4 0x14087dac0  game/ai/combat/CombatBehaviorTreeNode.h:33
namespace ns_CombatBehaviorTreeNode_SetName {

BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);  // BSFixedString's constructor from text
void BSFixedString_operator_assign_2(BSFixedString* string, const BSFixedString* other);  // sets the string from another
void BSFixedString_dtor(BSFixedString* string);                                  // BSFixedString's destructor

// src: reasoned name. An object with a name at +8.
struct CombatBehaviorTreeNode {
    void* unk00;               // 00
    BSFixedString Name;   // 08
    void SetName(const char* text);
};

// src: reasoned name. Sets the name from text, through a temporary BSFixedString.
void CombatBehaviorTreeNode::SetName(const char* apName)
{
    BSFixedString temporary;
    BSFixedString_operator_assign_2(&Name, BSFixedString_ctor_char(&temporary, apName));
    BSFixedString_dtor(&temporary);
}
}   // namespace ns_CombatBehaviorTreeNode_SetName

// @f4 0x14087dc00  bscore/BSTArray.inl:380
namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_SetSize {
struct CombatProblematicTargets_Target;  // CombatProblematicTargets::Target
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<CombatProblematicTargets::Target, BSTArrayHeapAllocator>
struct CombatProblematicTargets_TargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems_CombatProblematicTargets(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool CombatProblematicTargets_TargetArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 8  /* sizeof(CombatProblematicTargets::Target) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 8  /* sizeof(CombatProblematicTargets::Target) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems_CombatProblematicTargets(size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        BSTArray_ConstructDefaultItems_CombatProblematicTargets(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_SetSize

// @f4 0x14087dcb0  game/ai/combat/CombatSharedPath.inl:153
namespace ns_CombatSharedPathT_CombatCoveredPath_SetStates {
// src: reasoned name. An object set up by 0x1411dc520 that keeps a 32-bit value at +0xb8.
struct InitWithValueb8 {
    char unk00[0xb8];
    uint32_t value;  // b8
};

void CombatPath_SetState(InitWithValueb8* object, void* argument);  // sets up the object

// src: reasoned name (one instance of an initializer template). Sets the object up with the argument, then stores
// the value at +0xb8.
void CombatSharedPathT_CombatCoveredPath_SetStates(InitWithValueb8* object, void* aeState, uint32_t aeInternalState)
{
    CombatPath_SetState(object, aeState);
    object->value = aeInternalState;
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_SetStates

// @f4 0x14087dce0  game/ai/combat/CombatSharedPath.inl:153
namespace ns_CombatSharedPathT_CombatPath_SetStates {
// src: reasoned name. An object set up by 0x1411dc520 that keeps a 32-bit value at +0x80.
struct InitWithValue80 {
    char unk00[0x80];
    uint32_t value;  // 80
};

void CombatPath_SetState(InitWithValue80* object, void* argument);  // sets up the object

// src: reasoned name (one instance of an initializer template). Sets the object up with the argument, then stores
// the value at +0x80.
void CombatSharedPathT_CombatPath_SetStates(InitWithValue80* object, void* aeState, uint32_t aeInternalState)
{
    CombatPath_SetState(object, aeState);
    object->value = aeInternalState;
}
}   // namespace ns_CombatSharedPathT_CombatPath_SetStates

// @f4 0x14087ddb0  game/ai/combat/CombatBehaviorChargingMovement.h:127
namespace ns_CombatBehaviorContextChargingMovement_SetTimeUntilChargeRoarAllowed {
    struct CombatBehaviorContextChargingMovement { unsigned char unknown[0x40]; float value;
    void SetTimeUntilChargeRoarAllowed(float value);
};
extern const float AITimer_fTimer;

void CombatBehaviorContextChargingMovement::SetTimeUntilChargeRoarAllowed(float afTime)
{
    this->value = AITimer_fTimer + afTime;
}
}   // namespace ns_CombatBehaviorContextChargingMovement_SetTimeUntilChargeRoarAllowed

// @f4 0x14087dec0  game/ai/combat/CombatTunnelPath.inl:20
namespace ns_CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyCharge_Setup {
void CombatPathingSearchPolicyCharge_Setup();
float CombatTunnelPathController_CalculateTunnelCost(void* object);

class CombatPathingRequest;
struct CombatNavmeshSearch
{
    uint8_t unknown000[0x170];
    CombatPathingRequest* spRequest;
};

struct Object
{
    CombatNavmeshSearch* nested;
    uint8_t unknown008[0x50];
    float value058;
    uint8_t flag05c;
};

void CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyCharge_Setup(Object* object)
{
    CombatPathingSearchPolicyCharge_Setup();
    void* target = object->nested->spRequest;
    float result = CombatTunnelPathController_CalculateTunnelCost(target);
    object->flag05c = 0;
    object->value058 = result;
}
}   // namespace ns_CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyCharge_Setup

// @f4 0x14087def0  game/ai/combat/CombatTunnelPath.inl:20
namespace ns_CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyWithdraw_Setup {
uint64_t CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch();
float CombatTunnelPathController_CalculateTunnelCost(uint64_t);

float CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyWithdraw_Setup(uint64_t self)
{
    CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x170);
    const float callResult2 = CombatTunnelPathController_CalculateTunnelCost(value3);
    *reinterpret_cast<uint8_t*>(self + 0x24) = 0;
    *reinterpret_cast<float*>(self + 0x20) = callResult2;
    return callResult2;
}
}   // namespace ns_CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyWithdraw_Setup

// @f4 0x14087df30  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14087df40  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatBehaviorChargingMovement {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorChargingMovement(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 288, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorChargingMovement

// @f4 0x14087df50  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14087df60  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 232, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14087df70  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14087df80  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 200, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14087df90  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14087dfa0  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 144, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14087dfb0  game/ai/combat/CombatPath.h:302
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatPathingGoalPolicyCharge()
{
}

// @f4 0x14087dfc0  game/ai/combat/CombatPath.h:302
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatPathingGoalPolicyWithdraw()
{
}

// @f4 0x14087dfd0  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge()
{
}

// @f4 0x14087dfe0  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw()
{
}

// @f4 0x14087dff0  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge()
{
}

// @f4 0x14087e000  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw()
{
}

// @f4 0x14087e010  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge()
{
}

// @f4 0x14087e020  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw()
{
}

// @f4 0x14087e030  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge()
{
}

// @f4 0x14087e040  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw()
{
}

// @f4 0x14087e050  game/ai/combat/combatpathingrequestgeneric.inl:30
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyCharge {
// Sets up a combat navmesh search for a charge request: after the base request's setup succeeds, the request's goal
// and search policy data are copied into the search's own policies (each one only when the search has it).
// Names from the PDB (src: PDB 1.10.155): CombatPathingRequestGeneric with SetupSearch, GoalData and SearchData,
// CombatPathingRequest::SetupSearch, CombatNavmeshSearch's GetGoalPolicy and GetSearchPolicy, the two policies'
// assignment operators (the callees in comments; they keep their placeholders); class names also from RTTI. The
// types are private stand-ins until include/ has them, with offset names for the ranges this function does not touch.

// src: PDB 1.10.155 (size)
class CombatPathingGoalPolicyCharge
{
public:
    CombatPathingGoalPolicyCharge& CombatPathingGoalPolicyCharge_operator_assign(const CombatPathingGoalPolicyCharge& other);   // operator=

    uint8_t unknown000[0x38];
};

// src: PDB 1.10.155 (size)
class CombatPathingSearchPolicyCharge
{
public:
    void CombatPathingSearchPolicyCharge_operator_assign(const CombatPathingSearchPolicyCharge& other);   // operator=

    uint8_t unknown000[0x58];
};

// src: RTTI
class CombatNavmeshSearch
{
public:
    CombatPathingGoalPolicyCharge* GetGoalPolicy();     // GetGoalPolicy<CombatPathingGoalPolicyCharge>
    CombatPathingSearchPolicyCharge* GetSearchPolicy();   // GetSearchPolicy<CombatPathingSearchPolicyCharge>
};

// src: RTTI
class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();

    bool SetupSearch(CombatNavmeshSearch* search);   // CombatPathingRequest::SetupSearch

    uint8_t unknown008[0x160];
};

// src: PDB 1.10.155 (class template, members and function)
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest
{
public:
    virtual bool SetupSearch(CombatNavmeshSearch* search);

    GoalPolicy   GoalData;     // 168
    SearchPolicy SearchData;   // 1A0
};

template <>
bool CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::SetupSearch(
    CombatNavmeshSearch* apSearch)
{
    bool result = CombatPathingRequest::SetupSearch(apSearch);
    if (result)
    {
        CombatPathingGoalPolicyCharge* goalPolicy = apSearch->GetGoalPolicy();
        if (goalPolicy)
            goalPolicy->CombatPathingGoalPolicyCharge_operator_assign(GoalData);
        CombatPathingSearchPolicyCharge* searchPolicy = apSearch->GetSearchPolicy();
        if (searchPolicy)
            searchPolicy->CombatPathingSearchPolicyCharge_operator_assign(SearchData);
    }
    return result;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyCharge

// @f4 0x14087e0c0  game/ai/combat/combatpathingrequestgeneric.inl:30
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyWithdraw {

struct Quad {
    uint32_t e, f, g, h;
};

class CombatPathingGoalPolicyWithdraw {
public:
    uint64_t a;
    NiPoint3 pos;
    Quad quad;
    uint32_t pad;
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint64_t a, b, c;
    uint32_t d;
};

class CombatNavmeshSearch {
public:
    template <class T> T* GetGoalPolicy();
    template <class T> T* GetSearchPolicy();
};

class CombatPathingRequest {
public:
    bool SetupSearch(CombatNavmeshSearch* apSearch);
    char pad[0x168];
};

class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    bool CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyWithdraw(CombatNavmeshSearch* apSearch);

    CombatPathingGoalPolicyWithdraw GoalData;       // 0x168
    CombatPathingSearchPolicyWithdraw SearchData;   // 0x190
};

bool CombatPathingRequestGeneric::CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyWithdraw(CombatNavmeshSearch* apSearch)
{
    bool result = SetupSearch(apSearch);
    if (result)
    {
        CombatPathingGoalPolicyWithdraw* goal = apSearch->GetGoalPolicy<CombatPathingGoalPolicyWithdraw>();
        if (goal)
        {
            goal->a = GoalData.a;
            goal->pos = GoalData.pos;
            goal->quad = GoalData.quad;
        }
        CombatPathingSearchPolicyWithdraw* search = apSearch->GetSearchPolicy<CombatPathingSearchPolicyWithdraw>();
        if (search)
        {
            search->a = SearchData.a;
            search->b = SearchData.b;
            search->c = SearchData.c;
            search->d = SearchData.d;
        }
    }
    return result;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyWithdraw

// @f4 0x14087e190  bscore/bstbtree.h:883
// Opens a gap at index first in two parallel arrays by shifting [first, last) up one slot.

void BSTBTreePolicy_ShiftRight_CombatNavmeshSearchNode(void* owner, unsigned int first, unsigned int last)
{
    struct SlotEntry
    {
        unsigned long long key;
        unsigned long long value;
    };
    struct SlotTable
    {
        SlotEntry entries[84];
        unsigned long long header;
        void* refs[84];
    };

    SlotTable* table = static_cast<SlotTable*>(owner);
    unsigned int count = last - first;
    if (count != 0) {
        memmove_s(table->entries + first + 1, count * sizeof(SlotEntry), table->entries + first, count * sizeof(SlotEntry));
        memmove_s(table->refs + first + 1, count * sizeof(void*), table->refs + first, count * sizeof(void*));
    }
}

// @f4 0x14087e3e0  game/ai/combat/CombatSharedPath.inl:119
namespace ns_CombatSharedPathT_CombatCoveredPath_Start {
struct ProcessOptions
{
    uintptr_t unknown0;
    uintptr_t unknown8;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    uintptr_t unknowna0;
    uintptr_t unknowna8;
    uintptr_t unknownb0;
    uintptr_t unknownb8;
    uintptr_t unknownc0;
    uintptr_t unknownc8;
    uintptr_t unknownd0;
    uintptr_t unknownd8;
    uintptr_t unknowne0;
    uintptr_t unknowne8;
    uintptr_t unknownf0;
    uintptr_t unknownf8;
    uintptr_t unknown100;
    uintptr_t unknown108;
    uintptr_t unknown110;
    uintptr_t unknown118;
    uintptr_t unknown120;
    uintptr_t unknown128;
    uintptr_t unknown130;
    uintptr_t unknown138;
    uint32_t unknown140;
    uint32_t flags;

    bool AllowsModeTwo() const
    {
        const uint8_t lowFlags = *&flags;
        return (static_cast<uint8_t>(flags >> 1) & 1) && (lowFlags & 1);
    }
};

struct ProcessController
{
    virtual void Unknown0();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void Unknown8();
    virtual void Unknown9();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual ProcessOptions* GetOptions();
    virtual void GetPathingRequest();
    virtual void GetPathType();
    virtual void GetRequestType();
    virtual void BuildRequest();
    virtual void UpdateDestination();
    virtual void SetupDestination();
    virtual void SetupRequest();
    virtual void StartRequest();
    virtual void Prepare();
    uintptr_t unknown08;
    uint32_t hActor_iBits;
    uint32_t type;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    uintptr_t unknowna0;
    uintptr_t unknowna8;
    uintptr_t unknownb0;
    uint32_t state;

    void CombatSharedPathT_CombatCoveredPath_Start();
};

void CombatPath_SetState(ProcessController* controller, uint32_t mode);
void CombatCoveredPath_Start(ProcessController* controller);
void CombatSharedPathT_CombatCoveredPath_BeginPath(ProcessController* controller);

void ProcessController::CombatSharedPathT_CombatCoveredPath_Start()
{
    if (state == 0)
    {
        if (type - 5 > 1)
            Prepare();

        CombatPath_SetState(this, type == 2 && GetOptions()->AllowsModeTwo() ? 2 : 1);
        state = 7;
    }
    else if (state == 2)
        CombatCoveredPath_Start(this);
    else
        CombatSharedPathT_CombatCoveredPath_BeginPath(this);
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_Start

// @f4 0x14087e470  game/ai/combat/CombatSharedPath.inl:119
namespace ns_CombatSharedPathT_CombatPath_Start {
// addr: 0x14087e470
// src: reasoned, name from PC_PDB_2019 0x14087e470
// CombatSharedPathT<CombatPath>::Start

extern "C" void CombatPath_SetState(void* pPath, int eState);
extern "C" void CombatPath_Start(void* pPath);
extern "C" void CombatSharedPathT_CombatPath_BeginPath(void* pPath);

struct PathingRequest {
    uint8_t m_pad000[0x144];
    uint32_t uiFlags;
};

struct LocalCombatPath {
    virtual void V00() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetObjectType() = 0;
    virtual void SaveGame() = 0;
    virtual void LoadGame() = 0;
    virtual void Update() = 0;
    virtual void Queue() = 0;
    virtual void Start() = 0;
    virtual void V08() = 0;
    virtual void V09() = 0;
    virtual void GetPathDistance() = 0;
    virtual void CheckFinalPathSegment() = 0;
    virtual void CalculatePathLocation() = 0;
    virtual void V13() = 0;
    virtual void V14() = 0;
    virtual void SetAccelerationDecelerationMult() = 0;
    virtual void GetPathRequest() = 0;
    virtual PathingRequest* GetPathingRequest() = 0;
    virtual void V18() = 0;
    virtual void GetPathType() = 0;
    virtual void GetRequestType() = 0;
    virtual void BuildRequest() = 0;
    virtual void UpdateDestination() = 0;
    virtual void SetupDestination() = 0;
    virtual void SetupRequest() = 0;
    virtual void StartRequest() = 0;
    virtual void Reset() = 0;

    uint8_t m_pad008[0x0C];
    int32_t eState;
    uint8_t m_pad018[0x68];
    int32_t eInternalState;
    int32_t InternalFlags;
};

void CombatSharedPathT_CombatPath_Start(LocalCombatPath* self)
{
    int32_t eInternal = self->eInternalState;
    if (eInternal == 0) {
        if ((uint32_t)(self->eState - 5) > 1) {
            self->Reset();
        }
        PathingRequest* pRequest;
        if (self->eState == 2 && (pRequest = self->GetPathingRequest(), (bool)((pRequest->uiFlags >> 1) & 1)) && (bool)(pRequest->uiFlags & 1)) {
            CombatPath_SetState(self, 2);
        } else {
            CombatPath_SetState(self, 1);
        }
        self->eInternalState = 7;
    } else if (eInternal == 2) {
        CombatPath_Start(self);
    } else {
        CombatSharedPathT_CombatPath_BeginPath(self);
    }
}
}   // namespace ns_CombatSharedPathT_CombatPath_Start

// @f4 0x14087e9e0  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyCharge(void*, void*);

void* CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyCharge(rcx + 272, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14087e9f0  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyWithdraw(void*, void*);

void* CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyWithdraw(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14087ea00  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyCharge(void*, void*);

void* CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyCharge(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14087ea10  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyWithdraw(void*, void*);

void* CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyWithdraw(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14087ea20  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyCharge(void*, void*);

void* CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyCharge(rcx + 184, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14087ea30  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyWithdraw(void*, void*);

void* CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyWithdraw(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14087ea40  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
void CombatPathRequest_Start_CombatPathingGoalPolicyCharge(void* apA, void* apB);

void CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(char* apThis)
{
	CombatPathRequest_Start_CombatPathingGoalPolicyCharge(apThis + 0x80, apThis);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14087ea50  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyWithdraw(void*, void*);

void* CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyWithdraw(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14087ea60  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel {
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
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
    virtual bool Check(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* target;              // 118
    char unk120[0x50];
    CombatPathingRequest* checker;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel(OrCheckOwner* owner)
{
    bool result = owner->target != 0;
    if (!result && owner->checker->Check(owner)) {
        result = true;
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel

// @f4 0x14087eab0  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge {
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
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
    virtual bool Check(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* target;              // 118
    char unk120[0x50];
    CombatPathingRequest* checker;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge(OrCheckOwner* owner)
{
    bool result = owner->target != 0;
    if (!result && owner->checker->Check(owner)) {
        result = true;
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge

// @f4 0x14087eb00  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel {
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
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
    virtual bool Check(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* target;              // 118
    char unk120[0x50];
    CombatPathingRequest* checker;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel(OrCheckOwner* owner)
{
    bool result = owner->target != 0;
    if (!result && owner->checker->Check(owner)) {
        result = true;
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel

// @f4 0x14087eb50  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw {
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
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
    virtual bool Check(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* target;              // 118
    char unk120[0x50];
    CombatPathingRequest* checker;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw(OrCheckOwner* owner)
{
    bool result = owner->target != 0;
    if (!result && owner->checker->Check(owner)) {
        result = true;
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw

// @f4 0x14087ebc0  bscore/BSTArray.inl:1300
namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Swap {
// src: reasoned name. One 0x28-byte item of the array.
struct SwappedItem28 {
    char unk[0x28];
};

// src: reasoned name. The array's block of 0x28-byte items.
struct SwappedItemArray {
    SwappedItem28* items;  // 00
};

void BSTArrayInternal_SwapElements(void* first, void* second, void* scratch, uint32_t size);  // swaps two blocks of the size

// src: reasoned name (one instance of a swap template). Swaps the items at the two indices through a scratch item.
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Swap(SwappedItemArray* array, uint32_t aiIndex1, uint32_t aiIndex2)
{
    SwappedItem28 scratch;
    BSTArrayInternal_SwapElements(&array->items[aiIndex1], &array->items[aiIndex2], &scratch, sizeof(SwappedItem28));
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Swap

// @f4 0x14087ec00  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_CombatNavmeshSearchNode_40_Swap {
void BSTArrayInternal_SwapElements(void* first, void* second, void* temporary, uint32_t itemSize);  // swaps two items through the temporary

// src: reasoned name (one instance of a BSTArray template). Swaps two 0x28-byte items, using a temporary on the
// stack.
void BSTArrayInternal_SwapItems_CombatNavmeshSearchNode_40_Swap(void* apItem1, void* apItem2)
{
    char tempBuffer[0x28];
    BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 0x28);
}
}   // namespace ns_BSTArrayInternal_SwapItems_CombatNavmeshSearchNode_40_Swap

// @f4 0x14087ec70  game/ai/combat/CombatEvent.h:118
// A pair of spin locks to swap.  src: PC_PDB_2019
class CombatAutoSwapSpinlocks
{
public:
    BSSpinLock* pSpinLock1;   // 0x00
    BSSpinLock* pSpinLock2;   // 0x08

    void Unlock();
};

// src: PC_PDB_2019 0x14087ec70
void CombatAutoSwapSpinlocks::Unlock()
{
    if (pSpinLock1 != NULL && pSpinLock2 != NULL)
    {
        pSpinLock2->Unlock();
        pSpinLock1->Lock();
        pSpinLock1 = NULL;
        pSpinLock2 = NULL;
    }
}

// @f4 0x14087eef0  game/ai/combat/CombatBehaviorFlowControl.inl:217
namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_Update {
#pragma warning(disable:4800)

// src: PC_PDB_2019 0x14087eef0
// CombatBehaviorDynamicSelector<ConditionalChildSelector>::Update

class CombatBehaviorThread;

class CombatBehavior {
protected:
    void StartChildThread(CombatBehaviorThread* thread, unsigned int childIndex, bool force) const;
};

class CombatBehaviorNode : public CombatBehavior {
};

class ConditionalChildSelector {
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode* node, unsigned int index) const;
};

class CombatBehaviorThread {
public:
    void Ascend();
    void Abort();
    void SetFailed(bool failed);

    char reserved0[0x138];
    CombatBehaviorTreeNode* pActiveChild;
    char reserved1[8];
    unsigned int uiStatus;
    char reserved2[4];
    unsigned int uiFlags;
};

struct AITimer {
    float fTime;
    float fInterval;

    void Set(float time, float interval) { fTime = time; fInterval = interval; }
};

extern float AITimer_fTimer;
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class Selector>
class CombatBehaviorDynamicSelector : public CombatBehaviorNode, public Selector {
public:
    CombatBehaviorThread* pChildThread;
    unsigned int uiCurrentChild;
    float fInterval;
    AITimer UpdateTimer;

    void Update();
};

// src: PC_PDB_2019 0x14087eef0
void CombatBehaviorDynamicSelector<ConditionalChildSelector>::Update()
{
    CombatBehaviorThread* current = CombatBehaviorController_pCurrentThread;
    if (pChildThread->pActiveChild == 0) {
        unsigned int status = pChildThread->uiStatus;
        if (status == 2) {
            if (uiCurrentChild != (unsigned int)-1) {
                StartChildThread(pChildThread, uiCurrentChild, true);
                UpdateTimer.Set(AITimer_fTimer, fInterval);
            } else {
                current->SetFailed(true);
                current->Ascend();
            }
            return;
        }
        if (status == 1) {
            current->SetFailed(static_cast<bool>(status));
        }
        CombatBehaviorController_pCurrentThread->Ascend();
        return;
    }

    if (AITimer_fTimer - UpdateTimer.fTime >= UpdateTimer.fInterval) {
        if (pChildThread->uiStatus == 2) {
            return;
        }
        unsigned int selected = ConditionalChildSelector::SelectChild(current->pActiveChild, (unsigned int)-1);
        if (selected != uiCurrentChild) {
            uiCurrentChild = selected;
            pChildThread->Abort();
            CombatBehaviorController_pCurrentThread->uiFlags |= 1u;
        } else {
            UpdateTimer.Set(AITimer_fTimer, fInterval);
        }
    }
}
}   // namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_Update

// @f4 0x14087f010  game/ai/combat/CombatBehaviorFlowControl.inl:97
namespace ns_CombatBehaviorFallbackSelector_NextChildSelector_Update {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object this test reads (+0x148).
struct ThreadStateMode {
    char unk000[0x148];
    uint32_t mode;  // 148
};

void CombatBehaviorThread_SetFailed(ThreadState* state, bool flag);  // the first step
void CombatBehaviorThread_Ascend(ThreadState* state);  // the second step
void CombatBehaviorFallbackSelector_NextChildSelector_Enter(void* object);  // the follow-up in mode 1

// src: reasoned name (one instance of a template). In mode 1 runs the first step (false) and hands the object to
// 0x14086ed10; otherwise runs the second step on the state.
void CombatBehaviorFallbackSelector_NextChildSelector_Update(void* object)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    if (reinterpret_cast<ThreadStateMode*>(state)->mode != 1) {
        CombatBehaviorThread_Ascend(state);
    } else {
        CombatBehaviorThread_SetFailed(state, false);
        CombatBehaviorFallbackSelector_NextChildSelector_Enter(object);
    }
}
}   // namespace ns_CombatBehaviorFallbackSelector_NextChildSelector_Update

// @f4 0x14087f060  game/ai/combat/CombatBehaviorTreeNode.inl:199
namespace ns_CombatBehaviorTreeNodeExecuteFunction_Update_float {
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
class BehaviorBaseA {};
class BehaviorBaseB {};
template<class Context, class F, class A> class CombatBehaviorMemberFunc1 {
public:
    F Function;
    A Arg1;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class E> class CombatBehaviorTreeNodeExecuteFunction : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual void Update(CombatBehaviorThread* apThread) const;
};
// src: PC_PDB_2019 0x14087f060
template<>
void CombatBehaviorTreeNodeExecuteFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBehaviorContextChargingMovement, void (CombatBehaviorContextChargingMovement::*)(float), float> > >::Update(CombatBehaviorThread* apThread) const {
    const void* pNode = apThread->pActiveNode;
    (CurrentBehaviorContext<CombatBehaviorContextChargingMovement>()->*Value.Expression.Function)(Value.Expression.Arg1);
    if (pNode == apThread->pActiveNode)
        apThread->Ascend();
}
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_Update_float

// @f4 0x14087f0f0  game/ai/combat/CombatBehaviorTreeNode.inl:199
namespace ns_CombatBehaviorTreeNodeExecuteFunction_Update_CombatBehaviorMemberFunc {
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
class BehaviorBaseA {};
class BehaviorBaseB {};
template<class Context, class F> class CombatBehaviorMemberFunc {
public:
    F Function;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class E> class CombatBehaviorTreeNodeExecuteFunction : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual void Update(CombatBehaviorThread* apThread) const;
};
// src: PC_PDB_2019 0x14087f0f0
template<>
void CombatBehaviorTreeNodeExecuteFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement, void (CombatBehaviorContextChargingMovement::*)()> > >::Update(CombatBehaviorThread* apThread) const {
    const void* pNode = apThread->pActiveNode;
    (CurrentBehaviorContext<CombatBehaviorContextChargingMovement>()->*Value.Expression.Function)();
    if (pNode == apThread->pActiveNode)
        apThread->Ascend();
}
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_Update_CombatBehaviorMemberFunc

// @f4 0x14087f180  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChildSelector_RandomChanceChildSelector {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChildSelector_RandomChanceChildSelector()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChildSelector_RandomChanceChildSelector

// @f4 0x14087f1b0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorDynamicSelector {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorDynamicSelector_ConditionalChildSelector_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorDynamicSelector(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorDynamicSelector(BehaviorThread* apThread)
{
    CombatBehaviorDynamicSelector_ConditionalChildSelector_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorDynamicSelector

// @f4 0x14087f1c0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFallbackSelector_NextChildSelector {
struct SelectorRecord
{
    uint32_t state;
    int32_t childIndex;
};

struct CombatBehaviorThread
{
    unsigned char* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    unsigned char recordState[0x110];
    uint32_t uiStackPosition;
};

struct BehaviorChildArray;

struct BehaviorSaveRegistry
{
    unsigned char registryState[0x138];
    BehaviorChildArray* children;
    void* activeChild;
    uint32_t mode;
};

extern __declspec(thread) BehaviorSaveRegistry* CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(BehaviorSaveRegistry* registry);
void CombatBehaviorThread_SetFailed(BehaviorSaveRegistry* registry, bool release);
void CombatBehaviorFallbackSelector_NextChildSelector_Enter(SelectorRecord* record);

struct FallbackSelector
{
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFallbackSelector_NextChildSelector(CombatBehaviorThread& buffer);
};

void FallbackSelector::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFallbackSelector_NextChildSelector(CombatBehaviorThread& apThread)
{
    SelectorRecord* record = reinterpret_cast<SelectorRecord*>(apThread.Stack_pBuffer + apThread.uiStackPosition);
    BehaviorSaveRegistry* registry = CombatBehaviorController_pCurrentThread;
    if (registry->mode != 1)
        return CombatBehaviorThread_Ascend(registry);

    CombatBehaviorThread_SetFailed(registry, false);
    return CombatBehaviorFallbackSelector_NextChildSelector_Enter(record);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFallbackSelector_NextChildSelector

// @f4 0x14087f220  game/ai/combat/CombatBehaviorTreeNode.inl:38
void CombatBehaviorAOEAttack_Update(unsigned char* apData);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_Update(void* apUnused, unsigned char** appBase)
{
	CombatBehaviorAOEAttack_Update(*appBase + ((fields::CombatBehaviorThread *)appBase)->uiStackPosition);
}

// @f4 0x14087f230  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_Update {
void CombatBehaviorAdvance_Update(unsigned char* apData);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_Update(void* apUnused, unsigned char** apThread)
{
	CombatBehaviorAdvance_Update(*apThread + ((fields::CombatBehaviorThread *)apThread)->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_Update

// @f4 0x14087f240  game/ai/combat/CombatBehaviorTreeNode.inl:38
void CombatBehaviorAnimate_Update(unsigned char* apData);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_Update(void* apUnused, unsigned char** appBase)
{
	CombatBehaviorAnimate_Update(*appBase + ((fields::CombatBehaviorThread *)appBase)->uiStackPosition);
}

// @f4 0x14087f250  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorBackoff_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Update(BehaviorThread* apThread)
{
    CombatBehaviorBackoff_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Update

// @f4 0x14087f260  game/ai/combat/CombatBehaviorTreeNode.inl:38
void CombatBehaviorChargePast_Update(unsigned char* apData);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_Update(void* apUnused, unsigned char** appBase)
{
	CombatBehaviorChargePast_Update(*appBase + ((fields::CombatBehaviorThread *)appBase)->uiStackPosition);
}

// @f4 0x14087f270  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorCircle_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Update(BehaviorThread* apThread)
{
    CombatBehaviorCircle_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Update

// @f4 0x14087f280  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFallback_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Update(BehaviorThread* apThread)
{
    CombatBehaviorFallback_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Update

// @f4 0x14087f290  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFlipDynamicObject_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_Update(BehaviorThread* apThread)
{
    CombatBehaviorFlipDynamicObject_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_Update

// @f4 0x14087f2a0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_Update {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_Update()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_Update

// @f4 0x14087f2d0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorIdle_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_Update(BehaviorThread* apThread)
{
    CombatBehaviorIdle_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_Update

// @f4 0x14087f2e0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorRepeat_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_Update(BehaviorThread* apThread)
{
    CombatBehaviorRepeat_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_Update

// @f4 0x14087f2f0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAdvance_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Update(BehaviorThread* apThread)
{
    CombatBehaviorAdvance_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Update

// @f4 0x14087f300  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSequence_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_Update(BehaviorThread* apThread)
{
    CombatBehaviorSequence_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_Update

// @f4 0x14087f310  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_Update {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_Update()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_Update

// @f4 0x14087f340  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSideswipe_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Update(BehaviorThread* apThread)
{
    CombatBehaviorSideswipe_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Update

// @f4 0x14087f350  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSprintAway_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Update(BehaviorThread* apThread)
{
    CombatBehaviorSprintAway_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Update

// @f4 0x14087f360  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSurround_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Update(BehaviorThread* apThread)
{
    CombatBehaviorSurround_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Update

// @f4 0x14087f370  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorWithdraw_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_Update(BehaviorThread* apThread)
{
    CombatBehaviorWithdraw_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_Update

// @f4 0x14087f380  game/ai/combat/CombatSharedPath.inl:94
namespace ns_CombatSharedPathT_CombatCoveredPath_Update {
uint64_t CombatCoveredPath_Update(uint64_t);
uint64_t CombatPath_SetLastState(uint64_t, uint32_t);
uint64_t CombatSharedPathT_CombatCoveredPath_UpdateQueuedPath(uint64_t);
uint64_t CombatPath_SetState(uint64_t, uint32_t);
uint64_t CombatSharedPathT_CombatCoveredPath_UpdatePartnerSearch(uint64_t);
uint64_t CombatSharedPathT_CombatCoveredPath_UpdatePartner(uint64_t);
uint64_t CombatSharedPathT_CombatCoveredPath_UpdatePath(uint64_t);

void CombatSharedPathT_CombatCoveredPath_Update(uint64_t self)
{
    const uint32_t value91 = *reinterpret_cast<const uint32_t*>(self + 0x14);
    if (!(static_cast<uint32_t>(static_cast<uint64_t>(value91) - 0x4) <= 2)) {
        CombatPath_SetLastState(self, value91);
        const uint32_t value301 = *reinterpret_cast<const uint32_t*>(self + 0xb8);
        if (!(value301 != 2)) {
            CombatSharedPathT_CombatCoveredPath_UpdatePath(self);
        } else {
            if (!(((value301 + 0xfffffff9u) & 0xfffffffdu) == 0)) {
                const uint64_t value641 = *reinterpret_cast<const uint64_t*>(self + 0x98);
                if (!(value641 == 0)) {
                    CombatSharedPathT_CombatCoveredPath_UpdatePartner(self);
                } else {
                    const uint64_t value841 = *reinterpret_cast<const uint64_t*>(self + 0x78);
                    if (!(value841 == 0)) {
                        CombatSharedPathT_CombatCoveredPath_UpdatePartnerSearch(self);
                    } else {
                        CombatPath_SetState(self, 6);
                        *reinterpret_cast<uint32_t*>(self + 0xb8) = 6;
                    }
                }
            } else {
                CombatSharedPathT_CombatCoveredPath_UpdateQueuedPath(self);
            }
        }
    } else {
        if (!(value91 != 4)) {
            CombatCoveredPath_Update(self);
        }
    }
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_Update

// @f4 0x14087f430  game/ai/combat/CombatSharedPath.inl:94
namespace ns_CombatSharedPathT_CombatPath_Update {
struct PathSegment;

struct SharedCombatPath
{
    void* virtualFunctions;
    uint64_t unknown08;
    uint32_t unknown10;
    uint32_t state;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    PathSegment* firstSegment;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    PathSegment* nextSegment;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint32_t phase;
};

void CombatPath_SetLastState(SharedCombatPath* path, uint32_t state);
void CombatPath_SetState(SharedCombatPath* path, uint32_t state);
void CombatSharedPathT_CombatPath_UpdatePath(SharedCombatPath* path);
void CombatSharedPathT_CombatPath_UpdateQueuedPath(SharedCombatPath* path);
void CombatSharedPathT_CombatPath_UpdatePartner(SharedCombatPath* path);
void CombatSharedPathT_CombatPath_UpdatePartnerSearch(SharedCombatPath* path);
void CombatPath_Update(SharedCombatPath* path);

void CombatSharedPathT_CombatPath_Update(SharedCombatPath* path)
{
    uint32_t state = path->state;
    // Advance the path only outside states 4 through 6.
    if (state - 4 > 2)
    {
        CombatPath_SetLastState(path, state);
        if (path->phase == 2)
        {
            return CombatSharedPathT_CombatPath_UpdatePath(path);
        }
        if (path->phase == 7 || path->phase == 9)
        {
            return CombatSharedPathT_CombatPath_UpdateQueuedPath(path);
        }
        if (path->nextSegment)
        {
            return CombatSharedPathT_CombatPath_UpdatePartner(path);
        }
        if (path->firstSegment)
        {
            return CombatSharedPathT_CombatPath_UpdatePartnerSearch(path);
        }
        CombatPath_SetState(path, 6);
        path->phase = 6;
    }
    else if (state == 4)
    {
        return CombatPath_Update(path);
    }
}
}   // namespace ns_CombatSharedPathT_CombatPath_Update

// @f4 0x14087f540  game/ai/combat/CombatBehaviorTreeNode.inl:271
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextChargingMovement {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

void CombatBehaviorContextChargingMovement_Update(void* argument);  // the call made with the state installed

// src: reasoned name (one instance of a template; the first parameter is unused). Installs the given state object
// for this thread, calls 0x1408467a0 with the argument and puts the previous state back.
void CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextChargingMovement(void* owner, ThreadState* apThread, void* apContext)
{
    ThreadState* saved = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_pCurrentThread = apThread;
    CombatBehaviorContextChargingMovement_Update(apContext);
    CombatBehaviorController_pCurrentThread = saved;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextChargingMovement

// @f4 0x14087f590  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

void CombatPathT_UpdateDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown0d0, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14087f5e0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorChargingMovement {
struct Object
{
    uint8_t unknown000[0x14];
    uint32_t state;
    uint8_t unknown018[0x20];
    uint8_t flags;
};

void CombatPath_Restart(Object* object);
void CombatPath_SetState(Object* object, int value);

void CombatPathT_UpdateDestination_CombatBehaviorChargingMovement(Object* object)
{
    int value;
    if (object->state == 2 && (object->flags & 1))
        value = 2;
    else
        value = 0;

    switch (value)
    {
    case 1:
        CombatPath_SetState(object, 6);
        return;
    case 2:
        CombatPath_Restart(object);
        return;
    default:
        return;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorChargingMovement

// @f4 0x14087f610  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x98];
    uint8_t unknown098;
};

void CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown098, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14087f660  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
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

void CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14087f690  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown078, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14087f6e0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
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

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14087f710  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown040, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14087f760  game/ai/combat/CombatPath.inl:21
class CombatPathWithdraw
{
public:
    const void* const* vtable;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;

    int GetResult() const
    {
        if (state == 2 && (flags & 1))
            return 2;
        return 0;
    }

    void CombatPath_Restart();
    void CombatPath_SetState(int status);
    void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw();
};

// Finishes or fails the path request depending on the search result.
void CombatPathWithdraw::CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw()
{
    switch (GetResult())
    {
    case 1:
        CombatPath_SetState(6);
        break;
    case 2:
        CombatPath_Restart();
        break;
    }
}

// @f4 0x140881f10  game/ai/combat/CombatBehaviorFlowControl.inl:65
namespace ns_CombatBehaviorChildSelector_ConditionalChildSelector_Validate {
bool CombatBehaviorNode_Validate(void* apThis);
bool ConditionalChildSelector_Validate(void* apThis);

bool CombatBehaviorChildSelector_ConditionalChildSelector_Validate(void* apNode)
{
	bool bA = CombatBehaviorNode_Validate(apNode);
	if (!ConditionalChildSelector_Validate(apNode))
		bA = false;
	return bA;
}
}   // namespace ns_CombatBehaviorChildSelector_ConditionalChildSelector_Validate

// @f4 0x140881f60  game/ai/combat/CombatBehaviorFlowControl.inl:65
namespace ns_CombatBehaviorChildSelector_RandomChanceChildSelector_Validate {
bool CombatBehaviorNode_Validate(void* apThis);
bool RandomChanceChildSelector_Validate(void* apThis);

bool CombatBehaviorChildSelector_RandomChanceChildSelector_Validate(void* apNode)
{
	bool bA = CombatBehaviorNode_Validate(apNode);
	if (!RandomChanceChildSelector_Validate(apNode))
		bA = false;
	return bA;
}
}   // namespace ns_CombatBehaviorChildSelector_RandomChanceChildSelector_Validate

// @f4 0x140881fa0  game/ai/combat/CombatBehaviorFlowControl.h:122
namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_Validate {
bool CombatBehaviorNode_Validate(void* apThis);
bool ConditionalChildSelector_Validate(void* apThis);

bool CombatBehaviorDynamicSelector_ConditionalChildSelector_Validate(void* apNode)
{
	bool bA = CombatBehaviorNode_Validate(apNode);
	if (!ConditionalChildSelector_Validate(apNode))
		bA = false;
	return bA;
}
}   // namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_Validate

// @f4 0x140881ff0  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc {

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc(const CombatBehaviorTreeNode* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc(const CombatBehaviorTreeNode* apNode) const
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc

// @f4 0x140882000  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1 {

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1(const CombatBehaviorTreeNode* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1(const CombatBehaviorTreeNode* apNode) const
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1

// @f4 0x140882010  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement {

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement(const CombatBehaviorTreeNode* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement(const CombatBehaviorTreeNode* apNode) const
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement

// @f4 0x140882020  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement_2 {

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement_2(const CombatBehaviorTreeNode* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement_2(const CombatBehaviorTreeNode* apNode) const
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement_2

// @f4 0x140882030  game/ai/combat/CombatBehaviorTreeNode.inl:319
namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextChargingMovement {

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextChargingMovement(const CombatBehaviorTreeNode* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextChargingMovement(const CombatBehaviorTreeNode* apNode) const
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextChargingMovement

// @f4 0x140882040  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChildSelector_RandomChanceChildSelector {
// CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChildSelector_RandomChanceChildSelector: a filter's test of an object: true when both CombatBehaviorNode_Validate and RandomChanceChildSelector_Validate accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool CombatBehaviorNode_Validate(TestedObject* object);
bool RandomChanceChildSelector_Validate(TestedObject* object);

struct ObjectFilter
{
    bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChildSelector_RandomChanceChildSelector(TestedObject* object);
};

bool ObjectFilter::CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChildSelector_RandomChanceChildSelector(TestedObject* apNode)
{
    bool accepted = CombatBehaviorNode_Validate(apNode);
    if (!RandomChanceChildSelector_Validate(apNode))
        accepted = false;
    return accepted;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChildSelector_RandomChanceChildSelector

// @f4 0x140882080  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorDynamicSelector {
// CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorDynamicSelector: a filter's test of an object: true when both CombatBehaviorNode_Validate and ConditionalChildSelector_Validate accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool CombatBehaviorNode_Validate(TestedObject* object);
bool ConditionalChildSelector_Validate(TestedObject* object);

struct ObjectFilter
{
    bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorDynamicSelector(TestedObject* object);
};

bool ObjectFilter::CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorDynamicSelector(TestedObject* apNode)
{
    bool accepted = CombatBehaviorNode_Validate(apNode);
    if (!ConditionalChildSelector_Validate(apNode))
        accepted = false;
    return accepted;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorDynamicSelector

// @f4 0x1408820c0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFallbackSelector_NextChildSelector {
extern void CombatBehaviorNode_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFallbackSelector_NextChildSelector(void*, void* apNode)
{
    CombatBehaviorNode_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFallbackSelector_NextChildSelector

// @f4 0x1408820d0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_Validate(void*, void* apNode)
{
    CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_Validate

// @f4 0x1408820e0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_Validate(void*, void* apNode)
{
    CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_Validate

// @f4 0x1408820f0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_Validate(void*, void* apNode)
{
    CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_Validate

// @f4 0x140882100  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Validate(void*, void* apNode)
{
    CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Validate

// @f4 0x140882110  game/ai/combat/CombatBehaviorTreeNode.h:89
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}

// @f4 0x140882120  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Validate(void*, void* apNode)
{
    CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Validate

// @f4 0x140882130  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Validate(void*, void* apNode)
{
    CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Validate

// @f4 0x140882140  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFlipDynamicObject {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFlipDynamicObject(void*, void* apNode)
{
    CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFlipDynamicObject

// @f4 0x140882150  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_Validate(void*, void* apNode)
{
    CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_Validate

// @f4 0x140882160  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_Validate(void*, void* apNode)
{
    CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_Validate

// @f4 0x140882170  game/ai/combat/CombatBehaviorTreeNode.h:89
extern void CombatBehaviorBranch_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_Validate(void*, void* value)
{
    CombatBehaviorBranch_Validate(value);
}

// @f4 0x140882180  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Validate(void*, void* apNode)
{
    CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Validate

// @f4 0x140882190  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_Validate {
extern void CombatBehaviorNode_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_Validate(void*, void* apNode)
{
    CombatBehaviorNode_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_Validate

// @f4 0x1408821a0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorSetBlackboardFlag {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorSetBlackboardFlag(void*, void* apNode)
{
    CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorSetBlackboardFlag

// @f4 0x1408821b0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Validate(void*, void* apNode)
{
    CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Validate

// @f4 0x1408821c0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Validate(void*, void* apNode)
{
    CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Validate

// @f4 0x1408821d0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Validate(void*, void* apNode)
{
    CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Validate

// @f4 0x1408821e0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_Validate(void*, void* apNode)
{
    CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_Validate

// @f4 0x1408821f0  game/ai/combat/CombatBehaviorFlowControl.h:139
// Always true (a trivial override).
bool ChildSelectorBase_Validate()
{
    return true;
}

// @f4 0x140882200  bscore/BSTArray.inl:276

extern "C" uint64_t* BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_begin(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}

// @f4 0x140882220  bscore/BSTArray.inl:286
// src: reasoned name (a small string container: the high flag bit selects the inline buffer)

// A string body that keeps short contents inside the object and long ones on the heap.
struct BSSmallString {
    unsigned int flags;
    unsigned int unk04;
    union {
        const char* heapData;
        char inlineData[0x30];
    };
    unsigned int length;
};

// Hands out a pointer to the characters, or null when the string is empty.
const char** BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_begin(BSSmallString* self, const char** out)
{
    if (self->length == 0) {
        *out = nullptr;
        return out;
    }

    if ((self->flags & 0x80000000u) != 0) {
        *out = self->inlineData;
    } else {
        *out = self->heapData;
    }
    return out;
}

// @f4 0x140882250  bscore/BSTArray.inl:276
namespace ns_BSTArray_begin_CombatMathUtilities {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint8_t unknown010[0x138];
    uint32_t unknown148;
};

uint64_t* BSTArray_begin_CombatMathUtilities(Object* object, uint64_t* result)
{
    if (object->unknown148 == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}
}   // namespace ns_BSTArray_begin_CombatMathUtilities

// @f4 0x140882280  bscore/BSTArray.inl:286
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_begin(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}

// @f4 0x1408822a0  bscore/BSTArray.inl:297
// src: reasoned name. One 0x20-byte item of the array.
struct ArrayItem20 {
    char unk[0x20];
};

// src: reasoned name. An array of 0x20-byte items: the block at +8, the count at +0x18.
struct ItemArray20 {
    char unk00[8];
    ArrayItem20* items;  // 08
    char unk10[8];
    uint32_t count;      // 18
};

// src: reasoned name. A position in the array.
struct ItemArray20Iterator {
    ArrayItem20* item;  // 00
};

// src: reasoned name (one instance of an end() template). The position past the last item (null when empty).
ItemArray20Iterator* BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_end(ItemArray20* array, ItemArray20Iterator* result)
{
    uint32_t count = array->count;
    if (!count) {
        result->item = 0;
        return result;
    }
    result->item = array->items + count;
    return result;
}

// @f4 0x1408822d0  bscore/BSTArray.inl:308
struct BSTArray_end_BSQueuedResourceCollection_Array {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    uint32_t pad10;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t pad1c;
    uint32_t pad20;
    uint32_t pad24;
    uint32_t pad28;
    uint32_t pad2c;
    uint32_t pad30;
    uint32_t pad34;
    uint32_t size;
};

extern "C" void** BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_end(BSTArray_end_BSQueuedResourceCollection_Array* self, void** out)
{
    uint32_t size = self->size;
    if (size == 0) {
        *out = nullptr;
        return out;
    }
    uint8_t* base;
    if ((self->flags & 0x80000000U) != 0) {
        base = reinterpret_cast<uint8_t*>(&self->data);
    } else {
        base = reinterpret_cast<uint8_t*>(self->data);
    }
    *out = base + static_cast<uint64_t>(size) * 24;
    return out;
}

// @f4 0x140882310  bscore/BSTArray.inl:297
extern "C" void* BSTArray_end_CombatMathUtilities(void* self, void** out)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x148);
    if (count == 0) {
        *out = nullptr;
        return out;
    }
    uint8_t* data;
    if ((*reinterpret_cast<uint32_t*>(self) & 0x80000000U) != 0) {
        data = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        data = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self) + 8);
    }
    uint64_t offset = static_cast<uint64_t>(count) * 0xA0;
    *out = data + offset;
    return out;
}

// @f4 0x140882350  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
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

// @f4 0x142a70ef0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorChargingMovement {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorChargingMovement();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorChargingMovement() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorChargingMovement);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorChargingMovement

// @f4 0x142a70f20  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorChargingMovement()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a70f30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorChargingMovement {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorChargingMovement();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorChargingMovement()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorChargingMovement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorChargingMovement

// @f4 0x142a70f40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatBehaviorChargingMovement {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatBehaviorChargingMovement();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatBehaviorChargingMovement()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatBehaviorChargingMovement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatBehaviorChargingMovement

// @f4 0x142a70f50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorChargingMovement {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorChargingMovement();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorChargingMovement()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorChargingMovement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorChargingMovement

// @f4 0x142a70f60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatBehaviorChargingMovement {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatBehaviorChargingMovement();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatBehaviorChargingMovement()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatBehaviorChargingMovement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatBehaviorChargingMovement

// @f4 0x142a70f70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorChargingMovement {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorChargingMovement();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorChargingMovement()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorChargingMovement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorChargingMovement

// @f4 0x142a70f80  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatActorHitEvent_uiEventID_CombatBehaviorChargingMovement {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern int CombatEvent_GenerateEventID_uiEventTypeCounter;
extern int CombatEventT_CombatActorHitEvent_uiEventID;

void init_CombatEventT_CombatActorHitEvent_uiEventID_CombatBehaviorChargingMovement()
{
    CombatEventT_CombatActorHitEvent_uiEventID = CombatEvent_GenerateEventID_uiEventTypeCounter++;
}
}   // namespace ns_init_CombatEventT_CombatActorHitEvent_uiEventID_CombatBehaviorChargingMovement

// @f4 0x142a70fa0  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatMeleeAttackEvent_uiEventID_CombatBehaviorChargingMovement {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatMeleeAttackEvent_uiEventID;

void init_CombatEventT_CombatMeleeAttackEvent_uiEventID_CombatBehaviorChargingMovement()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatMeleeAttackEvent_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}
}   // namespace ns_init_CombatEventT_CombatMeleeAttackEvent_uiEventID_CombatBehaviorChargingMovement

// @f4 0x142a70fc0  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatNonSupportContactEvent_uiEventID {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatNonSupportContactEvent_uiEventID;

void init_CombatEventT_CombatNonSupportContactEvent_uiEventID()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatNonSupportContactEvent_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}
}   // namespace ns_init_CombatEventT_CombatNonSupportContactEvent_uiEventID

// @f4 0x142a70fe0  game/ai/combat/CombatBehaviorChargingMovement.cpp:288
namespace ns_init_ChargingCloseMovementTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeChargingCloseMovement {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeChargingCloseMovement ChargingCloseMovementTree;
// vtable of CombatBehaviorTreeChargingCloseMovement (src: RTTI)
extern const void* const CombatBehaviorTreeChargingCloseMovement_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_ChargingCloseMovementTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "ChargingCloseMovement": dynamic initializer of the global CombatBehaviorTreeChargingCloseMovement
void InitCombatBehaviorTreeChargingCloseMovement()
{
    CombatBehaviorTree_ctor(&ChargingCloseMovementTree, "ChargingCloseMovement");
    ChargingCloseMovementTree.vtable = CombatBehaviorTreeChargingCloseMovement_vftable;
    atexit_atonexit(atexit_ChargingCloseMovementTree);
}
}   // namespace ns_init_ChargingCloseMovementTree

// @f4 0x142a71020  game/ai/combat/CombatBehaviorChargingMovement.cpp:229
namespace ns_init_ChargingMovementTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeChargingMovement {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeChargingMovement ChargingMovementTree;
// vtable of CombatBehaviorTreeChargingMovement (src: RTTI)
extern const void* const CombatBehaviorTreeChargingMovement_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_ChargingMovementTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "ChargingMovement": dynamic initializer of the global CombatBehaviorTreeChargingMovement
void InitCombatBehaviorTreeChargingMovement()
{
    CombatBehaviorTree_ctor(&ChargingMovementTree, "ChargingMovement");
    ChargingMovementTree.vtable = CombatBehaviorTreeChargingMovement_vftable;
    atexit_atonexit(atexit_ChargingMovementTree);
}
}   // namespace ns_init_ChargingMovementTree

// @f4 0x142a71060  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorChargingMovement {
extern float DEG_1_CombatBehaviorChargingMovement;
extern float real_41700000;
extern float DEG_15_CombatBehaviorChargingMovement;

void init_DEG_15_CombatBehaviorChargingMovement()
{
	DEG_15_CombatBehaviorChargingMovement = real_41700000 * DEG_1_CombatBehaviorChargingMovement;
}
}   // namespace ns_init_DEG_15_CombatBehaviorChargingMovement

// @f4 0x142a71080  bscore/bscoremath.h:56
namespace ns_init_DEG_180_CombatBehaviorChargingMovement {
extern float DEG_1_CombatBehaviorChargingMovement;
extern float real_43340000;
extern float DEG_180_CombatBehaviorChargingMovement;

void init_DEG_180_CombatBehaviorChargingMovement()
{
	DEG_180_CombatBehaviorChargingMovement = real_43340000 * DEG_1_CombatBehaviorChargingMovement;
}
}   // namespace ns_init_DEG_180_CombatBehaviorChargingMovement

// @f4 0x142a710a0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorChargingMovement {
extern float DEG_TO_RAD_CombatBehaviorChargingMovement;
extern float DEG_1_CombatBehaviorChargingMovement;

void init_DEG_1_CombatBehaviorChargingMovement()
{
    DEG_1_CombatBehaviorChargingMovement = DEG_TO_RAD_CombatBehaviorChargingMovement;
}
}   // namespace ns_init_DEG_1_CombatBehaviorChargingMovement

// @f4 0x142a710c0  bscore/bscoremath.h:58
namespace ns_init_DEG_360_CombatBehaviorChargingMovement {
extern float DEG_1_CombatBehaviorChargingMovement;
extern float real_43b40000;
extern float DEG_360_CombatBehaviorChargingMovement;

void init_DEG_360_CombatBehaviorChargingMovement()
{
	DEG_360_CombatBehaviorChargingMovement = real_43b40000 * DEG_1_CombatBehaviorChargingMovement;
}
}   // namespace ns_init_DEG_360_CombatBehaviorChargingMovement

// @f4 0x142a710e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorChargingMovement[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorChargingMovement()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorChargingMovement, 0);
}

// @f4 0x142a710f0  game/ai/combat/CombatBehaviorChargingMovement.cpp:139
namespace ns_init_InitialFlourishBlackboardFlag {
extern unsigned char InitialFlourishBlackboardFlag[];
void CombatBlackboardFlag_ctor(void*, const char*, int);
void atexit_atonexit(void (*)());
void atexit_InitialFlourishBlackboardFlag();

void init_InitialFlourishBlackboardFlag()
{
    CombatBlackboardFlag_ctor(InitialFlourishBlackboardFlag, "InitialFlourish", 2);
    atexit_atonexit(atexit_InitialFlourishBlackboardFlag);
}
}   // namespace ns_init_InitialFlourishBlackboardFlag

// @f4 0x142a71120  game/ai/combat/CombatBehaviorChargingMovement.cpp:1628
namespace ns_init_autoRegisterCombatPathCharge {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyCharge(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyCharge(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyCharge(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathCharge();

extern StaticSlot autoRegisterCombatPathCharge;
extern StaticSlot autoRegisterCombatPathCharge_at_8;
extern StaticSlot autoRegisterCombatPathCharge_at_10;
extern StaticSlot autoRegisterCombatPathCharge_at_18;
extern StaticSlot autoRegisterCombatPathCharge_at_20;
extern StaticSlot autoRegisterCombatPathCharge_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_2;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_3;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_4;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_5;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_6;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathCharge() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyCharge(&autoRegisterCombatPathCharge, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyCharge(&autoRegisterCombatPathCharge_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyCharge(&autoRegisterCombatPathCharge_at_10);
    autoRegisterCombatPathCharge.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable;
    autoRegisterCombatPathCharge_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_2;
    autoRegisterCombatPathCharge_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_3;
    autoRegisterCombatPathCharge_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_4;
    autoRegisterCombatPathCharge_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_5;
    autoRegisterCombatPathCharge_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_6;
    atexit_atonexit(atexit_autoRegisterCombatPathCharge);
}
}   // namespace ns_init_autoRegisterCombatPathCharge

// @f4 0x142a711c0  game/ai/combat/CombatBehaviorChargingMovement.cpp:1929
namespace ns_init_autoRegisterCombatPathingGoalPolicyWithdraw {
struct RegistrationSlot
{
    const void* dispatch;
};

extern RegistrationSlot autoRegisterCombatPathingGoalPolicyWithdraw;
extern RegistrationSlot autoRegisterCombatPathingGoalPolicyWithdraw_at_8;
extern RegistrationSlot autoRegisterCombatPathingGoalPolicyWithdraw_at_10;
extern RegistrationSlot autoRegisterCombatPathingGoalPolicyWithdraw_at_18;
extern RegistrationSlot autoRegisterCombatPathingGoalPolicyWithdraw_at_20;
extern RegistrationSlot autoRegisterCombatPathingGoalPolicyWithdraw_at_28;

extern const void* AutoRegisterCombatPathingRequestGeneric_vftable_7[];
extern const void* AutoRegisterCombatPathingRequestGeneric_vftable_8[];
extern const void* AutoRegisterCombatPathingRequestGeneric_vftable_9[];
extern const void* AutoRegisterCombatPathingRequestGeneric_vftable_10[];
extern const void* AutoRegisterCombatPathingRequestGeneric_vftable_11[];
extern const void* AutoRegisterCombatPathingRequestGeneric_vftable_12[];

uint32_t CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyWithdraw(RegistrationSlot* slot, uint32_t requestType);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyWithdraw(RegistrationSlot* slot, uint32_t requestType);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyWithdraw(RegistrationSlot* slot);
void atexit_autoRegisterCombatPathingGoalPolicyWithdraw();
int atexit_atonexit(void (*cleanup)());

int init_autoRegisterCombatPathingGoalPolicyWithdraw()
{
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyWithdraw(&autoRegisterCombatPathingGoalPolicyWithdraw, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyWithdraw(&autoRegisterCombatPathingGoalPolicyWithdraw_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyWithdraw(&autoRegisterCombatPathingGoalPolicyWithdraw_at_10);
    autoRegisterCombatPathingGoalPolicyWithdraw.dispatch = AutoRegisterCombatPathingRequestGeneric_vftable_7;
    autoRegisterCombatPathingGoalPolicyWithdraw_at_8.dispatch = AutoRegisterCombatPathingRequestGeneric_vftable_8;
    autoRegisterCombatPathingGoalPolicyWithdraw_at_10.dispatch = AutoRegisterCombatPathingRequestGeneric_vftable_9;
    autoRegisterCombatPathingGoalPolicyWithdraw_at_18.dispatch = AutoRegisterCombatPathingRequestGeneric_vftable_10;
    autoRegisterCombatPathingGoalPolicyWithdraw_at_20.dispatch = AutoRegisterCombatPathingRequestGeneric_vftable_11;
    autoRegisterCombatPathingGoalPolicyWithdraw_at_28.dispatch = AutoRegisterCombatPathingRequestGeneric_vftable_12;
    return atexit_atonexit(atexit_autoRegisterCombatPathingGoalPolicyWithdraw);
}
}   // namespace ns_init_autoRegisterCombatPathingGoalPolicyWithdraw

// @f4 0x142a71260  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorChargingMovement {
extern float fHk2BSScaleSC_CombatBehaviorChargingMovement;
extern float fBS2HkScaleSC_CombatBehaviorChargingMovement;

float init_bhkConvert_fBS2HkScaleSC_CombatBehaviorChargingMovement()
{
    fBS2HkScaleSC_CombatBehaviorChargingMovement = 1.0f / fHk2BSScaleSC_CombatBehaviorChargingMovement;
    return 1.0f / fHk2BSScaleSC_CombatBehaviorChargingMovement;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorChargingMovement

// @f4 0x142a71280  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorChargingMovement {
extern float DEG_15_CombatBehaviorChargingMovement;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorChargingMovement;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorChargingMovement()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorChargingMovement = DEG_15_CombatBehaviorChargingMovement;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorChargingMovement

// @f4 0x142a712a0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorChargingMovement {
extern float DEG_1_CombatBehaviorChargingMovement;
extern float fSmallAngleS_CombatBehaviorChargingMovement;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorChargingMovement()
{
    fSmallAngleS_CombatBehaviorChargingMovement = DEG_1_CombatBehaviorChargingMovement;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorChargingMovement

// @f4 0x142a712c0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorChargingMovement {
extern float DEG_1_CombatBehaviorChargingMovement;
extern float fSmallAngleSpeedS_CombatBehaviorChargingMovement;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorChargingMovement()
{
    fSmallAngleSpeedS_CombatBehaviorChargingMovement = DEG_1_CombatBehaviorChargingMovement;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorChargingMovement

// @f4 0x142a712e0  game/ai/combat/CombatBehaviorChargingMovement.cpp:1046
namespace ns_init_registerCombatChargingSearchData {
extern unsigned char registerCombatChargingSearchData[];
void AutoRegisterCombatObject_CombatChargingSearchData_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_registerCombatChargingSearchData();

void init_registerCombatChargingSearchData()
{
    AutoRegisterCombatObject_CombatChargingSearchData_ctor(registerCombatChargingSearchData);
    atexit_atonexit(atexit_registerCombatChargingSearchData);
}
}   // namespace ns_init_registerCombatChargingSearchData

// @f4 0x142a71300  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorChargingMovement {
extern float fBS2HkScaleSC_CombatBehaviorChargingMovement;
extern float vBS2HkScaleSC_CombatBehaviorChargingMovement;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorChargingMovement;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorChargingMovement;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorChargingMovement()
{
	vBS2HkScaleSC_CombatBehaviorChargingMovement = fBS2HkScaleSC_CombatBehaviorChargingMovement;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorChargingMovement = fBS2HkScaleSC_CombatBehaviorChargingMovement;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorChargingMovement = fBS2HkScaleSC_CombatBehaviorChargingMovement;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorChargingMovement

// @f4 0x142a71330  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorChargingMovement {
extern float fHk2BSScaleSC_CombatBehaviorChargingMovement;
extern float vHk2BSScaleSC_CombatBehaviorChargingMovement;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorChargingMovement;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorChargingMovement;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorChargingMovement()
{
	vHk2BSScaleSC_CombatBehaviorChargingMovement = fHk2BSScaleSC_CombatBehaviorChargingMovement;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorChargingMovement = fHk2BSScaleSC_CombatBehaviorChargingMovement;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorChargingMovement = fHk2BSScaleSC_CombatBehaviorChargingMovement;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorChargingMovement

// @f4 0x142bc4d10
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

// @f4 0x142bc4d70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorChargingMovement {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorChargingMovement()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorChargingMovement

// @f4 0x142bc4d80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatBehaviorChargingMovement {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatBehaviorChargingMovement()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatBehaviorChargingMovement

// @f4 0x142bc4d90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorChargingMovement {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorChargingMovement()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorChargingMovement

// @f4 0x142bc4da0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatBehaviorChargingMovement {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatBehaviorChargingMovement()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatBehaviorChargingMovement

// @f4 0x142bc4db0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorChargingMovement {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorChargingMovement()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorChargingMovement

// @f4 0x142bc4dc0
namespace ns_atexit_ChargingCloseMovementTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ChargingCloseMovementTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_ChargingCloseMovementTree() { CombatBehaviorTree_dtor(&ChargingCloseMovementTree); }
}   // namespace ns_atexit_ChargingCloseMovementTree

// @f4 0x142bc4dd0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ChargingMovementTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_ChargingMovementTree() { CombatBehaviorTree_dtor(&ChargingMovementTree); }

// @f4 0x142bc4de0
namespace ns_atexit_InitialFlourishBlackboardFlag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InitialFlourishBlackboardFlag;
void BSFixedString_dtor(void *object);

void atexit_InitialFlourishBlackboardFlag() { BSFixedString_dtor(&InitialFlourishBlackboardFlag); }
}   // namespace ns_atexit_InitialFlourishBlackboardFlag

// @f4 0x142bc4df0
namespace ns_atexit_autoRegisterCombatPathCharge {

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
extern CreatorRegistrations autoRegisterCombatPathCharge;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathCharge()
{
    autoRegisterCombatPathCharge.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathCharge

// @f4 0x142bc4e30
namespace ns_atexit_autoRegisterCombatPathingGoalPolicyWithdraw {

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
extern CreatorRegistrations autoRegisterCombatPathingGoalPolicyWithdraw;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingGoalPolicyWithdraw()
{
    autoRegisterCombatPathingGoalPolicyWithdraw.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingGoalPolicyWithdraw

// @f4 0x142bc4e70
// A hash map that keeps its entries in the object itself.
struct StaticHashMap;
void BSTScatterTableBase_dtor_CombatObjectBase_512(StaticHashMap* map);
extern StaticHashMap instance_at_8_CombatBehaviorChargingMovement;

// Exit-time destructor of a global hash map: calls its destructor.
void atexit_BSTSingletonImplicit_instance_CombatObjectBase()
{
    BSTScatterTableBase_dtor_CombatObjectBase_512(&instance_at_8_CombatBehaviorChargingMovement);
}

// @f4 0x142bc4e80
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_CombatBehaviorContextCloseMovement;
void BSTArray_DestructItems_CombatStaticBlackboardMemberBase(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextCloseMovement()
{
    if (BSTSingletonImplicit_instance_CombatBehaviorContextCloseMovement.heap.data) {
        BSTArray_DestructItems_CombatStaticBlackboardMemberBase(&BSTSingletonImplicit_instance_CombatBehaviorContextCloseMovement, 0, BSTSingletonImplicit_instance_CombatBehaviorContextCloseMovement.base.size);
        BSTSingletonImplicit_instance_CombatBehaviorContextCloseMovement.heap.Deallocate();
        BSTSingletonImplicit_instance_CombatBehaviorContextCloseMovement.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextCloseMovement.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextCloseMovement.heap);
}

// @f4 0x142bc4ee0
namespace ns_atexit_registerCombatChargingSearchData {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatChargingSearchData;

void atexit_registerCombatChargingSearchData()
{
    registerCombatChargingSearchData = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatChargingSearchData

// @f4 0x142bc4ef0
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc

// @f4 0x142bc4f00
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1

// @f4 0x142bc4f10
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_2;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_2); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement

// @f4 0x142bc4f20
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement_2() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement_2

// @f4 0x142bc4f30
namespace ns_atexit_CombatBehaviorTreeNodeExecuteFunction_type_float {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeExecuteFunction_type_float;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeExecuteFunction_type_float() { BSFixedString_dtor(&CombatBehaviorTreeNodeExecuteFunction_type_float); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeExecuteFunction_type_float

// @f4 0x142bc4f40
namespace ns_atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorMemberFunc {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorMemberFunc;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorMemberFunc() { BSFixedString_dtor(&CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorMemberFunc); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorMemberFunc

// @f4 0x142bc4f50
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChildSelector_RandomChanceChildSelector {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChildSelector_RandomChanceChildSelector;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChildSelector_RandomChanceChildSelector() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChildSelector_RandomChanceChildSelector); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChildSelector_RandomChanceChildSelector

// @f4 0x142bc4f60
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicSelector {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicSelector;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicSelector() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicSelector); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicSelector

// @f4 0x142bc4f70
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_NextChildSelector {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_NextChildSelector;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_NextChildSelector() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_NextChildSelector); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_NextChildSelector

// @f4 0x142bc4f80
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAOEAttack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAOEAttack;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAOEAttack() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAOEAttack); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAOEAttack

// @f4 0x142bc4f90
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdvance {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdvance() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdvance

// @f4 0x142bc4fa0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAnimate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAnimate() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAnimate

// @f4 0x142bc4fb0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBackoff() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType_type); }

// @f4 0x142bc4fc0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargePast {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargePast;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargePast() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargePast); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargePast

// @f4 0x142bc4fd0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCircle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCircle() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCircle

// @f4 0x142bc4fe0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallback {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallback;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallback() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallback); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallback

// @f4 0x142bc4ff0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlipDynamicObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlipDynamicObject;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlipDynamicObject() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlipDynamicObject); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlipDynamicObject

// @f4 0x142bc5000
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceFail {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceFail;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceFail() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceFail); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceFail

// @f4 0x142bc5010
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIdle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIdle() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIdle

// @f4 0x142bc5020
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRepeat {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRepeat() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRepeat

// @f4 0x142bc5030
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReposition {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReposition;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReposition() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReposition); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReposition

// @f4 0x142bc5040
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSequence {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSequence;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSequence() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSequence); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSequence

// @f4 0x142bc5050
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardFlag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardFlag;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardFlag() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardFlag); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardFlag

// @f4 0x142bc5060
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSideswipe {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSideswipe;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSideswipe() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSideswipe); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSideswipe

// @f4 0x142bc5070
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSprintAway {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSprintAway;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSprintAway() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSprintAway); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSprintAway

// @f4 0x142bc5080
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSurround {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSurround;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSurround() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSurround); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSurround

// @f4 0x142bc5090
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWithdraw {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWithdraw;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWithdraw() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWithdraw); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWithdraw

// @f4 0x142bc50a0
namespace ns_atexit_CombatBehaviorTreeValueNode_type_uint_CombatBehaviorChargingMovement {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeValueNode_unsigned_int_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeValueNode_type_uint_CombatBehaviorChargingMovement() { BSFixedString_dtor(&CombatBehaviorTreeValueNode_unsigned_int_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeValueNode_type_uint_CombatBehaviorChargingMovement

// @f4 0x142bc50b0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeValueNode_float_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeValueNode_type_float_CombatBehaviorChargingMovement() { BSFixedString_dtor(&CombatBehaviorTreeValueNode_float_GetClassType_type); }

// @f4 0x142bc50c0
namespace ns_atexit_CombatBehaviorTreeCreateContextNodeBase_GetClassType_type {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeCreateContextNodeBase_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeCreateContextNodeBase_GetClassType_type() { BSFixedString_dtor(&CombatBehaviorTreeCreateContextNodeBase_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeCreateContextNodeBase_GetClassType_type
