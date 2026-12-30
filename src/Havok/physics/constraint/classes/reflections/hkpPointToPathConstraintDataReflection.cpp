// Functions of Havok/physics/constraint/classes/reflections/hkpPointToPathConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "types/hkpConstraintData.h"
#include "types/hkpBridgeConstraintAtom.h"

// @f4 0x141de0e80  Havok/physics/constraint/classes/reflections/hkpPointToPathConstraintDataReflection.cpp:93
namespace ns_finishLoadedObjecthkpPointToPathConstraintData {
struct ConstructedObject;

extern void* hkpPointToPathConstraintData_vftable[];

struct ConstraintPart
{
    uint64_t unk00;
    uint64_t unk08;
    void* target;
};

struct ConstraintData
{
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ConstraintPart part;
};
void hkpConstraintData_ctor(ConstructedObject*);
void hkpBridgeConstraintAtom_init(ConstraintPart* part, void* target);

void finishLoadedObjecthkpPointToPathConstraintData(ConstraintData* p, int finishing)
{
    if (p == 0)
        return;
    hkpConstraintData_ctor((ConstructedObject*)p);
    p->vtable = hkpPointToPathConstraintData_vftable;
    ConstraintPart* part = &p->part;
    if (finishing != 0)
        hkpBridgeConstraintAtom_init(part, part->target);
}
}   // namespace ns_finishLoadedObjecthkpPointToPathConstraintData

// @f4 0x141de0ed0  Havok/physics/constraint/classes/reflections/hkpPointToPathConstraintDataReflection.cpp:99
namespace ns_cleanupLoadedObjecthkpPointToPathConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkpPointToPathConstraintData;

struct hkpPointToPathConstraintData
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpPointToPathConstraintData(hkpPointToPathConstraintData* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpPointToPathConstraintData

// @f4 0x141de0ee0  Havok/physics/constraint/classes/reflections/hkpPointToPathConstraintDataReflection.cpp:103
namespace ns_getVtablehkpPointToPathConstraintData {
// src: PC_PDB_2019 0x141de0ee0


// The constraint data base; its constructor is external.
class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A wheel constraint's data block, 0xd8 bytes.
class hkpPointToPathConstraintData : public hkpConstraintData
{
public:
    hkpPointToPathConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xc8];
};

// src: PC_PDB_2019 0x141de0ee0
const void* getVtablehkpPointToPathConstraintData()
{
    hkpPointToPathConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkpPointToPathConstraintData

// @f4 0x141de0f20  Havok/physics/constraint/atom/bridge/hkpBridgeConstraintAtom.h:76
namespace ns_hkpBridgeAtoms_ctor {
struct hkpBridgeAtoms;

struct hkpBridgeAtoms
{
    uint8_t pad0[0x10];
    hkpConstraintData* m_bridgeAtom_m_constraintData; // +0x10
};

void hkpBridgeConstraintAtom_init(hkpBridgeAtoms*, void*);

void* hkpBridgeAtoms_ctor(hkpBridgeAtoms* apArg1, int f)
{
    if (f != 0)
    {
        hkpBridgeConstraintAtom_init(apArg1, apArg1->m_bridgeAtom_m_constraintData);
    }
    return apArg1;
}
}   // namespace ns_hkpBridgeAtoms_ctor

// @f4 0x141de0f40  Havok/physics/constraint/atom/bridge/hkpBridgeConstraintAtom.h:34
namespace ns_hkpBridgeConstraintAtom_ctor {


void hkpBridgeConstraintAtom_init(hkpBridgeConstraintAtom*, void*);

void* hkpBridgeConstraintAtom_ctor(hkpBridgeConstraintAtom* apArg1, int f)
{
    if (f != 0)
    {
        hkpBridgeConstraintAtom_init(apArg1, apArg1->m_constraintData);
    }
    return apArg1;
}
}   // namespace ns_hkpBridgeConstraintAtom_ctor

// @f4 0x141de0f60  Havok/physics/constraint/data/pointtopath/hkpPointToPathConstraintData.h:66
namespace ns_hkpPointToPathConstraintData_ctor_hkFinishLoadedObjectFlag {

class hkpConstraintData
{
public:
	hkpConstraintData(hkFinishLoadedObjectFlag f);
	virtual void Unk00();
	uint8_t unk08[0x18];
};

class hkpBridgeConstraintAtom
{
public:
	void init(hkpConstraintData* constraintData);

	uint8_t unk00[0x10];
	hkpConstraintData* m_constraintData;  // 10
};

class hkpPointToPathConstraintData : public hkpConstraintData
{
public:
	hkpPointToPathConstraintData(hkFinishLoadedObjectFlag f);
	virtual void Unk00();

	struct Atoms
	{
		hkpBridgeConstraintAtom m_bridgeAtom;  // 00
	};

	Atoms m_atoms;  // 20
};

// src: PC_PDB_2019 0x141de0f60
hkpPointToPathConstraintData::hkpPointToPathConstraintData(hkFinishLoadedObjectFlag f) : hkpConstraintData(f)
{
	hkpBridgeConstraintAtom& bridge = m_atoms.m_bridgeAtom;
	if (f.m_finishing)
		bridge.init(bridge.m_constraintData);
}
}   // namespace ns_hkpPointToPathConstraintData_ctor_hkFinishLoadedObjectFlag

// @f4 0x142afa780  Havok/physics/constraint/classes/reflections/hkpPointToPathConstraintDataReflection.cpp:65
extern uint64_t hkpPointToPathConstraintDataOrientationConstraintTypeEnum;
extern uint64_t hkpPointToPathConstraintData_Members_3_m_enum;

void init_hkpPointToPathConstraintData_Members()
{
    hkpPointToPathConstraintData_Members_3_m_enum = hkpPointToPathConstraintDataOrientationConstraintTypeEnum;
}

// @f4 0x142afa790  Havok/physics/constraint/classes/reflections/hkpPointToPathConstraintDataReflection.cpp:83
extern const char hkpPointToPathConstraintDataEnums[];
extern unsigned char hkpPointToPathConstraintData_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpPointToPathConstraintDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, const char*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpPointToPathConstraintDataClass()
{
    hkClass_ctor(hkpPointToPathConstraintDataClass, "hkpPointToPathConstraintData", hkpConstraintDataClass, 208, 0, 0, hkpPointToPathConstraintDataEnums, 1, hkpPointToPathConstraintData_Members, 5, 0, 0, 0, 0);
}

// @f4 0x142afa800  Havok/physics/constraint/classes/reflections/hkpPointToPathConstraintDataReflection.cpp:125
extern const void* hkpPointToPathConstraintDataTypeInfo;
extern const void* hkpPointToPathConstraintDataTypeInfo_m_scopedName;
extern void (*hkpPointToPathConstraintDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkpPointToPathConstraintDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkpPointToPathConstraintDataTypeInfo_m_vtable;
extern unsigned __int64 hkpPointToPathConstraintDataTypeInfo_m_size;
extern char str_hkpPointToPathConstraintData[];
extern char str_hkpPointToPathConstraintData_2[];
void* getVtablehkpPointToPathConstraintData();
void finishLoadedObjecthkpPointToPathConstraintData();
void cleanupLoadedObjecthkpPointToPathConstraintData();

void init_hkpPointToPathConstraintDataTypeInfo()
{
	void* pResult = getVtablehkpPointToPathConstraintData();
	hkpPointToPathConstraintDataTypeInfo = str_hkpPointToPathConstraintData;
	hkpPointToPathConstraintDataTypeInfo_m_scopedName = str_hkpPointToPathConstraintData_2;
	hkpPointToPathConstraintDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpPointToPathConstraintData;
	hkpPointToPathConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpPointToPathConstraintData;
	hkpPointToPathConstraintDataTypeInfo_m_vtable = pResult;
	hkpPointToPathConstraintDataTypeInfo_m_size = 0xd0;
}
