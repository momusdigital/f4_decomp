// Functions of Havok/common/geometryutilities/classes/reflections/hkMeshBodyReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142aeaee0  Havok/common/geometryutilities/classes/reflections/hkMeshBodyReflection.cpp:66
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkMeshBodyClass;
extern const hkClass hkReferencedObjectClass_2;
extern hkClassEnum const hkMeshBodyEnums[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkMeshBody"); named like the bound hkClassInit_ siblings
void hkClassInit_hkMeshBody()
{
    hkClass_ctor(&hkMeshBodyClass, "hkMeshBody", &hkReferencedObjectClass_2, 0x10, 0, 0, hkMeshBodyEnums, 1, 0, 0, 0, 0, 0, 0);
}
