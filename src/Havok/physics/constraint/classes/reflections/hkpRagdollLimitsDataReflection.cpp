// Functions of Havok/physics/constraint/classes/reflections/hkpRagdollLimitsDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141df2f90  Havok/physics/constraint/classes/reflections/hkpRagdollLimitsDataReflection.cpp:88
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpRagdollLimitsDataAtoms() {
}

// @f4 0x141df2fa0  Havok/physics/constraint/classes/reflections/hkpRagdollLimitsDataReflection.cpp:94
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpRagdollLimitsDataAtoms() {
}

// @f4 0x141df2fb0  Havok/physics/constraint/classes/reflections/hkpRagdollLimitsDataReflection.cpp:142
extern uint8_t hkpRagdollLimitsData_vftable[];
extern void hkpRagdollLimitsData_setConeLimitStabilization(uint64_t, uint8_t);
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpRagdollLimitsData(uint64_t *p,int finishing)
{
  if (p != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *p = reinterpret_cast<uint64_t>(hkpRagdollLimitsData_vftable);
    if ((finishing != 0) && (*(char *)((int64_t)p + 0xb6) != '\0')) {
      hkpRagdollLimitsData_setConeLimitStabilization((uint64_t)(p), (uint8_t)(1));
    }
  }
  return;
}

// @f4 0x141df3000  Havok/physics/constraint/classes/reflections/hkpRagdollLimitsDataReflection.cpp:148
namespace ns_cleanupLoadedObjecthkpRagdollLimitsData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkpRagdollLimitsData;

struct hkpRagdollLimitsData
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpRagdollLimitsData(hkpRagdollLimitsData* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpRagdollLimitsData

// @f4 0x141df3010  Havok/physics/constraint/classes/reflections/hkpRagdollLimitsDataReflection.cpp:152
namespace ns_getVtablehkpRagdollLimitsData {

class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Unk00();
};

class hkpRagdollLimitsData : public hkpConstraintData
{
public:
    hkpRagdollLimitsData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    uint8_t m_pad[0xe8];  // 0x08
};

void* getVtablehkpRagdollLimitsData()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkpRagdollLimitsData u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtablehkpRagdollLimitsData

// @f4 0x142b09260  Havok/physics/constraint/classes/reflections/hkpRagdollLimitsDataReflection.cpp:78
extern char hkpRagdollLimitsDataAtomsClass[];
extern char str_hkpRagdollLimitsDataAtoms[];
extern char hkpRagdollLimitsDataAtomsEnums[];
extern char hkpRagdollLimitsData_AtomsClass_Members[];
void hkClass_ctor(void*, void*, unsigned int, unsigned int, unsigned __int64, unsigned int, void*, unsigned int, void*, unsigned int, unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void init_hkpRagdollLimitsDataAtomsClass()
{
	hkClass_ctor(hkpRagdollLimitsDataAtomsClass, str_hkpRagdollLimitsDataAtoms, 0, 0xd0, 0, 0, hkpRagdollLimitsDataAtomsEnums, 1, hkpRagdollLimitsData_AtomsClass_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142b092d0  Havok/physics/constraint/classes/reflections/hkpRagdollLimitsDataReflection.cpp:132
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkpRagdollLimitsDataClass;
extern const hkClass hkpConstraintDataClass;
extern const hkClassMember hkpRagdollLimitsDataClass_Members;

hkClass* hkClass_ctor(hkClass* descriptor, const char* name, const hkClass* parent,
                       int32_t objectSize, const hkClass* const* interfaces,
                       int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
                       const hkClassMember* members, int32_t memberCount, const void* defaults,
                       const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkpRagdollLimitsDataClass()
{
    hkClass_ctor(&hkpRagdollLimitsDataClass, "hkpRagdollLimitsData", &hkpConstraintDataClass,
                  0xf0, 0, 0, 0, 0, &hkpRagdollLimitsDataClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b09340  Havok/physics/constraint/classes/reflections/hkpRagdollLimitsDataReflection.cpp:174
namespace ns_init_hkpRagdollLimitsDataTypeInfo {
void finishLoadedObjecthkpRagdollLimitsData(void* object);
void cleanupLoadedObjecthkpRagdollLimitsData(void* object);
void* getVtablehkpRagdollLimitsData();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hkpRagdollLimitsDataTypeInfo;

// Registers the Havok type info for hkpRagdollLimitsData (src: STRING "hkpRagdollLimitsData").
void init_hkpRagdollLimitsDataTypeInfo()
{
    void* classInfo = getVtablehkpRagdollLimitsData();
    hkpRagdollLimitsDataTypeInfo.name = "hkpRagdollLimitsData";
    hkpRagdollLimitsDataTypeInfo.scopedName = "!hkpRagdollLimitsData";
    hkpRagdollLimitsDataTypeInfo.finishLoaded = finishLoadedObjecthkpRagdollLimitsData;
    hkpRagdollLimitsDataTypeInfo.cleanupLoaded = cleanupLoadedObjecthkpRagdollLimitsData;
    hkpRagdollLimitsDataTypeInfo.classInfo = classInfo;
    hkpRagdollLimitsDataTypeInfo.size = 0xf0;
}
}   // namespace ns_init_hkpRagdollLimitsDataTypeInfo
