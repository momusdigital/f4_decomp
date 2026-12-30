// Functions of Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141df3810  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:76
// Does nothing (an empty override or callback).
void finishLoadedObjecthkp2dAngConstraintAtom()
{
}

// @f4 0x141df3820  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:82
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkp2dAngConstraintAtom()
{
}

// @f4 0x141df3830  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:129
// Does nothing (an empty override or callback).
void finishLoadedObjecthkp3dAngConstraintAtom()
{
}

// @f4 0x141df3840  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:135
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkp3dAngConstraintAtom()
{
}

// @f4 0x141df3850  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:184
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpAngConstraintAtom()
{
}

// @f4 0x141df3860  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:190
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpAngConstraintAtom()
{
}

// @f4 0x141df3870  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:241
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpAngFrictionConstraintAtom()
{
}

// @f4 0x141df3880  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:247
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpAngFrictionConstraintAtom()
{
}

// @f4 0x141df3890  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:319
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpAngLimitConstraintAtom()
{
}

// @f4 0x141df38a0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:325
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpAngLimitConstraintAtom()
{
}

// @f4 0x141df38b0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:379
// Marks the three 16-bit indexes of the constraint atom (+0x4, +0x6, +0x8) as unset (-1), when there is an atom.
void finishLoadedObjecthkpAngMotorConstraintAtom(char* atom)
{
    if (atom) {
        int16_t unset = -1;
        *reinterpret_cast<int16_t*>(atom + 4) = unset;
        *reinterpret_cast<int16_t*>(atom + 6) = unset;
        *reinterpret_cast<int16_t*>(atom + 8) = unset;
    }
}

// @f4 0x141df38d0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:385
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpAngMotorConstraintAtom()
{
}

// @f4 0x141df38e0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:459
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpBallSocketConstraintAtom()
{
}

// @f4 0x141df38f0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:465
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpBallSocketConstraintAtom()
{
}

// @f4 0x141df3900  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:517
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpCogWheelConstraintAtom()
{
}

// @f4 0x141df3910  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:523
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpCogWheelConstraintAtom()
{
}

// @f4 0x141df3920  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:613
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpConeLimitConstraintAtom()
{
}

// @f4 0x141df3930  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:619
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpConeLimitConstraintAtom()
{
}

// @f4 0x141df3940  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:739
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpConstraintAtom()
{
}

// @f4 0x141df3950  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:745
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpConstraintAtom()
{
}

// @f4 0x141df3960  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:817
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpDeformableAngConstraintAtom()
{
}

// @f4 0x141df3970  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:823
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpDeformableAngConstraintAtom()
{
}

// @f4 0x141df3980  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:895
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpDeformableLinConstraintAtom()
{
}

// @f4 0x141df3990  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:901
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpDeformableLinConstraintAtom()
{
}

// @f4 0x141df39a0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:949
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpLinConstraintAtom()
{
}

// @f4 0x141df39b0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:955
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpLinConstraintAtom()
{
}

// @f4 0x141df39c0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1005
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpLinFrictionConstraintAtom()
{
}

// @f4 0x141df39d0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1011
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpLinFrictionConstraintAtom()
{
}

// @f4 0x141df39e0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1061
// Does nothing.
void finishLoadedObjecthkpLinLimitConstraintAtom()
{
}

// @f4 0x141df39f0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1067
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpLinLimitConstraintAtom()
{
}

// @f4 0x141df3a00  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1119
// Marks both 16-bit indexes of the constraint atom (+0x4 and +0x6) as unset (-1), when there is an atom.
void finishLoadedObjecthkpLinMotorConstraintAtom(char* atom)
{
    if (atom) {
        int16_t unset = -1;
        *reinterpret_cast<int16_t*>(atom + 4) = unset;
        *reinterpret_cast<int16_t*>(atom + 6) = unset;
    }
}

// @f4 0x141df3a20  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1125
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpLinMotorConstraintAtom()
{
}

// @f4 0x141df3a30  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1175
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpLinSoftConstraintAtom()
{
}

// @f4 0x141df3a40  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1181
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpLinSoftConstraintAtom()
{
}

// @f4 0x141df3a50  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1229
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpOverwritePivotConstraintAtom()
{
}

// @f4 0x141df3a60  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1235
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpOverwritePivotConstraintAtom()
{
}

// @f4 0x141df3a70  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1285
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpPulleyConstraintAtom()
{
}

// @f4 0x141df3a80  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1291
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpPulleyConstraintAtom()
{
}

// @f4 0x141df3a90  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1343
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpRackAndPinionConstraintAtom()
{
}

// @f4 0x141df3aa0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1349
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpRackAndPinionConstraintAtom()
{
}

// @f4 0x141df3ab0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1400
// Sets both 16-bit indexes of the constraint atom (+0x4 and +0x6) to -1 (unset), when there is an atom.
void finishLoadedObjecthkpRagdollMotorConstraintAtom(char* atom)
{
    if (atom) {
        int16_t unset = -1;
        *reinterpret_cast<int16_t*>(atom + 4) = unset;
        *reinterpret_cast<int16_t*>(atom + 6) = unset;
    }
}

// @f4 0x141df3ad0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1406
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpRagdollMotorConstraintAtom()
{
}

// @f4 0x141df3ae0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1454
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpSetLocalRotationsConstraintAtom()
{
}

// @f4 0x141df3af0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1460
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpSetLocalRotationsConstraintAtom()
{
}

// @f4 0x141df3b00  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1508
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpSetLocalTransformsConstraintAtom()
{
}

// @f4 0x141df3b10  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1514
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpSetLocalTransformsConstraintAtom()
{
}

// @f4 0x141df3b20  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1562
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpSetLocalTranslationsConstraintAtom()
{
}

// @f4 0x141df3b30  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1568
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpSetLocalTranslationsConstraintAtom()
{
}

// @f4 0x141df3b40  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1642
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpSetupStabilizationAtom()
{
}

// @f4 0x141df3b50  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1648
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpSetupStabilizationAtom()
{
}

// @f4 0x141df3b60  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1696
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpStiffSpringConstraintAtom()
{
}

// @f4 0x141df3b70  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1702
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpStiffSpringConstraintAtom()
{
}

// @f4 0x141df3b80  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1776
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpTwistLimitConstraintAtom()
{
}

// @f4 0x141df3b90  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1782
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpTwistLimitConstraintAtom()
{
}

// @f4 0x141df3ba0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1837
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpWheelFrictionConstraintAtomAxle()
{
}

// @f4 0x141df3bb0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1843
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpWheelFrictionConstraintAtomAxle()
{
}

// @f4 0x141df3bc0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1898
// When there is an atom and the count is non-zero, clears its four 32-bit values at +0x14.
void finishLoadedObjecthkpWheelFrictionConstraintAtom(char* atom, int count)
{
    if (atom && count) {
        uint32_t* values = reinterpret_cast<uint32_t*>(atom + 0x14);
        values[0] = 0;
        values[1] = 0;
        values[2] = 0;
        values[3] = 0;
    }
}

// @f4 0x141df3be0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1904
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpWheelFrictionConstraintAtom()
{
}

// @f4 0x141df3bf0  Havok/physics/constraint/atom/hkpConstraintAtom.h:1068
void* hkpWheelFrictionConstraintAtom_Axle_ctor(void* value)
{
    return value;
}

// @f4 0x141df3c00  Havok/physics/constraint/atom/hkpConstraintAtom.h:585
void* hkpOverwritePivotConstraintAtom_ctor(void* value)
{
    return value;
}

// @f4 0x141df3c10  Havok/physics/constraint/atom/hkpConstraintAtom.h:1064
// Returns its second argument unchanged.
void* hkpWheelFrictionConstraintAtom_Axle_operator_new(void* object, void* value)
{
    return value;
}

// @f4 0x141df3c20  Havok/physics/constraint/atom/hkpConstraintAtom.h:701
// Returns its second argument unchanged.
void* hkp2dAngConstraintAtom_operator_new(void* object, void* value)
{
    return value;
}

// @f4 0x141df3c30  Havok/physics/constraint/atom/hkpConstraintAtom.h:227
// Returns its second argument unchanged.
void* hkp3dAngConstraintAtom_operator_new(void* object, void* value)
{
    return value;
}

// @f4 0x141df3c40  Havok/physics/constraint/atom/hkpConstraintAtom.h:729
// Returns its second argument unchanged.
void* hkpAngConstraintAtom_operator_new(void* object, void* value)
{
    return value;
}

// @f4 0x141df3c50  Havok/physics/constraint/atom/hkpConstraintAtom.h:891
// Returns its second argument unchanged.
void* hkpAngFrictionConstraintAtom_operator_new(void* object, void* value)
{
    return value;
}

// @f4 0x141df3c60  Havok/physics/constraint/atom/hkpConstraintAtom.h:766
// Returns its second argument unchanged.
void* hkpAngLimitConstraintAtom_operator_new(void* object, void* value)
{
    return value;
}

// @f4 0x141df3c70  Havok/physics/constraint/atom/hkpConstraintAtom.h:932
// Returns its second argument unchanged.
void* hkpAngMotorConstraintAtom_operator_new(void* object, void* value)
{
    return value;
}

// @f4 0x141df3c80  Havok/physics/constraint/atom/hkpConstraintAtom.h:363
void* hkpBallSocketConstraintAtom_operator_new(const void* context, void* value)
{
    return value;
}

// @f4 0x141df3c90  Havok/physics/constraint/atom/hkpConstraintAtom.h:1305
void* hkpCogWheelConstraintAtom_operator_new(const void* context, void* value)
{
    return value;
}

// @f4 0x141df3ca0  Havok/physics/constraint/atom/hkpConstraintAtom.h:844
// Returns its second argument unchanged.
void* hkpConeLimitConstraintAtom_operator_new(void* object, void* value)
{
    return value;
}

// @f4 0x141df3cb0  Havok/physics/constraint/atom/hkpConstraintAtom.h:121
void* hkpConstraintAtom_operator_new(const void* context, void* value)
{
    return value;
}

// @f4 0x141df3cc0  Havok/physics/constraint/atom/hkpConstraintAtom.h:313
void* hkpDeformableAngConstraintAtom_operator_new(const void* context, void* value)
{
    return value;
}

// @f4 0x141df3cd0  Havok/physics/constraint/atom/hkpConstraintAtom.h:260
void* hkpDeformableLinConstraintAtom_operator_new(const void* context, void* value)
{
    return value;
}

// @f4 0x141df3ce0  Havok/physics/constraint/atom/hkpConstraintAtom.h:609
// Returns its second argument unchanged.
void* hkpLinConstraintAtom_operator_new(void* object, void* value)
{
    return value;
}

// @f4 0x141df3cf0  Havok/physics/constraint/atom/hkpConstraintAtom.h:1024
void* hkpLinFrictionConstraintAtom_operator_new(const void* context, void* value)
{
    return value;
}

// @f4 0x141df3d00  Havok/physics/constraint/atom/hkpConstraintAtom.h:669
void* hkpLinLimitConstraintAtom_operator_new(const void* context, void* value)
{
    return value;
}

// @f4 0x141df3d10  Havok/physics/constraint/atom/hkpConstraintAtom.h:1191
void* hkpLinMotorConstraintAtom_operator_new(const void* context, void* value)
{
    return value;
}

// @f4 0x141df3d20  Havok/physics/constraint/atom/hkpConstraintAtom.h:638
// Returns its second argument unchanged.
void* hkpLinSoftConstraintAtom_operator_new(void* object, void* value)
{
    return value;
}

// @f4 0x141df3d30  Havok/physics/constraint/atom/hkpConstraintAtom.h:581
void* hkpOverwritePivotConstraintAtom_operator_new(const void* context, void* value)
{
    return value;
}

// @f4 0x141df3d40  Havok/physics/constraint/atom/hkpConstraintAtom.h:1231
void* hkpPulleyConstraintAtom_operator_new(const void* context, void* value)
{
    return value;
}

// @f4 0x141df3d50  Havok/physics/constraint/atom/hkpConstraintAtom.h:1258
void* hkpRackAndPinionConstraintAtom_operator_new(const void* context, void* value)
{
    return value;
}

// @f4 0x141df3d60  Havok/physics/constraint/atom/hkpConstraintAtom.h:986
// Returns its second argument unchanged.
void* hkpRagdollMotorConstraintAtom_operator_new(void* object, void* value)
{
    return value;
}

// @f4 0x141df3d70  Havok/physics/constraint/atom/hkpConstraintAtom.h:559
void* hkpSetLocalRotationsConstraintAtom_operator_new(const void* context, void* value)
{
    return value;
}

// @f4 0x141df3d80  Havok/physics/constraint/atom/hkpConstraintAtom.h:511
void* hkpSetLocalTransformsConstraintAtom_operator_new(const void* context, void* value)
{
    return value;
}

// @f4 0x141df3d90  Havok/physics/constraint/atom/hkpConstraintAtom.h:535
void* hkpSetLocalTranslationsConstraintAtom_operator_new(const void* context, void* value)
{
    return value;
}

// @f4 0x141df3da0  Havok/physics/constraint/atom/hkpConstraintAtom.h:153
// Returns its second argument unchanged.
void* hkpSetupStabilizationAtom_operator_new(void* object, void* value)
{
    return value;
}

// @f4 0x141df3db0  Havok/physics/constraint/atom/hkpConstraintAtom.h:483
void* hkpStiffSpringConstraintAtom_operator_new(const void* context, void* value)
{
    return value;
}

// @f4 0x141df3dc0  Havok/physics/constraint/atom/hkpConstraintAtom.h:797
void* hkpTwistLimitConstraintAtom_operator_new(const void* context, void* value)
{
    return value;
}

// @f4 0x141df3dd0  Havok/physics/constraint/atom/hkpConstraintAtom.h:1123
// Returns its second argument unchanged.
void* hkpWheelFrictionConstraintAtom_operator_new(void* object, void* value)
{
    return value;
}

// @f4 0x142b098a0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:405
extern void* hkpConstraintAtomSolvingMethodEnum;
extern void* hkpBallSocketConstraintAtom_Members_0_m_enum;

void* init_hkpBallSocketConstraintAtom_Members()
{
    hkpBallSocketConstraintAtom_Members_0_m_enum = hkpConstraintAtomSolvingMethodEnum;
    return hkpConstraintAtomSolvingMethodEnum;
}

// @f4 0x142b098b0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:66
namespace ns_init_hkp2dAngConstraintAtomClass {
// Havok reflection descriptors.
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern hkClass hkp2dAngConstraintAtomClass;
extern hkClass hkpConstraintAtomClass;
extern hkClassMember hkp2dAngConstraintAtomClass_Members;

hkClass* hkClass_ctor(hkClass* self, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                       const hkClass** implementedInterfaces, int numImplementedInterfaces,
                       const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                       int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, uint32_t describedVersion);

// Dynamic initializer: builds the reflection class for hkp2dAngConstraintAtom (2 members, 0x10 bytes).
void init_hkp2dAngConstraintAtomClass()
{
    hkClass_ctor(&hkp2dAngConstraintAtomClass, "hkp2dAngConstraintAtom", &hkpConstraintAtomClass, 0x10, 0, 0, 0, 0, &hkp2dAngConstraintAtomClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkp2dAngConstraintAtomClass

// @f4 0x142b09920  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:119
namespace ns_init_hkp3dAngConstraintAtomClass {
extern unsigned char hkp3dAngConstraintAtomClass_Members[];
extern unsigned char hkpConstraintAtomClass[];
extern unsigned char hkp3dAngConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkp3dAngConstraintAtomClass()
{
    hkClass_ctor(hkp3dAngConstraintAtomClass, "hkp3dAngConstraintAtom", hkpConstraintAtomClass, 16, 0, 0, 0, 0, hkp3dAngConstraintAtomClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace ns_init_hkp3dAngConstraintAtomClass

// @f4 0x142b09990  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:174
namespace ns_init_hkpAngConstraintAtomClass {
extern unsigned char hkpAngConstraintAtomClass_Members[];
extern unsigned char hkpAngConstraintAtomClass[];
extern unsigned char hkpConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpAngConstraintAtomClass()
{
    hkClass_ctor(hkpAngConstraintAtomClass, "hkpAngConstraintAtom", hkpConstraintAtomClass, 16, 0, 0, 0, 0, hkpAngConstraintAtomClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpAngConstraintAtomClass

// @f4 0x142b09a00  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:231
namespace ns_init_hkpAngFrictionConstraintAtomClass {
extern unsigned char hkpAngFrictionConstraintAtomClass_Members[];
extern unsigned char hkpAngFrictionConstraintAtomClass[];
extern unsigned char hkpConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpAngFrictionConstraintAtomClass()
{
    hkClass_ctor(hkpAngFrictionConstraintAtomClass, "hkpAngFrictionConstraintAtom", hkpConstraintAtomClass, 16, 0, 0, 0, 0, hkpAngFrictionConstraintAtomClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpAngFrictionConstraintAtomClass

// @f4 0x142b09a70  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:309
namespace ns_init_hkpAngLimitConstraintAtomClass {
extern unsigned char hkpAngLimitConstraintAtomClass_Members[];
extern unsigned char hkpAngLimitConstraintAtom_Default[];
extern unsigned char hkpAngLimitConstraintAtomClass[];
extern unsigned char hkpConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkpAngLimitConstraintAtomClass()
{
    hkClass_ctor(hkpAngLimitConstraintAtomClass, "hkpAngLimitConstraintAtom", hkpConstraintAtomClass, 16, 0, 0, 0, 0, hkpAngLimitConstraintAtomClass_Members, 5, hkpAngLimitConstraintAtom_Default, 0, 0, 0);
}
}   // namespace ns_init_hkpAngLimitConstraintAtomClass

// @f4 0x142b09ae0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:369
namespace ns_init_hkpAngMotorConstraintAtomClass {
extern unsigned char hkpAngMotorConstraintAtomClass_Members[];
extern unsigned char hkpAngMotorConstraintAtomClass[];
extern unsigned char hkpConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkpAngMotorConstraintAtomClass()
{
    hkClass_ctor(hkpAngMotorConstraintAtomClass, "hkpAngMotorConstraintAtom", hkpConstraintAtomClass, 40, 0, 0, 0, 0, hkpAngMotorConstraintAtomClass_Members, 8, 0, 0, 0, 1);
}
}   // namespace ns_init_hkpAngMotorConstraintAtomClass

// @f4 0x142b09b50  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:449
extern unsigned char hkpBallSocketConstraintAtom_Default[];
extern unsigned char hkpBallSocketConstraintAtom_Members[];
extern unsigned char hkpBallSocketConstraintAtomClass[];
extern unsigned char hkpConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkpBallSocketConstraintAtomClass()
{
    hkClass_ctor(hkpBallSocketConstraintAtomClass, "hkpBallSocketConstraintAtom", hkpConstraintAtomClass, 16, 0, 0, 0, 0, hkpBallSocketConstraintAtom_Members, 6, hkpBallSocketConstraintAtom_Default, 0, 0, 5);
}

// @f4 0x142b09bc0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:507
namespace ns_init_hkpCogWheelConstraintAtomClass {
extern unsigned char hkpCogWheelConstraintAtomClass_Members[];
extern unsigned char hkpCogWheelConstraintAtomClass[];
extern unsigned char hkpConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpCogWheelConstraintAtomClass()
{
    hkClass_ctor(hkpCogWheelConstraintAtomClass, "hkpCogWheelConstraintAtom", hkpConstraintAtomClass, 16, 0, 0, 0, 0, hkpCogWheelConstraintAtomClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpCogWheelConstraintAtomClass

// @f4 0x142b09c30  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:603
namespace ns_init_hkpConeLimitConstraintAtomClass {
extern unsigned char hkpConeLimitConstraintAtomEnums[];
extern unsigned char hkpConeLimitConstraintAtom_Default[];
extern unsigned char hkpConeLimitConstraintAtomClass_Members[];
extern unsigned char hkpConeLimitConstraintAtomClass[];
extern unsigned char hkpConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkpConeLimitConstraintAtomClass()
{
    hkClass_ctor(hkpConeLimitConstraintAtomClass, "hkpConeLimitConstraintAtom", hkpConstraintAtomClass, 32, 0, 0, hkpConeLimitConstraintAtomEnums, 1, hkpConeLimitConstraintAtomClass_Members, 9, hkpConeLimitConstraintAtom_Default, 0, 0, 0);
}
}   // namespace ns_init_hkpConeLimitConstraintAtomClass

// @f4 0x142b09cb0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:559
extern void* hkpConeLimitConstraintAtomMeasurementModeEnum;
extern void* hkpConeLimitConstraintAtomClass_Members_3_m_enum;

void* init_hkpConeLimitConstraintAtomClass_Members()
{
    hkpConeLimitConstraintAtomClass_Members_3_m_enum = hkpConeLimitConstraintAtomMeasurementModeEnum;
    return hkpConeLimitConstraintAtomMeasurementModeEnum;
}

// @f4 0x142b09cc0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:729
namespace ns_init_hkpConstraintAtomClass {
extern unsigned char hkpConstraintAtomEnums[];
extern unsigned char hkpConstraintAtomClass_Members[];
extern unsigned char hkpConstraintAtomClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpConstraintAtomClass()
{
    hkClass_ctor(hkpConstraintAtomClass, "hkpConstraintAtom", 0, 2, 0, 0, hkpConstraintAtomEnums, 3, hkpConstraintAtomClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpConstraintAtomClass

// @f4 0x142b09d30  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:713
extern uint64_t hkpConstraintAtomAtomTypeEnum;
extern uint64_t hkpConstraintAtomClass_Members_0_m_enum;

// src: REASONED; Copies the static scalar value.
void init_hkpConstraintAtomClass_Members() {
    hkpConstraintAtomClass_Members_0_m_enum = hkpConstraintAtomAtomTypeEnum;
}

// @f4 0x142b09d40  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:807
namespace ns_init_hkpDeformableAngConstraintAtomClass {
extern unsigned char hkpDeformableAngConstraintAtomClass_Members[];
extern unsigned char hkpDeformableAngConstraintAtom_Default[];
extern unsigned char hkpDeformableAngConstraintAtomClass[];
extern unsigned char hkpConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkpDeformableAngConstraintAtomClass()
{
    hkClass_ctor(hkpDeformableAngConstraintAtomClass, "hkpDeformableAngConstraintAtom", hkpConstraintAtomClass, 96, 0, 0, 0, 0, hkpDeformableAngConstraintAtomClass_Members, 5, hkpDeformableAngConstraintAtom_Default, 0, 0, 1);
}
}   // namespace ns_init_hkpDeformableAngConstraintAtomClass

// @f4 0x142b09db0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:885
namespace ns_init_hkpDeformableLinConstraintAtomClass {
extern unsigned char hkpDeformableLinConstraintAtomClass_Members[];
extern unsigned char hkpDeformableLinConstraintAtom_Default[];
extern unsigned char hkpDeformableLinConstraintAtomClass[];
extern unsigned char hkpConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkpDeformableLinConstraintAtomClass()
{
    hkClass_ctor(hkpDeformableLinConstraintAtomClass, "hkpDeformableLinConstraintAtom", hkpConstraintAtomClass, 96, 0, 0, 0, 0, hkpDeformableLinConstraintAtomClass_Members, 5, hkpDeformableLinConstraintAtom_Default, 0, 0, 1);
}
}   // namespace ns_init_hkpDeformableLinConstraintAtomClass

// @f4 0x142b09e20  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:939
namespace ns_init_hkpLinConstraintAtomClass {
extern unsigned char hkpLinConstraintAtomClass_Members[];
extern unsigned char hkpLinConstraintAtomClass[];
extern unsigned char hkpConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpLinConstraintAtomClass()
{
    hkClass_ctor(hkpLinConstraintAtomClass, "hkpLinConstraintAtom", hkpConstraintAtomClass, 16, 0, 0, 0, 0, hkpLinConstraintAtomClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpLinConstraintAtomClass

// @f4 0x142b09e90  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:995
namespace ns_init_hkpLinFrictionConstraintAtomClass {
extern unsigned char hkpLinFrictionConstraintAtomClass_Members[];
extern unsigned char hkpLinFrictionConstraintAtomClass[];
extern unsigned char hkpConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpLinFrictionConstraintAtomClass()
{
    hkClass_ctor(hkpLinFrictionConstraintAtomClass, "hkpLinFrictionConstraintAtom", hkpConstraintAtomClass, 16, 0, 0, 0, 0, hkpLinFrictionConstraintAtomClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpLinFrictionConstraintAtomClass

// @f4 0x142b09f00  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1051
namespace ns_init_hkpLinLimitConstraintAtomClass {
extern unsigned char hkpLinLimitConstraintAtomClass_Members[];
extern unsigned char hkpLinLimitConstraintAtomClass[];
extern unsigned char hkpConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpLinLimitConstraintAtomClass()
{
    hkClass_ctor(hkpLinLimitConstraintAtomClass, "hkpLinLimitConstraintAtom", hkpConstraintAtomClass, 16, 0, 0, 0, 0, hkpLinLimitConstraintAtomClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpLinLimitConstraintAtomClass

// @f4 0x142b09f70  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1109
namespace ns_init_hkpLinMotorConstraintAtomClass {
extern unsigned char hkpLinMotorConstraintAtomClass_Members[];
extern unsigned char hkpLinMotorConstraintAtomClass[];
extern unsigned char hkpConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkpLinMotorConstraintAtomClass()
{
    hkClass_ctor(hkpLinMotorConstraintAtomClass, "hkpLinMotorConstraintAtom", hkpConstraintAtomClass, 24, 0, 0, 0, 0, hkpLinMotorConstraintAtomClass_Members, 6, 0, 0, 0, 1);
}
}   // namespace ns_init_hkpLinMotorConstraintAtomClass

// @f4 0x142b09fe0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1165
namespace ns_init_hkpLinSoftConstraintAtomClass {
extern unsigned char hkpLinSoftConstraintAtomClass_Members[];
extern unsigned char hkpLinSoftConstraintAtomClass[];
extern unsigned char hkpConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpLinSoftConstraintAtomClass()
{
    hkClass_ctor(hkpLinSoftConstraintAtomClass, "hkpLinSoftConstraintAtom", hkpConstraintAtomClass, 16, 0, 0, 0, 0, hkpLinSoftConstraintAtomClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpLinSoftConstraintAtomClass

// @f4 0x142b0a050  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1219
namespace ns_init_hkpOverwritePivotConstraintAtomClass {
extern unsigned char hkpOverwritePivotConstraintAtomClass_Members[];
extern unsigned char hkpOverwritePivotConstraintAtomClass[];
extern unsigned char hkpConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpOverwritePivotConstraintAtomClass()
{
    hkClass_ctor(hkpOverwritePivotConstraintAtomClass, "hkpOverwritePivotConstraintAtom", hkpConstraintAtomClass, 16, 0, 0, 0, 0, hkpOverwritePivotConstraintAtomClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpOverwritePivotConstraintAtomClass

// @f4 0x142b0a0c0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1275
namespace ns_init_hkpPulleyConstraintAtomClass {
class hkClass;
class hkClassMember;

extern hkClass hkpPulleyConstraintAtomClass;                 // hkpPulleyConstraintAtom's class
extern hkClass hkpConstraintAtomClass;                 // its parent class
extern const hkClassMember hkpPulleyConstraintAtomClass_Members[];   // its declared members
// hkClass constructor
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const void* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, uint32_t describedVersion);

// src: STRING "hkpPulleyConstraintAtom" (dynamic initializer of the class's reflection data)
void InitHkpPulleyConstraintAtomClass()
{
    hkClass_ctor(&hkpPulleyConstraintAtomClass, "hkpPulleyConstraintAtom", &hkpConstraintAtomClass, 0x40, nullptr, 0, nullptr, 0,
                  hkpPulleyConstraintAtomClass_Members, 4, nullptr, nullptr, 0, 0);
}
}   // namespace ns_init_hkpPulleyConstraintAtomClass

// @f4 0x142b0a130  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1333
namespace ns_init_hkpRackAndPinionConstraintAtomClass {
extern unsigned char hkpRackAndPinionConstraintAtomClass_Members[];
extern unsigned char hkpRackAndPinionConstraintAtomClass[];
extern unsigned char hkpConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpRackAndPinionConstraintAtomClass()
{
    hkClass_ctor(hkpRackAndPinionConstraintAtomClass, "hkpRackAndPinionConstraintAtom", hkpConstraintAtomClass, 16, 0, 0, 0, 0, hkpRackAndPinionConstraintAtomClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpRackAndPinionConstraintAtomClass

// @f4 0x142b0a1a0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1390
namespace ns_init_hkpRagdollMotorConstraintAtomClass {
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkClassInterface;
struct hkCustomAttributes;

extern hkClass hkpRagdollMotorConstraintAtomClass;
extern const hkClass hkpConstraintAtomClass;
extern const hkClassMember hkpRagdollMotorConstraintAtomClass_Members[];

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent,
                       int32_t objectSize, const hkClassInterface* interfaces, int32_t interfaceCount,
                       const hkClassEnum* enumerations, int32_t enumCount,
                       const hkClassMember* members, int32_t memberCount,
                       const void* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, int32_t version);

void init_hkpRagdollMotorConstraintAtomClass()
{
    hkClass_ctor(&hkpRagdollMotorConstraintAtomClass, "hkpRagdollMotorConstraintAtom", &hkpConstraintAtomClass,
                  96, 0, 0, 0, 0, hkpRagdollMotorConstraintAtomClass_Members, 5, 0, 0, 0, 1);
}
}   // namespace ns_init_hkpRagdollMotorConstraintAtomClass

// @f4 0x142b0a210  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1444
namespace ns_init_hkpSetLocalRotationsConstraintAtomClass {
extern unsigned char hkpSetLocalRotationsConstraintAtomClass_Members[];
extern unsigned char hkpConstraintAtomClass[];
extern unsigned char hkpSetLocalRotationsConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpSetLocalRotationsConstraintAtomClass()
{
    hkClass_ctor(hkpSetLocalRotationsConstraintAtomClass, "hkpSetLocalRotationsConstraintAtom", hkpConstraintAtomClass, 112, 0, 0, 0, 0, hkpSetLocalRotationsConstraintAtomClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpSetLocalRotationsConstraintAtomClass

// @f4 0x142b0a280  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1498
namespace ns_init_hkpSetLocalTransformsConstraintAtomClass {
extern unsigned char hkpSetLocalTransformsConstraintAtomClass_Members[];
extern unsigned char hkpSetLocalTransformsConstraintAtomClass[];
extern unsigned char hkpConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpSetLocalTransformsConstraintAtomClass()
{
    hkClass_ctor(hkpSetLocalTransformsConstraintAtomClass, "hkpSetLocalTransformsConstraintAtom", hkpConstraintAtomClass, 144, 0, 0, 0, 0, hkpSetLocalTransformsConstraintAtomClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpSetLocalTransformsConstraintAtomClass

// @f4 0x142b0a2f0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1552
namespace ns_init_hkpSetLocalTranslationsConstraintAtomClass {
// Havok type-info registration tables filled in by this helper.
extern uint8_t hkpSetLocalTranslationsConstraintAtomClass[];
extern uint8_t hkpConstraintAtomClass[];
extern uint8_t hkpSetLocalTranslationsConstraintAtomClass_Members[];

void hkClass_ctor(void* dst, const char* name, void* vtable, uint32_t size,
                   uint64_t a5, uint32_t a6, uint64_t a7, uint32_t a8,
                   const void* info, uint32_t flags, uint64_t a11, uint64_t a12,
                   uint32_t a13, uint32_t a14);

// src: "hkpSetLocalTranslationsConstraintAtom" string in the executable
void hkpSetLocalTranslationsConstraintAtom_Register()
{
    hkClass_ctor(&hkpSetLocalTranslationsConstraintAtomClass, "hkpSetLocalTranslationsConstraintAtom", &hkpConstraintAtomClass, 0x30,
                  0, 0, 0, 0, &hkpSetLocalTranslationsConstraintAtomClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpSetLocalTranslationsConstraintAtomClass

// @f4 0x142b0a360  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1632
namespace ns_init_hkpSetupStabilizationAtomClass {
extern unsigned char hkpSetupStabilizationAtomClass_Members[];
extern unsigned char hkpSetupStabilizationAtom_Default[];
extern unsigned char hkpSetupStabilizationAtomClass[];
extern unsigned char hkpConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkpSetupStabilizationAtomClass()
{
    hkClass_ctor(hkpSetupStabilizationAtomClass, "hkpSetupStabilizationAtom", hkpConstraintAtomClass, 16, 0, 0, 0, 0, hkpSetupStabilizationAtomClass_Members, 5, hkpSetupStabilizationAtom_Default, 0, 0, 3);
}
}   // namespace ns_init_hkpSetupStabilizationAtomClass

// @f4 0x142b0a3d0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1686
namespace ns_init_hkpStiffSpringConstraintAtomClass {
extern unsigned char hkpStiffSpringConstraintAtomClass_Members[];
extern unsigned char hkpConstraintAtomClass[];
extern unsigned char hkpStiffSpringConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkpStiffSpringConstraintAtomClass()
{
    hkClass_ctor(hkpStiffSpringConstraintAtomClass, "hkpStiffSpringConstraintAtom", hkpConstraintAtomClass, 12, 0, 0, 0, 0, hkpStiffSpringConstraintAtomClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hkpStiffSpringConstraintAtomClass

// @f4 0x142b0a440  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1766
namespace ns_init_hkpTwistLimitConstraintAtomClass {
struct hkClass;
struct hkClassMember;
struct hkClassEnum;
struct hkCustomAttributes;

extern hkClass hkpTwistLimitConstraintAtomClass;
extern hkClass hkpConstraintAtomClass;
extern const hkClassMember hkpTwistLimitConstraintAtomClass_Members[];
extern const uint8_t hkpTwistLimitConstraintAtom_Default[];

// hkClass constructor: name, parent, object size, interfaces, enums, members, defaults, attributes, flags, version.
hkClass* hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSize,
    const hkClass** implementedInterfaces, int numImplementedInterfaces, const hkClassEnum* declaredEnums,
    int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int describedVersion);

// Static initializer: registers the reflection class of hkpTwistLimitConstraintAtom.
void init_hkpTwistLimitConstraintAtomClass()
{
    hkClass_ctor(&hkpTwistLimitConstraintAtomClass, "hkpTwistLimitConstraintAtom", &hkpConstraintAtomClass, 0x20, 0, 0, 0, 0,
        hkpTwistLimitConstraintAtomClass_Members, 7, hkpTwistLimitConstraintAtom_Default, 0, 0, 0);
}
}   // namespace ns_init_hkpTwistLimitConstraintAtomClass

// @f4 0x142b0a4b0  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1827
namespace ns_init_hkpWheelFrictionConstraintAtomAxleClass {
extern unsigned char hkpWheelFrictionConstraintAtom_AxleClass_Members[];
extern unsigned char hkpWheelFrictionConstraintAtomAxleClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpWheelFrictionConstraintAtomAxleClass()
{
    hkClass_ctor(hkpWheelFrictionConstraintAtomAxleClass, "hkpWheelFrictionConstraintAtomAxle", 0, 44, 0, 0, 0, 0, hkpWheelFrictionConstraintAtom_AxleClass_Members, 11, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpWheelFrictionConstraintAtomAxleClass

// @f4 0x142b0a510  Havok/physics/constraint/classes/reflections/hkpConstraintAtomReflection.cpp:1888
namespace ns_init_hkpWheelFrictionConstraintAtomClass {
// Havok reflection descriptors.
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern hkClass hkpWheelFrictionConstraintAtomClass;
extern hkClass hkpConstraintAtomClass;
extern hkClassMember hkpWheelFrictionConstraintAtomClass_Members;

hkClass* hkClass_ctor(hkClass* self, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                       const hkClass** implementedInterfaces, int numImplementedInterfaces,
                       const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                       int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, uint32_t describedVersion);

// Dynamic initializer: builds the reflection class for hkpWheelFrictionConstraintAtom (9 members, 0x30 bytes).
void init_hkpWheelFrictionConstraintAtomClass()
{
    hkClass_ctor(&hkpWheelFrictionConstraintAtomClass, "hkpWheelFrictionConstraintAtom", &hkpConstraintAtomClass, 0x30, 0, 0, 0, 0, &hkpWheelFrictionConstraintAtomClass_Members, 9, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpWheelFrictionConstraintAtomClass
