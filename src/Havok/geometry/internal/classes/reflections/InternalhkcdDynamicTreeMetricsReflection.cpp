// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeMetricsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <cstdint>

// @f4 0x141a975c0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeMetricsReflection.cpp:161
namespace ns_hkcdDynamicTree_CentroidMetric_staticClass {
extern unsigned char hkcdDynamicTreeCentroidMetricClass[];

void* hkcdDynamicTree_CentroidMetric_staticClass()
{
    return hkcdDynamicTreeCentroidMetricClass;
}
}   // namespace ns_hkcdDynamicTree_CentroidMetric_staticClass

// @f4 0x141a975d0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeMetricsReflection.cpp:113
namespace ns_hkcdDynamicTree_BalanceMetric_staticClass {
extern unsigned char hkcdDynamicTreeBalanceMetricClass[];

void* hkcdDynamicTree_BalanceMetric_staticClass()
{
    return hkcdDynamicTreeBalanceMetricClass;
}
}   // namespace ns_hkcdDynamicTree_BalanceMetric_staticClass

// @f4 0x141a975e0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeMetricsReflection.cpp:65
namespace ns_hkcdDynamicTree_AnisotropicMetric_staticClass {
extern unsigned char hkcdDynamicTreeAnisotropicMetricClass[];

void* hkcdDynamicTree_AnisotropicMetric_staticClass()
{
    return hkcdDynamicTreeAnisotropicMetricClass;
}
}   // namespace ns_hkcdDynamicTree_AnisotropicMetric_staticClass

// @f4 0x141a975f0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeMetricsReflection.cpp:72
void finishLoadedObjecthkcdDynamicTreeAnisotropicMetric()
{
}

// @f4 0x141a97600  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeMetricsReflection.cpp:78
void cleanupLoadedObjecthkcdDynamicTreeAnisotropicMetric()
{
}

// @f4 0x141a97610  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeMetricsReflection.cpp:120
void finishLoadedObjecthkcdDynamicTreeBalanceMetric()
{
}

// @f4 0x141a97620  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeMetricsReflection.cpp:126
void cleanupLoadedObjecthkcdDynamicTreeBalanceMetric()
{
}

// @f4 0x141a97630  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeMetricsReflection.cpp:168
namespace ns_finishLoadedObjecthkcdDynamicTreeCentroidMetric {
// src: PC_PDB_2019 0x141a97630
class CentroidMetricCleanup {
public:
    virtual void cleanupLoadedObjecthkcdDynamicTreeCentroidMetric();
};

void CentroidMetricCleanup::cleanupLoadedObjecthkcdDynamicTreeCentroidMetric() {}
}   // namespace ns_finishLoadedObjecthkcdDynamicTreeCentroidMetric

// @f4 0x141a97640  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeMetricsReflection.cpp:174
namespace ns_cleanupLoadedObjecthkcdDynamicTreeCentroidMetric {
// Base object with a single virtual member; its trivial override has no work to do.
class hkBaseObject {
public:
    virtual void cleanupLoadedObjecthkcdDynamicTreeCentroidMetric();
};

// src: PC_PDB_2019 0x141a97640
void hkBaseObject::cleanupLoadedObjecthkcdDynamicTreeCentroidMetric() {}
}   // namespace ns_cleanupLoadedObjecthkcdDynamicTreeCentroidMetric

// @f4 0x141a97650  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h:59
// src: PC_PDB_2019 0x141a97650
struct hkcdDynamicTree_BalanceMetric_ctor
{
    hkcdDynamicTree_BalanceMetric_ctor();
};

hkcdDynamicTree_BalanceMetric_ctor::hkcdDynamicTree_BalanceMetric_ctor()
{
}

// @f4 0x141a97660  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h:28
// src: PC_PDB_2019 0x141a97660  hkcdDynamicTree::CentroidMetric::CentroidMetric(hkFinishLoadedObjectFlag f)
struct hkcdDynamicTree_CentroidMetric_ctor
{
    hkcdDynamicTree_CentroidMetric_ctor();
};

hkcdDynamicTree_CentroidMetric_ctor::hkcdDynamicTree_CentroidMetric_ctor()
{
}

// @f4 0x141a97670  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h:86
// src: PC_PDB_2019 0x141a97670  static void* hkcdDynamicTree::CentroidMetric::operator new(unsigned __int64 n, void* p)
void* hkcdDynamicTree_AnisotropicMetric_operator_new(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x141a97680  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h:54
// src: PC_PDB_2019 0x141a97680  static void* hkcdDynamicTree::BalanceMetric::operator new(unsigned __int64 n, void* p)
void* hkcdDynamicTree_BalanceMetric_operator_new(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x141a97690  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h:23
// src: PC_PDB_2019 0x141a97690  static void* hkcdDynamicTree::CentroidMetric::operator new(unsigned __int64 n, void* p)
void* hkcdDynamicTree_CentroidMetric_operator_new(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x142ae97d0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeMetricsReflection.cpp:62
namespace ns_init_hkcdDynamicTreeAnisotropicMetricClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdDynamicTreeAnisotropicMetricClass;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeAnisotropicMetric"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeAnisotropicMetric()
{
    hkClass_ctor(&hkcdDynamicTreeAnisotropicMetricClass, "hkcdDynamicTreeAnisotropicMetric", 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeAnisotropicMetricClass

// @f4 0x142ae9830  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeMetricsReflection.cpp:110
// Havok reflection descriptors.
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern hkClass hkcdDynamicTreeBalanceMetricClass;

hkClass* hkClass_ctor(hkClass* self, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                       const hkClass** implementedInterfaces, int numImplementedInterfaces,
                       const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                       int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, uint32_t describedVersion);

// Dynamic initializer: builds the reflection class for hkcdDynamicTreeBalanceMetric (no parent, no members, 1 byte).
void init_hkcdDynamicTreeBalanceMetricClass()
{
    hkClass_ctor(&hkcdDynamicTreeBalanceMetricClass, "hkcdDynamicTreeBalanceMetric", 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// @f4 0x142ae9890  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeMetricsReflection.cpp:158
namespace ns_init_hkcdDynamicTreeCentroidMetricClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdDynamicTreeCentroidMetricClass;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeCentroidMetric"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeCentroidMetric()
{
    hkClass_ctor(&hkcdDynamicTreeCentroidMetricClass, "hkcdDynamicTreeCentroidMetric", 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeCentroidMetricClass
