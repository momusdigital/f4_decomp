// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/BSPathingRequest.h"
#include "shared/Vector3.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "shared/CombatPathDestinationNone.h"
#include "shared/CombatPathRequestStraightPath.h"
#include "shared/CombatPathDestinationLocation.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatPathingGoalPolicyFollow.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "types/CombatPathDestinationFollowActor.h"
#include "types/CombatPathRequestWeightedMultiGoal.h"
#include "types/CombatPathDestinationRefs.h"
#include "enums/BSCRC32.h"

// @f4 0x141227a10  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
extern uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;

uint32_t CombatObjectBase_GenerateClassType( const char* name ) throw();

struct CombatCoveredPath // src: RTTI
{
    uint64_t unk00[15];
};


struct CombatPathDestinationRefs // src: RTTI
{
    uint64_t unk00;
};

template <class Path, class Request, class Destination>
struct CombatPathT : public Path, public Destination // src: RTTI
{
    Destination* GetPathDestination( uint32_t typeId );
};

template <class Path, class Request, class Destination>
Destination* CombatPathT<Path, Request, Destination>::GetPathDestination( uint32_t auiType )
{
    if ( ( CombatPathDestinationRefs_GetClassType_local_static_guard & 1 ) == 0 )
    {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType( "CombatPathDestinationRefs" );
    }
    if ( CombatPathDestinationRefs_GetClassType_uiclassType == auiType )
    {
        return this;
    }
    return nullptr;
}

template struct CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>;
}   // namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x141227a80  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
// src: RTTI (naming pattern of the CombatPathDestination*_QueryDestination family)
struct CombatPathWithFollowActor;
struct CombatPathDestinationFollowActor;

extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
extern "C" uint32_t CombatPathDestinationFollowActor_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathDestinationFollowActor_GetClassType_uiclassType;

// Returns the follow-actor destination subobject when the requested type ID matches.
CombatPathDestinationFollowActor* CombatPathDestinationFollowActor_QueryDestination(
    CombatPathWithFollowActor* path, uint32_t auiType)
{
    if (!(CombatPathDestinationFollowActor_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationFollowActor_GetClassType_local_static_guard |= 1;
        CombatPathDestinationFollowActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationFollowActor");
    }
    if (CombatPathDestinationFollowActor_GetClassType_uiclassType == auiType && path)
        return (CombatPathDestinationFollowActor*)((char*)path + 0x40);
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141227af0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(void* self, int auiType)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x40;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141227b60  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

struct Location
{
    uint8_t unknown000[0x48];
    uint8_t unknown048;
};

uint32_t CombatObjectBase_GenerateClassType(const char* name);

uint8_t* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(Location* object, uint32_t auiType)
{
    uint32_t cachedTypeID;
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        cachedTypeID = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = cachedTypeID;
    }
    else
    {
        cachedTypeID = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (cachedTypeID == auiType && object != NULL)
        return &object->unknown048;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141227bd0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
// One-bit initialization guard and the cached RTTI type id for CombatPathDestinationRef.
// src: the two adjacent data symbols hold the guard and the lazily registered type id.
extern "C" int CombatPathDestinationRef_GetClassType_uiclassType;
extern "C" int CombatPathDestinationRef_GetClassType_local_static_guard;

// Registers a class name with the runtime type registry and returns its type id.
extern "C" int CombatObjectBase_GenerateClassType(const char* className);

// Stand-in for ?$CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>.
// The destination reference owned by the path lives at offset 0x40.
struct CombatPathTStandIn {
    int unk00;
};

// Returns the destination reference at +0x40 when the requested type matches this path's destination.
void* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(void* self, int auiType)
{
    int flags = CombatPathDestinationRef_GetClassType_local_static_guard;
    void* path = self;
    int wanted = auiType;
    int typeId;
    if ((flags & 1) == 0) {
        CombatPathDestinationRef_GetClassType_local_static_guard = flags | 1;
        typeId = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
        CombatPathDestinationRef_GetClassType_uiclassType = typeId;
    } else {
        typeId = CombatPathDestinationRef_GetClassType_uiclassType;
    }
    if (typeId != wanted || path == nullptr)
        return nullptr;
    return (char*)path + 0x40;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141227c40  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {

// Combat path assembled from a request part and a destination part (CombatPathT<...>).
struct CombatPathFlyingAttack
{
    uint8_t pad00[0x50];
    CombatPathDestinationNone destination;  // 0x50

    void* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestFlyingAttack(uint32_t typeID);
};

extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;  // cached type ID of CombatPathDestinationNone
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;  // guard bits for the cached ID

uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// Returns the destination part when asked for CombatPathDestinationNone by type ID, else null.
void* CombatPathFlyingAttack::CombatPathT_GetPathDestination_CombatPath_CombatPathRequestFlyingAttack(uint32_t auiType)
{
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1))
    {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }
    if (CombatPathDestinationNone_GetClassType_uiclassType == auiType && this)
        return &destination;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x141227cb0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {
// src: PDB 1.10.155 CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>
struct CombatPathTHover;

unsigned __fastcall CombatObjectBase_GenerateClassType(const char* aName);  // CombatObjectBase::GenerateClassType  // src: PDB 1.10.155

extern const char str_CombatPathDestinationNone[];  // "CombatPathDestinationNone"
extern unsigned CombatPathDestinationNone_GetClassType_uiclassType;
extern unsigned CombatPathDestinationNone_GetClassType_local_static_guard;

// CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::GetPathDestination  // src: PDB 1.10.155
CombatPathTHover* __fastcall CombatPathT_GetPathDestination_CombatPath_CombatPathRequestHover(CombatPathTHover* thisPtr, unsigned int auiType)
{
    unsigned int ClassType;

    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1u;
        ClassType = CombatObjectBase_GenerateClassType(str_CombatPathDestinationNone);
        CombatPathDestinationNone_GetClassType_uiclassType = ClassType;
    }
    else
    {
        ClassType = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (ClassType == auiType && thisPtr != nullptr)
        return (CombatPathTHover*)((char*)thisPtr + 0x60);
    else
        return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x141227d20  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocation[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestLanding(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocation);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 88;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x141227d90  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
extern const char str_CombatPathDestinationLocations[];  // "CombatPathDestinationLocations"
extern unsigned CombatPathDestinationLocations_GetClassType_uiclassType;
extern unsigned CombatPathDestinationLocations_GetClassType_local_static_guard;

extern unsigned CombatObjectBase_GenerateClassType(const char* className);  // src: PDB 1.10.155 CombatObjectBase::GenerateClassType

struct CombatPathDestinationLocations {};  // src: PDB 1.10.155

struct CombatPathMultiGoalLayout {
    unsigned char reserved[0x48];
    CombatPathDestinationLocations destinationLocations;
};

// CombatPathT<CombatPath,CombatPathRequestMultiGoal,CombatPathDestinationLocations>::GetPathDestination  // src: PDB 1.10.155
CombatPathDestinationLocations* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestMultiGoal(CombatPathMultiGoalLayout* thisPtr, unsigned int auiType) {
    unsigned int classType;
    if ((CombatPathDestinationLocations_GetClassType_local_static_guard & 1u) == 0) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1u;
        classType = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocations);
        CombatPathDestinationLocations_GetClassType_uiclassType = classType;
    } else {
        classType = CombatPathDestinationLocations_GetClassType_uiclassType;
    }
    if (classType == auiType && thisPtr != nullptr)
        return &thisPtr->destinationLocations;
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141227e00  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;


struct CombatPathWithRefs {
    void* vtable;
    uint8_t pathData[0x38];
    CombatPathDestinationRefs destination;
};

inline uint32_t GetCombatPathDestinationRefsNameID()
{
    if (!(CombatPathDestinationRefs_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRefs");
    }
    return CombatPathDestinationRefs_GetClassType_uiclassType;
}

// src: STRING "CombatPathDestinationRefs" (returns the destination part when the requested type id matches)
CombatPathDestinationRefs* CombatPathDestinationRefs_QueryDestination(CombatPathWithRefs* path, uint32_t auiType)
{
    if (GetCombatPathDestinationRefsNameID() == auiType && path)
        return &path->destination;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141227e70  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocation[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestOrbit(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocation);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 80;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x141227ee0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocation[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestRotatePath(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocation);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 72;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x141227f50  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(void* self, int auiType)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x40;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141227fc0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocation[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocation);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 72;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141228030  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationRef[];
extern uint32_t CombatPathDestinationRef_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationRef_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathDestinationRef_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationRef);
        CombatPathDestinationRef_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationRef_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x1412280a0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestStraightPath {
struct CombatPathT_GetPathDestination_CombatPath_CombatPathRequestStraightPath_Path {
    uint8_t base[0x48];
    uint8_t destination[1];
};

uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;

// Returns the embedded destination when the requested type id is CombatPathDestinationLocation, otherwise null.
void* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestStraightPath(CombatPathT_GetPathDestination_CombatPath_CombatPathRequestStraightPath_Path* path, uint32_t auiType)
{
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    if (CombatPathDestinationLocation_GetClassType_uiclassType == auiType && path) {
        return path->destination;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestStraightPath

// @f4 0x141228110  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocations[];
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathDestinationLocations_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocations);
        CombatPathDestinationLocations_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocations_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 96;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x141228180  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationRefs[];
extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathDestinationRefs_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationRefs);
        CombatPathDestinationRefs_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationRefs_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x1412281f0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
struct Object;

struct Member118_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x118];
	Member118_Object k118;
};

unsigned int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();

#if defined(__clang__) && defined(_WIN32)
// The result is a pointer. Visual C++ leaves all of it in rax; Clang cuts it to the declared type.
typedef unsigned __int64 Result;
Result CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Object* apThis, unsigned int auiArg1)
    __asm__("?CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow@ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow@@YAIPEAUObject@1@I@Z");
#else
typedef unsigned int Result;
#endif
Result CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Object* apThis, unsigned int auiType)
{
	unsigned int combatPathingGoalPolicyFollow = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();
	if ((unsigned int)combatPathingGoalPolicyFollow == (unsigned int)auiType)
	{
	if (apThis)
	{
	return (Result)&apThis->k118;
	}
	}
	return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141228230  game/ai/combat/CombatPath.inl:36
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestFlight[];
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
        CombatPathRequestFlight_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestFlight_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 272;
    }
    return nullptr;
}

// @f4 0x1412282a0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern "C" uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern "C" const char str_CombatPathRequestFlight[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation(char* self, uint32_t auiType) {
    uint32_t v;
    if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
        CombatPathRequestFlight_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestFlight_GetClassType_uiclassType;
    }
    if (v == auiType && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141228310  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
// reasoned name: virtual slot 16 of a CombatPathT instantiation (RTTI); returns the sub-object at 0x108 when the type id matches
int CombatObjectBase_GenerateClassType(const char* name) throw();
extern int CombatPathRequestFlight_GetClassType_uiclassType;
extern unsigned int CombatPathRequestFlight_GetClassType_local_static_guard;

char* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(char* self, int auiType)
{
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
    }
    if (CombatPathRequestFlight_GetClassType_uiclassType == auiType && self) {
        return self + 0x108;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141228380  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {
extern "C" uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestFlyingAttack_GetClassType_uiclassType;
extern "C" const char str_CombatPathRequestFlyingAttack[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(char* self, uint32_t auiType) {
    uint32_t v;
    if ((CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlyingAttack);
        CombatPathRequestFlyingAttack_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestFlyingAttack_GetClassType_uiclassType;
    }
    if (v == auiType && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x1412283f0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover {
extern "C" uint32_t CombatPathRequestHover_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestHover_GetClassType_uiclassType;
extern "C" const char str_CombatPathRequestHover[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover(char* self, uint32_t auiType) {
    uint32_t v;
    if ((CombatPathRequestHover_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(str_CombatPathRequestHover);
        CombatPathRequestHover_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestHover_GetClassType_uiclassType;
    }
    if (v == auiType && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x141228460  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding {
extern "C" uint32_t CombatPathRequestLanding_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestLanding_GetClassType_uiclassType;
extern "C" const char str_CombatPathRequestLanding[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding(char* self, uint32_t auiType) {
    uint32_t v;
    if ((CombatPathRequestLanding_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(str_CombatPathRequestLanding);
        CombatPathRequestLanding_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestLanding_GetClassType_uiclassType;
    }
    if (v == auiType && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x1412284d0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
extern "C" uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern "C" const char str_CombatPathRequestMultiGoal[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(char* self, uint32_t auiType) {
    uint32_t v;
    if ((CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(str_CombatPathRequestMultiGoal);
        CombatPathRequestMultiGoal_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestMultiGoal_GetClassType_uiclassType;
    }
    if (v == auiType && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141228540  game/ai/combat/CombatPath.inl:36
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestMultiGoal[];
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestMultiGoal);
        CombatPathRequestMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestMultiGoal_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 288;
    }
    return nullptr;
}

// @f4 0x1412285b0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit {
extern "C" uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestOrbit_GetClassType_uiclassType;
extern "C" const char str_CombatPathRequestOrbit[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit(char* self, uint32_t auiType) {
    uint32_t v;
    if ((CombatPathRequestOrbit_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(str_CombatPathRequestOrbit);
        CombatPathRequestOrbit_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestOrbit_GetClassType_uiclassType;
    }
    if (v == auiType && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x141228620  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath {
// Lazily initialised type id and its one-time init sentinel.
extern "C" {
extern int CombatPathRequestRotatePath_GetClassType_local_static_guard;
extern int CombatPathRequestRotatePath_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char* aName);
}

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath,
// CombatPathDestinationLocation>.  Only the queried sub-object is materialised.
struct CombatPathT {
    void* unk00;   // 0x00
    void* unk08;   // 0x08
    void* unk10;   // 0x10
    void* unk18;   // 0x18
    void* unk20;   // 0x20
    void* unk28;   // 0x28
    void* unk30;   // 0x30
    void* unk38;   // 0x38
    void* unk40;   // 0x40
    void* unk48;   // 0x48
    void* unk50;   // 0x50
    void* unk58;   // 0x58
    void* unk60;   // 0x60
    void* unk68;   // 0x68
    void* unk70;   // 0x70
    void* unk78;   // 0x78
    void* unk80;   // 0x80
    void* unk88;   // 0x88
    void* unk90;   // 0x90
    void* unk98;   // 0x98
    void* unka0;   // 0xa0
    void* unka8;   // 0xa8
    void* unkb0;   // 0xb0
    void* unkb8;   // 0xb8
    void* unkc0;   // 0xc0
    void* unkc8;   // 0xc8
    void* rotatePath; // 0xd0
};

// Returns the rotate-path sub-object when the requested type id matches.
extern "C" void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath(CombatPathT* aThis, int auiType) {
    int id;
    if (!(CombatPathRequestRotatePath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
        id = CombatObjectBase_GenerateClassType("CombatPathRequestRotatePath");
        CombatPathRequestRotatePath_GetClassType_uiclassType = id;
    } else {
        id = CombatPathRequestRotatePath_GetClassType_uiclassType;
    }
    if (id == auiType && aThis)
        return &aThis->rotatePath;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x141228690  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestStandard[];
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
        CombatPathRequestStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 272;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141228700  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern "C" uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
extern "C" const char str_CombatPathRequestStandard[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation(char* self, uint32_t auiType) {
    uint32_t v;
    if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
        CombatPathRequestStandard_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (v == auiType && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141228770  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestStandard[];
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
        CombatPathRequestStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 264;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x1412287e0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath {
extern "C" uint32_t CombatPathRequestStraightPath_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestStraightPath_GetClassType_uiclassType;
extern "C" const char str_CombatPathRequestStraightPath[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath(char* self, uint32_t auiType) {
    uint32_t v;
    if ((CombatPathRequestStraightPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(str_CombatPathRequestStraightPath);
        CombatPathRequestStraightPath_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestStraightPath_GetClassType_uiclassType;
    }
    if (v == auiType && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x141228850  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities {
extern "C" uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern "C" const char str_CombatPathRequestWeightedMultiGoal[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatPathUtilities(char* self, uint32_t auiType) {
    uint32_t v;
    if ((CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(str_CombatPathRequestWeightedMultiGoal);
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
    }
    if (v == auiType && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities

// @f4 0x1412288c0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_2 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestWeightedMultiGoal[];
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_2(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestWeightedMultiGoal);
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 288;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_2

// @f4 0x141228930  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
struct Object;

struct Membere0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xe0];
	Membere0_Object ke0;
};

unsigned int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();

#if defined(__clang__) && defined(_WIN32)
// The result is a pointer. Visual C++ leaves all of it in rax; Clang cuts it to the declared type.
typedef unsigned __int64 Result;
Result CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Object* apThis, unsigned int auiArg1)
    __asm__("?CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow@ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow@@YAIPEAUObject@1@I@Z");
#else
typedef unsigned int Result;
#endif
Result CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Object* apThis, unsigned int auiType)
{
	unsigned int combatPathingGoalPolicyFollow = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();
	if ((unsigned int)combatPathingGoalPolicyFollow == (unsigned int)auiType)
	{
	if (apThis)
	{
	return (Result)&apThis->ke0;
	}
	}
	return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141228970  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestFlight[];
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
        CombatPathRequestFlight_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestFlight_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 216;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x1412289e0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestFlight[];
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
        CombatPathRequestFlight_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestFlight_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 152;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141228a50  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern "C" uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern "C" const char str_CombatPathRequestFlight[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(char* self, uint32_t auiType) {
    uint32_t v;
    if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
        CombatPathRequestFlight_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestFlight_GetClassType_uiclassType;
    }
    if (v == auiType && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141228ac0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestFlyingAttack[];
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlyingAttack);
        CombatPathRequestFlyingAttack_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestFlyingAttack_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 152;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x141228b30  game/ai/combat/CombatPath.inl:36
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestHover[];
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestHover_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestHover(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestHover_GetClassType_local_static_guard & 1)) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestHover);
        CombatPathRequestHover_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestHover_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 152;
    }
    return nullptr;
}

// @f4 0x141228ba0  game/ai/combat/CombatPath.inl:36
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestLanding[];
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestLanding_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestLanding(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestLanding_GetClassType_local_static_guard & 1)) {
        CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestLanding);
        CombatPathRequestLanding_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestLanding_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 152;
    }
    return nullptr;
}

// @f4 0x141228c10  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestMultiGoal[];
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestMultiGoal);
        CombatPathRequestMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestMultiGoal_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 152;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141228c80  game/ai/combat/CombatPath.inl:36
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestMultiGoal[];
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestMultiGoal);
        CombatPathRequestMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestMultiGoal_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 232;
    }
    return nullptr;
}

// @f4 0x141228cf0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestOrbit {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestOrbit[];
extern uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestOrbit_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestOrbit(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestOrbit_GetClassType_local_static_guard & 1)) {
        CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestOrbit);
        CombatPathRequestOrbit_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestOrbit_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 152;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x141228d60  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestRotatePath[];
extern uint32_t CombatPathRequestRotatePath_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestRotatePath_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestRotatePath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestRotatePath);
        CombatPathRequestRotatePath_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestRotatePath_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 152;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x141228dd0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestStandard[];
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
        CombatPathRequestStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 216;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141228e40  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestStandard[];
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
        CombatPathRequestStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 152;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141228eb0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern "C" uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
extern "C" const char str_CombatPathRequestStandard[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(char* self, uint32_t auiType) {
    uint32_t v;
    if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
        CombatPathRequestStandard_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (v == auiType && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141228f20  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath {
extern int CombatPathRequestStraightPath_GetClassType_local_static_guard;
extern int CombatPathRequestStraightPath_GetClassType_uiclassType;

int CombatObjectBase_GenerateClassType(const char* name);

// Stand-in for CombatPathT<...>; only the requested sub-object field is needed.
struct CombatPath {
    char reserved[0x98];
    void* straightPathRequest;
};

// Virtual slot 16 of CombatPathT<CombatSharedPathT<CombatPath>,
// CombatPathRequestStraightPath, CombatPathDestinationLocation>: returns the
// embedded straight-path request object when the requested type id matches.
// src: RTTI (owner) plus a reasoned name for the slot's behaviour.
void* GetStraightPathRequest(void* self, int auiType)
{
    int guard = CombatPathRequestStraightPath_GetClassType_local_static_guard;
    int typeId;
    if ((guard & 1) == 0) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard = guard | 1;
        typeId = CombatObjectBase_GenerateClassType("CombatPathRequestStraightPath");
        CombatPathRequestStraightPath_GetClassType_uiclassType = typeId;
    } else {
        typeId = CombatPathRequestStraightPath_GetClassType_uiclassType;
    }
    if (typeId != auiType || self == NULL) {
        return NULL;
    }
    return &((CombatPath*)self)->straightPathRequest;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x141228f90  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathUtilities {
// The path part of the combat path object.
struct CombatPathData
{
    uint8_t pathData[0x98];
};

// The request part (CombatPathRequestWeightedMultiGoal), the second base at 0x98.
struct WeightedMultiGoalRequest
{
    uint64_t requestData;
};

// CombatPathT<CombatSharedPathT<CombatPath, ..., CombatPathRequestWeightedMultiGoal, ...>, CombatPathDestinationLocations>
class WeightedMultiGoalCombatPath : public CombatPathData, public WeightedMultiGoalRequest
{
public:
    WeightedMultiGoalRequest* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathUtilities(uint32_t type);
};

extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// Returns the request part when asked for the request type, otherwise null.
WeightedMultiGoalRequest* WeightedMultiGoalCombatPath::CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathUtilities(uint32_t auiType)
{
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1))
    {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestWeightedMultiGoal");
    }
    if (CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType == auiType)
        return this;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathUtilities

// @f4 0x141229000  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestWeightedMultiGoal[];
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestWeightedMultiGoal);
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 232;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x141229070  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
struct Object;

struct Memberc0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xc0];
	Memberc0_Object kc0;
};

unsigned int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();

#if defined(__clang__) && defined(_WIN32)
// The result is a pointer. Visual C++ leaves all of it in rax; Clang cuts it to the declared type.
typedef unsigned __int64 Result;
Result CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Object* apThis, unsigned int auiArg1)
    __asm__("?CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow@ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow@@YAIPEAUObject@1@I@Z");
#else
typedef unsigned int Result;
#endif
Result CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Object* apThis, unsigned int auiType)
{
	unsigned int combatPathingGoalPolicyFollow = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();
	if ((unsigned int)combatPathingGoalPolicyFollow == (unsigned int)auiType)
	{
	if (apThis)
	{
	return (Result)&apThis->kc0;
	}
	}
	return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x1412290b0  game/ai/combat/CombatPath.inl:36
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestFlight[];
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
        CombatPathRequestFlight_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestFlight_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 184;
    }
    return nullptr;
}

// @f4 0x141229120  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestFlight[];
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
        CombatPathRequestFlight_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestFlight_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141229190  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestFlight[];
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
        CombatPathRequestFlight_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestFlight_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 176;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141229200  game/ai/combat/CombatPath.inl:36
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestFlyingAttack[];
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlyingAttack);
        CombatPathRequestFlyingAttack_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestFlyingAttack_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}

// @f4 0x141229270  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestHover[];
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestHover_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestHover_GetClassType_local_static_guard & 1)) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestHover);
        CombatPathRequestHover_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestHover_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x1412292e0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestLanding[];
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestLanding_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestLanding_GetClassType_local_static_guard & 1)) {
        CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestLanding);
        CombatPathRequestLanding_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestLanding_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x141229350  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestMultiGoal {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestMultiGoal[];
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestMultiGoal(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestMultiGoal);
        CombatPathRequestMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestMultiGoal_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestMultiGoal

// @f4 0x1412293c0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestMultiGoal[];
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestMultiGoal);
        CombatPathRequestMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestMultiGoal_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 200;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141229430  game/ai/combat/CombatPath.inl:36
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestOrbit[];
extern uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestOrbit_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestOrbit_GetClassType_local_static_guard & 1)) {
        CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestOrbit);
        CombatPathRequestOrbit_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestOrbit_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}

// @f4 0x1412294a0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestRotatePath {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestRotatePath[];
extern uint32_t CombatPathRequestRotatePath_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestRotatePath_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestRotatePath(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestRotatePath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestRotatePath);
        CombatPathRequestRotatePath_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestRotatePath_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x141229510  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestStandard[];
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
        CombatPathRequestStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 184;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141229580  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestStandard[];
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
        CombatPathRequestStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x1412295f0  game/ai/combat/CombatPath.inl:36
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestStandard[];
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
        CombatPathRequestStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 176;
    }
    return nullptr;
}

// @f4 0x141229660  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestStraightPath {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestStraightPath[];
extern uint32_t CombatPathRequestStraightPath_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStraightPath_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestStraightPath(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestStraightPath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestStraightPath);
        CombatPathRequestStraightPath_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStraightPath_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x1412296d0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestWeightedMultiGoal[];
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestWeightedMultiGoal);
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x141229740  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestWeightedMultiGoal[];
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestWeightedMultiGoal);
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 200;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x1412297b0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
// CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow: returns the embedded member at +0x88 when the type id matches.
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();

struct Obj {
    char pad[0x88];
    char member[8];
};

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Obj* self, int auiType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow() == auiType && self) {
        return &self->member;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x1412297f0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
struct FlightPathRequestInterface;

struct CombatPathRequestFlight
{
    unsigned char pathRequestState[0x80];
    unsigned char flightInterface;
};

extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

FlightPathRequestInterface* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(CombatPathRequestFlight* request, uint32_t auiType)
{
    uint32_t flightType;
    if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        flightType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
        CombatPathRequestFlight_GetClassType_uiclassType = flightType;
    }
    else
    {
        flightType = CombatPathRequestFlight_GetClassType_uiclassType;
    }

    if (flightType == auiType && request)
        return reinterpret_cast<FlightPathRequestInterface*>(&request->flightInterface);
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141229860  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
struct FlightPathRequest {};
struct CombatPathRequest
{
    uint8_t requestState[0x40];
    FlightPathRequest flight;
};

extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
uint32_t CombatObjectBase_GenerateClassType(const char* name);

FlightPathRequest* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(CombatPathRequest* request, uint32_t auiType)
{
    uint32_t flightType;
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1))
    {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        flightType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
        CombatPathRequestFlight_GetClassType_uiclassType = flightType;
    }
    else
        flightType = CombatPathRequestFlight_GetClassType_uiclassType;

    if (flightType == auiType && request)
        return &request->flight;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x1412298d0  game/ai/combat/CombatPath.inl:36
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestFlight[];
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
        CombatPathRequestFlight_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestFlight_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}

// @f4 0x141229940  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestFlyingAttack[];
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlyingAttack);
        CombatPathRequestFlyingAttack_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestFlyingAttack_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x1412299b0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestHover[];
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestHover_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestHover_CombatPathDestinationNone(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestHover_GetClassType_local_static_guard & 1)) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestHover);
        CombatPathRequestHover_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestHover_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x141229a20  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestLanding[];
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestLanding_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestLanding_GetClassType_local_static_guard & 1)) {
        CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestLanding);
        CombatPathRequestLanding_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestLanding_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x141229a90  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
extern unsigned int CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestMultiGoal_GetClassType_uiclassType;
unsigned int CombatObjectBase_GenerateClassType(const char* name);

struct CombatPathRequestMultiGoalPath {
    char pad[0x40];
    int member;
};

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(CombatPathRequestMultiGoalPath* object, unsigned int auiType)
{
    if ((CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestMultiGoal");
    }
    if (CombatPathRequestMultiGoal_GetClassType_uiclassType == auiType && object != 0) {
        return &object->member;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141229b00  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestMultiGoal[];
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestMultiGoal);
        CombatPathRequestMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestMultiGoal_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 144;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141229b70  game/ai/combat/CombatPath.inl:36
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestOrbit[];
extern uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestOrbit_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestOrbit_GetClassType_local_static_guard & 1)) {
        CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestOrbit);
        CombatPathRequestOrbit_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestOrbit_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}

// @f4 0x141229be0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestRotatePath[];
extern uint32_t CombatPathRequestRotatePath_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestRotatePath_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestRotatePath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestRotatePath);
        CombatPathRequestRotatePath_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestRotatePath_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x141229c50  game/ai/combat/CombatPath.inl:36
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestStandard[];
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
        CombatPathRequestStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 128;
    }
    return nullptr;
}

// @f4 0x141229cc0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestStandard[];
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
        CombatPathRequestStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141229d30  game/ai/combat/CombatPath.inl:36
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestStandard[];
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
        CombatPathRequestStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}

// @f4 0x141229da0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestStraightPath[];
extern uint32_t CombatPathRequestStraightPath_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStraightPath_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestStraightPath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestStraightPath);
        CombatPathRequestStraightPath_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStraightPath_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x141229e10  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestWeightedMultiGoal {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestWeightedMultiGoal[];
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestWeightedMultiGoal(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestWeightedMultiGoal);
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestWeightedMultiGoal

// @f4 0x141229e80  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathRequestWeightedMultiGoal[];
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(uint8_t* obj, uint32_t auiType)
{
    uint32_t val;
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathRequestWeightedMultiGoal);
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
    }
    if (val == auiType && obj) {
        return obj + 144;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x141229ef0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141229f00  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141229f10  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141229f20  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141229f30  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x141229f40  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover {
// src: PC_PDB_2019 0x141229f40
class CombatCoveredPath;
class CombatPathRequestHover;
class CombatPathDestinationNone;

template <class Path>
class CombatSharedPathT
{
public:
    static unsigned int GetClassType();
};

template <class Path, class Request, class Destination>
class CombatPathT
{
public:
    virtual unsigned int GetPathType() const;
};

// src: PC_PDB_2019 0x141229f40
template <>
unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover,
                         CombatPathDestinationNone>::GetPathType() const
{
    return CombatSharedPathT<CombatCoveredPath>::GetClassType();
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x141229f50  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x141229f60  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141229f70  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141229f80  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x141229f90  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x141229fa0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141229fb0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
// src: PC_PDB_2019 0x141229fb0
class CombatCoveredPath;

template <class Path>
class CombatSharedPathT
{
public:
    static unsigned int GetClassType();
};

template <class Path, class Request, class Destination>
class CombatPathT
{
public:
    virtual unsigned int GetPathType() const;
};

// src: PC_PDB_2019 0x141229fb0
template <>
unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath,
                         CombatPathDestinationLocation>::GetPathType() const
{
    return CombatSharedPathT<CombatCoveredPath>::GetClassType();
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141229fc0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141229fd0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x141229fe0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPathUtilities {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities

// @f4 0x141229ff0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14122a000  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14122a010  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14122a020  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14122a030  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14122a040  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x14122a050  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestHover {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPathRequestHover_CombatPathDestinationNone(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestHover

// @f4 0x14122a060  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestLanding {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestLanding(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestLanding

// @f4 0x14122a070  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14122a080  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14122a090  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestOrbit {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestOrbit(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x14122a0a0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x14122a0b0  game/ai/combat/CombatPath.h:262
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}

// @f4 0x14122a0c0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPathRequestStandard_CombatPathDestinationLocation(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14122a0d0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14122a0e0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x14122a0f0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x14122a100  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14122a110  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14122a150  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14122a190  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14122a1d0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14122a210  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x14122a250  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14122a290  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x14122a2d0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14122a310  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14122a350  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x14122a390  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x14122a3d0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14122a410  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14122a450  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14122a490  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestStraightPath {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestStraightPath() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x14122a4d0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x14122a510  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14122a550  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14122a590  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14122a5d0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14122a610  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14122a650  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x14122a690  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestHover_CombatPathDestinationNone() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14122a6d0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x14122a710  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14122a750  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14122a790  game/ai/combat/CombatPath.h:262
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}

// @f4 0x14122a7d0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x14122a810  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14122a850  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14122a890  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14122a8d0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x14122a910  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x14122a950  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14122aa10  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14122aa20  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
struct Obj {
    char m_pad_0x0[0x110];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14122aa30  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
struct Obj {
    char m_pad_0x0[0xd0];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14122aa40  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
struct Obj {
    char m_pad_0x0[0x108];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14122aa50  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {
struct Obj {
    char m_pad_0x0[0xd0];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x14122aa60  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover {
struct Obj {
    char m_pad_0x0[0xd0];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x14122aa70  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding {
struct Obj {
    char m_pad_0x0[0xd0];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x14122aa80  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathUtilities {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathUtilities(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathUtilities

// @f4 0x14122aa90  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct Obj {
    char m_pad_0x0[0x120];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14122aaa0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit {
struct Obj {
    char m_pad_0x0[0xd0];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x14122aab0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x14122aac0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
struct Obj {
    char m_pad_0x0[0x110];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14122aad0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathUtilities {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathUtilities(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathUtilities

// @f4 0x14122aae0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
struct Obj {
    char m_pad_0x0[0x108];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14122aaf0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x14122ab00  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities

// @f4 0x14122ab10  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_2 {
struct Obj {
    char m_pad_0x0[0x120];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_2(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_2

// @f4 0x14122ab20  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
struct Obj {
    char m_pad_0x0[0xe0];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14122ab30  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
struct Obj {
    char m_pad_0x0[0xd8];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14122ab40  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
struct Obj {
    char m_pad_0x0[0x98];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14122ab50  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
struct Obj {
    char m_pad_0x0[0xd0];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14122ab60  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack {
struct Obj {
    char m_pad_0x0[0x98];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x14122ab70  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestHover {
struct Obj {
    char m_pad_0x0[0x98];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestHover(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestHover

// @f4 0x14122ab80  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestLanding {
struct Obj {
    char m_pad_0x0[0x98];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestLanding(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestLanding

// @f4 0x14122ab90  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14122aba0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct Obj {
    char m_pad_0x0[0xe8];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14122abb0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestOrbit {
struct Obj {
    char m_pad_0x0[0x98];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestOrbit(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x14122abc0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x14122abd0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14122abe0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14122abf0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14122ac00  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x14122ac10  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathUtilities {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathUtilities(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathUtilities

// @f4 0x14122ac20  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
struct Obj {
    char m_pad_0x0[0xe8];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14122ac30  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14122ac40  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
struct Obj {
    char m_pad_0x0[0xb8];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14122ac50  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestFlight {
// CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestFlight: returns the pointer at +0x168 of the object held at +0x78.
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
    void*    value;  // 168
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
    Inner* inner;  // 78

    void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestFlight();
};

void* Object::CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestFlight()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestFlight

// @f4 0x14122ac60  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
struct Obj {
    char m_pad_0x0[0xb0];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14122ac70  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestFlyingAttack {
// CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestFlyingAttack: returns the pointer at +0x168 of the object held at +0x78.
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
    void*    value;  // 168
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
    Inner* inner;  // 78

    void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestFlyingAttack();
};

void* Object::CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestFlyingAttack()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x14122ac80  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone {
// CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone: returns the pointer at +0x168 of the object held at +0x78.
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
    void*    value;  // 168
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
    Inner* inner;  // 78

    void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone();
};

void* Object::CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14122ac90  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestLanding {
// CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestLanding: returns the pointer at +0x168 of the object held at +0x78.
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
    void*    value;  // 168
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
    Inner* inner;  // 78

    void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestLanding();
};

void* Object::CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestLanding()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x14122aca0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestMultiGoal {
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

void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestMultiGoal(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestMultiGoal

// @f4 0x14122acb0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct Obj {
    char m_pad_0x0[0xc8];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14122acc0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
// CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation: returns the pointer at +0x168 of the object held at +0x78.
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
    void*    value;  // 168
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
    Inner* inner;  // 78

    void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation();
};

void* Object::CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x14122acd0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestRotatePath {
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

void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestRotatePath(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x14122ace0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14122acf0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestStandard {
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

void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestStandard(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestStandard

// @f4 0x14122ad00  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14122ad10  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestStraightPath {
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

void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestStraightPath(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x14122ad20  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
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

void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x14122ad30  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
struct Obj {
    char m_pad_0x0[0xc8];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14122ad40  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14122ad50  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
struct Obj {
    char m_pad_0x0[0x80];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14122ad60  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
// CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation: returns the pointer at +0x168 of the object held at +0x40.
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
    void*    value;  // 168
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
    Inner* inner;  // 40

    void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation();
};

void* Object::CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14122ad70  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
// CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef: returns the pointer at +0x168 of the object held at +0x78.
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
    void*    value;  // 168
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
    Inner* inner;  // 78

    void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef();
};

void* Object::CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14122ad80  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
// CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone: returns the pointer at +0x168 of the object held at +0x40.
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
    void*    value;  // 168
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
    Inner* inner;  // 40

    void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone();
};

void* Object::CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x14122ad90  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {
// CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestHover_CombatPathDestinationNone: returns the pointer at +0x168 of the object held at +0x40.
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
    void*    value;  // 168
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
    Inner* inner;  // 40

    void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestHover_CombatPathDestinationNone();
};

void* Object::CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestHover_CombatPathDestinationNone()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14122ada0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation {
// CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation: returns the pointer at +0x168 of the object held at +0x40.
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
    void*    value;  // 168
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
    Inner* inner;  // 40

    void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation();
};

void* Object::CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x14122adb0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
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

void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14122adc0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14122add0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
// CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation: returns the pointer at +0x168 of the object held at +0x40.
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
    void*    value;  // 168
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
    Inner* inner;  // 40

    void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation();
};

void* Object::CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x14122ade0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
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

void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x14122adf0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14122ae00  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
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

void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14122ae10  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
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

void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14122ae20  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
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

void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x14122ae30  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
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

void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x14122ae40  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14122ae50  game/ai/combat/CombatMathUtilities.h:44
namespace ns_CombatMathUtilities_LineSegment_GetPosition {
struct Plane {
    Vector3 point;   // +0x00
    Vector3 normal;  // +0x0c
    float d;         // +0x18

    float Distance(const Vector3& p) const;
};

// src: reasoned name - signed distance from a point to the plane
float Plane::Distance(const Vector3& arLocation) const {
    Vector3 diff = { arLocation.x - point.x, arLocation.y - point.y, arLocation.z - point.z };
    return (diff.y * normal.y + diff.x * normal.x + diff.z * normal.z) / d;
}
}   // namespace ns_CombatMathUtilities_LineSegment_GetPosition

// @f4 0x14122ae90  bssystem/BSTSmartPointer.h:74
namespace ns_GetPtr_PathingRequestFly {
__int64 GetPtr_PathingRequestFly(const __int64* aPtr)
{
    return *aPtr;
}
}   // namespace ns_GetPtr_PathingRequestFly

// @f4 0x14122aea0  bssystem/BSTSmartPointer.h:74
__int64 GetPtr_PathingRequestFlyAction(const __int64* value)
{
    return *value;
}

// @f4 0x14122aeb0  bssystem/BSTSmartPointer.h:74
namespace ns_GetPtr_PathingRequestFlyHover {
__int64 GetPtr_PathingRequestFlyHover(const __int64* aPtr)
{
    return *aPtr;
}
}   // namespace ns_GetPtr_PathingRequestFlyHover

// @f4 0x14122aec0  bssystem/BSTSmartPointer.h:74
__int64 GetPtr_PathingRequestFlyLand(const __int64* value)
{
    return *value;
}

// @f4 0x14122aed0  bssystem/BSTSmartPointer.h:74
namespace ns_GetPtr_PathingRequestFlyOrbit {
__int64 GetPtr_PathingRequestFlyOrbit(const __int64* aPtr)
{
    return *aPtr;
}
}   // namespace ns_GetPtr_PathingRequestFlyOrbit

// @f4 0x14122aee0  game/ai/combat/CombatPath.h:293
namespace ns_CombatPathRequest_GetRequest_CombatPathingGoalPolicyFollow {
__int64 CombatPathRequest_GetRequest_CombatPathingGoalPolicyFollow(const __int64* value)
{
    return *value;
}
}   // namespace ns_CombatPathRequest_GetRequest_CombatPathingGoalPolicyFollow

// @f4 0x14122aef0  game/ai/combat/CombatPath.h:293
namespace ns_CombatPathRequest_CombatPathingRequestStandard_GetRequest {
__int64 CombatPathRequest_CombatPathingRequestStandard_GetRequest(const __int64* value)
{
    return *value;
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestStandard_GetRequest

// @f4 0x14122af00  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14122af10  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
struct Obj {
    char m_pad_0x0[0x110];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14122af20  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
// Returns the pointer stored at +0xD0.

struct Object
{
	void* CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation() const;

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	void* unkD0;  // D0
};

void* Object::CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation() const
{
	return unkD0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14122af30  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
struct Obj {
    char m_pad_0x0[0x108];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14122af40  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x14122af50  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x14122af60  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x14122af70  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14122af80  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct Obj {
    char m_pad_0x0[0x120];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14122af90  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x14122afa0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x14122afb0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
struct Obj {
    char m_pad_0x0[0x110];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14122afc0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14122afd0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
struct Obj {
    char m_pad_0x0[0x108];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14122afe0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x14122aff0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPathUtilities {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatPathUtilities(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities

// @f4 0x14122b000  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
struct Obj {
    char m_pad_0x0[0x120];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14122b010  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
struct Obj {
    char m_pad_0x0[0xe0];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14122b020  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14122b030  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14122b040  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14122b050  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x14122b060  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14122b070  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestLanding {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestLanding(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestLanding

// @f4 0x14122b080  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14122b090  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct Obj {
    char m_pad_0x0[0xe8];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14122b0a0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestOrbit {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestOrbit(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x14122b0b0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x14122b0c0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14122b0d0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14122b0e0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14122b0f0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x14122b100  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x14122b110  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
struct Obj {
    char m_pad_0x0[0xe8];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14122b120  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14122b130  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14122b140  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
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

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14122b150  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14122b160  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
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

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x14122b170  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone {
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

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14122b180  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation {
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

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x14122b190  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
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

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14122b1a0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct Obj {
    char m_pad_0x0[0xc8];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14122b1b0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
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

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x14122b1c0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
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

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x14122b1d0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14122b1e0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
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

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14122b1f0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14122b200  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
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

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x14122b210  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
// Virtual slot 17 of the covered-path combat path type: returns the pointer held at 0x78.

struct CombatCoveredPathT
{
	void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations() const;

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
	void* unk78;     // 78
};

void* CombatCoveredPathT::CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations() const
{
	return unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x14122b220  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
struct Obj {
    char m_pad_0x0[0xc8];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14122b230  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14122b240  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14122b250  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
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

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14122b260  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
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

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14122b270  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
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

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x14122b280  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {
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

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestHover_CombatPathDestinationNone(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14122b290  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation {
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

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x14122b2a0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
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

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14122b2b0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14122b2c0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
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

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x14122b2d0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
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

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x14122b2e0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14122b2f0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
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

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14122b300  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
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

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14122b310  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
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

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x14122b320  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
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

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x14122b330  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14122b340  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();

void CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14122b350  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char str_CombatPathRequestFlight[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14122b390  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char str_CombatPathRequestFlight[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14122b3d0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char str_CombatPathRequestFlight[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14122b410  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard, CombatPathRequestFlyingAttack_GetClassType_uiclassType;
extern const char str_CombatPathRequestFlyingAttack[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlyingAttack; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack() {
    if (!(CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlyingAttack_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlyingAttack);
    }
    return CombatPathRequestFlyingAttack_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x14122b450  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover {
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard, CombatPathRequestHover_GetClassType_uiclassType;
extern const char str_CombatPathRequestHover[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestHover; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover() {
    if (!(CombatPathRequestHover_GetClassType_local_static_guard & 1)) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        return CombatPathRequestHover_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestHover);
    }
    return CombatPathRequestHover_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x14122b490  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding {
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard, CombatPathRequestLanding_GetClassType_uiclassType;
extern const char str_CombatPathRequestLanding[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestLanding; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding() {
    if (!(CombatPathRequestLanding_GetClassType_local_static_guard & 1)) {
        CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
        return CombatPathRequestLanding_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestLanding);
    }
    return CombatPathRequestLanding_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x14122b4d0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard, CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern const char str_CombatPathRequestMultiGoal[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations() {
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestMultiGoal);
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14122b510  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs()
{
    uint32_t fl = CombatPathRequestMultiGoal_GetClassType_local_static_guard;
    if ((fl & 1) == 0) {
        fl |= 1;
        CombatPathRequestMultiGoal_GetClassType_local_static_guard = fl;
        uint32_t h = CombatObjectBase_GenerateClassType("CombatPathRequestMultiGoal");
        CombatPathRequestMultiGoal_GetClassType_uiclassType = h;
        return h;
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14122b550  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit {
extern uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard, CombatPathRequestOrbit_GetClassType_uiclassType;
extern const char str_CombatPathRequestOrbit[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestOrbit; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit() {
    if (!(CombatPathRequestOrbit_GetClassType_local_static_guard & 1)) {
        CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
        return CombatPathRequestOrbit_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestOrbit);
    }
    return CombatPathRequestOrbit_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x14122b590  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath {
extern uint32_t CombatPathRequestRotatePath_GetClassType_local_static_guard, CombatPathRequestRotatePath_GetClassType_uiclassType;
extern const char str_CombatPathRequestRotatePath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestRotatePath; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath() {
    if (!(CombatPathRequestRotatePath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
        return CombatPathRequestRotatePath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestRotatePath);
    }
    return CombatPathRequestRotatePath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x14122b5d0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char str_CombatPathRequestStandard[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14122b610  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char str_CombatPathRequestStandard[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14122b650  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char str_CombatPathRequestStandard[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14122b690  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath {
extern uint32_t CombatPathRequestStraightPath_GetClassType_local_static_guard, CombatPathRequestStraightPath_GetClassType_uiclassType;
extern const char str_CombatPathRequestStraightPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStraightPath; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath() {
    if (!(CombatPathRequestStraightPath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStraightPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestStraightPath);
    }
    return CombatPathRequestStraightPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x14122b6d0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities {
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard, CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern const char str_CombatPathRequestWeightedMultiGoal[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities() {
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestWeightedMultiGoal);
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities

// @f4 0x14122b710  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_2 {
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard, CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern const char str_CombatPathRequestWeightedMultiGoal[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_2() {
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestWeightedMultiGoal);
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_2

// @f4 0x14122b750  game/ai/combat/CombatPath.h:263
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();

void CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();
    return;
}

// @f4 0x14122b760  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char str_CombatPathRequestFlight[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14122b7a0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char str_CombatPathRequestFlight[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14122b7e0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char str_CombatPathRequestFlight[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14122b820  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack {
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard, CombatPathRequestFlyingAttack_GetClassType_uiclassType;
extern const char str_CombatPathRequestFlyingAttack[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlyingAttack; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack() {
    if (!(CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlyingAttack_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlyingAttack);
    }
    return CombatPathRequestFlyingAttack_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x14122b860  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestHover {
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard, CombatPathRequestHover_GetClassType_uiclassType;
extern const char str_CombatPathRequestHover[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestHover; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestHover() {
    if (!(CombatPathRequestHover_GetClassType_local_static_guard & 1)) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        return CombatPathRequestHover_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestHover);
    }
    return CombatPathRequestHover_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestHover

// @f4 0x14122b8a0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestLanding {
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard, CombatPathRequestLanding_GetClassType_uiclassType;
extern const char str_CombatPathRequestLanding[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestLanding; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestLanding() {
    if (!(CombatPathRequestLanding_GetClassType_local_static_guard & 1)) {
        CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
        return CombatPathRequestLanding_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestLanding);
    }
    return CombatPathRequestLanding_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestLanding

// @f4 0x14122b8e0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard, CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern const char str_CombatPathRequestMultiGoal[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations() {
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestMultiGoal);
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14122b920  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard, CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern const char str_CombatPathRequestMultiGoal[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs() {
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestMultiGoal);
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14122b960  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestOrbit {
extern uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard, CombatPathRequestOrbit_GetClassType_uiclassType;
extern const char str_CombatPathRequestOrbit[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestOrbit; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestOrbit() {
    if (!(CombatPathRequestOrbit_GetClassType_local_static_guard & 1)) {
        CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
        return CombatPathRequestOrbit_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestOrbit);
    }
    return CombatPathRequestOrbit_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x14122b9a0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath {
// Cached type identifier for the CombatPathRequestRotatePath path request.
// src: RTTI (virtual function slot 20 of CombatPathT<CombatSharedPathT<CombatPath>,
// CombatPathRequestRotatePath, CombatPathDestinationLocation>)
extern int CombatPathRequestRotatePath_GetClassType_uiclassType;
extern uint32_t CombatPathRequestRotatePath_GetClassType_local_static_guard;

// Resolves a named type identifier by name.  src: call site (CombatObjectBase_GenerateClassType)
int CombatObjectBase_GenerateClassType(const char* name);

int CombatPathRequestRotatePath_GetTypeID()
{
    if ((CombatPathRequestRotatePath_GetClassType_local_static_guard & 1u) == 0u) {
        CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1u;
        CombatPathRequestRotatePath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestRotatePath");
    }
    return CombatPathRequestRotatePath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x14122b9e0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char str_CombatPathRequestStandard[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14122ba20  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char str_CombatPathRequestStandard[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14122ba60  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char str_CombatPathRequestStandard[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14122baa0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath {
extern uint32_t CombatPathRequestStraightPath_GetClassType_local_static_guard, CombatPathRequestStraightPath_GetClassType_uiclassType;
extern const char str_CombatPathRequestStraightPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStraightPath; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath() {
    if (!(CombatPathRequestStraightPath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStraightPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestStraightPath);
    }
    return CombatPathRequestStraightPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x14122bae0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathUtilities {
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard, CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern const char str_CombatPathRequestWeightedMultiGoal[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathUtilities() {
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestWeightedMultiGoal);
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathUtilities

// @f4 0x14122bb20  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard, CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern const char str_CombatPathRequestWeightedMultiGoal[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs() {
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestWeightedMultiGoal);
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14122bb60  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();

void CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14122bb70  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char str_CombatPathRequestFlight[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14122bbb0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char str_CombatPathRequestFlight[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14122bbf0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char str_CombatPathRequestFlight[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14122bc30  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard, CombatPathRequestFlyingAttack_GetClassType_uiclassType;
extern const char str_CombatPathRequestFlyingAttack[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlyingAttack; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone() {
    if (!(CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlyingAttack_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlyingAttack);
    }
    return CombatPathRequestFlyingAttack_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x14122bc70  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone {
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard, CombatPathRequestHover_GetClassType_uiclassType;
extern const char str_CombatPathRequestHover[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestHover; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone() {
    if (!(CombatPathRequestHover_GetClassType_local_static_guard & 1)) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        return CombatPathRequestHover_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestHover);
    }
    return CombatPathRequestHover_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14122bcb0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation {
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard, CombatPathRequestLanding_GetClassType_uiclassType;
extern const char str_CombatPathRequestLanding[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestLanding; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation() {
    if (!(CombatPathRequestLanding_GetClassType_local_static_guard & 1)) {
        CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
        return CombatPathRequestLanding_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestLanding);
    }
    return CombatPathRequestLanding_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x14122bcf0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestMultiGoal {
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard, CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern const char str_CombatPathRequestMultiGoal[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestMultiGoal() {
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestMultiGoal);
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestMultiGoal

// @f4 0x14122bd30  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard, CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern const char str_CombatPathRequestMultiGoal[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs() {
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestMultiGoal);
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14122bd70  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
extern uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestOrbit_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* name);

uint32_t CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation()
{
    const uint32_t guard = CombatPathRequestOrbit_GetClassType_local_static_guard;
    if (!(guard & 1))
    {
        CombatPathRequestOrbit_GetClassType_local_static_guard = guard | 1;
        const uint32_t requestType = CombatObjectBase_GenerateClassType("CombatPathRequestOrbit");
        CombatPathRequestOrbit_GetClassType_uiclassType = requestType;
        return requestType;
    }
    return CombatPathRequestOrbit_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x14122bdb0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestRotatePath {
extern uint32_t CombatPathRequestRotatePath_GetClassType_local_static_guard, CombatPathRequestRotatePath_GetClassType_uiclassType;
extern const char str_CombatPathRequestRotatePath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestRotatePath; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestRotatePath() {
    if (!(CombatPathRequestRotatePath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
        return CombatPathRequestRotatePath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestRotatePath);
    }
    return CombatPathRequestRotatePath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x14122bdf0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char str_CombatPathRequestStandard[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14122be30  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char str_CombatPathRequestStandard[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14122be70  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char str_CombatPathRequestStandard[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14122beb0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestStraightPath {
extern uint32_t CombatPathRequestStraightPath_GetClassType_local_static_guard, CombatPathRequestStraightPath_GetClassType_uiclassType;
extern const char str_CombatPathRequestStraightPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStraightPath; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestStraightPath() {
    if (!(CombatPathRequestStraightPath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStraightPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestStraightPath);
    }
    return CombatPathRequestStraightPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x14122bef0  game/ai/combat/CombatPath.h:263
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard, CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern const char str_CombatPathRequestWeightedMultiGoal[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations() {
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestWeightedMultiGoal);
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}

// @f4 0x14122bf30  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard, CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern const char str_CombatPathRequestWeightedMultiGoal[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs() {
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestWeightedMultiGoal);
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14122bf70  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();

void CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14122bf80  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char str_CombatPathRequestFlight[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14122bfc0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char str_CombatPathRequestFlight[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14122c000  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char str_CombatPathRequestFlight[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14122c040  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard, CombatPathRequestFlyingAttack_GetClassType_uiclassType;
extern const char str_CombatPathRequestFlyingAttack[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlyingAttack; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone() {
    if (!(CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlyingAttack_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlyingAttack);
    }
    return CombatPathRequestFlyingAttack_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x14122c080  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard, CombatPathRequestHover_GetClassType_uiclassType;
extern const char str_CombatPathRequestHover[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestHover; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPath_CombatPathRequestHover_CombatPathDestinationNone() {
    if (!(CombatPathRequestHover_GetClassType_local_static_guard & 1)) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        return CombatPathRequestHover_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestHover);
    }
    return CombatPathRequestHover_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14122c0c0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation {
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard, CombatPathRequestLanding_GetClassType_uiclassType;
extern const char str_CombatPathRequestLanding[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestLanding; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation() {
    if (!(CombatPathRequestLanding_GetClassType_local_static_guard & 1)) {
        CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
        return CombatPathRequestLanding_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestLanding);
    }
    return CombatPathRequestLanding_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x14122c100  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard, CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern const char str_CombatPathRequestMultiGoal[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations() {
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestMultiGoal);
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14122c140  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard, CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern const char str_CombatPathRequestMultiGoal[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs() {
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestMultiGoal);
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14122c180  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
extern uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard, CombatPathRequestOrbit_GetClassType_uiclassType;
extern const char str_CombatPathRequestOrbit[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestOrbit; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation() {
    if (!(CombatPathRequestOrbit_GetClassType_local_static_guard & 1)) {
        CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
        return CombatPathRequestOrbit_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestOrbit);
    }
    return CombatPathRequestOrbit_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x14122c1c0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
extern uint32_t CombatPathRequestRotatePath_GetClassType_local_static_guard, CombatPathRequestRotatePath_GetClassType_uiclassType;
extern const char str_CombatPathRequestRotatePath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestRotatePath; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation() {
    if (!(CombatPathRequestRotatePath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
        return CombatPathRequestRotatePath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestRotatePath);
    }
    return CombatPathRequestRotatePath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x14122c200  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char str_CombatPathRequestStandard[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14122c240  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char str_CombatPathRequestStandard[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14122c280  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char str_CombatPathRequestStandard[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14122c2c0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
extern uint32_t CombatPathRequestStraightPath_GetClassType_local_static_guard, CombatPathRequestStraightPath_GetClassType_uiclassType;
extern const char str_CombatPathRequestStraightPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStraightPath; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation() {
    if (!(CombatPathRequestStraightPath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStraightPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestStraightPath);
    }
    return CombatPathRequestStraightPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x14122c300  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestWeightedMultiGoal {
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard, CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern const char str_CombatPathRequestWeightedMultiGoal[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPath_CombatPathRequestWeightedMultiGoal() {
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestWeightedMultiGoal);
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestWeightedMultiGoal

// @f4 0x14122c340  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard, CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern const char str_CombatPathRequestWeightedMultiGoal[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs() {
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestWeightedMultiGoal);
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14122c380  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel {
// The function-local static type id of "CombatPathingSearchPolicyStandard" and its guard bits.
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
// Hash a string into `hash` (BSCRC32 of a C string).
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* text, uint32_t seed, uint32_t flags);

// Stand-in for CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyTunnel<...Standard>>.
struct NavmeshSearch {
    char pad000[0x238];
    char standardPolicy[8];  // 238

    void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel(uint32_t typeId);
};

// src: RTTI - CombatNavmeshSearchT<...>, virtual function slot 9: the CombatPathingSearchPolicyStandard part when
// asked for its type id, else null.
void* NavmeshSearch::CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel(uint32_t typeId)
{
    if ((CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = hash;
    }
    if (CombatPathingSearchPolicyStandard_GetClassType_uiclassType == typeId && this != NULL)
    {
        return standardPolicy;
    }
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel

// @f4 0x14122c400  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard {
// The function-local static type id of "CombatPathingSearchPolicyStandard" and its guard bits.
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
// Hash a string into `hash` (BSCRC32 of a C string).
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* text, uint32_t seed, uint32_t flags);

// Stand-in for CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyTunnel<...Standard>>.
struct NavmeshSearch {
    char pad000[0x238];
    char standardPolicy[8];  // 238

    void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard(uint32_t typeId);
};

// src: RTTI - CombatNavmeshSearchT<...>, virtual function slot 9: the CombatPathingSearchPolicyStandard part when
// asked for its type id, else null.
void* NavmeshSearch::CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard(uint32_t typeId)
{
    if ((CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = hash;
    }
    if (CombatPathingSearchPolicyStandard_GetClassType_uiclassType == typeId && this != NULL)
    {
        return standardPolicy;
    }
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard

// @f4 0x14122c480  game/ai/combat/combatpathingrequestgeneric.h:71
namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFollow {
void CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();

void CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFollow(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFollow

// @f4 0x14122c490  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSTTuple3 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BSTTuple3(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BSTTuple3(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 20);
}
}   // namespace ns_BSTArray_InitialReserve_BSTTuple3

// @f4 0x14122c4d0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_CombatPathUtilities {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_CombatPathUtilities(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_CombatPathUtilities(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_CombatPathUtilities

// @f4 0x14122c510  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BGSWorldLocation {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BGSWorldLocation(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BGSWorldLocation(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 32);
}
}   // namespace ns_BSTArray_InitialReserve_BGSWorldLocation

// @f4 0x14122c550  bscore/BSTArray.inl:745
namespace ns_BSTArray_Insert_BSTTuple3 {
struct Element
{
    Element(const Element& other) : a(other.a), b(other.b), c(other.c), d(other.d), e(other.e) {}

    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
    uint32_t e;
};

struct Array : public BSTArrayHeapAllocator
{
    BSTArrayBase base;          // 0x10
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert_BSTTuple3(Array* array, uint32_t aiIndex, const Element* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t capacity = array->capacity;
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->data, capacity, aiIndex, sizeof(Element));
    if (inserted)
        new (&((Element*)array->data)[aiIndex]) Element(*aValue);
    return inserted;
}
}   // namespace ns_BSTArray_Insert_BSTTuple3

// @f4 0x14122c5f0  bscore/BSTArray.inl:745
namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_Insert {
struct ScratchHeap;
struct Entry
{
    uint32_t id;
    uint32_t flags;
    uint32_t first;
    uint32_t count;

    Entry(const Entry& source)
        : id(source.id), flags(source.flags), first(source.first), count(source.count)
    {
    }
};

class BSScrapArrayAllocator
{
public:
    ScratchHeap* heap;
    Entry* entries;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

struct ScrapArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* count, ScrapAllocatorFunctor* allocator, Entry* entries,
                   uint32_t capacity, uint32_t position, uint32_t elementSize);

bool BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_Insert(ScrapArray* array, uint32_t aiIndex, const Entry& aValue)
{
    ScrapAllocatorFunctor allocator(array);
    const bool inserted = BSTArrayBase_InsertUninitialized(&array->count, &allocator, array->entries, array->capacity, aiIndex, sizeof(Entry));
    if (inserted)
        new (array->entries + aiIndex) Entry(aValue);
    return inserted;
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_Insert

// @f4 0x14122c680  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_BSTTuple3 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_BSTTuple3(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_BSTTuple3(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 20);
}
}   // namespace ns_BSTArray_InsertUninitialized_BSTTuple3

// @f4 0x14122c6c0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_NiPoint3_float {
uint32_t BSTArrayBase_InsertUninitialized(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_InsertUninitialized_NiPoint3_float(char* self, uint32_t aiIndex)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x10));
    char* value2 = *reinterpret_cast<char**>((self + 0x8));
    out1.f8 = self;
    out1.f0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t result3 = BSTArrayBase_InsertUninitialized((self + 0x18), &out1, value2, value1, aiIndex, 0x10);
    return result3;
}
}   // namespace ns_BSTArray_InsertUninitialized_NiPoint3_float

// @f4 0x14122c700  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel {
extern "C" int CombatPathingGoalPolicyFollow_IsGoal(void* self, void* param);
extern "C" void CombatNavmeshSearch_AddWaypoint(void* self, void* param);
extern "C" void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(void* self);

struct Object {
    uint8_t unk000[0x1c0];
    void* field1c0;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel(Object* self, void* apNode)
{
    int result = CombatPathingGoalPolicyFollow_IsGoal(self->field1d0, (uint8_t*)apNode + 8);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(self);
    } else if (result == 2) {
        self->field1c0 = apNode;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel

// @f4 0x14122c770  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard {
extern "C" int CombatPathingGoalPolicyFollow_IsGoal(void* self, void* param);
extern "C" void CombatNavmeshSearch_AddWaypoint(void* self, void* param);
extern "C" void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(void* self);

struct Object {
    uint8_t unk000[0x1c0];
    void* field1c0;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard(Object* self, void* apNode)
{
    int result = CombatPathingGoalPolicyFollow_IsGoal(self->field1d0, (uint8_t*)apNode + 8);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(self);
    } else if (result == 2) {
        self->field1c0 = apNode;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard

// @f4 0x14122c920  game/ai/combat/CombatPath.inl:207
namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFollow {
void CombatPathingSearchPolicyStandard_LoadGame(char*, void*);
void CombatPathingGoalPolicyFollow_LoadGame(char*, void*);
void CombatPathRequest_LoadGame_CombatPathingGoalPolicyFollow(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFollow(char* self, void* apLoadGameBuffer)
{
    CombatPathRequest_LoadGame_CombatPathingGoalPolicyFollow(self);
    CombatPathingGoalPolicyFollow_LoadGame((self + 0x8), apLoadGameBuffer);
    CombatPathingSearchPolicyStandard_LoadGame((self + 0x70), apLoadGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFollow

// @f4 0x14122c960  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};




void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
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
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void vf04();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void vf08();
    virtual void vf09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void vf0d();
    virtual void vf0e();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;    // the combat path manager

// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};



// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};

// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x14122c960
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>;
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14122cae0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spCoveredPath_m_pObject;
    uint64_t spCoverLocation_m_pObject;
    uint64_t spCoverSearchResult_m_pObject;
    uint64_t spAimController_m_pObject;
    uint64_t spSuppressiveFireBehavior_m_pObject;
    uint64_t unk70;
    uint64_t spPath_pPtr;
    uint64_t spMeetPartnerPath_m_pObject;
    uint64_t spPartnerPath_m_pObject;
    uint64_t spPartnerFollowPath_m_pObject;
    uint64_t spMovementRequest_m_pObject;
    uint64_t PartnerArray_pBuffer;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t InternalFlags_Flags;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub2;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t Destination_pSpace;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestAdapter_LoadGame(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequest_CombatPathingRequestAdapter_LoadGame(&sub1, apLoadGameBuffer);
    CombatPathDestinationActor_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14122cc50  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spCoveredPath_m_pObject;
    uint64_t spCoverLocation_m_pObject;
    uint64_t spCoverSearchResult_m_pObject;
    uint64_t spAimController_m_pObject;
    uint64_t spSuppressiveFireBehavior_m_pObject;
    uint64_t unk70;
    uint64_t spPath_pPtr;
    uint64_t spMeetPartnerPath_m_pObject;
    uint64_t spPartnerPath_m_pObject;
    uint64_t spPartnerFollowPath_m_pObject;
    uint64_t spMovementRequest_m_pObject;
    uint64_t PartnerArray_pBuffer;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t InternalFlags_Flags;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1_00;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestAdapter_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequest_CombatPathingRequestAdapter_LoadGame(&sub1_00, apLoadGameBuffer);
    CombatPathDestinationLocation_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14122cdc0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spCoveredPath_m_pObject;
    uint64_t spCoverLocation_m_pObject;
    uint64_t spCoverSearchResult_m_pObject;
    uint64_t spAimController_m_pObject;
    uint64_t spSuppressiveFireBehavior_m_pObject;
    uint64_t unk70;
    uint64_t spPath_pPtr;
    uint64_t spMeetPartnerPath_m_pObject;
    uint64_t spPartnerPath_m_pObject;
    uint64_t spPartnerFollowPath_m_pObject;
    uint64_t spMovementRequest_m_pObject;
    uint64_t PartnerArray_pBuffer;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t InternalFlags_Flags;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub2;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t Destination_pSpace;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestAdapter_LoadGame(void* sub, void* arg);
void CombatPathDestinationRef_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequest_CombatPathingRequestAdapter_LoadGame(&sub1, apLoadGameBuffer);
    CombatPathDestinationRef_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14122cf30  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spCoveredPath_m_pObject;
    uint64_t spCoverLocation_m_pObject;
    uint64_t spCoverSearchResult_m_pObject;
    uint64_t spAimController_m_pObject;
    uint64_t spSuppressiveFireBehavior_m_pObject;
    uint64_t unk70;
    uint64_t spPath_pPtr;
    uint64_t spMeetPartnerPath_m_pObject;
    uint64_t spPartnerPath_m_pObject;
    uint64_t spPartnerFollowPath_m_pObject;
    uint64_t spMovementRequest_m_pObject;
    uint64_t PartnerArray_pBuffer;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t InternalFlags_Flags;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestFlyingAttack_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestFlyingAttack_LoadGame(&sub1, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x14122d090  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spCoveredPath_m_pObject;
    uint64_t spCoverLocation_m_pObject;
    uint64_t spCoverSearchResult_m_pObject;
    uint64_t spAimController_m_pObject;
    uint64_t spSuppressiveFireBehavior_m_pObject;
    uint64_t unk70;
    uint64_t spPath_pPtr;
    uint64_t spMeetPartnerPath_m_pObject;
    uint64_t spPartnerPath_m_pObject;
    uint64_t spPartnerFollowPath_m_pObject;
    uint64_t spMovementRequest_m_pObject;
    uint64_t PartnerArray_pBuffer;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t InternalFlags_Flags;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestHover_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestHover_LoadGame(&sub1, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x14122d1f0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spCoveredPath_m_pObject;
    uint64_t spCoverLocation_m_pObject;
    uint64_t spCoverSearchResult_m_pObject;
    uint64_t spAimController_m_pObject;
    uint64_t spSuppressiveFireBehavior_m_pObject;
    uint64_t unk70;
    uint64_t spPath_pPtr;
    uint64_t spMeetPartnerPath_m_pObject;
    uint64_t spPartnerPath_m_pObject;
    uint64_t spPartnerFollowPath_m_pObject;
    uint64_t spMovementRequest_m_pObject;
    uint64_t PartnerArray_pBuffer;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t InternalFlags_Flags;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1_00;
    uint64_t sub1_08;
    uint64_t sub1_10;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestLanding_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestLanding_LoadGame(&sub1_00, apLoadGameBuffer);
    CombatPathDestinationLocation_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x14122d360  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spCoveredPath_m_pObject;
    uint64_t spCoverLocation_m_pObject;
    uint64_t spCoverSearchResult_m_pObject;
    uint64_t spAimController_m_pObject;
    uint64_t spSuppressiveFireBehavior_m_pObject;
    uint64_t unk70;
    uint64_t spPath_pPtr;
    uint64_t spMeetPartnerPath_m_pObject;
    uint64_t spPartnerPath_m_pObject;
    uint64_t spPartnerFollowPath_m_pObject;
    uint64_t spMovementRequest_m_pObject;
    uint64_t PartnerArray_pBuffer;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t InternalFlags_Flags;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1_00;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocations_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(&sub1_00, apLoadGameBuffer);
    CombatPathDestinationLocations_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14122d4d0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spCoveredPath_m_pObject;
    uint64_t spCoverLocation_m_pObject;
    uint64_t spCoverSearchResult_m_pObject;
    uint64_t spAimController_m_pObject;
    uint64_t spSuppressiveFireBehavior_m_pObject;
    uint64_t unk70;
    uint64_t spPath_pPtr;
    uint64_t spMeetPartnerPath_m_pObject;
    uint64_t spPartnerPath_m_pObject;
    uint64_t spPartnerFollowPath_m_pObject;
    uint64_t spMovementRequest_m_pObject;
    uint64_t PartnerArray_pBuffer;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t InternalFlags_Flags;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub2;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t Destination_pSpace;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t ReferenceArray_pBuffer;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(void* sub, void* arg);
void CombatPathDestinationRefs_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(&sub1, apLoadGameBuffer);
    CombatPathDestinationRefs_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14122d640  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spCoveredPath_m_pObject;
    uint64_t spCoverLocation_m_pObject;
    uint64_t spCoverSearchResult_m_pObject;
    uint64_t spAimController_m_pObject;
    uint64_t spSuppressiveFireBehavior_m_pObject;
    uint64_t unk70;
    uint64_t spPath_pPtr;
    uint64_t spMeetPartnerPath_m_pObject;
    uint64_t spPartnerPath_m_pObject;
    uint64_t spPartnerFollowPath_m_pObject;
    uint64_t spMovementRequest_m_pObject;
    uint64_t PartnerArray_pBuffer;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t InternalFlags_Flags;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1_00;
    uint64_t sub1_08;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestOrbit_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestOrbit_LoadGame(&sub1_00, apLoadGameBuffer);
    CombatPathDestinationLocation_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x14122d7b0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spCoveredPath_m_pObject;
    uint64_t spCoverLocation_m_pObject;
    uint64_t spCoverSearchResult_m_pObject;
    uint64_t spAimController_m_pObject;
    uint64_t spSuppressiveFireBehavior_m_pObject;
    uint64_t unk70;
    uint64_t spPath_pPtr;
    uint64_t spMeetPartnerPath_m_pObject;
    uint64_t spPartnerPath_m_pObject;
    uint64_t spPartnerFollowPath_m_pObject;
    uint64_t spMovementRequest_m_pObject;
    uint64_t PartnerArray_pBuffer;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t InternalFlags_Flags;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1_00;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1_00, apLoadGameBuffer);
    CombatPathDestinationLocation_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x14122d920  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spCoveredPath_m_pObject;
    uint64_t spCoverLocation_m_pObject;
    uint64_t spCoverSearchResult_m_pObject;
    uint64_t spAimController_m_pObject;
    uint64_t spSuppressiveFireBehavior_m_pObject;
    uint64_t unk70;
    uint64_t spPath_pPtr;
    uint64_t spMeetPartnerPath_m_pObject;
    uint64_t spPartnerPath_m_pObject;
    uint64_t spPartnerFollowPath_m_pObject;
    uint64_t spMovementRequest_m_pObject;
    uint64_t PartnerArray_pBuffer;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t InternalFlags_Flags;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub2;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t Destination_pSpace;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1, apLoadGameBuffer);
    CombatPathDestinationActor_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14122da90  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spCoveredPath_m_pObject;
    uint64_t spCoverLocation_m_pObject;
    uint64_t spCoverSearchResult_m_pObject;
    uint64_t spAimController_m_pObject;
    uint64_t spSuppressiveFireBehavior_m_pObject;
    uint64_t unk70;
    uint64_t spPath_pPtr;
    uint64_t spMeetPartnerPath_m_pObject;
    uint64_t spPartnerPath_m_pObject;
    uint64_t spPartnerFollowPath_m_pObject;
    uint64_t spMovementRequest_m_pObject;
    uint64_t PartnerArray_pBuffer;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t InternalFlags_Flags;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1_00;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1_00, apLoadGameBuffer);
    CombatPathDestinationLocation_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14122dc00  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spCoveredPath_m_pObject;
    uint64_t spCoverLocation_m_pObject;
    uint64_t spCoverSearchResult_m_pObject;
    uint64_t spAimController_m_pObject;
    uint64_t spSuppressiveFireBehavior_m_pObject;
    uint64_t unk70;
    uint64_t spPath_pPtr;
    uint64_t spMeetPartnerPath_m_pObject;
    uint64_t spPartnerPath_m_pObject;
    uint64_t spPartnerFollowPath_m_pObject;
    uint64_t spMovementRequest_m_pObject;
    uint64_t PartnerArray_pBuffer;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t InternalFlags_Flags;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub2;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t Destination_pSpace;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationRef_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1, apLoadGameBuffer);
    CombatPathDestinationRef_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14122dd70  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spCoveredPath_m_pObject;
    uint64_t spCoverLocation_m_pObject;
    uint64_t spCoverSearchResult_m_pObject;
    uint64_t spAimController_m_pObject;
    uint64_t spSuppressiveFireBehavior_m_pObject;
    uint64_t unk70;
    uint64_t spPath_pPtr;
    uint64_t spMeetPartnerPath_m_pObject;
    uint64_t spPartnerPath_m_pObject;
    uint64_t spPartnerFollowPath_m_pObject;
    uint64_t spMovementRequest_m_pObject;
    uint64_t PartnerArray_pBuffer;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t InternalFlags_Flags;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1_00;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1_00, apLoadGameBuffer);
    CombatPathDestinationLocation_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x14122dee0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatPathUtilities {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spCoveredPath_m_pObject;
    uint64_t spCoverLocation_m_pObject;
    uint64_t spCoverSearchResult_m_pObject;
    uint64_t spAimController_m_pObject;
    uint64_t spSuppressiveFireBehavior_m_pObject;
    uint64_t unk70;
    uint64_t spPath_pPtr;
    uint64_t spMeetPartnerPath_m_pObject;
    uint64_t spPartnerPath_m_pObject;
    uint64_t spPartnerFollowPath_m_pObject;
    uint64_t spMovementRequest_m_pObject;
    uint64_t PartnerArray_pBuffer;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t InternalFlags_Flags;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1_00;
    uint64_t sub1_08;
    uint64_t sub1_10;
    uint64_t sub1_18;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestWeightedMultiGoal_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocations_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestWeightedMultiGoal_LoadGame(&sub1_00, apLoadGameBuffer);
    CombatPathDestinationLocations_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities

// @f4 0x14122e050  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spCoveredPath_m_pObject;
    uint64_t spCoverLocation_m_pObject;
    uint64_t spCoverSearchResult_m_pObject;
    uint64_t spAimController_m_pObject;
    uint64_t spSuppressiveFireBehavior_m_pObject;
    uint64_t unk70;
    uint64_t spPath_pPtr;
    uint64_t spMeetPartnerPath_m_pObject;
    uint64_t spPartnerPath_m_pObject;
    uint64_t spPartnerFollowPath_m_pObject;
    uint64_t spMovementRequest_m_pObject;
    uint64_t PartnerArray_pBuffer;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t InternalFlags_Flags;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub2;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t Destination_pSpace;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t ReferenceArray_pBuffer;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestWeightedMultiGoal_LoadGame(void* sub, void* arg);
void CombatPathDestinationRefs_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestWeightedMultiGoal_LoadGame(&sub1, apLoadGameBuffer);
    CombatPathDestinationRefs_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14122e1c0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};




void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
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
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void vf04();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void vf08();
    virtual void vf09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void vf0d();
    virtual void vf0e();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;    // the combat path manager

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};



// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};

// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x14122e1c0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>;
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14122e340  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t spPath_pPtr;
    uint64_t spMeetPartnerPath_m_pObject;
    uint64_t spPartnerPath_m_pObject;
    uint64_t spPartnerFollowPath_m_pObject;
    uint64_t spMovementRequest_m_pObject;
    uint64_t PartnerArray_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    int mode;
    uint32_t InternalFlags_Flags;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub2;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t Destination_pSpace;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestAdapter_LoadGame(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequest_CombatPathingRequestAdapter_LoadGame(&sub1, apLoadGameBuffer);
    CombatPathDestinationActor_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14122e4b0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestFlight {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t spPath_pPtr;
    uint64_t spMeetPartnerPath_m_pObject;
    uint64_t spPartnerPath_m_pObject;
    uint64_t spPartnerFollowPath_m_pObject;
    uint64_t spMovementRequest_m_pObject;
    uint64_t PartnerArray_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    int mode;
    uint32_t InternalFlags_Flags;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1_00;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestAdapter_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequest_CombatPathingRequestAdapter_LoadGame(&sub1_00, apLoadGameBuffer);
    CombatPathDestinationLocation_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestFlight

// @f4 0x14122e620  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t spPath_pPtr;
    uint64_t spMeetPartnerPath_m_pObject;
    uint64_t spPartnerPath_m_pObject;
    uint64_t spPartnerFollowPath_m_pObject;
    uint64_t spMovementRequest_m_pObject;
    uint64_t PartnerArray_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    int mode;
    uint32_t InternalFlags_Flags;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub2;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t Destination_pSpace;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestAdapter_LoadGame(void* sub, void* arg);
void CombatPathDestinationRef_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequest_CombatPathingRequestAdapter_LoadGame(&sub1, apLoadGameBuffer);
    CombatPathDestinationRef_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef
