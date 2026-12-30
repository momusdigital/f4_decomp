// Functions of Havok/behavior/behavior/classes/reflections/hkbGeneratorSyncInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x141de6040  Havok/behavior/behavior/classes/reflections/hkbGeneratorSyncInfoReflection.cpp:69
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbGeneratorSyncInfoSyncPoint() {
}

// @f4 0x141de6050  Havok/behavior/behavior/classes/reflections/hkbGeneratorSyncInfoReflection.cpp:115
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbGeneratorSyncInfoActiveInterval() {
}

// @f4 0x141de6060  Havok/behavior/behavior/classes/reflections/hkbGeneratorSyncInfoReflection.cpp:121
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbGeneratorSyncInfoActiveInterval() {
}

// @f4 0x141de6070  Havok/behavior/behavior/classes/reflections/hkbGeneratorSyncInfoReflection.cpp:175
void hkbGeneratorSyncInfo_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbGeneratorSyncInfo(void* object)
{
    if (object != 0)
        hkbGeneratorSyncInfo_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141de6090  Havok/behavior/behavior/classes/reflections/hkbGeneratorSyncInfoReflection.cpp:181
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbGeneratorSyncInfo() {
}

// @f4 0x141de60a0  Havok/behavior/behavior/classes/reflections/hkbGeneratorSyncInfoReflection.cpp:229
void hkbReferencedGeneratorSyncInfo_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbReferencedGeneratorSyncInfo(void* object)
{
    if (object != 0)
        hkbReferencedGeneratorSyncInfo_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141de60c0  Havok/behavior/behavior/classes/reflections/hkbGeneratorSyncInfoReflection.cpp:235
namespace ns_cleanupLoadedObjecthkbReferencedGeneratorSyncInfo {
struct hkbReferencedGeneratorSyncInfo;

struct hkbReferencedGeneratorSyncInfo
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbReferencedGeneratorSyncInfo(hkbReferencedGeneratorSyncInfo* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbReferencedGeneratorSyncInfo

// @f4 0x141de60d0  Havok/behavior/behavior/classes/reflections/hkbGeneratorSyncInfoReflection.cpp:239
namespace ns_getVtablehkbReferencedGeneratorSyncInfo {
// src: REASONED 0x141de60d0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbReferencedGeneratorSyncInfo
{
public:
	hkbReferencedGeneratorSyncInfo(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0xb8];
};

void* getVtablehkbReferencedGeneratorSyncInfo()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbReferencedGeneratorSyncInfo u(flag);
	return *(void**)(&u);
}
}   // namespace ns_getVtablehkbReferencedGeneratorSyncInfo

// @f4 0x142afe850  Havok/behavior/behavior/classes/reflections/hkbGeneratorSyncInfoReflection.cpp:105
extern unsigned char hkbGeneratorSyncInfo_ActiveIntervalClass_Members[];
extern unsigned char hkbGeneratorSyncInfoActiveIntervalClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbGeneratorSyncInfoActiveIntervalClass()
{
    hkClass_ctor(hkbGeneratorSyncInfoActiveIntervalClass, "hkbGeneratorSyncInfoActiveInterval", 0, 20, 0, 0, 0, 0, hkbGeneratorSyncInfo_ActiveIntervalClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142afe8b0  Havok/behavior/behavior/classes/reflections/hkbGeneratorSyncInfoReflection.cpp:165
extern unsigned char hkbGeneratorSyncInfoClass_Members[];
extern unsigned char hkbGeneratorSyncInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbGeneratorSyncInfoClass()
{
    hkClass_ctor(hkbGeneratorSyncInfoClass, "hkbGeneratorSyncInfo", 0, 168, 0, 0, 0, 0, hkbGeneratorSyncInfoClass_Members, 10, 0, 0, 0, 1);
}

// @f4 0x142afe920  Havok/behavior/behavior/classes/reflections/hkbGeneratorSyncInfoReflection.cpp:59
extern const char hkbGeneratorSyncInfo_SyncPointClass_Members[];
extern unsigned char hkbGeneratorSyncInfoSyncPointClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hkbGeneratorSyncInfoSyncPointClass()
{
    hkClass_ctor(hkbGeneratorSyncInfoSyncPointClass, "hkbGeneratorSyncInfoSyncPoint", 0, 8, 0, 0, 0, 0, hkbGeneratorSyncInfo_SyncPointClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142afe980  Havok/behavior/behavior/classes/reflections/hkbGeneratorSyncInfoReflection.cpp:219
class hkClassMember;

class hkClass
{
public:
    void hkClass_ctor(const char* name, const hkClass* parent, int objectSize, const void* interfaces,
                       int interfaceCount, const void* enums, int enumCount, const hkClassMember* members,
                       int memberCount, const void* defaults, const void* attributes, uint32_t flags,
                       uint32_t version);
};

extern hkClass hkbReferencedGeneratorSyncInfoClass;
extern hkClass hkReferencedObjectClass_2;
extern const hkClassMember hkbReferencedGeneratorSyncInfoClass_Members[];

// Static initializer: builds the reflection class for hkbReferencedGeneratorSyncInfo.
void init_hkbReferencedGeneratorSyncInfoClass()
{
    hkbReferencedGeneratorSyncInfoClass.hkClass_ctor("hkbReferencedGeneratorSyncInfo", &hkReferencedObjectClass_2, 0xb8, 0, 0, 0, 0,
                                hkbReferencedGeneratorSyncInfoClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142afe9f0  Havok/behavior/behavior/classes/reflections/hkbGeneratorSyncInfoReflection.cpp:261
extern const char* hkbReferencedGeneratorSyncInfoTypeInfo;
extern const char* hkbReferencedGeneratorSyncInfoTypeInfo_m_scopedName;
extern void* hkbReferencedGeneratorSyncInfoTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbReferencedGeneratorSyncInfoTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbReferencedGeneratorSyncInfoTypeInfo_m_vtable;
extern unsigned __int64 hkbReferencedGeneratorSyncInfoTypeInfo_m_size;
void* getVtablehkbReferencedGeneratorSyncInfo();
void finishLoadedObjecthkbReferencedGeneratorSyncInfo(void* apObject);
void cleanupLoadedObjecthkbReferencedGeneratorSyncInfo(void* apObject);

void init_hkbReferencedGeneratorSyncInfoTypeInfo()
{
	void* pType = getVtablehkbReferencedGeneratorSyncInfo();
	hkbReferencedGeneratorSyncInfoTypeInfo = "hkbReferencedGeneratorSyncInfo";
	hkbReferencedGeneratorSyncInfoTypeInfo_m_scopedName = "!hkbReferencedGeneratorSyncInfo";
	hkbReferencedGeneratorSyncInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbReferencedGeneratorSyncInfo;
	hkbReferencedGeneratorSyncInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbReferencedGeneratorSyncInfo;
	hkbReferencedGeneratorSyncInfoTypeInfo_m_vtable = pType;
	hkbReferencedGeneratorSyncInfoTypeInfo_m_size = 0xb8;
}
