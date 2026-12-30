// Functions of game/ai/combat/CombatTunnelPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "AITimer.h"
#include "BSReadWriteLock.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Setting.h"
#include <float.h>
#include "TESForm.h"
#include <type_traits>
#include <string.h>
#include "MemoryManager.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/CombatBlackboardMemberBase.h"
#include "shared/CountedRefObject.h"
#include "shared/DeletableObject.h"
#include "shared/KeyObject.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PolymorphicObject.h"
#include "shared/Registrant.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/VtableObject.h"
#include "shared/BSPathingRequest.h"
#include "shared/BSPathingSolution.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/CombatObjectBase.h"
#include "BSTArray_inst.h"
#include "fields/CombatTunnelPathController.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BSPathingCell.h"
#include "types/BSPathingDoor.h"
#include "BSPointerHandle.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "shared/CombatEvent.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"

// @f4 0x1409b94a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatTunnelPath_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatTunnelPath_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatTunnelPath_lambda_3917b636_operator_call

// @f4 0x1409b94f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTunnelPath_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatTunnelPath_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatTunnelPath_lambda_4b841932_operator_call

// @f4 0x1409b9580  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatTunnelPath_lambda_0c1d3056_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatTunnelPath_lambda_0c1d3056_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatTunnelPath_lambda_0c1d3056_operator_call

// @f4 0x1409b95f0  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatTunnelPath_lambda_ef5766b2_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatTunnelPath_lambda_ef5766b2_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatTunnelPath_lambda_ef5766b2_operator_call

// @f4 0x1409b9660  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatTunnelPath_lambda_56963371_operator_call {
struct ConditionOperand
{
    uint16_t value;
    uint8_t kind;
    uint8_t flags;
};

struct ConditionContext
{
    const ConditionOperand* operand;
};

typedef bool (*CompareOperands)(const ConditionOperand*, const ConditionOperand*);
extern const CompareOperands* const* CombatMathUtilities_pCheckIntersectionFunctionArray;

uint32_t CombatTunnelPath_lambda_56963371_operator_call(const ConditionContext* context, const ConditionOperand* arShape)
{
    if (arShape->flags & 0x80)
    {
        const ConditionOperand* operand = context->operand;
        const bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->kind][operand->kind](arShape, operand);
        const bool expected = (arShape->flags & 1) != 0;
        if (result != expected)
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatTunnelPath_lambda_56963371_operator_call

// @f4 0x1409b9720  game/ai/combat/CombatTunnelPath.cpp:61
namespace ns_CombatTunnelPathController_ctor {
extern uint8_t NiRefObject_vftable[];
extern uint8_t CombatTunnelPathController_vftable[];
extern uint32_t NiRefObject_ms_uiObjects;
void Actor_GetActorHandle(uint64_t, uint64_t);

uint64_t * CombatTunnelPathController_ctor(uint64_t *self,uint64_t apActor)

{
  *self = (uint64_t)NiRefObject_vftable;
  *(uint32_t *)(self + 1) = 0;
  _InterlockedIncrement((long *)(&NiRefObject_ms_uiObjects));
  self[2] = 0;
  *self = (uint64_t)CombatTunnelPathController_vftable;
  Actor_GetActorHandle((uint64_t)(apActor),(uint64_t)(self + 3));
  *(uint32_t *)(self + 6) = 0xff7fffff;
  *(uint32_t *)&((fields::CombatTunnelPathController *)self)->TunnelTimer_fTargetTime = 0xff7fffff;
  self[4] = 0;
  *(uint32_t *)(self + 7) = 0xff7fffff;
  *(uint32_t *)&((fields::CombatTunnelPathController *)self)->UpdateTimer_fTargetTime = 0xff7fffff;
  self[5] = 0;
  *(uint32_t *)(self + 8) = 0;
  return self;
}
}   // namespace ns_CombatTunnelPathController_ctor

// @f4 0x1409b9d50  game/ai/combat/CombatTunnelPath.cpp:168
namespace ns_CombatTunnelPathController_ProcessEvent_CombatPathTeleportEvent {
struct RefCounted
{
    void** vtable; // +0x0
    long refCount; // +0x8
};

typedef void (*release_t)(RefCounted*);

extern "C" __declspec(noalias) void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);

struct SmartPtr
{
    void* ptr; // +0x0
    void* extra; // +0x8
};

void CombatTunnelPathController_ProcessEvent_CombatPathTeleportEvent(void* __restrict ctrl, void* formal)
{
    uint64_t spactorValue;
    {
        uint32_t handle;
        SmartPtr spactor;
        handle = ((fields::CombatTunnelPathController *)ctrl)->hActor_iBits;
        spactor.ptr = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &spactor);
        spactorValue = (uint64_t)spactor.ptr;
    }
    if (spactorValue != 0)
    {
        if (-3.402823466e+38f >= ((fields::CombatTunnelPathController *)ctrl)->TunnelTimer_fTargetTime)
        {
            *(uint32_t *)&((fields::CombatTunnelPathController *)ctrl)->UpdateTimer_fTargetTime = 0xbf800000;
        }
        RefCounted* ref = (RefCounted*)(spactorValue + 0x20);
        long oldCount = _InterlockedExchangeAdd(&ref->refCount, -1);
        if (((oldCount - 1) & 0x3ff) == 0)
        {
            void** vt = ref->vtable;
            return ((release_t)vt[1])(ref);
        }
    }
}
}   // namespace ns_CombatTunnelPathController_ProcessEvent_CombatPathTeleportEvent

// @f4 0x1409b9eb0  game/ai/combat/CombatTunnelPath.cpp:321
namespace ns_CombatTunnelPathController_CalculateTunnelCost {
extern SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostMin;
extern SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostMax;
extern SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostDistanceMin;
extern SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostDistanceMax;
extern SettingT<GameSettingCollection> fCombatPathingTunnelRestrictedSearchCost;
extern SettingT<GameSettingCollection> fCombatPathingTunnelExitSearchCost;
extern SettingT<GameSettingCollection> fCombatPathingTunnelSearchCurvedPathDistanceMin;

float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);

class BSPathingRequest {
public:
    enum {
        kNoGoalLocation = 2
    };

    // Squared distance from the start to the goal, or the largest float when there is no goal location.
    float GetDistanceSquared() const
    {
        if ((ucGoalFlags & static_cast<unsigned int>(kNoGoalLocation)) > 0) {
            return FLT_MAX;
        }
        float fDeltaX = StartLocation.x - GoalLocation.x;
        float fDeltaY = StartLocation.y - GoalLocation.y;
        float fDeltaZ = StartLocation.z - GoalLocation.z;
        return fDeltaY * fDeltaY + fDeltaX * fDeltaX + fDeltaZ * fDeltaZ;
    }

    uint64_t unk00[2];
    NiPoint3 StartLocation;
    uint32_t unk1C;
    uint64_t unk20[7];
    NiPoint3 GoalLocation;
    uint32_t unk64;
    uint64_t unk68[3];
    uint16_t usFlags;
    uint8_t ucGoalFlags;
    uint8_t Goal_Location_uiClientData;
    uint32_t unk84;
    uint64_t unk88[23];
};

template <class T>
class CombatFlagsT {
public:
    T Flags;
};

class CombatPathingSearchArea;
class BSPathingSolution;
class CombatPathingRequest : public BSPathingRequest {
public:
    enum {
        kCurvedPath = 0x10000,
        kSearchTypeShift = 30,
        kSearchTypeMask = 3
    };


    uint32_t hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    CombatPathingSearchArea* spSearchArea;
    BSPathingSolution* spUpdatingPath;
};

class CombatTunnelPathController {
public:
    static float CalculateTunnelCost(const CombatPathingRequest& arRequest);
};

// src: PC_PDB_2019 0x1409b9eb0
float CombatTunnelPathController::CalculateTunnelCost(const CombatPathingRequest& arRequest)
{
    float fDistanceSquared = arRequest.GetDistanceSquared();

    int iFlags = arRequest.Flags.Flags;
    float fCost = FLT_MAX;
    if (!(static_cast<uint8_t>(static_cast<unsigned int>(iFlags) >> 16) & 1) || fDistanceSquared >= fCombatPathingTunnelSearchCurvedPathDistanceMin.uValue.f * fCombatPathingTunnelSearchCurvedPathDistanceMin.uValue.f) {
        int iSearchType = (iFlags >> CombatPathingRequest::kSearchTypeShift) & CombatPathingRequest::kSearchTypeMask;
        if (iSearchType == 1) {
            fCost = MapRangeClamped(fDistanceSquared,
                                    fCombatPathingTunnelSearchCostDistanceMin.uValue.f *
                                        fCombatPathingTunnelSearchCostDistanceMin.uValue.f,
                                    fCombatPathingTunnelSearchCostDistanceMax.uValue.f *
                                        fCombatPathingTunnelSearchCostDistanceMax.uValue.f,
                                    fCombatPathingTunnelSearchCostMax.uValue.f,
                                    fCombatPathingTunnelSearchCostMin.uValue.f);
        } else if (iSearchType == 2) {
            fCost = fCombatPathingTunnelRestrictedSearchCost.uValue.f;
        } else {
            fCost = fCombatPathingTunnelExitSearchCost.uValue.f;
        }
    }
    return fCost;
}
}   // namespace ns_CombatTunnelPathController_CalculateTunnelCost

// @f4 0x1409b9f90  game/ai/combat/CombatTunnelPath.cpp:338
namespace ns_CombatTunnelPathController_SaveGame {
class CombatPath;
class Actor;
class TESFile;

// src: modding community
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef()
    {
        const long referenceAndHandle = _InterlockedExchangeAdd(&refCount, -1) - 1;
        if ((referenceAndHandle & 0x3FF) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

// src: modding community
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI
class Actor : public TESObjectREFR
{
};

// src: modding community
template <class T>
class NiPointer
{
public:
    // src: reasoned tag for adopting a reference acquired by the handle lookup
    enum AdoptReference { kAdoptReference };

    NiPointer(T* object, AdoptReference) : ptr(object) {}
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRef();
    }

    operator T*() const { return ptr; }

private:
    T* ptr;
};

// src: modding community
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
    uint32_t handle;
};


extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& handle, Actor*& actor);
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer* buffer, const TESForm* form, unsigned int flags);


// src: PC_PDB_2019 0x1408ab100
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* buffer) const;

private:
    T flags;
};

// src: modding community
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
    T* ptr;
};

// src: RTTI
class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();

    bool Write(const BSTSmartPointer<BSPathingSolution>& solution)
    {
        return DoWritePathingSolution(solution);
    }

protected:
    // src: reasoned names for the stream's serialization operations
    virtual bool DoWriteBytes(const void*, unsigned int);
    virtual bool DoWriteBool(bool);
    virtual bool DoWriteByte(uint8_t);
    virtual bool DoWriteShort(uint16_t);
    virtual bool DoWriteInt(uint32_t);
    virtual bool DoWriteFloat(float);
    virtual bool DoWriteString(const char*);
    virtual bool DoWriteNumericID(uint32_t);
    virtual bool DoWriteForm(const TESForm*);
    virtual bool DoWriteCell(const BSTSmartPointer<BSPathingCell>&);
    virtual bool DoWriteDoor(const BSTSmartPointer<BSPathingDoor>&);
    virtual bool DoWritePathingRequest(const BSTSmartPointer<BSPathingRequest>&);
    virtual bool DoWritePathingSolution(const BSTSmartPointer<BSPathingSolution>&);
};

// src: PC_PDB_2019 0x140f3fe10
class PathingStreamSaveGame : public BSPathingStreamWrite
{
private:
    // src: reasoned name for the destination passed to the constructor
    BGSSaveGameBuffer* saveGameBuffer;
};

extern "C" void PathingStreamSaveGame_ctor(PathingStreamSaveGame* stream, BGSSaveGameBuffer* buffer);
extern "C" void PathingStreamSaveGame_dtor(PathingStreamSaveGame* stream);

// src: PC_PDB_2019 0x14108bbf0
class CombatObject;

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT
{
public:
    static void Save(SaveBuffer* buffer, Object* object);
};

// src: RTTI
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: RTTI
class CombatTargetSelector : public CombatObject
{
};

// src: PC_PDB_2019 0x1411de7e0
class CombatPathController
{
public:
    virtual ~CombatPathController();
    virtual void Init(CombatPath* path);
    virtual void Start(CombatPath* path);
    virtual void SaveGame(BGSSaveGameBuffer* buffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* buffer);

private:
    // src: reasoned names for the controller's reference count and controlled path
    uint32_t refCount;
    CombatPath* path;
};

// src: PC_PDB_2019 0x1409b9f90
class CombatTunnelPathController : public CombatPathController
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSTSmartPointer<BSPathingSolution> spPath;
    NiPointer<CombatTargetSelector> spTargetSelector;
    AITimer TunnelTimer;
    AITimer UpdateTimer;
    CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 0x1409b9f90
void CombatTunnelPathController::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatPathController::SaveGame(apSaveGameBuffer);

    {
        // src: reasoned names for the mutable handle copy and resolved actor
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle = hActor;
        Actor* actor = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor);
        const NiPointer<Actor> resolvedActor(actor, NiPointer<Actor>::kAdoptReference);
        BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, resolvedActor, 0);
    }

    TunnelTimer.SaveGame(apSaveGameBuffer);
    UpdateTimer.SaveGame(apSaveGameBuffer);
    Flags.SaveGame(apSaveGameBuffer);

    // src: reasoned name for the owned pathing stream
    std::aligned_storage<sizeof(PathingStreamSaveGame), __alignof(PathingStreamSaveGame)>::type streamStorage;
    PathingStreamSaveGame& stream = reinterpret_cast<PathingStreamSaveGame&>(streamStorage);
    PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
    stream.Write(spPath);
    CombatObject::Save(apSaveGameBuffer, spTargetSelector);
    PathingStreamSaveGame_dtor(&stream);
}
}   // namespace ns_CombatTunnelPathController_SaveGame

// @f4 0x1409ba210  game/ai/combat/CombatTunnelPath.cpp:331
extern uint32_t CombatTunnelPathController_GetClassType_local_static_guard;
extern const char str_CombatTunnelPathController[];
extern uint32_t CombatTunnelPathController_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatTunnelPathController_GetObjectType()
{
    if ((CombatTunnelPathController_GetClassType_local_static_guard & 1) == 0) {
        CombatTunnelPathController_GetClassType_local_static_guard |= 1;
        CombatTunnelPathController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTunnelPathController);
    }
    return CombatTunnelPathController_GetClassType_uiclassType;
}

// @f4 0x1409bab60  game/ai/combat/CombatTunnelPath.cpp:243
class LookupTable;
extern LookupTable* tes_2;  // the table looked in

// src: reasoned name. What the lookup finds: its flags word at +0x7c.
struct FoundRecord7C {
    char unk00[0x7c];
    uint32_t flags;  // 7C
};

FoundRecord7C* TES_GetMaterial(LookupTable* table, void* key);  // finds the record for the key

// Whether flag bit 2 of the record is set.
inline bool HasFlag2(FoundRecord7C* record)
{
    return (record->flags >> 2) & 1;
}

// src: reasoned name. Whether the key's record exists and has flag bit 2.
bool CanTunnel(void* key)
{
    FoundRecord7C* record = TES_GetMaterial(tes_2, key);
    if (record && HasFlag2(record)) {
        return true;
    }
    return false;
}

// @f4 0x1409babb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatTunnelPath_lambda_8f3d73de_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatTunnelPath_lambda_8f3d73de_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatTunnelPath_lambda_8f3d73de_operator_call

// @f4 0x1409bac30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatTunnelPath_lambda_a1923cab_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatTunnelPath_lambda_a1923cab_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatTunnelPath_lambda_a1923cab_operator_call

// @f4 0x1409bacc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTunnelPath_lambda_1c546336_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CombatTunnelPath_lambda_1c546336_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatTunnelPath_lambda_1c546336_operator_call

// @f4 0x1409bace0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool CombatTunnelPath_lambda_1c546336_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}

// @f4 0x1409bad30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTunnelPath_lambda_e72e52a5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatTunnelPath_lambda_e72e52a5_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatTunnelPath_lambda_e72e52a5_operator_call

// @f4 0x1409bad80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTunnelPath_lambda_e72e52a5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatTunnelPath_lambda_e72e52a5_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatTunnelPath_lambda_e72e52a5_helper_func_cdecl

// @f4 0x1409bae20  game/ai/combat/combatdelegate.h:88
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatTunnelPathController {
void CombatPtr_ctor(void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTunnelPathController(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatTunnelPathController(void* apArg1)
{
    CombatPtr_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTunnelPathController;
    return apArg1;
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatTunnelPathController

// @f4 0x1409bae50  game/ai/combat/combatdelegate.h:88
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatPathTeleportEvent {
void CombatPtr_ctor(void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPathTeleportEvent(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatPathTeleportEvent(void* apArg1)
{
    CombatPtr_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPathTeleportEvent;
    return apArg1;
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatPathTeleportEvent

// @f4 0x1409bae80  game/ai/combat/combatdelegate.h:88
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTunnelPathController {
void CombatTunnelPathController_ProcessEvent_CombatPathStartedEvent(void*, void*);
void* CombatPtr_GetObjectA(void*, void*);

void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTunnelPathController(void* arObjectPtr, void* aArgument1)
{
    void* result = CombatPtr_GetObjectA(arObjectPtr, aArgument1);
    CombatTunnelPathController_ProcessEvent_CombatPathStartedEvent(result, aArgument1);
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTunnelPathController

// @f4 0x1409baea0  game/ai/combat/combatdelegate.h:88
void CombatTunnelPathController_ProcessEvent_CombatPathTeleportEvent(void*, void*);
void* CombatPtr_GetObjectA(void*, void*);

void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPathTeleportEvent(void* apArg1, void* apArg2)
{
    void* result = CombatPtr_GetObjectA(apArg1, apArg2);
    CombatTunnelPathController_ProcessEvent_CombatPathTeleportEvent(result, apArg2);
}

// @f4 0x1409baf30  game/ai/combat/CombatBlackboard.inl:89
namespace ns_CombatBlackboard_GetValue_AITimer {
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
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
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
};


// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// Read-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoReadLock)
struct BSAutoReadLock
{
    BSAutoReadLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForRead(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockRead();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

// src: PC_PDB_2019
class AITimer
{
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}

    float fStartTime;           // 00
    float fTargetTime;          // 04
};

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    mutable BSReadWriteLock Lock;   // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x1409baf30
template <>
AITimer CombatBlackboard::GetValue<AITimer>(const CombatBlackboardKey<AITimer>& arKey) const
{
    BSAutoReadLock lock(&Lock);
    uint32_t uiOffset = 0;
    char buffer[sizeof(AITimer)];      // cleared storage for the default value
    memset(buffer, 0, sizeof(buffer));
    const AITimer& rvalue = Map.m_table.GetAt(&arKey, uiOffset) && !(uiOffset & 0xf0000000)
                                    ? *(const AITimer*)Stack.GetData(uiOffset)
                                    : *new (buffer) AITimer();
    AITimer value = rvalue;
    lock.Release();
    return value;
}
}   // namespace ns_CombatBlackboard_GetValue_AITimer

// @f4 0x1409bb070  game/ai/combat/CombatBlackboard.inl:38
namespace ns_CombatBlackboard_Set_AITimer {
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
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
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
};


// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};


typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arData);

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    BSReadWriteLock Lock;           // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x1409bb070
template <>
void CombatBlackboard::Set<AITimer>(const CombatBlackboardKey<AITimer>& arKey, const AITimer& arData)
{
    BSAutoWriteLock lock(&Lock);
    uint32_t uiOffset;
    const bool bfound = Map.m_table.GetAt(&arKey, uiOffset);
    if (!bfound || (uiOffset & 0xf0000000)) {
        if (bfound && uiOffset != 0xffffffff)
            uiOffset &= 0x0fffffff;
        else
            uiOffset = Stack.Allocate(arKey.GetSize());
        arKey.Construct(Stack.GetData(uiOffset));
        Map.m_table.SetAt(&arKey, uiOffset);
    }
    *(AITimer*)Stack.GetData(uiOffset) = arData;
    lock.Release();
}
}   // namespace ns_CombatBlackboard_Set_AITimer

// @f4 0x1409bb260  game/ai/combat/CombatBlackboard.h:101
extern float AITimer_fTimer;  // the current game time, in seconds

// src: reasoned name. A value stamped with the time it was taken.
struct TimedValue {
    float time;   // 00
    float value;  // 04
};

void CombatBlackboard_Set_AITimer(void* owner, void* key, const TimedValue* entry);  // records the entry

// src: reasoned name. Records the value stamped with the current game time.
void CombatBlackboard_Set_AITimer_float(void* owner, void* key, const float* value)
{
    TimedValue entry;
    entry.time = AITimer_fTimer;
    entry.value = *value;
    CombatBlackboard_Set_AITimer(owner, key, &entry);
}

// @f4 0x1409bb2b0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatTunnelPathController_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatTunnelPathController;
extern char AutoRegisterCombatObject_CombatTunnelPathController_vftable;
extern unsigned int CombatTunnelPathController_GetClassType_uiclassType;
extern unsigned int CombatTunnelPathController_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatTunnelPathController_ctor(Registrant* object)
{
    if ((CombatTunnelPathController_GetClassType_local_static_guard & 1) == 0) {
        CombatTunnelPathController_GetClassType_local_static_guard |= 1;
        CombatTunnelPathController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatTunnelPathController");
    }
    unsigned int handle;
    unsigned int id = CombatTunnelPathController_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatTunnelPathController;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatTunnelPathController_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTunnelPathController_ctor

// @f4 0x1409bb3a0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatTunnelPathController {
class CombatTunnelPathController;

template<class Derived, class Base>
struct BSTDerivedCreator
{
    virtual Base* Create() const;
};

struct FactoryTable;
struct CombatFactoryManager
{
    void* registrationState;
    FactoryTable* Table()
    {
        return reinterpret_cast<FactoryTable*>(this + 1);
    }
};

CombatFactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(FactoryTable* table, const uint32_t* key, const void* creator);

template<class Key, class Base, unsigned Capacity>
class BSTCreateFactoryManager;

template<class Creator, class Manager>
class AutoRegisterFactory : public Creator
{
public:
    AutoRegisterFactory(const uint32_t* key)
    {
        AutoRegisterFactory* creator = this;
        BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->Table(), key, &creator);
    }
};

template<class Derived, class Manager>
class AutoRegisterCreator :
    public AutoRegisterFactory<BSTDerivedCreator<Derived, CombatObjectBase>, Manager>
{
public:
    AutoRegisterCreator(const uint32_t* key)
        : AutoRegisterFactory<BSTDerivedCreator<Derived, CombatObjectBase>, Manager>(key) {}
    AutoRegisterCreator* AutoRegisterCreator_ctor_CombatTunnelPathController(const uint32_t* key);
};

typedef BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> Manager;

template<>
AutoRegisterCreator<CombatTunnelPathController, Manager>*
AutoRegisterCreator<CombatTunnelPathController, Manager>::AutoRegisterCreator_ctor_CombatTunnelPathController(const uint32_t* arIdentifier)
{
    this->AutoRegisterCreator::AutoRegisterCreator(arIdentifier);
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatTunnelPathController

// @f4 0x1409bb3f0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatTunnelPathController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTunnelPathController;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatTunnelPathController

// @f4 0x1409bb450  game/ai/combat/CombatBlackboard.inl:513
namespace ns_CombatBlackboardKey_AITimer_ctor {
extern void* CombatBlackboardKey_AITimer_vftable[];  // the vtable of CombatBlackboardKey<AITimer> (src: RTTI)
extern __declspec(thread) uint32_t etMemContextS;  // this thread's context word

class CombatBlackboardKeyRegistry;

// src: RTTI (CombatBlackboardKey<AITimer>), seen as its vtable.
struct CombatBlackboardKeyView_AITimer {
    void** vtable;  // 00
};

void CombatBlackboardMemberBase_ctor(CombatBlackboardKeyView_AITimer* key);  // the base part's constructor
CombatBlackboardKeyRegistry* BSTSingletonImplicit_CombatBlackboardManager_QInstance();  // the registry
void CombatBlackboardManager_AddMember(CombatBlackboardKeyRegistry* registry, CombatBlackboardKeyView_AITimer* key);  // registers the key

// src: RTTI (CombatBlackboardKey<AITimer>'s constructor, written out as a free function). Builds the base part,
// sets the vtable and registers the key with the thread's context word set to 0x71 for the call; returns it.
CombatBlackboardKeyView_AITimer* CombatBlackboardKey_AITimer_ctor(CombatBlackboardKeyView_AITimer* key)
{
    CombatBlackboardMemberBase_ctor(key);
    key->vtable = CombatBlackboardKey_AITimer_vftable;
    uint32_t saved = etMemContextS;
    etMemContextS = 0x71;
    CombatBlackboardManager_AddMember(BSTSingletonImplicit_CombatBlackboardManager_QInstance(), key);
    etMemContextS = saved;
    return key;
}
}   // namespace ns_CombatBlackboardKey_AITimer_ctor

// @f4 0x1409bb4c0  game/ai/combat/CombatBlackboard.h:54
namespace ns_CombatBlackboardMember_CombatBlackboardMemberBase_AITimer_ctor {
extern char CombatBlackboardMember_CombatBlackboardMemberBase_AITimer_vftable;

void CombatBlackboardMemberBase_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBlackboardMember_CombatBlackboardMemberBase_AITimer_ctor(VtableObject* object)
{
    CombatBlackboardMemberBase_ctor(object);
    object->vtable = &CombatBlackboardMember_CombatBlackboardMemberBase_AITimer_vftable;
    return object;
}
}   // namespace ns_CombatBlackboardMember_CombatBlackboardMemberBase_AITimer_ctor

// @f4 0x1409bb4f0  game/ai/combat/combatdelegate.h:87
namespace ns_CombatDelegate_void_cdecl_CombatPathTeleportEvent_ctor {
struct Object;

Object* CombatPtr_ctor(Object* object, uint64_t arg); // base constructor

struct Object
{
    Object* CombatDelegate_void_cdecl_CombatPathTeleportEvent_ctor(uint64_t arg, uint64_t value);

    uint8_t  unk00[0x10];
    uint64_t value; // 0x10
};

// Constructor: builds the base, then stores the value.
Object* Object::CombatDelegate_void_cdecl_CombatPathTeleportEvent_ctor(uint64_t apObject, uint64_t apFunction)
{
    CombatPtr_ctor(this, apObject);
    this->value = apFunction;
    return this;
}
}   // namespace ns_CombatDelegate_void_cdecl_CombatPathTeleportEvent_ctor

// @f4 0x1409bb5c0
namespace ns_CombatPathController_dtor {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long referenceCount;
};

struct CombatPathController : NiRefObject
{
    NiRefObject* spNextController;
};

void CombatObjectBase_dtor(NiRefObject* owner);

void CombatPathController_dtor(CombatPathController* owner)
{
    NiRefObject* object = owner->spNextController;
    if (object && !_InterlockedDecrement(&object->referenceCount))
    {
        object->DeleteThis();
    }
    return CombatObjectBase_dtor(owner);
}
}   // namespace ns_CombatPathController_dtor

// @f4 0x1409bb630
namespace ns_AutoRegisterCombatObject_CombatTunnelPathController_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatObject_CombatTunnelPathController_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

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
}   // namespace ns_AutoRegisterCombatObject_CombatTunnelPathController_scalar_deleting_dtor

// @f4 0x1409bb680
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTunnelPathController {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_CombatTunnelPathController(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTunnelPathController

// @f4 0x1409bb6d0
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_CombatTunnelPathController(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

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

// @f4 0x1409bb720
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTunnelPathController {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatTunnelPathController_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTunnelPathController

// @f4 0x1409bb770
namespace ns_CombatBlackboardKey_AITimer_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBlackboardMemberBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBlackboardKey_AITimer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBlackboardMemberBase_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBlackboardKey_AITimer_scalar_deleting_dtor

// @f4 0x1409bb7d0
namespace ns_CombatBlackboardMember_scalar_deleting_dtor_CombatBlackboardMemberBase_AITimer {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBlackboardMemberBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBlackboardMember_scalar_deleting_dtor_AITimer(void* apArg1, int apArg2)
{
    CombatBlackboardMemberBase_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBlackboardMember_scalar_deleting_dtor_CombatBlackboardMemberBase_AITimer

// @f4 0x1409bb830
namespace ns_CombatPathController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name. An object that holds a counted reference at +0x10 on top of its base part.
struct CombatPathController {
    char base[0x10];          // 00 (destroyed by the base destructor)
    CountedRefObject* spNextController;  // 10
};

void CombatObjectBase_dtor(void* object);  // the base part's destructor

// src: reasoned name (the scalar deleting destructor of such an object, written out). Drops the counted
// reference, runs the base destructor, and returns the memory to the engine heap when bit 0 of flags is set.
CombatPathController* CombatPathController_scalar_deleting_dtor(CombatPathController* object, uint32_t flags)
{
    CountedRefObject* member = object->spNextController;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatPathController_scalar_deleting_dtor

// @f4 0x1409bb8a0
namespace ns_CombatTunnelPathController_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatTunnelPathController_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatTunnelPathController_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatTunnelPathController_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatTunnelPathController_scalar_deleting_dtor

// @f4 0x1409bb900  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatTunnelPathController_CombatObjectBase_Create {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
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

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// A pair of floats that start at the lowest float.  src: reasoned
struct AITimer {
    AITimer() : low(-3.402823466e+38f), high(-3.402823466e+38f) {}

    float low;
    float high;
};

// A byte that starts at 0xFF.  src: reasoned
struct ByteIndex {
    ByteIndex() : value(-1) {}

    int8_t value;
};

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatPathController : public CombatObjectBase {
public:
    CombatPathController() : path(0) {}
    virtual ~CombatPathController();

    CombatPathController* path;
};

// Moves a combat actor through a tunnel.  src: RTTI (vtable name); layout src: reasoned
class CombatTunnelPathController : public CombatPathController {
public:
    CombatTunnelPathController()
    {
    }
    ~CombatTunnelPathController();

    Counter state;
    uint32_t unknown1c;
    NiPointer<void> entry;
    NiPointer<void> exit;
    AITimer enterTime;
    AITimer exitTime;
    Counter count;
};

// Allocates and constructs a new CombatTunnelPathController.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().Allocate(0x48, 0, false);  // sizeof(CombatTunnelPathController)
    return memory ? new (memory) CombatTunnelPathController : 0;
}
}   // namespace ns_BSTDerivedCreator_CombatTunnelPathController_CombatObjectBase_Create

// @f4 0x1409bb9a0  game/ai/combat/CombatBlackboard.h:58
// src: reasoned name. A pointer-sized item.
struct PlacedPointerItem {
    void* value;
};

// src: reasoned name (one instance of a container template; the first parameter is the unused owner). Copies the
// value into the slot when there is one (placement new).
void CombatBlackboardMember_CombatBlackboardMemberBase_AITimer_CreateObject_CombatTunnelPath(void* owner, PlacedPointerItem* slot, const PlacedPointerItem* value)
{
    new (slot) PlacedPointerItem(*value);
}

// @f4 0x1409bb9b0  game/ai/combat/CombatBlackboard.h:57
// src: reasoned name. A pair of float bounds.
struct FloatBounds {
    float low;   // 00
    float high;  // 04
};

// src: reasoned name (one instance of a reset helper). Sets both bounds of a non-null pair to -FLT_MAX; the first
// argument is unused.
void CombatBlackboardMember_CombatBlackboardMemberBase_AITimer_CreateObject_CombatTunnelPath_2(void* unused, FloatBounds* bounds)
{
    if (bounds) {
        bounds->low = -FLT_MAX;
        bounds->high = -FLT_MAX;
    }
}

// @f4 0x1409bb9d0  bssystem/bstcreatefactory.h:111
// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_CombatTunnelPathController_CombatObjectBase_Destroy(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_CombatTunnelPathController_CombatObjectBase_Destroy(DeletableObject* object) const
{
    delete object;
}

// @f4 0x1409bb9f0  game/ai/combat/CombatBlackboard.h:59
// Does nothing (an empty override or callback).
void CombatBlackboardMember_CombatBlackboardMemberBase_AITimer_DestroyObject()
{
}

// @f4 0x1409bba00  game/ai/combat/CombatPath.h:660
// Does nothing (an empty override or callback).
void CombatPathController_Fail()
{
}

// @f4 0x1409bba10  game/ai/combat/CombatPath.h:659
// Does nothing (an empty override or callback).
void CombatPathController_Finish()
{
}

// @f4 0x1409bba20  game/ai/combat/CombatEvent.h:30

uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

// src: reasoned name (one instance of a template). Looks the name up and returns the id it gives.
uint32_t CombatEvent::GenerateClassType(const char* name)
{
    uint32_t id;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&id, name, 0, 0);
    return id;
}


// @f4 0x1409bba50  game/ai/combat/CombatPathUtilities.h:287
namespace ns_CombatPathMovementMessageEvent_CombatPathTeleportEvent_GetClassType {
extern uint32_t CombatPathMovementMessageEvent_local_static_guard;
extern uint32_t CombatPathTeleportEvent_GetClassType_local_static_guard;
extern uint32_t CombatPathTeleportEvent_GetClassType_uiType;
extern uint32_t CombatPathMovementMessageEvent_uiclassType;

extern "C" void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);

struct CombatPathTeleportEvent {
};

struct CombatPathMovementMessage {
};

template <typename T>
struct CombatPathMovementMessageEvent : CombatPathMovementMessage {
    static uint32_t GetClassType();
};

inline uint32_t GetCombatPathTeleportEventCRC()
{
    if (!(CombatPathTeleportEvent_GetClassType_local_static_guard & 1)) {
        CombatPathTeleportEvent_GetClassType_local_static_guard |= 1;
        uint32_t hash;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathTeleportEvent", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathTeleportEvent_GetClassType_uiType = hash;
    }
    return CombatPathTeleportEvent_GetClassType_uiType;
}

// src: PC_PDB_2019 0x1409bba50
uint32_t CombatPathMovementMessageEvent<CombatPathTeleportEvent>::GetClassType()
{
    if (!(CombatPathMovementMessageEvent_local_static_guard & 1)) {
        CombatPathMovementMessageEvent_local_static_guard |= 1;
        uint32_t crc = GetCombatPathTeleportEventCRC();
        CombatPathMovementMessageEvent_uiclassType = CombatObjectBase_GenerateClassType("CombatPathMovementMessageEvent") ^ crc;
    }
    return CombatPathMovementMessageEvent_uiclassType;
}
}   // namespace ns_CombatPathMovementMessageEvent_CombatPathTeleportEvent_GetClassType

// @f4 0x1409bbae0  game/ai/combat/CombatEvents.h:127
uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t CombatPathTeleportEvent_GetClassType_local_static_guard;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t CombatPathTeleportEvent_GetClassType_uiType;  // the cached type id

// src: STRING "CombatPathTeleportEvent" (the type name looked up once and cached); reasoned name for the rest. Returns the id of the
// type, computing it the first time.
uint32_t CombatPathTeleportEvent_GetClassType()
{
    uint32_t id;
    if (!(CombatPathTeleportEvent_GetClassType_local_static_guard & 1)) {
        CombatPathTeleportEvent_GetClassType_local_static_guard |= 1;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&id, "CombatPathTeleportEvent", 0, 0);
        CombatPathTeleportEvent_GetClassType_uiType = id;
    }
    return CombatPathTeleportEvent_GetClassType_uiType;
}

// @f4 0x1409bbb30  game/ai/combat/CombatTunnelPath.h:78
namespace ns_CombatTunnelPathController_GetClassType {
extern uint32_t CombatTunnelPathController_GetClassType_local_static_guard;
extern const char str_CombatTunnelPathController[];
extern uint32_t CombatTunnelPathController_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatTunnelPathController_GetClassType()
{
    if ((CombatTunnelPathController_GetClassType_local_static_guard & 1) == 0) {
        CombatTunnelPathController_GetClassType_local_static_guard |= 1;
        CombatTunnelPathController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTunnelPathController);
    }
    return CombatTunnelPathController_GetClassType_uiclassType;
}
}   // namespace ns_CombatTunnelPathController_GetClassType

// @f4 0x1409bbb70  game/ai/combat/CombatBlackboard.h:56
// Returns the fixed value 0x8; what the value means is not known yet.
int CombatBlackboardMember_CombatBlackboardMemberBase_AITimer_GetObjectSize()
{
    return 0x8;
}

// @f4 0x1409bbb80  game/ai/combat/CombatPath.h:656
// Does nothing (an empty override or callback).
void CombatPathController_Init()
{
}

// @f4 0x1409bbbb0  bspathfinding/BSPathingNode.h:258
struct BSPathingNode
{
    uint32_t BSPathingNode_IsWaypointNode() const;

    uint8_t unk00[0x2B];
    uint8_t unkBits : 3; // 0x2B
    uint8_t flag : 1;    // bit 3
};

// Returns flag bit 3.
uint32_t BSPathingNode::BSPathingNode_IsWaypointNode() const
{
    return flag;
}

// @f4 0x1409bbbc0  game/ai/combat/CombatBlackboard.inl:488
void AITimer_LoadGame(void*, void*, void*);

void CombatBlackboardMember_CombatBlackboardMemberBase_AITimer_LoadObject(void* apArg1, void* apArg2, void* apArg3)
{
    AITimer_LoadGame(apArg3, apArg2, apArg3);
}

// @f4 0x1409bbbd0  game/ai/combat/CombatBlackboard.inl:470
// src: reasoned name. Two floats compared by their sum.
struct FloatPair {
    float first;   // 00
    float second;  // 04
};

// src: reasoned name (one instance of a min-by-sum template; the first parameter is unused). Keeps in the first
// pair whichever of the two has the smaller sum.
void CombatBlackboardMember_CombatBlackboardMemberBase_AITimer_MergeObjects(void* owner, FloatPair* pair, const FloatPair* other)
{
    const FloatPair* smaller = (pair->second + pair->first > other->second + other->first) ? other : pair;
    *pair = *smaller;
}

// @f4 0x1409bbc00  shared/tesforms/gameplay/BGSMaterialType.h:67
struct BGSMaterialType
{
    uint32_t BGSMaterialType_QCanTunnel() const;

    uint8_t unk00[0x7C];
    uint32_t unkBits : 2; // 0x7C
    uint32_t flag : 1;    // bit 2
};

// Returns flag bit 2.
uint32_t BGSMaterialType::BGSMaterialType_QCanTunnel() const
{
    return flag;
}

// @f4 0x1409bbc10  game/ai/combat/CombatEvent.h:38
namespace ns_CombatEventT_CombatPathTeleportEvent_QEventID {
extern uint32_t CombatEventT_CombatPathTeleportEvent_uiEventID;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t CombatEventT_CombatPathTeleportEvent_QEventID()
{
    return CombatEventT_CombatPathTeleportEvent_uiEventID;
}
}   // namespace ns_CombatEventT_CombatPathTeleportEvent_QEventID

// @f4 0x1409bbc20  game/ai/combat/CombatTunnelPath.h:64
bool CombatTunnelPathController_QFlag(unsigned* flags, uint32_t mask)
{
    return (flags[16] & mask) != 0;
}

// @f4 0x1409bbc30  game/ai/combat/CombatEvents.h:114
// src: reasoned name. An owner with an embedded member at +0x8.
struct MemberOwner8 {
    char unk00[0x8];
    char member[1];  // 8
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatPathStartedEvent_QPath(MemberOwner8* owner)
{
    return owner->member;
}

// @f4 0x1409bbc40  bshavok/bhkCharacterController.h:721
// src: reasoned name. An object with a uint32_t field at +0x420.
struct FieldHolder_u32_420 {
    char unk00[0x420];
    uint32_t field;  // 420
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t bhkCharacterController_QSupportLayer(const FieldHolder_u32_420* holder)
{
    return holder->field;
}

// @f4 0x1409bbc50  bshavok/bhkCharacterController.h:719
// src: reasoned name. An object with a uint32_t field at +0x41c.
struct FieldHolder_u32_41c {
    char unk00[0x41c];
    uint32_t field;  // 41c
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t bhkCharacterController_QSupportMaterial(const FieldHolder_u32_41c* holder)
{
    return holder->field;
}

// @f4 0x1409bbc60  game/ai/combat/CombatBlackboard.inl:479
void AITimer_SaveGame(void*, void*, void*);

void CombatBlackboardMember_CombatBlackboardMemberBase_AITimer_SaveObject(void* apArg1, void* apArg2, void* apArg3)
{
    AITimer_SaveGame(apArg3, apArg2, apArg3);
}

// @f4 0x1409bbc70  game/ai/combat/CombatPathingRequest.h:89
// src: reasoned name. An object with a 32-bit flag word at +0x144.
class FlaggedObject144 {
public:
    void CombatPathingRequest_SetFlag(uint32_t mask, bool set);

    char unk000[0x144];
    uint32_t flags;  // 144
};

// Sets or clears the given flags.
void FlaggedObject144::CombatPathingRequest_SetFlag(uint32_t mask, bool set)
{
    if (set) {
        flags |= mask;
    } else {
        flags &= ~mask;
    }
}

// @f4 0x1409bbc90  game/ai/combat/CombatTunnelPath.h:64
namespace ns_CombatTunnelPathController_SetFlag {
// An object with 32-bit flags at +0x40.  src: reasoned name
struct CombatTunnelPathController {
    char unknown000[0x40];
    uint32_t Flags;

    void CombatTunnelPathController_SetFlag(int mask, bool on);
};

// Sets or clears the masked flags.
void CombatTunnelPathController::CombatTunnelPathController_SetFlag(int aFlags, bool abValue)
{
    if (abValue)
        Flags |= aFlags;
    else
        Flags &= ~aFlags;
}
}   // namespace ns_CombatTunnelPathController_SetFlag

// @f4 0x1409bbca0  game/ai/combat/CombatPathingRequest.h:113
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0x144];
    uint32_t flags;  // 144
};

// src: reasoned name. Stores the 2-bit value in the top bits of the flags.
void CombatPathingRequest_SetSearchType(Record* record, uint32_t value)
{
    record->flags &= 0x3FFFFFFF;
    record->flags |= value << 30;
}

// @f4 0x1409bbcc0  game/ai/combat/CombatPath.h:661
// Does nothing (an empty override or callback).
void CombatPathController_Shutdown()
{
}

// @f4 0x1409bbcd0  game/ai/combat/CombatPath.h:657
// Does nothing (an empty override or callback).
void CombatPathController_Start()
{
}

// @f4 0x142a73530  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTunnelPath {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTunnelPath();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTunnelPath() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTunnelPath);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTunnelPath

// @f4 0x142a73560  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatTunnelPath()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a73570  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTunnelPath;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTunnelPath()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTunnelPath);
}

// @f4 0x142a73580  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTunnelPath {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTunnelPath;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTunnelPath()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTunnelPath);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTunnelPath

// @f4 0x142a73590  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTunnelPath {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTunnelPath;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTunnelPath()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTunnelPath);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTunnelPath

// @f4 0x142a735a0  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatPathStartedEvent_uiEventID_CombatTunnelPath {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatPathStartedEvent_uiEventID;

void init_CombatEventT_CombatPathStartedEvent_uiEventID_CombatTunnelPath()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatPathStartedEvent_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}
}   // namespace ns_init_CombatEventT_CombatPathStartedEvent_uiEventID_CombatTunnelPath

// @f4 0x142a735c0  game/ai/combat/CombatEvent.inl:23
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatPathTeleportEvent_uiEventID;

void init_CombatEventT_CombatPathTeleportEvent_uiEventID_CombatTunnelPath()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatPathTeleportEvent_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}

// @f4 0x142a735e0  game/ai/combat/CombatTunnelPath.cpp:45
namespace ns_init_CombatTunnelPathRestrictTimerKey {
extern char str_CombatTunnelPathRestrictTimer;

extern KeyObject CombatTunnelPathRestrictTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_CombatTunnelPathRestrictTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatTunnelPathRestrictTimerKey() {
    CombatBlackboardMemberBase_ctor(&CombatTunnelPathRestrictTimerKey, &str_CombatTunnelPathRestrictTimer);
    CombatTunnelPathRestrictTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &CombatTunnelPathRestrictTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_CombatTunnelPathRestrictTimerKey);
}
}   // namespace ns_init_CombatTunnelPathRestrictTimerKey

// @f4 0x142a73660  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatTunnelPath {
extern float DEG_1_CombatTunnelPath;
extern float real_41700000;
extern float DEG_15_CombatTunnelPath;

void init_DEG_15_CombatTunnelPath()
{
	DEG_15_CombatTunnelPath = real_41700000 * DEG_1_CombatTunnelPath;
}
}   // namespace ns_init_DEG_15_CombatTunnelPath

// @f4 0x142a73680  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatTunnelPath {
extern float DEG_TO_RAD_CombatTunnelPath;
extern float DEG_1_CombatTunnelPath;

void init_DEG_1_CombatTunnelPath()
{
    DEG_1_CombatTunnelPath = DEG_TO_RAD_CombatTunnelPath;
}
}   // namespace ns_init_DEG_1_CombatTunnelPath

// @f4 0x142a736a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatTunnelPath[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatTunnelPath()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatTunnelPath, 0);
}

// @f4 0x142a736b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatTunnelPath {
extern float fHk2BSScaleSC_CombatTunnelPath;
extern float fBS2HkScaleSC_CombatTunnelPath;

float init_bhkConvert_fBS2HkScaleSC_CombatTunnelPath()
{
    fBS2HkScaleSC_CombatTunnelPath = 1.0f / fHk2BSScaleSC_CombatTunnelPath;
    return 1.0f / fHk2BSScaleSC_CombatTunnelPath;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatTunnelPath

// @f4 0x142a736d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatTunnelPath {
extern float DEG_15_CombatTunnelPath;
extern float fMaxAngleToConsiderForwardC_CombatTunnelPath;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatTunnelPath()
{
    fMaxAngleToConsiderForwardC_CombatTunnelPath = DEG_15_CombatTunnelPath;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatTunnelPath

// @f4 0x142a736f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatTunnelPath {
extern float DEG_1_CombatTunnelPath;
extern float fSmallAngleS_CombatTunnelPath;

void init_Movement_Constants_fSmallAngleS_CombatTunnelPath()
{
    fSmallAngleS_CombatTunnelPath = DEG_1_CombatTunnelPath;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatTunnelPath

// @f4 0x142a73710  bspathfinding/MovementDefines.h:208
extern float DEG_1_CombatTunnelPath;
extern float fSmallAngleSpeedS_CombatTunnelPath;

void init_Movement_Constants_fSmallAngleSpeedS_CombatTunnelPath()
{
    fSmallAngleSpeedS_CombatTunnelPath = DEG_1_CombatTunnelPath;
}

// @f4 0x142a73730  game/ai/combat/CombatTunnelPath.cpp:50
namespace ns_init_registerCombatTunnelPathController {
extern unsigned char registerCombatTunnelPathController[];
void AutoRegisterCombatObject_CombatTunnelPathController_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_registerCombatTunnelPathController();

void init_registerCombatTunnelPathController()
{
    AutoRegisterCombatObject_CombatTunnelPathController_ctor(registerCombatTunnelPathController);
    atexit_atonexit(atexit_registerCombatTunnelPathController);
}
}   // namespace ns_init_registerCombatTunnelPathController

// @f4 0x142a73750  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatTunnelPath {
extern float fBS2HkScaleSC_CombatTunnelPath;
extern float vBS2HkScaleSC_CombatTunnelPath;
extern float vBS2HkScaleSC_m128_f32_1_CombatTunnelPath;
extern float vBS2HkScaleSC_m128_f32_2_CombatTunnelPath;

void init_bhkConvert_vBS2HkScaleSC_CombatTunnelPath()
{
	vBS2HkScaleSC_CombatTunnelPath = fBS2HkScaleSC_CombatTunnelPath;
	vBS2HkScaleSC_m128_f32_1_CombatTunnelPath = fBS2HkScaleSC_CombatTunnelPath;
	vBS2HkScaleSC_m128_f32_2_CombatTunnelPath = fBS2HkScaleSC_CombatTunnelPath;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatTunnelPath

// @f4 0x142a73780  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatTunnelPath {
extern float fHk2BSScaleSC_CombatTunnelPath;
extern float vHk2BSScaleSC_CombatTunnelPath;
extern float vHk2BSScaleSC_m128_f32_1_CombatTunnelPath;
extern float vHk2BSScaleSC_m128_f32_2_CombatTunnelPath;

void init_bhkConvert_vHk2BSScaleSC_CombatTunnelPath()
{
	vHk2BSScaleSC_CombatTunnelPath = fHk2BSScaleSC_CombatTunnelPath;
	vHk2BSScaleSC_m128_f32_1_CombatTunnelPath = fHk2BSScaleSC_CombatTunnelPath;
	vHk2BSScaleSC_m128_f32_2_CombatTunnelPath = fHk2BSScaleSC_CombatTunnelPath;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatTunnelPath

// @f4 0x142bc5e70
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

// @f4 0x142bc5ed0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTunnelPath {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTunnelPath()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTunnelPath

// @f4 0x142bc5ee0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTunnelPath {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTunnelPath()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTunnelPath

// @f4 0x142bc5ef0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTunnelPath {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTunnelPath()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTunnelPath

// @f4 0x142bc5f00
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatTunnelPathRestrictTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CombatTunnelPathRestrictTimerKey() { CombatBlackboardMemberBase_dtor(&CombatTunnelPathRestrictTimerKey); }

// @f4 0x142bc5f10
namespace ns_atexit_registerCombatTunnelPathController {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatTunnelPathController;

void atexit_registerCombatTunnelPathController()
{
    registerCombatTunnelPathController = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatTunnelPathController
