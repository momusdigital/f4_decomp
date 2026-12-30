// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "BSTArray.h"
#include <intrin.h>
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/IPathBuilderFactoryBase.h"
#include "shared/StaticObject.h"
#include "shared/BSPathingRequest.h"
#include "shared/CombatObjectBase.h"

// @f4 0x14123abd0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath {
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

void CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x14123ac00  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathUtilities {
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

void CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathUtilities(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathUtilities

// @f4 0x14123ac30  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
// CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs: asks the part at +0x98 about the object (CombatPathDestinationRefs_Update); on answer 1 runs CombatPath_SetState with 6, on
// answer 2 runs CombatPath_Restart.
// src: reasoned (name unknown)

struct Object;

struct Part {
    uint64_t unk00;  // 00

    int32_t CombatPathDestinationRefs_Update(Object* a_owner);
};

struct Object {
    void CombatPath_SetState(uint32_t a_value);
    void CombatPath_Restart();
    void CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs();

    uint64_t       unk00;  // 00
    uint64_t       unk08;  // 08
    uint64_t       unk10;  // 10
    uint64_t       unk18;  // 18
    uint64_t       unk20;  // 20
    uint64_t       unk28;  // 28
    uint64_t       unk30;  // 30
    uint64_t       unk38;  // 38
    uint64_t       unk40;  // 40
    uint64_t       unk48;  // 48
    uint64_t       unk50;  // 50
    uint64_t       unk58;  // 58
    uint64_t       unk60;  // 60
    uint64_t       unk68;  // 68
    uint64_t       unk70;  // 70
    uint64_t       unk78;  // 78
    uint64_t       unk80;  // 80
    uint64_t       unk88;  // 88
    uint64_t       unk90;  // 90
    Part part;   // 98
};

void Object::CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs()
{
    switch (part.CombatPathDestinationRefs_Update(this)) {
    case 1:
        CombatPath_SetState(6);
        break;
    case 2:
        CombatPath_Restart();
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14123ac80  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Object* object)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14123acd0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(Object* object)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14123ad20  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestFlight {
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

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestFlight(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestFlight

// @f4 0x14123ad50  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(Object* object)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14123ada0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestFlyingAttack {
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

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestFlyingAttack(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x14123add0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone {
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

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14123ae00  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestLanding {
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

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestLanding(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x14123ae30  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestMultiGoal {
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

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestMultiGoal(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestMultiGoal

// @f4 0x14123ae60  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
int CombatPathDestinationRefs_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Object* object)
{
    int status = CombatPathDestinationRefs_Update(&object->unknown078, object);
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14123aeb0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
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

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x14123aee0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestRotatePath {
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

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestRotatePath(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x14123af10  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(Object* object)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14123af60  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestStandard {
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

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestStandard(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestStandard

// @f4 0x14123af90  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(Object* object)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14123afe0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestStraightPath {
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

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestStraightPath(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x14123b010  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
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

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x14123b040  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
struct CombatPath;

struct PathRequest
{
    int state;
};

struct CombatPath
{
    uint8_t pathState[0x78];
    PathRequest request;
};

int CombatPathDestinationRefs_Update(PathRequest* request, CombatPath* path);
void CombatPath_Restart(CombatPath* path);
void CombatPath_SetState(CombatPath* path, uint32_t state);

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(CombatPath* path)
{
    switch (CombatPathDestinationRefs_Update(&path->request, path))
    {
    case 1:
        return CombatPath_SetState(path, 6);
    case 2:
        return CombatPath_Restart(path);
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14123b090  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Object* object)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14123b0e0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(Object* object)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14123b130  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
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

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14123b160  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(Object* object)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14123b1b0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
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

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestFlyingAttack(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x14123b1e0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {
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

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestHover(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14123b210  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation {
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

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestLanding(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x14123b240  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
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

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14123b270  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
int CombatPathDestinationRefs_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Object* object)
{
    int status = CombatPathDestinationRefs_Update(&object->unknown040, object);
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14123b2c0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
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

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestOrbit(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x14123b2f0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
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

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestRotatePath(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x14123b320  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(Object* object)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14123b370  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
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

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestStandard(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14123b3a0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
int CombatPathDestinationRef_Update(void* request, void* path);
void CombatPath_SetState(void* path, int state);
void CombatPath_Restart(void* path);

// src: RTTI CombatPathT; REASONED dispatches the embedded request's state.
void UpdateCombatPathRequestState(void* path) {
    switch (CombatPathDestinationRef_Update(static_cast<unsigned char*>(path) + 0x40, path)) {
    case 1:
        CombatPath_SetState(path, 6);
        break;
    case 2:
        CombatPath_Restart(path);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14123b3f0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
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

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestStraightPath(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x14123b420  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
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

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x14123b450  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
int CombatPathDestinationRefs_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(Object* object)
{
    int status = CombatPathDestinationRefs_Update(&object->unknown040, object);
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x142ac0b30  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathUtilities {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathUtilities();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathUtilities() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathUtilities);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathUtilities

// @f4 0x142ac0b60  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatPathUtilities()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ac0b70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathUtilities {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathUtilities();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathUtilities()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathUtilities

// @f4 0x142ac0b80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathUtilities {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathUtilities();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathUtilities()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathUtilities

// @f4 0x142ac0b90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathUtilities {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathUtilities();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathUtilities()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathUtilities

// @f4 0x142ac0ba0  game/ai/combat/CombatEvent.inl:23
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatPathTeleportEvent_uiEventID;

void init_CombatEventT_CombatPathTeleportEvent_uiEventID_CombatPathUtilities()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatPathTeleportEvent_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}

// @f4 0x142ac0bc0  bscore/bscoremath.h:47
extern float DEG_1_CombatPathUtilities;
extern float real_41700000;
extern float DEG_15_CombatPathUtilities;

void init_DEG_15_CombatPathUtilities()
{
	DEG_15_CombatPathUtilities = real_41700000 * DEG_1_CombatPathUtilities;
}

// @f4 0x142ac0be0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatPathUtilities {
extern float DEG_TO_RAD_CombatPathUtilities;
extern float DEG_1_CombatPathUtilities;

void init_DEG_1_CombatPathUtilities()
{
    DEG_1_CombatPathUtilities = DEG_TO_RAD_CombatPathUtilities;
}
}   // namespace ns_init_DEG_1_CombatPathUtilities

// @f4 0x142ac0c00  bscore/bscoremath.h:58
namespace ns_init_DEG_360_CombatPathUtilities {
extern float DEG_1_CombatPathUtilities;
extern float real_43b40000;
extern float DEG_360_CombatPathUtilities;

void init_DEG_360_CombatPathUtilities()
{
	DEG_360_CombatPathUtilities = real_43b40000 * DEG_1_CombatPathUtilities;
}
}   // namespace ns_init_DEG_360_CombatPathUtilities

// @f4 0x142ac0c20  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatPathUtilities[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatPathUtilities()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatPathUtilities, 0);
}

// @f4 0x142ac0c30  game/ai/combat/CombatPathUtilities.cpp:105
namespace ns_init_autoRegisterCombatPathMovementMessageTeleportEvent {
uint32_t CombatPathMovementMessageEvent_CombatPathTeleportEvent_GetClassType();
void AutoRegisterPathing_ctor_CombatPathMovementMessageEvent(void* object, uint32_t value);
int atexit_atonexit(void (*handler)());
void atexit_autoRegisterCombatPathMovementMessageTeleportEvent();

extern char autoRegisterCombatPathMovementMessageTeleportEvent;

// Static initializer: constructs the global object from the current value and registers its exit-time destructor.
void init_autoRegisterCombatPathMovementMessageTeleportEvent()
{
    AutoRegisterPathing_ctor_CombatPathMovementMessageEvent(&autoRegisterCombatPathMovementMessageTeleportEvent, CombatPathMovementMessageEvent_CombatPathTeleportEvent_GetClassType());
    atexit_atonexit(atexit_autoRegisterCombatPathMovementMessageTeleportEvent);
}
}   // namespace ns_init_autoRegisterCombatPathMovementMessageTeleportEvent

// @f4 0x142ac0c60  game/ai/combat/CombatPathUtilities.cpp:1079
namespace ns_init_autoRegisterCombatPathingRequestFollowActor {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFollow(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFollow(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFollow(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingRequestFollowActor();

extern StaticSlot autoRegisterCombatPathingRequestFollowActor;
extern StaticSlot autoRegisterCombatPathingRequestFollowActor_at_8;
extern StaticSlot autoRegisterCombatPathingRequestFollowActor_at_10;
extern StaticSlot autoRegisterCombatPathingRequestFollowActor_at_18;
extern StaticSlot autoRegisterCombatPathingRequestFollowActor_at_20;
extern StaticSlot autoRegisterCombatPathingRequestFollowActor_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_90;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_91;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_92;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_93;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_94;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_95;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestFollowActor() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFollow(&autoRegisterCombatPathingRequestFollowActor, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFollow(&autoRegisterCombatPathingRequestFollowActor_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFollow(&autoRegisterCombatPathingRequestFollowActor_at_10);
    autoRegisterCombatPathingRequestFollowActor.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_90;
    autoRegisterCombatPathingRequestFollowActor_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_91;
    autoRegisterCombatPathingRequestFollowActor_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_92;
    autoRegisterCombatPathingRequestFollowActor_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_93;
    autoRegisterCombatPathingRequestFollowActor_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_94;
    autoRegisterCombatPathingRequestFollowActor_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_95;
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestFollowActor);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestFollowActor

// @f4 0x142ac0d00  game/ai/combat/CombatPathUtilities.cpp:1029
namespace ns_init_autoRegisterCombatPathingRequestRetreat {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyRetreat();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyRetreat(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyRetreat(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyRetreat(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingRequestRetreat();

extern StaticSlot autoRegisterCombatPathingRequestRetreat;
extern StaticSlot autoRegisterCombatPathingRequestRetreat_at_8;
extern StaticSlot autoRegisterCombatPathingRequestRetreat_at_10;
extern StaticSlot autoRegisterCombatPathingRequestRetreat_at_18;
extern StaticSlot autoRegisterCombatPathingRequestRetreat_at_20;
extern StaticSlot autoRegisterCombatPathingRequestRetreat_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_86;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_87;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyRetreat_CombatPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyRetreat_CombatCoveredPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_88;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_89;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestRetreat() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyRetreat(&autoRegisterCombatPathingRequestRetreat, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyRetreat());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyRetreat(&autoRegisterCombatPathingRequestRetreat_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyRetreat());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyRetreat(&autoRegisterCombatPathingRequestRetreat_at_10);
    autoRegisterCombatPathingRequestRetreat.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_86;
    autoRegisterCombatPathingRequestRetreat_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_87;
    autoRegisterCombatPathingRequestRetreat_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyRetreat_CombatPath;
    autoRegisterCombatPathingRequestRetreat_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyRetreat_CombatCoveredPath;
    autoRegisterCombatPathingRequestRetreat_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_88;
    autoRegisterCombatPathingRequestRetreat_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_89;
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestRetreat);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestRetreat

// @f4 0x142ac0e00  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatPathUtilities {
extern float fHk2BSScaleSC_CombatPathUtilities;
extern float fBS2HkScaleSC_CombatPathUtilities;

float init_bhkConvert_fBS2HkScaleSC_CombatPathUtilities()
{
    fBS2HkScaleSC_CombatPathUtilities = 1.0f / fHk2BSScaleSC_CombatPathUtilities;
    return 1.0f / fHk2BSScaleSC_CombatPathUtilities;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatPathUtilities

// @f4 0x142ac0e20  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPathUtilities {
extern float DEG_15_CombatPathUtilities;
extern float fMaxAngleToConsiderForwardC_CombatPathUtilities;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPathUtilities()
{
    fMaxAngleToConsiderForwardC_CombatPathUtilities = DEG_15_CombatPathUtilities;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPathUtilities

// @f4 0x142ac0e40  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatPathUtilities {
extern float DEG_1_CombatPathUtilities;
extern float fSmallAngleS_CombatPathUtilities;

void init_Movement_Constants_fSmallAngleS_CombatPathUtilities()
{
    fSmallAngleS_CombatPathUtilities = DEG_1_CombatPathUtilities;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatPathUtilities

// @f4 0x142ac0e60  bspathfinding/MovementDefines.h:208
extern float DEG_1_CombatPathUtilities;
extern float fSmallAngleSpeedS_CombatPathUtilities;

void init_Movement_Constants_fSmallAngleSpeedS_CombatPathUtilities()
{
    fSmallAngleSpeedS_CombatPathUtilities = DEG_1_CombatPathUtilities;
}

// @f4 0x142ac0e80  game/ai/combat/CombatPathUtilities.cpp:101
namespace ns_init_registerCombatApproachTargetPathController {
extern unsigned char registerCombatApproachTargetPathController[];
void AutoRegisterCombatObject_CombatApproachTargetPathController_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_registerCombatApproachTargetPathController();

void init_registerCombatApproachTargetPathController()
{
    AutoRegisterCombatObject_CombatApproachTargetPathController_ctor(registerCombatApproachTargetPathController);
    atexit_atonexit(atexit_registerCombatApproachTargetPathController);
}
}   // namespace ns_init_registerCombatApproachTargetPathController

// @f4 0x142ac0ea0  game/ai/combat/CombatPathUtilities.cpp:102
namespace ns_init_registerCombatFollowTargetPathController {
extern unsigned char registerCombatFollowTargetPathController[];
void AutoRegisterCombatObject_CombatFollowTargetPathController_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_registerCombatFollowTargetPathController();

void init_registerCombatFollowTargetPathController()
{
    AutoRegisterCombatObject_CombatFollowTargetPathController_ctor(registerCombatFollowTargetPathController);
    atexit_atonexit(atexit_registerCombatFollowTargetPathController);
}
}   // namespace ns_init_registerCombatFollowTargetPathController

// @f4 0x142ac0ec0  game/ai/combat/CombatPathUtilities.cpp:95
namespace ns_init_registerCombatPath_Flight_Actor {
extern StaticObject registerCombatPath_Flight_Actor;
extern StaticObject registerCombatPath_Flight_Actor_at_8;
extern StaticObject registerCombatPath_Flight_Actor_at_10;
extern StaticObject registerCombatPath_Flight_Actor_at_18;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationActor_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationActor_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationActor_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationActor_CombatSharedPathT_CombatCoveredPath;

void atexit_registerCombatPath_Flight_Actor();

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_3(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_3(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Flight_Actor()
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(&registerCombatPath_Flight_Actor);
    AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(&registerCombatPath_Flight_Actor_at_8);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_3(&registerCombatPath_Flight_Actor_at_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_3(&registerCombatPath_Flight_Actor_at_18);
    registerCombatPath_Flight_Actor.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationActor_CombatPath;
    registerCombatPath_Flight_Actor_at_8.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationActor_CombatCoveredPath;
    registerCombatPath_Flight_Actor_at_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationActor_CombatSharedPathT_CombatPath;
    registerCombatPath_Flight_Actor_at_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationActor_CombatSharedPathT_CombatCoveredPath;
    return atexit_atonexit(atexit_registerCombatPath_Flight_Actor);
}
}   // namespace ns_init_registerCombatPath_Flight_Actor

// @f4 0x142ac0f40  game/ai/combat/CombatPathUtilities.cpp:93
namespace ns_init_registerCombatPath_Flight_Location {
extern StaticObject registerCombatPath_Flight_Location;
extern StaticObject registerCombatPath_Flight_Location_at_8;
extern StaticObject registerCombatPath_Flight_Location_at_10;
extern StaticObject registerCombatPath_Flight_Location_at_18;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationLocation_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationLocation_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationLocation_CombatSharedPathT_CombatCoveredPath;

void atexit_registerCombatPath_Flight_Location();

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestFlight(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_4(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_4(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Flight_Location()
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(&registerCombatPath_Flight_Location);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestFlight(&registerCombatPath_Flight_Location_at_8);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_4(&registerCombatPath_Flight_Location_at_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_4(&registerCombatPath_Flight_Location_at_18);
    registerCombatPath_Flight_Location.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationLocation_CombatPath;
    registerCombatPath_Flight_Location_at_8.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationLocation_CombatCoveredPath;
    registerCombatPath_Flight_Location_at_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
    registerCombatPath_Flight_Location_at_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationLocation_CombatSharedPathT_CombatCoveredPath;
    return atexit_atonexit(atexit_registerCombatPath_Flight_Location);
}
}   // namespace ns_init_registerCombatPath_Flight_Location

// @f4 0x142ac0fc0  game/ai/combat/CombatPathUtilities.cpp:94
namespace ns_init_registerCombatPath_Flight_Ref {
extern StaticObject registerCombatPath_Flight_Ref;
extern StaticObject registerCombatPath_Flight_Ref_at_8;
extern StaticObject registerCombatPath_Flight_Ref_at_10;
extern StaticObject registerCombatPath_Flight_Ref_at_18;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationRef_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationRef_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationRef_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationRef_CombatSharedPathT_CombatCoveredPath;

void atexit_registerCombatPath_Flight_Ref();

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_5(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Flight_Ref()
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(&registerCombatPath_Flight_Ref);
    AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(&registerCombatPath_Flight_Ref_at_8);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(&registerCombatPath_Flight_Ref_at_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_5(&registerCombatPath_Flight_Ref_at_18);
    registerCombatPath_Flight_Ref.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationRef_CombatPath;
    registerCombatPath_Flight_Ref_at_8.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationRef_CombatCoveredPath;
    registerCombatPath_Flight_Ref_at_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationRef_CombatSharedPathT_CombatPath;
    registerCombatPath_Flight_Ref_at_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestFlight_CombatPathDestinationRef_CombatSharedPathT_CombatCoveredPath;
    return atexit_atonexit(atexit_registerCombatPath_Flight_Ref);
}
}   // namespace ns_init_registerCombatPath_Flight_Ref

// @f4 0x142ac1040  game/ai/combat/CombatPathUtilities.cpp:99
namespace ns_init_registerCombatPath_FlyingAttack_None {
struct CombatPathRegistration
{
    const void* const* dispatch;
};

extern CombatPathRegistration registerCombatPath_FlyingAttack_None;
extern CombatPathRegistration registerCombatPath_FlyingAttack_None_at_8;
extern CombatPathRegistration registerCombatPath_FlyingAttack_None_at_10;
extern CombatPathRegistration registerCombatPath_FlyingAttack_None_at_18;
extern const void* const AutoRegisterCombatPath_vftable_CombatPathRequestFlyingAttack_CombatPathDestinationNone_CombatPath[];
extern const void* const AutoRegisterCombatPath_vftable_CombatPathRequestFlyingAttack_CombatPathDestinationNone_CombatCoveredPath[];
extern const void* const AutoRegisterCombatPath_vftable_CombatPathRequestFlyingAttack_CombatPathDestinationNone_CombatSharedPathT_CombatPath[];
extern const void* const AutoRegisterCombatPath_vftable_CombatPathRequestFlyingAttack[];

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone(CombatPathRegistration* registration);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(CombatPathRegistration* registration);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack(CombatPathRegistration* registration);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(CombatPathRegistration* registration);
void atexit_registerCombatPath_FlyingAttack_None();
int atexit_atonexit(void (*cleanup)());

int init_registerCombatPath_FlyingAttack_None()
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone(&registerCombatPath_FlyingAttack_None);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(&registerCombatPath_FlyingAttack_None_at_8);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack(&registerCombatPath_FlyingAttack_None_at_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(&registerCombatPath_FlyingAttack_None_at_18);

    registerCombatPath_FlyingAttack_None.dispatch = AutoRegisterCombatPath_vftable_CombatPathRequestFlyingAttack_CombatPathDestinationNone_CombatPath;
    registerCombatPath_FlyingAttack_None_at_8.dispatch = AutoRegisterCombatPath_vftable_CombatPathRequestFlyingAttack_CombatPathDestinationNone_CombatCoveredPath;
    registerCombatPath_FlyingAttack_None_at_10.dispatch = AutoRegisterCombatPath_vftable_CombatPathRequestFlyingAttack_CombatPathDestinationNone_CombatSharedPathT_CombatPath;
    registerCombatPath_FlyingAttack_None_at_18.dispatch = AutoRegisterCombatPath_vftable_CombatPathRequestFlyingAttack;
    return atexit_atonexit(atexit_registerCombatPath_FlyingAttack_None);
}
}   // namespace ns_init_registerCombatPath_FlyingAttack_None

// @f4 0x142ac10c0  game/ai/combat/CombatPathUtilities.cpp:98
namespace ns_init_registerCombatPath_Hover_None {
extern StaticObject registerCombatPath_Hover_None;
extern StaticObject registerCombatPath_Hover_None_at_8;
extern StaticObject registerCombatPath_Hover_None_at_10;
extern StaticObject registerCombatPath_Hover_None_at_18;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestHover_CombatPathDestinationNone_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestHover_CombatPathDestinationNone_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestHover_CombatPathDestinationNone_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestHover_CombatPathDestinationNone_CombatSharedPathT_CombatCoveredPath;

void atexit_registerCombatPath_Hover_None();

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Hover_None()
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone(&registerCombatPath_Hover_None);
    AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone(&registerCombatPath_Hover_None_at_8);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover(&registerCombatPath_Hover_None_at_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover(&registerCombatPath_Hover_None_at_18);
    registerCombatPath_Hover_None.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestHover_CombatPathDestinationNone_CombatPath;
    registerCombatPath_Hover_None_at_8.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestHover_CombatPathDestinationNone_CombatCoveredPath;
    registerCombatPath_Hover_None_at_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestHover_CombatPathDestinationNone_CombatSharedPathT_CombatPath;
    registerCombatPath_Hover_None_at_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestHover_CombatPathDestinationNone_CombatSharedPathT_CombatCoveredPath;
    return atexit_atonexit(atexit_registerCombatPath_Hover_None);
}
}   // namespace ns_init_registerCombatPath_Hover_None

// @f4 0x142ac1140  game/ai/combat/CombatPathUtilities.cpp:97
namespace ns_init_registerCombatPath_Landing_Location {
extern StaticObject registerCombatPath_Landing_Location;
extern StaticObject registerCombatPath_Landing_Location_at_8;
extern StaticObject registerCombatPath_Landing_Location_at_10;
extern StaticObject registerCombatPath_Landing_Location_at_18;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestLanding_CombatPathDestinationLocation_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestLanding_CombatPathDestinationLocation_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestLanding_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestLanding;

void atexit_registerCombatPath_Landing_Location();

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestLanding(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Landing_Location()
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation(&registerCombatPath_Landing_Location);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestLanding(&registerCombatPath_Landing_Location_at_8);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding(&registerCombatPath_Landing_Location_at_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding(&registerCombatPath_Landing_Location_at_18);
    registerCombatPath_Landing_Location.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestLanding_CombatPathDestinationLocation_CombatPath;
    registerCombatPath_Landing_Location_at_8.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestLanding_CombatPathDestinationLocation_CombatCoveredPath;
    registerCombatPath_Landing_Location_at_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestLanding_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
    registerCombatPath_Landing_Location_at_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestLanding;
    return atexit_atonexit(atexit_registerCombatPath_Landing_Location);
}
}   // namespace ns_init_registerCombatPath_Landing_Location

// @f4 0x142ac11c0  game/ai/combat/CombatPathUtilities.cpp:86
extern StaticObject registerCombatPath_Multi_Locations;
extern StaticObject registerCombatPath_Multi_Locations_at_8;
extern StaticObject registerCombatPath_Multi_Locations_at_10;
extern StaticObject registerCombatPath_Multi_Locations_at_18;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationLocations_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationLocations_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationLocations_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal;

void atexit_registerCombatPath_Multi_Locations();

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_5(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_6(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Multi_Locations()
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(&registerCombatPath_Multi_Locations);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal(&registerCombatPath_Multi_Locations_at_8);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_5(&registerCombatPath_Multi_Locations_at_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_6(&registerCombatPath_Multi_Locations_at_18);
    registerCombatPath_Multi_Locations.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationLocations_CombatPath;
    registerCombatPath_Multi_Locations_at_8.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationLocations_CombatCoveredPath;
    registerCombatPath_Multi_Locations_at_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationLocations_CombatSharedPathT_CombatPath;
    registerCombatPath_Multi_Locations_at_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal;
    return atexit_atonexit(atexit_registerCombatPath_Multi_Locations);
}

// @f4 0x142ac1240  game/ai/combat/CombatPathUtilities.cpp:87
namespace ns_init_registerCombatPath_Multi_Refs {
extern StaticObject registerCombatPath_Multi_Refs;
extern StaticObject registerCombatPath_Multi_Refs_at_8;
extern StaticObject registerCombatPath_Multi_Refs_at_10;
extern StaticObject registerCombatPath_Multi_Refs_at_18;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationRefs_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationRefs_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationRefs_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationRefs_CombatSharedPathT_CombatCoveredPath;

void atexit_registerCombatPath_Multi_Refs();

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_6(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_7(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Multi_Refs()
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(&registerCombatPath_Multi_Refs);
    AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(&registerCombatPath_Multi_Refs_at_8);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_6(&registerCombatPath_Multi_Refs_at_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_7(&registerCombatPath_Multi_Refs_at_18);
    registerCombatPath_Multi_Refs.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationRefs_CombatPath;
    registerCombatPath_Multi_Refs_at_8.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationRefs_CombatCoveredPath;
    registerCombatPath_Multi_Refs_at_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationRefs_CombatSharedPathT_CombatPath;
    registerCombatPath_Multi_Refs_at_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestMultiGoal_CombatPathDestinationRefs_CombatSharedPathT_CombatCoveredPath;
    return atexit_atonexit(atexit_registerCombatPath_Multi_Refs);
}
}   // namespace ns_init_registerCombatPath_Multi_Refs

// @f4 0x142ac12c0  game/ai/combat/CombatPathUtilities.cpp:96
namespace ns_init_registerCombatPath_Orbit_Location {
extern StaticObject registerCombatPath_Orbit_Location;
extern StaticObject registerCombatPath_Orbit_Location_at_8;
extern StaticObject registerCombatPath_Orbit_Location_at_10;
extern StaticObject registerCombatPath_Orbit_Location_at_18;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestOrbit_CombatPathDestinationLocation_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestOrbit_CombatPathDestinationLocation_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestOrbit_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestOrbit_CombatPathDestinationLocation_CombatSharedPathT_CombatCoveredPath;

void atexit_registerCombatPath_Orbit_Location();

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Orbit_Location()
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation(&registerCombatPath_Orbit_Location);
    AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation(&registerCombatPath_Orbit_Location_at_8);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit(&registerCombatPath_Orbit_Location_at_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit(&registerCombatPath_Orbit_Location_at_18);
    registerCombatPath_Orbit_Location.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestOrbit_CombatPathDestinationLocation_CombatPath;
    registerCombatPath_Orbit_Location_at_8.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestOrbit_CombatPathDestinationLocation_CombatCoveredPath;
    registerCombatPath_Orbit_Location_at_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestOrbit_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
    registerCombatPath_Orbit_Location_at_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestOrbit_CombatPathDestinationLocation_CombatSharedPathT_CombatCoveredPath;
    return atexit_atonexit(atexit_registerCombatPath_Orbit_Location);
}
}   // namespace ns_init_registerCombatPath_Orbit_Location

// @f4 0x142ac1340  game/ai/combat/CombatPathUtilities.cpp:91
namespace ns_init_registerCombatPath_Rotate_Location {
extern StaticObject registerCombatPath_Rotate_Location;
extern StaticObject registerCombatPath_Rotate_Location_at_8;
extern StaticObject registerCombatPath_Rotate_Location_at_10;
extern StaticObject registerCombatPath_Rotate_Location_at_18;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestRotatePath_CombatPathDestinationLocation_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestRotatePath_CombatPathDestinationLocation_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestRotatePath_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestRotatePath;

void atexit_registerCombatPath_Rotate_Location();

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Rotate_Location()
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation(&registerCombatPath_Rotate_Location);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath(&registerCombatPath_Rotate_Location_at_8);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath(&registerCombatPath_Rotate_Location_at_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath(&registerCombatPath_Rotate_Location_at_18);
    registerCombatPath_Rotate_Location.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestRotatePath_CombatPathDestinationLocation_CombatPath;
    registerCombatPath_Rotate_Location_at_8.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestRotatePath_CombatPathDestinationLocation_CombatCoveredPath;
    registerCombatPath_Rotate_Location_at_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestRotatePath_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
    registerCombatPath_Rotate_Location_at_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestRotatePath;
    return atexit_atonexit(atexit_registerCombatPath_Rotate_Location);
}
}   // namespace ns_init_registerCombatPath_Rotate_Location

// @f4 0x142ac13c0  game/ai/combat/CombatPathUtilities.cpp:85
namespace ns_init_registerCombatPath_Standard_Actor {
extern StaticObject registerCombatPath_Standard_Actor;
extern StaticObject registerCombatPath_Standard_Actor_at_8;
extern StaticObject registerCombatPath_Standard_Actor_at_10;
extern StaticObject registerCombatPath_Standard_Actor_at_18;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationActor_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationActor_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationActor_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationActor_CombatSharedPathT_CombatCoveredPath;

void atexit_registerCombatPath_Standard_Actor();

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_7(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_8(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Standard_Actor()
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(&registerCombatPath_Standard_Actor);
    AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(&registerCombatPath_Standard_Actor_at_8);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_7(&registerCombatPath_Standard_Actor_at_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_8(&registerCombatPath_Standard_Actor_at_18);
    registerCombatPath_Standard_Actor.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationActor_CombatPath;
    registerCombatPath_Standard_Actor_at_8.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationActor_CombatCoveredPath;
    registerCombatPath_Standard_Actor_at_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationActor_CombatSharedPathT_CombatPath;
    registerCombatPath_Standard_Actor_at_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationActor_CombatSharedPathT_CombatCoveredPath;
    return atexit_atonexit(atexit_registerCombatPath_Standard_Actor);
}
}   // namespace ns_init_registerCombatPath_Standard_Actor

// @f4 0x142ac1440  game/ai/combat/CombatPathUtilities.cpp:83
namespace ns_init_registerCombatPath_Standard_Location {
extern StaticObject registerCombatPath_Standard_Location;
extern StaticObject registerCombatPath_Standard_Location_at_8;
extern StaticObject registerCombatPath_Standard_Location_at_10;
extern StaticObject registerCombatPath_Standard_Location_at_18;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationLocation_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationLocation_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard;

void atexit_registerCombatPath_Standard_Location();

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestStandard(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_8(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_9(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Standard_Location()
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(&registerCombatPath_Standard_Location);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestStandard(&registerCombatPath_Standard_Location_at_8);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_8(&registerCombatPath_Standard_Location_at_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_9(&registerCombatPath_Standard_Location_at_18);
    registerCombatPath_Standard_Location.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationLocation_CombatPath;
    registerCombatPath_Standard_Location_at_8.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationLocation_CombatCoveredPath;
    registerCombatPath_Standard_Location_at_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
    registerCombatPath_Standard_Location_at_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard;
    return atexit_atonexit(atexit_registerCombatPath_Standard_Location);
}
}   // namespace ns_init_registerCombatPath_Standard_Location

// @f4 0x142ac14c0  game/ai/combat/CombatPathUtilities.cpp:84
namespace ns_init_registerCombatPath_Standard_Ref {
extern StaticObject registerCombatPath_Standard_Ref;
extern StaticObject registerCombatPath_Standard_Ref_at_8;
extern StaticObject registerCombatPath_Standard_Ref_at_10;
extern StaticObject registerCombatPath_Standard_Ref_at_18;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationRef_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationRef_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationRef_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationRef_CombatSharedPathT_CombatCoveredPath;

void atexit_registerCombatPath_Standard_Ref();

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_9(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_10(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Standard_Ref()
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(&registerCombatPath_Standard_Ref);
    AutoRegisterCombatObject_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(&registerCombatPath_Standard_Ref_at_8);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_9(&registerCombatPath_Standard_Ref_at_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_10(&registerCombatPath_Standard_Ref_at_18);
    registerCombatPath_Standard_Ref.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationRef_CombatPath;
    registerCombatPath_Standard_Ref_at_8.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationRef_CombatCoveredPath;
    registerCombatPath_Standard_Ref_at_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationRef_CombatSharedPathT_CombatPath;
    registerCombatPath_Standard_Ref_at_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStandard_CombatPathDestinationRef_CombatSharedPathT_CombatCoveredPath;
    return atexit_atonexit(atexit_registerCombatPath_Standard_Ref);
}
}   // namespace ns_init_registerCombatPath_Standard_Ref

// @f4 0x142ac1540  game/ai/combat/CombatPathUtilities.cpp:90
namespace ns_init_registerCombatPath_Straight_Location {
extern StaticObject registerCombatPath_Straight_Location;
extern StaticObject registerCombatPath_Straight_Location_at_8;
extern StaticObject registerCombatPath_Straight_Location_at_10;
extern StaticObject registerCombatPath_Straight_Location_at_18;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStraightPath_CombatPathDestinationLocation_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStraightPath_CombatPathDestinationLocation_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStraightPath_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestStraightPath;

void atexit_registerCombatPath_Straight_Location();

void AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Straight_Location()
{
    AutoRegisterCombatObject_ctor_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation(&registerCombatPath_Straight_Location);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath(&registerCombatPath_Straight_Location_at_8);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath(&registerCombatPath_Straight_Location_at_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath(&registerCombatPath_Straight_Location_at_18);
    registerCombatPath_Straight_Location.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStraightPath_CombatPathDestinationLocation_CombatPath;
    registerCombatPath_Straight_Location_at_8.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStraightPath_CombatPathDestinationLocation_CombatCoveredPath;
    registerCombatPath_Straight_Location_at_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStraightPath_CombatPathDestinationLocation_CombatSharedPathT_CombatPath;
    registerCombatPath_Straight_Location_at_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestStraightPath;
    return atexit_atonexit(atexit_registerCombatPath_Straight_Location);
}
}   // namespace ns_init_registerCombatPath_Straight_Location

// @f4 0x142ac15c0  game/ai/combat/CombatPathUtilities.cpp:88
extern StaticObject registerCombatPath_WeightedMulti_Locations;
extern StaticObject registerCombatPath_WeightedMulti_Locations_at_8;
extern StaticObject registerCombatPath_WeightedMulti_Locations_at_10;
extern StaticObject registerCombatPath_WeightedMulti_Locations_at_18;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable;
extern char AutoRegisterCombatPath_vftable_2;

void atexit_registerCombatPath_WeightedMulti_Locations();

void AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathUtilities(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_10(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_11(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_WeightedMulti_Locations()
{
    AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(&registerCombatPath_WeightedMulti_Locations);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathUtilities(&registerCombatPath_WeightedMulti_Locations_at_8);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_10(&registerCombatPath_WeightedMulti_Locations_at_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_11(&registerCombatPath_WeightedMulti_Locations_at_18);
    registerCombatPath_WeightedMulti_Locations.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_CombatPath;
    registerCombatPath_WeightedMulti_Locations_at_8.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_CombatCoveredPath;
    registerCombatPath_WeightedMulti_Locations_at_10.vtable = &AutoRegisterCombatPath_vftable;
    registerCombatPath_WeightedMulti_Locations_at_18.vtable = &AutoRegisterCombatPath_vftable_2;
    return atexit_atonexit(atexit_registerCombatPath_WeightedMulti_Locations);
}

// @f4 0x142ac1640  game/ai/combat/CombatPathUtilities.cpp:89
namespace ns_init_registerCombatPath_WeightedMulti_Refs {
extern StaticObject registerCombatPath_WeightedMulti_Refs;
extern StaticObject registerCombatPath_WeightedMulti_Refs_at_8;
extern StaticObject registerCombatPath_WeightedMulti_Refs_at_10;
extern StaticObject registerCombatPath_WeightedMulti_Refs_at_18;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_CombatCoveredPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_CombatSharedPathT_CombatPath;
extern char AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs;

void atexit_registerCombatPath_WeightedMulti_Refs();

void AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_11(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_12(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_WeightedMulti_Refs()
{
    AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(&registerCombatPath_WeightedMulti_Refs);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(&registerCombatPath_WeightedMulti_Refs_at_8);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_11(&registerCombatPath_WeightedMulti_Refs_at_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_12(&registerCombatPath_WeightedMulti_Refs_at_18);
    registerCombatPath_WeightedMulti_Refs.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_CombatPath;
    registerCombatPath_WeightedMulti_Refs_at_8.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_CombatCoveredPath;
    registerCombatPath_WeightedMulti_Refs_at_10.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_CombatSharedPathT_CombatPath;
    registerCombatPath_WeightedMulti_Refs_at_18.vtable = &AutoRegisterCombatPath_vftable_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs;
    return atexit_atonexit(atexit_registerCombatPath_WeightedMulti_Refs);
}
}   // namespace ns_init_registerCombatPath_WeightedMulti_Refs

// @f4 0x142ac16c0  game/ai/combat/CombatPathUtilities.cpp:103
namespace ns_init_registerCombatPathingTweener {
extern unsigned char registerCombatPathingTweener[];
void AutoRegisterCombatObject_CombatPathingTweener_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_registerCombatPathingTweener();

void init_registerCombatPathingTweener()
{
    AutoRegisterCombatObject_CombatPathingTweener_ctor(registerCombatPathingTweener);
    atexit_atonexit(atexit_registerCombatPathingTweener);
}
}   // namespace ns_init_registerCombatPathingTweener

// @f4 0x142ac16e0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatPathUtilities {
extern float fBS2HkScaleSC_CombatPathUtilities;
extern float vBS2HkScaleSC_CombatPathUtilities;
extern float vBS2HkScaleSC_m128_f32_1_CombatPathUtilities;
extern float vBS2HkScaleSC_m128_f32_2_CombatPathUtilities;

void init_bhkConvert_vBS2HkScaleSC_CombatPathUtilities()
{
	vBS2HkScaleSC_CombatPathUtilities = fBS2HkScaleSC_CombatPathUtilities;
	vBS2HkScaleSC_m128_f32_1_CombatPathUtilities = fBS2HkScaleSC_CombatPathUtilities;
	vBS2HkScaleSC_m128_f32_2_CombatPathUtilities = fBS2HkScaleSC_CombatPathUtilities;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatPathUtilities

// @f4 0x142ac1710  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatPathUtilities {
extern float fHk2BSScaleSC_CombatPathUtilities;
extern float vHk2BSScaleSC_CombatPathUtilities;
extern float vHk2BSScaleSC_m128_f32_1_CombatPathUtilities;
extern float vHk2BSScaleSC_m128_f32_2_CombatPathUtilities;

void init_bhkConvert_vHk2BSScaleSC_CombatPathUtilities()
{
	vHk2BSScaleSC_CombatPathUtilities = fHk2BSScaleSC_CombatPathUtilities;
	vHk2BSScaleSC_m128_f32_1_CombatPathUtilities = fHk2BSScaleSC_CombatPathUtilities;
	vHk2BSScaleSC_m128_f32_2_CombatPathUtilities = fHk2BSScaleSC_CombatPathUtilities;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatPathUtilities

// @f4 0x142bedaa0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathUtilities {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathUtilities()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathUtilities

// @f4 0x142bedb00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathUtilities

// @f4 0x142bedb10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathUtilities

// @f4 0x142bedb20
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathUtilities()
{
}

// @f4 0x142bedb30
namespace ns_atexit_autoRegisterCombatPathMovementMessageTeleportEvent {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementMessage_vftable;
extern void* autoRegisterCombatPathMovementMessageTeleportEvent;

void atexit_autoRegisterCombatPathMovementMessageTeleportEvent()
{
    autoRegisterCombatPathMovementMessageTeleportEvent = &IBSTCreator_MovementMessage_vftable;
}
}   // namespace ns_atexit_autoRegisterCombatPathMovementMessageTeleportEvent

// @f4 0x142bedb40
namespace ns_atexit_autoRegisterCombatPathingRequestFollowActor {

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
extern CreatorRegistrations autoRegisterCombatPathingRequestFollowActor;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingRequestFollowActor()
{
    autoRegisterCombatPathingRequestFollowActor.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestFollowActor

// @f4 0x142bedb80
namespace ns_atexit_autoRegisterCombatPathingRequestRetreat {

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
extern CreatorRegistrations autoRegisterCombatPathingRequestRetreat;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingRequestRetreat()
{
    autoRegisterCombatPathingRequestRetreat.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestRetreat

// @f4 0x142bedc00
namespace ns_atexit_registerCombatApproachTargetPathController {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatApproachTargetPathController;

void atexit_registerCombatApproachTargetPathController()
{
    registerCombatApproachTargetPathController = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatApproachTargetPathController

// @f4 0x142bedc10
namespace ns_atexit_registerCombatFollowTargetPathController {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatFollowTargetPathController;

void atexit_registerCombatFollowTargetPathController()
{
    registerCombatFollowTargetPathController = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatFollowTargetPathController

// @f4 0x142bedc20
namespace ns_atexit_registerCombatPath_Flight_Actor {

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
    IBSTCreator<CombatObjectBase> creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
};
extern CreatorRegistrations registerCombatPath_Flight_Actor;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_registerCombatPath_Flight_Actor()
{
    registerCombatPath_Flight_Actor.~CreatorRegistrations();
}
}   // namespace ns_atexit_registerCombatPath_Flight_Actor

// @f4 0x142bedc50
namespace ns_atexit_registerCombatPath_Flight_Location {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Flight_Location;
extern void* registerCombatPath_Flight_Location_at_8;
extern void* registerCombatPath_Flight_Location_at_10;
extern void* registerCombatPath_Flight_Location_at_18;

void* atexit_registerCombatPath_Flight_Location()
{
    registerCombatPath_Flight_Location_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Flight_Location_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Flight_Location_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Flight_Location = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Flight_Location

// @f4 0x142bedc80
namespace ns_atexit_registerCombatPath_Flight_Ref {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Flight_Ref;
extern void* registerCombatPath_Flight_Ref_at_8;
extern void* registerCombatPath_Flight_Ref_at_10;
extern void* registerCombatPath_Flight_Ref_at_18;

void* atexit_registerCombatPath_Flight_Ref()
{
    registerCombatPath_Flight_Ref_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Flight_Ref_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Flight_Ref_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Flight_Ref = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Flight_Ref

// @f4 0x142bedcb0
namespace ns_atexit_registerCombatPath_FlyingAttack_None {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_FlyingAttack_None;
extern void* registerCombatPath_FlyingAttack_None_at_8;
extern void* registerCombatPath_FlyingAttack_None_at_10;
extern void* registerCombatPath_FlyingAttack_None_at_18;

void* atexit_registerCombatPath_FlyingAttack_None()
{
    registerCombatPath_FlyingAttack_None_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_FlyingAttack_None_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_FlyingAttack_None_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_FlyingAttack_None = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_FlyingAttack_None

// @f4 0x142bedce0
namespace ns_atexit_registerCombatPath_Hover_None {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Hover_None;
extern void* registerCombatPath_Hover_None_at_8;
extern void* registerCombatPath_Hover_None_at_10;
extern void* registerCombatPath_Hover_None_at_18;

void* atexit_registerCombatPath_Hover_None()
{
    registerCombatPath_Hover_None_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Hover_None_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Hover_None_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Hover_None = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Hover_None

// @f4 0x142bedd10
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Landing_Location;
extern void* registerCombatPath_Landing_Location_at_8;
extern void* registerCombatPath_Landing_Location_at_10;
extern void* registerCombatPath_Landing_Location_at_18;

void* atexit_registerCombatPath_Landing_Location()
{
    registerCombatPath_Landing_Location_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Landing_Location_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Landing_Location_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Landing_Location = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}

// @f4 0x142bedd40
namespace ns_atexit_registerCombatPath_Multi_Locations {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Multi_Locations;
extern void* registerCombatPath_Multi_Locations_at_8;
extern void* registerCombatPath_Multi_Locations_at_10;
extern void* registerCombatPath_Multi_Locations_at_18;

void* atexit_registerCombatPath_Multi_Locations()
{
    registerCombatPath_Multi_Locations_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Multi_Locations_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Multi_Locations_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Multi_Locations = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Multi_Locations

// @f4 0x142bedd70
namespace ns_atexit_registerCombatPath_Multi_Refs {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Multi_Refs;
extern void* registerCombatPath_Multi_Refs_at_8;
extern void* registerCombatPath_Multi_Refs_at_10;
extern void* registerCombatPath_Multi_Refs_at_18;

void* atexit_registerCombatPath_Multi_Refs()
{
    registerCombatPath_Multi_Refs_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Multi_Refs_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Multi_Refs_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Multi_Refs = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Multi_Refs

// @f4 0x142bedda0
namespace ns_atexit_registerCombatPath_Orbit_Location {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Orbit_Location;
extern void* registerCombatPath_Orbit_Location_at_8;
extern void* registerCombatPath_Orbit_Location_at_10;
extern void* registerCombatPath_Orbit_Location_at_18;

void* atexit_registerCombatPath_Orbit_Location()
{
    registerCombatPath_Orbit_Location_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Orbit_Location_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Orbit_Location_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Orbit_Location = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Orbit_Location

// @f4 0x142beddd0
namespace ns_atexit_registerCombatPath_Rotate_Location {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Rotate_Location;
extern void* registerCombatPath_Rotate_Location_at_8;
extern void* registerCombatPath_Rotate_Location_at_10;
extern void* registerCombatPath_Rotate_Location_at_18;

void* atexit_registerCombatPath_Rotate_Location()
{
    registerCombatPath_Rotate_Location_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Rotate_Location_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Rotate_Location_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Rotate_Location = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Rotate_Location

// @f4 0x142bede00
namespace ns_atexit_registerCombatPath_Standard_Actor {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Standard_Actor;
extern void* registerCombatPath_Standard_Actor_at_8;
extern void* registerCombatPath_Standard_Actor_at_10;
extern void* registerCombatPath_Standard_Actor_at_18;

void* atexit_registerCombatPath_Standard_Actor()
{
    registerCombatPath_Standard_Actor_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Standard_Actor_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Standard_Actor_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Standard_Actor = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Standard_Actor

// @f4 0x142bede30
namespace ns_atexit_registerCombatPath_Standard_Location {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Standard_Location;
extern void* registerCombatPath_Standard_Location_at_8;
extern void* registerCombatPath_Standard_Location_at_10;
extern void* registerCombatPath_Standard_Location_at_18;

void* atexit_registerCombatPath_Standard_Location()
{
    registerCombatPath_Standard_Location_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Standard_Location_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Standard_Location_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Standard_Location = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Standard_Location

// @f4 0x142bede60
namespace ns_atexit_registerCombatPath_Standard_Ref {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Standard_Ref;
extern void* registerCombatPath_Standard_Ref_at_8;
extern void* registerCombatPath_Standard_Ref_at_10;
extern void* registerCombatPath_Standard_Ref_at_18;

void* atexit_registerCombatPath_Standard_Ref()
{
    registerCombatPath_Standard_Ref_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Standard_Ref_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Standard_Ref_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Standard_Ref = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Standard_Ref

// @f4 0x142bede90
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Straight_Location;
extern void* registerCombatPath_Straight_Location_at_8;
extern void* registerCombatPath_Straight_Location_at_10;
extern void* registerCombatPath_Straight_Location_at_18;

void* atexit_registerCombatPath_Straight_Location()
{
    registerCombatPath_Straight_Location_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Straight_Location_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Straight_Location_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Straight_Location = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}

// @f4 0x142bedec0
namespace ns_atexit_registerCombatPath_WeightedMulti_Locations {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_WeightedMulti_Locations;
extern void* registerCombatPath_WeightedMulti_Locations_at_8;
extern void* registerCombatPath_WeightedMulti_Locations_at_10;
extern void* registerCombatPath_WeightedMulti_Locations_at_18;

void* atexit_registerCombatPath_WeightedMulti_Locations()
{
    registerCombatPath_WeightedMulti_Locations_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_WeightedMulti_Locations_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_WeightedMulti_Locations_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_WeightedMulti_Locations = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_WeightedMulti_Locations

// @f4 0x142bedef0
namespace ns_atexit_registerCombatPath_WeightedMulti_Refs {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_WeightedMulti_Refs;
extern void* registerCombatPath_WeightedMulti_Refs_at_8;
extern void* registerCombatPath_WeightedMulti_Refs_at_10;
extern void* registerCombatPath_WeightedMulti_Refs_at_18;

void* atexit_registerCombatPath_WeightedMulti_Refs()
{
    registerCombatPath_WeightedMulti_Refs_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_WeightedMulti_Refs_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_WeightedMulti_Refs_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_WeightedMulti_Refs = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_WeightedMulti_Refs

// @f4 0x142bedf20
namespace ns_atexit_registerCombatPathingTweener {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatPathingTweener;

void atexit_registerCombatPathingTweener()
{
    registerCombatPathingTweener = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPathingTweener
