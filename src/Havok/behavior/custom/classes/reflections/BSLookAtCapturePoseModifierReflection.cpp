// Functions of Havok/behavior/custom/classes/reflections/BSLookAtCapturePoseModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1800  Havok/behavior/custom/classes/reflections/BSLookAtCapturePoseModifierReflection.cpp:113
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSLookAtCapturePoseModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSLookAtCapturePoseModifier(void* apThis)
{
	if (apThis)
		BSLookAtCapturePoseModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df1820  Havok/behavior/custom/classes/reflections/BSLookAtCapturePoseModifierReflection.cpp:119
namespace ns_cleanupLoadedObjectBSLookAtCapturePoseModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSLookAtCapturePoseModifier;

struct BSLookAtCapturePoseModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSLookAtCapturePoseModifier(BSLookAtCapturePoseModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSLookAtCapturePoseModifier

// @f4 0x141df1830  Havok/behavior/custom/classes/reflections/BSLookAtCapturePoseModifierReflection.cpp:123
namespace ns_getVtableBSLookAtCapturePoseModifier {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x58];
};

void BSLookAtCapturePoseModifier_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSLookAtCapturePoseModifier()
{
    Result u;
    BSLookAtCapturePoseModifier_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtableBSLookAtCapturePoseModifier

// @f4 0x142b078c0  Havok/behavior/custom/classes/reflections/BSLookAtCapturePoseModifierReflection.cpp:103
class hkClass;
class hkClassMember;

extern hkClass BSLookAtCapturePoseModifierClass;                 // BSLookAtCapturePoseModifier's class
extern hkClass hkbModifierClass;                 // its parent class
extern const hkClassMember BSLookAtCapturePoseModifier_Members[];   // its declared members
extern const uint8_t BSLookAtCapturePoseModifier_Default[];         // its default values
// hkClass constructor
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const void* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, uint32_t describedVersion);

// src: STRING "BSLookAtCapturePoseModifier" (dynamic initializer of the class's reflection data)
void InitBSLookAtCapturePoseModifierClass()
{
    hkClass_ctor(&BSLookAtCapturePoseModifierClass, "BSLookAtCapturePoseModifier", &hkbModifierClass, 0x60, nullptr, 0, nullptr, 0,
                  BSLookAtCapturePoseModifier_Members, 3, BSLookAtCapturePoseModifier_Default, nullptr, 0, 0);
}

// @f4 0x142b07930  Havok/behavior/custom/classes/reflections/BSLookAtCapturePoseModifierReflection.cpp:145
extern const char* BSLookAtCapturePoseModifierTypeInfo;
extern const char* BSLookAtCapturePoseModifierTypeInfo_m_scopedName;
extern void* BSLookAtCapturePoseModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* BSLookAtCapturePoseModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* BSLookAtCapturePoseModifierTypeInfo_m_vtable;
extern unsigned __int64 BSLookAtCapturePoseModifierTypeInfo_m_size;
void* getVtableBSLookAtCapturePoseModifier();
void finishLoadedObjectBSLookAtCapturePoseModifier(void* apObject);
void cleanupLoadedObjectBSLookAtCapturePoseModifier(void* apObject);

void init_BSLookAtCapturePoseModifierTypeInfo()
{
	void* pType = getVtableBSLookAtCapturePoseModifier();
	BSLookAtCapturePoseModifierTypeInfo = "BSLookAtCapturePoseModifier";
	BSLookAtCapturePoseModifierTypeInfo_m_scopedName = "!BSLookAtCapturePoseModifier";
	BSLookAtCapturePoseModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSLookAtCapturePoseModifier;
	BSLookAtCapturePoseModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSLookAtCapturePoseModifier;
	BSLookAtCapturePoseModifierTypeInfo_m_vtable = pType;
	BSLookAtCapturePoseModifierTypeInfo_m_size = 0x60;
}
