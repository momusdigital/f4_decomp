// Functions of Havok/physics/physics/classes/reflections/hknpActionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141dffaf0  Havok/physics/physics/classes/reflections/hknpActionReflection.cpp:76
namespace ns_hknpAction_staticClass {
extern char hknpActionClass;

class BGSProcedureRangeExecState
{
public:
    const void* hknpAction_staticClass() const;
};

const void* BGSProcedureRangeExecState::hknpAction_staticClass() const
{
    return &hknpActionClass;
}
}   // namespace ns_hknpAction_staticClass

// @f4 0x141dffb00  Havok/physics/physics/classes/reflections/hknpActionReflection.cpp:170
namespace ns_hknpUnaryAction_staticClass {
extern char hknpUnaryActionClass;

class BGSProcedureRangeExecState
{
public:
    const void* hknpUnaryAction_staticClass() const;
};

const void* BGSProcedureRangeExecState::hknpUnaryAction_staticClass() const
{
    return &hknpUnaryActionClass;
}
}   // namespace ns_hknpUnaryAction_staticClass

// @f4 0x141dffb10  Havok/physics/physics/classes/reflections/hknpActionReflection.cpp:139
namespace ns_hknpBinaryAction_staticClass {
extern char hknpBinaryActionClass;

class BGSProcedureRangeExecState
{
public:
    const void* hknpBinaryAction_staticClass() const;
};

const void* BGSProcedureRangeExecState::hknpBinaryAction_staticClass() const
{
    return &hknpBinaryActionClass;
}
}   // namespace ns_hknpBinaryAction_staticClass

// @f4 0x141dffb20  Havok/physics/physics/classes/reflections/hknpActionReflection.cpp:107
namespace ns_hknpArrayAction_staticClass {
extern char hknpArrayActionClass;

class BGSProcedureRangeExecState
{
public:
    const void* hknpArrayAction_staticClass() const;
};

const void* BGSProcedureRangeExecState::hknpArrayAction_staticClass() const
{
    return &hknpArrayActionClass;
}
}   // namespace ns_hknpArrayAction_staticClass

// @f4 0x142b0d810  Havok/physics/physics/classes/reflections/hknpActionReflection.cpp:73
namespace ns_init_hknpActionClass {
extern unsigned char hknpActionEnums[];
extern unsigned char hknpActionClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpActionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpActionClass()
{
    hkClass_ctor(hknpActionClass, "hknpAction", hkReferencedObjectClass_2, 24, 0, 0, hknpActionEnums, 1, hknpActionClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpActionClass

// @f4 0x142b0d880  Havok/physics/physics/classes/reflections/hknpActionReflection.cpp:104
namespace ns_init_hknpArrayActionClass {
// Havok reflection descriptors.
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern hkClass hknpArrayActionClass;
extern hkClass hknpActionClass;
extern hkClassMember hknpArrayAction_Members;

hkClass* hkClass_ctor(hkClass* self, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                       const hkClass** implementedInterfaces, int numImplementedInterfaces,
                       const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                       int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, uint32_t describedVersion);

// Dynamic initializer: builds the reflection class for hknpArrayAction (one member, 0x28 bytes).
void init_hknpArrayActionClass()
{
    hkClass_ctor(&hknpArrayActionClass, "hknpArrayAction", &hknpActionClass, 0x28, 0, 0, 0, 0, &hknpArrayAction_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpArrayActionClass

// @f4 0x142b0d8f0  Havok/physics/physics/classes/reflections/hknpActionReflection.cpp:136
namespace ns_init_hknpBinaryActionClass {
extern const char hknpBinaryActionClass_Members[];
extern unsigned char hknpBinaryActionClass[];
extern unsigned char hknpActionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpBinaryActionClass()
{
    hkClass_ctor(hknpBinaryActionClass, "hknpBinaryAction", hknpActionClass, 32, 0, 0, 0, 0, hknpBinaryActionClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hknpBinaryActionClass

// @f4 0x142b0d960  Havok/physics/physics/classes/reflections/hknpActionReflection.cpp:167
extern unsigned char hknpUnaryActionClass_Members[];
extern unsigned char hknpActionClass[];
extern unsigned char hknpUnaryActionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpUnaryActionClass()
{
    hkClass_ctor(hknpUnaryActionClass, "hknpUnaryAction", hknpActionClass, 32, 0, 0, 0, 0, hknpUnaryActionClass_Members, 1, 0, 0, 0, 1);
}
