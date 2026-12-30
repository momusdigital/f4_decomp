// Functions of game/ai/combat/CombatBehaviorFlee in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <cstdint>
#include <float.h>
#include <new>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include <windows.h>
#include <emmintrin.h>
#include <stdint.h>
#include "shared/AStarNode.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/BSPathingRequest.h"
#include "shared/BehaviorThread.h"
#include "shared/Blob.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatPathDestinationNone.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyCovered.h"
#include "shared/CombatPathingSearchPolicyDistract.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/CombatPathingSearchPolicyTunnel.h"
#include "shared/CombatPathingSearchPolicyWithdraw.h"
#include "shared/FixedString.h"
#include "shared/KeyObject.h"
#include "shared/Member20_Object.h"
#include "shared/CombatBehaviorStack.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "shared/Visitor.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "fields/CombatBehaviorThread.h"
#include "TESForm.h"
#include "types/BGSLoadGameBuffer.h"
#include "shared/CombatPathingGoalPolicyRetreat.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorContextFlee.h"
#include "BSFixedString.h"
#include "shared/CombatPathingGoalPolicyFlee.h"
#include "types/BGSSaveGameBuffer.h"
#include "enums/BSCRC32.h"

// @f4 0x14114b540  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;


struct CombatPathWithNoDestination {
    void* vtable;
    uint8_t pathData[0x100];
    CombatPathDestinationNone destination;
};

inline uint32_t GetCombatPathDestinationNoneNameID()
{
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }
    return CombatPathDestinationNone_GetClassType_uiclassType;
}

// src: STRING "CombatPathDestinationNone" (returns the destination part when the requested type id matches)
CombatPathDestinationNone* CombatPathDestinationNone_QueryDestination(CombatPathWithNoDestination* path, uint32_t auiType)
{
    if (GetCombatPathDestinationNoneNameID() == auiType && path)
        return &path->destination;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b5b0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
extern int CombatPathDestinationNone_GetClassType_local_static_guard;
extern int CombatPathDestinationNone_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(void* self, int auiType)
{
    int& flag = CombatPathDestinationNone_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationNone_GetClassType_uiclassType == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0xd0;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b620  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationNone[];
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationNone);
        CombatPathDestinationNone_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 176;
    }
    return nullptr;
}

// @f4 0x14114b690  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
extern int CombatPathDestinationNone_GetClassType_local_static_guard;
extern int CombatPathDestinationNone_GetClassType_uiclassType;

int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(void* self, int auiType)
{
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard = CombatPathDestinationNone_GetClassType_local_static_guard | 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }

    if (CombatPathDestinationNone_GetClassType_uiclassType != auiType || self == nullptr)
    {
        return nullptr;
    }

    return reinterpret_cast<uint8_t*>(self) + 0x78;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b700  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
// The sub-object handed out at 0xD0.
struct SubObject
{
    int unk00;
};

// The object being queried.
struct SomeObject
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    SubObject target;  // D0
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee(SomeObject* object);

// Hands out the sub-object when the object reports the wanted kind.
SubObject* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(SomeObject* object, uint32_t auiType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee(object) == auiType && object != 0)
        return &object->target;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b740  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee(void* a1);

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(void* self, int auiType)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee(self);
    if (result == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x98;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b780  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee(void* a1);

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(void* self, int auiType)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee(self);
    if (result == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x78;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b7c0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee(void* a1);

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(void* self, int auiType)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee(self);
    if (result == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x40;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b800  game/ai/combat/CombatPath.h:262
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}

// @f4 0x14114b810  game/ai/combat/CombatPath.h:262
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}

// @f4 0x14114b820  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b860  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b8b0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b8c0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b8d0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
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

void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b8e0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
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

void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b8f0  game/ai/combat/CombatPath.h:293
__int64 CombatPathRequest_GetRequest_CombatPathingGoalPolicyFlee(const __int64* value)
{
    return *value;
}

// @f4 0x14114b900  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b910  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b920  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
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

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b930  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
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

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b940  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee();

void CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b950  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee();

void CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b960  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee();

void CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b970  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee();

void CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b980  game/ai/combat/CombatPathBuilder.inl:563
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t str_CombatPathingSearchPolicyStandard[];
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, str_CombatPathingSearchPolicyStandard, BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 488;
    }
    return nullptr;
}

// @f4 0x14114ba00  game/ai/combat/CombatPathBuilder.inl:563
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t str_CombatPathingSearchPolicyStandard[];
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, str_CombatPathingSearchPolicyStandard, BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 488;
    }
    return nullptr;
}

// @f4 0x14114ba80  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_SettingT {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_SettingT;
extern unsigned char CombatBehaviorTreeConditionalNode_type_SettingT[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_SettingT();

void* CombatBehaviorTreeConditionalNode_GetType_SettingT()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_SettingT & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_SettingT = CombatBehaviorTreeConditionalNode_local_static_guard_SettingT | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_SettingT, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_SettingT);
    }
    return CombatBehaviorTreeConditionalNode_type_SettingT;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_SettingT

// @f4 0x14114bae0  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorMemberFunc_Actor {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorMemberFunc_Actor;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_Actor[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_Actor();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorMemberFunc_Actor()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorMemberFunc_Actor & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorMemberFunc_Actor = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorMemberFunc_Actor | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_Actor, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_Actor);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_Actor;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorMemberFunc_Actor

// @f4 0x14114bb40  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextFlee {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextFlee;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlee[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlee();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextFlee()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextFlee & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextFlee = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextFlee | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlee, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlee);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlee;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextFlee

// @f4 0x14114bba0  game/ai/combat/CombatBehaviorTreeNode.h:198
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorContextFlee {
extern uint32_t CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextFlee;
extern FixedString CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextFlee;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextFlee();

// The node type name, built on first use and released at exit.
const FixedString* CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorContextFlee()
{
    if (!(CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextFlee & 1))
    {
        CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextFlee |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextFlee, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextFlee);
    }
    return &CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextFlee;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorContextFlee

// @f4 0x14114bc00  game/ai/combat/CombatBehaviorTreeNode.h:198
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatState {
extern unsigned char CombatBehaviorTreeNodeEvaluateFunction_type_CombatState;   // the registered node's storage
extern int CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatState;             // registration-state flags (bit 0 = registered)
extern unsigned char atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatState;   // argument block passed to the registrar
// The game's existing string literal "CombatBehaviorTreeNodeEvaluateFunction"
// (its .rdata copy; referenced instead of emitting a duplicate).  src: the string content
extern unsigned char str_CombatBehaviorTreeNodeEvaluateFunction;

// Placeholder callees (Q9 debt): bound by address, signatures inferred from the call sites.
extern void BSFixedString_ctor_char(unsigned char* out, const char* name);
extern int atexit_atonexit(void* arg);

void* CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatState()
{
    int flags = CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatState;
    unsigned char* result;
    if ((flags & 1) != 0) {
        result = &CombatBehaviorTreeNodeEvaluateFunction_type_CombatState;
    } else {
        flags |= 1;
        result = &CombatBehaviorTreeNodeEvaluateFunction_type_CombatState;
        CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatState = flags;
        BSFixedString_ctor_char(result, (const char*)&str_CombatBehaviorTreeNodeEvaluateFunction);
        atexit_atonexit(&atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatState);
    }
    return result;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatState

// @f4 0x14114bc60  game/ai/combat/CombatBehaviorTreeNode.h:198
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorUnaryExpression_CombatState {
extern int CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorUnaryExpression_CombatState;
extern unsigned char CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorUnaryExpression_CombatState[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorUnaryExpression_CombatState();

void* CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorUnaryExpression_CombatState()
{
    if ((CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorUnaryExpression_CombatState & 1) == 0)
    {
        CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorUnaryExpression_CombatState = CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorUnaryExpression_CombatState | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorUnaryExpression_CombatState, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorUnaryExpression_CombatState);
    }
    return CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorUnaryExpression_CombatState;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorUnaryExpression_CombatState

// @f4 0x14114bcc0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorEnableBlackboardFlag {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEnableBlackboardFlag;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEnableBlackboardFlag[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEnableBlackboardFlag();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorEnableBlackboardFlag()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEnableBlackboardFlag & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEnableBlackboardFlag = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEnableBlackboardFlag | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEnableBlackboardFlag, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEnableBlackboardFlag);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEnableBlackboardFlag;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorEnableBlackboardFlag

// @f4 0x14114bd20  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFaceAngle;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFaceAngle[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFaceAngle();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFaceAngle & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFaceAngle = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFaceAngle | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFaceAngle, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFaceAngle);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFaceAngle;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_GetType

// @f4 0x14114bd80  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetType {

extern BSFixedString CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetClassType_type;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlee; // initialisation flags of the function-local name object

void BSFixedString_ctor_char(BSFixedString* name, const char* text);
int atexit_atonexit(void (*function)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee();

BSFixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlee & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlee |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee);
    }
    return &CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetType

// @f4 0x14114bde0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeThroughDoor;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeThroughDoor[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeThroughDoor();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeThroughDoor & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeThroughDoor = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeThroughDoor | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeThroughDoor, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeThroughDoor);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeThroughDoor;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_GetType

// @f4 0x14114be40  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeToAlly;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToAlly[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToAlly();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeToAlly & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeToAlly = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeToAlly | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToAlly, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToAlly);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToAlly;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_GetType

// @f4 0x14114bea0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeToCover;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToCover();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeToCover & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeToCover = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeToCover | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToCover, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToCover);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToCover;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_GetType

// @f4 0x14114bf00  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorForceSuccess;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceSuccess[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceSuccess();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorForceSuccess & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorForceSuccess = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorForceSuccess | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceSuccess, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceSuccess);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceSuccess;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_GetType

// @f4 0x14114bf60  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorHide;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorHide();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorHide & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorHide = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorHide | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorHide);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetType

// @f4 0x14114bfc0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMoveToReference;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMoveToReference[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMoveToReference();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMoveToReference & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMoveToReference = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMoveToReference | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMoveToReference, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMoveToReference);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMoveToReference;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_GetType

// @f4 0x14114c020  game/ai/combat/CombatBehaviorTreeNode.h:91
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPanic;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPanic();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPanic & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPanic = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPanic | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPanic);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_GetClassType_type;
}

// @f4 0x14114c080  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorTrackTarget;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTrackTarget[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTrackTarget();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorTrackTarget & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorTrackTarget = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorTrackTarget | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTrackTarget, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTrackTarget);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTrackTarget;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_GetType

// @f4 0x14114c0e0  game/ai/combat/combatpathingrequestgeneric.h:71
namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFlee {
void CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee();

void CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFlee(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFlee

// @f4 0x14114c0f0  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel {
// A node popped from the search's open list; its location starts at 0x08.
struct SearchNode
{
    uint64_t header;
    uint8_t location[1];  // 0x08
};

// Combat navmesh search (CombatNavmeshSearchT<flee goal, tunnel search policy>).
struct FleeNavmeshSearch
{
    uint8_t pad000[0x1c0];
    SearchNode* goalNode;     // 0x1c0
    uint8_t pad1c8[8];
    uint8_t goalPolicy[8];    // 0x1d0

    bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel(SearchNode* node);
};

uint8_t CombatPathingGoalPolicyFlee_IsGoal(void* goalPolicy, void* location);
void CombatNavmeshSearch_AddWaypoint(FleeNavmeshSearch* search, SearchNode* node);
void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(FleeNavmeshSearch* search);

// Evaluates a node against the goal: 5 = expand it, 2 = it is the goal; returns whether the search is finished.
bool FleeNavmeshSearch::CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel(SearchNode* apNode)
{
    int result = CombatPathingGoalPolicyFlee_IsGoal(goalPolicy, apNode->location);
    if (result == 5)
    {
        CombatNavmeshSearch_AddWaypoint(this, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(this);
    }
    else if (result == 2)
    {
        goalNode = apNode;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel

// @f4 0x14114c160  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard {
extern "C" uint8_t CombatPathingGoalPolicyFlee_IsGoal(void* self, void* param);
extern "C" void CombatNavmeshSearch_AddWaypoint(void* self, void* param);
extern "C" void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(void* self);

struct Object {
    uint8_t unk000[0x1c0];
    void* field1c0;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard(Object* self, void* apNode)
{
    uint32_t result = CombatPathingGoalPolicyFlee_IsGoal(self->field1d0, (uint8_t*)apNode + 8);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(self);
    } else if (result == 2) {
        self->field1c0 = apNode;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard

// @f4 0x14114c2b0  game/ai/combat/CombatBehaviorTreeNode.inl:367
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_LoadGame {
// src: PC_PDB_2019 0x14114c2b0

struct SingletonArray { unsigned char pad00[0x18]; unsigned int size; };
struct ObjectPtr { void* pThread; unsigned long long uiPosition; };
struct CombatBehaviorThread {
    CombatBehaviorStack Stack;
    unsigned char pad10[0x108];
    unsigned int uiStackPosition;
    unsigned char pad11c[0xc];
    ObjectPtr context;
};
struct BGSLoadGameBuffer { void** vtable; unsigned char pad08[0x28]; };
struct BGSLoadFormBuffer { BGSLoadGameBuffer base; unsigned char pad28[0x20]; };
struct BGSWorldLocation {
    float x, y, z;
    unsigned char pad0c[4];
    TESForm* pCell;
    unsigned int uiVersion;
    unsigned char pad1c[0xc];
};
struct StaticBlackboard {
    BGSWorldLocation worldLocation;
    unsigned char pad28[8];
};

extern "C" {
    extern const float NiPoint3_ZERO;
    extern const float NiPoint3_ZERO_y;
    extern const float NiPoint3_ZERO_z;
    SingletonArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();
    void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack*, unsigned int);
    void* CombatStaticBlackboard_ctor_CombatBehaviorContextFlee(void*);
    void CombatStaticBlackboard_LoadGame_CombatBehaviorContextFlee(void*, BGSLoadGameBuffer*);
    void BGSWorldLocation_LoadGame(BGSWorldLocation*, BGSLoadGameBuffer*);
    void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer*, void*, unsigned int, unsigned int);
}

namespace nss {
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

void CombatBehaviorTreeCreateContextNode::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const {
    CombatBehaviorStack* stack = &apThread->Stack;
    SingletonArray* singleton = BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();
    unsigned int newSize = singleton->size + 3;
    newSize &= 0xfffffffc;
    newSize += 0x20;
    newSize &= 0xfffffffc;
    newSize += stack->uiSize;
    CombatBehaviorStack_CheckBuffer(stack, newSize);
    unsigned int position = stack->uiSize;
    stack->uiSize = newSize;
    StaticBlackboard* blackboard = (StaticBlackboard*)(stack->pBuffer + position);
    if (blackboard) {
        CombatStaticBlackboard_ctor_CombatBehaviorContextFlee(blackboard);
        blackboard->worldLocation.x = NiPoint3_ZERO;
        blackboard->worldLocation.y = NiPoint3_ZERO_y;
        blackboard->worldLocation.z = NiPoint3_ZERO_z;
        *(unsigned long long*)&blackboard->worldLocation.pCell = 0;
        (&blackboard->worldLocation.uiVersion)[0] = 0;
    }
    blackboard = (StaticBlackboard*)(stack->pBuffer + position);
    CombatStaticBlackboard_LoadGame_CombatBehaviorContextFlee(blackboard, (BGSLoadGameBuffer*)apLoadGameBuffer);
    unsigned char version = ((unsigned char (__fastcall*)(BGSLoadGameBuffer*))apLoadGameBuffer->base.vtable[1])((BGSLoadGameBuffer*)apLoadGameBuffer);
    if (version >= 8) {
        BGSWorldLocation_LoadGame(&blackboard->worldLocation, (BGSLoadGameBuffer*)apLoadGameBuffer);
        BGSLoadGameBuffer_LoadDataEndian((BGSLoadGameBuffer*)apLoadGameBuffer, &blackboard->worldLocation.uiVersion, 4, 4);
    }
    newSize = stack->uiSize + 0x10;
    CombatBehaviorStack_CheckBuffer(stack, newSize);
    unsigned int secondPosition = (&stack->uiSize)[0];
    stack->uiSize = newSize;
    ObjectPtr* destination = (ObjectPtr*)(stack->pBuffer + secondPosition);
    destination->pThread = apThread->context.pThread;
    destination->uiPosition = apThread->context.uiPosition;
    ObjectPtr replacement;
    replacement.pThread = apThread;
    *(unsigned int*)&replacement.uiPosition = apThread->uiStackPosition - 1;
    apThread->context = replacement;
}
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_LoadGame

// @f4 0x14114c3e0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorEnableBlackboardFlag {
// The buffer object.  src: reasoned name
struct CombatBehaviorThread
{
    void* Stack_pBuffer;            // 0x00
    char pad008[4];
    int Stack_uiSize;              // 0x0c
    char pad010[0x110];
    unsigned int uiStackPosition;   // 0x120
};

// Appends the new region.  src: reasoned name
extern "C" void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* a1, int a2);

// Reads the region.  src: reasoned name
extern "C" void CombatBehaviorEnableBlackboardFlag_LoadGame(void* a1, void* a2);

// Appends eight bytes and reads the result.
// src: reasoned name
void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorEnableBlackboardFlag(void* self, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    int& cur = apThread->Stack_uiSize;
    int offset = cur + 8;
    CombatBehaviorStack_CheckBuffer(apThread, offset);
    cur = offset;
    CombatBehaviorEnableBlackboardFlag_LoadGame((char*)apThread->Stack_pBuffer + apThread->uiStackPosition, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorEnableBlackboardFlag

// @f4 0x14114c430  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_LoadGame {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void CombatBehaviorFaceAngle_ctor(unsigned __int64, float, unsigned int);
void CombatBehaviorFaceAngle_LoadGame(unsigned __int64, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_LoadGame(void*, Arg1* apThread, unsigned __int64 apLoadGameBuffer)
{
	unsigned int v0 = apThread->uc + 0x10;
	CombatBehaviorStack_CheckBuffer(apThread, v0);
	unsigned int v1 = apThread->uc;
	apThread->uc = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apThread->u0;
	if ((v2))
	{
	CombatBehaviorFaceAngle_ctor(v2, 0.0f, 0);
	}
	CombatBehaviorFaceAngle_LoadGame((unsigned __int64)apThread->u120 + apThread->u0, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_LoadGame

// @f4 0x14114c490  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_LoadGame {

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;
    unsigned char StackFrameArray[0x110];
    unsigned int uiStackPosition;
};

// src: PDB 1.10.155
class CombatPath;
class CombatAimController;
struct CombatBehaviorFleeBase
{
    CombatPath* spPath;
    CombatAimController* spAimController;
};

// Stack slot used while the flee node is loaded.
struct FleeNode
{
    CombatBehaviorFleeBase base;
    float fTime;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, unsigned int newSize);
void CombatBehaviorFleeBase_LoadGame(CombatBehaviorFleeBase* base, void* buffer);
void BGSLoadGameBuffer_LoadDataEndian(void* buffer, void* data, unsigned int count, unsigned int elementSize);

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlee>::LoadGame  // src: PDB 1.10.155
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_LoadGame(void* aThis, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    unsigned int v5 = apThread->Stack.uiSize + 0x18;
    CombatBehaviorStack_CheckBuffer(&apThread->Stack, v5);
    unsigned int uiSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = v5;
    unsigned char* v7 = apThread->Stack.pBuffer + uiSize;
    if (v7 != nullptr)
    {
        FleeNode* node = (FleeNode*)v7;
        node->fTime = FLT_MAX;
        node->base.spPath = nullptr;
        node->base.spAimController = nullptr;
    }
    CombatBehaviorFleeBase* uiStackPosition2 = (CombatBehaviorFleeBase*)(apThread->Stack.pBuffer + apThread->uiStackPosition);
    CombatBehaviorFleeBase_LoadGame(uiStackPosition2, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uiStackPosition2[1], 4, 4);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_LoadGame

// @f4 0x14114c510  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_LoadGame {
struct Pair
{
    Pair() throw() : a(0), b(0) {}
    uint64_t a;
    uint64_t b;
};

struct CombatBehaviorThread
{
    char* Stack_pBuffer;             // 0x00
    char pad08[4];
    uint32_t Stack_uiSize;          // 0x0c
    char pad10[0x120 - 0x10];
    uint32_t uiStackPosition;        // 0x120
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* buffer, uint32_t size);
void CombatBehaviorFleeBase_LoadGame(void* target, void* arg);

struct Node
{
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_LoadGame(CombatBehaviorThread* buffer, void* arg);
};

void Node::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_LoadGame(CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t newSize = apThread->Stack_uiSize + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newSize;
    new (apThread->Stack_pBuffer + oldSize) Pair();
    CombatBehaviorFleeBase_LoadGame(apThread->Stack_pBuffer + apThread->uiStackPosition, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_LoadGame

// @f4 0x14114c570  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFleeBase_LoadGame(void* self, void* arg);

struct Cls {
    uint8_t* data;
    uint8_t unk08[4];
    uint32_t offset0c;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_LoadGame(Cls* self, Cls* apThread, void* apLoadGameBuffer)
{
    uint32_t newOffset = apThread->offset0c + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, newOffset);
    uint32_t oldOffset = apThread->offset0c;
    apThread->offset0c = newOffset;
    uint8_t* p = apThread->data + oldOffset;
    if (p != nullptr) {
        *reinterpret_cast<uint64_t*>(p) = 0;
        *reinterpret_cast<uint64_t*>(p + 8) = 0;
    }
    void* target = apThread->data + apThread->offset120;
    CombatBehaviorFleeBase_LoadGame(target, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_LoadGame

// @f4 0x14114c5d0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_LoadGame {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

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

// src: RTTI (class key)
class BGSLoadFormBuffer;

// class key unknown (no RTTI)
class CombatBehaviorFleeToCover {
public:
    // src: reasoned (the values the game stores, in its order)
    CombatBehaviorFleeToCover()
    {
        value00 = 0;
        value08 = 0;
        value10 = 0;
        value18 = 0;
        value20 = 0;
    }

    uint64_t value00;
    uint64_t value08;
    uint64_t value10;
    uint64_t value18;
    uint64_t value20;

    // CombatBehaviorFleeToCover::LoadGame  // src: modding community (Buffout 4 PDB)
    void LoadGame(BGSLoadFormBuffer* buffer);
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Pushes a new CombatBehaviorFleeToCover and loads its state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToCover>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer)
{
    apThread->stack.Allocate<CombatBehaviorFleeToCover>();
    apThread->GetObject<CombatBehaviorFleeToCover>()->LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_LoadGame

// @f4 0x14114c640  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_LoadGame(void* apArg1, void* apThread)
{
    int offset = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apThread, offset);
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_LoadGame

// @f4 0x14114c670  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_LoadGame {
extern float AITimer_fTimer;

struct Object {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
};

struct Container {
    uint8_t* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

void CombatBehaviorStack_CheckBuffer(Container* container, uint32_t size);
void AITimer_LoadGame(void* destination, void* source);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_LoadGame(Container* container, Container* apThread, void* apLoadGameBuffer)
{
    uint32_t newSize = apThread->unk0c + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);

    uint32_t oldSize = apThread->unk0c;
    apThread->unk0c = newSize;
    uint8_t* block = apThread->data + oldSize;

    if (block != 0)
    {
        *(uint32_t*)(block + 0) = 0xff7fffff;
        *(uint32_t*)(block + 4) = 0xff7fffff;
        *(uint32_t*)(block + 8) = 0xff7fffff;
        *(uint32_t*)(block + 12) = 0xff7fffff;
        float value = AITimer_fTimer;
        *(uint32_t*)(block + 4) = 0x461c4000;
        *(float*)(block + 0) = value;
        float value2 = AITimer_fTimer;
        *(uint32_t*)(block + 12) = 0x3f800000;
        *(float*)(block + 8) = value2;
    }

    uint8_t* target = apThread->data + apThread->offset120;
    AITimer_LoadGame(target, apLoadGameBuffer);
    AITimer_LoadGame(target + 8, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_LoadGame

// @f4 0x14114c720  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFollowPath_ctor_CombatBehaviorMisc(void* ptr);
extern "C" void CombatBehaviorFollowPath_LoadGame(void* ptr, void* src);

struct Cls {
    uint8_t* data;
    uint8_t unk08[4];
    uint32_t offset0c;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_LoadGame(Cls* self, Cls* apThread, void* apLoadGameBuffer)
{
    uint32_t newOffset = apThread->offset0c + 8;
    CombatBehaviorStack_CheckBuffer(apThread, newOffset);
    uint32_t oldOffset = apThread->offset0c;
    apThread->offset0c = newOffset;
    void* dst = apThread->data + oldOffset;
    if (dst != nullptr) {
        CombatBehaviorFollowPath_ctor_CombatBehaviorMisc(dst);
    }
    void* dst2 = apThread->data + apThread->offset120;
    CombatBehaviorFollowPath_LoadGame(dst2, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_LoadGame

// @f4 0x14114c780  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_LoadGame(void* apArg1, void* apThread)
{
    int offset = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apThread, offset);
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_LoadGame

// @f4 0x14114c7b0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorTrackTarget_ctor(void* ptr, float value, bool flag);
extern "C" void CombatBehaviorTrackTarget_LoadGame(void* ptr, void* arg);
extern "C" float real_7f7fffff;

struct Cls {
    uint8_t unk00[8];
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_LoadGame(Cls* self, Cls* apThread, void* apLoadGameBuffer)
{
    uint32_t ebx = apThread->unk0c + 8;
    CombatBehaviorStack_CheckBuffer(apThread, ebx);
    uint32_t ecx = apThread->unk0c;
    apThread->unk0c = ebx;
    void* ptr = static_cast<uint8_t*>(*reinterpret_cast<void**>(apThread)) + ecx;
    if (ptr != nullptr) {
        CombatBehaviorTrackTarget_ctor(ptr, real_7f7fffff, true);
    }
    void* ptr2 = static_cast<uint8_t*>(*reinterpret_cast<void**>(apThread)) + apThread->unk120;
    CombatBehaviorTrackTarget_LoadGame(ptr2, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_LoadGame

// @f4 0x14114c8b0  game/ai/combat/CombatPath.inl:207
namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFlee {
struct Object;


struct Object
{
	char pad00[0x8];
	CombatPathingGoalPolicyFlee k8;
	Member20_Object k20;
};

void CombatPathRequest_LoadGame_CombatPathingGoalPolicyFlee();
void CombatPathingGoalPolicyRetreat_LoadGame(void*, unsigned __int64);
void CombatPathingSearchPolicyStandard_LoadGame(void*, unsigned __int64);

void CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFlee(Object* apThis, unsigned __int64 apLoadGameBuffer)
{
	CombatPathRequest_LoadGame_CombatPathingGoalPolicyFlee();
	CombatPathingGoalPolicyRetreat_LoadGame(&apThis->k8, apLoadGameBuffer);
	CombatPathingSearchPolicyStandard_LoadGame(&apThis->k20, apLoadGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFlee

// @f4 0x14114c8f0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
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


// src: symbol map (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat
{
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

// src: PC_PDB_2019 0x14114c8f0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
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

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114ca60  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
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


// src: symbol map (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat
{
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

// src: PC_PDB_2019 0x14114ca60
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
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

template class CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114cbd0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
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


// src: symbol map (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat
{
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

// src: PC_PDB_2019 0x14114cbd0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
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

template class CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114cd40  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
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


// src: symbol map (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat
{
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

// src: PC_PDB_2019 0x14114cd40
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    if (this->eState == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->eState == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114ceb0  game/ai/combat/combatpathingrequestgeneric.inl:73
namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyFlee {
struct Object
{
    void* unk00;
};

void CombatPathingRequest_LoadGame(Object* self);
void CombatPathingGoalPolicyRetreat_LoadGame(void* self, void* arg);
void CombatPathingSearchPolicyStandard_LoadGame(void* self, void* arg);

void CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyFlee(Object* self, void* apLoadGameBuffer)
{
    CombatPathingRequest_LoadGame(self);
    CombatPathingGoalPolicyRetreat_LoadGame((char*)self + 0x168, apLoadGameBuffer);
    CombatPathingSearchPolicyStandard_LoadGame((char*)self + 0x180, apLoadGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyFlee

// @f4 0x14114cef0  game/ai/combat/CombatBlackboard.inl:644
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextFlee {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorContextFlee(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorContextFlee(void* apLoadGameBuffer)
{
    void* arg1 = this;
    uint64_t memberName;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor(&memberName);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, &memberName);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &memberName))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        uint32_t oldVal = ((ShapeOwner*)apLoadGameBuffer)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, apLoadGameBuffer, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner*)apLoadGameBuffer)->value < total)
            ((ShapeOwner*)apLoadGameBuffer)->value = total;

        BSFixedString_dtor(&memberName);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextFlee

// @f4 0x14114d000  game/ai/combat/CombatBlackboard.inl:488
namespace ns_CombatBlackboardMember_LoadObject_BSTTuple {
struct TESForm; // src: PDB 1.10.155
struct TESObjectREFR; // src: PDB 1.10.155
struct BGSLoadGameBuffer; // src: PDB 1.10.155

// Load a uint32 form ID from the save buffer // src: PDB 1.10.155
int8_t BGSLoadGameBuffer_LoadFormID(void *apLoadGameBuffer, uint32_t *outFormID);

// Look up a TESForm pointer by numeric form ID // src: PDB 1.10.155
TESForm * TESForm_GetFormByNumericID(uint32_t formID);

// Runtime dynamic cast helper // src: reasoned
TESObjectREFR * RTDynamicCast(void *obj, void *unused1, void *srcType, void *dstType, uint32_t unused2);

// The blackboard value holds the referenced object followed by its AITimeStamp // src: PDB 1.10.155
struct CombatBlackboardValue
{
    TESObjectREFR *object;
    float timeStamp;
};

// Load an AITimeStamp from the save buffer // src: PDB 1.10.155
void AITimeStamp_LoadGame(void *thisPtr, void *apLoadGameBuffer);

// RTTI type descriptors
extern void * TESForm_RTTI_Type_Descriptor; // TESForm RTTI Type Descriptor
extern void * TESObjectREFR_RTTI_Type_Descriptor; // TESObjectREFR RTTI Type Descriptor

// CombatBlackboardMember<CombatBlackboardMemberBase,BSTTuple<TESObjectREFR*,AITimeStamp>>::LoadObject  // src: PDB 1.10.155
void CombatBlackboardMember_LoadObject(void *thisPtr, void *apLoadGameBuffer, CombatBlackboardValue *apObject)
{
    TESForm *form;
    {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &formID);
        form = TESForm_GetFormByNumericID(formID);
    }
    apObject->object = RTDynamicCast(form, 0, (void *)&TESForm_RTTI_Type_Descriptor, (void *)&TESObjectREFR_RTTI_Type_Descriptor, 0);
    return AITimeStamp_LoadGame(&apObject->timeStamp, apLoadGameBuffer);
}
}   // namespace ns_CombatBlackboardMember_LoadObject_BSTTuple

// @f4 0x14114d090  game/ai/combat/CombatPathBuilder.h:372
namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel

// @f4 0x14114d0a0  game/ai/combat/CombatPathBuilder.h:372
namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFlee {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFlee(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFlee

// @f4 0x14114d0b0  game/ai/combat/CombatPathBuilder.h:366
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel {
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


void* CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel(void* self) {
    if (self) {
        return (void*)((uintptr_t)self + 0x1d0);
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel

// @f4 0x14114d0c0  game/ai/combat/CombatPathBuilder.h:366
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFlee {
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


void* CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFlee(void* self) {
    if (self) {
        return (void*)((uintptr_t)self + 0x1d0);
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFlee

// @f4 0x14114d0d0  game/ai/combat/combatpathingrequestgeneric.h:67
namespace ns_CombatPathingRequestGeneric_QGoalPolicy_CombatPathingGoalPolicyFlee {
struct Obj { char m_pad[1]; };
Obj* CombatPathingRequestGeneric_QGoalPolicy_CombatPathingGoalPolicyFlee(Obj* self) { return (Obj*)(self + 0x168); }
}   // namespace ns_CombatPathingRequestGeneric_QGoalPolicy_CombatPathingGoalPolicyFlee

// @f4 0x14114d0e0  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextFlee();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_CombatBehaviorContextFlee;
extern uint32_t BSTSingletonImplicit_local_static_guard_CombatBehaviorContextFlee;
extern SingletonArray BSTSingletonImplicit_instance_CombatBehaviorContextFlee;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextFlee;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_CombatBehaviorContextFlee, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextFlee;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_CombatBehaviorContextFlee & 1)) {
        BSTSingletonImplicit_local_static_guard_CombatBehaviorContextFlee |= 1;
        BSTSingletonImplicit_instance_CombatBehaviorContextFlee.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorContextFlee);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_CombatBehaviorContextFlee = 2;
    }
    return &BSTSingletonImplicit_instance_CombatBehaviorContextFlee;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee

// @f4 0x14114d1f0  game/ai/combat/CombatPath.inl:112
namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyFlee {
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee,CombatPathingSearchPolicyStandard> >::Queue  // src: PDB 1.10.155

// The intrusive-refcounted pathing request; its first word is the vtable.  // src: PDB 1.10.155
struct CombatPathingRequest
{
    void** __vftable;            // +0x00
    volatile long m_uiRefCount;  // +0x08
};

// BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct PathRequestPtr
{
    CombatPathingRequest* pPtr;     // +0x00
};

// The owning request whose first member is the smart pointer.  // src: PDB 1.10.155
struct CombatPathRequestOwner
{
    PathRequestPtr spRequest;    // +0x00
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_CombatPathManager;

// CombatPathManager::QueuePath  // src: PDB 1.10.155
bool __fastcall CombatPathManager_QueuePath(unsigned __int64 manager, void* path, const PathRequestPtr* request);

// CombatPathRequest<...>::Queue  // src: PDB 1.10.155
bool __fastcall CombatPathRequest_Queue_CombatPathingGoalPolicyFlee(CombatPathRequestOwner* self, void* apPath)
{
    PathRequestPtr request;
    request.pPtr = self->spRequest.pPtr;

    if (request.pPtr != nullptr)
        _InterlockedIncrement(&request.pPtr->m_uiRefCount);

    bool queued = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, &request);

    CombatPathingRequest* released = request.pPtr;
    if (released != nullptr && _InterlockedDecrement(&released->m_uiRefCount) == 0)
        ((void(__fastcall*)(CombatPathingRequest*, int))released->__vftable[0])(released, 1);

    return queued;
}
}   // namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyFlee

// @f4 0x14114d240  game/ai/combat/CombatPath.h:272
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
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

// @f4 0x14114d2a0  game/ai/combat/CombatPath.h:272
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(uint8_t* self)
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

// @f4 0x14114d300  game/ai/combat/CombatPath.h:272
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(uint8_t* self)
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

// @f4 0x14114d360  game/ai/combat/CombatPath.h:272
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(uint8_t* self)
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

// @f4 0x14114d3f0  game/ai/combat/CombatBehaviorTreeNode.inl:357
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_SaveGame {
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
void CombatStaticBlackboard_SaveGame_CombatBehaviorContextFlee(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_SaveGame(void* unused, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    CombatStaticBlackboard_SaveGame_CombatBehaviorContextFlee(static_cast<char*>(apThread->Stack_pBuffer) + apThread->uiStackPosition, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_SaveGame

// @f4 0x14114d410  game/ai/combat/CombatBehaviorTreeNode.inl:357
// Reasoned: a growable byte buffer a save writes into.
struct CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Buffer
{
    void BGSSaveGameBuffer_ExpandBuffer(uint32_t capacity); // grows the buffer

    void WriteFloat(float value)
    {
        uint32_t newSize = size + 4;
        if (newSize > capacity)
            BGSSaveGameBuffer_ExpandBuffer(newSize);
        *reinterpret_cast<float*>(data + size) = value;
        size = newSize;
    }

    uint64_t unk00;
    uint8_t* data;     // 0x08
    uint32_t capacity; // 0x10
    uint32_t size;     // 0x14
};

// The current record (a float at 0x18).
struct CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Record
{
    void CombatStaticBlackboard_SaveGame_CombatBehaviorContextFlee(CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Buffer* buffer);
    void BGSWorldLocation_SaveGame(CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Buffer* buffer);

    uint8_t unk00[0x18];
    float   value; // 0x18
};

struct CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Records
{
    uint8_t* data;    // 0x00
    uint8_t  unk08[0x118];
    uint32_t current; // 0x120
};

// Reasoned: a save handler that does not use its own state: writes the current record, then its float.
struct CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Handler
{
    void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame(CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Records* records, CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Buffer* buffer);
};

void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Handler::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame(CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Records* records, CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Buffer* buffer)
{
    CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Record* record = reinterpret_cast<CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Record*>(records->data + records->current);
    record->CombatStaticBlackboard_SaveGame_CombatBehaviorContextFlee(buffer);
    record->BGSWorldLocation_SaveGame(buffer);
    buffer->WriteFloat(record->value);
}

// @f4 0x14114d480  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Per-node storage: the entry table base and the index of the selected entry.
struct CombatBehaviorNodeData {
    void* entries;          // +0x00
    char pad[0x118];
    uint32_t entryIndex;    // +0x120
};

extern "C" void CombatBehaviorEnableBlackboardFlag_SaveGame(void* entry, void* array);

// CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorEnableBlackboardFlag: CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>
// virtual function slot 6.  Appends the node's selected entry to the given array.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorEnableBlackboardFlag(void*, CombatBehaviorNodeData* node, void* array) {
    CombatBehaviorEnableBlackboardFlag_SaveGame(reinterpret_cast<char*>(node->entries) + node->entryIndex, array);
}

// @f4 0x14114d4a0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_SaveGame {
struct Context;
struct Arg;

void CombatBehaviorFaceAngle_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_SaveGame(Context* context, Blob* apThread, Arg* apSaveGameBuffer)
{
    CombatBehaviorFaceAngle_SaveGame(apThread->base + apThread->offset, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_SaveGame

// @f4 0x14114d4c0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_SaveGame {
struct SavedObject;
struct SaveBuffer
{
    void* vtable;
    uint8_t* bytes;
    uint32_t capacity;
    uint32_t size;
};
struct SavedPair
{
    SavedObject* first;
    SavedObject* second;
    float weight;
};
struct SaveContext
{
    const uint8_t* data;
    uint8_t contextState[0x118];
    uint32_t recordOffset;
};
struct RecordSerializer;

void CombatObjectT_Save_CombatObject(SaveBuffer* buffer, const SavedObject* object);
void BGSSaveGameBuffer_ExpandBuffer(SaveBuffer* buffer, uint32_t requiredCapacity);

inline void AppendFloat(SaveBuffer* buffer, float value)
{
    const uint32_t newSize = buffer->size + sizeof(value);
    if (newSize > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);

    *reinterpret_cast<float __unaligned*>(buffer->bytes + buffer->size) = value;
    buffer->size = newSize;
}

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_SaveGame(RecordSerializer*, const SaveContext* apThread, SaveBuffer* apSaveGameBuffer)
{
    const SavedPair* pair = reinterpret_cast<const SavedPair*>(apThread->data + apThread->recordOffset);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, pair->first);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, pair->second);
    AppendFloat(apSaveGameBuffer, pair->weight);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_SaveGame

// @f4 0x14114d530  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_SaveGame {
// src: reasoned layout from this function: the behavior stack (byte data; the frame offset at +0x120)
struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;          // 00
    uint8_t unk08[0x118];
    uint32_t uiStackPosition;         // 120
};

// src: reasoned layout from this function: the current frame (two values saved in turn)
struct FrameSaveEntry {
    void* first;    // 00
    void* second;   // 08
};

class FrameSaveStream;
void CombatObjectT_Save_CombatObject(FrameSaveStream* stream, void* first);    // saves the frame's first value
void CombatObjectT_Save_CombatObject(FrameSaveStream* stream, void* second);   // saves the frame's second value

// src: the function's name is not known. Saves the current frame's two values to the stream in its third argument.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_SaveGame(void* owner, CombatBehaviorThread* apThread, FrameSaveStream* apSaveGameBuffer)
{
    FrameSaveEntry* entry = reinterpret_cast<FrameSaveEntry*>(apThread->Stack_pBuffer + apThread->uiStackPosition);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, entry->first);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, entry->second);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_SaveGame

// @f4 0x14114d570  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_SaveGame {
// src: reasoned layout from this function: the behavior stack (byte data; the frame offset at +0x120)
struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;          // 00
    uint8_t unk08[0x118];
    uint32_t uiStackPosition;         // 120
};

// src: reasoned layout from this function: the current frame (two values saved in turn)
struct FrameSaveEntry {
    void* first;    // 00
    void* second;   // 08
};

class FrameSaveStream;
void CombatObjectT_Save_CombatObject(FrameSaveStream* stream, void* first);    // saves the frame's first value
void CombatObjectT_Save_CombatObject(FrameSaveStream* stream, void* second);   // saves the frame's second value

// src: the function's name is not known. Saves the current frame's two values to the stream in its third argument.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_SaveGame(void* owner, CombatBehaviorThread* apThread, FrameSaveStream* apSaveGameBuffer)
{
    FrameSaveEntry* entry = reinterpret_cast<FrameSaveEntry*>(apThread->Stack_pBuffer + apThread->uiStackPosition);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, entry->first);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, entry->second);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_SaveGame

// @f4 0x14114d5b0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_SaveGame {
struct Item;

void CombatObjectT_Save_CombatObject(Visitor* visitor, Item* item); // visits one item

// The five items of a record.
struct Record
{
    Item* items[5];
};

// A growable byte buffer with the current record's offset.
struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;          // 0x00
    uint8_t  unk08[0x118];
    uint32_t uiStackPosition;  // 0x120
};

struct Walker
{
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_SaveGame(CombatBehaviorThread* buffer, Visitor* visitor);
};

// Visits the five items of the buffer's current record.
void Walker::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_SaveGame(CombatBehaviorThread* apThread, Visitor* apSaveGameBuffer)
{
    Record* record = reinterpret_cast<Record*>(apThread->Stack_pBuffer + apThread->uiStackPosition);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, record->items[0]);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, record->items[1]);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, record->items[2]);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, record->items[3]);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, record->items[4]);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_SaveGame

// @f4 0x14114d610  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_SaveGame()
{
}

// @f4 0x14114d620  game/ai/combat/CombatBehaviorTreeNode.inl:59
void AITimer_SaveGame(void* apThis, void* apArg);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_SaveGame(void* apThis, char* apStack, void* apArg)
{
	char* pValue = *reinterpret_cast<char**>(apStack) + *reinterpret_cast<unsigned int*>(apStack + 0x120);
	AITimer_SaveGame(pValue, apArg);
	AITimer_SaveGame(pValue + 8, apArg);
}

// @f4 0x14114d660  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_SaveGame {
struct Context;
struct Arg;

void CombatBehaviorFollowPath_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_SaveGame(Context* context, Blob* apThread, Arg* apSaveGameBuffer)
{
    CombatBehaviorFollowPath_SaveGame(apThread->base + apThread->offset, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_SaveGame

// @f4 0x14114d680  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_SaveGame()
{
}

// @f4 0x14114d690  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_SaveGame {
struct Context;
struct Arg;

void CombatBehaviorTrackTarget_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_SaveGame(Context* context, Blob* apThread, Arg* apSaveGameBuffer)
{
    CombatBehaviorTrackTarget_SaveGame(apThread->base + apThread->offset, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_SaveGame

// @f4 0x14114d6b0  game/ai/combat/CombatPath.inl:175
namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyFlee {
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
void CombatPathRequest_SaveGame_CombatPathingGoalPolicyFlee(Holder* holder)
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
}   // namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyFlee

// @f4 0x14114d710  game/ai/combat/CombatPath.inl:196
namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFlee {
// Reference-counted object: vtable at +0x00, reference count at +0x08.
struct CombatPathingRequest {
    void** vtable;
    long uiRefCount;
};

// Holder of one counted reference, copied in and released at scope end.
struct ReferenceHolder {
    CombatPathingRequest* object;
};

// Local scope object built from the key argument.
struct ScopeObject {
    void** vtable;
    uint8_t unk_08[0x8];
};

void PathingStreamSaveGame_ctor(ScopeObject* scope, void* key);
void PathingStreamSaveGame_dtor(ScopeObject* scope);
void CombatPathingGoalPolicyRetreat_SaveGame(void* member, void* key);
int CombatPathingSearchPolicyStandard_SaveGame(void* member, void* key);

struct Owner {
    ReferenceHolder holder;      // +0x00
    uint8_t unk_08[0x18];        // +0x08
    uint8_t unk_20[0x10];        // +0x20
};

// Generic per-owner step: copies the held reference, calls the scope object's slot 12, then forwards.
int CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFlee(Owner* owner, void* apSaveGameBuffer)
{
    {
        ScopeObject scope;
        PathingStreamSaveGame_ctor(&scope, apSaveGameBuffer);

        ReferenceHolder copy;
        copy.object = owner->holder.object;
        if (copy.object != 0) {
            _InterlockedIncrement(&copy.object->uiRefCount);
        }

        reinterpret_cast<void (*)(ScopeObject*, ReferenceHolder*)>(scope.vtable[12])(&scope, &copy);

        CombatPathingRequest* held = copy.object;
        if (held != 0) {
            if (_InterlockedDecrement(&held->uiRefCount) == 0) {
                reinterpret_cast<void (*)(CombatPathingRequest*, int)>(held->vtable[0])(held, 1);
            }
        }

        PathingStreamSaveGame_dtor(&scope);
    }
    CombatPathingGoalPolicyRetreat_SaveGame(&owner->unk_08, apSaveGameBuffer);
    return CombatPathingSearchPolicyStandard_SaveGame(&owner->unk_20, apSaveGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFlee

// @f4 0x14114d7a0  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFlee(void* p, void* arg);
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

void CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathingGoalPolicyFlee(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFlee(self + 208, arg);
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

// @f4 0x14114d870  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatSharedPathT_CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFlee(void* p, void* arg);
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

void CombatPathT_SaveGame_CombatSharedPathT_CombatPathingGoalPolicyFlee(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFlee(self + 152, arg);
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

// @f4 0x14114d940  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFlee(void* p, void* arg);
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

void CombatPathT_SaveGame_CombatCoveredPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFlee(self + 120, arg);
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

// @f4 0x14114da10  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
struct SaveBuffer;
struct PathingManager;
struct MemoryManager;
struct PathingRequest;
struct PathingReference
{
    long references;
};

struct PathingStream;
struct PathingStreamDispatch
{
    const void* writeMethods[13];
    void (*writeReference)(PathingStream* stream, PathingReference* const& reference);
};

struct PathingStream
{
    const PathingStreamDispatch* dispatch;
    SaveBuffer* buffer;
};

struct PathingHandle
{
    void* object;
};

struct PathingRequest
{
    const void* dispatch;
    void* owner;
    uint32_t ownerHandle;
    uint32_t state;
    uint8_t requestState[0x40 - 0x18];
    PathingHandle handle;

    void CombatPathT_SaveGame_CombatPathingGoalPolicyFlee_CombatPathDestinationNone(SaveBuffer* buffer);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern PathingManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

void CombatPath_SaveGame(PathingRequest* request, SaveBuffer* buffer);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFlee(PathingHandle* handle, SaveBuffer* buffer);
PathingStream* PathingStreamSaveGame_ctor(PathingStream* stream, SaveBuffer* buffer);
void PathingStreamSaveGame_dtor(PathingStream* stream);
bool CombatPathManager_GetPath(PathingManager* manager, PathingRequest* request, PathingReference** reference);
void BSPathingSolution_dtor(PathingReference* reference);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void ReleaseReference(PathingReference* reference)
{
    if (reference && !_InterlockedDecrement(&reference->references))
    {
        BSPathingSolution_dtor(reference);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reference, false);
    }
}

void PathingRequest::CombatPathT_SaveGame_CombatPathingGoalPolicyFlee_CombatPathDestinationNone(SaveBuffer* apSaveGameBuffer)
{
    CombatPath_SaveGame(this, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFlee(&handle, apSaveGameBuffer);
    if (state == 8)
    {
        PathingStream stream;
        PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
        PathingReference* sppath = 0;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.dispatch->writeReference(&stream, sppath);
        ReleaseReference(sppath);
        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114dae0  game/ai/combat/combatpathingrequestgeneric.inl:62
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyFlee {
struct Object
{
    void* unk00;
};

void CombatPathingRequest_SaveGame(Object* self);
void CombatPathingGoalPolicyRetreat_SaveGame(void* self, void* arg);
void CombatPathingSearchPolicyStandard_SaveGame(void* self, void* arg);

void CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyFlee(Object* self, void* apSaveGameBuffer)
{
    CombatPathingRequest_SaveGame(self);
    CombatPathingGoalPolicyRetreat_SaveGame((char*)self + 0x168, apSaveGameBuffer);
    CombatPathingSearchPolicyStandard_SaveGame((char*)self + 0x180, apSaveGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyFlee

// @f4 0x14114db20  game/ai/combat/CombatBlackboard.inl:623
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextFlee {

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

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorContextFlee(Owner* owner, BGSSaveGameBuffer* apSaveGameBuffer)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee(owner);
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
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextFlee

// @f4 0x14114dbe0  game/ai/combat/CombatBlackboard.inl:479
namespace ns_CombatBlackboardMember_SaveObject_BSTTuple {
// src: RTTI (BSTTuple<TESObjectREFR*, AITimeStamp>)
struct BlackboardTuple
{
    void* m_ref;                         // 0x00
    float m_time;                        // 0x08
};

// src: reasoned name — appends a reference and its timestamp to the arrays.
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm(void* array, void* ref, int32_t unused) throw();
extern "C" int32_t AITimeStamp_SaveGame(float* time, void* array) throw();

int32_t CombatBlackboardMember_SaveObject_BSTTuple(void* self, void* apSaveGameBuffer, BlackboardTuple* apObject)
{
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, apObject->m_ref, 0);
    return AITimeStamp_SaveGame(&apObject->m_time, apSaveGameBuffer);
}
}   // namespace ns_CombatBlackboardMember_SaveObject_BSTTuple

// @f4 0x14114dc20  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel {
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

class CombatPathingGoalPolicyFlee {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};



template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x14114dc20
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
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
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel

// @f4 0x14114dd90  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard {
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

class CombatPathingGoalPolicyFlee {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};


template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x14114dd90
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >::Search()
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
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard

// @f4 0x14114e190  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 264, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114e1a0  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114e1b0  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 176, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114e1c0  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114e1d0  game/ai/combat/CombatPath.h:302
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatPathingGoalPolicyFlee()
{
}

// @f4 0x14114e1e0  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee()
{
}

// @f4 0x14114e1f0  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee()
{
}

// @f4 0x14114e200  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee()
{
}

// @f4 0x14114e210  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee()
{
}

// @f4 0x14114e220  game/ai/combat/combatpathingrequestgeneric.inl:30
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFlee {
// src: PDB 1.10.155

class CombatNavmeshSearch;
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct CombatPathingGoalPolicyFlee {
    uint64_t pSearch;
    NiPoint3 Location;
    float fMinDistance;
};

extern "C" bool CombatPathingRequest_SetupSearch(void* self, CombatNavmeshSearch* search);
extern "C" CombatPathingGoalPolicyFlee* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFlee(CombatNavmeshSearch* search);
extern "C" CombatPathingSearchPolicyStandard* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(CombatNavmeshSearch* search);

struct SetupReq {
    uint8_t unk00[0x168];
    CombatPathingGoalPolicyFlee goal;
    CombatPathingSearchPolicyStandard searchPol;

    bool SetupSearch(CombatNavmeshSearch* search);
};

bool SetupReq::SetupSearch(CombatNavmeshSearch* apSearch) {
    bool ok = CombatPathingRequest_SetupSearch(this, apSearch);
    if (ok) {
        CombatPathingGoalPolicyFlee* dstGoal = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFlee(apSearch);
        if (dstGoal) {
            *dstGoal = goal;
        }
        CombatPathingSearchPolicyStandard* dstSearch = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(apSearch);
        if (dstSearch) {
            *dstSearch = searchPol;
        }
    }
    return ok;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFlee

// @f4 0x14114e3b0  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFlee(void*, void*);

void* CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFlee(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114e3c0  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFlee(void*, void*);

void* CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFlee(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114e3d0  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFlee(void*, void*);

void* CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFlee(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114e3e0  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFlee(void*, void*);

void* CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFlee(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114e3f0  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel {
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
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel

// @f4 0x14114e440  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard {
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
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard

// @f4 0x14114e4a0  game/ai/combat/CombatBehaviorTreeNode.inl:181
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorContextFlee {
// src: PC_PDB_2019 0x14114e4a0
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee,
// bool (CombatBehaviorContextFlee::*)() const> > >::Update

// The game keeps the active behavior context holder in a thread-local pointer (its .tls offset is 0x8f0).
extern "C" __declspec(thread) void* CombatBehaviorController_pCurrentThread_global;

class CombatBehaviorThread;


// One entry of the context table: the low dword pair is unused here, the offset at +8 locates the context.
struct ContextEntry {
    uint64_t unk00;
    uint32_t offset;
    uint32_t unk0C;
};

// The context table: a base address the entry offsets are relative to, a flag word and the entry storage, which is
// either inline at +0x18 or a heap block whose pointer sits there.
struct ContextTable {
    uint8_t* base;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t flags;
    uint32_t unk14;
    union {
        ContextEntry* pHeap;
        ContextEntry inlineEntries[1];
    };
};

// The thread-local holder: the table pointer and the index of the context in use.
struct ContextHolder {
    uint8_t unk00[0x128];
    ContextTable* pTable;
    uint32_t index;
};

// The stored evaluation target of the expression.
template <class TContext, class TFunc>
class CombatBehaviorMemberFunc {
public:
    bool Evaluate(TContext* apContext) const { return (apContext->*pFunc)(); }

    TFunc pFunc;
};

// The expression wrapping the member function call.
template <class TMemberFunc>
class CombatBehaviorExpression {
public:
    template <class TContext>
    bool Evaluate(TContext* apContext) const { return m_MemberFunc.Evaluate(apContext); }

    TMemberFunc m_MemberFunc;
};

class CombatBehaviorThread {
public:
    void Ascend();

    uint8_t unk00[0x138];
    const CombatBehaviorTreeNode* pCurrentNode;   // 0x138
    const CombatBehaviorTreeNode* pPreviousNode;  // 0x140
    uint32_t eStatus;                             // 0x148
};


template <class TExpression>
class CombatBehaviorTreeNodeEvaluateFunction : public CombatBehaviorTreeNode {
public:
    virtual void Update(CombatBehaviorThread* apThread) const;

    TExpression Expression;
};

template <class TExpression>
void CombatBehaviorTreeNodeEvaluateFunction<TExpression>::Update(CombatBehaviorThread* apThread) const
{
    const CombatBehaviorTreeNode* pCurrentNode = apThread->pCurrentNode;
    ContextHolder* pHolder = static_cast<ContextHolder*>(CombatBehaviorController_pCurrentThread_global);
    uint32_t uiIndex = pHolder->index;
    ContextTable* pTable = pHolder->pTable;
    ContextEntry* pEntries = (pTable->flags & 0x80000000u) ? pTable->inlineEntries : pTable->pHeap;
    CombatBehaviorContextFlee* pContext = reinterpret_cast<CombatBehaviorContextFlee*>(pTable->base + pEntries[uiIndex].offset);
    if (!Expression.Evaluate(pContext))
        apThread->eStatus = 1;
    if (pCurrentNode == apThread->pCurrentNode)
        apThread->Ascend();
}

template class CombatBehaviorTreeNodeEvaluateFunction<
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee, bool (CombatBehaviorContextFlee::*)() const> > >;
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorContextFlee

// @f4 0x14114e530  game/ai/combat/CombatBehaviorTreeNode.inl:181
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatState {
uint64_t CombatBehaviorController_GetCurrentCombatState();
typedef uint64_t (*MemberCallback_24)(uint64_t);
uint64_t CombatBehaviorThread_Ascend(uint64_t);

uint64_t CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorFlee(uint64_t self, uint64_t apThread)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(apThread + 0x138);
    const uint64_t callResult281 = CombatBehaviorController_GetCurrentCombatState();
    const uint64_t callResult361 = (*reinterpret_cast<const MemberCallback_24*>(self + 0x28))(callResult281);
    if (!(static_cast<uint8_t>(callResult361) != 0)) {
        *reinterpret_cast<uint32_t*>(apThread + 0x148) = 1;
    }
    const uint64_t value531 = *reinterpret_cast<const uint64_t*>(apThread + 0x138);
    if (value151 != value531) {
        return callResult361;
    } else {
        const uint64_t callResult651 = CombatBehaviorThread_Ascend(apThread);
        return callResult651;
    }
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatState

// @f4 0x14114e590  game/ai/combat/CombatBehaviorTreeNode.inl:181
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorUnaryExpression_CombatState {
extern "C" void* CombatBehaviorController_GetCurrentCombatState(void* self);
extern "C" void CombatBehaviorThread_Ascend(void* self);

struct Cls {
    uint8_t unk00[0x138];
    void* f138;
    uint8_t unk140[0x8];
    uint32_t f148;
};

extern "C" void CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorUnaryExpression(Cls* self, Cls* apThread)
{
    void* saved = apThread->f138;
    void* result = CombatBehaviorController_GetCurrentCombatState(self);
    bool ok = reinterpret_cast<bool(__fastcall*)(void*)>(
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x28))(result);
    if (ok) {
        apThread->f148 = 1;
    }
    if (saved == apThread->f138) {
        CombatBehaviorThread_Ascend(apThread);
    }
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorUnaryExpression_CombatState

// @f4 0x14114e5f0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorEnableBlackboardFlag {
struct CombatBehaviorThread;

class CombatBehaviorNodeVariant;

// src: reasoned name. The behavior thread this OS thread is running, a thread
// local whose slot sits at 0x8f0.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Moves a behavior thread to the current node's parent node.
void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// Slot 5 of the node's vtable: the node is done, so the running behavior thread
// goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorEnableBlackboardFlag(CombatBehaviorNodeVariant* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorEnableBlackboardFlag

// @f4 0x14114e620  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFaceAngle_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_Update(BehaviorThread* apThread)
{
    CombatBehaviorFaceAngle_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_Update

// @f4 0x14114e630  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFleeBase_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_Update(BehaviorThread* apThread)
{
    CombatBehaviorFleeBase_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_Update

// @f4 0x14114e640  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFleeBase_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_Update(BehaviorThread* apThread)
{
    CombatBehaviorFleeBase_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_Update

// @f4 0x14114e650  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFleeBase_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_Update(BehaviorThread* apThread)
{
    CombatBehaviorFleeBase_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_Update

// @f4 0x14114e660  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFleeToCover_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_Update(BehaviorThread* apThread)
{
    CombatBehaviorFleeToCover_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_Update

// @f4 0x14114e670  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_Update {
struct CombatBehaviorThread;

class CombatBehaviorDecoratorNode;

// src: reasoned name. The behavior thread this OS thread is running, a thread
// local whose slot sits at 0x8f0.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Moves a behavior thread to the current node's parent node.
void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// Slot 5 of the node's vtable: the node is done, so the running behavior thread
// goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_Update(CombatBehaviorDecoratorNode* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_Update

// @f4 0x14114e6a0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorHide_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_Update(BehaviorThread* apThread)
{
    CombatBehaviorHide_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_Update

// @f4 0x14114e6b0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFollowPath_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_Update(BehaviorThread* apThread)
{
    CombatBehaviorFollowPath_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_Update

// @f4 0x14114e6c0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorPanic_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_Update(BehaviorThread* apThread)
{
    CombatBehaviorPanic_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_Update

// @f4 0x14114e6d0  game/ai/combat/CombatBehaviorTreeNode.inl:38
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_Update()
{
}

// @f4 0x14114e6e0  game/ai/combat/CombatBehaviorMisc.h:53
// Does nothing (an empty override or callback).
void CombatBehaviorTrackTarget_Update()
{
}

// @f4 0x14114e6f0  game/ai/combat/CombatBehaviorTreeNode.inl:271
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextFlee {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_Flee_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextFlee

// @f4 0x14114e720  game/ai/combat/CombatBehaviorTreeNode.inl:271
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextHide {
// src: RTTI CombatBehaviorTreeCreateContextNode<CombatBehaviorContextHide>, virtual slot 10:
// sets the thread's current context while the node is created, then puts the old one back.
extern __declspec(thread) void* CombatBehaviorController_pCurrentThread;
void* CombatBehaviorContextHide_Update(void* a_node);

struct CombatBehaviorTreeCreateContextNode_Hide
{
	void* CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextHide(void* a_context, void* a_node);
};

void* CombatBehaviorTreeCreateContextNode_Hide::CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextHide(void* apThread, void* apContext)
{
	void* old = CombatBehaviorController_pCurrentThread;
	CombatBehaviorController_pCurrentThread = apThread;
	void* result = CombatBehaviorContextHide_Update(apContext);
	CombatBehaviorController_pCurrentThread = old;
	return result;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextHide

// @f4 0x14114e770  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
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

void CombatPathT_UpdateDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114e7a0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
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

void CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114e7d0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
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

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114e800  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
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

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114e830  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_SettingT {

struct Object
{
    bool CombatBehaviorTreeConditionalNode_Validate_SettingT(const CombatBehaviorTreeNode* other) const;
};

// Whether the other object is in state 1.
bool Object::CombatBehaviorTreeConditionalNode_Validate_SettingT(const CombatBehaviorTreeNode* apNode) const
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_SettingT

// @f4 0x14114e840  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMemberFunc_Actor {

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMemberFunc_Actor(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMemberFunc_Actor(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMemberFunc_Actor

// @f4 0x14114e850  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextFlee {

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextFlee(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextFlee(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextFlee

// @f4 0x14114e860  game/ai/combat/CombatBehaviorTreeNode.inl:319
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_Validate {

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_Validate(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_Validate(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_Validate

// @f4 0x14114e870  game/ai/combat/CombatBehaviorTreeNode.inl:319
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_Validate {

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_Validate(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_Validate(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_Validate

// @f4 0x14114e880  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorEnableBlackboardFlag {
class CombatBehaviorEnableBlackboardFlag;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorEnableBlackboardFlag(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorBranch_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorEnableBlackboardFlag

// @f4 0x14114e890  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_Validate {
class CombatBehaviorFaceAngle;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_Validate

// @f4 0x14114e8a0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_Validate(void*, void* apNode)
{
    CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_Validate

// @f4 0x14114e8b0  game/ai/combat/CombatBehaviorTreeNode.h:89
class CombatBehaviorFleeThroughDoor;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeThroughDoor>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeThroughDoor>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}

// @f4 0x14114e8c0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_Validate {
class CombatBehaviorFleeToAlly;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToAlly>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToAlly>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_Validate

// @f4 0x14114e8d0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_Validate {
class CombatBehaviorFleeToCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToCover>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_Validate

// @f4 0x14114e8e0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_Validate {
class CombatBehaviorForceSuccess;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_Validate

// @f4 0x14114e8f0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_Validate {
class CombatBehaviorHide;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorHide>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorHide>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_Validate

// @f4 0x14114e900  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_Validate {
class CombatBehaviorMoveToReference;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_Validate

// @f4 0x14114e910  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_Validate {
class CombatBehaviorPanic;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPanic>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPanic>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_Validate

// @f4 0x14114e920  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_Validate {
class CombatBehaviorTrackTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_Validate

// @f4 0x142abda80  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlee {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlee();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlee() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlee);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlee

// @f4 0x142abdab0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorFlee()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abdac0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlee {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlee();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlee()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlee);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlee

// @f4 0x142abdad0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlee {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlee();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlee()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlee);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlee

// @f4 0x142abdae0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlee {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlee();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlee()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlee);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlee

// @f4 0x142abdaf0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorFlee {
extern float DEG_1_CombatBehaviorFlee;
extern float DEG_15_CombatBehaviorFlee;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorFlee()
{
    DEG_15_CombatBehaviorFlee = DEG_1_CombatBehaviorFlee * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorFlee

// @f4 0x142abdb10  bscore/bscoremath.h:56
namespace ns_init_DEG_180_CombatBehaviorFlee {
extern float DEG_1_CombatBehaviorFlee;
extern float DEG_180_CombatBehaviorFlee;

// Derives one global setting from another at startup.
void init_DEG_180_CombatBehaviorFlee()
{
    DEG_180_CombatBehaviorFlee = DEG_1_CombatBehaviorFlee * 180.0f;
}
}   // namespace ns_init_DEG_180_CombatBehaviorFlee

// @f4 0x142abdb30  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorFlee {
extern float DEG_TO_RAD_CombatBehaviorFlee;
extern float DEG_1_CombatBehaviorFlee;

void init_DEG_1_CombatBehaviorFlee()
{
    DEG_1_CombatBehaviorFlee = DEG_TO_RAD_CombatBehaviorFlee;
}
}   // namespace ns_init_DEG_1_CombatBehaviorFlee

// @f4 0x142abdb50  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorFlee[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorFlee()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorFlee, 0);
}

// @f4 0x142abdb60  game/ai/combat/CombatBehaviorFlee.cpp:115
namespace ns_init_FleeTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFlee {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeFlee FleeTree;
// vtable of CombatBehaviorTreeFlee (src: RTTI)
extern const void* const CombatBehaviorTreeFlee_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_FleeTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "Flee": dynamic initializer of the global CombatBehaviorTreeFlee
void InitCombatBehaviorTreeFlee()
{
    CombatBehaviorTree_ctor(&FleeTree, "Flee");
    FleeTree.vtable = CombatBehaviorTreeFlee_vftable;
    atexit_atonexit(atexit_FleeTree);
}
}   // namespace ns_init_FleeTree

// @f4 0x142abdba0  game/ai/combat/CombatBehaviorFlee.cpp:803
namespace ns_init_HideTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeHide {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeHide HideTree;
// vtable of CombatBehaviorTreeHide (src: RTTI)
extern const void* const CombatBehaviorTreeHide_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_HideTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "Hide": dynamic initializer of the global CombatBehaviorTreeHide
void InitCombatBehaviorTreeHide()
{
    CombatBehaviorTree_ctor(&HideTree, "Hide");
    HideTree.vtable = CombatBehaviorTreeHide_vftable;
    atexit_atonexit(atexit_HideTree);
}
}   // namespace ns_init_HideTree

// @f4 0x142abdbe0  game/ai/combat/CombatBehaviorFlee.cpp:67
namespace ns_init_HidingBlackboardFlag {
extern unsigned char HidingBlackboardFlag[];
void CombatBlackboardFlag_ctor(void*, const char*, int);
void atexit_atonexit(void (*)());
void atexit_HidingBlackboardFlag();

void init_HidingBlackboardFlag()
{
    CombatBlackboardFlag_ctor(HidingBlackboardFlag, "Hiding", 1);
    atexit_atonexit(atexit_HidingBlackboardFlag);
}
}   // namespace ns_init_HidingBlackboardFlag

// @f4 0x142abdc10  game/ai/combat/CombatBehaviorFlee.cpp:66
namespace ns_init_LastFleeDoorKey {
extern char str_LastFleeDoor;

extern KeyObject LastFleeDoorKey;
extern char CombatBlackboardKey_BSTTuple_TESObjectREFR_AITimeStamp_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_LastFleeDoorKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_LastFleeDoorKey() {
    CombatBlackboardMemberBase_ctor(&LastFleeDoorKey, &str_LastFleeDoor);
    LastFleeDoorKey.vtable = &CombatBlackboardKey_BSTTuple_TESObjectREFR_AITimeStamp_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &LastFleeDoorKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_LastFleeDoorKey);
}
}   // namespace ns_init_LastFleeDoorKey

// @f4 0x142abdc90  game/ai/combat/CombatBehaviorFlee.cpp:506
namespace ns_init_autoRegisterCombatPathingRequestFlee {

struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFlee(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFlee(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFlee(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingRequestFlee();

extern StaticSlot autoRegisterCombatPathingRequestFlee;
extern StaticSlot autoRegisterCombatPathingRequestFlee_at_8;
extern StaticSlot autoRegisterCombatPathingRequestFlee_at_10;
extern StaticSlot autoRegisterCombatPathingRequestFlee_at_18;
extern StaticSlot autoRegisterCombatPathingRequestFlee_at_20;
extern StaticSlot autoRegisterCombatPathingRequestFlee_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_51;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_52;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFlee_CombatPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFlee_CombatCoveredPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_53;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_54;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestFlee() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFlee(&autoRegisterCombatPathingRequestFlee, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFlee(&autoRegisterCombatPathingRequestFlee_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFlee(&autoRegisterCombatPathingRequestFlee_at_10);
    autoRegisterCombatPathingRequestFlee.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_51;
    autoRegisterCombatPathingRequestFlee_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_52;
    autoRegisterCombatPathingRequestFlee_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFlee_CombatPath;
    autoRegisterCombatPathingRequestFlee_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFlee_CombatCoveredPath;
    autoRegisterCombatPathingRequestFlee_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_53;
    autoRegisterCombatPathingRequestFlee_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_54;
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestFlee);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestFlee

// @f4 0x142abdd30  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorFlee {
extern float fHk2BSScaleSC_CombatBehaviorFlee;
extern float fBS2HkScaleSC_CombatBehaviorFlee;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorFlee()
{
    fBS2HkScaleSC_CombatBehaviorFlee = 1.0f / fHk2BSScaleSC_CombatBehaviorFlee;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorFlee

// @f4 0x142abdd50  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorFlee {
extern float DEG_15_CombatBehaviorFlee;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorFlee;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorFlee()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorFlee = DEG_15_CombatBehaviorFlee;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorFlee

// @f4 0x142abdd70  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorFlee {
extern float DEG_1_CombatBehaviorFlee;
extern float fSmallAngleS_CombatBehaviorFlee;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorFlee()
{
    fSmallAngleS_CombatBehaviorFlee = DEG_1_CombatBehaviorFlee;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorFlee

// @f4 0x142abdd90  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorFlee {
extern float DEG_1_CombatBehaviorFlee;
extern float fSmallAngleSpeedS_CombatBehaviorFlee;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorFlee()
{
    fSmallAngleSpeedS_CombatBehaviorFlee = DEG_1_CombatBehaviorFlee;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorFlee

// @f4 0x142abddb0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorFlee {
extern float fBS2HkScaleSC_CombatBehaviorFlee;
extern float vBS2HkScaleSC_CombatBehaviorFlee;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorFlee;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorFlee;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorFlee()
{
	vBS2HkScaleSC_CombatBehaviorFlee = fBS2HkScaleSC_CombatBehaviorFlee;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorFlee = fBS2HkScaleSC_CombatBehaviorFlee;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorFlee = fBS2HkScaleSC_CombatBehaviorFlee;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorFlee

// @f4 0x142abdde0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorFlee {
extern float fHk2BSScaleSC_CombatBehaviorFlee;
extern float vHk2BSScaleSC_CombatBehaviorFlee;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorFlee;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorFlee;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorFlee()
{
	vHk2BSScaleSC_CombatBehaviorFlee = fHk2BSScaleSC_CombatBehaviorFlee;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorFlee = fHk2BSScaleSC_CombatBehaviorFlee;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorFlee = fHk2BSScaleSC_CombatBehaviorFlee;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorFlee

// @f4 0x142bec3e0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlee {
struct RefCountedObject {
    void** vtable;
    long refCount;
};

struct RefSlot {
    RefCountedObject* object;
    uint64_t reserved;
};

typedef void (*ReleaseMethod)(RefCountedObject* self);

extern RefSlot BSTSingletonSDMBase_pinstanceS_Pathing;

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlee(void)
{
    int i = 0x1fffff;
    RefSlot* slot = &BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --slot;
        RefCountedObject* object = slot->object;
        if (object != NULL) {
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0) {
                ReleaseMethod release = ((ReleaseMethod*)object->vtable)[1];
                release(object);
            }
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlee

// @f4 0x142bec440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlee {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlee()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlee

// @f4 0x142bec450
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlee {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlee()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlee

// @f4 0x142bec460
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlee {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlee()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlee

// @f4 0x142bec470
namespace ns_atexit_FleeTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FleeTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_FleeTree() { CombatBehaviorTree_dtor(&FleeTree); }
}   // namespace ns_atexit_FleeTree

// @f4 0x142bec480
namespace ns_atexit_HideTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HideTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_HideTree() { CombatBehaviorTree_dtor(&HideTree); }
}   // namespace ns_atexit_HideTree

// @f4 0x142bec490
namespace ns_atexit_HidingBlackboardFlag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HidingBlackboardFlag;
void BSFixedString_dtor(void *object);

void atexit_HidingBlackboardFlag() { BSFixedString_dtor(&HidingBlackboardFlag); }
}   // namespace ns_atexit_HidingBlackboardFlag

// @f4 0x142bec4a0
namespace ns_atexit_LastFleeDoorKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LastFleeDoorKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_LastFleeDoorKey() { CombatBlackboardMemberBase_dtor(&LastFleeDoorKey); }
}   // namespace ns_atexit_LastFleeDoorKey

// @f4 0x142bec4b0
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IPathBuilderFactoryBase_vftable[];
extern unsigned char IBSTCreator_BSPathingRequest_vftable[];
extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* autoRegisterCombatPathingRequestFlee;
extern void* autoRegisterCombatPathingRequestFlee_at_8;
extern void* autoRegisterCombatPathingRequestFlee_at_10;
extern void* autoRegisterCombatPathingRequestFlee_at_18;
extern void* autoRegisterCombatPathingRequestFlee_at_20;
extern void* autoRegisterCombatPathingRequestFlee_at_28;

void* atexit_autoRegisterCombatPathingRequestFlee()
{
    autoRegisterCombatPathingRequestFlee_at_28 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingRequestFlee_at_20 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingRequestFlee_at_18 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingRequestFlee_at_10 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingRequestFlee_at_8 = IPathBuilderFactoryBase_vftable;
    autoRegisterCombatPathingRequestFlee = IBSTCreator_BSPathingRequest_vftable;
    return IBSTCreator_BSPathingRequest_vftable;
}

// @f4 0x142bec4f0
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextFlee {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_CombatBehaviorContextFlee;
void BSTArray_DestructItems_CombatStaticBlackboardMemberBase(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextFlee()
{
    if (BSTSingletonImplicit_instance_CombatBehaviorContextFlee.heap.data) {
        BSTArray_DestructItems_CombatStaticBlackboardMemberBase(&BSTSingletonImplicit_instance_CombatBehaviorContextFlee, 0, BSTSingletonImplicit_instance_CombatBehaviorContextFlee.base.size);
        BSTSingletonImplicit_instance_CombatBehaviorContextFlee.heap.Deallocate();
        BSTSingletonImplicit_instance_CombatBehaviorContextFlee.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextFlee.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextFlee.heap);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextFlee

// @f4 0x142bec550
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_SettingT {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_SettingT;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_SettingT() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_SettingT); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_SettingT

// @f4 0x142bec560
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_Actor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_Actor;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_Actor() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_Actor); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_Actor

// @f4 0x142bec570
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlee {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlee;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlee() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlee); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlee

// @f4 0x142bec580
namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextFlee {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextFlee;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextFlee() { BSFixedString_dtor(&CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextFlee); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextFlee

// @f4 0x142bec590
namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatState {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeEvaluateFunction_type_CombatState;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatState() { BSFixedString_dtor(&CombatBehaviorTreeNodeEvaluateFunction_type_CombatState); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatState

// @f4 0x142bec5a0
namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorUnaryExpression_CombatState {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorUnaryExpression_CombatState;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorUnaryExpression_CombatState() { BSFixedString_dtor(&CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorUnaryExpression_CombatState); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorUnaryExpression_CombatState

// @f4 0x142bec5b0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEnableBlackboardFlag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEnableBlackboardFlag;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEnableBlackboardFlag() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEnableBlackboardFlag); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEnableBlackboardFlag

// @f4 0x142bec5c0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFaceAngle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFaceAngle;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFaceAngle() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFaceAngle); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFaceAngle

// @f4 0x142bec5d0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee

// @f4 0x142bec5e0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeThroughDoor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeThroughDoor;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeThroughDoor() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeThroughDoor); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeThroughDoor

// @f4 0x142bec5f0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToAlly {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToAlly;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToAlly() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToAlly); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToAlly

// @f4 0x142bec600
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToCover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToCover;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToCover() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToCover); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToCover

// @f4 0x142bec610
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceSuccess {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceSuccess;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceSuccess() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceSuccess); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceSuccess

// @f4 0x142bec620
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorHide {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorHide() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorHide

// @f4 0x142bec630
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMoveToReference {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMoveToReference;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMoveToReference() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMoveToReference); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMoveToReference

// @f4 0x142bec640
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPanic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPanic() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPanic

// @f4 0x142bec650
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTrackTarget {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTrackTarget;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTrackTarget() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTrackTarget); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTrackTarget
