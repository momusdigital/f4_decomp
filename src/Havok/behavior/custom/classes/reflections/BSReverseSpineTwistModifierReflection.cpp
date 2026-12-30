// Functions of Havok/behavior/custom/classes/reflections/BSReverseSpineTwistModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141df2660  Havok/behavior/custom/classes/reflections/BSReverseSpineTwistModifierReflection.cpp:330
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSReverseSpineTwistModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSReverseSpineTwistModifier(void* apThis)
{
	if (apThis)
		BSReverseSpineTwistModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df2680  Havok/behavior/custom/classes/reflections/BSReverseSpineTwistModifierReflection.cpp:336
namespace ns_cleanupLoadedObjectBSReverseSpineTwistModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSReverseSpineTwistModifier;

struct BSReverseSpineTwistModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSReverseSpineTwistModifier(BSReverseSpineTwistModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSReverseSpineTwistModifier

// @f4 0x141df2690  Havok/behavior/custom/classes/reflections/BSReverseSpineTwistModifierReflection.cpp:340
namespace ns_getVtableBSReverseSpineTwistModifier {
// src: PC_PDB_2019 0x141df2690


class BSReverseSpineTwistModifier
{
public:
    BSReverseSpineTwistModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x100];
};

void* getVtableBSReverseSpineTwistModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    BSReverseSpineTwistModifier u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtableBSReverseSpineTwistModifier

// @f4 0x141df26c0  Havok/behavior/custom/classes/reflections/BSReverseSpineTwistModifierReflection.cpp:447
class BSSpringState;

// The state's finish-loading entry (no name in the shared symbol map).
void BSSpringState_ctor_hkFinishLoadedObjectFlag(BSSpringState* p, bool finishing);

// src: REASONED (the recorded name for this entry is the BSSpringState one; the
// constructor it forwards to has no name in the shared symbol map)
void finishLoadedObjectBSSpringState(BSSpringState* p, bool finishing)
{
    if (p)
        BSSpringState_ctor_hkFinishLoadedObjectFlag(p, finishing);
}

// @f4 0x141df26e0  Havok/behavior/custom/classes/reflections/BSReverseSpineTwistModifierReflection.cpp:453
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjectBSSpringState() {
}

// @f4 0x141df26f0  Havok/behavior/custom/modifier/bsreversespinetwist/BSReverseSpineTwistModifier.h:67
namespace ns_BSReverseSpineTwistModifier_operator_new_BSReverseSpineTwistModifierReflection {
// src: PC_PDB_2019 0x141df26f0
class BSSpringState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * BSSpringState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_BSReverseSpineTwistModifier_operator_new_BSReverseSpineTwistModifierReflection

// @f4 0x141df2700  Havok/behavior/custom/modifier/bsreversespinetwist/BSReverseSpineTwistModifier.h:27
void* BSSpringState_operator_new(__int64, void* p)
{
    return p;
}

// @f4 0x142b08960  Havok/behavior/custom/classes/reflections/BSReverseSpineTwistModifierReflection.cpp:320
extern const char BSReverseSpineTwistModifier_Default[];
extern unsigned char BSReverseSpineTwistModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSReverseSpineTwistModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_BSReverseSpineTwistModifierClass()
{
    hkClass_ctor(BSReverseSpineTwistModifierClass, "BSReverseSpineTwistModifier", hkbModifierClass, 256, 0, 0, 0, 0, BSReverseSpineTwistModifier_Members, 18, BSReverseSpineTwistModifier_Default, 0, 0, 2);
}

// @f4 0x142b089d0  Havok/behavior/custom/classes/reflections/BSReverseSpineTwistModifierReflection.cpp:362
extern const void* BSReverseSpineTwistModifierTypeInfo;
extern const void* BSReverseSpineTwistModifierTypeInfo_m_scopedName;
extern void (*BSReverseSpineTwistModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSReverseSpineTwistModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSReverseSpineTwistModifierTypeInfo_m_vtable;
extern unsigned __int64 BSReverseSpineTwistModifierTypeInfo_m_size;
extern char str_BSReverseSpineTwistModifier[];
extern char str_BSReverseSpineTwistModifier_2[];
void* getVtableBSReverseSpineTwistModifier();
void finishLoadedObjectBSReverseSpineTwistModifier();
void cleanupLoadedObjectBSReverseSpineTwistModifier();

void init_BSReverseSpineTwistModifierTypeInfo()
{
	void* pResult = getVtableBSReverseSpineTwistModifier();
	BSReverseSpineTwistModifierTypeInfo = str_BSReverseSpineTwistModifier;
	BSReverseSpineTwistModifierTypeInfo_m_scopedName = str_BSReverseSpineTwistModifier_2;
	BSReverseSpineTwistModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSReverseSpineTwistModifier;
	BSReverseSpineTwistModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSReverseSpineTwistModifier;
	BSReverseSpineTwistModifierTypeInfo_m_vtable = pResult;
	BSReverseSpineTwistModifierTypeInfo_m_size = 0x100;
}

// @f4 0x142b08a30  Havok/behavior/custom/classes/reflections/BSReverseSpineTwistModifierReflection.cpp:437
extern uint8_t       BSSpringStateClass; // src: reasoned
extern const uint8_t BSSpringStateClass_Members; // src: reasoned
extern const uint8_t BSSpringState_Default; // src: reasoned

// Havok reflection hkClass descriptor constructor for BSSpringState.
void hkClass_ctor(
    void*       classOut,
    const char* name,
    const void* parentClass,
    int32_t     objectSizeInBytes,
    const void* implementedInterfaces,
    int32_t     numImplementedInterfaces,
    const void* declaredEnums,
    int32_t     numDeclaredEnums,
    const void* declaredMembers,
    int32_t     numDeclaredMembers,
    const void* defaults,
    const void* attributes,
    uint32_t    flags,
    uint32_t    describedVersion ); // src: reasoned

void init_BSSpringStateClass() // src: reasoned
{
    hkClass_ctor(
        &BSSpringStateClass,
        "BSSpringState",
        nullptr,
        0x14,
        nullptr,
        0,
        nullptr,
        0,
        &BSSpringStateClass_Members,
        5,
        &BSSpringState_Default,
        nullptr,
        0,
        2 );
}
