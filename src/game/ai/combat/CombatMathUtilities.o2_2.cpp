// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <string.h>
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <new>
#include <type_traits>
#include "shared/BoundFlags.h"
#include "shared/Point3.h"
#include "shared/QueryFlags.h"
#include "shared/Segment.h"
#include "shared/SegmentSource.h"
#include "shared/Vector3.h"
#include "types/BGSLoadGameBuffer.h"

// @f4 0x140987140  game/ai/combat/CombatMathUtilities.cpp:2159
namespace ns_CombatMathUtilities_InitializeShapes_CombatMathUtilities_Box {
namespace BSCRC32 {
enum ForceCaseMode {
    kForceCaseNone = 0
};
uint32_t GenerateCRC(uint32_t& a_crc, const char* __restrict a_str, ForceCaseMode a_mode, uint32_t a_init);
}  // namespace BSCRC32

extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box;

namespace CombatMathUtilities {

class Point;
class Sphere;
class Capsule;
class Cone;
class AABB;
class Box;
class HalfSpace;

template <class T>
class SweptShape {};

typedef void (*ShapeHookFn)();

struct ShapeTypeEntry {
    uint32_t crc;
    uint32_t flags;
    ShapeHookFn fn08;
    ShapeHookFn fn10;
    ShapeHookFn fn18;
    ShapeHookFn fn20;
    ShapeHookFn fn28;
    ShapeHookFn fn30;
    uint64_t extra;
};

template <class T>
void InitializeShape(const char* apName);

template <class T1, class T2>
void InitDispatchTable();

template <class T>
void InitializeShapes(const char* apName);

}  // namespace CombatMathUtilities

extern "C" CombatMathUtilities::ShapeTypeEntry* CombatMathUtilities_pShapeDataArray;

extern "C" void CombatMathUtilities_GetShapeLocation_SweptShape_Box_2();
extern "C" void CombatMathUtilities_SetShapeLocation_Box_2();
extern "C" void CombatMathUtilities_CalculateLineIntersection_SweptShape_Box_2();
extern "C" void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Box_2();
extern "C" void CombatMathUtilities_SaveShape_Box_2();
extern "C" void CombatMathUtilities_LoadShape_Box_2();

extern "C" void CombatMathUtilities_GetShapeLocation_SweptShape_Box();
extern "C" void CombatMathUtilities_SetShapeLocation_Box();
extern "C" void CombatMathUtilities_CalculateLineIntersection_SweptShape_Box();
extern "C" void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Box();
extern "C" void CombatMathUtilities_SaveShape_Box();
extern "C" void CombatMathUtilities_LoadShape_Box();

namespace CombatMathUtilities {

// src: PC_PDB_2019 0x140987140
template <>
void InitializeShapes<Box>(const char* apName) {
    InitializeShape<Box>(apName);

    char psweptName[260] = "Swept ";
    strcat_s(psweptName, sizeof(psweptName), apName);
    InitDispatchTable<SweptShape<Box>, Point>();
    InitDispatchTable<SweptShape<Box>, Sphere>();
    InitDispatchTable<SweptShape<Box>, Capsule>();
    InitDispatchTable<SweptShape<Box>, Cone>();
    InitDispatchTable<SweptShape<Box>, AABB>();
    InitDispatchTable<SweptShape<Box>, Box>();
    InitDispatchTable<SweptShape<Box>, HalfSpace>();

    ShapeTypeEntry& desc1 = CombatMathUtilities_pShapeDataArray[CombatMathUtilities_ShapeT_uiShapeType_Box_2];
    BSCRC32::GenerateCRC(desc1.crc, psweptName, BSCRC32::kForceCaseNone, 0);
    desc1.fn08 = &CombatMathUtilities_GetShapeLocation_SweptShape_Box_2;
    desc1.fn10 = &CombatMathUtilities_SetShapeLocation_Box_2;
    desc1.fn18 = &CombatMathUtilities_CalculateLineIntersection_SweptShape_Box_2;
    desc1.fn20 = &CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Box_2;
    desc1.fn28 = &CombatMathUtilities_SaveShape_Box_2;
    desc1.fn30 = &CombatMathUtilities_LoadShape_Box_2;

    char psweptName2[260] = "Swept2x ";
    strcat_s(psweptName2, sizeof(psweptName2), apName);
    InitDispatchTable<SweptShape<SweptShape<Box> >, Point>();
    InitDispatchTable<SweptShape<SweptShape<Box> >, Sphere>();
    InitDispatchTable<SweptShape<SweptShape<Box> >, Capsule>();
    InitDispatchTable<SweptShape<SweptShape<Box> >, Cone>();
    InitDispatchTable<SweptShape<SweptShape<Box> >, AABB>();
    InitDispatchTable<SweptShape<SweptShape<Box> >, Box>();
    InitDispatchTable<SweptShape<SweptShape<Box> >, HalfSpace>();

    ShapeTypeEntry& desc2 = CombatMathUtilities_pShapeDataArray[CombatMathUtilities_ShapeT_uiShapeType_Box];
    BSCRC32::GenerateCRC(desc2.crc, psweptName2, BSCRC32::kForceCaseNone, 0);
    desc2.fn08 = &CombatMathUtilities_GetShapeLocation_SweptShape_Box;
    desc2.fn10 = &CombatMathUtilities_SetShapeLocation_Box;
    desc2.fn18 = &CombatMathUtilities_CalculateLineIntersection_SweptShape_Box;
    desc2.fn20 = &CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Box;
    desc2.fn28 = &CombatMathUtilities_SaveShape_Box;
    desc2.fn30 = &CombatMathUtilities_LoadShape_Box;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_InitializeShapes_CombatMathUtilities_Box

// @f4 0x140987310  game/ai/combat/CombatMathUtilities.cpp:2159
namespace ns_CombatMathUtilities_InitializeShapes_CombatMathUtilities_Capsule {
namespace BSCRC32 {
enum ForceCaseMode {
    kForceCaseNone = 0
};
uint32_t GenerateCRC(uint32_t& a_crc, const char* __restrict a_str, ForceCaseMode a_mode, uint32_t a_init);
}  // namespace BSCRC32

extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

namespace CombatMathUtilities {

class Point;
class Sphere;
class Capsule;
class Cone;
class AABB;
class Box;
class HalfSpace;

template <class T>
class SweptShape {};

typedef void (*ShapeHookFn)();

struct ShapeTypeEntry {
    uint32_t crc;
    uint32_t flags;
    ShapeHookFn fn08;
    ShapeHookFn fn10;
    ShapeHookFn fn18;
    ShapeHookFn fn20;
    ShapeHookFn fn28;
    ShapeHookFn fn30;
    uint64_t extra;
};

template <class T>
void InitializeShape(const char* apName);

template <class T1, class T2>
void InitDispatchTable();

template <class T>
void InitializeShapes(const char* apName);

}  // namespace CombatMathUtilities

extern "C" CombatMathUtilities::ShapeTypeEntry* CombatMathUtilities_pShapeDataArray;

extern "C" void CombatMathUtilities_GetShapeLocation_SweptShape_Capsule_2();
extern "C" void CombatMathUtilities_SetShapeLocation_Capsule_2();
extern "C" void CombatMathUtilities_CalculateLineIntersection_SweptShape_Capsule_2();
extern "C" void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Capsule_2();
extern "C" void CombatMathUtilities_SaveShape_Capsule_2();
extern "C" void CombatMathUtilities_LoadShape_Capsule_2();

extern "C" void CombatMathUtilities_GetShapeLocation_SweptShape_Capsule();
extern "C" void CombatMathUtilities_SetShapeLocation_Capsule();
extern "C" void CombatMathUtilities_CalculateLineIntersection_SweptShape_Capsule();
extern "C" void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Capsule();
extern "C" void CombatMathUtilities_SaveShape_Capsule();
extern "C" void CombatMathUtilities_LoadShape_Capsule();

namespace CombatMathUtilities {

// src: PC_PDB_2019 0x140987310
template <>
void InitializeShapes<Capsule>(const char* apName) {
    InitializeShape<Capsule>(apName);

    char psweptName[260] = "Swept ";
    strcat_s(psweptName, sizeof(psweptName), apName);
    InitDispatchTable<SweptShape<Capsule>, Point>();
    InitDispatchTable<SweptShape<Capsule>, Sphere>();
    InitDispatchTable<SweptShape<Capsule>, Capsule>();
    InitDispatchTable<SweptShape<Capsule>, Cone>();
    InitDispatchTable<SweptShape<Capsule>, AABB>();
    InitDispatchTable<SweptShape<Capsule>, Box>();
    InitDispatchTable<SweptShape<Capsule>, HalfSpace>();

    ShapeTypeEntry& desc1 = CombatMathUtilities_pShapeDataArray[CombatMathUtilities_ShapeT_uiShapeType_Capsule];
    BSCRC32::GenerateCRC(desc1.crc, psweptName, BSCRC32::kForceCaseNone, 0);
    desc1.fn08 = &CombatMathUtilities_GetShapeLocation_SweptShape_Capsule_2;
    desc1.fn10 = &CombatMathUtilities_SetShapeLocation_Capsule_2;
    desc1.fn18 = &CombatMathUtilities_CalculateLineIntersection_SweptShape_Capsule_2;
    desc1.fn20 = &CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Capsule_2;
    desc1.fn28 = &CombatMathUtilities_SaveShape_Capsule_2;
    desc1.fn30 = &CombatMathUtilities_LoadShape_Capsule_2;

    char psweptName2[260] = "Swept2x ";
    strcat_s(psweptName2, sizeof(psweptName2), apName);
    InitDispatchTable<SweptShape<SweptShape<Capsule> >, Point>();
    InitDispatchTable<SweptShape<SweptShape<Capsule> >, Sphere>();
    InitDispatchTable<SweptShape<SweptShape<Capsule> >, Capsule>();
    InitDispatchTable<SweptShape<SweptShape<Capsule> >, Cone>();
    InitDispatchTable<SweptShape<SweptShape<Capsule> >, AABB>();
    InitDispatchTable<SweptShape<SweptShape<Capsule> >, Box>();
    InitDispatchTable<SweptShape<SweptShape<Capsule> >, HalfSpace>();

    ShapeTypeEntry& desc2 = CombatMathUtilities_pShapeDataArray[CombatMathUtilities_ShapeT_uiShapeType_Capsule_2];
    BSCRC32::GenerateCRC(desc2.crc, psweptName2, BSCRC32::kForceCaseNone, 0);
    desc2.fn08 = &CombatMathUtilities_GetShapeLocation_SweptShape_Capsule;
    desc2.fn10 = &CombatMathUtilities_SetShapeLocation_Capsule;
    desc2.fn18 = &CombatMathUtilities_CalculateLineIntersection_SweptShape_Capsule;
    desc2.fn20 = &CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Capsule;
    desc2.fn28 = &CombatMathUtilities_SaveShape_Capsule;
    desc2.fn30 = &CombatMathUtilities_LoadShape_Capsule;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_InitializeShapes_CombatMathUtilities_Capsule

// @f4 0x1409874e0  game/ai/combat/CombatMathUtilities.cpp:2159
namespace ns_CombatMathUtilities_InitializeShapes_CombatMathUtilities_Cone {
namespace BSCRC32 {
enum ForceCaseMode {
    kForceCaseNone = 0
};
uint32_t GenerateCRC(uint32_t& a_crc, const char* __restrict a_str, ForceCaseMode a_mode, uint32_t a_init);
}  // namespace BSCRC32

extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

namespace CombatMathUtilities {

class Point;
class Sphere;
class Capsule;
class Cone;
class AABB;
class Box;
class HalfSpace;

template <class T>
class SweptShape {};

typedef void (*ShapeHookFn)();

struct ShapeTypeEntry {
    uint32_t crc;
    uint32_t flags;
    ShapeHookFn fn08;
    ShapeHookFn fn10;
    ShapeHookFn fn18;
    ShapeHookFn fn20;
    ShapeHookFn fn28;
    ShapeHookFn fn30;
    uint64_t extra;
};

template <class T>
void InitializeShape(const char* apName);

template <class T1, class T2>
void InitDispatchTable();

template <class T>
void InitializeShapes(const char* apName);

}  // namespace CombatMathUtilities

extern "C" CombatMathUtilities::ShapeTypeEntry* CombatMathUtilities_pShapeDataArray;

extern "C" void CombatMathUtilities_GetShapeLocation_SweptShape_Cone_2();
extern "C" void CombatMathUtilities_SetShapeLocation_Cone_2();
extern "C" void CombatMathUtilities_CalculateLineIntersection_SweptShape_Cone_2();
extern "C" void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Cone_2();
extern "C" void CombatMathUtilities_SaveShape_Cone_2();
extern "C" void CombatMathUtilities_LoadShape_Cone_2();

extern "C" void CombatMathUtilities_GetShapeLocation_SweptShape_Cone();
extern "C" void CombatMathUtilities_SetShapeLocation_Cone();
extern "C" void CombatMathUtilities_CalculateLineIntersection_SweptShape_Cone();
extern "C" void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Cone();
extern "C" void CombatMathUtilities_SaveShape_Cone();
extern "C" void CombatMathUtilities_LoadShape_Cone();

namespace CombatMathUtilities {

// src: PC_PDB_2019 0x1409874e0
template <>
void InitializeShapes<Cone>(const char* apName) {
    InitializeShape<Cone>(apName);

    char psweptName[260] = "Swept ";
    strcat_s(psweptName, sizeof(psweptName), apName);
    InitDispatchTable<SweptShape<Cone>, Point>();
    InitDispatchTable<SweptShape<Cone>, Sphere>();
    InitDispatchTable<SweptShape<Cone>, Capsule>();
    InitDispatchTable<SweptShape<Cone>, Cone>();
    InitDispatchTable<SweptShape<Cone>, AABB>();
    InitDispatchTable<SweptShape<Cone>, Box>();
    InitDispatchTable<SweptShape<Cone>, HalfSpace>();

    ShapeTypeEntry& desc1 = CombatMathUtilities_pShapeDataArray[CombatMathUtilities_ShapeT_uiShapeType_Cone];
    BSCRC32::GenerateCRC(desc1.crc, psweptName, BSCRC32::kForceCaseNone, 0);
    desc1.fn08 = &CombatMathUtilities_GetShapeLocation_SweptShape_Cone_2;
    desc1.fn10 = &CombatMathUtilities_SetShapeLocation_Cone_2;
    desc1.fn18 = &CombatMathUtilities_CalculateLineIntersection_SweptShape_Cone_2;
    desc1.fn20 = &CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Cone_2;
    desc1.fn28 = &CombatMathUtilities_SaveShape_Cone_2;
    desc1.fn30 = &CombatMathUtilities_LoadShape_Cone_2;

    char psweptName2[260] = "Swept2x ";
    strcat_s(psweptName2, sizeof(psweptName2), apName);
    InitDispatchTable<SweptShape<SweptShape<Cone> >, Point>();
    InitDispatchTable<SweptShape<SweptShape<Cone> >, Sphere>();
    InitDispatchTable<SweptShape<SweptShape<Cone> >, Capsule>();
    InitDispatchTable<SweptShape<SweptShape<Cone> >, Cone>();
    InitDispatchTable<SweptShape<SweptShape<Cone> >, AABB>();
    InitDispatchTable<SweptShape<SweptShape<Cone> >, Box>();
    InitDispatchTable<SweptShape<SweptShape<Cone> >, HalfSpace>();

    ShapeTypeEntry& desc2 = CombatMathUtilities_pShapeDataArray[CombatMathUtilities_ShapeT_uiShapeType_Cone_2];
    BSCRC32::GenerateCRC(desc2.crc, psweptName2, BSCRC32::kForceCaseNone, 0);
    desc2.fn08 = &CombatMathUtilities_GetShapeLocation_SweptShape_Cone;
    desc2.fn10 = &CombatMathUtilities_SetShapeLocation_Cone;
    desc2.fn18 = &CombatMathUtilities_CalculateLineIntersection_SweptShape_Cone;
    desc2.fn20 = &CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Cone;
    desc2.fn28 = &CombatMathUtilities_SaveShape_Cone;
    desc2.fn30 = &CombatMathUtilities_LoadShape_Cone;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_InitializeShapes_CombatMathUtilities_Cone

// @f4 0x1409876b0  game/ai/combat/CombatMathUtilities.cpp:2159
namespace ns_CombatMathUtilities_InitializeShapes_CombatMathUtilities_HalfSpace {
namespace BSCRC32 {
enum ForceCaseMode {
    kForceCaseNone = 0
};
uint32_t GenerateCRC(uint32_t& a_crc, const char* __restrict a_str, ForceCaseMode a_mode, uint32_t a_init);
}  // namespace BSCRC32

extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;

namespace CombatMathUtilities {

class Point;
class Sphere;
class Capsule;
class Cone;
class AABB;
class Box;
class HalfSpace;

template <class T>
class SweptShape {};

typedef void (*ShapeHookFn)();

struct ShapeTypeEntry {
    uint32_t crc;
    uint32_t flags;
    ShapeHookFn fn08;
    ShapeHookFn fn10;
    ShapeHookFn fn18;
    ShapeHookFn fn20;
    ShapeHookFn fn28;
    ShapeHookFn fn30;
    uint64_t extra;
};

template <class T>
void InitializeShape(const char* apName);

template <class T1, class T2>
void InitDispatchTable();

template <class T>
void InitializeShapes(const char* apName);

}  // namespace CombatMathUtilities

extern "C" CombatMathUtilities::ShapeTypeEntry* CombatMathUtilities_pShapeDataArray;

extern "C" void CombatMathUtilities_GetShapeLocation_SweptShape_HalfSpace_2();
extern "C" void CombatMathUtilities_SetShapeLocation_HalfSpace_2();
extern "C" void CombatMathUtilities_CalculateLineIntersection_SweptShape_HalfSpace_2();
extern "C" void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_HalfSpace_2();
extern "C" void CombatMathUtilities_SaveShape_HalfSpace_2();
extern "C" void CombatMathUtilities_LoadShape_HalfSpace_2();

extern "C" void CombatMathUtilities_GetShapeLocation_SweptShape_HalfSpace();
extern "C" void CombatMathUtilities_SetShapeLocation_HalfSpace();
extern "C" void CombatMathUtilities_CalculateLineIntersection_SweptShape_HalfSpace();
extern "C" void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_HalfSpace();
extern "C" void CombatMathUtilities_SaveShape_HalfSpace();
extern "C" void CombatMathUtilities_LoadShape_HalfSpace();

namespace CombatMathUtilities {

// src: PC_PDB_2019 0x1409876b0
template <>
void InitializeShapes<HalfSpace>(const char* apName) {
    InitializeShape<HalfSpace>(apName);

    char psweptName[260] = "Swept ";
    strcat_s(psweptName, sizeof(psweptName), apName);
    InitDispatchTable<SweptShape<HalfSpace>, Point>();
    InitDispatchTable<SweptShape<HalfSpace>, Sphere>();
    InitDispatchTable<SweptShape<HalfSpace>, Capsule>();
    InitDispatchTable<SweptShape<HalfSpace>, Cone>();
    InitDispatchTable<SweptShape<HalfSpace>, AABB>();
    InitDispatchTable<SweptShape<HalfSpace>, Box>();
    InitDispatchTable<SweptShape<HalfSpace>, HalfSpace>();

    ShapeTypeEntry& desc1 = CombatMathUtilities_pShapeDataArray[CombatMathUtilities_ShapeT_uiShapeType_HalfSpace];
    BSCRC32::GenerateCRC(desc1.crc, psweptName, BSCRC32::kForceCaseNone, 0);
    desc1.fn08 = &CombatMathUtilities_GetShapeLocation_SweptShape_HalfSpace_2;
    desc1.fn10 = &CombatMathUtilities_SetShapeLocation_HalfSpace_2;
    desc1.fn18 = &CombatMathUtilities_CalculateLineIntersection_SweptShape_HalfSpace_2;
    desc1.fn20 = &CombatMathUtilities_CalculateSegmentIntersection_SweptShape_HalfSpace_2;
    desc1.fn28 = &CombatMathUtilities_SaveShape_HalfSpace_2;
    desc1.fn30 = &CombatMathUtilities_LoadShape_HalfSpace_2;

    char psweptName2[260] = "Swept2x ";
    strcat_s(psweptName2, sizeof(psweptName2), apName);
    InitDispatchTable<SweptShape<SweptShape<HalfSpace> >, Point>();
    InitDispatchTable<SweptShape<SweptShape<HalfSpace> >, Sphere>();
    InitDispatchTable<SweptShape<SweptShape<HalfSpace> >, Capsule>();
    InitDispatchTable<SweptShape<SweptShape<HalfSpace> >, Cone>();
    InitDispatchTable<SweptShape<SweptShape<HalfSpace> >, AABB>();
    InitDispatchTable<SweptShape<SweptShape<HalfSpace> >, Box>();
    InitDispatchTable<SweptShape<SweptShape<HalfSpace> >, HalfSpace>();

    ShapeTypeEntry& desc2 = CombatMathUtilities_pShapeDataArray[CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2];
    BSCRC32::GenerateCRC(desc2.crc, psweptName2, BSCRC32::kForceCaseNone, 0);
    desc2.fn08 = &CombatMathUtilities_GetShapeLocation_SweptShape_HalfSpace;
    desc2.fn10 = &CombatMathUtilities_SetShapeLocation_HalfSpace;
    desc2.fn18 = &CombatMathUtilities_CalculateLineIntersection_SweptShape_HalfSpace;
    desc2.fn20 = &CombatMathUtilities_CalculateSegmentIntersection_SweptShape_HalfSpace;
    desc2.fn28 = &CombatMathUtilities_SaveShape_HalfSpace;
    desc2.fn30 = &CombatMathUtilities_LoadShape_HalfSpace;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_InitializeShapes_CombatMathUtilities_HalfSpace

// @f4 0x140987880  game/ai/combat/CombatMathUtilities.cpp:2159
namespace ns_CombatMathUtilities_InitializeShapes_CombatMathUtilities_Point {
namespace BSCRC32 {
enum ForceCaseMode {
    kForceCaseNone = 0
};
uint32_t GenerateCRC(uint32_t& a_crc, const char* __restrict a_str, ForceCaseMode a_mode, uint32_t a_init);
}  // namespace BSCRC32

extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Point;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

namespace CombatMathUtilities {

class Point;
class Sphere;
class Capsule;
class Cone;
class AABB;
class Box;
class HalfSpace;

template <class T>
class SweptShape {};

typedef void (*ShapeHookFn)();

struct ShapeTypeEntry {
    uint32_t crc;
    uint32_t flags;
    ShapeHookFn fn08;
    ShapeHookFn fn10;
    ShapeHookFn fn18;
    ShapeHookFn fn20;
    ShapeHookFn fn28;
    ShapeHookFn fn30;
    uint64_t extra;
};

template <class T>
void InitializeShape(const char* apName);

template <class T1, class T2>
void InitDispatchTable();

template <class T>
void InitializeShapes(const char* apName);

}  // namespace CombatMathUtilities

extern "C" CombatMathUtilities::ShapeTypeEntry* CombatMathUtilities_pShapeDataArray;

extern "C" void CombatMathUtilities_GetShapeLocation_SweptShape_Point_2();
extern "C" void CombatMathUtilities_SetShapeLocation_Point_2();
extern "C" void CombatMathUtilities_CalculateLineIntersection_SweptShape_Point_2();
extern "C" void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Point_2();
extern "C" void CombatMathUtilities_SaveShape_Point_2();
extern "C" void CombatMathUtilities_LoadShape_Point_2();

extern "C" void CombatMathUtilities_GetShapeLocation_SweptShape_Point();
extern "C" void CombatMathUtilities_SetShapeLocation_Point();
extern "C" void CombatMathUtilities_CalculateLineIntersection_SweptShape_Point();
extern "C" void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Point();
extern "C" void CombatMathUtilities_SaveShape_Point();
extern "C" void CombatMathUtilities_LoadShape_Point();

namespace CombatMathUtilities {

// src: PC_PDB_2019 0x140987880
template <>
void InitializeShapes<Point>(const char* apName) {
    InitializeShape<Point>(apName);

    char psweptName[260] = "Swept ";
    strcat_s(psweptName, sizeof(psweptName), apName);
    InitDispatchTable<SweptShape<Point>, Point>();
    InitDispatchTable<SweptShape<Point>, Sphere>();
    InitDispatchTable<SweptShape<Point>, Capsule>();
    InitDispatchTable<SweptShape<Point>, Cone>();
    InitDispatchTable<SweptShape<Point>, AABB>();
    InitDispatchTable<SweptShape<Point>, Box>();
    InitDispatchTable<SweptShape<Point>, HalfSpace>();

    ShapeTypeEntry& desc1 = CombatMathUtilities_pShapeDataArray[CombatMathUtilities_ShapeT_uiShapeType_Point];
    BSCRC32::GenerateCRC(desc1.crc, psweptName, BSCRC32::kForceCaseNone, 0);
    desc1.fn08 = &CombatMathUtilities_GetShapeLocation_SweptShape_Point_2;
    desc1.fn10 = &CombatMathUtilities_SetShapeLocation_Point_2;
    desc1.fn18 = &CombatMathUtilities_CalculateLineIntersection_SweptShape_Point_2;
    desc1.fn20 = &CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Point_2;
    desc1.fn28 = &CombatMathUtilities_SaveShape_Point_2;
    desc1.fn30 = &CombatMathUtilities_LoadShape_Point_2;

    char psweptName2[260] = "Swept2x ";
    strcat_s(psweptName2, sizeof(psweptName2), apName);
    InitDispatchTable<SweptShape<SweptShape<Point> >, Point>();
    InitDispatchTable<SweptShape<SweptShape<Point> >, Sphere>();
    InitDispatchTable<SweptShape<SweptShape<Point> >, Capsule>();
    InitDispatchTable<SweptShape<SweptShape<Point> >, Cone>();
    InitDispatchTable<SweptShape<SweptShape<Point> >, AABB>();
    InitDispatchTable<SweptShape<SweptShape<Point> >, Box>();
    InitDispatchTable<SweptShape<SweptShape<Point> >, HalfSpace>();

    ShapeTypeEntry& desc2 = CombatMathUtilities_pShapeDataArray[CombatMathUtilities_ShapeT_uiShapeType_Point_2];
    BSCRC32::GenerateCRC(desc2.crc, psweptName2, BSCRC32::kForceCaseNone, 0);
    desc2.fn08 = &CombatMathUtilities_GetShapeLocation_SweptShape_Point;
    desc2.fn10 = &CombatMathUtilities_SetShapeLocation_Point;
    desc2.fn18 = &CombatMathUtilities_CalculateLineIntersection_SweptShape_Point;
    desc2.fn20 = &CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Point;
    desc2.fn28 = &CombatMathUtilities_SaveShape_Point;
    desc2.fn30 = &CombatMathUtilities_LoadShape_Point;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_InitializeShapes_CombatMathUtilities_Point

// @f4 0x140987a50  game/ai/combat/CombatMathUtilities.cpp:2159
namespace ns_CombatMathUtilities_InitializeShapes_CombatMathUtilities_Sphere {
namespace BSCRC32 {
enum ForceCaseMode {
    kForceCaseNone = 0
};
uint32_t GenerateCRC(uint32_t& a_crc, const char* __restrict a_str, ForceCaseMode a_mode, uint32_t a_init);
}  // namespace BSCRC32

extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Sphere;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;

namespace CombatMathUtilities {

class Point;
class Sphere;
class Capsule;
class Cone;
class AABB;
class Box;
class HalfSpace;

template <class T>
class SweptShape {};

typedef void (*ShapeHookFn)();

struct ShapeTypeEntry {
    uint32_t crc;
    uint32_t flags;
    ShapeHookFn fn08;
    ShapeHookFn fn10;
    ShapeHookFn fn18;
    ShapeHookFn fn20;
    ShapeHookFn fn28;
    ShapeHookFn fn30;
    uint64_t extra;
};

template <class T>
void InitializeShape(const char* apName);

template <class T1, class T2>
void InitDispatchTable();

template <class T>
void InitializeShapes(const char* apName);

}  // namespace CombatMathUtilities

extern "C" CombatMathUtilities::ShapeTypeEntry* CombatMathUtilities_pShapeDataArray;

extern "C" void CombatMathUtilities_GetShapeLocation_SweptShape_Sphere_2();
extern "C" void CombatMathUtilities_SetShapeLocation_Sphere_2();
extern "C" void CombatMathUtilities_CalculateLineIntersection_SweptShape_Sphere_2();
extern "C" void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Sphere_2();
extern "C" void CombatMathUtilities_SaveShape_Sphere_2();
extern "C" void CombatMathUtilities_LoadShape_Sphere_2();

extern "C" void CombatMathUtilities_GetShapeLocation_SweptShape_Sphere();
extern "C" void CombatMathUtilities_SetShapeLocation_Sphere();
extern "C" void CombatMathUtilities_CalculateLineIntersection_SweptShape_Sphere();
extern "C" void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Sphere();
extern "C" void CombatMathUtilities_SaveShape_Sphere();
extern "C" void CombatMathUtilities_LoadShape_Sphere();

namespace CombatMathUtilities {

// src: PC_PDB_2019 0x140987a50
template <>
void InitializeShapes<Sphere>(const char* apName) {
    InitializeShape<Sphere>(apName);

    char psweptName[260] = "Swept ";
    strcat_s(psweptName, sizeof(psweptName), apName);
    InitDispatchTable<SweptShape<Sphere>, Point>();
    InitDispatchTable<SweptShape<Sphere>, Sphere>();
    InitDispatchTable<SweptShape<Sphere>, Capsule>();
    InitDispatchTable<SweptShape<Sphere>, Cone>();
    InitDispatchTable<SweptShape<Sphere>, AABB>();
    InitDispatchTable<SweptShape<Sphere>, Box>();
    InitDispatchTable<SweptShape<Sphere>, HalfSpace>();

    ShapeTypeEntry& desc1 = CombatMathUtilities_pShapeDataArray[CombatMathUtilities_ShapeT_uiShapeType_Sphere];
    BSCRC32::GenerateCRC(desc1.crc, psweptName, BSCRC32::kForceCaseNone, 0);
    desc1.fn08 = &CombatMathUtilities_GetShapeLocation_SweptShape_Sphere_2;
    desc1.fn10 = &CombatMathUtilities_SetShapeLocation_Sphere_2;
    desc1.fn18 = &CombatMathUtilities_CalculateLineIntersection_SweptShape_Sphere_2;
    desc1.fn20 = &CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Sphere_2;
    desc1.fn28 = &CombatMathUtilities_SaveShape_Sphere_2;
    desc1.fn30 = &CombatMathUtilities_LoadShape_Sphere_2;

    char psweptName2[260] = "Swept2x ";
    strcat_s(psweptName2, sizeof(psweptName2), apName);
    InitDispatchTable<SweptShape<SweptShape<Sphere> >, Point>();
    InitDispatchTable<SweptShape<SweptShape<Sphere> >, Sphere>();
    InitDispatchTable<SweptShape<SweptShape<Sphere> >, Capsule>();
    InitDispatchTable<SweptShape<SweptShape<Sphere> >, Cone>();
    InitDispatchTable<SweptShape<SweptShape<Sphere> >, AABB>();
    InitDispatchTable<SweptShape<SweptShape<Sphere> >, Box>();
    InitDispatchTable<SweptShape<SweptShape<Sphere> >, HalfSpace>();

    ShapeTypeEntry& desc2 = CombatMathUtilities_pShapeDataArray[CombatMathUtilities_ShapeT_uiShapeType_Sphere_2];
    BSCRC32::GenerateCRC(desc2.crc, psweptName2, BSCRC32::kForceCaseNone, 0);
    desc2.fn08 = &CombatMathUtilities_GetShapeLocation_SweptShape_Sphere;
    desc2.fn10 = &CombatMathUtilities_SetShapeLocation_Sphere;
    desc2.fn18 = &CombatMathUtilities_CalculateLineIntersection_SweptShape_Sphere;
    desc2.fn20 = &CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Sphere;
    desc2.fn28 = &CombatMathUtilities_SaveShape_Sphere;
    desc2.fn30 = &CombatMathUtilities_LoadShape_Sphere;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_InitializeShapes_CombatMathUtilities_Sphere

// @f4 0x140987c20  game/ai/combat/CombatMathUtilities.cpp:2251
namespace ns_CombatMathUtilities_LoadShape_AABB {

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;
};

// src: reasoned name (the shape table's load entry; counterpart of SaveShape<ShapeT>)
// Reads everything behind the common header of the shape, in elements of four bytes.
template <class ShapeT>
void LoadShape(BGSLoadGameBuffer* apLoadGameBuffer, Shape& arShape)
{
    apLoadGameBuffer->LoadDataEndian(&arShape + 1, sizeof(ShapeT) - sizeof(Shape), sizeof(uint32_t));
}

template void LoadShape<SweptShape<SweptShape<AABB> >>(BGSLoadGameBuffer* buffer, Shape& shape);

}
}   // namespace ns_CombatMathUtilities_LoadShape_AABB

// @f4 0x140987c40  game/ai/combat/CombatMathUtilities.cpp:2251
namespace ns_CombatMathUtilities_LoadShape_Box {

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Box : public Shape
{
public:
    NiMatrix3 rotation;
    NiPoint3 origin;
    NiPoint3 extents;
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;
};

// src: reasoned name (the shape table's load entry; counterpart of SaveShape<ShapeT>)
// Reads everything behind the common header of the shape, in elements of four bytes.
template <class ShapeT>
void LoadShape(BGSLoadGameBuffer* apLoadGameBuffer, Shape& arShape)
{
    apLoadGameBuffer->LoadDataEndian(&arShape + 1, sizeof(ShapeT) - sizeof(Shape), sizeof(uint32_t));
}

template void LoadShape<SweptShape<SweptShape<Box> >>(BGSLoadGameBuffer* buffer, Shape& shape);

}
}   // namespace ns_CombatMathUtilities_LoadShape_Box

// @f4 0x140987c60  game/ai/combat/CombatMathUtilities.cpp:2251
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace ns_CombatMathUtilities_LoadShape_Capsule {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
#endif

void CombatMathUtilities_LoadShape_Capsule(BGSLoadGameBuffer* apLoadGameBuffer, unsigned* arShape)
{
    apLoadGameBuffer->LoadDataEndian(arShape + 1, 64, sizeof(unsigned));
}
}   // namespace ns_CombatMathUtilities_LoadShape_Capsule
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987c80  game/ai/combat/CombatMathUtilities.cpp:2251
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace ns_CombatMathUtilities_LoadShape_Cone {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
#endif

void CombatMathUtilities_LoadShape_Cone(BGSLoadGameBuffer* apLoadGameBuffer, unsigned* arShape)
{
    apLoadGameBuffer->LoadDataEndian(arShape + 1, 68, sizeof(unsigned));
}
}   // namespace ns_CombatMathUtilities_LoadShape_Cone
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987ca0  game/ai/combat/CombatMathUtilities.cpp:2251
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace ns_CombatMathUtilities_LoadShape_HalfSpace {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
#endif

void CombatMathUtilities_LoadShape_HalfSpace(BGSLoadGameBuffer* apLoadGameBuffer, unsigned* arShape)
{
    apLoadGameBuffer->LoadDataEndian(arShape + 1, 60, sizeof(unsigned));
}
}   // namespace ns_CombatMathUtilities_LoadShape_HalfSpace
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987cc0  game/ai/combat/CombatMathUtilities.cpp:2251
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace ns_CombatMathUtilities_LoadShape_Point {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
#endif

void CombatMathUtilities_LoadShape_Point(BGSLoadGameBuffer* apLoadGameBuffer, unsigned* arShape)
{
    apLoadGameBuffer->LoadDataEndian(arShape + 1, 44, sizeof(unsigned));
}
}   // namespace ns_CombatMathUtilities_LoadShape_Point
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987ce0  game/ai/combat/CombatMathUtilities.cpp:2251
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace ns_CombatMathUtilities_LoadShape_Sphere {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
#endif

void CombatMathUtilities_LoadShape_Sphere(BGSLoadGameBuffer* apLoadGameBuffer, unsigned* arShape)
{
    apLoadGameBuffer->LoadDataEndian(arShape + 1, 48, sizeof(unsigned));
}
}   // namespace ns_CombatMathUtilities_LoadShape_Sphere
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987d00  game/ai/combat/CombatMathUtilities.cpp:2251
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
#endif

void CombatMathUtilities_LoadShape_AABB_2(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 40, sizeof(unsigned));
}
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987d20  game/ai/combat/CombatMathUtilities.cpp:2251
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace ns_CombatMathUtilities_LoadShape_Box_2 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
#endif

void CombatMathUtilities_LoadShape_Box_2(BGSLoadGameBuffer* apLoadGameBuffer, unsigned* arShape)
{
    apLoadGameBuffer->LoadDataEndian(arShape + 1, 124, sizeof(unsigned));
}
}   // namespace ns_CombatMathUtilities_LoadShape_Box_2
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987d40  game/ai/combat/CombatMathUtilities.cpp:2251
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace ns_CombatMathUtilities_LoadShape_Capsule_2 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
#endif

void CombatMathUtilities_LoadShape_Capsule_2(BGSLoadGameBuffer* apLoadGameBuffer, unsigned* arShape)
{
    apLoadGameBuffer->LoadDataEndian(arShape + 1, 48, sizeof(unsigned));
}
}   // namespace ns_CombatMathUtilities_LoadShape_Capsule_2
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987d60  game/ai/combat/CombatMathUtilities.cpp:2251
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace ns_CombatMathUtilities_LoadShape_Cone_2 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
#endif

void CombatMathUtilities_LoadShape_Cone_2(BGSLoadGameBuffer* apLoadGameBuffer, unsigned* arShape)
{
    apLoadGameBuffer->LoadDataEndian(arShape + 1, 52, sizeof(unsigned));
}
}   // namespace ns_CombatMathUtilities_LoadShape_Cone_2
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987d80  game/ai/combat/CombatMathUtilities.cpp:2251
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace ns_CombatMathUtilities_LoadShape_HalfSpace_2 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
#endif

void CombatMathUtilities_LoadShape_HalfSpace_2(BGSLoadGameBuffer* apLoadGameBuffer, unsigned* arShape)
{
    apLoadGameBuffer->LoadDataEndian(arShape + 1, 44, sizeof(unsigned));
}
}   // namespace ns_CombatMathUtilities_LoadShape_HalfSpace_2
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987da0  game/ai/combat/CombatMathUtilities.cpp:2251
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace ns_CombatMathUtilities_LoadShape_Point_2 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
#endif

void CombatMathUtilities_LoadShape_Point_2(BGSLoadGameBuffer* apLoadGameBuffer, unsigned* arShape)
{
    apLoadGameBuffer->LoadDataEndian(arShape + 1, 28, sizeof(unsigned));
}
}   // namespace ns_CombatMathUtilities_LoadShape_Point_2
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987dc0  game/ai/combat/CombatMathUtilities.cpp:2251
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace ns_CombatMathUtilities_LoadShape_Sphere_2 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
#endif

void CombatMathUtilities_LoadShape_Sphere_2(BGSLoadGameBuffer* apLoadGameBuffer, unsigned* arShape)
{
    apLoadGameBuffer->LoadDataEndian(arShape + 1, 32, sizeof(unsigned));
}
}   // namespace ns_CombatMathUtilities_LoadShape_Sphere_2
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987de0  game/ai/combat/CombatMathUtilities.cpp:2251
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
#endif

void CombatMathUtilities_LoadShape_CombatMathUtilities_AABB(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 24, sizeof(unsigned));
}
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987e00  game/ai/combat/CombatMathUtilities.cpp:2251
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
#endif

void CombatMathUtilities_LoadShape_CombatMathUtilities_Box(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 92, sizeof(unsigned));
}
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987e20  game/ai/combat/CombatMathUtilities.cpp:2251
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
#endif

void CombatMathUtilities_LoadShape_CombatMathUtilities_Capsule(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 32, sizeof(unsigned));
}
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987e40  game/ai/combat/CombatMathUtilities.cpp:2251
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
#endif

void CombatMathUtilities_LoadShape_CombatMathUtilities_Cone(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 36, sizeof(unsigned));
}
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987e60  game/ai/combat/CombatMathUtilities.cpp:2251
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
#endif

void CombatMathUtilities_LoadShape_CombatMathUtilities_HalfSpace(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 28, sizeof(unsigned));
}
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987e80  game/ai/combat/CombatMathUtilities.cpp:2251
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
#endif

void CombatMathUtilities_LoadShape_CombatMathUtilities_Point(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 12, sizeof(unsigned));
}
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987ea0  game/ai/combat/CombatMathUtilities.cpp:2251
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
#endif

void CombatMathUtilities_LoadShape_CombatMathUtilities_Sphere(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 16, sizeof(unsigned));
}
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987ec0  bscore/bstarrayalg.h:428
namespace ns_RemoveAllEqual_CombatMathUtilities {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity : 31;     // 0x00
    uint32_t isLocal : 1;       // bit 31: elements stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct Element
{
    char data[0xa0];
};

typedef bool (*ElementPredicate)(Element* element, uint16_t key);

struct ElementArray : public BSTSmallArrayHeapAllocator<0x140>
{
    BSTArrayBase base;          // 0x148

    Element* Data() { return (Element*)(isLocal ? local : heap); }
    Element* begin() { return base.size == 0 ? 0 : Data(); }

    uint32_t RemoveAllEqual_CombatMathUtilities(const uint16_t& key, const ElementPredicate& predicate);
};

// Removes every element the predicate accepts; returns how many were removed.
uint32_t ElementArray::RemoveAllEqual_CombatMathUtilities(const uint16_t& arValue, const ElementPredicate& arFunctor)
{
    uint32_t oldSize = base.size;
    Element* it = begin();
    for (;;) {
        if (it == (base.size == 0 ? 0 : (isLocal ? (Element*)local : (Element*)heap) + base.size))
            break;
        if (arFunctor(it, arValue)) {
            uint32_t index = (uint32_t)(it - (isLocal ? (Element*)local : (Element*)heap));
            if (base.size == 1) {
                if ((isLocal ? local : heap))
                    base.size = 0;
            } else {
                uint32_t count = base.size - index - 1;
                base.MoveItems((isLocal ? local : heap), index, index + 1, count, sizeof(Element));
                --base.size;
            }
            it = base.size == 0 ? 0 : (isLocal ? (Element*)local : (Element*)heap) + index;
        } else {
            ++it;
        }
    }
    return oldSize - base.size;
}
}   // namespace ns_RemoveAllEqual_CombatMathUtilities

// @f4 0x140988040  game/ai/combat/CombatMathUtilities.cpp:2240
namespace ns_CombatMathUtilities_SaveShape_AABB {
void BGSSaveGameBuffer_SaveDataEndian(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x38 and size 4.
void CombatMathUtilities_SaveShape_AABB(void* apSaveGameBuffer, char* arShape)
{
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, arShape + 4, 0x38, 4, 0);
}
}   // namespace ns_CombatMathUtilities_SaveShape_AABB

// @f4 0x140988070  game/ai/combat/CombatMathUtilities.cpp:2240
namespace ns_CombatMathUtilities_SaveShape_Box {
void BGSSaveGameBuffer_SaveDataEndian(void* a1, const char* a2, unsigned int a3, unsigned int a4, unsigned int a5);

void CombatMathUtilities_SaveShape_Box(void* apSaveGameBuffer, const char* arShape) {
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, arShape + 4, 0x9c, 4, 0);
}
}   // namespace ns_CombatMathUtilities_SaveShape_Box

// @f4 0x1409880a0  game/ai/combat/CombatMathUtilities.cpp:2240
namespace ns_CombatMathUtilities_SaveShape_Capsule {
void BGSSaveGameBuffer_SaveDataEndian(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x40 and size 4.
void CombatMathUtilities_SaveShape_Capsule(void* apSaveGameBuffer, char* arShape)
{
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, arShape + 4, 0x40, 4, 0);
}
}   // namespace ns_CombatMathUtilities_SaveShape_Capsule

// @f4 0x1409880d0  game/ai/combat/CombatMathUtilities.cpp:2240
void BGSSaveGameBuffer_SaveDataEndian(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x44 and size 4.
void CombatMathUtilities_SaveShape_Cone(void* object, char* record)
{
    BGSSaveGameBuffer_SaveDataEndian(object, record + 4, 0x44, 4, 0);
}

// @f4 0x140988100  game/ai/combat/CombatMathUtilities.cpp:2240
namespace ns_CombatMathUtilities_SaveShape_HalfSpace {
void BGSSaveGameBuffer_SaveDataEndian(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x3c and size 4.
void CombatMathUtilities_SaveShape_HalfSpace(void* apSaveGameBuffer, char* arShape)
{
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, arShape + 4, 0x3c, 4, 0);
}
}   // namespace ns_CombatMathUtilities_SaveShape_HalfSpace

// @f4 0x140988130  game/ai/combat/CombatMathUtilities.cpp:2240
namespace ns_CombatMathUtilities_SaveShape_Point {
void BGSSaveGameBuffer_SaveDataEndian(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x2c and size 4.
void CombatMathUtilities_SaveShape_Point(void* apSaveGameBuffer, char* arShape)
{
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, arShape + 4, 0x2c, 4, 0);
}
}   // namespace ns_CombatMathUtilities_SaveShape_Point

// @f4 0x140988160  game/ai/combat/CombatMathUtilities.cpp:2240
namespace ns_CombatMathUtilities_SaveShape_Sphere {
void BGSSaveGameBuffer_SaveDataEndian(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x30 and size 4.
void CombatMathUtilities_SaveShape_Sphere(void* apSaveGameBuffer, char* arShape)
{
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, arShape + 4, 0x30, 4, 0);
}
}   // namespace ns_CombatMathUtilities_SaveShape_Sphere

// @f4 0x140988190  game/ai/combat/CombatMathUtilities.cpp:2240
void BGSSaveGameBuffer_SaveDataEndian(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x28 and size 4.
void CombatMathUtilities_SaveShape_AABB_2(void* object, char* record)
{
    BGSSaveGameBuffer_SaveDataEndian(object, record + 4, 0x28, 4, 0);
}

// @f4 0x1409881c0  game/ai/combat/CombatMathUtilities.cpp:2240
namespace ns_CombatMathUtilities_SaveShape_Box_2 {
void BGSSaveGameBuffer_SaveDataEndian(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x7c and size 4.
void CombatMathUtilities_SaveShape_Box_2(void* apSaveGameBuffer, char* arShape)
{
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, arShape + 4, 0x7c, 4, 0);
}
}   // namespace ns_CombatMathUtilities_SaveShape_Box_2

// @f4 0x1409881f0  game/ai/combat/CombatMathUtilities.cpp:2240
namespace ns_CombatMathUtilities_SaveShape_Capsule_2 {
void BGSSaveGameBuffer_SaveDataEndian(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x30 and size 4.
void CombatMathUtilities_SaveShape_Capsule_2(void* apSaveGameBuffer, char* arShape)
{
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, arShape + 4, 0x30, 4, 0);
}
}   // namespace ns_CombatMathUtilities_SaveShape_Capsule_2

// @f4 0x140988220  game/ai/combat/CombatMathUtilities.cpp:2240
namespace ns_CombatMathUtilities_SaveShape_Cone_2 {
// src: shared symbols file — sibling of ForwardFixedPayload (0x1409882e0), which forwards a 24-byte payload;
// this variant forwards a 52-byte payload. BGSSaveGameBuffer_SaveDataEndian appends byteCount bytes from data into buffer,
// growing the buffer as needed, and returns a pointer to the appended region.
void BGSSaveGameBuffer_SaveDataEndian(void* buffer, const void* data, uint32_t byteCount, uint32_t alignment, uint32_t flags);

void ForwardFixedPayload52(void* apSaveGameBuffer, const uint8_t* arShape) {
    const uint32_t alignment = 4;
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, arShape + 4, alignment + 0x30, alignment, 0);
}
}   // namespace ns_CombatMathUtilities_SaveShape_Cone_2

// @f4 0x140988250  game/ai/combat/CombatMathUtilities.cpp:2240
void BGSSaveGameBuffer_SaveDataEndian(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x2c and size 4.
void CombatMathUtilities_SaveShape_HalfSpace_2(void* object, char* record)
{
    BGSSaveGameBuffer_SaveDataEndian(object, record + 4, 0x2c, 4, 0);
}

// @f4 0x140988280  game/ai/combat/CombatMathUtilities.cpp:2240
namespace ns_CombatMathUtilities_SaveShape_Point_2 {
void BGSSaveGameBuffer_SaveDataEndian(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x1c and size 4.
void CombatMathUtilities_SaveShape_Point_2(void* apSaveGameBuffer, char* arShape)
{
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, arShape + 4, 0x1c, 4, 0);
}
}   // namespace ns_CombatMathUtilities_SaveShape_Point_2

// @f4 0x1409882b0  game/ai/combat/CombatMathUtilities.cpp:2240
namespace ns_CombatMathUtilities_SaveShape_Sphere_2 {
class RecordStream;

// Reads size bytes with the given alignment into the buffer; the last argument is a flag.
void BGSSaveGameBuffer_SaveDataEndian(RecordStream* stream, void* buffer, uint32_t size, uint32_t alignment, uint32_t flag);

// src: reasoned name. A record whose 0x20-byte body follows a 4-byte header.
struct HeaderedRecord {
    uint32_t header;  // 00
    char body[0x20];  // 04
};

// src: reasoned name. Reads the record body (0x20 bytes, 4-byte aligned) from the stream.
void CombatMathUtilities_SaveShape_Sphere_2(RecordStream* apSaveGameBuffer, HeaderedRecord* arShape)
{
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, arShape->body, 0x20, 4, 0);
}
}   // namespace ns_CombatMathUtilities_SaveShape_Sphere_2

// @f4 0x1409882e0  game/ai/combat/CombatMathUtilities.cpp:2240
namespace ns_CombatMathUtilities_SaveShape_CombatMathUtilities_AABB {
uintptr_t BGSSaveGameBuffer_SaveDataEndian(void* context, void* payload, unsigned int size,
                      unsigned int alignment, unsigned int flags);

// src: REASONED forwards a payload after its header with fixed size and alignment.
uintptr_t ForwardFixedPayload(void* apSaveGameBuffer, void* arShape) {
    return BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, static_cast<unsigned char*>(arShape) + 4, 24, 4, 0);
}
}   // namespace ns_CombatMathUtilities_SaveShape_CombatMathUtilities_AABB

// @f4 0x140988310  game/ai/combat/CombatMathUtilities.cpp:2240
namespace ns_CombatMathUtilities_SaveShape_CombatMathUtilities_Box {
class RecordStream;

// Reads size bytes with the given alignment into the buffer; the last argument is a flag.
void BGSSaveGameBuffer_SaveDataEndian(RecordStream* stream, void* buffer, uint32_t size, uint32_t alignment, uint32_t flag);

// src: reasoned name. A record whose 0x5c-byte body follows a 4-byte header.
struct HeaderedRecord {
    uint32_t header;  // 00
    char body[0x5c];  // 04
};

// src: reasoned name. Reads the record body (0x5c bytes, 4-byte aligned) from the stream.
void CombatMathUtilities_SaveShape_CombatMathUtilities_Box(RecordStream* apSaveGameBuffer, HeaderedRecord* arShape)
{
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, arShape->body, 0x5c, 4, 0);
}
}   // namespace ns_CombatMathUtilities_SaveShape_CombatMathUtilities_Box

// @f4 0x140988340  game/ai/combat/CombatMathUtilities.cpp:2240
namespace ns_CombatMathUtilities_SaveShape_CombatMathUtilities_Capsule {
void BGSSaveGameBuffer_SaveDataEndian(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x20 and size 4.
void CombatMathUtilities_SaveShape_CombatMathUtilities_Capsule(void* apSaveGameBuffer, char* arShape)
{
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, arShape + 4, 0x20, 4, 0);
}
}   // namespace ns_CombatMathUtilities_SaveShape_CombatMathUtilities_Capsule

// @f4 0x140988370  game/ai/combat/CombatMathUtilities.cpp:2240
void BGSSaveGameBuffer_SaveDataEndian(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x24 and size 4.
void CombatMathUtilities_SaveShape_CombatMathUtilities_Cone(void* object, char* record)
{
    BGSSaveGameBuffer_SaveDataEndian(object, record + 4, 0x24, 4, 0);
}

// @f4 0x1409883a0  game/ai/combat/CombatMathUtilities.cpp:2240
namespace ns_CombatMathUtilities_SaveShape_CombatMathUtilities_HalfSpace {
class RecordStream;

// Reads size bytes with the given alignment into the buffer; the last argument is a flag.
void BGSSaveGameBuffer_SaveDataEndian(RecordStream* stream, void* buffer, uint32_t size, uint32_t alignment, uint32_t flag);

// src: reasoned name. A record whose 0x1c-byte body follows a 4-byte header.
struct HeaderedRecord {
    uint32_t header;  // 00
    char body[0x1c];  // 04
};

// src: reasoned name. Reads the record body (0x1c bytes, 4-byte aligned) from the stream.
void CombatMathUtilities_SaveShape_CombatMathUtilities_HalfSpace(RecordStream* apSaveGameBuffer, HeaderedRecord* arShape)
{
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, arShape->body, 0x1c, 4, 0);
}
}   // namespace ns_CombatMathUtilities_SaveShape_CombatMathUtilities_HalfSpace

// @f4 0x1409883d0  game/ai/combat/CombatMathUtilities.cpp:2240
namespace ns_CombatMathUtilities_SaveShape_CombatMathUtilities_Point {
class RecordStream;

// Reads size bytes with the given alignment into the buffer; the last argument is a flag.
void BGSSaveGameBuffer_SaveDataEndian(RecordStream* stream, void* buffer, uint32_t size, uint32_t alignment, uint32_t flag);

// src: reasoned name. A record whose 0xc-byte body follows a 4-byte header.
struct HeaderedRecord {
    uint32_t header;  // 00
    char body[0xc];  // 04
};

// src: reasoned name. Reads the record body (0xc bytes, 4-byte aligned) from the stream.
void CombatMathUtilities_SaveShape_CombatMathUtilities_Point(RecordStream* apSaveGameBuffer, HeaderedRecord* arShape)
{
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, arShape->body, 0xc, 4, 0);
}
}   // namespace ns_CombatMathUtilities_SaveShape_CombatMathUtilities_Point

// @f4 0x140988400  game/ai/combat/CombatMathUtilities.cpp:2240
namespace ns_CombatMathUtilities_SaveShape_CombatMathUtilities_Sphere {
void BGSSaveGameBuffer_SaveDataEndian(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x10 and size 4.
void CombatMathUtilities_SaveShape_CombatMathUtilities_Sphere(void* apSaveGameBuffer, char* arShape)
{
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, arShape + 4, 0x10, 4, 0);
}
}   // namespace ns_CombatMathUtilities_SaveShape_CombatMathUtilities_Sphere

// @f4 0x140988430  game/ai/combat/CombatMathUtilities.cpp:2014
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_SetShapeLocation_AABB {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;

    void SetPosition(const NiPoint3& position)
    {
        const NiPoint3 halfExtent = (maximum - minimum) * 0.5f;
        minimum = position - halfExtent;
        maximum = position + halfExtent;
    }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void SetPosition(const NiPoint3& position) { shape.SetPosition(position); }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<SweptShape<SweptShape<AABB> >>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<SweptShape<AABB> >&>(shape).SetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_AABB
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1409884b0  game/ai/combat/CombatMathUtilities.cpp:2014
namespace ns_CombatMathUtilities_SetShapeLocation_Box {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Box : public Shape
{
public:
    NiMatrix3 rotation;
    NiPoint3 origin;
    NiPoint3 extents;

    void SetPosition(const NiPoint3& position) { origin = position; }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void SetPosition(const NiPoint3& position) { shape.SetPosition(position); }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<SweptShape<SweptShape<Box> >>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<SweptShape<Box> >&>(shape).SetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_Box

// @f4 0x1409884d0  game/ai/combat/CombatMathUtilities.cpp:2014
namespace ns_CombatMathUtilities_SetShapeLocation_Capsule {
// Same code as 0x1400e0220 (matched). Original name unknown.

struct Object {
    uint64_t unk00;
    uint32_t unk08;
    Point3 point;

    void CombatMathUtilities_SetShapeLocation_Capsule(const Point3& a_point);
};

void Object::CombatMathUtilities_SetShapeLocation_Capsule(const Point3& arLocation)
{
    point = arLocation;
}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_Capsule

// @f4 0x1409884f0  game/ai/combat/CombatMathUtilities.cpp:2014
namespace ns_CombatMathUtilities_SetShapeLocation_Cone {
// Same code as 0x1400e0220 (matched). Original name unknown.

struct Object {
    uint64_t unk00;
    uint32_t unk08;
    Point3 point;

    void CombatMathUtilities_SetShapeLocation_Cone(const Point3& a_point);
};

void Object::CombatMathUtilities_SetShapeLocation_Cone(const Point3& arLocation)
{
    point = arLocation;
}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_Cone

// @f4 0x140988510  game/ai/combat/CombatMathUtilities.cpp:2014
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_SetShapeLocation_HalfSpace {
#define NIPOINT3COPY_SPECIAL_MEMBERS

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class HalfSpace : public Shape
{
public:
    NiPoint3 normal;
    float distance;    // of the plane, along the normal
    NiPoint3 origin;

    void SetPosition(const NiPoint3& position)
    {
        origin = position;
        distance = normal.Dot(position);
    }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void SetPosition(const NiPoint3& position) { shape.SetPosition(position); }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<SweptShape<SweptShape<HalfSpace> >>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<SweptShape<HalfSpace> >&>(shape).SetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_HalfSpace
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140988550  game/ai/combat/CombatMathUtilities.cpp:2014
namespace ns_CombatMathUtilities_SetShapeLocation_Point {
// Same code as 0x1400e0220 (matched). Original name unknown.

struct Object {
    uint64_t unk00;
    uint32_t unk08;
    Point3 point;

    void CombatMathUtilities_SetShapeLocation_Point(const Point3& a_point);
};

void Object::CombatMathUtilities_SetShapeLocation_Point(const Point3& arLocation)
{
    point = arLocation;
}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_Point

// @f4 0x140988570  game/ai/combat/CombatMathUtilities.cpp:2014
namespace ns_CombatMathUtilities_SetShapeLocation_Sphere {
// Same code as 0x1400e0220 (matched). Original name unknown.

struct Object {
    uint64_t unk00;
    uint32_t unk08;
    Point3 point;

    void CombatMathUtilities_SetShapeLocation_Sphere(const Point3& a_point);
};

void Object::CombatMathUtilities_SetShapeLocation_Sphere(const Point3& arLocation)
{
    point = arLocation;
}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_Sphere

// @f4 0x140988590  game/ai/combat/CombatMathUtilities.cpp:2014
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_SetShapeLocation_AABB_2 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;

    void SetPosition(const NiPoint3& position)
    {
        const NiPoint3 halfExtent = (maximum - minimum) * 0.5f;
        minimum = position - halfExtent;
        maximum = position + halfExtent;
    }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void SetPosition(const NiPoint3& position) { shape.SetPosition(position); }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<SweptShape<AABB>>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<AABB>&>(shape).SetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_AABB_2
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140988610  game/ai/combat/CombatMathUtilities.cpp:2014
namespace ns_CombatMathUtilities_SetShapeLocation_Box_2 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Box : public Shape
{
public:
    NiMatrix3 rotation;
    NiPoint3 origin;
    NiPoint3 extents;

    void SetPosition(const NiPoint3& position) { origin = position; }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void SetPosition(const NiPoint3& position) { shape.SetPosition(position); }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<SweptShape<Box>>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<Box>&>(shape).SetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_Box_2

// @f4 0x140988630  game/ai/combat/CombatMathUtilities.cpp:2014
namespace ns_CombatMathUtilities_SetShapeLocation_Capsule_2 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Capsule : public Shape
{
public:
    NiPoint3 origin;
    NiPoint3 axis;
    float axisLengthSquared;
    float radius;

    void SetPosition(const NiPoint3& position) { origin = position; }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void SetPosition(const NiPoint3& position) { shape.SetPosition(position); }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<SweptShape<Capsule>>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<Capsule>&>(shape).SetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_Capsule_2

// @f4 0x140988650  game/ai/combat/CombatMathUtilities.cpp:2014
namespace ns_CombatMathUtilities_SetShapeLocation_Cone_2 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Cone : public Shape
{
public:
    NiPoint3 origin;
    NiPoint3 axis;
    float axisLengthSquared;
    float startRadius;
    float endRadius;

    void SetPosition(const NiPoint3& position) { origin = position; }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void SetPosition(const NiPoint3& position) { shape.SetPosition(position); }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<SweptShape<Cone>>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<Cone>&>(shape).SetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_Cone_2

// @f4 0x140988670  game/ai/combat/CombatMathUtilities.cpp:2014
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_SetShapeLocation_HalfSpace_2 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class HalfSpace : public Shape
{
public:
    NiPoint3 normal;
    float distance;    // of the plane, along the normal
    NiPoint3 origin;

    void SetPosition(const NiPoint3& position)
    {
        origin = position;
        distance = normal.Dot(position);
    }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void SetPosition(const NiPoint3& position) { shape.SetPosition(position); }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<SweptShape<HalfSpace>>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<HalfSpace>&>(shape).SetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_HalfSpace_2
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1409886b0  game/ai/combat/CombatMathUtilities.cpp:2014
namespace ns_CombatMathUtilities_SetShapeLocation_Point_2 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Point : public Shape
{
public:
    NiPoint3 position;

    void SetPosition(const NiPoint3& newPosition) { position = newPosition; }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void SetPosition(const NiPoint3& position) { shape.SetPosition(position); }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<SweptShape<Point>>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<Point>&>(shape).SetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_Point_2

// @f4 0x1409886d0  game/ai/combat/CombatMathUtilities.cpp:2014
namespace ns_CombatMathUtilities_SetShapeLocation_Sphere_2 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;

    void SetPosition(const NiPoint3& position) { center = position; }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void SetPosition(const NiPoint3& position) { shape.SetPosition(position); }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<SweptShape<Sphere>>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<Sphere>&>(shape).SetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_Sphere_2

// @f4 0x1409886f0  game/ai/combat/CombatMathUtilities.cpp:2014
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_SetShapeLocation_CombatMathUtilities_AABB {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;

    void SetPosition(const NiPoint3& position)
    {
        const NiPoint3 halfExtent = (maximum - minimum) * 0.5f;
        minimum = position - halfExtent;
        maximum = position + halfExtent;
    }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<AABB>(Shape& shape, const NiPoint3& position)
{
    static_cast<AABB&>(shape).SetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_CombatMathUtilities_AABB
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140988770  game/ai/combat/CombatMathUtilities.cpp:2014
namespace ns_CombatMathUtilities_SetShapeLocation_CombatMathUtilities_Box {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Box : public Shape
{
public:
    NiMatrix3 rotation;
    NiPoint3 origin;
    NiPoint3 extents;

    void SetPosition(const NiPoint3& position) { origin = position; }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<Box>(Shape& shape, const NiPoint3& position)
{
    static_cast<Box&>(shape).SetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_CombatMathUtilities_Box

// @f4 0x140988790  game/ai/combat/CombatMathUtilities.cpp:2014
namespace ns_CombatMathUtilities_SetShapeLocation_CombatMathUtilities_Capsule {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Capsule : public Shape
{
public:
    NiPoint3 origin;
    NiPoint3 axis;
    float axisLengthSquared;
    float radius;

    void SetPosition(const NiPoint3& position) { origin = position; }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<Capsule>(Shape& shape, const NiPoint3& position)
{
    static_cast<Capsule&>(shape).SetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_CombatMathUtilities_Capsule

// @f4 0x1409887b0  game/ai/combat/CombatMathUtilities.cpp:2014
namespace ns_CombatMathUtilities_SetShapeLocation_CombatMathUtilities_Cone {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Cone : public Shape
{
public:
    NiPoint3 origin;
    NiPoint3 axis;
    float axisLengthSquared;
    float startRadius;
    float endRadius;

    void SetPosition(const NiPoint3& position) { origin = position; }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<Cone>(Shape& shape, const NiPoint3& position)
{
    static_cast<Cone&>(shape).SetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_CombatMathUtilities_Cone

// @f4 0x1409887d0  game/ai/combat/CombatMathUtilities.cpp:2014
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_SetShapeLocation_CombatMathUtilities_HalfSpace {
#define NIPOINT3COPY_SPECIAL_MEMBERS

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class HalfSpace : public Shape
{
public:
    NiPoint3 normal;
    float distance;    // of the plane, along the normal
    NiPoint3 origin;

    void SetPosition(const NiPoint3& position)
    {
        origin = position;
        distance = normal.Dot(position);
    }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<HalfSpace>(Shape& shape, const NiPoint3& position)
{
    static_cast<HalfSpace&>(shape).SetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_CombatMathUtilities_HalfSpace
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140988810  game/ai/combat/CombatMathUtilities.cpp:2014
namespace ns_CombatMathUtilities_SetShapeLocation_CombatMathUtilities_Point {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Point : public Shape
{
public:
    NiPoint3 position;

    void SetPosition(const NiPoint3& newPosition) { position = newPosition; }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<Point>(Shape& shape, const NiPoint3& position)
{
    static_cast<Point&>(shape).SetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_CombatMathUtilities_Point

// @f4 0x140988830  game/ai/combat/CombatMathUtilities.cpp:2014
namespace ns_CombatMathUtilities_SetShapeLocation_CombatMathUtilities_Sphere {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;

    void SetPosition(const NiPoint3& position) { center = position; }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<Sphere>(Shape& shape, const NiPoint3& position)
{
    static_cast<Sphere&>(shape).SetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_CombatMathUtilities_Sphere

// @f4 0x140988850  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_ctor {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_ctor(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_ctor

// @f4 0x1409888b0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_NiPoint3_4_ctor {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTSmallArray_NiPoint3_4_ctor(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace ns_BSTSmallArray_NiPoint3_4_ctor

// @f4 0x1409891e0  game/ai/combat/CombatMathUtilities.h:250
namespace ns_CombatMathUtilities_SweptShape_CombatMathUtilities_Cylinder_ctor {
extern "C"
{
    extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType;
    extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone;
}

class NiPoint3
{
public:
    NiPoint3() {}

    NiPoint3(float afX, float afY, float afZ)
        : x(afX)
        , y(afY)
        , z(afZ)
    {
    }

    NiPoint3& operator=(const NiPoint3& arRhs)
    {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& arRhs) const
    {
        return NiPoint3(x + arRhs.x, y + arRhs.y, z + arRhs.z);
    }

    NiPoint3 operator-(const NiPoint3& arRhs) const
    {
        return NiPoint3(x - arRhs.x, y - arRhs.y, z - arRhs.z);
    }

    float SqrLength() const
    {
        return x * x + y * y + z * z;
    }

    float x;
    float y;
    float z;
};

namespace CombatMathUtilities
{
    struct ShapeFlags
    {
        ShapeFlags()
            : m_ucValue(0)
        {
        }

        void SetFlag(uint8_t aucMask, bool abSet)
        {
            if (abSet)
            {
                m_ucValue |= aucMask;
            }
            else
            {
                m_ucValue &= static_cast<uint8_t>(~aucMask);
            }
        }

        uint8_t m_ucValue;
    };

    class Shape
    {
    public:
        Shape(uint32_t auiType)
            : m_usUnk00(0)
            , m_ucType(static_cast<uint8_t>(auiType))
            , m_flags()
        {
        }

        uint16_t m_usUnk00;
        uint8_t m_ucType;
        ShapeFlags m_flags;
    };

    class Cone : public Shape
    {
    public:
        Cone(const NiPoint3& arStart, const NiPoint3& arEnd, float afRadiusStart, float afRadiusEnd)
            : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType)
        {
            m_start = arStart;
            m_delta = arEnd - arStart;
            m_fLengthSq = m_delta.SqrLength();
            m_fRadiusStart = afRadiusStart;
            m_fRadiusEnd = afRadiusEnd;
        }

        Cone(const Cone& arOther)
            : Shape(arOther)
        {
            m_start = arOther.m_start;
            m_delta = arOther.m_delta;
            m_fLengthSq = arOther.m_fLengthSq;
            m_fRadiusStart = arOther.m_fRadiusStart;
            m_fRadiusEnd = arOther.m_fRadiusEnd;
        }

        const NiPoint3& GetStart() const { return m_start; }
        NiPoint3 GetEnd() const { return m_start + m_delta; }
        float GetRadiusStart() const { return m_fRadiusStart; }

        NiPoint3 m_start;
        NiPoint3 m_delta;
        float m_fLengthSq;
        float m_fRadiusStart;
        float m_fRadiusEnd;
    };

    class Cylinder : public Cone
    {
    public:
        float GetRadius() const { return GetRadiusStart(); }
    };

    template <typename ShapeT>
    class SweptShape;

    template <>
    class SweptShape<Cone> : public Shape
    {
    public:
        SweptShape(const Cone& arCone, const NiPoint3& arTranslation, bool abMoving)
            : Shape(CombatMathUtilities_ShapeT_uiShapeType_Cone)
            , m_shape(arCone)
            , m_translation(arTranslation)
        {
            m_flags.SetFlag(2, abMoving);
        }

        Cone m_shape;
        NiPoint3 m_translation;
    };

    template <>
    class SweptShape<Cylinder> : public SweptShape<Cone>
    {
    public:
        SweptShape(const Cylinder& arCylinder, const NiPoint3& arTranslation, bool abMoving);
    };
}

// src: PC_PDB_2019 0x1409891e0
CombatMathUtilities::SweptShape<CombatMathUtilities::Cylinder>::SweptShape(
    const Cylinder& arCylinder,
    const NiPoint3& arTranslation,
    bool abMoving)
    : SweptShape<Cone>(
        Cone(arCylinder.GetStart(), arCylinder.GetEnd(), arCylinder.GetRadius(), arCylinder.GetRadius()),
        arTranslation,
        abMoving)
{
}
}   // namespace ns_CombatMathUtilities_SweptShape_CombatMathUtilities_Cylinder_ctor

// @f4 0x140989670  game/ai/combat/CombatMathUtilities.h:302
namespace ns_CombatMathUtilities_HalfSpace_ctor {
// src: PC_PDB_2019 0x140989670 ??0HalfSpace@CombatMathUtilities@@QEAA@AEBVNiPoint3@@0@Z

extern uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType;

namespace CombatMathUtilities {
inline float Dot(const NiPoint3& a, const NiPoint3& b)
{
    return _mm_cvtss_f32(_mm_load_ss(&a.x)) * b.x + b.y * a.y + b.z * a.z;
}

struct ShapeType
{
    explicit ShapeType(uint8_t type) : value(type) {}
    uint8_t value;
};

class Shape
{
public:
    explicit Shape(uint32_t typeValue)
        : id(0), type(static_cast<uint8_t>(typeValue)), flags(0)
    {
    }

    uint16_t id;
    ShapeType type;
    uint8_t flags;
};

class Plane
{
public:
    Plane(const NiPoint3& point, const NiPoint3& normal) : m_normal(normal)
    {
        m_normal.Unitize();
        m_d = Dot(point, m_normal);
    }
    NiPoint3 m_normal;   // 0x00
    float m_d;           // 0x0c
};

template<class Derived> class ShapeT : public Shape
{
protected:
    ShapeT() : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType) {}
};

class HalfSpace : public ShapeT<HalfSpace>
{
public:
    HalfSpace(const NiPoint3& point, const NiPoint3& normal);
    Plane m_Plane;       // 0x04
    NiPoint3 Point;    // 0x14
};

static_assert(sizeof(ShapeType) == 1, "shape type size");
static_assert(sizeof(Shape) == 4, "shape header size");
static_assert(sizeof(HalfSpace) == 32, "half-space size");

HalfSpace::HalfSpace(const NiPoint3& arPoint, const NiPoint3& arVector)
    : ShapeT<HalfSpace>(), m_Plane(arPoint, arVector), Point(arPoint)
{
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_HalfSpace_ctor

// @f4 0x140989800  game/ai/combat/CombatMathUtilities.h:82
void NiPoint3_Unitize(void* self, const void* source);

struct Vector3Plane {
    float x;
    float y;
    float z;
    float d;
};

struct Vector3Pair {
    float x;
    float y;
    float z;
};

struct Plane4 {
    float x;
    float y;
    float z;
    float d;

    Plane4* CombatMathUtilities_Plane_ctor(const Vector3Pair* point, const Vector3Pair* source);
};

Plane4* Plane4::CombatMathUtilities_Plane_ctor(const Vector3Pair* point, const Vector3Pair* source)
{
    this->x = source->x;
    this->y = source->y;
    this->z = source->z;
    NiPoint3_Unitize(this, point);
    this->d = point->y * this->y + point->x * this->x + point->z * this->z;
    return this;
}

// @f4 0x1409898c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_dtor {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30  bytes inline (count after the inline space).
struct SmallArray30  : public BSTSmallArrayHeapAllocator<0x30 >, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_dtor(SmallArray30 * array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_dtor

// @f4 0x140989910
namespace ns_BSTSmallArray_NiPoint3_4_dtor {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30  bytes inline (count after the inline space).
struct SmallArray30  : public BSTSmallArrayHeapAllocator<0x30 >, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void BSTSmallArray_NiPoint3_4_dtor(SmallArray30 * array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace ns_BSTSmallArray_NiPoint3_4_dtor

// @f4 0x140989a40  bscore/BSTArray.inl:602
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Add {
// The block of a small BSTArray: up to N bytes inline (top capacity bit set), otherwise on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) != 0 ? local : heap; }

    uint32_t capacity;
    union {
        void* heap;
        char local[N];
    };
};


// A BSTSmallArray of 12-byte items with 48 bytes inline.
struct SmallTripleArray {
    uint32_t BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Add(const NiPoint3& item);

    BSTSmallArrayHeapAllocator<48> allocator;
    BSTArrayBase base;
};

// Appends item and returns its index.
uint32_t SmallTripleArray::BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Add(const NiPoint3& amValue) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(NiPoint3));
    NiPoint3* slot = static_cast<NiPoint3*>(allocator.GetData()) + index;
    new (slot) NiPoint3(amValue);
    return index;
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Add

// @f4 0x140989ac0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_AddUninitialized {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30 bytes inline (count after the inline space).
struct SmallArray30 : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0xc-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_AddUninitialized(SmallArray30* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0xc);
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_AddUninitialized

// @f4 0x140989c70  game/ai/combat/CombatMathUtilities.cpp:2091
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_AABB_Sphere {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class AABB {
    ShapeData shape;
    NiPoint3 minimum, maximum;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule_6(const SweptShape<AABB>&, const Capsule&);

template<>
// src: PC_PDB_2019 0x140989c70
float CalculateDistanceDispatcher2<SweptShape<SweptShape<AABB> >, Sphere>::CalculateDistance(
    const SweptShape<SweptShape<AABB> >& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule_6(arShape1.baseShape, capsule);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_AABB_Sphere

// @f4 0x140989e90  game/ai/combat/CombatMathUtilities.cpp:2091
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Box_Sphere {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Box {
    ShapeData shape;
    __declspec(align(16)) float Orientation[3][4];
    NiPoint3 Center, HalfExtents;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_6(const SweptShape<Box>&, const Capsule&);

template<>
// src: PC_PDB_2019 0x140989e90
float CalculateDistanceDispatcher2<SweptShape<SweptShape<Box> >, Sphere>::CalculateDistance(
    const SweptShape<SweptShape<Box> >& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    return CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_6(arShape1.baseShape, capsule);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Box_Sphere

// @f4 0x14098a0b0  game/ai/combat/CombatMathUtilities.cpp:2091
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Capsule_Sphere {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};

template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistance_SweptShape_Capsule(const SweptShape<Capsule>&, const Capsule&);

template<>
// src: PC_PDB_2019 0x14098a0b0
float CalculateDistanceDispatcher2<SweptShape<SweptShape<Capsule> >, Sphere>::CalculateDistance(
    const SweptShape<SweptShape<Capsule> >& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule(arShape1.baseShape, capsule);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Capsule_Sphere

// @f4 0x14098a2d0  game/ai/combat/CombatMathUtilities.cpp:2091
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Cone_Sphere {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Cone { unsigned char shapeData[40]; };
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule_6(const SweptShape<Cone>&, const Capsule&);

template<>
// src: PC_PDB_2019 0x14098a2d0
float CalculateDistanceDispatcher2<SweptShape<SweptShape<Cone> >, Sphere>::CalculateDistance(
    const SweptShape<SweptShape<Cone> >& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule_6(arShape1.baseShape, capsule);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Cone_Sphere

// @f4 0x14098a4f0  game/ai/combat/CombatMathUtilities.cpp:2091
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_HalfSpace_Sphere {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
struct Plane { NiPoint3 normal; float constant; };
class HalfSpace {
    ShapeData shape;
    Plane m_Plane;
    NiPoint3 Point;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule_6(const SweptShape<HalfSpace>&, const Capsule&);

template<>
// src: PC_PDB_2019 0x14098a4f0
float CalculateDistanceDispatcher2<SweptShape<SweptShape<HalfSpace> >, Sphere>::CalculateDistance(
    const SweptShape<SweptShape<HalfSpace> >& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule_6(arShape1.baseShape, capsule);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_HalfSpace_Sphere

// @f4 0x14098a710  game/ai/combat/CombatMathUtilities.cpp:2091
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Point_Sphere {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Point { ShapeData shape; NiPoint3 position; };
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule_6(const SweptShape<Point>&, const Capsule&);

template<>
// src: PC_PDB_2019 0x14098a710
float CalculateDistanceDispatcher2<SweptShape<SweptShape<Point> >, Sphere>::CalculateDistance(
    const SweptShape<SweptShape<Point> >& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule_6(arShape1.baseShape, capsule);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Point_Sphere

// @f4 0x14098a930  game/ai/combat/CombatMathUtilities.cpp:2091
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Sphere {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};

template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Capsule_3(const SweptShape<Sphere>&, const Capsule&);

template<>
// src: PC_PDB_2019 0x14098a930
float CalculateDistanceDispatcher2<SweptShape<SweptShape<Sphere> >, Sphere>::CalculateDistance(
    const SweptShape<SweptShape<Sphere> >& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Capsule_3(arShape1.baseShape, capsule);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Sphere

// @f4 0x14098ab50  game/ai/combat/CombatMathUtilities.cpp:2091
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_AABB_Sphere_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class AABB {
    ShapeData shape;
    NiPoint3 minimum, maximum;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistance_AABB_Capsule(const AABB&, const Capsule&);

template<>
// src: PC_PDB_2019 0x14098ab50
float CalculateDistanceDispatcher2<SweptShape<AABB>, Sphere>::CalculateDistance(
    const SweptShape<AABB>& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    return CombatMathUtilities_CalculateDistance_AABB_Capsule(arShape1.baseShape, capsule);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_AABB_Sphere_2

// @f4 0x14098ad70  game/ai/combat/CombatMathUtilities.cpp:2091
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Box_Sphere_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Box {
    ShapeData shape;
    __declspec(align(16)) float Orientation[3][4];
    NiPoint3 Center, HalfExtents;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistance_Box_Capsule(const Box&, const Capsule&);

template<>
// src: PC_PDB_2019 0x14098ad70
float CalculateDistanceDispatcher2<SweptShape<Box>, Sphere>::CalculateDistance(
    const SweptShape<Box>& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    return CombatMathUtilities_CalculateDistance_Box_Capsule(arShape1.baseShape, capsule);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Box_Sphere_2

// @f4 0x14098b1d0  game/ai/combat/CombatMathUtilities.cpp:2091
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Cone_Sphere_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Cone { unsigned char shapeData[40]; };
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistance_Cone_Capsule(const Cone&, const Capsule&);

template<>
// src: PC_PDB_2019 0x14098b1d0
float CalculateDistanceDispatcher2<SweptShape<Cone>, Sphere>::CalculateDistance(
    const SweptShape<Cone>& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    return CombatMathUtilities_CalculateDistance_Cone_Capsule(arShape1.baseShape, capsule);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Cone_Sphere_2

// @f4 0x14098b3f0  game/ai/combat/CombatMathUtilities.cpp:2091
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_HalfSpace_Sphere_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
struct Plane { NiPoint3 normal; float constant; };
class HalfSpace {
    ShapeData shape;
    Plane m_Plane;
    NiPoint3 Point;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistance_HalfSpace_Capsule(const HalfSpace&, const Capsule&);

template<>
// src: PC_PDB_2019 0x14098b3f0
float CalculateDistanceDispatcher2<SweptShape<HalfSpace>, Sphere>::CalculateDistance(
    const SweptShape<HalfSpace>& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    return CombatMathUtilities_CalculateDistance_HalfSpace_Capsule(arShape1.baseShape, capsule);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_HalfSpace_Sphere_2

// @f4 0x14098c4e0  game/ai/combat/CombatMathUtilities.cpp:2090
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_AABB {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class AABB {
    ShapeData shape;
    NiPoint3 minimum, maximum;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistance_Capsule_SweptShape_AABB_2(const Capsule&, const SweptShape<AABB>&);

template<>
// src: PC_PDB_2019 0x14098c4e0
float CalculateDistanceDispatcher2<Sphere, SweptShape<SweptShape<AABB> > >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<SweptShape<AABB> >& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return CombatMathUtilities_CalculateDistance_Capsule_SweptShape_AABB_2(capsule, arShape2.baseShape);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_AABB

// @f4 0x14098c5c0  game/ai/combat/CombatMathUtilities.cpp:2090
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Box {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Box {
    ShapeData shape;
    __declspec(align(16)) float Orientation[3][4];
    NiPoint3 Center, HalfExtents;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Box_2(const Capsule&, const SweptShape<Box>&);

template<>
// src: PC_PDB_2019 0x14098c5c0
float CalculateDistanceDispatcher2<Sphere, SweptShape<SweptShape<Box> > >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<SweptShape<Box> >& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Box_2(capsule, arShape2.baseShape);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Box

// @f4 0x14098c6a0  game/ai/combat/CombatMathUtilities.cpp:2090
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Capsule {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};

template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistance_SweptShape_Capsule(const SweptShape<Capsule>&, const Capsule&);

template<>
// src: PC_PDB_2019 0x14098c6a0
float CalculateDistanceDispatcher2<Sphere, SweptShape<SweptShape<Capsule> > >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<SweptShape<Capsule> >& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule(arShape2.baseShape, capsule);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Capsule

// @f4 0x14098c780  game/ai/combat/CombatMathUtilities.cpp:2090
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Cone {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Cone { unsigned char shapeData[40]; };
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Cone_2(const Capsule&, const SweptShape<Cone>&);

template<>
// src: PC_PDB_2019 0x14098c780
float CalculateDistanceDispatcher2<Sphere, SweptShape<SweptShape<Cone> > >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<SweptShape<Cone> >& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Cone_2(capsule, arShape2.baseShape);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Cone

// @f4 0x14098c860  game/ai/combat/CombatMathUtilities.cpp:2090
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_HalfSpace {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
struct Plane { NiPoint3 normal; float constant; };
class HalfSpace {
    ShapeData shape;
    Plane m_Plane;
    NiPoint3 Point;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistance_Capsule_SweptShape_HalfSpace_2(const Capsule&, const SweptShape<HalfSpace>&);

template<>
// src: PC_PDB_2019 0x14098c860
float CalculateDistanceDispatcher2<Sphere, SweptShape<SweptShape<HalfSpace> > >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<SweptShape<HalfSpace> >& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return CombatMathUtilities_CalculateDistance_Capsule_SweptShape_HalfSpace_2(capsule, arShape2.baseShape);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_HalfSpace

// @f4 0x14098c940  game/ai/combat/CombatMathUtilities.cpp:2090
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Point {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Point { ShapeData shape; NiPoint3 position; };
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Point_2(const Capsule&, const SweptShape<Point>&);

template<>
// src: PC_PDB_2019 0x14098c940
float CalculateDistanceDispatcher2<Sphere, SweptShape<SweptShape<Point> > >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<SweptShape<Point> >& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Point_2(capsule, arShape2.baseShape);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Point

// @f4 0x14098ca20  game/ai/combat/CombatMathUtilities.cpp:2090
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};

template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Capsule_SweptShape(const Capsule&, const SweptShape<Sphere>&);

template<>
// src: PC_PDB_2019 0x14098ca20
float CalculateDistanceDispatcher2<Sphere, SweptShape<SweptShape<Sphere> > >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<SweptShape<Sphere> >& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Capsule_SweptShape(capsule, arShape2.baseShape);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape

// @f4 0x14098cb00  game/ai/combat/CombatMathUtilities.cpp:2090
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_AABB_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class AABB {
    ShapeData shape;
    NiPoint3 minimum, maximum;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistance_Capsule_AABB(const Capsule&, const AABB&);

template<>
// src: PC_PDB_2019 0x14098cb00
float CalculateDistanceDispatcher2<Sphere, SweptShape<AABB> >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<AABB>& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return CombatMathUtilities_CalculateDistance_Capsule_AABB(capsule, arShape2.baseShape);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_AABB_2

// @f4 0x14098cbe0  game/ai/combat/CombatMathUtilities.cpp:2090
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Box_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Box {
    ShapeData shape;
    __declspec(align(16)) float Orientation[3][4];
    NiPoint3 Center, HalfExtents;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistance_Capsule_Box(const Capsule&, const Box&);

template<>
// src: PC_PDB_2019 0x14098cbe0
float CalculateDistanceDispatcher2<Sphere, SweptShape<Box> >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<Box>& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return CombatMathUtilities_CalculateDistance_Capsule_Box(capsule, arShape2.baseShape);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Box_2

// @f4 0x14098cdc0  game/ai/combat/CombatMathUtilities.cpp:2090
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Cone_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Cone { unsigned char shapeData[40]; };
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistance_Capsule_Cone(const Capsule&, const Cone&);

template<>
// src: PC_PDB_2019 0x14098cdc0
float CalculateDistanceDispatcher2<Sphere, SweptShape<Cone> >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<Cone>& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return CombatMathUtilities_CalculateDistance_Capsule_Cone(capsule, arShape2.baseShape);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Cone_2

// @f4 0x14098cea0  game/ai/combat/CombatMathUtilities.cpp:2090
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_HalfSpace_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
struct Plane { NiPoint3 normal; float constant; };
class HalfSpace {
    ShapeData shape;
    Plane m_Plane;
    NiPoint3 Point;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistance_Capsule_HalfSpace(const Capsule&, const HalfSpace&);

template<>
// src: PC_PDB_2019 0x14098cea0
float CalculateDistanceDispatcher2<Sphere, SweptShape<HalfSpace> >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<HalfSpace>& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return CombatMathUtilities_CalculateDistance_Capsule_HalfSpace(capsule, arShape2.baseShape);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_HalfSpace_2

// @f4 0x14098d410  game/ai/combat/CombatMathUtilities.cpp:2086
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_AABB_Sphere {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule_3(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_AABB_Sphere(void* arShape1, SegmentSource* arShape2) {
    Segment segment;
    float startX = arShape2->origin.x;
    float startY = arShape2->origin.y;
    float startZ = arShape2->origin.z;
    float endX = startX + arShape2->extent.x;
    float endY = startY + arShape2->extent.y;
    float endZ = startZ + arShape2->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape2->extra;
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule_3(arShape1, &segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_AABB_Sphere

// @f4 0x14098d5f0  game/ai/combat/CombatMathUtilities.cpp:2086
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Box_Sphere {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_3(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Box_Sphere(void* arShape1, SegmentSource* arShape2) {
    Segment segment;
    float startX = arShape2->origin.x;
    float startY = arShape2->origin.y;
    float startZ = arShape2->origin.z;
    float endX = startX + arShape2->extent.x;
    float endY = startY + arShape2->extent.y;
    float endZ = startZ + arShape2->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape2->extra;
    return CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_3(arShape1, &segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Box_Sphere

// @f4 0x14098d7d0  game/ai/combat/CombatMathUtilities.cpp:2086
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Capsule_4(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Capsule_Sphere(void* context, SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_4(context, &segment);
}

// @f4 0x14098d9b0  game/ai/combat/CombatMathUtilities.cpp:2086
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Cone_Sphere {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule_3(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Cone_Sphere(void* arShape1, SegmentSource* arShape2) {
    Segment segment;
    float startX = arShape2->origin.x;
    float startY = arShape2->origin.y;
    float startZ = arShape2->origin.z;
    float endX = startX + arShape2->extent.x;
    float endY = startY + arShape2->extent.y;
    float endZ = startZ + arShape2->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape2->extra;
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule_3(arShape1, &segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Cone_Sphere

// @f4 0x14098db90  game/ai/combat/CombatMathUtilities.cpp:2086
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_HalfSpace_Sphere {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule_3(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_HalfSpace_Sphere(void* arShape1, SegmentSource* arShape2) {
    Segment segment;
    float startX = arShape2->origin.x;
    float startY = arShape2->origin.y;
    float startZ = arShape2->origin.z;
    float endX = startX + arShape2->extent.x;
    float endY = startY + arShape2->extent.y;
    float endZ = startZ + arShape2->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape2->extra;
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule_3(arShape1, &segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_HalfSpace_Sphere

// @f4 0x14098dd70  game/ai/combat/CombatMathUtilities.cpp:2086
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Point_Sphere {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule_3(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Point_Sphere(void* arShape1, SegmentSource* arShape2) {
    Segment segment;
    float startX = arShape2->origin.x;
    float startY = arShape2->origin.y;
    float startZ = arShape2->origin.z;
    float endX = startX + arShape2->extent.x;
    float endY = startY + arShape2->extent.y;
    float endZ = startZ + arShape2->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape2->extra;
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule_3(arShape1, &segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Point_Sphere

// @f4 0x14098df50  game/ai/combat/CombatMathUtilities.cpp:2086
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Capsule_3(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere(void* context, SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    return CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Capsule_3(context, &segment);
}

// @f4 0x14098e130  game/ai/combat/CombatMathUtilities.cpp:2086
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_AABB_Sphere_2 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule_6(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_AABB_Sphere_2(void* arShape1, SegmentSource* arShape2) {
    Segment segment;
    float startX = arShape2->origin.x;
    float startY = arShape2->origin.y;
    float startZ = arShape2->origin.z;
    float endX = startX + arShape2->extent.x;
    float endY = startY + arShape2->extent.y;
    float endZ = startZ + arShape2->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape2->extra;
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule_6(arShape1, &segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_AABB_Sphere_2

// @f4 0x14098e310  game/ai/combat/CombatMathUtilities.cpp:2086
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Box_Sphere_2 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_6(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Box_Sphere_2(void* arShape1, SegmentSource* arShape2) {
    Segment segment;
    float startX = arShape2->origin.x;
    float startY = arShape2->origin.y;
    float startZ = arShape2->origin.z;
    float endX = startX + arShape2->extent.x;
    float endY = startY + arShape2->extent.y;
    float endZ = startZ + arShape2->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape2->extra;
    return CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_6(arShape1, &segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Box_Sphere_2

// @f4 0x14098e4f0  game/ai/combat/CombatMathUtilities.cpp:2086
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Capsule_Sphere_2 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Capsule(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Capsule_Sphere_2(void* arShape1, SegmentSource* arShape2) {
    Segment segment;
    float startX = arShape2->origin.x;
    float startY = arShape2->origin.y;
    float startZ = arShape2->origin.z;
    float endX = startX + arShape2->extent.x;
    float endY = startY + arShape2->extent.y;
    float endZ = startZ + arShape2->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape2->extra;
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule(arShape1, &segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Capsule_Sphere_2

// @f4 0x14098e6d0  game/ai/combat/CombatMathUtilities.cpp:2086
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule_6(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Cone_Sphere_2(void* context, SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule_6(context, &segment);
}

// @f4 0x14098e8b0  game/ai/combat/CombatMathUtilities.cpp:2086
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_HalfSpace_Sphere_2 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule_6(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_HalfSpace_Sphere_2(void* arShape1, SegmentSource* arShape2) {
    Segment segment;
    float startX = arShape2->origin.x;
    float startY = arShape2->origin.y;
    float startZ = arShape2->origin.z;
    float endX = startX + arShape2->extent.x;
    float endY = startY + arShape2->extent.y;
    float endZ = startZ + arShape2->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape2->extra;
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule_6(arShape1, &segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_HalfSpace_Sphere_2

// @f4 0x14098ea90  game/ai/combat/CombatMathUtilities.cpp:2086
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Point_Sphere_2 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule_6(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Point_Sphere_2(void* arShape1, SegmentSource* arShape2) {
    Segment segment;
    float startX = arShape2->origin.x;
    float startY = arShape2->origin.y;
    float startZ = arShape2->origin.z;
    float endX = startX + arShape2->extent.x;
    float endY = startY + arShape2->extent.y;
    float endZ = startZ + arShape2->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape2->extra;
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule_6(arShape1, &segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Point_Sphere_2

// @f4 0x14098ed10  game/ai/combat/CombatMathUtilities.cpp:2085
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_AABB {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape_AABB(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_AABB(SegmentSource* arShape1) {
    Segment segment;
    float startX = arShape1->origin.x;
    float startY = arShape1->origin.y;
    float startZ = arShape1->origin.z;
    float endX = startX + arShape1->extent.x;
    float endY = startY + arShape1->extent.y;
    float endZ = startZ + arShape1->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape1->extra;
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape_AABB(&segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_AABB

// @f4 0x14098edc0  game/ai/combat/CombatMathUtilities.cpp:2085
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Box(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Box(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Box(&segment);
}

// @f4 0x14098ee70  game/ai/combat/CombatMathUtilities.cpp:2085
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Capsule {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Capsule(SegmentSource* arShape1) {
    Segment segment;
    float startX = arShape1->origin.x;
    float startY = arShape1->origin.y;
    float startZ = arShape1->origin.z;
    float endX = startX + arShape1->extent.x;
    float endY = startY + arShape1->extent.y;
    float endZ = startZ + arShape1->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape1->extra;
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape(&segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Capsule

// @f4 0x14098ef20  game/ai/combat/CombatMathUtilities.cpp:2085
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Cone {
extern "C" uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;

struct NormalizedShapeA {
    uint16_t unk00;
    uint8_t  unk02;
    uint8_t  unk03;
    NiPoint3 start;
    NiPoint3 delta;
    float    lengthSq;
    float    radius;
};

struct DualSweptConvexShape;

struct SweptShapeInput {
    uint64_t unk00;
    float startX;
    float startY;
    float startZ;
    float radius;
    float deltaX;
    float deltaY;
    float deltaZ;
};

float CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Cone(NormalizedShapeA* shape, void* other);

float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Cone(SweptShapeInput* arShape1, void* arShape2)
{
    NormalizedShapeA normalized;
    normalized.unk00 = 0;
    normalized.unk02 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    normalized.unk03 = 0;

    NiPoint3 start;
    start.x = arShape1->startX;
    start.y = arShape1->startY;
    start.z = arShape1->startZ;

    NiPoint3 end;
    end.x = start.x + arShape1->deltaX;
    end.y = start.y + arShape1->deltaY;
    end.z = start.z + arShape1->deltaZ;

    normalized.start = start;
    normalized.delta.x = end.x - start.x;
    normalized.delta.y = end.y - start.y;
    normalized.delta.z = end.z - start.z;
    normalized.lengthSq = normalized.delta.x * normalized.delta.x
                        + normalized.delta.y * normalized.delta.y
                        + normalized.delta.z * normalized.delta.z;
    normalized.radius = arShape1->radius;

    return CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Cone(&normalized, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Cone

// @f4 0x14098efd0  game/ai/combat/CombatMathUtilities.cpp:2085
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_HalfSpace {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape_HalfSpace(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_HalfSpace(SegmentSource* arShape1) {
    Segment segment;
    float startX = arShape1->origin.x;
    float startY = arShape1->origin.y;
    float startZ = arShape1->origin.z;
    float endX = startX + arShape1->extent.x;
    float endY = startY + arShape1->extent.y;
    float endZ = startZ + arShape1->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape1->extra;
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape_HalfSpace(&segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_HalfSpace

// @f4 0x14098f080  game/ai/combat/CombatMathUtilities.cpp:2085
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Point {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Point(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Point(SegmentSource* arShape1) {
    Segment segment;
    float startX = arShape1->origin.x;
    float startY = arShape1->origin.y;
    float startZ = arShape1->origin.z;
    float endX = startX + arShape1->extent.x;
    float endY = startY + arShape1->extent.y;
    float endZ = startZ + arShape1->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape1->extra;
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Point(&segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Point

// @f4 0x14098f130  game/ai/combat/CombatMathUtilities.cpp:2085
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Sphere(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_3(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Sphere(&segment);
}

// @f4 0x14098f1e0  game/ai/combat/CombatMathUtilities.cpp:2085
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_AABB_2 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape_AABB_2(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_AABB_2(SegmentSource* arShape1) {
    Segment segment;
    float startX = arShape1->origin.x;
    float startY = arShape1->origin.y;
    float startZ = arShape1->origin.z;
    float endX = startX + arShape1->extent.x;
    float endY = startY + arShape1->extent.y;
    float endZ = startZ + arShape1->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape1->extra;
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape_AABB_2(&segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_AABB_2

// @f4 0x14098f290  game/ai/combat/CombatMathUtilities.cpp:2085
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Box_2 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Box_2(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Box_2(SegmentSource* arShape1) {
    Segment segment;
    float startX = arShape1->origin.x;
    float startY = arShape1->origin.y;
    float startZ = arShape1->origin.z;
    float endX = startX + arShape1->extent.x;
    float endY = startY + arShape1->extent.y;
    float endZ = startZ + arShape1->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape1->extra;
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Box_2(&segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Box_2

// @f4 0x14098f340  game/ai/combat/CombatMathUtilities.cpp:2085
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Capsule_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const NiPoint3 &from, const NiPoint3 &to, float r)
      : axis(from, to), radius(r) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
template<class A, class B> class CalculateDistanceDispatcher3 {
public:
  static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistance_SweptShape_Capsule(const SweptShape<Capsule>&, const Capsule&);

template<>
// src: PC_PDB_2019 0x14098f340
float CalculateDistanceDispatcher3<SweptShape<Sphere>, SweptShape<Capsule> >::CalculateDistance(
    const SweptShape<Sphere>& arShape1, const SweptShape<Capsule>& arShape2)
{
  const Sphere& sphere = arShape1.baseShape;
  Capsule capsule(sphere.center, sphere.center + arShape1.sweep, sphere.radius);
  return CombatMathUtilities_CalculateDistance_SweptShape_Capsule(arShape2, capsule);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Capsule_2

// @f4 0x14098f3f0  game/ai/combat/CombatMathUtilities.cpp:2085
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Cone_2 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Cone_2(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Cone_2(SegmentSource* arShape1) {
    Segment segment;
    float startX = arShape1->origin.x;
    float startY = arShape1->origin.y;
    float startZ = arShape1->origin.z;
    float endX = startX + arShape1->extent.x;
    float endY = startY + arShape1->extent.y;
    float endZ = startZ + arShape1->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape1->extra;
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Cone_2(&segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Cone_2

// @f4 0x14098f4a0  game/ai/combat/CombatMathUtilities.cpp:2085
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape_HalfSpace_2(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_HalfSpace_2(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape_HalfSpace_2(&segment);
}

// @f4 0x14098f550  game/ai/combat/CombatMathUtilities.cpp:2085
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Point_2 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Point_2(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Point_2(SegmentSource* arShape1) {
    Segment segment;
    float startX = arShape1->origin.x;
    float startY = arShape1->origin.y;
    float startZ = arShape1->origin.z;
    float endX = startX + arShape1->extent.x;
    float endY = startY + arShape1->extent.y;
    float endZ = startZ + arShape1->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape1->extra;
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Point_2(&segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Point_2

// @f4 0x14098f600  game/ai/combat/CombatMathUtilities.cpp:2085
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_AABB_3 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CalculateDistance_Capsule_AABB(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_AABB_3(SegmentSource* arShape1) {
    Segment segment;
    float startX = arShape1->origin.x;
    float startY = arShape1->origin.y;
    float startZ = arShape1->origin.z;
    float endX = startX + arShape1->extent.x;
    float endY = startY + arShape1->extent.y;
    float endZ = startZ + arShape1->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape1->extra;
    CombatMathUtilities_CalculateDistance_Capsule_AABB(&segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_AABB_3

// @f4 0x14098f6b0  game/ai/combat/CombatMathUtilities.cpp:2085
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Box_3 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CalculateDistance_Capsule_Box(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Box_3(SegmentSource* arShape1) {
    Segment segment;
    float startX = arShape1->origin.x;
    float startY = arShape1->origin.y;
    float startZ = arShape1->origin.z;
    float endX = startX + arShape1->extent.x;
    float endY = startY + arShape1->extent.y;
    float endZ = startZ + arShape1->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape1->extra;
    CombatMathUtilities_CalculateDistance_Capsule_Box(&segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Box_3

// @f4 0x14098f850  game/ai/combat/CombatMathUtilities.cpp:2085
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CalculateDistance_Capsule_Cone(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Cone_3(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    CombatMathUtilities_CalculateDistance_Capsule_Cone(&segment);
}

// @f4 0x14098f900  game/ai/combat/CombatMathUtilities.cpp:2085
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_HalfSpace_3 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CalculateDistance_Capsule_HalfSpace(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_HalfSpace_3(SegmentSource* arShape1) {
    Segment segment;
    float startX = arShape1->origin.x;
    float startY = arShape1->origin.y;
    float startZ = arShape1->origin.z;
    float endX = startX + arShape1->extent.x;
    float endY = startY + arShape1->extent.y;
    float endZ = startZ + arShape1->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape1->extra;
    CombatMathUtilities_CalculateDistance_Capsule_HalfSpace(&segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_HalfSpace_3

// @f4 0x14098fb90  game/ai/combat/CombatMathUtilities.cpp:2086
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_AABB_SweptShape {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CalculateDistance_AABB_Capsule(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_AABB_SweptShape(void* arShape1, SegmentSource* arShape2) {
    Segment segment;
    float startX = arShape2->origin.x;
    float startY = arShape2->origin.y;
    float startZ = arShape2->origin.z;
    float endX = startX + arShape2->extent.x;
    float endY = startY + arShape2->extent.y;
    float endZ = startZ + arShape2->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape2->extra;
    return CombatMathUtilities_CalculateDistance_AABB_Capsule(arShape1, &segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_AABB_SweptShape

// @f4 0x14098fdd0  game/ai/combat/CombatMathUtilities.cpp:2086
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Box_SweptShape {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CalculateDistance_Box_Capsule(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Box_SweptShape(void* arShape1, SegmentSource* arShape2) {
    Segment segment;
    float startX = arShape2->origin.x;
    float startY = arShape2->origin.y;
    float startZ = arShape2->origin.z;
    float endX = startX + arShape2->extent.x;
    float endY = startY + arShape2->extent.y;
    float endZ = startZ + arShape2->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape2->extra;
    return CombatMathUtilities_CalculateDistance_Box_Capsule(arShape1, &segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Box_SweptShape

// @f4 0x140990310  game/ai/combat/CombatMathUtilities.cpp:2086
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CalculateDistance_Cone_Capsule(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Cone_SweptShape(void* context, SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    return CombatMathUtilities_CalculateDistance_Cone_Capsule(context, &segment);
}

// @f4 0x140990550  game/ai/combat/CombatMathUtilities.cpp:2086
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_HalfSpace_SweptShape {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CalculateDistance_HalfSpace_Capsule(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_HalfSpace_SweptShape(void* arShape1, SegmentSource* arShape2) {
    Segment segment;
    float startX = arShape2->origin.x;
    float startY = arShape2->origin.y;
    float startZ = arShape2->origin.z;
    float endX = startX + arShape2->extent.x;
    float endY = startY + arShape2->extent.y;
    float endZ = startZ + arShape2->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = arShape2->extra;
    return CombatMathUtilities_CalculateDistance_HalfSpace_Capsule(arShape1, &segment);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_HalfSpace_SweptShape

// @f4 0x140990c10  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[0x28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB

// @f4 0x140990d10  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Box {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Box_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Box(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Box_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Box(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Box

// @f4 0x140990e10  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Capsule {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Capsule_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Capsule_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Capsule

// @f4 0x140990f10  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Cone {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Cone_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Cone(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Cone_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Cone(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Cone

// @f4 0x140991010  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_HalfSpace {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_HalfSpace_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_HalfSpace(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_HalfSpace_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_HalfSpace(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_HalfSpace

// @f4 0x140991110  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Point {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Point_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Point(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Point_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Point(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Point

// @f4 0x140991210  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Sphere {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Sphere_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Sphere(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Sphere_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Sphere(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Sphere

// @f4 0x140991310  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_AABB_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_2

// @f4 0x140991410  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Box_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Box_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Box_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Box_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Box_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Box_2

// @f4 0x140991510  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Capsule_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Capsule_2

// @f4 0x140991610  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Cone_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Cone_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Cone_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Cone_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Cone_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Cone_2

// @f4 0x140991710  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_HalfSpace_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_HalfSpace_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_HalfSpace_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_AABB_HalfSpace_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_HalfSpace_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_HalfSpace_2

// @f4 0x140991810  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Point_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Point_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Point_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Point_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Point_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Point_2

// @f4 0x140991910  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Sphere_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_AABB_Sphere(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_AABB_Sphere(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_AABB_Sphere(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_AABB_Sphere(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Sphere_2

// @f4 0x140991a10  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_AABB_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_AABB_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_3

// @f4 0x140991a20  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Box_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_AABB_Box_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Box_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_AABB_Box_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Box_3

// @f4 0x140991a30  game/ai/combat/CombatMathUtilities.cpp:2093
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Capsule_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule_3();
    return;
}

// @f4 0x140991a40  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Cone_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_AABB_Cone_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Cone_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_AABB_Cone_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Cone_3

// @f4 0x140991a50  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_HalfSpace_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_AABB_HalfSpace_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_HalfSpace_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_AABB_HalfSpace_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_HalfSpace_3

// @f4 0x140991a60  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Point_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_AABB_Point_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Point_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_AABB_Point_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Point_3

// @f4 0x140991a70  game/ai/combat/CombatMathUtilities.cpp:2093
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_AABB_Sphere();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Sphere_3(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_AABB_Sphere();
    return;
}

// @f4 0x140991a80  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box {


extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

namespace CombatMathUtilities {
struct ShapeFlags {
    unsigned char flag0 : 1;
    unsigned char moving : 1;
    unsigned char remaining : 6;

    ShapeFlags() : flag0(0), moving(0), remaining(0) {}
};
static_assert(sizeof(ShapeFlags) == 1, "Shape flags occupy one byte");

class Shape {
public:
    unsigned short index;
    unsigned char type;
    ShapeFlags flags;

    Shape(unsigned char shapeType) : index(0), type(shapeType), flags() {}
    bool HasFlag(unsigned bit) const {
        const char packed = *reinterpret_cast<const char*>(&flags);
        return ((static_cast<unsigned>(packed) >> bit) & 1) != 0;
    }
    void SetMoving(bool enabled) { flags.moving = enabled; }
};

class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};

template<class T> class SweptShape : public Shape {
public:
    T shape;
    NiPoint3 sweep;
    SweptShape(const T& shape, const NiPoint3& sweep, bool abMoving = false);
};

template<>
inline SweptShape<SweptShape<Box> >::SweptShape(
    const SweptShape<Box>& baseShape, const NiPoint3& translation, bool abMoving)
    : Shape(CombatMathUtilities_ShapeT_uiShapeType_Box), shape(baseShape), sweep(translation)
{
    SetMoving(abMoving);
}

template<class S1, class S2> class CalculateDistanceDispatcher {
public:
    static float CalculateDistance(const Shape& arShape1, const Shape& arShape2);
};
typedef SweptShape<SweptShape<Box> > SweptBox2;
}

extern float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_2(const CombatMathUtilities::Shape&, const CombatMathUtilities::Shape&);
extern float CombatMathUtilities_CalculateDistance_SweptShape_Box(const CombatMathUtilities::SweptBox2&, const CombatMathUtilities::SweptBox2&);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x140991a80
float CalculateDistanceDispatcher<SweptBox2, SweptBox2>::CalculateDistance(const Shape& arShape1, const Shape& arShape2)
{
    const SweptBox2& first = static_cast<const SweptBox2&>(arShape1);
    const SweptBox2& second = static_cast<const SweptBox2&>(arShape2);
    if (first.HasFlag(1) && second.HasFlag(1)) {
        SweptBox2 relative(first.shape, first.sweep - second.sweep);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_2(relative, second.shape);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Box(first, second);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box

// @f4 0x140991bd0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB {

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget30Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
	int m_unk28;  // 2C in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x30.
struct QueryTarget30
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget30Part m_part;  // 04
	NiPoint3 m_position;     // 30

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB_2(QueryShape90* a_shape, QueryTarget30Part* a_target, QueryShape90* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_AABB(QueryShape90* a_shape, QueryTarget30* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_AABB.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB(QueryShape90* arShape1, QueryTarget30* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape90 local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB_2(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_AABB(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB

// @f4 0x140991d20  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Capsule {

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget38Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
	int m_unk28;  // 2C in the target
	int m_unk2C;  // 30 in the target
	int m_unk30;  // 34 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x38.
struct QueryTarget38
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget38Part m_part;  // 04
	NiPoint3 m_position;     // 38

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Capsule_2(QueryShape90* a_shape, QueryTarget38Part* a_target, QueryShape90* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule(QueryShape90* a_shape, QueryTarget38* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Capsule(QueryShape90* arShape1, QueryTarget38* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape90 local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Capsule_2(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Capsule

// @f4 0x140991e70  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Cone {

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget3CPart
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
	int m_unk28;  // 2C in the target
	int m_unk2C;  // 30 in the target
	int m_unk30;  // 34 in the target
	int m_unk34;  // 38 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x3C.
struct QueryTarget3C
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget3CPart m_part;  // 04
	NiPoint3 m_position;     // 3C

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Cone_2(QueryShape90* a_shape, QueryTarget3CPart* a_target, QueryShape90* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_Cone(QueryShape90* a_shape, QueryTarget3C* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_Cone.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Cone(QueryShape90* arShape1, QueryTarget3C* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape90 local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Cone_2(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_Cone(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Cone

// @f4 0x140991fc0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace {

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget34Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
	int m_unk28;  // 2C in the target
	int m_unk2C;  // 30 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x34.
struct QueryTarget34
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget34Part m_part;  // 04
	NiPoint3 m_position;     // 34

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace_2(QueryShape90* a_shape, QueryTarget34Part* a_target, QueryShape90* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_HalfSpace(QueryShape90* a_shape, QueryTarget34* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_HalfSpace.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace(QueryShape90* arShape1, QueryTarget34* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape90 local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace_2(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_HalfSpace(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace

// @f4 0x140992110  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Point {


extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

namespace CombatMathUtilities {
struct ShapeFlags {
    unsigned char flag0 : 1;
    unsigned char moving : 1;
    unsigned char remaining : 6;

    ShapeFlags() : flag0(0), moving(0), remaining(0) {}
};
static_assert(sizeof(ShapeFlags) == 1, "Shape flags occupy one byte");

class Shape {
public:
    unsigned short index;
    unsigned char type;
    ShapeFlags flags;

    Shape(unsigned char shapeType) : index(0), type(shapeType), flags() {}
    bool HasFlag(unsigned bit) const {
        const char packed = *reinterpret_cast<const char*>(&flags);
        return ((static_cast<unsigned>(packed) >> bit) & 1) != 0;
    }
    void SetMoving(bool enabled) { flags.moving = enabled; }
};

class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};

class Point : public Shape {
public:
    NiPoint3 Position;
};

template<class T> class SweptShape : public Shape {
public:
    T shape;
    NiPoint3 sweep;
    SweptShape(const T& shape, const NiPoint3& sweep, bool abMoving = false);
};

template<>
inline SweptShape<SweptShape<Box> >::SweptShape(
    const SweptShape<Box>& baseShape, const NiPoint3& translation, bool abMoving)
    : Shape(CombatMathUtilities_ShapeT_uiShapeType_Box), shape(baseShape), sweep(translation)
{
    SetMoving(abMoving);
}

template<class S1, class S2> class CalculateDistanceDispatcher {
public:
    static float CalculateDistance(const Shape& arShape1, const Shape& arShape2);
};
typedef SweptShape<SweptShape<Box> > SweptBox2;
typedef SweptShape<SweptShape<Point> > SweptPoint2;
}

extern float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Point_2(const CombatMathUtilities::Shape&, const CombatMathUtilities::Shape&);
extern float CombatMathUtilities_CalculateDistance_SweptShape_Box_Point(const CombatMathUtilities::SweptBox2&, const CombatMathUtilities::SweptPoint2&);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x140992110
float CalculateDistanceDispatcher<SweptBox2, SweptPoint2>::CalculateDistance(const Shape& arShape1, const Shape& arShape2)
{
    const SweptBox2& box = static_cast<const SweptBox2&>(arShape1);
    const SweptPoint2& point = static_cast<const SweptPoint2&>(arShape2);
    if (box.HasFlag(1) && point.HasFlag(1)) {
        SweptBox2 relative(box.shape, box.sweep - point.sweep);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Point_2(relative, point.shape);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Box_Point(box, point);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Point

// @f4 0x140992260  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Sphere {

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget28Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x28.
struct QueryTarget28
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget28Part m_part;  // 04
	NiPoint3 m_position;     // 28

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Sphere_2(QueryShape90* a_shape, QueryTarget28Part* a_target, QueryShape90* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_Sphere(QueryShape90* a_shape, QueryTarget28* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_Sphere.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Sphere(QueryShape90* arShape1, QueryTarget28* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape90 local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Sphere_2(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_Sphere(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Sphere

// @f4 0x1409923b0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB_2 {

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget20Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x20.
struct QueryTarget20
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget20Part m_part;  // 04
	NiPoint3 m_position;     // 20

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistance_SweptShape_Box_AABB_3(QueryShape90* a_shape, QueryTarget20Part* a_target, QueryShape90* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_AABB_2(QueryShape90* a_shape, QueryTarget20* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_AABB_2.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB_2(QueryShape90* arShape1, QueryTarget20* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape90 local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistance_SweptShape_Box_AABB_3(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_AABB_2(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB_2

// @f4 0x140992500  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_2 {

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x10 in the target).
struct QueryTarget70Part
{
	int m_unk00;  // 10 in the target
	int m_unk04;  // 14 in the target
	int m_unk08;  // 18 in the target
	int m_unk0C;  // 1C in the target
	int m_unk10;  // 20 in the target
	int m_unk14;  // 24 in the target
	int m_unk18;  // 28 in the target
	int m_unk1C;  // 2C in the target
	int m_unk20;  // 30 in the target
	int m_unk24;  // 34 in the target
	int m_unk28;  // 38 in the target
	int m_unk2C;  // 3C in the target
	int m_unk30;  // 40 in the target
	int m_unk34;  // 44 in the target
	int m_unk38;  // 48 in the target
	int m_unk3C;  // 4C in the target
	int m_unk40;  // 50 in the target
	int m_unk44;  // 54 in the target
	int m_unk48;  // 58 in the target
	int m_unk4C;  // 5C in the target
	int m_unk50;  // 60 in the target
	int m_unk54;  // 64 in the target
	int m_unk58;  // 68 in the target
	int m_unk5C;  // 6C in the target
};

// The target: flag bits at +3, the part at +0x10, its position at +0x70.
struct QueryTarget70
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	QueryTarget70Part m_part;  // 10
	NiPoint3 m_position;     // 70

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistance_SweptShape_Box_3(QueryShape90* a_shape, QueryTarget70Part* a_target, QueryShape90* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_2(QueryShape90* a_shape, QueryTarget70* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_2.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_2(QueryShape90* arShape1, QueryTarget70* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape90 local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistance_SweptShape_Box_3(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_2(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_2

// @f4 0x140992650  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Capsule_2 {

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget28Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x28.
struct QueryTarget28
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget28Part m_part;  // 04
	NiPoint3 m_position;     // 28

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_3(QueryShape90* a_shape, QueryTarget28Part* a_target, QueryShape90* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_2(QueryShape90* a_shape, QueryTarget28* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_2.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Capsule_2(QueryShape90* arShape1, QueryTarget28* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape90 local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_3(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_2(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Capsule_2

// @f4 0x1409927a0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Cone_2 {

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget2CPart
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x2C.
struct QueryTarget2C
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget2CPart m_part;  // 04
	NiPoint3 m_position;     // 2C

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistance_SweptShape_Box_Cone_3(QueryShape90* a_shape, QueryTarget2CPart* a_target, QueryShape90* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_Cone_2(QueryShape90* a_shape, QueryTarget2C* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_Cone_2.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Cone_2(QueryShape90* arShape1, QueryTarget2C* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape90 local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistance_SweptShape_Box_Cone_3(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_Cone_2(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Cone_2

// @f4 0x1409928f0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace_2 {

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget24Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x24.
struct QueryTarget24
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget24Part m_part;  // 04
	NiPoint3 m_position;     // 24

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistance_SweptShape_Box_HalfSpace_3(QueryShape90* a_shape, QueryTarget24Part* a_target, QueryShape90* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_HalfSpace_2(QueryShape90* a_shape, QueryTarget24* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_HalfSpace_2.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace_2(QueryShape90* arShape1, QueryTarget24* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape90 local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistance_SweptShape_Box_HalfSpace_3(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_HalfSpace_2(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace_2

// @f4 0x140992a40  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Point_2 {

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget14Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x14.
struct QueryTarget14
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget14Part m_part;  // 04
	NiPoint3 m_position;     // 14

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistance_SweptShape_Box_Point_3(QueryShape90* a_shape, QueryTarget14Part* a_target, QueryShape90* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_Point_2(QueryShape90* a_shape, QueryTarget14* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_Point_2.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Point_2(QueryShape90* arShape1, QueryTarget14* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape90 local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistance_SweptShape_Box_Point_3(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_Point_2(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Point_2

// @f4 0x140992b90  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Sphere_2 {

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget18Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x18.
struct QueryTarget18
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget18Part m_part;  // 04
	NiPoint3 m_position;     // 18

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Box_Sphere(QueryShape90* a_shape, QueryTarget18Part* a_target, QueryShape90* a_source);
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Box_Sphere(QueryShape90* a_shape, QueryTarget18* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Box_Sphere.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Sphere_2(QueryShape90* arShape1, QueryTarget18* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape90 local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Box_Sphere(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Box_Sphere(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Sphere_2

// @f4 0x140992ce0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Box_AABB_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Box_AABB_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB_3

// @f4 0x140992cf0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Box_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Box_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_3

// @f4 0x140992d00  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Capsule_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Capsule_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Capsule_3

// @f4 0x140992d10  game/ai/combat/CombatMathUtilities.cpp:2093
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Box_Cone_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Cone_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Box_Cone_3();
    return;
}

// @f4 0x140992d20  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Box_HalfSpace_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Box_HalfSpace_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace_3

// @f4 0x140992d30  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Point_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Box_Point_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Point_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Box_Point_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Point_3

// @f4 0x140992d40  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Sphere_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Box_Sphere();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Sphere_3(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Box_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Sphere_3

// @f4 0x140992d50  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[13];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Capsule_2(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_2(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule

// @f4 0x140992e60  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_AABB {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[11];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Capsule_AABB(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_AABB_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_AABB(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_AABB_2(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_AABB(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_AABB

// @f4 0x140992f70  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Box {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    uint32_t head[3];
    float body[32];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Box(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Box_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Box(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Box_2(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Box(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Box

// @f4 0x140993090  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Cone {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[14];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Cone(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Cone_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Cone(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Cone_2(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Cone(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Cone

// @f4 0x1409931a0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_HalfSpace {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[12];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Capsule_HalfSpace(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_HalfSpace_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_HalfSpace(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_HalfSpace_2(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_HalfSpace(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_HalfSpace

// @f4 0x1409932b0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Point {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[8];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Point(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Point_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Point(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Point_2(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Point(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Point

// @f4 0x1409933c0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Sphere {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[9];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Sphere(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Sphere_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Sphere(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Sphere_2(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Sphere(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Sphere

// @f4 0x1409934d0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_AABB_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[7];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Capsule_AABB_2(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistance_SweptShape_Capsule_AABB_3(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_AABB_2(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_AABB_3(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_AABB_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_AABB_2

// @f4 0x1409935e0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Box_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float head[3];
    float body[24];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Box_2(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Box_3(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Box_2(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Box_3(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Box_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Box_2

// @f4 0x1409936f0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[9];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Capsule_3(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistance_SweptShape_Capsule_4(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_2(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_4(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_3(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_2

// @f4 0x140993800  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Cone_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[10];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Cone_2(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Cone_3(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Cone_2(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Cone_3(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Cone_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Cone_2

// @f4 0x140993910  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_HalfSpace_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[8];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Capsule_HalfSpace_2(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistance_SweptShape_Capsule_HalfSpace_3(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_HalfSpace_2(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_HalfSpace_3(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_HalfSpace_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_HalfSpace_2

// @f4 0x140993a20  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Point_2 {

struct CollisionShape
{
    uint8_t unk00[0x10];
    NiPoint3 center;  // 10
};

extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct CollisionQuery
{
    uint16_t unk00;    // 00
    uint8_t layer;     // 02
    int8_t flags;      // 03
    int32_t unk04;     // 04
    int32_t unk08;     // 08
    float unk0C;       // 0C
    float unk10;       // 10
    float unk14;       // 14
    float unk18;       // 18
    float unk1C;       // 1C
    float unk20;       // 20
    float unk24;       // 24
    float unk28;       // 28
    float unk2C;       // 2C
    float unk30;       // 30
    float unk34;       // 34
    NiPoint3 position; // 38

    bool IsEnabled() const { return (static_cast<uint32_t>(flags) >> 1) & 1; }

    CollisionQuery(const CollisionQuery& source, const NiPoint3& offset)
        : unk00(0),
          layer(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2),
          flags(0),
          unk04(source.unk04),
          unk08(source.unk08),
          unk0C(source.unk0C),
          unk10(source.unk10),
          unk14(source.unk14),
          unk18(source.unk18),
          unk1C(source.unk1C),
          unk20(source.unk20),
          unk24(source.unk24),
          unk28(source.unk28),
          unk2C(source.unk2C),
          unk30(source.unk30),
          unk34(source.unk34),
          position(offset)
    {
    }
};

struct CollisionObject
{
    uint8_t unk00[3];
    int8_t flags;          // 03
    CollisionShape shape;  // 04

    bool IsEnabled() const { return (static_cast<uint32_t>(flags) >> 1) & 1; }
};

void CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Point_3(const CollisionQuery* query, const CollisionShape* shape);
void CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Point_2(const CollisionQuery* query, const CollisionObject* object);

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Point_2(const CollisionQuery* arShape1, const CollisionObject* arShape2)
{
    if (arShape1->IsEnabled() && arShape2->IsEnabled())
    {
        CollisionQuery local(*arShape1, arShape1->position - arShape2->shape.center);
        CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Point_3(&local, &arShape2->shape);
    }
    else
    {
        CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Point_2(arShape1, arShape2);
    }
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Point_2

// @f4 0x140993b30  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Sphere_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[5];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Capsule_Sphere(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Capsule_Sphere(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Sphere_2(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Capsule_Sphere(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Capsule_Sphere(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Sphere_2

// @f4 0x140993c40  game/ai/combat/CombatMathUtilities.cpp:2093
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Capsule_AABB_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_AABB_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Capsule_AABB_3();
    return;
}

// @f4 0x140993c50  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Box_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Box_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Box_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Box_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Box_3

// @f4 0x140993c60  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Capsule_4();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Capsule_4();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_3

// @f4 0x140993c70  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Cone_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Cone_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Cone_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Cone_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Cone_3

// @f4 0x140993c80  game/ai/combat/CombatMathUtilities.cpp:2093
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Capsule_HalfSpace_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_HalfSpace_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Capsule_HalfSpace_3();
    return;
}

// @f4 0x140993c90  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Point_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Point_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Point_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Point_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Point_3

// @f4 0x140993ca0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Sphere_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Capsule_Sphere();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Sphere_3(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Capsule_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Sphere_3

// @f4 0x140993cb0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[14];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Cone(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_2(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone

// @f4 0x140993dd0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_AABB {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[11];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Cone_AABB(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_AABB_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_AABB(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_AABB_2(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_AABB(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_AABB

// @f4 0x140993ef0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Box {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    uint32_t head[3];
    float body[32];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Cone_Box(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Box_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Box(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Box_2(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Box(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Box

// @f4 0x140994010  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Capsule {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[13];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Capsule_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Capsule(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Capsule_2(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Capsule

// @f4 0x140994130  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_HalfSpace {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[12];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Cone_HalfSpace(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_HalfSpace_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_HalfSpace(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_HalfSpace_2(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_HalfSpace(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_HalfSpace

// @f4 0x140994250  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Point {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[8];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Cone_Point(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Point_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Point(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Point_2(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Point(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Point

// @f4 0x140994370  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Sphere {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[9];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Cone_Sphere(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Sphere_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Sphere(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Sphere_2(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Sphere(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Sphere

// @f4 0x140994490  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_AABB_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[7];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Cone_AABB_2(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistance_SweptShape_Cone_AABB_3(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_AABB_2(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistance_SweptShape_Cone_AABB_3(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_AABB_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_AABB_2

// @f4 0x1409945b0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Box_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float head[3];
    float body[24];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Cone_Box_2(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistance_SweptShape_Cone_Box_3(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Box_2(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Box_3(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Box_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Box_2

// @f4 0x1409946d0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Capsule_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[9];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule_2(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule_3(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Capsule_2(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule_3(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Capsule_2

// @f4 0x1409947f0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[10];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Cone_2(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistance_SweptShape_Cone_3(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_2(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistance_SweptShape_Cone_3(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_2

// @f4 0x140994910  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_HalfSpace_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[8];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Cone_HalfSpace_2(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistance_SweptShape_Cone_HalfSpace_3(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_HalfSpace_2(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistance_SweptShape_Cone_HalfSpace_3(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_HalfSpace_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_HalfSpace_2

// @f4 0x140994a30  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Point_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[4];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_Cone_Point_2(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistance_SweptShape_Cone_Point_3(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Point_2(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Point_3(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Point_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Point_2

// @f4 0x140994b50  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Sphere_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[5];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Cone_Sphere(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Cone_Sphere(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Sphere_2(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Cone_Sphere(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Cone_Sphere(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Sphere_2

// @f4 0x140994c70  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_AABB_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Cone_AABB_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_AABB_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Cone_AABB_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_AABB_3

// @f4 0x140994c80  game/ai/combat/CombatMathUtilities.cpp:2093
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Cone_Box_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Box_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Cone_Box_3();
    return;
}

// @f4 0x140994c90  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Capsule_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Capsule_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Capsule_3

// @f4 0x140994ca0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Cone_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Cone_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_3

// @f4 0x140994cb0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_HalfSpace_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Cone_HalfSpace_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_HalfSpace_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Cone_HalfSpace_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_HalfSpace_3

// @f4 0x140994cc0  game/ai/combat/CombatMathUtilities.cpp:2093
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Cone_Point_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Point_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Cone_Point_3();
    return;
}

// @f4 0x140994cd0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Sphere_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Cone_Sphere();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Sphere_3(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Cone_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Sphere_3

// @f4 0x140994ce0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.f30 = arShape1->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace

// @f4 0x140994de0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_AABB {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;

struct Point
{
    float x, y, z;

    Point operator-(const Point& other) const
    {
        Point difference = { x - other.x, y - other.y, z - other.z };
        return difference;
    }
};

struct ShapeHeader
{
    uint16_t shapeType;
    uint8_t collisionGroup;
    int8_t flags;

    ShapeHeader() : shapeType(0), collisionGroup(CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2), flags(0) {}

    bool HasFastDistance() const
    {
        return (static_cast<uint32_t>(flags) >> 1) & 1;
    }
};

struct CylinderGeometry
{
    float radius;
    float halfHeight;
    float basis[3][3];
    Point center;
};

struct CylinderShape
{
    ShapeHeader header;
    CylinderGeometry geometry;
};

struct BoxGeometry
{
    Point extents;
    float basis[3][3];
    Point center;

    BoxGeometry(const BoxGeometry& box, const CylinderGeometry& origin)
    {
        Point relativeCenter = box.center - origin.center;
        memcpy(&extents.x, &box.extents.x, sizeof(float));
        memcpy(&extents.y, &box.extents.y, sizeof(float));
        extents.z = box.extents.z;
        basis[0][0] = box.basis[0][0];
        basis[0][1] = box.basis[0][1];
        basis[0][2] = box.basis[0][2];
        basis[1][0] = box.basis[1][0];
        basis[1][1] = box.basis[1][1];
        basis[1][2] = box.basis[1][2];
        basis[2][0] = box.basis[2][0];
        basis[2][1] = box.basis[2][1];
        basis[2][2] = box.basis[2][2];
        center = relativeCenter;
    }
};

struct BoxShape
{
    ShapeHeader header;
    BoxGeometry geometry;

    BoxShape(const BoxGeometry& box, const CylinderGeometry& origin) : geometry(box, origin) {}
};

float CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_AABB(const BoxShape& left, const CylinderShape& right);
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_AABB_2(const BoxShape& relativeLeft, const CylinderGeometry& right);

float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_AABB(const BoxShape& arShape1, const CylinderShape& arShape2)
{
    if (arShape1.header.HasFastDistance() && arShape2.header.HasFastDistance())
    {
        const CylinderGeometry& rightGeometry = arShape2.geometry;
        BoxShape relativeLeft(arShape1.geometry, rightGeometry);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_AABB_2(relativeLeft, rightGeometry);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_AABB(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_AABB

// @f4 0x140994ee0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Box {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    uint32_t head[3];
    float body[32];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[10];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Box(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Box_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Box(ShapeBound* arShape1, BoundTarget* arShape2)
{
    if (arShape1->IsActive() && arShape2->IsActive())
    {
        Offset3 d(arShape1->center[0] - arShape2->center[0], arShape1->center[1] - arShape2->center[1], arShape1->center[2] - arShape2->center[2]);
        ShapeBound local(*arShape1, d);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Box_2(&local, arShape2->body);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Box(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Box

// @f4 0x140994ff0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Capsule {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Capsule_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.f30 = arShape1->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Capsule_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Capsule

// @f4 0x1409950f0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Cone {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Cone_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Cone(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.f30 = arShape1->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Cone_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Cone(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Cone

// @f4 0x1409951f0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Point {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Point_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Point(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.f30 = arShape1->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Point_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Point(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Point

// @f4 0x1409952f0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Sphere {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Sphere_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Sphere(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.f30 = arShape1->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Sphere_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Sphere(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Sphere

// @f4 0x1409953f0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_AABB_2 {
struct VolumeBasis
{
    float radius;
    float basis[3][3];
};

struct VolumeShape
{
    uint32_t geometry;
    uint32_t filter;
    VolumeBasis basis;
};

struct Volume
{
    uint16_t categoryAndLayer;
    uint8_t mode;
    int8_t flags;
    VolumeShape shape;
    Point3 position;

    bool IsLocal() const { return (flags & 2) ? true : false; }
};

struct QueryShape
{
    uint32_t geometry;
    uint32_t filter;
    float bounds[5];
    Point3 position;
};

struct QueryVolume
{
    uint16_t categoryAndLayer;
    uint8_t mode;
    int8_t flags;
    QueryShape shape;

    bool IsLocal() const { return (flags & 2) ? true : false; }
};

extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;
bool CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_AABB_3(const Volume* volume, const QueryShape* query);
bool CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_AABB_2(const Volume* volume, const QueryVolume* query);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_AABB_2(const Volume* arShape1, const QueryVolume* arShape2)
{
    if (arShape1->IsLocal() && arShape2->IsLocal())
    {
        Point3 position = {
            arShape1->position.x - arShape2->shape.position.x,
            arShape1->position.y - arShape2->shape.position.y,
            arShape1->position.z - arShape2->shape.position.z
        };
        Volume relative = { 0, CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2, 0,
                            { arShape1->shape.geometry, arShape1->shape.filter, arShape1->shape.basis },
                            position };
        return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_AABB_3(&relative, &arShape2->shape);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_AABB_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_AABB_2

// @f4 0x1409954f0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Box_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Box_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Box_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.f30 = arShape1->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Box_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Box_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Box_2

// @f4 0x1409955f0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Capsule_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.f30 = arShape1->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Capsule_2

// @f4 0x1409956f0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Cone_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Cone_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Cone_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.f30 = arShape1->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Cone_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Cone_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Cone_2

// @f4 0x1409957f0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.f30 = arShape1->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_2

// @f4 0x1409958f0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Point_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Point_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Point_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.f30 = arShape1->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Point_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Point_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Point_2

// @f4 0x1409959f0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Sphere_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_HalfSpace_Sphere(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_HalfSpace_Sphere(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.f2c = arShape1->inner.f2c;
        q.f30 = arShape1->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_HalfSpace_Sphere(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_HalfSpace_Sphere(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Sphere_2

// @f4 0x140995af0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_AABB_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_AABB_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_AABB_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_AABB_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_AABB_3

// @f4 0x140995b00  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Box_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Box_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Box_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Box_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Box_3

// @f4 0x140995b10  game/ai/combat/CombatMathUtilities.cpp:2093
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Capsule_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule_3();
    return;
}

// @f4 0x140995b20  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Cone_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Cone_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Cone_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Cone_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Cone_3

// @f4 0x140995b30  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_3

// @f4 0x140995b40  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Point_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Point_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Point_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Point_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Point_3

// @f4 0x140995b50  game/ai/combat/CombatMathUtilities.cpp:2093
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_HalfSpace_Sphere();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Sphere_3(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_HalfSpace_Sphere();
    return;
}

// @f4 0x140995b60  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point

// @f4 0x140995c40  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_AABB {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_AABB_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_AABB(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_AABB_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_AABB(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_AABB

// @f4 0x140995d20  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Box {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Box_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_Box(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Box_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_Box(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Box

// @f4 0x140995e00  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Capsule {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Capsule_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Capsule_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Capsule

// @f4 0x140995ee0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Cone {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Cone_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_Cone(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Cone_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_Cone(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Cone

// @f4 0x140995fc0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_HalfSpace {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_HalfSpace_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_HalfSpace(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_HalfSpace_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_HalfSpace(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_HalfSpace

// @f4 0x1409960a0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Sphere {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Sphere_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_Sphere(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Sphere_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_Sphere(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Sphere

// @f4 0x140996180  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_AABB_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_AABB_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_AABB_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Point_AABB_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_AABB_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_AABB_2

// @f4 0x140996260  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Box_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_Box_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_Box_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Point_Box_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_Box_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Box_2

// @f4 0x140996340  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Capsule_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Capsule_2

// @f4 0x140996420  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Cone_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_Cone_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_Cone_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Point_Cone_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_Cone_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Cone_2

// @f4 0x140996500  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_HalfSpace_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_HalfSpace_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_HalfSpace_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Point_HalfSpace_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_HalfSpace_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_HalfSpace_2

// @f4 0x1409965e0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Point_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_2

// @f4 0x1409966c0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Sphere_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Point_Sphere(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Point_Sphere(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Point_Sphere(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Point_Sphere(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Sphere_2

// @f4 0x1409967a0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_AABB_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Point_AABB_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_AABB_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Point_AABB_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_AABB_3

// @f4 0x1409967b0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Box_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Point_Box_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Box_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Point_Box_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Box_3

// @f4 0x1409967c0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Capsule_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Capsule_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Capsule_3

// @f4 0x1409967d0  game/ai/combat/CombatMathUtilities.cpp:2093
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Point_Cone_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Cone_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Point_Cone_3();
    return;
}

// @f4 0x1409967e0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_HalfSpace_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Point_HalfSpace_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_HalfSpace_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Point_HalfSpace_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_HalfSpace_3

// @f4 0x1409967f0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Point_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Point_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_3

// @f4 0x140996800  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Sphere_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Point_Sphere();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Sphere_3(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Point_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Sphere_3

// @f4 0x140996810  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Sphere(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2_address;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Sphere(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere

// @f4 0x1409968f0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_AABB {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_AABB_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Sphere_AABB(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_AABB_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Sphere_AABB(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_AABB

// @f4 0x1409969d0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Box {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Box_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Box(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2_address;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Box_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Box(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Box

// @f4 0x140996ac0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Capsule {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Capsule_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Capsule(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2_address;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Capsule_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Capsule(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Capsule

// @f4 0x140996ba0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Cone {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Cone_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Cone(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2_address;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Cone_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Cone(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Cone

// @f4 0x140996c80  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_HalfSpace {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_HalfSpace_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Sphere_HalfSpace(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2_address;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_HalfSpace_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Sphere_HalfSpace(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_HalfSpace

// @f4 0x140996d60  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Point {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Point_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Point(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2_address;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Point_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Point(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Point

// @f4 0x140996e40  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_AABB_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Sphere_AABB_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Sphere_AABB_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2_address;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Sphere_AABB_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Sphere_AABB_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_AABB_2

// @f4 0x140996f20  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Box_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Box_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Box_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2_address;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Box_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Box_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Box_2

// @f4 0x140997000  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Capsule_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Capsule_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Capsule_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Capsule_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Capsule_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Capsule_2

// @f4 0x1409970e0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Cone_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Cone_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Cone_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Cone_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Cone_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Cone_2

// @f4 0x1409971c0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_HalfSpace_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Sphere_HalfSpace_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Sphere_HalfSpace_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Sphere_HalfSpace_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Sphere_HalfSpace_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_HalfSpace_2

// @f4 0x1409972a0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Point_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Point_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Point_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Point_3(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Point_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Point_2

// @f4 0x140997380  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Sphere(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f0c = arShape1->inner.f0c;
        float f10 = arShape1->inner.f10;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;
        q.u04 = arShape1->inner.u04;
        q.u08 = arShape1->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Sphere(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_2

// @f4 0x140997460  game/ai/combat/CombatMathUtilities.cpp:2093
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Sphere_AABB_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_AABB_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Sphere_AABB_3();
    return;
}

// @f4 0x140997470  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Box_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Box_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Box_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Box_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Box_3

// @f4 0x140997480  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Capsule_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Capsule_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Capsule_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Capsule_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Capsule_3

// @f4 0x140997490  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Cone_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Cone_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Cone_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Cone_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Cone_3

// @f4 0x1409974a0  game/ai/combat/CombatMathUtilities.cpp:2093
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Sphere_HalfSpace_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_HalfSpace_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Sphere_HalfSpace_3();
    return;
}

// @f4 0x1409974b0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Point_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Point_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Point_3(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Sphere_Point_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Point_3

// @f4 0x1409974c0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Sphere();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_3(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_3

// @f4 0x1409974d0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_AABB_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_4

// @f4 0x1409975a0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_4(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_4(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_5

// @f4 0x140997670  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Box_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Box_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Box_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Box_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Box_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Box_4

// @f4 0x140997750  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Capsule_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Capsule_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Capsule_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Capsule_4

// @f4 0x140997820  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Cone_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Cone_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Cone_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Cone_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Cone_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Cone_4

// @f4 0x1409978f0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_HalfSpace_4 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;


struct SweptAabbShape
{
    uint16_t unk00;    // 00
    uint8_t shapeType; // 02
    int8_t flags;      // 03
    uint32_t unk04;    // 04
    float unk08;       // 08
    float unk0C;       // 0C
    float unk10;       // 10
    float unk14;       // 14
    float unk18;       // 18
    float unk1C;       // 1C
    NiPoint3 center;   // 20

    // Copies the box of another shape with a new center; the copy gets a fresh header.
    SweptAabbShape(const SweptAabbShape& source, const NiPoint3& newCenter)
        : unk00(0), shapeType(CombatMathUtilities_ShapeT_uiShapeType_AABB), flags(0), unk04(source.unk04), unk08(source.unk08), unk0C(source.unk0C),
          unk10(source.unk10), unk14(source.unk14), unk18(source.unk18), unk1C(source.unk1C), center(newCenter)
    {
    }

    bool IsSwept() const { return (static_cast<uint32_t>(flags) >> 1) & 1; }
};

struct SweptShape
{
    uint16_t unk00;        // 00
    uint8_t shapeType;     // 02
    int8_t flags;          // 03
    SweptAabbShape inner;  // 04
    NiPoint3 offset;       // 30
};

struct DualSweptShape
{
    uint16_t unk00;     // 00
    uint8_t shapeType;  // 02
    int8_t flags;       // 03
    SweptShape inner;   // 04

    bool IsSwept() const { return (static_cast<uint32_t>(flags) >> 1) & 1; }
};

float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_HalfSpace_5(const SweptAabbShape* shape, const SweptShape* swept);
float CombatMathUtilities_CalculateDistance_SweptShape_AABB_HalfSpace_4(const SweptAabbShape* shape, const DualSweptShape* swept);

// When both shapes are swept, moves the box by the inner sweep offset and tests it against the inner swept shape;
// otherwise runs the general solver.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_HalfSpace_4(const SweptAabbShape* arShape1, const DualSweptShape* arShape2)
{
    if (arShape1->IsSwept() && arShape2->IsSwept())
    {
        SweptAabbShape moved(*arShape1, arShape1->center - arShape2->inner.offset);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_HalfSpace_5(&moved, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_HalfSpace_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_HalfSpace_4

// @f4 0x1409979c0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Point_4 {

// Default option byte for newly built query shapes.
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

// Common header of every query shape.
struct ShapeHeader {
    uint16_t kind;    // 00
    uint8_t options;  // 02
    int8_t flags;     // 03

    bool HasLocalTransform() const { return (static_cast<uint32_t>(flags) >> 1) & 1; }
};

// Box-like query shape: id, axis, extents and centre.
struct ShapeQuery {
    ShapeHeader header;  // 00
    uint32_t id;         // 04
    float axisX;         // 08
    float axisY;         // 0C
    float axisZ;         // 10
    float extentX;       // 14
    float extentY;       // 18
    float extentZ;       // 1C
    NiPoint3 position;   // 20

    ShapeQuery() {}

    // Copies the shape's id, axis and extents with a new centre and a fresh header.
    ShapeQuery(const ShapeQuery& source, const NiPoint3& centre)
    {
        header.flags = 0;
        header.kind = 0;
        header.options = CombatMathUtilities_ShapeT_uiShapeType_AABB;
        id = source.id;
        axisX = source.axisX;
        axisY = source.axisY;
        axisZ = source.axisZ;
        extentX = source.extentX;
        extentY = source.extentY;
        extentZ = source.extentZ;
        position = centre;
    }
};

// Shape that carries its own local query shape.
struct TransformedShape {
    ShapeHeader header;     // 00
    ShapeQuery localShape;  // 04
};

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Point_5(const ShapeQuery* shape, const ShapeQuery* other);
bool CombatMathUtilities_CalculateDistance_SweptShape_AABB_Point_4(const ShapeQuery* shape, const TransformedShape* other);

// Moves the shape into the other shape's local frame before testing them.
bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Point_4(const ShapeQuery* arShape1, const TransformedShape* arShape2)
{
    if (arShape1->header.HasLocalTransform() && arShape2->header.HasLocalTransform()) {
        const ShapeQuery& local = arShape2->localShape;
        ShapeQuery relative(*arShape1, arShape1->position - local.position);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Point_5(&relative, &local);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Point_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Point_4

// @f4 0x140997a90  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Sphere_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Sphere_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Sphere_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Sphere_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Sphere_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Sphere_4

// @f4 0x140997b60  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Box_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Box_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Box_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Box_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Box_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Box_5

// @f4 0x140997c30  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Capsule_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Capsule_5

// @f4 0x140997d00  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Cone_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Cone_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Cone_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Cone_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Cone_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Cone_5

// @f4 0x140997dd0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_HalfSpace_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_HalfSpace_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_HalfSpace_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_AABB_HalfSpace_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_HalfSpace_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_HalfSpace_5

// @f4 0x140997ea0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Point_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Point_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_AABB_Point_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Point_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_AABB_Point_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Point_5

// @f4 0x140997f70  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Sphere_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_AABB_Sphere_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_AABB_Sphere_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_AABB_Sphere_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_AABB_Sphere_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Sphere_5

// @f4 0x140998040  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_AABB_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_AABB_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_6

// @f4 0x140998050  game/ai/combat/CombatMathUtilities.cpp:2093
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_AABB_Box_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Box_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_AABB_Box_6();
    return;
}

// @f4 0x140998060  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Capsule_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Capsule_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_AABB_Capsule_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Capsule_6

// @f4 0x140998070  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Cone_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_AABB_Cone_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Cone_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_AABB_Cone_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Cone_6

// @f4 0x140998080  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_HalfSpace_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_AABB_HalfSpace_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_HalfSpace_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_AABB_HalfSpace_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_HalfSpace_6

// @f4 0x140998090  game/ai/combat/CombatMathUtilities.cpp:2093
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_AABB_Point_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Point_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_AABB_Point_6();
    return;
}

// @f4 0x1409980a0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Sphere_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_AABB_Sphere_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Sphere_6(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_AABB_Sphere_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_AABB_Sphere_6

// @f4 0x1409980b0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_4 {

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x10 in the target).
struct QueryTarget70Part
{
	int m_unk00;  // 10 in the target
	int m_unk04;  // 14 in the target
	int m_unk08;  // 18 in the target
	int m_unk0C;  // 1C in the target
	int m_unk10;  // 20 in the target
	int m_unk14;  // 24 in the target
	int m_unk18;  // 28 in the target
	int m_unk1C;  // 2C in the target
	int m_unk20;  // 30 in the target
	int m_unk24;  // 34 in the target
	int m_unk28;  // 38 in the target
	int m_unk2C;  // 3C in the target
	int m_unk30;  // 40 in the target
	int m_unk34;  // 44 in the target
	int m_unk38;  // 48 in the target
	int m_unk3C;  // 4C in the target
	int m_unk40;  // 50 in the target
	int m_unk44;  // 54 in the target
	int m_unk48;  // 58 in the target
	int m_unk4C;  // 5C in the target
	int m_unk50;  // 60 in the target
	int m_unk54;  // 64 in the target
	int m_unk58;  // 68 in the target
	int m_unk5C;  // 6C in the target
};

// The target: flag bits at +3, the part at +0x10, its position at +0x70.
struct QueryTarget70
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	QueryTarget70Part m_part;  // 10
	NiPoint3 m_position;     // 70

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistance_SweptShape_Box_5(QueryShape* a_shape, QueryTarget70Part* a_target, QueryShape* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_4(QueryShape* a_shape, QueryTarget70* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_4.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_4(QueryShape* arShape1, QueryTarget70* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistance_SweptShape_Box_5(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_4(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_4

// @f4 0x1409981c0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB_4 {

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget30Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
	int m_unk28;  // 2C in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x30.
struct QueryTarget30
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget30Part m_part;  // 04
	NiPoint3 m_position;     // 30

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB_5(QueryShape* a_shape, QueryTarget30Part* a_target, QueryShape* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_AABB_4(QueryShape* a_shape, QueryTarget30* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_AABB_4.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB_4(QueryShape* arShape1, QueryTarget30* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB_5(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_AABB_4(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB_4

// @f4 0x1409983e0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Capsule_4 {

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget38Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
	int m_unk28;  // 2C in the target
	int m_unk2C;  // 30 in the target
	int m_unk30;  // 34 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x38.
struct QueryTarget38
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget38Part m_part;  // 04
	NiPoint3 m_position;     // 38

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Capsule_5(QueryShape* a_shape, QueryTarget38Part* a_target, QueryShape* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_4(QueryShape* a_shape, QueryTarget38* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_4.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Capsule_4(QueryShape* arShape1, QueryTarget38* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Capsule_5(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_4(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Capsule_4

// @f4 0x1409984f0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Cone_4 {

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget3CPart
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
	int m_unk28;  // 2C in the target
	int m_unk2C;  // 30 in the target
	int m_unk30;  // 34 in the target
	int m_unk34;  // 38 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x3C.
struct QueryTarget3C
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget3CPart m_part;  // 04
	NiPoint3 m_position;     // 3C

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Cone_5(QueryShape* a_shape, QueryTarget3CPart* a_target, QueryShape* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_Cone_4(QueryShape* a_shape, QueryTarget3C* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_Cone_4.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Cone_4(QueryShape* arShape1, QueryTarget3C* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Cone_5(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_Cone_4(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Cone_4

// @f4 0x140998600  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace_4 {

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget34Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
	int m_unk28;  // 2C in the target
	int m_unk2C;  // 30 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x34.
struct QueryTarget34
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget34Part m_part;  // 04
	NiPoint3 m_position;     // 34

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace_5(QueryShape* a_shape, QueryTarget34Part* a_target, QueryShape* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_HalfSpace_4(QueryShape* a_shape, QueryTarget34* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_HalfSpace_4.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace_4(QueryShape* arShape1, QueryTarget34* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace_5(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_HalfSpace_4(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace_4

// @f4 0x140998710  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Point_4 {

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget24Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x24.
struct QueryTarget24
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget24Part m_part;  // 04
	NiPoint3 m_position;     // 24

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Point_5(QueryShape* a_shape, QueryTarget24Part* a_target, QueryShape* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_Point_4(QueryShape* a_shape, QueryTarget24* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_Point_4.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Point_4(QueryShape* arShape1, QueryTarget24* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Point_5(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_Point_4(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Point_4

// @f4 0x140998820  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Sphere_4 {

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget28Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x28.
struct QueryTarget28
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget28Part m_part;  // 04
	NiPoint3 m_position;     // 28

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Sphere_5(QueryShape* a_shape, QueryTarget28Part* a_target, QueryShape* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_Sphere_2(QueryShape* a_shape, QueryTarget28* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_Sphere_2.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Sphere_4(QueryShape* arShape1, QueryTarget28* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Sphere_5(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_Sphere_2(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Sphere_4

// @f4 0x140998930  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB_5 {

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query.
struct QueryTargetPart
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08
	int m_unk08;  // 0C
	int m_unk0C;  // 10
	int m_unk10;  // 14
	int m_unk14;  // 18
	int m_unk18;  // 1C
};

// The target: flag bits at +3, the part at +4, its position at +0x20.
struct QueryTarget
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTargetPart m_part;  // 04
	NiPoint3 m_position;     // 20

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistance_SweptShape_Box_AABB_6(QueryShape* a_shape, QueryTargetPart* a_target, QueryShape* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_AABB_5(QueryShape* a_shape, QueryTarget* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_AABB_5.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB_5(QueryShape* arShape1, QueryTarget* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistance_SweptShape_Box_AABB_6(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_AABB_5(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB_5

// @f4 0x140998a40  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Capsule_5 {

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget28Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x28.
struct QueryTarget28
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget28Part m_part;  // 04
	NiPoint3 m_position;     // 28

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_6(QueryShape* a_shape, QueryTarget28Part* a_target, QueryShape* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_5(QueryShape* a_shape, QueryTarget28* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_5.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Capsule_5(QueryShape* arShape1, QueryTarget28* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_6(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_5(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Capsule_5

// @f4 0x140998b50  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Cone_5 {

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget2CPart
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x2C.
struct QueryTarget2C
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget2CPart m_part;  // 04
	NiPoint3 m_position;     // 2C

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistance_SweptShape_Box_Cone_6(QueryShape* a_shape, QueryTarget2CPart* a_target, QueryShape* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_Cone_5(QueryShape* a_shape, QueryTarget2C* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_Cone_5.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Cone_5(QueryShape* arShape1, QueryTarget2C* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistance_SweptShape_Box_Cone_6(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_Cone_5(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Cone_5

// @f4 0x140998c60  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace_5 {

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget24Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x24.
struct QueryTarget24
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget24Part m_part;  // 04
	NiPoint3 m_position;     // 24

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistance_SweptShape_Box_HalfSpace_6(QueryShape* a_shape, QueryTarget24Part* a_target, QueryShape* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_HalfSpace_5(QueryShape* a_shape, QueryTarget24* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_HalfSpace_5.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace_5(QueryShape* arShape1, QueryTarget24* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistance_SweptShape_Box_HalfSpace_6(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_HalfSpace_5(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace_5

// @f4 0x140998d70  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Point_5 {

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget14Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x14.
struct QueryTarget14
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget14Part m_part;  // 04
	NiPoint3 m_position;     // 14

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistance_SweptShape_Box_Point_6(QueryShape* a_shape, QueryTarget14Part* a_target, QueryShape* a_source);
void CombatMathUtilities_CalculateDistance_SweptShape_Box_Point_5(QueryShape* a_shape, QueryTarget14* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistance_SweptShape_Box_Point_5.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Point_5(QueryShape* arShape1, QueryTarget14* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistance_SweptShape_Box_Point_6(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistance_SweptShape_Box_Point_5(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Point_5

// @f4 0x140998e80  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Sphere_5 {

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget18Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x18.
struct QueryTarget18
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget18Part m_part;  // 04
	NiPoint3 m_position;     // 18

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Box_Sphere_2(QueryShape* a_shape, QueryTarget18Part* a_target, QueryShape* a_source);
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Box_Sphere_2(QueryShape* a_shape, QueryTarget18* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Box_Sphere_2.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Sphere_5(QueryShape* arShape1, QueryTarget18* arShape2)
{
	if (arShape1->IsActive() && arShape2->IsActive())
	{
		QueryShape local(*arShape1, arShape1->m_position - arShape2->m_position);
		CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Box_Sphere_2(&local, &arShape2->m_part, arShape1);
	}
	else
	{
		CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Box_Sphere_2(arShape1, arShape2);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Sphere_5

// @f4 0x140998f90  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Box_AABB_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Box_AABB_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_AABB_6

// @f4 0x140998fa0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Box_5();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Box_5();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_6

// @f4 0x140998fb0  game/ai/combat/CombatMathUtilities.cpp:2093
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Capsule_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Box_Capsule_6();
    return;
}

// @f4 0x140998fc0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Cone_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Box_Cone_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Cone_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Box_Cone_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Cone_6

// @f4 0x140998fd0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Box_HalfSpace_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Box_HalfSpace_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_HalfSpace_6

// @f4 0x140998fe0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Point_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Box_Point_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Point_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Box_Point_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Point_6

// @f4 0x140998ff0  game/ai/combat/CombatMathUtilities.cpp:2093
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Box_Sphere_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Box_Sphere_6(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Box_Sphere_2();
    return;
}

// @f4 0x140999000  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Capsule(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Capsule_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Capsule(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_4

// @f4 0x1409990f0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_AABB_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_AABB_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Capsule_AABB_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_AABB_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_AABB_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_AABB_4

// @f4 0x1409991e0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Box_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Box_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Box_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Box_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Box_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Box_4

// @f4 0x1409992d0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_4(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Capsule_6(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_4(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_6(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_5

// @f4 0x1409993c0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Cone_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Cone_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Cone_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Cone_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Cone_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Cone_4

// @f4 0x1409994b0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_HalfSpace_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_HalfSpace_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Capsule_HalfSpace_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_HalfSpace_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_HalfSpace_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_HalfSpace_4

// @f4 0x1409995a0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Point_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Point_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Point_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Point_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Point_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Point_4

// @f4 0x140999690  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Sphere_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Sphere_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Sphere_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Sphere_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Sphere_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Sphere_4

// @f4 0x140999780  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_AABB_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Capsule_AABB_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Capsule_AABB_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_AABB_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_AABB_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_AABB_5

// @f4 0x140999870  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Box_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Box_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Box_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Box_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Box_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Box_5

// @f4 0x140999960  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Cone_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Cone_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Cone_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Cone_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Cone_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Cone_5

// @f4 0x140999a50  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_HalfSpace_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Capsule_HalfSpace_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Capsule_HalfSpace_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_HalfSpace_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_HalfSpace_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_HalfSpace_5

// @f4 0x140999b40  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Point_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Point_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Point_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Point_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Point_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Point_5

// @f4 0x140999c30  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Sphere_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Capsule_Sphere_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Capsule_Sphere_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Capsule_Sphere_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Capsule_Sphere_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Sphere_5

// @f4 0x140999d20  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_AABB_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Capsule_AABB_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_AABB_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Capsule_AABB_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_AABB_6

// @f4 0x140999d30  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Box_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Box_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Box_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Box_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Box_6

// @f4 0x140999d40  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Capsule();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_6

// @f4 0x140999d50  game/ai/combat/CombatMathUtilities.cpp:2093
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Cone_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Cone_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Cone_6();
    return;
}

// @f4 0x140999d60  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_HalfSpace_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Capsule_HalfSpace_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_HalfSpace_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Capsule_HalfSpace_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_HalfSpace_6

// @f4 0x140999d70  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Point_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Point_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Point_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Capsule_Point_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Point_6

// @f4 0x140999d80  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Sphere_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Capsule_Sphere_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Sphere_6(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Capsule_Sphere_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Capsule_Sphere_6

// @f4 0x140999d90  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Cone_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Cone_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Cone_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_4

// @f4 0x140999e80  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_AABB_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_AABB_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Cone_AABB_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_AABB_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_AABB_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_AABB_4

// @f4 0x140999f70  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Box_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Box_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Cone_Box_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Box_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Box_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Box_4

// @f4 0x14099a070  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Capsule_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Capsule_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Capsule_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Capsule_4

// @f4 0x14099a160  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_4(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Cone_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_4(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_5

// @f4 0x14099a250  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_HalfSpace_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_HalfSpace_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Cone_HalfSpace_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_HalfSpace_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_HalfSpace_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_HalfSpace_4

// @f4 0x14099a340  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Point_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Point_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Cone_Point_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Point_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Point_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Point_4

// @f4 0x14099a430  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Sphere_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Sphere_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Cone_Sphere_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Sphere_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Sphere_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Sphere_4

// @f4 0x14099a520  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_AABB_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Cone_AABB_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Cone_AABB_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Cone_AABB_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_AABB_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_AABB_5

// @f4 0x14099a610  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Box_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Cone_Box_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Cone_Box_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Box_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Box_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Box_5

// @f4 0x14099a700  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Capsule_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Capsule_5

// @f4 0x14099a7f0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_HalfSpace_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Cone_HalfSpace_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Cone_HalfSpace_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Cone_HalfSpace_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_HalfSpace_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_HalfSpace_5

// @f4 0x14099a8e0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Point_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Cone_Point_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Cone_Point_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.f24 = arShape1->inner.f24;
        q.f28 = arShape1->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Point_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Cone_Point_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Point_5

// @f4 0x14099a9d0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Sphere_5 {
// A collision primitive: a 4-byte header (the type byte comes from a per-class static) and the shape data.
struct PrimitiveHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    char flags;      // 03 (bit 1: oriented)

    bool IsOriented() const { return (((uint32_t)flags >> 1) & 1) != 0; }
};

extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;  // type byte of this primitive class

struct OrientedBoxPrimitive {
    PrimitiveHeader header;  // 00
    uint32_t data;           // 04
    float rotation[9];       // 08
    NiPoint3 center;         // 2C
};

struct OtherPrimitiveShape {
    char unk00[0x14];
    NiPoint3 center;  // 14
};

struct OtherPrimitive {
    PrimitiveHeader header;     // 00
    OtherPrimitiveShape shape;  // 04
};

bool CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Cone_Sphere_2(const OrientedBoxPrimitive* box, const OtherPrimitiveShape* shape);
bool CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Cone_Sphere_2(const OrientedBoxPrimitive* box, const OtherPrimitive* other);

// src: reasoned; no name is known, so the placeholder stays.
// When both primitives are oriented, tests them with the box moved into the other one's frame (centre relative to it).
bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Sphere_5(const OrientedBoxPrimitive* arShape1, const OtherPrimitive* arShape2)
{
    if (arShape1->header.IsOriented() && arShape2->header.IsOriented()) {
        NiPoint3 offset;
        offset.x = arShape1->center.x - arShape2->shape.center.x;
        offset.y = arShape1->center.y - arShape2->shape.center.y;
        offset.z = arShape1->center.z - arShape2->shape.center.z;
        OrientedBoxPrimitive local;
        local.header.flags = 0;
        local.header.unk00 = 0;
        local.header.type = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        local.data = arShape1->data;
        local.rotation[0] = arShape1->rotation[0];
        local.rotation[1] = arShape1->rotation[1];
        local.rotation[2] = arShape1->rotation[2];
        local.rotation[3] = arShape1->rotation[3];
        local.rotation[4] = arShape1->rotation[4];
        local.rotation[5] = arShape1->rotation[5];
        local.rotation[6] = arShape1->rotation[6];
        local.rotation[7] = arShape1->rotation[7];
        local.rotation[8] = arShape1->rotation[8];
        local.center.x = offset.x;
        local.center.y = offset.y;
        local.center.z = offset.z;
        return CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Cone_Sphere_2(&local, &arShape2->shape);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Cone_Sphere_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Sphere_5

// @f4 0x14099aac0  game/ai/combat/CombatMathUtilities.cpp:2093
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Cone_AABB_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_AABB_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Cone_AABB_6();
    return;
}

// @f4 0x14099aad0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Box_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Cone_Box_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Box_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Cone_Box_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Box_6

// @f4 0x14099aae0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Capsule_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Capsule_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Cone_Capsule_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Capsule_6

// @f4 0x14099aaf0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Cone_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Cone_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_6

// @f4 0x14099ab00  game/ai/combat/CombatMathUtilities.cpp:2093
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Cone_HalfSpace_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_HalfSpace_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Cone_HalfSpace_6();
    return;
}

// @f4 0x14099ab10  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Point_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Cone_Point_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Point_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Cone_Point_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Point_6

// @f4 0x14099ab20  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Sphere_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Cone_Sphere_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Sphere_6(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Cone_Sphere_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Cone_Sphere_6

// @f4 0x14099ab30  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_4

// @f4 0x14099ac10  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_AABB_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_AABB_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_AABB_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_AABB_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_AABB_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_AABB_4

// @f4 0x14099acf0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Box_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Box_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Box_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Box_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Box_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Box_4

// @f4 0x14099add0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Capsule_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Capsule_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Capsule_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Capsule_4

// @f4 0x14099aeb0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Cone_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Cone_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Cone_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Cone_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Cone_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Cone_4

// @f4 0x14099af90  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_4(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_4(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_5

// @f4 0x14099b070  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Point_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Point_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Point_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Point_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Point_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Point_4

// @f4 0x14099b150  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Sphere_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Sphere_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Sphere_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Sphere_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Sphere_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Sphere_4

// @f4 0x14099b230  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_AABB_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_AABB_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_AABB_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_AABB_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_AABB_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_AABB_5

// @f4 0x14099b310  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Box_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Box_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Box_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Box_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Box_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Box_5

// @f4 0x14099b3f0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Capsule_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Capsule_5

// @f4 0x14099b4d0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Cone_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Cone_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Cone_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Cone_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Cone_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Cone_5

// @f4 0x14099b5b0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Point_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Point_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Point_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Point_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Point_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Point_5

// @f4 0x14099b690  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Sphere_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_HalfSpace_Sphere_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_HalfSpace_Sphere_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        float f08 = arShape1->inner.f08;
        float f0c = arShape1->inner.f0c;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = arShape1->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = arShape1->inner.f10;
        q.f14 = arShape1->inner.f14;
        q.f18 = arShape1->inner.f18;
        q.f1c = arShape1->inner.f1c;
        q.f20 = arShape1->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_HalfSpace_Sphere_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_HalfSpace_Sphere_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Sphere_5

// @f4 0x14099b770  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_AABB_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_AABB_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_AABB_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_AABB_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_AABB_6

// @f4 0x14099b780  game/ai/combat/CombatMathUtilities.cpp:2093
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Box_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Box_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Box_6();
    return;
}

// @f4 0x14099b790  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Capsule_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Capsule_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Capsule_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Capsule_6

// @f4 0x14099b7a0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Cone_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Cone_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Cone_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Cone_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Cone_6

// @f4 0x14099b7b0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_6

// @f4 0x14099b7c0  game/ai/combat/CombatMathUtilities.cpp:2093
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Point_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Point_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_HalfSpace_Point_6();
    return;
}

// @f4 0x14099b7d0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Sphere_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_HalfSpace_Sphere_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Sphere_6(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_HalfSpace_Sphere_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_HalfSpace_Sphere_6

// @f4 0x14099b7e0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Inner {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct Shape {
    uint8_t pad00[3];
    int8_t flags;
    Inner inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_6(Query* q, const Inner* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_4(const Shape* a, const Shape* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const Shape* arShape1, const Shape* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        Vec3 v082 = arShape1->inner.v08;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point;
        q.u04 = arShape1->inner.u04;
        q.v08 = v082;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistance_SweptShape_Point_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_4

// @f4 0x14099b890  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_AABB_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_AABB_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_AABB_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        Vec3 v082 = arShape1->inner.v08;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point;
        q.u04 = arShape1->inner.u04;
        q.v08 = v082;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_AABB_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_AABB_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_AABB_4

// @f4 0x14099b940  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Box_4 {
struct ExtentVolume
{
    uint16_t categoryAndLayer;
    uint8_t mode;
    int8_t flags;
    uint32_t geometry;
    Point3 extents;
    Point3 position;

    bool IsLocal() const { return (flags & 2) ? true : false; }
};

struct QueryShape
{
    std::aligned_storage<0x80, 4>::type bounds;
    Point3 position;
};

struct QueryVolume
{
    uint16_t categoryAndLayer;
    uint8_t mode;
    int8_t flags;
    Point3 origin;
    QueryShape shape;

    bool IsLocal() const { return (flags & 2) ? true : false; }
};

extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point;
bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Box_5(const ExtentVolume* volume, const QueryShape* shape);
bool CombatMathUtilities_CalculateDistance_SweptShape_Point_Box_4(const ExtentVolume* volume, const QueryVolume* query);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Box_4(const ExtentVolume* arShape1, const QueryVolume* arShape2)
{
    if (arShape1->IsLocal() && arShape2->IsLocal())
    {
        Point3 position = {
            arShape1->position.x - arShape2->shape.position.x,
            arShape1->position.y - arShape2->shape.position.y,
            arShape1->position.z - arShape2->shape.position.z
        };
        ExtentVolume relative = {
            0, CombatMathUtilities_ShapeT_uiShapeType_Point, 0, arShape1->geometry, arShape1->extents, position
        };
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Box_5(&relative, &arShape2->shape);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_Box_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Box_4

// @f4 0x14099ba00  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Capsule_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Capsule_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        Vec3 v082 = arShape1->inner.v08;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point;
        q.u04 = arShape1->inner.u04;
        q.v08 = v082;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Capsule_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Capsule_4

// @f4 0x14099bab0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Cone_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Cone_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_Cone_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        Vec3 v082 = arShape1->inner.v08;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point;
        q.u04 = arShape1->inner.u04;
        q.v08 = v082;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Cone_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_Cone_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Cone_4

// @f4 0x14099bb60  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_HalfSpace_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_HalfSpace_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_HalfSpace_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        Vec3 v082 = arShape1->inner.v08;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point;
        q.u04 = arShape1->inner.u04;
        q.v08 = v082;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_HalfSpace_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_HalfSpace_4(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_HalfSpace_4

// @f4 0x14099bc10  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_4(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        Vec3 v082 = arShape1->inner.v08;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point;
        q.u04 = arShape1->inner.u04;
        q.v08 = v082;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_4(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_5

// @f4 0x14099bcc0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Sphere_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Sphere_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_Sphere_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        Vec3 v082 = arShape1->inner.v08;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point;
        q.u04 = arShape1->inner.u04;
        q.v08 = v082;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Sphere_5(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_Sphere_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Sphere_4

// @f4 0x14099bd70  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_AABB_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_AABB_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_AABB_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        Vec3 v082 = arShape1->inner.v08;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point;
        q.u04 = arShape1->inner.u04;
        q.v08 = v082;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistance_SweptShape_Point_AABB_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_AABB_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_AABB_5

// @f4 0x14099be20  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Box_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_Box_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_Box_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        Vec3 v082 = arShape1->inner.v08;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point;
        q.u04 = arShape1->inner.u04;
        q.v08 = v082;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistance_SweptShape_Point_Box_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_Box_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Box_5

// @f4 0x14099bed0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Capsule_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        Vec3 v082 = arShape1->inner.v08;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point;
        q.u04 = arShape1->inner.u04;
        q.v08 = v082;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Capsule_5

// @f4 0x14099bf80  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Cone_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_Cone_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_Cone_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* arShape1, const ShapeB* arShape2) {
    if (IsPairFlagSet(arShape1->flags) && IsPairFlagSet(arShape2->flags)) {
        Vec3 v082 = arShape1->inner.v08;
        Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point;
        q.u04 = arShape1->inner.u04;
        q.v08 = v082;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistance_SweptShape_Point_Cone_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_Cone_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Cone_5

// @f4 0x14099c030  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_HalfSpace_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point;

struct _14099c030_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c030_InnerA {
    uint32_t u04;
    _14099c030_Vec3 v08;
    _14099c030_Vec3 pos;
};

struct _14099c030_InnerB;

struct _14099c030_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c030_InnerA inner;
};

struct _14099c030_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _14099c030_Vec3 pos;
};

struct _14099c030_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099c030_InnerB inner;
};

struct _14099c030_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099c030_Vec3 v08;
    _14099c030_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_HalfSpace_6(_14099c030_Query* q, const _14099c030_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_SweptShape_Point_HalfSpace_5(const _14099c030_ShapeA* a, const _14099c030_ShapeB* b);

inline bool IsPairFlagSet_14099c030(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c030(const _14099c030_ShapeA* arShape1, const _14099c030_ShapeB* arShape2) {
    if (IsPairFlagSet_14099c030(arShape1->flags) && IsPairFlagSet_14099c030(arShape2->flags)) {
        _14099c030_Vec3 v082 = arShape1->inner.v08;
        _14099c030_Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        _14099c030_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point;
        q.u04 = arShape1->inner.u04;
        q.v08 = v082;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistance_SweptShape_Point_HalfSpace_6(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistance_SweptShape_Point_HalfSpace_5(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_HalfSpace_5

// @f4 0x14099c0e0  game/ai/combat/CombatMathUtilities.cpp:2094
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Sphere_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point;

struct _14099c0e0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c0e0_InnerA {
    uint32_t u04;
    _14099c0e0_Vec3 v08;
    _14099c0e0_Vec3 pos;
};

struct _14099c0e0_InnerB;

struct _14099c0e0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c0e0_InnerA inner;
};

struct _14099c0e0_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _14099c0e0_Vec3 pos;
};

struct _14099c0e0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099c0e0_InnerB inner;
};

struct _14099c0e0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099c0e0_Vec3 v08;
    _14099c0e0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Point_Sphere_2(_14099c0e0_Query* q, const _14099c0e0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Point_Sphere_2(const _14099c0e0_ShapeA* a, const _14099c0e0_ShapeB* b);

inline bool IsPairFlagSet_14099c0e0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c0e0(const _14099c0e0_ShapeA* arShape1, const _14099c0e0_ShapeB* arShape2) {
    if (IsPairFlagSet_14099c0e0(arShape1->flags) && IsPairFlagSet_14099c0e0(arShape2->flags)) {
        _14099c0e0_Vec3 v082 = arShape1->inner.v08;
        _14099c0e0_Vec3 diff;
        diff.x = arShape1->inner.pos.x - arShape2->inner.pos.x;
        diff.y = arShape1->inner.pos.y - arShape2->inner.pos.y;
        diff.z = arShape1->inner.pos.z - arShape2->inner.pos.z;
        _14099c0e0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point;
        q.u04 = arShape1->inner.u04;
        q.v08 = v082;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Point_Sphere_2(&q, &arShape2->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Point_Sphere_2(arShape1, arShape2);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Sphere_5
