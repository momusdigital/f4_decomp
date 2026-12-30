// Functions of Havok/physics/physics/classes/reflections/hknpBreakableConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141e03cd0  Havok/physics/physics/classes/reflections/hknpBreakableConstraintDataReflection.cpp:67
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpBreakableConstraintData_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthknpBreakableConstraintData(void* apThis)
{
	if (apThis)
		hknpBreakableConstraintData_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141e03cf0  Havok/physics/physics/classes/reflections/hknpBreakableConstraintDataReflection.cpp:73
namespace ns_cleanupLoadedObjecthknpBreakableConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpBreakableConstraintData;

struct hknpBreakableConstraintData
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpBreakableConstraintData(hknpBreakableConstraintData* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpBreakableConstraintData

// @f4 0x141e03d00  Havok/physics/physics/classes/reflections/hknpBreakableConstraintDataReflection.cpp:77
namespace ns_getVtablehknpBreakableConstraintData {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x28];
};

void hknpBreakableConstraintData_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpBreakableConstraintData()
{
    Result u;
    hknpBreakableConstraintData_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtablehknpBreakableConstraintData

// @f4 0x142b0f900  Havok/physics/physics/classes/reflections/hknpBreakableConstraintDataReflection.cpp:57
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hknpBreakableConstraintData_Members[];
extern unsigned char hkpWrappedConstraintDataClass[];
extern unsigned char hknpBreakableConstraintDataClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hknpBreakableConstraintDataClass()
{
    hkClass_ctor(hknpBreakableConstraintDataClass, "hknpBreakableConstraintData", hkpWrappedConstraintDataClass, 40,
                  0, 0, 0, 0, hknpBreakableConstraintData_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b0f970  Havok/physics/physics/classes/reflections/hknpBreakableConstraintDataReflection.cpp:99
extern uint64_t hknpBreakableConstraintDataTypeInfo_m_size;
extern const char* hknpBreakableConstraintDataTypeInfo;
extern void* hknpBreakableConstraintDataTypeInfo_m_vtable;
extern const char* hknpBreakableConstraintDataTypeInfo_m_scopedName;
extern void (*hknpBreakableConstraintDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpBreakableConstraintDataTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehknpBreakableConstraintData();
void finishLoadedObjecthknpBreakableConstraintData();
void cleanupLoadedObjecthknpBreakableConstraintData();

// Fills a global class descriptor record.
void init_hknpBreakableConstraintDataTypeInfo()
{
    void* parent = getVtablehknpBreakableConstraintData();
    hknpBreakableConstraintDataTypeInfo_m_size = 0x28;
    hknpBreakableConstraintDataTypeInfo = "hknpBreakableConstraintData";
    hknpBreakableConstraintDataTypeInfo_m_scopedName = "!hknpBreakableConstraintData";
    hknpBreakableConstraintDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpBreakableConstraintData;
    hknpBreakableConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpBreakableConstraintData;
    hknpBreakableConstraintDataTypeInfo_m_vtable = parent;
}
