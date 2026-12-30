// Functions of Havok/behavior/behavior/classes/reflections/hkbExpressionConditionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1419b3380  Havok/behavior/behavior/classes/reflections/hkbExpressionConditionReflection.cpp:81
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hkbExpressionCondition_vftable[];

void finishLoadedObjecthkbExpressionCondition(uint64_t p)
{
    if (!(p == 0)) {
        *reinterpret_cast<uint64_t*>((p + 16) - 0x10) = reinterpret_cast<uintptr_t>(hkbExpressionCondition_vftable);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((p + 16));
    }
}

// @f4 0x1419b33b0  Havok/behavior/behavior/classes/reflections/hkbExpressionConditionReflection.cpp:87
namespace ns_cleanupLoadedObjecthkbExpressionCondition {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbExpressionCondition;

struct hkbExpressionCondition
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbExpressionCondition(hkbExpressionCondition* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbExpressionCondition

// @f4 0x1419b33c0  Havok/behavior/behavior/classes/reflections/hkbExpressionConditionReflection.cpp:91
namespace ns_getVtablehkbExpressionCondition {

class hkStringPtr {
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkbExpressionCondition {
public:
    hkbExpressionCondition()
        : m_expression(hkFinishLoadedObjectFlag())
    {
    }
    virtual ~hkbExpressionCondition() {}
    char pad[8];
    hkStringPtr m_expression;
};

void* getVtablehkbExpressionCondition()
{
    hkbExpressionCondition u;
    return *(void**)&u;
}
}   // namespace ns_getVtablehkbExpressionCondition

// @f4 0x142ae4750  Havok/behavior/behavior/classes/reflections/hkbExpressionConditionReflection.cpp:71
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbExpressionConditionClass;
extern const hkClass hkbConditionClass;
extern hkClassMember const hkbExpressionCondition_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbExpressionCondition"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbExpressionCondition()
{
    hkClass_ctor(&hkbExpressionConditionClass, "hkbExpressionCondition", &hkbConditionClass, 0x20, 0, 0,
                  0, 0, hkbExpressionCondition_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142ae47c0  Havok/behavior/behavior/classes/reflections/hkbExpressionConditionReflection.cpp:113
namespace ns_init_hkbExpressionConditionTypeInfo {
struct TypeInfo
{
    const char* name;           // 0xbf0
    const char* nameInverted;   // 0xbf8
    void* construct;            // 0xc00
    void* destruct;             // 0xc08
    void* parent;               // 0xc10
    size_t size;                // 0xc18
};

extern TypeInfo hkbExpressionConditionTypeInfo;

void* getVtablehkbExpressionCondition();
void finishLoadedObjecthkbExpressionCondition();
void cleanupLoadedObjecthkbExpressionCondition();

void init_hkbExpressionConditionTypeInfo()
{
    void* parent = getVtablehkbExpressionCondition();
    hkbExpressionConditionTypeInfo.name = "hkbExpressionCondition";
    hkbExpressionConditionTypeInfo.nameInverted = "!hkbExpressionCondition";
    hkbExpressionConditionTypeInfo.construct = finishLoadedObjecthkbExpressionCondition;
    hkbExpressionConditionTypeInfo.destruct = cleanupLoadedObjecthkbExpressionCondition;
    hkbExpressionConditionTypeInfo.parent = parent;
    hkbExpressionConditionTypeInfo.size = 0x20;
}
}   // namespace ns_init_hkbExpressionConditionTypeInfo
