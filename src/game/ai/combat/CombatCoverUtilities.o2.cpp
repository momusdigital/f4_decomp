// Functions of game/ai/combat/CombatCoverUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint2.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <cstdint>
#include <stdint.h>
#include "BSSpinLock.h"
#include <new>
#include "shared/AStarNode.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/BSPathingSearchParameters.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatPathingSearchPolicy.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyCovered.h"
#include "shared/CombatPathingSearchPolicyDistract.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/CombatPathingSearchPolicyTunnel.h"
#include "shared/IPathBuilderFactoryBase.h"
#include "shared/KeyObject.h"
#include "shared/Point3.h"
#include "shared/RefCounted.h"
#include "shared/BGSSaveGameBuffer.h"
#include "NiPointer.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "shared/BSPathingLockData.h"
#include "shared/BSPathingActorAttributes.h"
#include "Actor.h"
#include "shared/BSPathingSolution.h"
#include "shared/BSPathingRequest.h"
#include "shared/CombatObjectBase.h"
#include "fields/CombatCoverLocation.h"
#include "fields/CombatCoverSearch.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "types/IMovementParameters.h"
#include "types/BSPathingStart.h"
#include "types/BSPathingGoal.h"
#include "types/BSPathingSearchAreaRestrictions.h"
#include "types/BSPathingRestrictions.h"
#include "types/MeanderSettingsData.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmeshEdgeHandle.h"
#include "types/CombatCoverEdge.h"
#include "types/CombatCoverEdgeSegment.h"
#include "enums/BSCRC32.h"

// @f4 0x14101f4e0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
void CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f4f0  game/ai/combat/CombatPath.h:259
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();
    return;
}

// @f4 0x14101f500  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f510  game/ai/combat/CombatPath.h:259
void CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();
    return;
}

// @f4 0x14101f520  game/ai/combat/CombatCoverUtilities.h:762
namespace ns_CombatCoverSearchDebugData_GetObjectType {
extern uint32_t CombatCoverSearchDebugData_GetClassType_local_static_guard, CombatCoverSearchDebugData_GetClassType_uiclassType;
extern const char str_CombatCoverSearchDebugData[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoverSearchDebugData; caches the registered type ID.
uint32_t CombatCoverSearchDebugData_GetObjectType() {
    if (!(CombatCoverSearchDebugData_GetClassType_local_static_guard & 1)) {
        CombatCoverSearchDebugData_GetClassType_local_static_guard |= 1;
        return CombatCoverSearchDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoverSearchDebugData);
    }
    return CombatCoverSearchDebugData_GetClassType_uiclassType;
}
}   // namespace ns_CombatCoverSearchDebugData_GetObjectType

// @f4 0x14101f570  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatCoverUtilities {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

struct Actor
{
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_CombatCoverUtilities(Actor* object, uint32_t auiType)
{
    uint32_t cachedTypeID = CombatPathDestinationNone_GetClassType_local_static_guard;
    if ((cachedTypeID & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard = cachedTypeID | 1;
        cachedTypeID = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = cachedTypeID;
    }
    else
    {
        cachedTypeID = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (cachedTypeID == auiType && object != NULL)
        return &object->unknown100;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatCoverUtilities

// @f4 0x14101f5e0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern "C" {
    extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
    extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
    uint32_t CombatObjectBase_GenerateClassType(const char* name);
}

struct Base {
    uint8_t unk00[0xc8];
};

struct Derived : Base {
    uint32_t dummy;
};

// Looks up cached RTTI/type id for "CombatPathDestinationNone" and casts obj with offset adjustment.
// src: reasoned name
// src: RTTI
Derived* Cast(void* obj, uint32_t auiType) {
    uint32_t guard = CombatPathDestinationNone_GetClassType_local_static_guard;
    uint32_t id;
    if (!(guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard = guard | 1;
        id = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = id;
    } else {
        id = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    return (id == auiType && obj) ? (Derived*)((uint8_t*)obj + 0xc8) : 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f650  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

struct Actor
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(Actor* object, uint32_t auiType)
{
    uint32_t cachedTypeId;
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        cachedTypeId = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = cachedTypeId;
    }
    else
    {
        cachedTypeId = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (cachedTypeId == auiType && object != NULL)
        return &object->unknown0a8;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f6c0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct EmptyPathDestination
{
    // This query only needs the destination subobject's address.
};

struct PathRequest
{
    uint8_t requestHeader[0x70];
    EmptyPathDestination destination;
};

extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

inline uint32_t GetDestinationType()
{
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        const uint32_t type = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = type;
        return type;
    }
    return CombatPathDestinationNone_GetClassType_uiclassType;
}

EmptyPathDestination* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(PathRequest* request, uint32_t auiType)
{
    if (GetDestinationType() == auiType && request)
        return &request->destination;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f730  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct Actor
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover(Actor* object, uint32_t typeId);

uint8_t* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(Actor* object, uint32_t auiType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover(object, auiType) == auiType && object != NULL)
        return &object->unknown0d0;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f770  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover(void* a1);

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void* self, int auiType)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover(self);
    if (result == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x98;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f7b0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover(void* a1);

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void* self, int auiType)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover(self);
    if (result == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x78;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f7f0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover(void* a1);

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void* self, int auiType)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover(self);
    if (result == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x40;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f830  game/ai/combat/CombatPath.h:262
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}

// @f4 0x14101f840  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f850  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f890  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f8e0  game/ai/combat/CombatPath.h:275
// CombatPathT_GetPathingRequest_CombatCoverUtilities: qword getter at far offset 0xd0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetPathingRequest_CombatCoverUtilities(void* self) { return *(long long*)((char*)self + 0xd0); }

// @f4 0x14101f8f0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover: qword getter at far offset 0x98.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void* self) { return *(long long*)((char*)self + 0x98); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f900  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f910  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f920  game/ai/combat/CombatPath.h:293
__int64 CombatPathRequest_GetRequest_CombatPathingGoalPolicyFindCover(const __int64* value)
{
    return *value;
}

// @f4 0x14101f930  game/ai/combat/CombatPath.h:274
// CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover: qword getter at far offset 0xd0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void* self) { return *(long long*)((char*)self + 0xd0); }

// @f4 0x14101f940  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover: qword getter at far offset 0x98.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void* self) { return *(long long*)((char*)self + 0x98); }
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f950  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f960  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f970  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();

void CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f980  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();

void CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f990  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();

void CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f9a0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();

void CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f9b0  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
struct SearchPolicy;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* type, const char* name, uint32_t seed, bool ignoreCase);

SearchPolicy* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindCover(void* search, uint32_t requestedType)
{
    const uint32_t flags = CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
    uint32_t policyType;
    if (!(static_cast<uint8_t>(flags) & 1))
    {
        uint32_t nameHash = 0;
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard = flags | 1;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&nameHash, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, false);
        policyType = nameHash;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = policyType;
    }
    else
    {
        policyType = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }

    if (policyType == requestedType && search)
        return reinterpret_cast<SearchPolicy*>(static_cast<unsigned char*>(search) + 0x1e0);
    return 0;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x14101fa30  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

// the path request's data ahead of its search policy base.  src: reasoned
struct CombatPathRequestData {
    char data[0x1e0];
};


struct CombatPathRequest : CombatPathRequestData, CombatPathingSearchPolicy {
};

// src: reasoned name (returns the "CombatPathingSearchPolicyStandard" base when asked for that type id)
CombatPathingSearchPolicy* GetSearchPolicy(CombatPathRequest* request, uint32_t typeID)
{
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = hash;
    }
    CombatPathingSearchPolicy* policy = 0;
    if (CombatPathingSearchPolicyStandard_GetClassType_uiclassType == typeID) policy = request;
    return policy;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard

// @f4 0x14101fac0  game/ai/combat/combatpathingrequestgeneric.h:71
namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFindCover {
void CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();

void CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFindCover(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFindCover

// @f4 0x14101fad0  game/ai/combat/CombatCoverUtilities.h:506
namespace ns_CombatCoverLocation_HasCoverStance {
// Nothing in the executable names this function or the object it reads: no name covers the address and
// nothing anywhere refers to either, so both keep a placeholder built from the address.  The structure
// below is the read and nothing more - the code touches one dword at +0xa8 and writes nothing at all, so
// everything before that offset stays one opaque block rather than fields invented to fill it.
struct CombatCoverLocation
{
    unsigned char gap_00[0xa8];                 // +0x00: never looked at here
    unsigned int eActorStance;                      // +0xa8: the only storage this function reaches
    bool HasCoverStance() const;
};

// Asks whether the stored value sits inside the closed range 2 through 5.  The value is read once and the
// question is then asked of it twice, at both ends; that single read is what the code does rather than two
// reads of the member, and it is why the value is held here.  The answer occupies one byte and every way
// through the function answers it the same way, so the whole job is the comparison.
//
// The bounds are left as the two ends of the range on purpose: the code reaches one subtraction and one
// unsigned comparison, which is where a compiler folds a two-ended question, and writing the subtraction
// out by hand instead - even at the same length - lands the load in a different register and subtracts the
// other way round.  Which side of the range the value comes from is not part of the question: read as a
// signed number the same two ends fold the same way, so nothing here says how the field was declared.
bool CombatCoverLocation::HasCoverStance() const
{
    unsigned int value = eActorStance;

    return value >= 2 && value <= 5;
}
}   // namespace ns_CombatCoverLocation_HasCoverStance

// @f4 0x14101fae0  game/ai/combat/CombatCoverUtilities.h:682
struct Record
{
    unsigned __int64 field00, field08, field10, field18, field20, field28;
    float value;
};

// src: reasoned - checks whether the record's float value is negative.
bool IsRecordValueNegative(const Record* record)
{
    return 0.0f > record->value;
}

// @f4 0x14101faf0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_InitialReserve {
// BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 88-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 88);
}
}   // namespace ns_BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_InitialReserve

// @f4 0x14101fb30  bscore/BSTArray.inl:1486
namespace ns_BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_InitialReserve {
// BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_InitialReserve

// @f4 0x14101fb70  bscore/BSTArray.inl:1486
namespace ns_BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_InitialReserve {
// BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 24-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 24);
}
}   // namespace ns_BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_InitialReserve

// @f4 0x14101fdf0  game/ai/combat/CombatPath.inl:207
namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindCover {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer


// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatCoverSearch)
class CombatCoverSearch : public CombatObject {
};

class CombatPathingRequest;


// Goal policy: find cover.  src: PC_PDB_2019 CombatPathingGoalPolicyFindCover
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        spCoverSearch = static_cast<CombatCoverSearch*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatCoverSearch> spCoverSearch;
};


template <class Goal, class Search>
class CombatPathingRequestGeneric;

// A smart pointer to an intrusively counted object.  src: PC_PDB_2019 BSTSmartPointer
template <class T>
class Unknown_SmartPointer {
public:
    T* pObject;
};

// The path request wrapper of a pathing request type.  src: PC_PDB_2019 CombatPathRequest
template <class Request>
class CombatPathRequest {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown_SmartPointer<CombatPathingRequest> spRequest;
};

// A path request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathRequestGeneric
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> > {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Goal GoalData;
    Search SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x14101fdf0
template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> >::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindCover

// @f4 0x1410204f0  game/ai/combat/combatpathingrequestgeneric.inl:73
namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyFindCover {
// The reference manager of an intrusively counted smart pointer.  src: PC_PDB_2019 (BSTSmartPointer argument)
struct BSTSmartPointerIntrusiveRefCount {
};

// A smart pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

    T* pObject;
};


class BSPathingAvoidNodeArray;

// A BSTArray on the heap allocator.  src: PC_PDB_2019 BSTArray layout
template <class T>
class Unknown_HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A place on the navmesh.  src: PC_PDB_2019 BSPathingLocation


// A BSTSmallArray<unsigned int, 1>.  src: PC_PDB_2019 BSTSmallArray layout
struct Unknown_SmallArray {
    uint32_t capacityAndFlag;
    union {
        void* heap;
        uint32_t local;
    };
    BSTArrayBase base;
};

// The actors a path avoids.  src: PC_PDB_2019 MovementActorAvoidanceParameters
struct MovementActorAvoidanceParameters {
    Unknown_SmallArray Actors;
    uint32_t uiFlags;
};


// A request for a path.  src: PC_PDB_2019 BSPathingRequest, f4decomp_symbols.json (CopyTo)
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    virtual void CopyTo(BSPathingRequest* apOther) const;

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    Unknown_HeapArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

class CombatPathingSearchArea;

// A handle to an actor.  src: PC_PDB_2019 BSPointerHandle
template <class T>
class BSPointerHandle {
public:
    uint32_t uiHandle;
};

// A set of combat flags.  src: PC_PDB_2019 CombatFlagsT
template <class T>
class CombatFlagsT {
public:
    T Flags;
};


// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatCoverSearch)
class CombatCoverSearch : public CombatObject {
};

// A combat request for a path.  src: PC_PDB_2019 CombatPathingRequest
class CombatPathingRequest : public BSPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSPointerHandle<Actor> hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSTSmartPointer<BSPathingSolution> spUpdatingPath;
};


// Goal policy: find cover.  src: PC_PDB_2019 CombatPathingGoalPolicyFindCover
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        spCoverSearch = static_cast<CombatCoverSearch*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatCoverSearch> spCoverSearch;
};

// Search policy: the standard search.  src: PC_PDB_2019 CombatPathingSearchPolicyStandard
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// A combat pathing request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathingRequestGeneric
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    GoalPolicy GoalData;
    SearchPolicy SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x1410204f0
template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyFindCover

// @f4 0x141020570  game/ai/combat/CombatBlackboard.inl:488
namespace ns_CombatBlackboardMember_LoadObject_NiPointer {
extern "C" void* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* self);

struct RefCounted {
    void* vtable;
    long refCount;
};

extern "C" void CombatBlackboardMember_LoadObject_NiPointer(void* self, void* apLoadGameBuffer, RefCounted** apObject)
{
    RefCounted* obj = static_cast<RefCounted*>(CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));
    RefCounted* old = *apObject;
    if (old != obj) {
        if (obj != nullptr) {
            _InterlockedIncrement(&obj->refCount);
        }
        *apObject = obj;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void** vtbl = reinterpret_cast<void**>(old->vtable);
                typedef void (*ReleaseFunc)(RefCounted*);
                ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtbl[1]);
                release(old);
            }
        }
    }
}
}   // namespace ns_CombatBlackboardMember_LoadObject_NiPointer

// @f4 0x1410205c0  game/ai/combat/CombatBlackboard.inl:470
namespace ns_CombatBlackboardMember_MergeObjects_NiPointer {
class CombatBlackboardMemberBase;

class CombatCoverLocation;

template <class T0, class T1> class CombatBlackboardMember;

template <class T> class NiPointer;

// src: RTTI (slot 5 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>'s vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatBlackboardMember_MergeObjects_NiPointer(CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>* object)
{
}
}   // namespace ns_CombatBlackboardMember_MergeObjects_NiPointer

// @f4 0x1410205d0  game/ai/combat/CombatCoverUtilities.h:505
namespace ns_CombatCoverLocation_QActive {
struct CombatCoverLocation {
    char m_pad_0x0[0xac];
    unsigned Flags;
    unsigned QActive();
};

unsigned CombatCoverLocation::QActive() { return (Flags >> 13) & 1; }
}   // namespace ns_CombatCoverLocation_QActive

// @f4 0x1410205e0  game/ai/combat/CombatCoverUtilities.h:264
namespace ns_CombatCoverSearchData_QActor {
// CombatCoverSearchData_QActor: copy dword from arg1 to arg2, return arg2.
// src: reasoned â€” load/store/return-second shape (L42 companion).
int* CombatCoverSearchData_QActor(int* src, int* out) { *out = *src; return out; }
}   // namespace ns_CombatCoverSearchData_QActor

// @f4 0x1410205f0  game/ai/combat/CombatCoverUtilities.h:267
struct CoverSearchWeights
{
    float distanceWeight;
    float directionWeight;
    float exposureWeight;
    float pathWeight;
    float obstacleWeight;
    float heightWeight;
    float reachabilityWeight;
    float fullCoverWeight;
    float partialCoverWeight;
};

float CombatCoverSearchData_QActorAttackOffset(const CoverSearchWeights* weights, uint32_t coverKind)
{
    if (coverKind == 6)
        return weights->fullCoverWeight;
    return weights->partialCoverWeight;
}

// @f4 0x141020610  game/ai/combat/CombatCoverUtilities.h:265
namespace ns_CombatCoverSearchData_QActorRadius {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    float unk18;
};

float CombatCoverSearchData_QActorRadius(C* self)
{
    return self->unk18;
}
}   // namespace ns_CombatCoverSearchData_QActorRadius

// @f4 0x141020620  game/ai/combat/CombatCoverUtilities.h:268
// Stand-in for the object this getter reads; only the field at 0x24 is known.
struct Unk {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    float unk24;
};

float CombatCoverSearchData_QActorSpeed(Unk* obj) {
    return obj->unk24;
}

// @f4 0x141020630  game/ai/combat/CombatCoverUtilities.h:504
namespace ns_CombatCoverLocation_QActorStance {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    unsigned int unka8;
};

unsigned int CombatCoverLocation_QActorStance(C* self)
{
    return self->unka8;
}
}   // namespace ns_CombatCoverLocation_QActorStance

// @f4 0x141020640  bscore/BSTArray.inl:367
namespace ns_BSTArray_QAllocSize_bhkCollisionQueryResultHandle {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_QAllocSize_bhkCollisionQueryResultHandle(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_BSTArray_QAllocSize_bhkCollisionQueryResultHandle

// @f4 0x141020650  game/ai/combat/CombatCoverUtilities.h:496
// CombatCoverLocation_QAttackLocation: returns address 0x8c into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* CombatCoverLocation_QAttackLocation(void* self) { return (char*)self + 0x8c; }

// @f4 0x141020660  game/ai/combat/CombatCoverUtilities.h:503
namespace ns_CombatCoverLocation_QAttackOffset {
class CombatCoverLocation;
// src: reasoned - float at offset 0xb4
float CombatCoverLocation_QAttackOffset(const CombatCoverLocation* self)
{
    return ((fields::CombatCoverLocation *)self)->fAttackOffset;
}
}   // namespace ns_CombatCoverLocation_QAttackOffset

// @f4 0x141020670  game/ai/combat/CombatCoverUtilities.h:117
// An object whose byte at +6 carries a two-bit state in its low bits.
struct StateBitsObject
{
	unsigned int unk00;
	unsigned short unk04;
	unsigned char m_flags;  // 06

	bool CombatCoverData_QBothEdgesOpen() const;
};

// True when both low state bits are set.
bool StateBitsObject::CombatCoverData_QBothEdgesOpen() const
{
	return (m_flags & 3) == 3;
}

// @f4 0x141020680  game/ai/combat/CombatCoverUtilities.h:275
namespace ns_CombatCoverSearchData_QCanCrouch {
// An object with two byte counters at +0x2E and +0x2F (its earlier fields are not known here).
struct CombatCoverSearchData
{
	void* unk00;
	void* OptimalRange;
	void* MaximumRange;
	void* unk18;
	void* unk20;
	int unk28;
	short unk2C;
	unsigned char ucActorStandCoverHeight;  // 2E
	unsigned char ucActorCrouchCoverHeight;  // 2F

	bool CombatCoverSearchData_QCanCrouch() const;
};

// Whether the count at +0x2F is below the limit at +0x2E.
bool CombatCoverSearchData::CombatCoverSearchData_QCanCrouch() const
{
	return ucActorCrouchCoverHeight < ucActorStandCoverHeight;
}
}   // namespace ns_CombatCoverSearchData_QCanCrouch

// @f4 0x141020690  game/ai/combat/CombatCoverUtilities.h:215
namespace ns_CombatCoverEdgeSegment_QCenter {
struct CombatCoverEdgeSegment;

struct CombatCoverEdgeSegment
{
	char pad00[0x8];
	float f8;
	float fc;
    float QCenter();
};

float CombatCoverEdgeSegment::QCenter()
{

	return (fc + f8) * 0.5f;
}
}   // namespace ns_CombatCoverEdgeSegment_QCenter

// @f4 0x1410206b0  bspathfinding/BSNavmeshCoverEdge.h:78
namespace ns_BSNavmeshCoverEdge_QContinuous_CombatCoverUtilities {
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK;
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;

struct BSNavmeshCoverEdge {
    int usVertexArray;
    uint32_t uiData;
    uint32_t QContinuous() const;
};

uint32_t BSNavmeshCoverEdge::QContinuous() const
{
    return (BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask | BSNavmeshCoverEdgeBase_CONTINUOUS_MASK) & uiData;
}
}   // namespace ns_BSNavmeshCoverEdge_QContinuous_CombatCoverUtilities

// @f4 0x1410206c0  game/ai/combat/CombatCoverUtilities.h:386
// An 88-byte record held in an array by the owner below.
struct Record58
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
};

// An object whose array of 88-byte records starts at the pointer held at +0x88.
struct RecordArrayOwner
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	Record58* m_records;  // 88

	Record58* CombatCoverSearch_QCoverEdge(unsigned int a_index);
};

// Returns the address of record a_index.
Record58* RecordArrayOwner::CombatCoverSearch_QCoverEdge(unsigned int a_index)
{
	return &m_records[a_index];
}

// @f4 0x1410206d0  game/ai/combat/CombatCoverUtilities.h:174


// CombatCoverEdge_QCoverEdgeIndex: indexed word getter, table at 0x50.
// src: reasoned â€” unsigned index keeps zero-extend + scaled word load (L37).
unsigned short CombatCoverEdge::QCoverEdgeIndex(unsigned int index) const {
    return *(unsigned short*)((char*)this + 0x50 + (size_t)index * 2);
}


// @f4 0x1410206e0  game/ai/combat/CombatCoverUtilities.h:231
unsigned short CombatCoverEdgeLocation_QCoverEdgeIndex(const unsigned short* value)
{
    return *value;
}

// @f4 0x1410206f0  game/ai/combat/CombatCoverUtilities.h:148
namespace ns_CombatNavmeshCoverEdge_QCoverEdgeIndex {
struct CombatNavmeshCoverEdge {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t hEdge_pNavMesh;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t uiCoverKey;
    uint16_t usCoverEdgeIndex;
    unsigned int QCoverEdgeIndex();
};

unsigned int CombatNavmeshCoverEdge::QCoverEdgeIndex() {
    return usCoverEdgeIndex;
}
}   // namespace ns_CombatNavmeshCoverEdge_QCoverEdgeIndex

// @f4 0x141020700  game/ai/combat/CombatCoverUtilities.h:388
namespace ns_CombatCoverSearch_QCoverEdgeLocation {
// An object whose array of pointer-sized entries starts at the pointer held at +0xB8.
class CombatAimController;
struct CombatCoverSearch
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* SearchData_OptimalRange;
	void* SearchData_MaximumRange;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* SearchData_SecondaryThreatArray_pBuffer;
	void* unk70;
	void* unk78;
	CombatAimController* SearchData_spAimController;
	void* CoverEdgeArray_pBuffer;
	void* unk90;
	void* unk98;
	void* CoverEdgeSegmentArray_pBuffer;
	void* unkA8;
	void* unkB0;
	void** CoverEdgeLocationArray_pBuffer;  // B8

	void** CombatCoverSearch_QCoverEdgeLocation(unsigned int a_index);
};

// Returns the address of entry a_index.
void** CombatCoverSearch::CombatCoverSearch_QCoverEdgeLocation(unsigned int auiIndex)
{
	return &CoverEdgeLocationArray_pBuffer[auiIndex];
}
}   // namespace ns_CombatCoverSearch_QCoverEdgeLocation

// @f4 0x141020710  game/ai/combat/CombatCoverUtilities.h:389
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    unsigned int unkc8;
};

unsigned int CombatCoverSearch_QCoverEdgeLocationCount(C* self)
{
    return self->unkc8;
}

// @f4 0x141020720  game/ai/combat/CombatCoverUtilities.h:387
namespace ns_CombatCoverSearch_QCoverEdgeSegment {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAtA0Stride18(const uint64_t* const* fields, uint32_t auiIndex) {
    return fields[20] + static_cast<size_t>(auiIndex) * 3;
}
}   // namespace ns_CombatCoverSearch_QCoverEdgeSegment

// @f4 0x141020740  game/ai/combat/CombatCoverUtilities.h:232
namespace ns_CombatCoverEdgeLocation_QCoverEdgeSegmentIndex {
struct CombatCoverEdgeLocation {
    uint16_t usCoverEdgeIndex;
    uint16_t usCoverEdgeSegmentIndex;
    unsigned int QCoverEdgeSegmentIndex();
};

unsigned int CombatCoverEdgeLocation::QCoverEdgeSegmentIndex() {
    return usCoverEdgeSegmentIndex;
}
}   // namespace ns_CombatCoverEdgeLocation_QCoverEdgeSegmentIndex

// @f4 0x141020750  game/ai/combat/CombatCoverUtilities.h:147
namespace ns_CombatNavmeshCoverEdge_QCoverKey {
struct CombatNavmeshCoverEdge
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int hEdge_iEdgeIndex;
    int unk2c;
    int uiCoverKey;
    int QCoverKey() const;
};
int CombatNavmeshCoverEdge::QCoverKey() const
{
    return uiCoverKey;
}
}   // namespace ns_CombatNavmeshCoverEdge_QCoverKey

// @f4 0x141020760  game/ai/combat/CombatCoverUtilities.h:233
// The object whose float at 4 is read.
struct ScalarHolder
{
    uint32_t unk00;
    float value;
};

float CombatCoverEdgeLocation_QCoverOffset(ScalarHolder* self)
{
    return self->value;
}

// @f4 0x141020770  game/ai/combat/CombatCoverUtilities.h:110
namespace ns_CombatCoverData_QCoverType {
int CombatCoverData_QCoverType(int *value)
{
    return *value;
}
}   // namespace ns_CombatCoverData_QCoverType

// @f4 0x141020780  game/ai/combat/CombatCoverUtilities.h:512
namespace ns_CombatCoverLocation_QCoverType {
enum COVER_TYPE { COVER_NONE = 0, COVER_A = 1, COVER_B = 2, COVER_C = 3, COVER_D = 4 };

struct CombatFlagsT
{
    unsigned int flags;
    bool IsSet(int bit) const { return (flags >> bit) & 1; }
};

struct CombatCoverEdgeSegment
{
    char pad[6];
    short sFlags;
    bool IsFlagSet(int bit) const { return ((unsigned int)sFlags >> bit) & 1; }
};

class CombatCoverLocation
{
public:
    COVER_TYPE QCoverType() const;
    bool QLeanCover() const { return Flags.IsSet(10) && CoverEdgeSegment.IsFlagSet(2); }
    bool QBlindCover() const { return Flags.IsSet(10) && !CoverEdgeSegment.IsFlagSet(2); }
    char pad00[0x68];
    CombatCoverEdgeSegment CoverEdgeSegment;
    char pad2[0xac - 0x68 - 8];
    CombatFlagsT Flags;
};

// src: PC_PDB_2019 0x141020780
COVER_TYPE CombatCoverLocation::QCoverType() const
{
    if (Flags.IsSet(1))
        return COVER_A;
    if (QLeanCover())
        return COVER_C;
    return QBlindCover() ? COVER_B : COVER_D;
}
}   // namespace ns_CombatCoverLocation_QCoverType

// @f4 0x1410207f0  game/ai/combat/CombatCoverUtilities.h:282
namespace ns_CombatCoverSearchData_QCrouchCoverHeight {
struct CombatCoverSearchData {
    uint64_t unk00;
    uint64_t OptimalRange;
    uint64_t MaximumRange;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint16_t unk2C;
    uint8_t ucActorStandCoverHeight;
    uint8_t ucActorCrouchCoverHeight;
    unsigned int QCrouchCoverHeight();
};

unsigned int CombatCoverSearchData::QCrouchCoverHeight() {
    return ucActorCrouchCoverHeight;
}
}   // namespace ns_CombatCoverSearchData_QCrouchCoverHeight

// @f4 0x141020800  game/ai/combat/CombatCoverUtilities.h:497
struct MovementState {
    const NiPoint3* CombatCoverLocation_QCurrentCoverLocation() const;

    uint8_t unk00[0x80];
    NiPoint3 basePosition;
    NiPoint3 activePosition;
    uint8_t unk98[0x10];
    int32_t state;
};

// The position to use for the current state.
const NiPoint3* MovementState::CombatCoverLocation_QCurrentCoverLocation() const {
    switch (state) {
    case 2:
    case 3:
    case 4:
    case 5:
        return &activePosition;
    default:
        return &basePosition;
    }
}

// @f4 0x141020820  game/ai/combat/CombatCoverUtilities.h:412
// src: reasoned - float at offset 0x164
float CombatCoverSearch_QCurrentDistance(void* self)
{
    return ((fields::CombatCoverSearch *)self)->fCurrentDistance;
}

// @f4 0x141020830  game/ai/combat/CombatCoverUtilities.h:409
namespace ns_CombatCoverSearch_QCurrentLocation {
class CombatCoverSearch;
// CombatCoverSearch_QCurrentLocation: returns address 0x158 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* CombatCoverSearch_QCurrentLocation(const CombatCoverSearch* self) { return (char*)self + 0x158; }
}   // namespace ns_CombatCoverSearch_QCurrentLocation

// @f4 0x141020840  game/ai/combat/CombatPathBuilder.h:372
// CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel: qword getter at far offset 0x118.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(void* self) { return *(long long*)((char*)self + 0x118); }

// @f4 0x141020850  game/ai/combat/CombatPathBuilder.h:372
namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindCover {
// CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindCover: qword getter at far offset 0x118.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindCover(void* self) { return *(long long*)((char*)self + 0x118); }
}   // namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindCover

// @f4 0x141020860  game/ai/combat/CombatCoverUtilities.h:168
void* CombatCoverEdge_QEdge(void* value)
{
    return value;
}

// @f4 0x141020870  game/ai/combat/CombatCoverUtilities.h:145
namespace ns_CombatNavmeshCoverEdge_QEdge {
struct CombatNavmeshCoverEdge {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    void* QEdge();
};

void* CombatNavmeshCoverEdge::QEdge() {
    return &unk18;
}
}   // namespace ns_CombatNavmeshCoverEdge_QEdge

// @f4 0x141020880  game/ai/combat/CombatCoverUtilities.cpp:1601
namespace ns_CoverSegment_QEndIndex {
struct CoverSegment {
    uint64_t unk00;
    uint16_t usStartIndex;
    uint16_t usEndIndex;
    unsigned int QEndIndex();
};

unsigned int CoverSegment::QEndIndex() {
    return usEndIndex;
}
}   // namespace ns_CoverSegment_QEndIndex

// @f4 0x141020890  bspathfinding/BSNavmeshCoverEdge.h:86
namespace ns_BSNavmeshCoverEdge_QExtendEdge {
extern const uint32_t BSNavmeshCoverEdgeBase_EXTEND_EDGE_MASK[];

class BSNavmeshCoverEdge
{
public:
    uint16_t usVertexArray[4];
    uint32_t uiData;

    unsigned int QExtendEdge(unsigned int auiDirection) const;
};

// src: PC_PDB_2019 0x141020890
unsigned int BSNavmeshCoverEdge::QExtendEdge(unsigned int auiDirection) const
{
    uint64_t index = auiDirection;
    uint32_t data = *(const uint32_t*)((const uint8_t*)this + 4);
    const uint8_t* table = (const uint8_t*)BSNavmeshCoverEdgeBase_EXTEND_EDGE_MASK;
    index += index;
    data &= *(const uint32_t*)(table + index * 8);
    uint32_t shift = *(const uint32_t*)(table + index * 8 + 12);
    return data >> shift;
}
}   // namespace ns_BSNavmeshCoverEdge_QExtendEdge

// @f4 0x1410208b0  game/ai/combat/CombatCoverUtilities.h:118
// Reasoned: bit 4 or bit 3 of the signed 16-bit flags at 0x06, chosen by the argument.
struct CombatCoverData_QExtendEdge_Object
{
    bool CombatCoverData_QExtendEdge(int32_t which) const;

    uint8_t unk00[6];
    int16_t flags; // 0x06
};

bool CombatCoverData_QExtendEdge_Object::CombatCoverData_QExtendEdge(int32_t which) const
{
    int32_t f = flags;
    if (which)
        return (((uint32_t)f >> 4) & 1) ? true : false;
    return (((uint32_t)f >> 3) & 1) ? true : false;
}

// @f4 0x1410208e0  game/ai/combat/CombatCoverUtilities.h:108
namespace ns_CombatCoverData_QFlags {
// Reasoned: whether all bits of the mask are set in the 16-bit flags at 0x06.
struct CombatCoverData
{
    bool CombatCoverData_QFlags(uint16_t mask) const;

    uint8_t  unk00[6];
    uint16_t Flags; // 0x06
};

bool CombatCoverData::CombatCoverData_QFlags(uint16_t aFlags) const
{
    return (Flags & aFlags) == aFlags;
}
}   // namespace ns_CombatCoverData_QFlags

// @f4 0x141020900  game/ai/combat/CombatPathBuilder.h:366
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
struct CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel_Base {


    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
};


void* CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(void* self) {
    if (self) {
        return (void*)((uintptr_t)self + 0x1d0);
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x141020910  game/ai/combat/CombatPathBuilder.h:366
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindCover {
struct CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel_Base {


    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
};


void* CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindCover(void* self) {
    if (self) {
        return (void*)((uintptr_t)self + 0x1d0);
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindCover

// @f4 0x141020920  game/ai/combat/combatpathingrequestgeneric.h:67
// CombatPathingRequestGeneric_QGoalPolicy_CombatPathingGoalPolicyFindCover: returns address 0x168 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* CombatPathingRequestGeneric_QGoalPolicy_CombatPathingGoalPolicyFindCover(void* self) { return (char*)self + 0x168; }

// @f4 0x141020970  bspathfinding/BSNavmeshCoverEdge.h:84
namespace ns_BSNavmeshCoverEdge_QHasLOS_uint {
struct BSNavmeshCoverEdge_QHasLOS_uint_Info
{
    uint32_t mask;
    uint8_t  unk04[0xc];
};

extern const BSNavmeshCoverEdge_QHasLOS_uint_Info BSNavmeshCoverEdgeBase_LOS_MASK[]; // 16-byte entries

// Reasoned: this object's flags (0x04) under the mask for entry i.
struct BSNavmeshCoverEdge
{
    uint32_t BSNavmeshCoverEdge_QHasLOS_uint(uint32_t index) const;

    uint32_t usVertexArray;
    uint32_t uiData; // 0x04
};

uint32_t BSNavmeshCoverEdge::BSNavmeshCoverEdge_QHasLOS_uint(uint32_t auiDirection) const
{
    return BSNavmeshCoverEdgeBase_LOS_MASK[auiDirection].mask & uiData;
}
}   // namespace ns_BSNavmeshCoverEdge_QHasLOS_uint

// @f4 0x141020990  bspathfinding/BSNavmeshCoverEdge.h:83
namespace ns_BSNavmeshCoverEdge_QHasLOS_CombatCoverUtilities {
extern uint32_t BSNavmeshCoverEdgeBase_LOS_MASK;
extern uint32_t BSNavmeshCoverEdgeBase_LOS_MASK_1_uiMask;

struct BSNavmeshCoverEdge {
    int usVertexArray;
    uint32_t uiData;
    uint32_t QHasLOS() const;
};

uint32_t BSNavmeshCoverEdge::QHasLOS() const
{
    return (BSNavmeshCoverEdgeBase_LOS_MASK_1_uiMask | BSNavmeshCoverEdgeBase_LOS_MASK) & uiData;
}
}   // namespace ns_BSNavmeshCoverEdge_QHasLOS_CombatCoverUtilities

// @f4 0x1410209a0  game/ai/combat/CombatCoverUtilities.h:281
namespace ns_CombatCoverSearchData_QHighCoverHeight {
struct CombatCoverSearchData {
    uint64_t unk00;
    uint64_t OptimalRange;
    uint64_t MaximumRange;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint8_t ucActorMidCoverHeight;
    uint8_t ucActorHighCoverHeight;
    unsigned int QHighCoverHeight();
};

unsigned int CombatCoverSearchData::QHighCoverHeight() {
    return ucActorHighCoverHeight;
}
}   // namespace ns_CombatCoverSearchData_QHighCoverHeight

// @f4 0x1410209b0  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_CombatCoverMap_BSTSingletonSDMOpStaticBuffer_QInstance {
// BSTSingletonSDM_CombatCoverMap_BSTSingletonSDMOpStaticBuffer_QInstance: reads a global pointer.
// src: reasoned â€” DAT_-bound global load.
extern "C" void* BSTSingletonSDMBase_pinstanceS_CombatCoverMap;
void* BSTSingletonSDM_CombatCoverMap_BSTSingletonSDMOpStaticBuffer_QInstance(void* self) { return BSTSingletonSDMBase_pinstanceS_CombatCoverMap; }
}   // namespace ns_BSTSingletonSDM_CombatCoverMap_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x1410209c0  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_CombatCoverMap {
// BSTSingletonSDMBase_QInstance_CombatCoverMap: reads a global pointer.
// src: reasoned â€” DAT_-bound global load.
extern "C" void* BSTSingletonSDMBase_pinstanceS_CombatCoverMap;
void* BSTSingletonSDMBase_QInstance_CombatCoverMap(void* self) { return BSTSingletonSDMBase_pinstanceS_CombatCoverMap; }
}   // namespace ns_BSTSingletonSDMBase_QInstance_CombatCoverMap

// @f4 0x1410209d0  game/ai/combat/CombatCoverUtilities.h:214


// src: reasoned - indexed float at 0x10
float CombatCoverEdgeSegment::QLOSOffset(unsigned int index) const
{
    return ((float*)((char*)this + 0x10))[index];
}


// @f4 0x1410209e0  game/ai/combat/CombatCoverUtilities.h:113
// src: REASONED tests whether the leading 32-bit value is one.
bool IsLeadingValueOne(const uint32_t* value) {
    return *value == 1;
}

// @f4 0x1410209f0  game/ai/combat/CombatCoverUtilities.h:278
namespace ns_CombatCoverSearchData_QLowCoverHeight {
struct CombatCoverSearchData {
    uint64_t unk00;
    uint64_t OptimalRange;
    uint64_t MaximumRange;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
    uint8_t ucActorLowCoverHeight;
    unsigned int QLowCoverHeight();
};

unsigned int CombatCoverSearchData::QLowCoverHeight() {
    return ucActorLowCoverHeight;
}
}   // namespace ns_CombatCoverSearchData_QLowCoverHeight

// @f4 0x141020a00  game/ai/combat/CombatCoverUtilities.h:279
namespace ns_CombatCoverSearchData_QLowNarrowCoverHeight {
struct CombatCoverSearchData {
    uint64_t unk00;
    uint64_t OptimalRange;
    uint64_t MaximumRange;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
    uint8_t ucActorLowCoverHeight;
    uint8_t ucActorLowNarrowCoverHeight;
    unsigned int QLowNarrowCoverHeight();
};

unsigned int CombatCoverSearchData::QLowNarrowCoverHeight() {
    return ucActorLowNarrowCoverHeight;
}
}   // namespace ns_CombatCoverSearchData_QLowNarrowCoverHeight

// @f4 0x141020a10  shared/misc/GlobalFunc.h:725
namespace ns_FixedStrings_QMantleDistance {
extern char FixedStrings_strMantleDistance;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QMantleDistance() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QMantleDistance() const
{
    return &FixedStrings_strMantleDistance;
}
}   // namespace ns_FixedStrings_QMantleDistance

// @f4 0x141020a20  shared/misc/GlobalFunc.h:724
namespace ns_FixedStrings_QMantleHeight {
extern char FixedStrings_strMantleHeight;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QMantleHeight() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QMantleHeight() const
{
    return &FixedStrings_strMantleHeight;
}
}   // namespace ns_FixedStrings_QMantleHeight

// @f4 0x141020a30  game/ai/combat/CombatCoverUtilities.h:112
namespace ns_CombatCoverData_QMaxCoverHeight {
struct CombatCoverData {
    uint32_t eCoverType;
    uint8_t ucMinCoverHeight;
    uint8_t ucMaxCoverHeight;
    unsigned int QMaxCoverHeight();
};

unsigned int CombatCoverData::QMaxCoverHeight() {
    return ucMaxCoverHeight;
}
}   // namespace ns_CombatCoverData_QMaxCoverHeight

// @f4 0x141020a40  game/ai/combat/CombatCoverUtilities.cpp:1617
namespace ns_CoverHeightArray_QMaxHeight {
// CoverHeightArray_QMaxHeight: byte getter at far offset 0x211.
// src: reasoned â€” movzx via byte arithmetic (Q4).
unsigned char CoverHeightArray_QMaxHeight(void* self) { return *(unsigned char*)((char*)self + 0x211); }
}   // namespace ns_CoverHeightArray_QMaxHeight

// @f4 0x141020a50  game/ai/combat/CombatCoverUtilities.h:280
namespace ns_CombatCoverSearchData_QMidCoverHeight {
struct CombatCoverSearchData {
    uint64_t unk00;
    uint64_t OptimalRange;
    uint64_t MaximumRange;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint8_t ucActorMidCoverHeight;
    unsigned int QMidCoverHeight();
};

unsigned int CombatCoverSearchData::QMidCoverHeight() {
    return ucActorMidCoverHeight;
}
}   // namespace ns_CombatCoverSearchData_QMidCoverHeight

// @f4 0x141020a60  game/ai/combat/CombatCoverUtilities.h:111
namespace ns_CombatCoverData_QMinCoverHeight {
struct CombatCoverData {
    uint32_t eCoverType;
    uint8_t ucMinCoverHeight;
    unsigned int QMinCoverHeight();
};

unsigned int CombatCoverData::QMinCoverHeight() {
    return ucMinCoverHeight;
}
}   // namespace ns_CombatCoverData_QMinCoverHeight

// @f4 0x141020a70  game/ai/combat/CombatCoverUtilities.h:276
namespace ns_CombatCoverSearchData_QMinCoverHeight {
struct CombatCoverSearchData {
    uint64_t unk00;
    uint64_t OptimalRange;
    uint64_t MaximumRange;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t ucActorMinCoverHeight;
    unsigned int QMinCoverHeight();
};

unsigned int CombatCoverSearchData::QMinCoverHeight() {
    return ucActorMinCoverHeight;
}
}   // namespace ns_CombatCoverSearchData_QMinCoverHeight

// @f4 0x141020a80  game/ai/combat/CombatCoverUtilities.cpp:1616
// CoverHeightArray_QMinHeight: byte getter at far offset 0x210.
// src: reasoned â€” movzx via byte arithmetic (Q4).
unsigned char CoverHeightArray_QMinHeight(void* self) { return *(unsigned char*)((char*)self + 0x210); }

// @f4 0x141020a90  game/ai/combat/CombatCoverUtilities.h:508
namespace ns_CombatCoverLocation_QNarrowCover {
// An object with a signed 16-bit flag word at +0x6E (its earlier fields are not known here).
class BSNavmeshInfo;
struct CombatCoverLocation
{
	void* unk00;
	void* unk08;
	BSNavmeshInfo* CoverEdge_hEdge_pNavMeshInfo;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	int CoverEdgeSegment_eCoverType;
	short unk6C;
	short CoverEdgeSegment_Flags;  // 6E

	unsigned int CombatCoverLocation_QNarrowCover() const;
};

// Bit 2 of the flag word, as 0 or 1.
unsigned int CombatCoverLocation::CombatCoverLocation_QNarrowCover() const
{
	return (CoverEdgeSegment_Flags & 4u) >> 2;
}
}   // namespace ns_CombatCoverLocation_QNarrowCover

// @f4 0x141020aa0  game/ai/combat/CombatCoverUtilities.h:167
__int64 CombatCoverEdge_QNavmesh(const __int64* value)
{
    return *value;
}

// @f4 0x141020ab0  game/ai/combat/CombatCoverUtilities.h:146
struct CombatNavmeshCoverEdge {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSNavmesh* hEdge_pNavMesh;
    const BSNavmesh* QNavmesh();
};

const BSNavmesh* CombatNavmeshCoverEdge::QNavmesh() {
    return hEdge_pNavMesh;
}

// @f4 0x141020ac0  game/ai/combat/CombatCoverUtilities.h:171
namespace ns_CombatCoverEdge_QNormal {
struct CombatCoverEdge {
    uint64_t hEdge_pNavMeshInfo;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    void* QNormal();
};

void* CombatCoverEdge::QNormal() {
    return &unk30;
}
}   // namespace ns_CombatCoverEdge_QNormal

// @f4 0x141020ad0  game/ai/combat/CombatCoverUtilities.h:509
namespace ns_CombatCoverLocation_QPartialCover {
struct CombatCoverLocation {
    char m_pad_0x0[0xac];
    unsigned Flags;
    unsigned QPartialCover();
};

unsigned CombatCoverLocation::QPartialCover() { return (Flags >> 10) & 1; }
}   // namespace ns_CombatCoverLocation_QPartialCover

// @f4 0x141020ae0  shared/misc/GlobalFunc.h:689
namespace ns_FixedStrings_QPartialCover {
extern char FixedStrings_strPartialCover;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QPartialCover() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QPartialCover() const
{
    return &FixedStrings_strPartialCover;
}
}   // namespace ns_FixedStrings_QPartialCover

// @f4 0x141020af0  game/ai/combat/CombatCoverUtilities.h:511
namespace ns_CombatCoverLocation_QPartialExposedCover {
// Reasoned: whether flag bit 10 (0xac) is set and the 16-bit flag bit 2 (0x6e) is not set.
struct CombatCoverLocation
{
    bool CombatCoverLocation_QPartialExposedCover() const;
    bool IsA() const { return a ? true : false; }
    bool IsB() const { return ((uint32_t)(int32_t)CoverEdgeSegment_Flags >> 2) & 1; }

    uint8_t  unk00[0x6e];
    int16_t  CoverEdgeSegment_Flags; // 0x6e
    uint8_t  unk70[0x3c];
    uint32_t unkacLow : 10;
    uint32_t a : 1;
    uint32_t unkacHigh : 21;
};

bool CombatCoverLocation::CombatCoverLocation_QPartialExposedCover() const
{
    return IsA() && !IsB();
}
}   // namespace ns_CombatCoverLocation_QPartialExposedCover

// @f4 0x141020b10  game/ai/combat/CombatCoverUtilities.h:510
// Reasoned: whether flag bit 10 (0xac) is set and the 16-bit flag bit 2 (0x6e) is set.
struct CombatCoverLocation_QPartialNarrowCover_Object
{
    bool CombatCoverLocation_QPartialNarrowCover() const;
    bool IsA() const { return a ? true : false; }
    bool IsB() const { return ((uint32_t)(int32_t)flags6e >> 2) & 1; }

    uint8_t  unk00[0x6e];
    int16_t  flags6e; // 0x6e
    uint8_t  unk70[0x3c];
    uint32_t unkacLow : 10;
    uint32_t a : 1;
    uint32_t unkacHigh : 21;
};

bool CombatCoverLocation_QPartialNarrowCover_Object::CombatCoverLocation_QPartialNarrowCover() const
{
    return IsA() && IsB();
}

// @f4 0x141020b30  game/ai/combat/CombatCoverUtilities.h:401
namespace ns_CombatCoverSearch_QResultLock {
class CombatCoverSearch;
// CombatCoverSearch_QResultLock: returns address 0x16c into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* CombatCoverSearch_QResultLock(CombatCoverSearch* self) { return (char*)self + 0x16c; }
}   // namespace ns_CombatCoverSearch_QResultLock

// @f4 0x141020b40  game/ai/combat/CombatPathBuilder.h:367
extern "C" void* CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(void* self)
{
    if (self != nullptr)
    {
        return (void*)((uint8_t*)self + 0x1e0);
    }
    return nullptr;
}

// @f4 0x141020b50  game/ai/combat/CombatPathBuilder.h:367
extern "C" void* CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindCover(void* self)
{
    if (self != nullptr)
    {
        return (void*)((uint8_t*)self + 0x1e0);
    }
    return nullptr;
}

// @f4 0x141020b60  game/ai/combat/combatpathingrequestgeneric.h:68
// CombatPathingRequestGeneric_QSearchPolicy_CombatPathingGoalPolicyFindCover: returns address 0x178 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* CombatPathingRequestGeneric_QSearchPolicy_CombatPathingGoalPolicyFindCover(void* self) { return (char*)self + 0x178; }

// @f4 0x141020b70  game/ai/combat/CombatCoverUtilities.h:274
namespace ns_CombatCoverSearchData_QSecondaryThreatArray {
struct CombatCoverSearchData {
    uint64_t unk00;
    uint64_t OptimalRange;
    uint64_t MaximumRange;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint8_t unk58;
    void* QSecondaryThreatArray();
};

void* CombatCoverSearchData::QSecondaryThreatArray() {
    return &unk58;
}
}   // namespace ns_CombatCoverSearchData_QSecondaryThreatArray

// @f4 0x141020b80  game/ai/combat/CombatController.h:138
namespace ns_CombatController_QStance {
struct CombatController
{
    int unk00;
    int unk04;
    int unk08;
    int Map_uiSize;
    int Map_uiFree;
    int Map_uiLastFree;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int Lock_OwningThread;
    int Lock_uiLockCount;
    int uiRegisteredEvents;
    int uiModifiedCount;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int hAttacker;
    int hTarget;
    int hLastTarget;
    int eCurrentStance;
    int QStance() const;
};
int CombatController::QStance() const
{
    return eCurrentStance;
}
}   // namespace ns_CombatController_QStance

// @f4 0x141020b90  game/ai/combat/CombatCoverUtilities.cpp:1600
namespace ns_CoverSegment_QStartIndex {
struct CoverSegment {
    uint64_t unk00;
    uint16_t usStartIndex;
    unsigned int QStartIndex();
};

unsigned int CoverSegment::QStartIndex() {
    return usStartIndex;
}
}   // namespace ns_CoverSegment_QStartIndex

// @f4 0x141020ba0  game/ai/combat/CombatCoverUtilities.h:273
namespace ns_CombatCoverSearchData_QThreatAimLocation {
struct CombatCoverSearchData {
    uint64_t unk00;
    uint64_t OptimalRange;
    uint64_t MaximumRange;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
    void* QThreatAimLocation();
};

void* CombatCoverSearchData::QThreatAimLocation() {
    return &unk48;
}
}   // namespace ns_CombatCoverSearchData_QThreatAimLocation

// @f4 0x141020bb0  game/ai/combat/CombatCoverUtilities.h:421
struct ContainerStruct
{
    uint8_t unk00[0x138];
    void* unk138;
};

struct DataStruct
{
    uint8_t unk00[0xdc];
    uint8_t unkdc;
};

extern "C" uint8_t CombatCoverSearch_QTraversalFlags(ContainerStruct* self)
{
    void* data_ptr = self->unk138;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unkdc;
    }

    return 1;
}

// @f4 0x141020bd0  game/ai/combat/CombatPathBuilder.h:272
namespace ns_CombatNavmeshSearchNode_QUserData {
struct CombatNavmeshSearchNode {
    uint64_t pNavMesh;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t fDistance;
    uint16_t usUserData;
    unsigned int QUserData();
};

unsigned int CombatNavmeshSearchNode::QUserData() {
    return usUserData;
}
}   // namespace ns_CombatNavmeshSearchNode_QUserData

// @f4 0x141020be0  bspathfinding/BSNavmeshCoverEdge.h:72
namespace ns_BSNavmeshCoverEdge_QVertex {
// src: REASONED loads a word at the given unsigned index.
uint16_t ReadIndexedWord(const uint16_t* words, uint32_t auiDirection) {
    return words[auiDirection];
}
}   // namespace ns_BSNavmeshCoverEdge_QVertex

// @f4 0x141020bf0  game/ai/combat/CombatCoverUtilities.h:170
// Returns the address of element a_index of a run of points that starts two elements in (after a 24-byte header).
Point3* CombatCoverEdge_QVertex(Point3* a_points, unsigned int a_index)
{
	return &a_points[a_index + 2ull];
}

// @f4 0x141020c00  game/ai/combat/CombatCoverUtilities.h:144
namespace ns_CombatNavmeshCoverEdge_QVertex {
// Returns the address of element a_index of a run of points.
Point3* CombatNavmeshCoverEdge_QVertex(Point3* a_points, unsigned int auiIndex)
{
	return &a_points[auiIndex];
}
}   // namespace ns_CombatNavmeshCoverEdge_QVertex

// @f4 0x141020c10  bspathfinding/BSNavmeshCoverEdge.h:74
// The scale the table's counters are converted with.  src: reasoned name
extern "C" float BSNavmeshCoverEdgeBase_VERTEX_POSITION_MULT;

// Converts one table counter to a scaled float.  src: reasoned name
float BSNavmeshCoverEdge_QVertexPosition(const unsigned short* aTable, unsigned int aIndex)
{
    return aTable[aIndex] * BSNavmeshCoverEdgeBase_VERTEX_POSITION_MULT;
}

// @f4 0x141020c30  game/ai/combat/CombatCoverUtilities.h:277
namespace ns_CombatCoverSearchData_QVeryLowCoverHeight {
struct CombatCoverSearchData {
    uint64_t unk00;
    uint64_t OptimalRange;
    uint64_t MaximumRange;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t ucActorMinCoverHeight;
    uint8_t ucActorVeryLowCoverHeight;
    unsigned int QVeryLowCoverHeight();
};

unsigned int CombatCoverSearchData::QVeryLowCoverHeight() {
    return ucActorVeryLowCoverHeight;
}
}   // namespace ns_CombatCoverSearchData_QVeryLowCoverHeight

// @f4 0x141020c40  game/ai/combat/CombatPath.inl:112
namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyFindCover {
struct BSPathingRequest {
    virtual void Destroy(int);
    volatile long refCount;
};
struct SmartPtr {
    BSPathingRequest* ptr;
    SmartPtr(BSPathingRequest* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartPtr() {
        BSPathingRequest* r = ptr;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
};
extern "C" void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern "C" bool CombatPathManager_QueuePath(void*, void*, const SmartPtr& p);
bool CombatPathRequest_Queue_CombatPathingGoalPolicyFindCover(BSPathingRequest** self, void* apPath) {
    return CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, SmartPtr(*self));
}
}   // namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyFindCover

// @f4 0x141020c90  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 0xd0);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141020cf0  game/ai/combat/CombatPath.h:272
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}

// @f4 0x141020d50  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141020db0  game/ai/combat/CombatPath.h:272
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}

// @f4 0x141020e10  bspathfinding/bspathingstreamhelper.h:90
namespace ns_BSPathingStream_Trait_BSNavmeshInfo_Read_CombatCoverUtilities {
struct BSPathingStreamRead
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual uint8_t unknown060(uint32_t* outValue);
};

struct BSNavmeshInfoMap
{
    virtual void unknown000();
    virtual void GetNavMeshInfoFixID();
    virtual void* GetNavmeshInfo(uint32_t value);
};

extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

uint8_t BSPathingStream_Trait_BSNavmeshInfo_Read_CombatCoverUtilities(BSPathingStreamRead* object, void** arpVal)
{
    uint32_t value = 0;
    uint8_t success = object->unknown060(&value);
    if (value != 0)
    {
        *arpVal = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->GetNavmeshInfo(value);
    }
    else
    {
        *arpVal = NULL;
    }
    return success;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshInfo_Read_CombatCoverUtilities

// @f4 0x141020e80  bspathfinding/bspathingstreamhelper.h:167
namespace ns_BSPathingStream_Trait_BSNavmeshEdgeHandle_Read {
class BSPathingStreamRead {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_4e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_5b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class BSNavmeshInfoMap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t GetNavmeshInfo(uint32_t) = 0;
};

extern uint64_t BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

uint8_t BSPathingStream_Trait_BSNavmeshEdgeHandle_Read(uint64_t arStream, uint64_t arVal)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    reinterpret_cast<BSPathingStreamRead*>(arStream)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value4 = outputValue1;
    if (!(value4 == 0)) {
        const uint64_t value5 = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
        const uint64_t callResult2 = reinterpret_cast<BSNavmeshInfoMap*>(value5)->GetNavmeshInfo(value4);
        *reinterpret_cast<uint64_t*>(arVal) = callResult2;
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arStream);
        const uint64_t callResult3 = reinterpret_cast<DispatchInterface_4e*>(arStream)->Invoke(arVal + 0x8);
        const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arStream);
        reinterpret_cast<DispatchInterface_5b*>(arStream)->Invoke(arVal + 0x10);
        return 1;
    }
    *reinterpret_cast<uint64_t*>(arVal) = 0;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arStream);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_4e*>(arStream)->Invoke(arVal + 0x8);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_5b*>(arStream)->Invoke(arVal + 0x10);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshEdgeHandle_Read

// @f4 0x141020ef0  bspathfinding/bspathingstreamhelper.h:133
namespace ns_BSPathingStream_Trait_BSNavmeshTriHandle_Read {
class BSPathingStreamRead {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_4e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class BSNavmeshInfoMap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t GetNavmeshInfo(uint32_t) = 0;
};

extern uint64_t BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

uint8_t BSPathingStream_Trait_BSNavmeshTriHandle_Read(uint64_t arStream, uint64_t arVal)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    reinterpret_cast<BSPathingStreamRead*>(arStream)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value4 = outputValue1;
    if (!(value4 == 0)) {
        const uint64_t value5 = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
        const uint64_t callResult2 = reinterpret_cast<BSNavmeshInfoMap*>(value5)->GetNavmeshInfo(value4);
        *reinterpret_cast<uint64_t*>(arVal) = callResult2;
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arStream);
        reinterpret_cast<DispatchInterface_4e*>(arStream)->Invoke(arVal + 0x8);
        return 1;
    }
    *reinterpret_cast<uint64_t*>(arVal) = 0;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arStream);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_4e*>(arStream)->Invoke(arVal + 0x8);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshTriHandle_Read

// @f4 0x141020fb0  game/ai/combat/CombatPath.inl:175
namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyFindCover {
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
void CombatPathRequest_SaveGame_CombatPathingGoalPolicyFindCover(Holder* holder)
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
}   // namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyFindCover

// @f4 0x1410210a0  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover(void* p, void* arg);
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

void CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathingGoalPolicyFindCover(uint8_t* self, void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(self, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover(self + 208, apSaveGameBuffer);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* stream[2];
        PathingStreamSaveGame_ctor(stream, apSaveGameBuffer);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        stream[0][0x68 / 8](stream, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141021170  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatSharedPathT_CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover(void* p, void* arg);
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

void CombatPathT_SaveGame_CombatSharedPathT_CombatPathingGoalPolicyFindCover(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover(self + 152, arg);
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

// @f4 0x141021240  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover(void* p, void* arg);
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

void CombatPathT_SaveGame_CombatCoveredPath_CombatPathingGoalPolicyFindCover_CombatPathDestinationNone(uint8_t* self, void* apSaveGameBuffer)
{
    CombatCoveredPath_SaveGame(self, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover(self + 120, apSaveGameBuffer);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* stream[2];
        PathingStreamSaveGame_ctor(stream, apSaveGameBuffer);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        stream[0][0x68 / 8](stream, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141021310  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover(void* p, void* arg);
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

void CombatPathT_SaveGame_CombatPathingGoalPolicyFindCover_CombatPathDestinationNone(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover(self + 64, arg);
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

// @f4 0x1410213e0  game/ai/combat/combatpathingrequestgeneric.inl:62
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover {
struct Object;

struct CombatPathingSearchPolicyStandard
{
	char data[0x8];
};

struct Object
{
	char pad00[0x170];
	unsigned __int64 u170;
	CombatPathingSearchPolicyStandard k178;
};

void CombatPathingRequest_SaveGame();
void CombatObjectT_Save_CombatObject(unsigned __int64, unsigned __int64);
void CombatPathingSearchPolicyStandard_SaveGame(void*, unsigned __int64);

void CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover(Object* apThis, unsigned __int64 apSaveGameBuffer)
{
	CombatPathingRequest_SaveGame();
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, apThis->u170);
	CombatPathingSearchPolicyStandard_SaveGame(&apThis->k178, apSaveGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover

// @f4 0x141021430  game/ai/combat/CombatBlackboard.inl:479
namespace ns_CombatBlackboardMember_SaveObject_NiPointer {
void CombatObjectT_Save_CombatObject(void* a_target, void* a_value);

// A callback whose first argument is not used: passes the target and the value read through the reference on to
// CombatObjectT_Save_CombatObject.
void CombatBlackboardMember_SaveObject_NiPointer(void* a_context, void* apSaveGameBuffer, void* const& apObject)
{
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, apObject);
}
}   // namespace ns_CombatBlackboardMember_SaveObject_NiPointer

// @f4 0x141021440  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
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
    const T& operator[](uint32_t i) const { return data[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return data[size - 1]; }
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

extern int32_t BSTArray_ForEach_lambda_e9b7368c(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_e9b7368c(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_lambda_e9b7368c(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyFindCover {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch; // +0x08 (+0x1d8)
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};


template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
protected:
    bool StartSearch();
};

// src: PC_PDB_2019 0x141021440
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        if (StartSearch()) {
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

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x1410216f0  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard {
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

    void FinishedSearch();
};

class BSNavmesh;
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

struct BSFastNavmeshEdgeHandle {
    uint64_t pNavMesh;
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
    const T& Back() const { return data[size - 1]; }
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

extern int32_t BSTArray_ForEach_lambda_e9b7368c(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_e9b7368c(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_lambda_e9b7368c(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyFindCover {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch; // +0x08 (+0x1d8)
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
protected:
    bool StartSearch();
};

// src: PC_PDB_2019 0x1410216f0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        if (StartSearch()) {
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

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard

// @f4 0x141021bf0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_bhkCollisionQueryResultHandle {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_bhkCollisionQueryResultHandle(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_bhkCollisionQueryResultHandle(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_SetAllocSize_bhkCollisionQueryResultHandle

// @f4 0x141021d90  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_EdgeData {
class CountedArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool BSTArray_SetSize_EdgeData(uint32_t count);
};
bool BSTArrayHeapAllocator_Allocate(CountedArray* self, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(CountedArray* self, uint32_t count, uint32_t oldCount,
                   uint32_t frontCount, uint32_t backCount, uint32_t itemSize);
bool CountedArray::BSTArray_SetSize_EdgeData(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (this->data != nullptr)
            this->size = aiNewSize;
    } else if (aiNewSize == this->size) {
        ok = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0)
            ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 0x24);
        else
            ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, this->size, 0, 0, 0x24);
    }
    if (ok)
        this->size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_SetSize_EdgeData

// @f4 0x141021e20  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatCoverUtilities {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatCoverUtilities(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 256, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatCoverUtilities

// @f4 0x141021e30  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 200, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141021e40  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 168, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141021e50  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 112, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141021e60  game/ai/combat/CombatPath.h:302
namespace ns_CombatPathRequest_SetupRequest_CombatPathingGoalPolicyFindCover {
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatPathingGoalPolicyFindCover()
{
}
}   // namespace ns_CombatPathRequest_SetupRequest_CombatPathingGoalPolicyFindCover

// @f4 0x141021e70  game/ai/combat/CombatPath.h:270
namespace ns_CombatPathT_SetupRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
class CombatCoveredPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

// src: RTTI (slot 24 of CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141021e80  game/ai/combat/CombatPath.h:270
namespace ns_CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

// src: RTTI (slot 24 of CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141021e90  game/ai/combat/CombatPath.h:270
namespace ns_CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
class CombatCoveredPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

// src: RTTI (slot 24 of CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141021ea0  game/ai/combat/CombatPath.h:270
namespace ns_CombatPathT_SetupRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

// src: RTTI (slot 24 of CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141021eb0  game/ai/combat/combatpathingrequestgeneric.inl:30
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFindCover {
extern "C" bool CombatPathingRequest_SetupSearch(void* self, void* a);
extern "C" void* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindCover(void* sink);
extern "C" void* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(void* sink);

struct Cls {
    uint8_t unk00[0x168];
    void* unk_168;
    void* unk_170;
    void* unk_178;
    void* unk_180;
    void* unk_188;
};

extern "C" bool CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFindCover(Cls* self, void* apSearch)
{
    bool result = CombatPathingRequest_SetupSearch(self, apSearch);
    if (result) {
        void* p1 = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindCover(apSearch);
        if (p1 != nullptr) {
            *reinterpret_cast<void**>(p1) = self->unk_168;
            void* old = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p1) + 8);
            void* nw = self->unk_170;
            if (old != nw) {
                if (nw != nullptr) {
                    _InterlockedIncrement(&reinterpret_cast<RefCounted*>(nw)->refCount);
                }
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p1) + 8) = nw;
                if (old != nullptr) {
                    if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(old)->refCount) == 0) {
                        void** vtbl = *reinterpret_cast<void***>(old);
                        reinterpret_cast<void(*)(void*)>(vtbl[1])(old);
                    }
                }
            }
        }
        void* p2 = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(apSearch);
        if (p2 != nullptr) {
            *reinterpret_cast<void**>(p2) = self->unk_178;
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p2) + 8) = self->unk_180;
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p2) + 0x10) = self->unk_188;
        }
    }
    return result;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFindCover

// @f4 0x141022060  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFindCover(void*, void*);

void* CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindCover(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141022070  game/ai/combat/CombatPath.h:271
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFindCover(void*, void*);

void* CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindCover(rcx + 152, rcx);
}

// @f4 0x141022080  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFindCover(void*, void*);

void* CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindCover(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141022090  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFindCover(void*, void*);

void* CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindCover(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x1410220a0  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct CombatCoverLocation
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;           // 0x08
};

struct CombatCoverSearchResult
{
    char pad00[0x18];
    CombatCoverLocation* spCoverLocation;          // 0x18
};

struct CombatCoverSearch
{
    char pad00[0x130];
    CombatCoverSearchResult* pCoverSearchResult;             // 0x130
};

class CombatPathingRequest
{
public:
    virtual void v0();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual bool Check(void* owner);  // 0x48
};

struct Owner
{
    char pad00[0x118];
    void* flagged;                    // 0x118
    char pad120[0x170 - 0x120];
    CombatPathingRequest* checker;       // 0x170
    char pad178[0x1d8 - 0x178];
    CombatCoverSearch* inner;           // 0x1d8

    bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel();
};

//@@BODY
bool Owner::CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel()
{
    bool result = flagged != 0;
    if (!result && checker->Check(this))
    {
        CombatCoverSearchResult* s = inner->pCoverSearchResult;
        if (s)
        {
            CombatCoverLocation* p = s->spCoverLocation;
            if (p)
            {
                s->spCoverLocation = 0;
                if (AtomicDecrement(&p->refCount) == 0)
                    p->DeleteThis();
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x141022130  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct CombatCoverLocation
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;           // 0x08
};

struct CombatCoverSearchResult
{
    char pad00[0x18];
    CombatCoverLocation* spCoverLocation;          // 0x18
};

struct CombatCoverSearch
{
    char pad00[0x130];
    CombatCoverSearchResult* pCoverSearchResult;             // 0x130
};

class CombatPathingRequest
{
public:
    virtual void v0();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual bool Check(void* owner);  // 0x48
};

struct Owner
{
    char pad00[0x118];
    void* flagged;                    // 0x118
    char pad120[0x170 - 0x120];
    CombatPathingRequest* checker;       // 0x170
    char pad178[0x1d8 - 0x178];
    CombatCoverSearch* inner;           // 0x1d8

    bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard();
};

//@@BODY
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyStandard>::StartSearch in the 2019 PC symbols; placeholder name kept (template: CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyStandard>::StartSearch)
bool Owner::CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard()
{
    bool result = flagged != 0;
    if (!result && checker->Check(this))
    {
        CombatCoverSearchResult* s = inner->pCoverSearchResult;
        if (s)
        {
            CombatCoverLocation* p = s->spCoverLocation;
            if (p)
            {
                s->spCoverLocation = 0;
                if (AtomicDecrement(&p->refCount) == 0)
                    p->DeleteThis();
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard

// @f4 0x141022200  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoverUtilities {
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

void CombatPathT_UpdateDestination_CombatCoverUtilities(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoverUtilities

// @f4 0x141022230  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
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

void CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141022260  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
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

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141022290  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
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

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x1410222c0  bspathfinding/bspathingstreamhelper.h:83
// Reasoned: calls the virtual at 0x58 with the referenced value, or 0.
class BSPathingStream_Trait_BSNavmeshInfo_Write_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();    virtual void Set(uint32_t value); // 0x58

    void BSPathingStream_Trait_BSNavmeshInfo_Write(const uint32_t* value);
};

void BSPathingStream_Trait_BSNavmeshInfo_Write_Object::BSPathingStream_Trait_BSNavmeshInfo_Write(const uint32_t* value)
{
    uint32_t v = 0;
    if (value)
        v = *value;
    Set(v);
}

// @f4 0x1410222e0  bspathfinding/bspathingstreamhelper.h:161
namespace ns_BSPathingStream_Trait_BSNavmeshEdgeHandle_Write {
// Output stream interface: 32-bit writes at slot 5, 16-bit writes at slot 6, identifier writes at slot 11.
class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void WriteUInt32(uint32_t value);
    virtual void WriteUInt16(uint16_t value);
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void WriteID(uint32_t id);
};


// Writes the record: the object's identifier (zero when none), the kind, then the value.
bool BSPathingStream_Trait_BSNavmeshEdgeHandle_Write(BSPathingStreamWrite* arStream, const BSNavmeshEdgeHandle* arVal)
{
    BSNavmeshInfo* object = arVal->pNavMeshInfo;
    uint32_t id = 0;
    if (object)
        id = object->NavMeshID;
    arStream->WriteID(id);
    arStream->WriteUInt16(arVal->usTriangle);
    arStream->WriteUInt32(arVal->iEdgeIndex);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshEdgeHandle_Write

// @f4 0x141022330  bspathfinding/bspathingstreamhelper.h:127
namespace ns_BSPathingStream_Trait_BSNavmeshTriHandle_Write {
struct BSPathingStreamWrite {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30(uint16_t value);
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void DoWriteNumericID(uint32_t value);
};

struct BSNavmeshTriHandle {
    uint32_t* pNavMeshInfo;
    uint16_t usTriangle;
};

extern "C" bool BSPathingStream_Trait_BSNavmeshTriHandle_Write(BSPathingStreamWrite* arStream, BSNavmeshTriHandle* arVal)
{
    uint32_t* p = arVal->pNavMeshInfo;
    uint32_t value = 0;
    if (p != nullptr) {
        value = *p;
    }
    arStream->DoWriteNumericID(value);
    arStream->vf30(arVal->usTriangle);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshTriHandle_Write

// @f4 0x142ab7db0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverUtilities {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverUtilities();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverUtilities() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverUtilities);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverUtilities

// @f4 0x142ab7de0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatCoverUtilities()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab7df0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverUtilities {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverUtilities();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverUtilities()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverUtilities

// @f4 0x142ab7e00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverUtilities {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverUtilities();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverUtilities()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverUtilities

// @f4 0x142ab7e10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatCoverUtilities {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatCoverUtilities();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatCoverUtilities()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatCoverUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatCoverUtilities

// @f4 0x142ab7e20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverUtilities {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverUtilities();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverUtilities()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverUtilities

// @f4 0x142ab7e30  game/ai/combat/CombatCoverUtilities.cpp:147
namespace ns_init_CombatCurrentCoverLocationKey {
extern char str_CombatCurrentCoverLocation;

extern KeyObject CombatCurrentCoverLocationKey;
extern char CombatBlackboardKey_NiPointer_CombatCoverLocation_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_CombatCurrentCoverLocationKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatCurrentCoverLocationKey() {
    CombatBlackboardMemberBase_ctor(&CombatCurrentCoverLocationKey, &str_CombatCurrentCoverLocation);
    CombatCurrentCoverLocationKey.vtable = &CombatBlackboardKey_NiPointer_CombatCoverLocation_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &CombatCurrentCoverLocationKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_CombatCurrentCoverLocationKey);
}
}   // namespace ns_init_CombatCurrentCoverLocationKey

// @f4 0x142ab7eb0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatCoverUtilities {
extern float DEG_1_CombatCoverUtilities;
extern float DEG_15_CombatCoverUtilities;

// Derives one global setting from another at startup.
void init_DEG_15_CombatCoverUtilities()
{
    DEG_15_CombatCoverUtilities = DEG_1_CombatCoverUtilities * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatCoverUtilities

// @f4 0x142ab7ed0  bscore/bscoremath.h:56
namespace ns_init_DEG_180_CombatCoverUtilities {
extern float DEG_1_CombatCoverUtilities;
extern float DEG_180_CombatCoverUtilities;

// Derives one global setting from another at startup.
void init_DEG_180_CombatCoverUtilities()
{
    DEG_180_CombatCoverUtilities = DEG_1_CombatCoverUtilities * 180.0f;
}
}   // namespace ns_init_DEG_180_CombatCoverUtilities

// @f4 0x142ab7ef0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatCoverUtilities {
extern float DEG_TO_RAD_CombatCoverUtilities;
extern float DEG_1_CombatCoverUtilities;

void init_DEG_1_CombatCoverUtilities()
{
    DEG_1_CombatCoverUtilities = DEG_TO_RAD_CombatCoverUtilities;
}
}   // namespace ns_init_DEG_1_CombatCoverUtilities

// @f4 0x142ab7f10  bscore/bscoremath.h:48
namespace ns_init_DEG_30_CombatCoverUtilities {
extern float DEG_1_CombatCoverUtilities;
extern float DEG_30_CombatCoverUtilities;

// Derives one global setting from another at startup.
void init_DEG_30_CombatCoverUtilities()
{
    DEG_30_CombatCoverUtilities = DEG_1_CombatCoverUtilities * 30.0f;
}
}   // namespace ns_init_DEG_30_CombatCoverUtilities

// @f4 0x142ab7f30  bscore/bscoremath.h:52
namespace ns_init_DEG_90_CombatCoverUtilities {
extern float DEG_1_CombatCoverUtilities;
extern float DEG_90_CombatCoverUtilities;

// Derives one global setting from another at startup.
void init_DEG_90_CombatCoverUtilities()
{
    DEG_90_CombatCoverUtilities = DEG_1_CombatCoverUtilities * 90.0f;
}
}   // namespace ns_init_DEG_90_CombatCoverUtilities

// @f4 0x142ab7f50  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatCoverUtilities {
extern unsigned char EmptyIdentifierSC_CombatCoverUtilities[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatCoverUtilities()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatCoverUtilities, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatCoverUtilities

// @f4 0x142ab7f60  game/ai/combat/CombatCoverUtilities.cpp:124
namespace ns_init_autoRegisterCombatPathingRequestFindCover {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindCover(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindCover(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindCover(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingRequestFindCover();

extern StaticSlot autoRegisterCombatPathingRequestFindCover;
extern StaticSlot autoRegisterCombatPathingRequestFindCover_at_8;
extern StaticSlot autoRegisterCombatPathingRequestFindCover_at_10;
extern StaticSlot autoRegisterCombatPathingRequestFindCover_at_18;
extern StaticSlot autoRegisterCombatPathingRequestFindCover_at_20;
extern StaticSlot autoRegisterCombatPathingRequestFindCover_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_13;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_14;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindCover_CombatPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindCover_CombatCoveredPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_15;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_16;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestFindCover() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindCover(&autoRegisterCombatPathingRequestFindCover, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindCover(&autoRegisterCombatPathingRequestFindCover_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindCover(&autoRegisterCombatPathingRequestFindCover_at_10);
    autoRegisterCombatPathingRequestFindCover.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_13;
    autoRegisterCombatPathingRequestFindCover_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_14;
    autoRegisterCombatPathingRequestFindCover_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindCover_CombatPath;
    autoRegisterCombatPathingRequestFindCover_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindCover_CombatCoveredPath;
    autoRegisterCombatPathingRequestFindCover_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_15;
    autoRegisterCombatPathingRequestFindCover_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_16;
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestFindCover);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestFindCover

// @f4 0x142ab8000  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_CombatCoverUtilities;
extern float fBS2HkScaleSC_CombatCoverUtilities;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatCoverUtilities()
{
    fBS2HkScaleSC_CombatCoverUtilities = 1.0f / fHk2BSScaleSC_CombatCoverUtilities;
}

// @f4 0x142ab8020  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatCoverUtilities {
extern float DEG_15_CombatCoverUtilities;
extern float fMaxAngleToConsiderForwardC_CombatCoverUtilities;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatCoverUtilities()
{
    fMaxAngleToConsiderForwardC_CombatCoverUtilities = DEG_15_CombatCoverUtilities;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatCoverUtilities

// @f4 0x142ab8040  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatCoverUtilities {
extern float DEG_1_CombatCoverUtilities;
extern float fSmallAngleS_CombatCoverUtilities;

void init_Movement_Constants_fSmallAngleS_CombatCoverUtilities()
{
    fSmallAngleS_CombatCoverUtilities = DEG_1_CombatCoverUtilities;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatCoverUtilities

// @f4 0x142ab8060  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatCoverUtilities {
extern float DEG_1_CombatCoverUtilities;
extern float fSmallAngleSpeedS_CombatCoverUtilities;

void init_Movement_Constants_fSmallAngleSpeedS_CombatCoverUtilities()
{
    fSmallAngleSpeedS_CombatCoverUtilities = DEG_1_CombatCoverUtilities;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatCoverUtilities

// @f4 0x142ab8080  game/ai/combat/CombatCoverUtilities.cpp:118
namespace ns_init_registerCombatCoverLocation {
struct GlobalObject;
extern GlobalObject registerCombatCoverLocation;
void AutoRegisterCombatObject_CombatCoverLocation_ctor(GlobalObject* object);
void atexit_registerCombatCoverLocation();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatCoverLocation()
{
    AutoRegisterCombatObject_CombatCoverLocation_ctor(&registerCombatCoverLocation);
    return atexit_atonexit(atexit_registerCombatCoverLocation);
}
}   // namespace ns_init_registerCombatCoverLocation

// @f4 0x142ab80a0  game/ai/combat/CombatCoverUtilities.cpp:116
namespace ns_init_registerCombatCoverSearch {
struct GlobalObject;
extern GlobalObject registerCombatCoverSearch;
void AutoRegisterCombatObject_CombatCoverSearch_ctor(GlobalObject* object);
void atexit_registerCombatCoverSearch();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatCoverSearch()
{
    AutoRegisterCombatObject_CombatCoverSearch_ctor(&registerCombatCoverSearch);
    return atexit_atonexit(atexit_registerCombatCoverSearch);
}
}   // namespace ns_init_registerCombatCoverSearch

// @f4 0x142ab80c0  game/ai/combat/CombatCoverUtilities.cpp:119
namespace ns_init_registerCombatCoverSearchDebugData {
struct GlobalObject;
extern GlobalObject registerCombatCoverSearchDebugData;
void AutoRegisterCombatObject_CombatCoverSearchDebugData_ctor(GlobalObject* object);
void atexit_registerCombatCoverSearchDebugData();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatCoverSearchDebugData()
{
    AutoRegisterCombatObject_CombatCoverSearchDebugData_ctor(&registerCombatCoverSearchDebugData);
    return atexit_atonexit(atexit_registerCombatCoverSearchDebugData);
}
}   // namespace ns_init_registerCombatCoverSearchDebugData

// @f4 0x142ab80e0  game/ai/combat/CombatCoverUtilities.cpp:117
namespace ns_init_registerCombatCoverSearchResult {
struct GlobalObject;
extern GlobalObject registerCombatCoverSearchResult;
void AutoRegisterCombatObject_CombatCoverSearchResult_ctor(GlobalObject* object);
void atexit_registerCombatCoverSearchResult();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatCoverSearchResult()
{
    AutoRegisterCombatObject_CombatCoverSearchResult_ctor(&registerCombatCoverSearchResult);
    return atexit_atonexit(atexit_registerCombatCoverSearchResult);
}
}   // namespace ns_init_registerCombatCoverSearchResult

// @f4 0x142ab8100  game/ai/combat/CombatCoverUtilities.cpp:120
namespace ns_init_registerCombatEnterCoverPathController {
struct GlobalObject;
extern GlobalObject registerCombatEnterCoverPathController;
void AutoRegisterCombatObject_CombatEnterCoverPathController_ctor(GlobalObject* object);
void atexit_registerCombatEnterCoverPathController();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatEnterCoverPathController()
{
    AutoRegisterCombatObject_CombatEnterCoverPathController_ctor(&registerCombatEnterCoverPathController);
    return atexit_atonexit(atexit_registerCombatEnterCoverPathController);
}
}   // namespace ns_init_registerCombatEnterCoverPathController

// @f4 0x142ab8120  game/ai/combat/CombatCoverUtilities.cpp:121
namespace ns_init_registerCombatMantlePathController {
struct GlobalObject;
extern GlobalObject registerCombatMantlePathController;
void AutoRegisterCombatObject_CombatMantlePathController_ctor(GlobalObject* object);
void atexit_registerCombatMantlePathController();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMantlePathController()
{
    AutoRegisterCombatObject_CombatMantlePathController_ctor(&registerCombatMantlePathController);
    return atexit_atonexit(atexit_registerCombatMantlePathController);
}
}   // namespace ns_init_registerCombatMantlePathController

// @f4 0x142ab8140  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatCoverUtilities {
extern float fBS2HkScaleSC_CombatCoverUtilities;
extern float vBS2HkScaleSC_CombatCoverUtilities;
extern float vBS2HkScaleSC_m128_f32_1_CombatCoverUtilities;
extern float vBS2HkScaleSC_m128_f32_2_CombatCoverUtilities;

void init_bhkConvert_vBS2HkScaleSC_CombatCoverUtilities()
{
	vBS2HkScaleSC_CombatCoverUtilities = fBS2HkScaleSC_CombatCoverUtilities;
	vBS2HkScaleSC_m128_f32_1_CombatCoverUtilities = fBS2HkScaleSC_CombatCoverUtilities;
	vBS2HkScaleSC_m128_f32_2_CombatCoverUtilities = fBS2HkScaleSC_CombatCoverUtilities;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatCoverUtilities

// @f4 0x142ab8170  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatCoverUtilities {
extern float fHk2BSScaleSC_CombatCoverUtilities;
extern float vHk2BSScaleSC_CombatCoverUtilities;
extern float vHk2BSScaleSC_m128_f32_1_CombatCoverUtilities;
extern float vHk2BSScaleSC_m128_f32_2_CombatCoverUtilities;

void init_bhkConvert_vHk2BSScaleSC_CombatCoverUtilities()
{
	vHk2BSScaleSC_CombatCoverUtilities = fHk2BSScaleSC_CombatCoverUtilities;
	vHk2BSScaleSC_m128_f32_1_CombatCoverUtilities = fHk2BSScaleSC_CombatCoverUtilities;
	vHk2BSScaleSC_m128_f32_2_CombatCoverUtilities = fHk2BSScaleSC_CombatCoverUtilities;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatCoverUtilities

// @f4 0x142bea030
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverUtilities {
class NiRefObject
{
public:
    virtual void ReleaseResources();
    virtual void DeleteThis();

    volatile long referenceFlags;
};

struct HandleEntry
{
    NiRefObject* object;
    uint64_t slotState;
};

static const int32_t handleCount = 0x200000;
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[handleCount];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverUtilities()
{
    int32_t remaining = handleCount - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + handleCount;
    do
    {
        NiRefObject* object = (--entry)->object;
        if (object && !(_InterlockedDecrement(&object->referenceFlags) & 0x3ff))
        {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverUtilities

// @f4 0x142bea090
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverUtilities

// @f4 0x142bea0a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverUtilities

// @f4 0x142bea0b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatCoverUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatCoverUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatCoverUtilities

// @f4 0x142bea0c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverUtilities

// @f4 0x142bea0d0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatCurrentCoverLocationKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CombatCurrentCoverLocationKey() { CombatBlackboardMemberBase_dtor(&CombatCurrentCoverLocationKey); }

// @f4 0x142bea0e0
namespace ns_atexit_autoRegisterCombatPathingRequestFindCover {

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
extern CreatorRegistrations autoRegisterCombatPathingRequestFindCover;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingRequestFindCover()
{
    autoRegisterCombatPathingRequestFindCover.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestFindCover

// @f4 0x142bea120
namespace ns_atexit_registerCombatCoverLocation {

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
    IBSTCreator<CombatObjectBase> creator0;
};
extern CreatorRegistrations registerCombatCoverLocation;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_registerCombatCoverLocation()
{
    registerCombatCoverLocation.~CreatorRegistrations();
}
}   // namespace ns_atexit_registerCombatCoverLocation

// @f4 0x142bea130
namespace ns_atexit_registerCombatCoverSearch {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatCoverSearch;

void atexit_registerCombatCoverSearch()
{
    registerCombatCoverSearch = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatCoverSearch

// @f4 0x142bea140
namespace ns_atexit_registerCombatCoverSearchDebugData {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatCoverSearchDebugData;

void atexit_registerCombatCoverSearchDebugData()
{
    registerCombatCoverSearchDebugData = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatCoverSearchDebugData

// @f4 0x142bea150
namespace ns_atexit_registerCombatCoverSearchResult {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatCoverSearchResult;

void atexit_registerCombatCoverSearchResult()
{
    registerCombatCoverSearchResult = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatCoverSearchResult

// @f4 0x142bea160
namespace ns_atexit_registerCombatEnterCoverPathController {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatEnterCoverPathController;

void atexit_registerCombatEnterCoverPathController()
{
    registerCombatEnterCoverPathController = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatEnterCoverPathController

// @f4 0x142bea170
namespace ns_atexit_registerCombatMantlePathController {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatMantlePathController;

void atexit_registerCombatMantlePathController()
{
    registerCombatMantlePathController = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMantlePathController
