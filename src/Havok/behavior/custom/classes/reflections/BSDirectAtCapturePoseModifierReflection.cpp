// Functions of Havok/behavior/custom/classes/reflections/BSDirectAtCapturePoseModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "shared/hkTypeInfo.h"

// @f4 0x141df1080  Havok/behavior/custom/classes/reflections/BSDirectAtCapturePoseModifierReflection.cpp:106
namespace ns_BSDirectAtCapturePoseModifier_staticClass {
extern char BSDirectAtCapturePoseModifierClass;

class BGSProcedureRangeExecState
{
public:
    const void* BSDirectAtCapturePoseModifier_staticClass() const;
};

const void* BGSProcedureRangeExecState::BSDirectAtCapturePoseModifier_staticClass() const
{
    return &BSDirectAtCapturePoseModifierClass;
}
}   // namespace ns_BSDirectAtCapturePoseModifier_staticClass

// @f4 0x141df1090  Havok/behavior/custom/classes/reflections/BSDirectAtCapturePoseModifierReflection.cpp:113
void BSDirectAtCapturePoseModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSDirectAtCapturePoseModifier(void* apThis)
{
	if (apThis)
		BSDirectAtCapturePoseModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df10b0  Havok/behavior/custom/classes/reflections/BSDirectAtCapturePoseModifierReflection.cpp:119
namespace ns_cleanupLoadedObjectBSDirectAtCapturePoseModifier {
struct BSDirectAtCapturePoseModifier
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjectBSDirectAtCapturePoseModifier();
};

// Calls virtual function 0 with 0.
void BSDirectAtCapturePoseModifier::cleanupLoadedObjectBSDirectAtCapturePoseModifier()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjectBSDirectAtCapturePoseModifier

// @f4 0x141df10c0  Havok/behavior/custom/classes/reflections/BSDirectAtCapturePoseModifierReflection.cpp:123
namespace ns_getVtableBSDirectAtCapturePoseModifier {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x58];
};

void BSDirectAtCapturePoseModifier_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSDirectAtCapturePoseModifier()
{
    Result u;
    BSDirectAtCapturePoseModifier_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtableBSDirectAtCapturePoseModifier

// @f4 0x142b06bf0  Havok/behavior/custom/classes/reflections/BSDirectAtCapturePoseModifierReflection.cpp:103
// Registers the BSDirectAtCapturePoseModifier type with the pose-modifier registry.
extern "C" {
extern char BSDirectAtCapturePoseModifierClass[];
extern char hkbModifierClass[];
extern char BSDirectAtCapturePoseModifier_Members[];
extern char BSDirectAtCapturePoseModifier_Default[];
void hkClass_ctor(void*, const char*, void*, int,
                   void*, int, void*, int, void*, int, void*, void*, int, int);
}

void init_BSDirectAtCapturePoseModifierClass()
{
    hkClass_ctor(BSDirectAtCapturePoseModifierClass, "BSDirectAtCapturePoseModifier", hkbModifierClass, 0x60,
                  nullptr, 0, nullptr, 0, BSDirectAtCapturePoseModifier_Members, 3, BSDirectAtCapturePoseModifier_Default, nullptr, 0, 0);
}

// @f4 0x142b06c60  Havok/behavior/custom/classes/reflections/BSDirectAtCapturePoseModifierReflection.cpp:145
// init_BSDirectAtCapturePoseModifierTypeInfo: static initialiser of the BSDirectAtCapturePoseModifier type info: records the
// type name, the scoped name, the finish/clean-up callbacks, the vtable and the object size.


const void* getVtableBSDirectAtCapturePoseModifier();
void finishLoadedObjectBSDirectAtCapturePoseModifier(void* a_object, int a_finishing);
void cleanupLoadedObjectBSDirectAtCapturePoseModifier(void* a_object);

extern hkTypeInfo BSDirectAtCapturePoseModifierTypeInfo;

void init_BSDirectAtCapturePoseModifierTypeInfo()
{
    const void* vtable = getVtableBSDirectAtCapturePoseModifier();
    BSDirectAtCapturePoseModifierTypeInfo.typeName = "BSDirectAtCapturePoseModifier";
    BSDirectAtCapturePoseModifierTypeInfo.scopedName = "!BSDirectAtCapturePoseModifier";
    BSDirectAtCapturePoseModifierTypeInfo.finishLoadedObject = finishLoadedObjectBSDirectAtCapturePoseModifier;
    BSDirectAtCapturePoseModifierTypeInfo.cleanupLoadedObject = cleanupLoadedObjectBSDirectAtCapturePoseModifier;
    BSDirectAtCapturePoseModifierTypeInfo.vtable = vtable;
    BSDirectAtCapturePoseModifierTypeInfo.size = 0x60;
}
