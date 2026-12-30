// Functions of game/ai/combat/CombatCoverUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint2.h"
#include "BSReadWriteLock.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>
#include <atomic>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <float.h>
#include "BSFixedString.h"
#include "Setting.h"
#include <math.h>
#include "TESForm.h"
#include <new>
#include <string.h>
#include <type_traits>
#include "MemoryManager.h"
#include "shared/ActorHandle.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/CombatBlackboardMemberBase.h"
#include "shared/CombatCoverEdgeLocation.h"
#include "shared/CombatObjectBase.h"
#include "shared/CombatPathDestinationNone.h"
#include "shared/CombatPathingRequestBuilder.h"
#include "shared/CombatSharedPathT.h"
#include "shared/ConstructedObject.h"
#include "shared/Factory.h"
#include "shared/FactoryManager.h"
#include "shared/FactoryRegistry.h"
#include "shared/FixedString.h"
#include "shared/HandleOwner.h"
#include "shared/IPathBuilderFactoryBase.h"
#include "shared/LocationPoint.h"
#include "shared/ManagedObject.h"
#include "shared/Member10_Object.h"
#include "shared/ObjectRegistration.h"
#include "shared/OwnedRef.h"
#include "shared/Params.h"
#include "shared/PathSource.h"
#include "shared/PointerEntry.h"
#include "shared/Registrant.h"
#include "shared/CombatPathingGoalPolicyFindCover.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/BGSSaveGameBuffer.h"
#include "NiPointer.h"
#include "shared/AStarNode.h"
#include "BSHandleRefObject.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/CombatCoveredPath.h"
#include "shared/CombatPathRequestGeneric.h"
#include "shared/BSPathingRequest.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "shared/CombatPathingSearchPolicy.h"
#include "shared/CombatBehaviorStack.h"
#include "fields/CombatEnterCoverPathController.h"
#include "fields/CombatPath.h"
#include "types/CombatCoverEdgeSegment.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "types/CombatCoverEdge.h"
#include "types/CombatCoverUtilities.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/CombatNavmeshSearchNode.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/BSNavmesh.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmeshEdgeHandle.h"
#include "types/NavMeshInfo.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "types/BGSLocation.h"
#include "AIProcess.h"
#include "types/ActorMover.h"
#include "types/BGSKeyword.h"
#include "types/TESPackage.h"
#include "types/CombatController.h"
#include "types/TESFaction.h"
#include "types/BGSDialogueBranch.h"
#include "types/CastPowerItem.h"
#include "types/TESRace.h"
#include "types/Perks.h"
#include "types/BipedAnim.h"
#include "shared/ActorStance.h"
#include "shared/BGSEquipIndex.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/CombatRayCastPath.h"
#include "types/bhkCollisionQueryResultHandle.h"
#include "types/CombatCoverSearchData.h"
#include "types/BSNavmeshTriHandle.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"
#include "enums/COMBAT_STANCE.h"
#include "enums/COVER_TYPE.h"
#include "types/CombatAnimation.h"

// @f4 0x141007f70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatCoverUtilities_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatCoverUtilities_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatCoverUtilities_lambda_3917b636_operator_call

// @f4 0x141007fc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatCoverUtilities_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatCoverUtilities_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatCoverUtilities_lambda_4b841932_operator_call

// @f4 0x141008050  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatCoverUtilities_lambda_162f7a33_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatCoverUtilities_lambda_162f7a33_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatCoverUtilities_lambda_162f7a33_operator_call

// @f4 0x1410080c0  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatCoverUtilities_lambda_e9b7368c_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatCoverUtilities_lambda_e9b7368c_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatCoverUtilities_lambda_e9b7368c_operator_call

// @f4 0x141008130  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatCoverUtilities_lambda_519484f7_operator_call {
struct Node {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn)(Node*, Node*);
extern PredFn** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int CombatCoverUtilities_lambda_519484f7_operator_call(Node** a, Node* arShape) {
    if ((arShape->flags & 0x80) != 0) {
        Node* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][n->type](arShape, n) != ((arShape->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_CombatCoverUtilities_lambda_519484f7_operator_call

// @f4 0x1410081d0  game/ai/combat/CombatCoverUtilities.cpp:188
namespace ns_CombatCoverData_SaveGame {
struct BGSSaveGameBuffer {
    const void* dispatch;
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;

    void BGSSaveGameBuffer_ExpandBuffer(uint32_t required);

    void WriteByte(uint8_t value)
    {
        const uint32_t required = iBufferPosition + 1;
        if (required > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(required);
        Buffer[iBufferPosition] = value;
        iBufferPosition = required;
    }
};

struct CombatCoverData {
    uint32_t eCoverType;
    uint8_t ucMinCoverHeight;
    uint8_t ucMaxCoverHeight;
    uint16_t Flags;
    void SaveGame(BGSSaveGameBuffer* stream) const;
};

void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer*, const void*, uint32_t, uint32_t, uint32_t);
void CombatFlagsT_short_SaveGame(const uint16_t*, BGSSaveGameBuffer*);

void CombatCoverData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &eCoverType, sizeof(eCoverType), sizeof(eCoverType), 0);
    apSaveGameBuffer->WriteByte(ucMinCoverHeight);
    apSaveGameBuffer->WriteByte(ucMaxCoverHeight);
    return CombatFlagsT_short_SaveGame(&Flags, apSaveGameBuffer);
}
}   // namespace ns_CombatCoverData_SaveGame

// @f4 0x141008280  game/ai/combat/CombatCoverUtilities.cpp:198
namespace ns_CombatCoverData_LoadGame {
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t CombatFlagsT_short_LoadGame(uint64_t, uint64_t);

uint64_t CombatCoverData_LoadGame(uint64_t self, uint64_t apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x4, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x5, 1, 1);
    return CombatFlagsT_short_LoadGame(self + 0x6, apLoadGameBuffer);
}
}   // namespace ns_CombatCoverData_LoadGame

// @f4 0x1410082f0  game/ai/combat/CombatCoverUtilities.cpp:213
namespace ns_CombatNavmeshCoverEdge_ctor_BSFastNavmeshEdgeHandle {
// src: PC_PDB_2019 0x1410082f0

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshIndex() const;
};

bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh* apNavmesh, uint16_t ausTriangle, int32_t aiEdge, NiPoint3* apFirst, NiPoint3* apSecond);
uint16_t BSNavmesh_GetCoverIndexForEdge(const BSNavmesh* apNavmesh, uint16_t ausTriangle, int32_t aiEdge);

struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arOther) : pNavmesh(arOther.pNavmesh), usTriangle(arOther.usTriangle) {}

    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& arOther) : BSFastNavmeshTriHandle(arOther), iEdgeIndex(arOther.iEdgeIndex) {}

    int32_t iEdgeIndex;
};

class CombatNavmeshCoverEdge
{
public:
    CombatNavmeshCoverEdge(const BSFastNavmeshEdgeHandle& arEdge);

    NiPoint3 VertexArray[2];
    BSFastNavmeshEdgeHandle hEdge;
    uint32_t uiCoverKey;
    uint16_t usCoverEdgeIndex;
};

CombatNavmeshCoverEdge::CombatNavmeshCoverEdge(const BSFastNavmeshEdgeHandle& arEdge) : hEdge(arEdge)
{
    BSNavmesh_GetEdgeVertices_NiPoint3(hEdge.pNavmesh, hEdge.usTriangle, hEdge.iEdgeIndex, &VertexArray[1], &VertexArray[0]);
    uint16_t coverIndex = BSNavmesh_GetCoverIndexForEdge(hEdge.pNavmesh, hEdge.usTriangle, hEdge.iEdgeIndex);
    usCoverEdgeIndex = coverIndex;
    uiCoverKey = (hEdge.pNavmesh->GetNavmeshIndex() << 16) | coverIndex;
}
}   // namespace ns_CombatNavmeshCoverEdge_ctor_BSFastNavmeshEdgeHandle

// @f4 0x141008370  game/ai/combat/CombatCoverUtilities.cpp:226
namespace ns_CombatNavmeshCoverEdge_ctor_BSNavmesh {

extern "C" void BSNavmesh_GetEdgeForCoverEdge(BSNavmesh*, unsigned short, unsigned short*, int*);

// src: PDB 1.10.155
struct BSNavmeshTriHandle {
    BSNavmesh* pNavMesh;        // 0x00
    unsigned short usTriangle;  // 0x08
    unsigned char pad[6];       // 0x0a
};

// src: PDB 1.10.155
struct BSFastNavmeshEdgeHandle : BSNavmeshTriHandle {
    int iEdgeIndex;             // 0x10

    BSFastNavmeshEdgeHandle(BSNavmesh* p, int index, unsigned short tri)
        : iEdgeIndex(index) {
        pNavMesh = p;
        usTriangle = tri;
    }
};


// src: PDB 1.10.155
struct CombatNavmeshCoverEdge {
    NiPoint3 VertexArray[2];           // 0x00
    BSFastNavmeshEdgeHandle hEdge;     // 0x18
    unsigned int uiCoverKey;           // 0x30
    unsigned short usCoverEdgeIndex;   // 0x34

    CombatNavmeshCoverEdge(BSNavmesh* apNavmesh, unsigned short ausCoverEdgeIndex,
                           const NiPoint3* arLeftVertex, const NiPoint3* arRightVertex);
};

CombatNavmeshCoverEdge::CombatNavmeshCoverEdge(BSNavmesh* apNavmesh,
                                               unsigned short ausCoverEdgeIndex,
                                               const NiPoint3* arLeftVertex,
                                               const NiPoint3* arRightVertex)
    : hEdge(apNavmesh, -1, 0xffff) {
    usCoverEdgeIndex = (unsigned short)ausCoverEdgeIndex;
    VertexArray[0] = *arLeftVertex;
    VertexArray[1] = *arRightVertex;
    BSNavmesh_GetEdgeForCoverEdge(apNavmesh, (unsigned short)ausCoverEdgeIndex, &hEdge.usTriangle, &hEdge.iEdgeIndex);
    int coverEdgeIndex = usCoverEdgeIndex;
    uiCoverKey = coverEdgeIndex | (hEdge.pNavMesh->QNavmeshID() << 16);
}
}   // namespace ns_CombatNavmeshCoverEdge_ctor_BSNavmesh

// @f4 0x141008410  game/ai/combat/CombatCoverUtilities.cpp:237
namespace ns_CombatNavmeshCoverEdge_CheckThreatDirection {
// src: PC_PDB_2019 0x141008410

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    float GetZAngleFromVector() const;
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x; y = rhs.y; z = rhs.z; return *this;
    }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator*(float scale) const {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
    NiPoint3 Cross(const NiPoint3& rhs) const {
        return NiPoint3(y * rhs.z - z * rhs.y,
                        z * rhs.x - x * rhs.z,
                        x * rhs.y - y * rhs.x);
    }
};


class CombatNavmeshCoverEdge {
public:
    NiPoint3 VertexArray[2];
    BSFastNavmeshEdgeHandle hEdge;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndex;

    bool CheckThreatDirection(const NiPoint3& arThreatLocation) const;
};

extern const NiPoint3 NiPoint3_UNIT_Z;
extern "C" const float real_3f000000, fCombatCoverMidPointMaxThreatAngle_uValue_str, DEG_1_CombatCoverUtilities;
extern "C" float GetAngleDelta_BGSProcedureActivate(float afAngleFrom, float afAngleTo);

// src: PC_PDB_2019 0x141008410
bool CombatNavmeshCoverEdge::CheckThreatDirection(const NiPoint3& arThreatLocation) const
{
    const NiPoint3 edgeVector = VertexArray[1] - VertexArray[0];
    const NiPoint3 edgeNormal = edgeVector.Cross(-NiPoint3_UNIT_Z);
    const NiPoint3 threatVec = arThreatLocation - (VertexArray[0] + VertexArray[1]) * real_3f000000;

    const float fDelta = GetAngleDelta_BGSProcedureActivate(threatVec.GetZAngleFromVector(),
                                       edgeNormal.GetZAngleFromVector());
    const float fAbsDelta = fDelta < 0.0f ? -fDelta : fDelta;
    return fAbsDelta <= DEG_1_CombatCoverUtilities * fCombatCoverMidPointMaxThreatAngle_uValue_str;
}
}   // namespace ns_CombatNavmeshCoverEdge_CheckThreatDirection

// @f4 0x1410085b0  game/ai/combat/CombatCoverUtilities.cpp:265
namespace ns_CombatCoverEdge_ctor {
// src: PC_PDB_2019 0x1410085b0

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    float UnitizeGetLength();
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3 Cross(const NiPoint3& rhs) const {
        return NiPoint3(y * rhs.z - z * rhs.y,
                        z * rhs.x - x * rhs.z,
                        x * rhs.y - y * rhs.x);
    }
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x; y = rhs.y; z = rhs.z; return *this;
    }
};

struct BSFastNavmeshEdgeHandle {
    void* pTri;
    unsigned short usTriIndex;
    int iEdgeIndex;
};

class BSNavmesh {
public:
    virtual unsigned int GetNavMesh() const;
    virtual unsigned int GetNavMeshIndex() const;
};


extern "C" void BSNavmeshEdgeHandle_ctor(BSNavmeshEdgeHandle* apThis, const BSFastNavmeshEdgeHandle& arEdge);

class CombatCoverEdge {
public:
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
    unsigned char pad54[4];

    CombatCoverEdge(const BSFastNavmeshEdgeHandle& arEdge,
                    unsigned short ausCoverEdgeStartIndex,
                    unsigned short ausCoverEdgeEndIndex,
                    const NiPoint3& arLeftVertex,
                    const NiPoint3& arRightVertex);
};

extern const NiPoint3 NiPoint3_UNIT_Z;

// src: PC_PDB_2019 0x1410085b0
CombatCoverEdge::CombatCoverEdge(const BSFastNavmeshEdgeHandle& arEdge,
                                 unsigned short ausCoverEdgeStartIndex,
                                 unsigned short ausCoverEdgeEndIndex,
                                 const NiPoint3& arLeftVertex,
                                 const NiPoint3& arRightVertex)
{
    BSNavmeshEdgeHandle_ctor(&hEdge, arEdge);

    uiCoverKey = (static_cast<BSNavmesh*>(arEdge.pTri)->GetNavMeshIndex() << 16)
        | ausCoverEdgeStartIndex;
    usCoverEdgeIndexArray[0] = ausCoverEdgeStartIndex;
    usCoverEdgeIndexArray[1] = ausCoverEdgeEndIndex;

    VertexArray[0] = arLeftVertex;
    VertexArray[1] = arRightVertex;

    EdgeVector = VertexArray[1] - VertexArray[0];

    fLength = EdgeVector.UnitizeGetLength();

    Normal = EdgeVector.Cross(NiPoint3_UNIT_Z);
}
}   // namespace ns_CombatCoverEdge_ctor

// @f4 0x1410086f0  game/ai/combat/CombatCoverUtilities.cpp:282
namespace ns_CombatCoverEdge_GetOffset {
struct NiPoint3 {
    float x;
    float y;
    float z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    float Dot(const NiPoint3& o) const { return x * o.x + y * o.y + z * o.z; }
};

// An object holding an origin point (+0x18) and a direction (+0x3C).
struct CombatCoverEdge {
    uint64_t hEdge_pNavMeshInfo;
    uint64_t unk08;
    uint64_t unk10;
    NiPoint3 origin;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t Normal_z;
    NiPoint3 EdgeVector;

    float CombatCoverEdge_GetOffset(const NiPoint3& point) const;
};

// Projects the offset of the point from the origin onto the direction.
float CombatCoverEdge::CombatCoverEdge_GetOffset(const NiPoint3& arLocation) const
{
    return (arLocation - origin).Dot(EdgeVector);
}
}   // namespace ns_CombatCoverEdge_GetOffset

// @f4 0x141008730  game/ai/combat/CombatCoverUtilities.cpp:402
namespace ns_CombatCoverEdge_GetHeadingDelta {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    NiPoint3 operator-(const NiPoint3& arPoint) const { return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z); }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }

    float GetZAngleFromVector() const;
    float GetUnclampedZAngleFromVector() const;

    float x;
    float y;
    float z;
};

float GetAngleDelta(float afAngle1, float afAngle2);


class CombatCoverEdge {
public:
    float GetHeadingDelta(const NiPoint3& arCoverEdgeLocation, const NiPoint3& arLocation) const;

    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    uint32_t uiCoverKey;
    uint16_t usCoverEdgeIndexArray[2];
};

// src: PC_PDB_2019 0x141008730
float CombatCoverEdge::GetHeadingDelta(const NiPoint3& arCoverEdgeLocation, const NiPoint3& arLocation) const
{
    float unclampedAngle;
    float normalAngle;
    {
        NiPoint3 locationVec = arLocation - arCoverEdgeLocation;
        normalAngle = (-Normal).GetZAngleFromVector();
        unclampedAngle = locationVec.GetUnclampedZAngleFromVector();
    }
    return GetAngleDelta(unclampedAngle, normalAngle);
}
}   // namespace ns_CombatCoverEdge_GetHeadingDelta

// @f4 0x1410087d0  game/ai/combat/CombatCoverUtilities.cpp:413
namespace ns_CombatCoverEdge_GetNavMesh {
struct CombatCoverEdge;

struct CombatCoverEdge
{
	unsigned __int64 hEdge_pNavMeshInfo;
    unsigned char GetNavMesh();
};

unsigned char BSNavmeshInfo_GetNavMesh_BSTSmartPointer(unsigned __int64);

unsigned char CombatCoverEdge::GetNavMesh()
{
	unsigned __int64 v0 = hEdge_pNavMeshInfo;
	if (v0)
	{
	unsigned char bSTSmartPointer = BSNavmeshInfo_GetNavMesh_BSTSmartPointer(v0);
	unsigned __int64 v1 = bSTSmartPointer;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_CombatCoverEdge_GetNavMesh

// @f4 0x141008800  game/ai/combat/CombatCoverUtilities.cpp:291
namespace ns_CombatCoverEdge_IsDynamic {
// src: reasoned
struct BSNavmesh {
    volatile long refCount;

    // src: reasoned
    virtual ~BSNavmesh() throw() {}

    // src: reasoned
    long DecRef() throw() {
        return _InterlockedExchangeAdd(&refCount, -1) - 1;
    }
};

// src: reasoned
template <typename T>
struct SmartPtr {
    T* ptr;

    // src: reasoned
    SmartPtr() throw() : ptr(0) {}

    // src: reasoned
    ~SmartPtr() throw() {
        T* old = ptr;
        if (old && old->DecRef() == 0) {
            delete old;
        }
    }
};

// src: reasoned
extern bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer(void* handle, SmartPtr<BSNavmesh>* outTarget) throw();
// src: reasoned
extern bool BSNavmesh_IsCoverEdgeDynamic(BSNavmesh* target, uint16_t slotIndex) throw();

// src: reasoned
struct HandleOwner {
    void* weakHandle;
    uint64_t unk08[9];
    uint16_t slotIndex;

    // src: reasoned
    bool TryCheckSlot();
};

// HandleOwner::TryCheckSlot  // src: reasoned
bool HandleOwner::TryCheckSlot() {
    SmartPtr<BSNavmesh> spnavmesh;
    bool result = false;
    if (weakHandle) {
        if (BSNavmeshInfo_GetNavMesh_BSTSmartPointer(weakHandle, &spnavmesh)) {
            result = BSNavmesh_IsCoverEdgeDynamic(spnavmesh.ptr, slotIndex);
        }
    }
    return result;
}
}   // namespace ns_CombatCoverEdge_IsDynamic

// @f4 0x141008bb0  game/ai/combat/CombatCoverUtilities.cpp:390
namespace ns_CombatCoverEdge_CheckLocationBlocked {
// src: PC_PDB_2019 0x141008bb0 (CombatCoverEdge::CheckLocationBlocked, bool (const NiPoint3&) const): projects the location
// onto the cover edge and reports it blocked when the cover there reaches at least the location's height.

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
	NiPoint3() {}
	NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

	NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
	float Dot(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

	float x;
	float y;
	float z;
};

// src: PC_PDB_2019 (CombatCoverEdge, reduced)
class CombatCoverEdge
{
public:
	unsigned char GetCoverHeight(float afOffset) const;
	bool CheckLocationBlocked(const NiPoint3& arLocation) const;

	char hEdge[0x18];             // 00 BSNavmeshEdgeHandle
	NiPoint3 VertexArray[2];      // 18
	NiPoint3 Normal;              // 30
	NiPoint3 EdgeVector;          // 3c
	float fLength;                // 48
	unsigned int uiCoverKey;      // 4c
};

bool CombatCoverEdge::CheckLocationBlocked(const NiPoint3& arLocation) const
{
	float fOffset = (arLocation - VertexArray[0]).Dot(EdgeVector);
	unsigned char ucHeight = GetCoverHeight(fOffset);
	if (ucHeight && VertexArray[0].z + EdgeVector.z * fOffset + ucHeight >= arLocation.z)
		return true;
	return false;
}
}   // namespace ns_CombatCoverEdge_CheckLocationBlocked

// @f4 0x141008c50  game/ai/combat/CombatCoverUtilities.cpp:420
namespace ns_CombatCoverEdge_SaveGame {


struct BGSSaveGameBuffer  // src: PDB 1.10.155
{
    __int64 unknown0;
    char* pBuffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

extern "C"
{
    void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer* buffer, void* data, unsigned int byteCount, unsigned int itemSize, int mode);
    void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, unsigned int newPosition);
    void PathingStreamSaveGame_ctor(void* stream, BGSSaveGameBuffer* buffer);
    void PathingStreamSaveGame_dtor(void* stream);
}

struct PathingStreamSaveGame  // src: PDB 1.10.155
{
    virtual void unknown0() = 0;
    virtual void unknown1() = 0;
    virtual void unknown2() = 0;
    virtual void unknown3() = 0;
    virtual void unknown4() = 0;
    virtual void DoWrite_6(int value) = 0;
    virtual void DoWrite_7(unsigned short value) = 0;
    virtual void unknown5() = 0;
    virtual void unknown6() = 0;
    virtual void unknown7() = 0;
    virtual void unknown8() = 0;
    virtual void DoWriteNumericID(unsigned int id) = 0;
};

// CombatCoverEdge::SaveGame  // src: PDB 1.10.155
void CombatCoverEdge_SaveGame(CombatCoverEdge* edge, BGSSaveGameBuffer* apSaveGameBuffer)
{
    unsigned char stream[0x10];

    PathingStreamSaveGame_ctor(stream, apSaveGameBuffer);

    unsigned int navMeshID = 0;
    NavMeshInfo* navMesh = (NavMeshInfo*)edge->hEdge.pNavMeshInfo;
    if (navMesh != nullptr)
        navMeshID = navMesh->NavMeshID;
    ((PathingStreamSaveGame*)stream)->DoWriteNumericID(navMeshID);
    ((PathingStreamSaveGame*)stream)->DoWrite_7(edge->hEdge.usTriangle);
    ((PathingStreamSaveGame*)stream)->DoWrite_6(edge->hEdge.iEdgeIndex);

    {
        unsigned int coverKey = edge->uiCoverKey;
        unsigned int newPosition = apSaveGameBuffer->iBufferPosition + 4;
        if (newPosition > apSaveGameBuffer->iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newPosition);
        *(unsigned int*)(apSaveGameBuffer->pBuffer + apSaveGameBuffer->iBufferPosition) = coverKey;
        apSaveGameBuffer->iBufferPosition = newPosition;
        BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, edge->VertexArray, 0x18, 4, 0);
    }

    {
        float x = edge->Normal.x;
        float y = edge->Normal.y;
        float z = edge->Normal.z;
        unsigned int newPosition = apSaveGameBuffer->iBufferPosition + 12;
        if (newPosition > apSaveGameBuffer->iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newPosition);
        float* destination = (float*)(apSaveGameBuffer->pBuffer + apSaveGameBuffer->iBufferPosition);
        destination[0] = x;
        destination[1] = y;
        destination[2] = z;
        apSaveGameBuffer->iBufferPosition = newPosition;
    }

    {
        float x = edge->EdgeVector.x;
        float y = edge->EdgeVector.y;
        float z = edge->EdgeVector.z;
        unsigned int newPosition = apSaveGameBuffer->iBufferPosition + 12;
        if (newPosition > apSaveGameBuffer->iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newPosition);
        float* destination = (float*)(apSaveGameBuffer->pBuffer + apSaveGameBuffer->iBufferPosition);
        destination[0] = x;
        destination[1] = y;
        destination[2] = z;
        apSaveGameBuffer->iBufferPosition = newPosition;
    }

    {
        float length = edge->fLength;
        unsigned int newPosition = apSaveGameBuffer->iBufferPosition + 4;
        if (newPosition > apSaveGameBuffer->iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newPosition);
        *(float*)(apSaveGameBuffer->pBuffer + apSaveGameBuffer->iBufferPosition) = length;
        apSaveGameBuffer->iBufferPosition = newPosition;
        BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, edge->usCoverEdgeIndexArray, 4, 2, 0);
    }

    PathingStreamSaveGame_dtor(stream);
}
}   // namespace ns_CombatCoverEdge_SaveGame

// @f4 0x141008df0  game/ai/combat/CombatCoverUtilities.cpp:435
namespace ns_CombatCoverEdge_LoadGame {
class BGSLoadGameBuffer{public:void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);};
struct Stream{struct VT{void* f00;void* f08;void* f10;void* f18;void* f20;void(*readIndex)(Stream*,unsigned*);void(*readHandle)(Stream*,unsigned long long*);void* f38;void* f40;void* f48;void* f50;void* f58;void(*readID)(Stream*,unsigned*);};VT* vt;BGSLoadGameBuffer* buffer;void PathingStreamLoadGame_ctor(BGSLoadGameBuffer*);void PathingStreamLoadGame_dtor();};
struct BSNavmeshInfoMap{virtual void Unknown0();virtual void GetNavMeshInfoFixID();virtual void* Lookup(unsigned);};extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
struct Point{float x,y,z;};class CombatCoverEdge{public:void* mesh;unsigned long long handle;unsigned index;unsigned unk14;Point VertexArray[2],Normal,EdgeVector;float fLength;unsigned uiCoverKey;unsigned short usCoverEdgeIndexArray[2];void LoadGame(BGSLoadGameBuffer*);};
// src: PC_PDB_2019 0x141008df0
void CombatCoverEdge::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer){Stream stream;stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);unsigned id=0;stream.vt->readID(&stream,&id);if(id)mesh=BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->Lookup(id);else mesh=0;stream.vt->readHandle(&stream,&handle);stream.vt->readIndex(&stream,&index);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&uiCoverKey,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(VertexArray,24,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&Normal,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&EdgeVector,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fLength,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(usCoverEdgeIndexArray,4,2);stream.PathingStreamLoadGame_dtor();}
}   // namespace ns_CombatCoverEdge_LoadGame

// @f4 0x141008f40  game/ai/combat/CombatCoverUtilities.cpp:471
namespace ns_CombatCoverEdgeSegment_SaveGame {
class BGSSaveGameBuffer;
extern "C" void CombatCoverData_SaveGame(void* self);
extern "C" void BGSSaveGameBuffer_SaveDataEndian(void* self, void* ptr, uint32_t a, uint32_t b, uint32_t c);

struct CombatCoverEdgeSegment {
    uint8_t unk00[8];
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
};

extern "C" void CombatCoverEdgeSegment_SaveGame(CombatCoverEdgeSegment* self, void* apSaveGameBuffer)
{
    CombatCoverData_SaveGame(self);
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &self->field08, 8, 4, 0);
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &self->field10, 8, 4, 0);
}
}   // namespace ns_CombatCoverEdgeSegment_SaveGame

// @f4 0x141008fb0  game/ai/combat/CombatCoverUtilities.cpp:481
namespace ns_CombatCoverEdgeSegment_LoadGame {
struct BGSLoadGameBuffer
{
	void BGSLoadGameBuffer_LoadDataEndian(void* a_data, uint32_t a_size, uint32_t a_elementSize);  // read/write raw data
};

struct PackedID
{
	void CombatFlagsT_short_LoadGame(BGSLoadGameBuffer* a_buffer);  // serialize

	uint16_t value;  // 00
};

struct Point2
{
	float x;  // 00
	float y;  // 04
};

// src: reasoned - serializes the record's fields in order.
struct CombatCoverEdgeSegment
{
	void CombatCoverEdgeSegment_LoadGame(BGSLoadGameBuffer* a_buffer);

	uint32_t eCoverType;      // 00
	uint8_t  ucMinCoverHeight;   // 04
	uint8_t  ucMaxCoverHeight;   // 05
	PackedID packed;  // 06
	Point2   first;   // 08
	Point2   second;  // 10
};

void CombatCoverEdgeSegment::CombatCoverEdgeSegment_LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
	apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&eCoverType, 4, 4);
	apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&ucMinCoverHeight, 1, 1);
	apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&ucMaxCoverHeight, 1, 1);
	packed.CombatFlagsT_short_LoadGame(apLoadGameBuffer);
	apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&first, 8, 4);
	apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&second, 8, 4);
}
}   // namespace ns_CombatCoverEdgeSegment_LoadGame

// @f4 0x141009090  game/ai/combat/CombatCoverUtilities.cpp:521
namespace ns_CombatCoverSearchData_ctor_CombatCoverUtilities {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// Array built from its two out-of-line base constructors.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    PointerArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// Object with three cleared pointers, an array at +0x58 and a cleared pointer after it.
struct ArrayHolder {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    PointerArray unk58;  // +0x58
    void* unk70;         // +0x70

    ArrayHolder();
};

ArrayHolder::ArrayHolder() : unk00(0), unk08(0), unk10(0), unk70(0) {
}
}   // namespace ns_CombatCoverSearchData_ctor_CombatCoverUtilities

// @f4 0x141009ac0  game/ai/combat/CombatCoverUtilities.cpp:760
namespace ns_CombatCoverSearchData_GetCoverHeight {
extern "C" uint8_t BSNavmeshCoverEdgeBase_LEDGE_COVER_HEIGHT;


extern "C" uint8_t CombatCoverSearchData_GetCoverHeight(const CombatCoverSearchData* self, int aeCoverType)
{
    uint8_t r8b = 0xff;
    switch (aeCoverType - 1) {
    case 0:
        r8b = (self->ucActorCrouchCoverHeight < self->ucActorStandCoverHeight) ? BSNavmeshCoverEdgeBase_LEDGE_COVER_HEIGHT : 0xff;
        break;
    case 1:
        r8b = self->ucActorVeryLowCoverHeight;
        break;
    case 2:
        r8b = (self->ucActorVeryLowCoverHeight >= self->ucActorLowCoverHeight) ? self->ucActorLowCoverHeight : 0xff;
        break;
    case 3:
        r8b = self->ucActorLowCoverHeight;
        break;
    case 4:
        r8b = self->ucActorMidCoverHeight;
        break;
    case 5:
        r8b = self->ucActorHighCoverHeight;
        break;
    default:
        break;
    }
    return r8b;
}
}   // namespace ns_CombatCoverSearchData_GetCoverHeight

// @f4 0x141009b70  game/ai/combat/CombatCoverUtilities.cpp:624
namespace ns_CombatCoverSearchData_GetCoverType {
extern const float real_40000000;   // distance scale for the near band
extern const uint8_t BSNavmeshCoverEdgeBase_LEDGE_COVER_HEIGHT; // the special level

struct CombatCoverSearchData {
    char pad00[0x18];
    float fActorRadius;     // 18
    char pad1c[0xc];
    uint8_t ucActorMinCoverHeight;        // 28
    uint8_t ucActorVeryLowCoverHeight;        // 29
    uint8_t ucActorLowCoverHeight;   // 2A
    uint8_t ucActorLowNarrowCoverHeight;   // 2B
    uint8_t ucActorMidCoverHeight;       // 2C
    uint8_t ucActorHighCoverHeight;        // 2D

    uint32_t CombatCoverSearchData_GetCoverType(uint8_t level, float range) const;
};

// Classify (level, range) into bands 0-6 using the thresholds.
uint32_t CombatCoverSearchData::CombatCoverSearchData_GetCoverType(uint8_t aucCoverHeight, float afCoverWidth) const
{
    uint32_t band = 0;
    if (afCoverWidth >= fActorRadius * real_40000000)
    {
        if (aucCoverHeight == BSNavmeshCoverEdgeBase_LEDGE_COVER_HEIGHT)
        {
            band = 1;
        }
        else if (aucCoverHeight >= ucActorHighCoverHeight)
        {
            band = 6;
        }
        else if (aucCoverHeight >= ucActorMidCoverHeight)
        {
            band = 5;
        }
        else if (aucCoverHeight >= ucActorLowCoverHeight && aucCoverHeight <= ucActorVeryLowCoverHeight)
        {
            band = 3;
        }
        else if (aucCoverHeight >= ucActorLowCoverHeight)
        {
            band = 4;
        }
        else if (aucCoverHeight <= ucActorVeryLowCoverHeight && aucCoverHeight >= ucActorMinCoverHeight)
        {
            band = 2;
        }
    }
    else if (afCoverWidth >= fActorRadius)
    {
        if (aucCoverHeight >= ucActorHighCoverHeight)
        {
            band = 6;
        }
        else if (aucCoverHeight >= ucActorLowNarrowCoverHeight)
        {
            band = 5;
        }
    }
    return band;
}
}   // namespace ns_CombatCoverSearchData_GetCoverType

// @f4 0x141009c00  game/ai/combat/CombatCoverUtilities.cpp:654
namespace ns_CombatCoverSearchData_GetActorStance {
extern uint32_t uioffset_CombatCoverUtilities_3;
extern uint32_t S29_CombatCoverUtilities;

enum ACTOR_STANCE {
    kStance_0 = 0,
    kStance_1 = 1,
    kStance_2 = 2,
    kStance_3 = 3,
    kStance_4 = 4,
    kStance_5 = 5
};

enum COVER_TYPE {
    kCover_3 = 3,
    kCover_4 = 4,
    kCover_5 = 5,
    kCover_6 = 6
};

class CombatCoverEdgeSegment {
public:
    COVER_TYPE coverType;
    uint8_t ucMinCoverHeight;
    uint8_t height;
    uint16_t pad06;
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};

class CombatCoverSearchData;
COVER_TYPE CombatCoverSearchData_GetCoverType(const CombatCoverSearchData* self, uint8_t height, float width);

class CombatCoverSearchData {
public:
    uint32_t hActor;
    uint8_t flags[4];

    bool TestFlag(uint32_t bit) const {
        return (flags[bit >> 3] & (1u << (bit & 7))) != 0;
    }

    ACTOR_STANCE GetActorStance(const CombatCoverEdgeSegment& arCoverEdgeSegment, float afCoverOffset) const;
};

// src: PC_PDB_2019 0x141009c00
ACTOR_STANCE CombatCoverSearchData::GetActorStance(const CombatCoverEdgeSegment& arCoverEdgeSegment, float afCoverOffset) const {
    ACTOR_STANCE result = kStance_1;
    COVER_TYPE coverType = arCoverEdgeSegment.coverType;
    if (coverType == kCover_5) {
        if (CombatCoverSearchData_GetCoverType(this, arCoverEdgeSegment.height, arCoverEdgeSegment.fOffsetArray[1] - arCoverEdgeSegment.fOffsetArray[0]) == kCover_4) {
            float offsetCopy = afCoverOffset;
            if ((S29_CombatCoverUtilities & 1) == 0) {
                S29_CombatCoverUtilities |= 1;
                uioffset_CombatCoverUtilities_3 = 0;
            }
            if ((reinterpret_cast<const uint8_t*>(&offsetCopy)[uioffset_CombatCoverUtilities_3] & 2) == 0) {
                coverType = kCover_4;
            }
        }
    }

    switch (coverType) {
        case kCover_3:
            result = TestFlag(16) ? kStance_2 : kStance_1;
            break;
        case kCover_4:
            result = TestFlag(16) ? kStance_3 : kStance_1;
            break;
        case kCover_5:
            result = TestFlag(16) ? kStance_4 : kStance_1;
            break;
        case kCover_6:
            result = TestFlag(16) ? kStance_5 : kStance_0;
            break;
        default:
            break;
    }

    return result;
}
}   // namespace ns_CombatCoverSearchData_GetActorStance

// @f4 0x141009f40  game/ai/combat/CombatCoverUtilities.cpp:735
namespace ns_CombatCoverSearchData_CheckUseEdges {
// Reasoned: whether flags 1 or 4 (at 0x04) are set and the level is at least 5.
struct CombatCoverSearchData
{
    bool CombatCoverSearchData_CheckUseEdges(const int32_t* level) const;

    uint32_t hActor;
    uint8_t  flags; // 0x04
};

bool CombatCoverSearchData::CombatCoverSearchData_CheckUseEdges(const int32_t* arCoverData) const
{
    if ((flags & 5) && *arCoverData >= 5)
        return true;
    return false;
}
}   // namespace ns_CombatCoverSearchData_CheckUseEdges

// @f4 0x141009f60  game/ai/combat/CombatCoverUtilities.cpp:743
struct CombatCoverSearchData_CheckUseEdgeMiddle_Item
{
    bool IsB() const { return ((uint32_t)(int32_t)flags6 >> 2) & 1; }
    int32_t level;  // 0x00
    uint16_t unk04;
    int16_t flags6; // 0x06
};

// Reasoned: whether the item is allowed: not flagged (bit 2 at 0x06), and below level 5 unless the option (bit 1 at 0x04) is set.
struct CombatCoverSearchData_CheckUseEdgeMiddle_Object
{
    bool CombatCoverSearchData_CheckUseEdgeMiddle(const CombatCoverSearchData_CheckUseEdgeMiddle_Item* item) const;
    bool IsA() const { return a ? true : false; }

    uint32_t unk00;
    uint32_t unkLow : 1;
    uint32_t a      : 1;
    uint32_t unkHigh : 30;
};

bool CombatCoverSearchData_CheckUseEdgeMiddle_Object::CombatCoverSearchData_CheckUseEdgeMiddle(const CombatCoverSearchData_CheckUseEdgeMiddle_Item* item) const
{
    return (IsA() || item->level < 5) && !item->IsB();
}

// @f4 0x141009f90  game/ai/combat/CombatCoverUtilities.cpp:751
namespace ns_CombatCoverSearchData_CheckUseCoverType {
class CombatCoverSearchData
{
public:
    uint8_t CombatCoverSearchData_GetCoverHeight();
    bool CombatCoverSearchData_CheckUseCoverType(int level);
    bool IsHigh() const { return (Flags >> 11) & 1; }
    int Ge(int level, int n) const { return level >= n; }
    uint32_t hActor;
    uint32_t Flags;
};
bool CombatCoverSearchData::CombatCoverSearchData_CheckUseCoverType(int aeCoverType)
{
    if (CombatCoverSearchData_GetCoverHeight() < 0xff)
    {
        if (IsHigh() ? aeCoverType >= COVER_HIGH : ((Flags & 5) || aeCoverType >= COVER_VERY_LOW))
            return true;
    }
    return false;
}
}   // namespace ns_CombatCoverSearchData_CheckUseCoverType

// @f4 0x14100a060  game/ai/combat/CombatCoverUtilities.cpp:801
namespace ns_CombatCoverSearchData_CheckSecondaryThreatDistance {
// addr: 0x14100a060
// src: PC_PDB_2019 0x14100a060
// src: public symbol name, PC_PDB_2019 0x14100a060

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};
template <class T> struct BSTArrayLike { T* data; uint32_t capacity; uint32_t pad; uint32_t size; uint32_t pad2; };
class CombatCoverSearchData {
public:
    bool CheckSecondaryThreatDistance(const NiPoint3& arLocation, float afDistance) const;
    uint64_t unk00[11];
    BSTArrayLike<NiPoint3> SecondaryThreatLocations;   // 58
    uint64_t spAimController_m_pObject;
};
bool CombatCoverSearchData::CheckSecondaryThreatDistance(const NiPoint3& arLocation, float afDistance) const {
    bool bResult = true;
    for (uint32_t i = 0; i < SecondaryThreatLocations.size; ++i) {
        if (!((arLocation - SecondaryThreatLocations.data[i]).SqrLength() >= afDistance * afDistance)) {
            bResult = false;
            break;
        }
    }
    return bResult;
}
}   // namespace ns_CombatCoverSearchData_CheckSecondaryThreatDistance

// @f4 0x14100a310  game/ai/combat/CombatCoverUtilities.cpp:850
namespace ns_CombatCoverSearchData_SaveGame {

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor.m_pointer);
    return actor;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};


// src: symbol map (CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    static void Save(SaveBuffer* apSaveGameBuffer, T* apObject);
};

// src: PC_PDB_2019 (CombatAimController)
class CombatAimController : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: symbol map (NiPointer<T>)
template <class T>
struct NiPointer
{
    T* m_pObject;
};

// src: PC_PDB_2019 (CombatRange)
class CombatRange
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fMin;
    float fMax;
};

// src: symbol map (CombatFlagsT<int>)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T iFlags;
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 (CombatCoverSearchData)
class CombatCoverSearchData
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveGameBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }

    ActorHandle hActor;                             // 00
    CombatFlagsT<int> Flags;                        // 04
    CombatRange OptimalRange;                       // 08
    CombatRange MaximumRange;                       // 10
    float fActorRadius;                             // 18
    float fActorHighAttackOffset;                   // 1c
    float fActorLowAttackOffset;                    // 20
    float fActorSpeed;                              // 24
    uint8_t ucActorMinCoverHeight;                  // 28
    uint8_t ucActorVeryLowCoverHeight;              // 29
    uint8_t ucActorLowCoverHeight;                  // 2a
    uint8_t ucActorLowNarrowCoverHeight;            // 2b
    uint8_t ucActorMidCoverHeight;                  // 2c
    uint8_t ucActorHighCoverHeight;                 // 2d
    uint8_t ucActorStandCoverHeight;                // 2e
    uint8_t ucActorCrouchCoverHeight;               // 2f
    NiPoint3 ActorLocation;                         // 30
    NiPoint3 ThreatLocation;                        // 3c
    NiPoint3 ThreatAimLocation;                     // 48
    BSTArray<NiPoint3> SecondaryThreatArray;        // 58
    NiPointer<CombatAimController> spAimController; // 70
};

// src: PC_PDB_2019 0x14100a310
void CombatCoverSearchData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    SaveActor(apSaveGameBuffer, hActor);
    Flags.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fActorRadius);
    apSaveGameBuffer->Write(fActorSpeed);
    apSaveGameBuffer->Write(fActorHighAttackOffset);
    apSaveGameBuffer->Write(fActorLowAttackOffset);
    apSaveGameBuffer->Write(ucActorMinCoverHeight);
    apSaveGameBuffer->Write(ucActorVeryLowCoverHeight);
    apSaveGameBuffer->Write(ucActorStandCoverHeight);
    apSaveGameBuffer->Write(ucActorCrouchCoverHeight);
    apSaveGameBuffer->Write(ucActorLowCoverHeight);
    apSaveGameBuffer->Write(ucActorLowNarrowCoverHeight);
    apSaveGameBuffer->Write(ucActorMidCoverHeight);
    apSaveGameBuffer->Write(ucActorHighCoverHeight);
    OptimalRange.SaveGame(apSaveGameBuffer);
    MaximumRange.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(ActorLocation);
    apSaveGameBuffer->Write(ThreatLocation);
    apSaveGameBuffer->Write(ThreatAimLocation);
    const BSTArray<NiPoint3>* threats = &SecondaryThreatArray;
    const uint32_t count = threats ? SecondaryThreatArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        apSaveGameBuffer->Write((*threats)[i]);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController.m_pObject);
}
}   // namespace ns_CombatCoverSearchData_SaveGame

// @f4 0x14100a6d0  game/ai/combat/CombatCoverUtilities.cpp:877
namespace ns_CombatCoverSearchData_LoadGame {
class BGSLoadGameBuffer;
struct CombatCoverSearchData;
struct Object2;
struct CombatAimController;

struct CombatCoverSearchData
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x3];
    unsigned char m1c; // +0x1c
    uint8_t pad1d[0x3];
    unsigned char m20; // +0x20
    uint8_t pad21[0x3];
    unsigned char m24; // +0x24
    uint8_t pad25[0x3];
    unsigned char ucActorMinCoverHeight; // +0x28
    unsigned char ucActorVeryLowCoverHeight; // +0x29
    unsigned char ucActorLowCoverHeight; // +0x2a
    unsigned char ucActorLowNarrowCoverHeight; // +0x2b
    unsigned char ucActorMidCoverHeight; // +0x2c
    unsigned char ucActorHighCoverHeight; // +0x2d
    unsigned char ucActorStandCoverHeight; // +0x2e
    unsigned char ucActorCrouchCoverHeight; // +0x2f
    unsigned char m30; // +0x30
    uint8_t pad31[0xb];
    unsigned char m3c; // +0x3c
    uint8_t pad3d[0xb];
    unsigned char m48; // +0x48
    uint8_t pad49[0xf];
    void* SecondaryThreatArray_pBuffer; // +0x58
    uint8_t pad60[0x10];
    CombatAimController* spAimController; // +0x70
    Object2* LoadGame(BGSLoadGameBuffer* apArg2);
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct CombatAimController
{
    virtual void vf0();
    virtual Object2* DeleteThis();
    int m_uiRefCount; // +0x8
};


void* BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(void*, void*);
void* BSTArray_NiPoint3_BSTArrayHeapAllocator_SetSize(void*, int);
void* CombatRange_LoadGame(void*, void*);
void* CombatFlagsT_int_LoadGame(void*, void*);
int BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void* BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);
Object2* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void*);

Object2*CombatCoverSearchData::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, this);
    CombatFlagsT_int_LoadGame(&m4, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &m18, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &m24, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &m1c, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &m20, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &ucActorMinCoverHeight, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &ucActorVeryLowCoverHeight, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &ucActorStandCoverHeight, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &ucActorCrouchCoverHeight, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &ucActorLowCoverHeight, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &ucActorLowNarrowCoverHeight, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &ucActorMidCoverHeight, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &ucActorHighCoverHeight, 1, 1);
    CombatRange_LoadGame(&m8, apLoadGameBuffer);
    CombatRange_LoadGame(&m10, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &m30, 4 + 8, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &m3c, 4 + 8, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &m48, 4 + 8, 4);
    int result20 = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_NiPoint3_BSTArrayHeapAllocator_SetSize(&SecondaryThreatArray_pBuffer, result20);
    unsigned __int64 value25 = result20;
    if (result20 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)result20;
        do
        {
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, (uint8_t*)SecondaryThreatArray_pBuffer + cur, 4 + 8, 4);
            cur = cur + 0xc;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
        value25 = cur2;
    }
    Object2* result23 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    if (spAimController != (void*)result23)
    {
        CombatAimController* value28 = spAimController;
        if (result23 != 0)
        {
            void* value27 = spAimController;
            _InterlockedIncrement((long*)&result23->m8);
            value28 = (CombatAimController*)value27;
        }
        spAimController = (CombatAimController*)result23;
        if (value28 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value28->m_uiRefCount);
            if (count0 == 0)
            {
                return value28->DeleteThis();
            }
        }
    }
    return result23;
}
}   // namespace ns_CombatCoverSearchData_LoadGame

// @f4 0x14100a900  game/ai/combat/CombatCoverUtilities.cpp:907
namespace ns_CombatCoverSearch_ctor_CombatCoverUtilities {
// src: PC_PDB_2019 0x14100a900

extern long NiRefObject_ms_uiObjects;              // live-object counter of the reference-counted base
extern const uint8_t BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy;     // empty scatter table, 32-bit keys
extern const uint8_t BSTScatterTableKernel_deadbeef_uint64_BSTSetKeyValuePolicy;     // empty scatter table, 64-bit keys

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// Reference-counted base of every engine object: vtable, then the count.
class NiRefObject
{
public:
    NiRefObject() throw()
    {
        refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }

    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile uint32_t refCount;
};

class CombatObject : public NiRefObject
{
};

// BSTArray<T, BSTArrayHeapAllocator>: allocator, then the element count.
template <class T>
class CoverArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;

    CoverArray() throw()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&base);
    }
};

// BSTSet<T, BSTScatterTableDefaultHashPolicy>: a scatter table that starts out empty.
#pragma pack(push, 4)
class CoverSet
{
public:
    CoverSet(const void* emptyTable) throw()
        : unk0c(0), unk14(0), empty(emptyTable), unk28(0)
    {
    }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint64_t unk0c;
    uint32_t unk14;
    const void* empty;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
};
#pragma pack(pop)

// BSSpinLock, spelled out: the owning thread and the (volatile) lock count.
struct BSSpinLock
{
    BSSpinLock() throw()
    {
        OwningThread = 0;
        lockCount = 0;
    }

    uint32_t OwningThread;
    volatile uint32_t lockCount;
};


// The search's working data: three pointers, the edge list it walks, and a zeroed key.
class CombatCoverSearchData
{
public:
    CombatCoverSearchData() throw()
        : first(0), next(0), last(0), edges(), spAimController_m_pObject(0)
    {
    }

    void* first;                 // 0x00
    void* next;                  // 0x08
    void* last;                  // 0x10
    uint8_t unk18[0x40];         // 0x18
    CoverArray<CombatCoverEdge> edges;   // 0x58
    uint64_t spAimController_m_pObject;              // 0x70
};

enum COVER_RESULT
{
    kCoverResult_None = 0
};

class CombatCoverSearchResult;
class CombatPathingRequest;
class CombatPathingSearchArea;
class CombatCoverSearch : public CombatObject
{
public:
    CombatCoverSearch();

    CombatCoverSearchData SearchData;                 // 0x10
    CoverArray<CombatCoverEdge> CoverEdgeArray;        // 0x88
    CoverArray<CombatCoverEdgeSegment> CoverEdgeSegmentArray;   // 0xa0
    CoverArray<CombatCoverEdgeLocation> CoverEdgeLocationArray; // 0xb8
    CoverSet CoverKeySet;                              // 0xd0
    CoverSet CoverLocationKeySet;                      // 0x100
    CombatCoverSearchResult* pCoverSearchResult;                          // 0x130
    const CombatPathingRequest* pRequest;                              // 0x138
    CombatPathingSearchArea* spSearchArea;                                // 0x140
    COVER_RESULT eResult;                              // 0x148
    float CoverLocation[3];                            // 0x14c
    float CurrentLocation[3];                          // 0x158
    float fCurrentDistance;                            // 0x164
    float fCurrentCoverOffset;                         // 0x168
    BSSpinLock ResultLock;                              // 0x16c
};

CombatCoverSearch::CombatCoverSearch()
    : SearchData()
    , CoverEdgeArray()
    , CoverEdgeSegmentArray()
    , CoverEdgeLocationArray()
    , CoverKeySet(&BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy)
    , CoverLocationKeySet(&BSTScatterTableKernel_deadbeef_uint64_BSTSetKeyValuePolicy)
    , spSearchArea(0)
    , ResultLock()
{
}
}   // namespace ns_CombatCoverSearch_ctor_CombatCoverUtilities

// @f4 0x14100ac40  game/ai/combat/CombatCoverUtilities.cpp:922
namespace ns_CombatCoverSearch_dtor {
struct CombatCoverSearch;
struct CombatPathingSearchArea;
struct CombatAimController;

struct CombatCoverSearch
{
    void* m0; // +0x0
    uint8_t pad8[0x60];
    void* SearchData_SecondaryThreatArray_pBuffer; // +0x68
    uint8_t pad70[0x8];
    int SearchData_SecondaryThreatArray_iSize; // +0x78
    uint8_t pad7c[0x4];
    CombatAimController* SearchData_spAimController; // +0x80
    void* CoverEdgeArray_pBuffer; // +0x88
    uint8_t pad90[0x8];
    int CoverEdgeArray_iSize; // +0x98
    uint8_t pad9c[0x4];
    void* CoverEdgeSegmentArray_pBuffer; // +0xa0
    uint8_t pada8[0x8];
    int CoverEdgeSegmentArray_iSize; // +0xb0
    uint8_t padb4[0x4];
    void* CoverEdgeLocationArray_pBuffer; // +0xb8
    uint8_t padc0[0x8];
    int CoverEdgeLocationArray_iSize; // +0xc8
    uint8_t padcc[0xc];
    unsigned char md8; // +0xd8
    uint8_t padd9[0x2f];
    unsigned char m108; // +0x108
    uint8_t pad109[0x37];
    CombatPathingSearchArea* spSearchArea; // +0x140
};

struct CombatPathingSearchArea
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct CombatAimController
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern unsigned char CombatCoverSearch_vftable[];
void* BSTScatterTableBase_dtor_uint64_BSTSetKeyValuePolicy(void*);
void* BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(void*);
void CombatObjectBase_dtor(void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void CombatCoverSearch_dtor(CombatCoverSearch* apArg1)
{
    apArg1->m0 = CombatCoverSearch_vftable;
    if (apArg1->spSearchArea != 0)
    {
        CombatPathingSearchArea* value = apArg1->spSearchArea;
        long count0 = _InterlockedDecrement((long*)&apArg1->spSearchArea->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    BSTScatterTableBase_dtor_uint64_BSTSetKeyValuePolicy(&apArg1->m108);
    BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(&apArg1->md8);
    if (apArg1->CoverEdgeLocationArray_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->CoverEdgeLocationArray_pBuffer);
        apArg1->CoverEdgeLocationArray_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->CoverEdgeLocationArray_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->CoverEdgeLocationArray_pBuffer);
    if (apArg1->CoverEdgeSegmentArray_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->CoverEdgeSegmentArray_pBuffer);
        apArg1->CoverEdgeSegmentArray_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->CoverEdgeSegmentArray_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->CoverEdgeSegmentArray_pBuffer);
    if (apArg1->CoverEdgeArray_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->CoverEdgeArray_pBuffer);
        apArg1->CoverEdgeArray_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->CoverEdgeArray_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->CoverEdgeArray_pBuffer);
    if (apArg1->SearchData_spAimController != 0)
    {
        CombatAimController* value14 = apArg1->SearchData_spAimController;
        if (_InterlockedDecrement((long*)&apArg1->SearchData_spAimController->m_uiRefCount) == 0)
        {
            value14->DeleteThis();
        }
    }
    if (apArg1->SearchData_SecondaryThreatArray_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->SearchData_SecondaryThreatArray_pBuffer);
        apArg1->SearchData_SecondaryThreatArray_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->SearchData_SecondaryThreatArray_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->SearchData_SecondaryThreatArray_pBuffer);
    CombatObjectBase_dtor(apArg1);
}
}   // namespace ns_CombatCoverSearch_dtor

// @f4 0x14100ad90  game/ai/combat/CombatCoverUtilities.cpp:973
namespace ns_CombatCoverSearch_StartedSearch {
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

void CombatCoverSearch_StartedSearch(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x130);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    if (value2 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(value1 + 0x18) = 0;
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        return;
    }
    reinterpret_cast<NiRefObject*>(value2)->DeleteThis();
    return;
}
}   // namespace ns_CombatCoverSearch_StartedSearch

// @f4 0x14100add0  game/ai/combat/CombatCoverUtilities.cpp:981
// Does nothing (an empty override or callback).
void CombatCoverSearch_FinishedSearch()
{
}

// @f4 0x14100ade0  game/ai/combat/CombatCoverUtilities.cpp:998
namespace ns_CombatCoverSearch_FinishedPath {
class CombatAimController {
public:
    virtual void Unk_00();
    virtual void DeleteThis();

    volatile long refCount;   // +0x08
};

class CombatCoverSearch {
public:
    void FinishedPath();

    uint8_t unk000[0x80];
    CombatAimController* held;     // +0x80
    uint8_t unk088[0x130 - 0x88];
    uint64_t pCoverSearchResult;                // +0x130
    uint64_t pRequest;                // +0x138
    uint8_t unk140[0x16c - 0x140];
    BSSpinLock lock;                // +0x16c
};

// src: PC_PDB_2019 0x14100ade0
// Clears the current result under the search's lock, then drops the path held at +0x80 and clears +0x138.
void CombatCoverSearch::FinishedPath()
{
    {
        BSAutoLock<BSSpinLock> guard(lock);
        pCoverSearchResult = 0;
    }
    CombatAimController* old = this->held;
    if (old) {
        this->held = 0;
        const long count = _InterlockedDecrement(&old->refCount);
        if (count == 0) {
            old->DeleteThis();
        }
    }
    pRequest = 0;
}
}   // namespace ns_CombatCoverSearch_FinishedPath

// @f4 0x14100af60  game/ai/combat/CombatCoverUtilities.cpp:934
namespace ns_CombatCoverSearch_ClearDebugData {
// Does nothing (an empty override or callback).
void CombatCoverSearch_ClearDebugData()
{
}
}   // namespace ns_CombatCoverSearch_ClearDebugData

// @f4 0x14100b060  game/ai/combat/CombatCoverUtilities.cpp:959
namespace ns_CombatCoverSearch_CalculateCoverRank {
class CombatAimController;

enum COVER_TYPE {
    COVER_NONE = 0,
    COVER_LEDGE = 1,
    COVER_CROUCH = 2,
    COVER_VERY_LOW = 3,
    COVER_LOW = 4,
    COVER_MID = 5,
    COVER_HIGH = 6
};


class CombatCoverEdgeSegment {
public:
    COVER_TYPE eCoverType;
    unsigned char ucMinCoverHeight;
    unsigned char ucMaxCoverHeight;
    short sFlags;
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};

class CombatCoverSearch : public NiRefObject {
public:
    unsigned int CalculateCoverRank(const CombatCoverEdgeLocation& arCoverEdgeLocation) const;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    int iSearchFlags;
    float fOptimalMinRange;
    float fOptimalMaxRange;
    float fMaximumMinRange;
    float fMaximumMaxRange;
    float fActorRadius;
    float fActorHighAttackOffset;
    float fActorLowAttackOffset;
    float fActorSpeed;
    unsigned char ucActorMinCoverHeight;
    unsigned char ucActorVeryLowCoverHeight;
    unsigned char ucActorLowCoverHeight;
    unsigned char ucActorLowNarrowCoverHeight;
    unsigned char ucActorMidCoverHeight;
    unsigned char ucActorHighCoverHeight;
    unsigned char ucActorStandCoverHeight;
    unsigned char ucActorCrouchCoverHeight;
    NiPoint3 ActorLocation;
    NiPoint3 ThreatLocation;
    NiPoint3 ThreatAimLocation;
    uint32_t unk64;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> SecondaryThreatArray;
    CombatAimController* spAimController;
    BSTArray<CombatCoverEdge, BSTArrayHeapAllocator> CoverEdgeArray;
    BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator> CoverEdgeSegmentArray;
    BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator> CoverEdgeLocationArray;
};

extern const unsigned int uiCoverRankTypeArrayC[]; // uiCoverRankTypeArrayC
extern unsigned int uioffset_CombatCoverUtilities_2;         // CombatCoverUtilities::GetCoverOffsetDirection uioffset
extern unsigned int S28_CombatCoverUtilities;         // CombatCoverUtilities::GetCoverOffsetDirection $S28 guard
extern unsigned int uioffset_CombatCoverUtilities_3;         // CombatCoverUtilities::GetCoverOffsetEdge uioffset
extern unsigned int S29_CombatCoverUtilities;         // CombatCoverUtilities::GetCoverOffsetEdge $S29 guard

// Q14: explicit guard check against S29_CombatCoverUtilities/uioffset_CombatCoverUtilities_3 because the shared map does not bind GetCoverOffsetEdge's local static.
static inline bool GetCoverOffsetEdge(float afCoverOffset)
{
    if ((S29_CombatCoverUtilities & 1) == 0) {
        S29_CombatCoverUtilities |= 1;
        uioffset_CombatCoverUtilities_3 = 0;
    }
    return (reinterpret_cast<const unsigned char*>(&afCoverOffset)[uioffset_CombatCoverUtilities_3] & 2) != 0;
}

// Q14: explicit guard check against S28_CombatCoverUtilities/uioffset_CombatCoverUtilities_2 because the shared map does not bind GetCoverOffsetDirection's local static.
static inline unsigned int GetCoverOffsetDirectionByteIndex()
{
    if ((S28_CombatCoverUtilities & 1) == 0) {
        S28_CombatCoverUtilities |= 1;
        uioffset_CombatCoverUtilities_2 = 0;
    }
    return uioffset_CombatCoverUtilities_2;
}

// Q14: split index lookup from byte read so GetCoverOffsetDirection's uioffset loads before GetDirection and the byte test runs after.
static inline bool MatchesCoverOffsetDirection(const CombatCoverEdge& arCoverEdge, float afCoverOffset, const NiPoint3& arThreatLocation)
{
    unsigned int uiOffset = GetCoverOffsetDirectionByteIndex();
    return arCoverEdge.GetDirection(afCoverOffset, arThreatLocation) == (reinterpret_cast<const unsigned char*>(&afCoverOffset)[uiOffset] & 1u);
}

// src: PC_PDB_2019 0x14100b060
unsigned int CombatCoverSearch::CalculateCoverRank(const CombatCoverEdgeLocation& arCoverEdgeLocation) const
{
    const CombatCoverEdge& rCoverEdge = static_cast<const CombatCoverEdge*>(CoverEdgeArray.data)[arCoverEdgeLocation.usCoverEdgeIndex];
    const CombatCoverEdgeSegment& rCoverEdgeSegment = static_cast<const CombatCoverEdgeSegment*>(CoverEdgeSegmentArray.data)[arCoverEdgeLocation.usCoverEdgeSegmentIndex];
    unsigned int uiRank = uiCoverRankTypeArrayC[rCoverEdgeSegment.eCoverType];
    if (rCoverEdgeSegment.eCoverType >= COVER_MID) {
        float fCoverOffset = arCoverEdgeLocation.fCoverOffset;
        if (GetCoverOffsetEdge(fCoverOffset)) {
            uiRank += ((rCoverEdgeSegment.sFlags & 3) != 3 ||
                       MatchesCoverOffsetDirection(rCoverEdge, fCoverOffset, ThreatLocation)) ? 3u : 0u;
        }
    }
    return uiRank;
}
}   // namespace ns_CombatCoverSearch_CalculateCoverRank

// @f4 0x14100b170  game/ai/combat/CombatCoverUtilities.cpp:927
namespace ns_CombatCoverSearch_ClearSearchResult {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class CombatCoverSearchResult;
struct CombatCoverSearch
{
    char pad00[0x130];
    CombatCoverSearchResult* pCoverSearchResult;              // 0x130
    char pad138[0x16c - 0x138];
    BSSpinLock lock;            // 0x16c

    void CombatCoverSearch_ClearSearchResult();
};

void CombatCoverSearch::CombatCoverSearch_ClearSearchResult()
{
    BSAutoLock guard(&lock);
    pCoverSearchResult = 0;
}
}   // namespace ns_CombatCoverSearch_ClearSearchResult

// @f4 0x14100b1d0  game/ai/combat/CombatCoverUtilities.cpp:1007
// CombatCoverSearch_SetRequest: qword setter at far offset 0x138.
// src: reasoned â€” store via byte arithmetic (Q4).
void CombatCoverSearch_SetRequest(void* self, long long v) { *(long long*)((char*)self + 0x138) = v; }

// @f4 0x14100b1e0  game/ai/combat/CombatCoverUtilities.cpp:1019
namespace ns_CombatCoverSearch_SetSearchArea {
// An intrusive-refcounted object: vtable pointer at +0x00, refcount at +0x08.
struct CombatPathingSearchArea {
    void** vtable;
    volatile long refCount;
};

// Owner whose smart-pointer field lives at +0x140.
struct CombatCoverSearch {
    unsigned char padding[0x140];
    CombatPathingSearchArea* spSearchArea;
    void SetSearchArea(CombatPathingSearchArea* newPtr);
};

// CombatCoverSearch_SetSearchArea: replace the owner's referenced object, retaining the new one
// and releasing the old one (disposing it through vtable slot 1 at zero refs).
void CombatCoverSearch::SetSearchArea(CombatPathingSearchArea* apSearchArea)
{
    CombatPathingSearchArea* oldPtr = spSearchArea;
    if (oldPtr == apSearchArea)
        return;

    if (apSearchArea)
        _InterlockedIncrement(&apSearchArea->refCount);

    spSearchArea = apSearchArea;

    if (oldPtr)
    {
        if (_InterlockedDecrement(&oldPtr->refCount) == 0)
            ((void (**)(CombatPathingSearchArea*))oldPtr->vtable)[1](oldPtr);
    }
}
}   // namespace ns_CombatCoverSearch_SetSearchArea

// @f4 0x14100b220  game/ai/combat/CombatCoverUtilities.cpp:1027
namespace ns_CombatCoverSearch_CheckSearchArea {
struct Tag {};

struct CombatCoverSearch;
struct CombatPathingSearchArea;
struct CombatPathingRequest;

struct CombatCoverSearch
{
    uint8_t pad0[0x138];
    CombatPathingRequest* pRequest;
    CombatPathingSearchArea* spSearchArea;
    char CombatCoverSearch_CheckSearchArea(NiPoint3* apArg2, Tag);
};


struct CombatPathingSearchArea
{
    int8_t pad0[16];
    unsigned char m10;
};

struct CombatPathingRequest
{
    uint8_t pad0[0xc0];
    float ActorAttributes_fRadius;
    uint8_t padc4[0x94];
    CombatPathingSearchArea* spSearchArea;
};

struct StackObj20
{
    unsigned short m0;
    uint8_t m2;
    unsigned char m3;
    float m4;
    float m8;
    float mc;
};

extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType;
extern "C" unsigned char CombatPathingSearchArea_CheckLocation_float(void*, NiPoint3*, float) throw();
extern "C" int BSTArray_ForEach_lambda_162f7a33(void*, void*);

char CombatCoverSearch::CombatCoverSearch_CheckSearchArea(NiPoint3* arLocation, Tag)
{
    CombatPathingSearchArea* searchArea = this->spSearchArea;
    if (searchArea != 0)
    {
        StackObj20 tmp;
        void* tmp2;
        float value2 = arLocation->x;
        float value3 = arLocation->y;
        tmp.m0 = 0;
        float value4 = arLocation->z;
        tmp.m4 = value2;
        tmp.m8 = value3;
        tmp.m2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType;
        tmp2 = &tmp;
        tmp.mc = value4;
        tmp.m3 = 0;
        return BSTArray_ForEach_lambda_162f7a33(((uint8_t*)searchArea) + 0x10, &tmp2) == 1;
    }
    CombatPathingRequest* request = this->pRequest;
    if (request != 0)
    {
        void* area = request->spSearchArea;
        if (area != 0)
        {
            if (CombatPathingSearchArea_CheckLocation_float(area, arLocation, request->ActorAttributes_fRadius) == 0)
            {
                return false;
            }
        }
    }
    return true;
}
}   // namespace ns_CombatCoverSearch_CheckSearchArea

// @f4 0x14100b2d0  game/ai/combat/CombatCoverUtilities.cpp:1047
namespace ns_CombatCoverSearch_SaveGame {
extern "C" void CombatObjectT_SaveGame_CombatObject(void* self);
extern "C" void CombatCoverSearchData_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* arg);
extern "C" void BGSSaveGameBuffer_SaveDataEndian(void* self, void* src, uint32_t a, uint32_t b, uint32_t c);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

class CombatCoverSearchResult;
class CombatPathingSearchArea;
struct CombatCoverSearch {
    uint8_t unk00[0x10];
    uint8_t unk10[0x120];
    CombatCoverSearchResult* pCoverSearchResult;
    uint8_t unk138[8];
    CombatPathingSearchArea* spSearchArea;
    uint8_t unk148[4];
    float CoverLocation_x;
    float CoverLocation_y;
    float CoverLocation_z;
};

struct BGSSaveGameBuffer {
    uint8_t unk00[8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void CombatCoverSearch_SaveGame(CombatCoverSearch* self, BGSSaveGameBuffer* apSaveGameBuffer)
{
    CombatObjectT_SaveGame_CombatObject(self);
    CombatCoverSearchData_SaveGame(&self->unk10, apSaveGameBuffer);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, self->pCoverSearchResult);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, self->spSearchArea);
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &self->unk148, 4, 4, 0);

    float f0 = self->CoverLocation_x;
    float f1 = self->CoverLocation_y;
    float f2 = self->CoverLocation_z;

    uint32_t idx = apSaveGameBuffer->iBufferPosition + 0xc;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    uint8_t* p = apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition;
    *reinterpret_cast<float*>(p) = f0;
    *reinterpret_cast<float*>(p + 4) = f1;
    *reinterpret_cast<float*>(p + 8) = f2;
    apSaveGameBuffer->iBufferPosition = idx;

    CombatObjectT_Save_CombatObject(apSaveGameBuffer, nullptr);
}
}   // namespace ns_CombatCoverSearch_SaveGame

// @f4 0x14100b3b0  game/ai/combat/CombatCoverUtilities.cpp:1067
namespace ns_CombatCoverSearch_LoadGame {
class BGSLoadGameBuffer;
struct CombatCoverSearch;
struct NiRefObject;
struct CombatPathingSearchArea;

class CombatCoverSearchResult;
class CombatPathingRequest;
struct CombatCoverSearch
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x11f];
    void* pCoverSearchResult; // +0x130
    CombatPathingRequest* pRequest; // +0x138
    CombatPathingSearchArea* spSearchArea; // +0x140
    unsigned char m148; // +0x148
    uint8_t pad149[0x3];
    unsigned char m14c; // +0x14c
    uint8_t pad14d[0xb];
    float CurrentLocation_x; // +0x158
    float CurrentLocation_y; // +0x15c
    float CurrentLocation_z; // +0x160
    int fCurrentDistance; // +0x164
    unsigned int fCurrentCoverOffset; // +0x168
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct CombatPathingSearchArea
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
void* BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);
void* CombatCoverSearchData_LoadGame(void*, void*);
NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void*);
void* CombatObjectT_LoadGame_CombatObject(void*, void*);

void CombatCoverSearch_LoadGame(CombatCoverSearch* apArg1, BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatObjectT_LoadGame_CombatObject(apArg1, apLoadGameBuffer);
    CombatCoverSearchData_LoadGame(&apArg1->m10, apLoadGameBuffer);
    NiRefObject* result3 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    apArg1->pCoverSearchResult = result3;
    NiRefObject* result4 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    if (apArg1->spSearchArea != (void*)result4)
    {
        CombatPathingSearchArea* value6 = apArg1->spSearchArea;
        if (result4 != 0)
        {
            void* value5 = apArg1->spSearchArea;
            _InterlockedIncrement((long*)&result4->m_uiRefCount);
            value6 = (CombatPathingSearchArea*)value5;
        }
        apArg1->spSearchArea = (CombatPathingSearchArea*)result4;
        if (value6 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value6->m_uiRefCount);
            if (count0 == 0)
            {
                value6->DeleteThis();
            }
        }
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apArg1->m148, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apArg1->m14c, 4 + 8, 4);
    apArg1->CurrentLocation_x = NiPoint3_ZERO;
    apArg1->CurrentLocation_y = NiPoint3_ZERO_y;
    (&apArg1->CurrentLocation_z)[0] = NiPoint3_ZERO_z;
    apArg1->fCurrentDistance = 0;
    apArg1->fCurrentCoverOffset = 0xff7fffff;
    apArg1->pRequest = 0;
    NiRefObject* result8 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    if (result8 != 0)
    {
        _InterlockedIncrement((long*)&result8->m_uiRefCount);
        if (_InterlockedDecrement((long*)&result8->m_uiRefCount) == 0)
        {
            result8->DeleteThis();
        }
    }
}
}   // namespace ns_CombatCoverSearch_LoadGame

// @f4 0x14100b4d0  game/ai/combat/CombatCoverUtilities.cpp:150
namespace ns_CombatCoverSearch_GetObjectType {
extern uint32_t CombatCoverSearch_GetClassType_local_static_guard;
extern const char str_CombatCoverSearch[];
extern uint32_t CombatCoverSearch_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatCoverSearch_GetObjectType()
{
    if ((CombatCoverSearch_GetClassType_local_static_guard & 1) == 0) {
        CombatCoverSearch_GetClassType_local_static_guard |= 1;
        CombatCoverSearch_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoverSearch);
    }
    return CombatCoverSearch_GetClassType_uiclassType;
}
}   // namespace ns_CombatCoverSearch_GetObjectType

// @f4 0x14100b510  game/ai/combat/CombatCoverUtilities.cpp:1096
namespace ns_CombatCoverSearchResult_ctor {
extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    virtual ~NiRefObject();
    long refCount;
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
};

class CombatCoverSearchResult;

class CombatCoverSearch : public NiRefObject {
public:
    uint8_t pad[0x120];
    CombatCoverSearchResult* result;
    virtual ~CombatCoverSearch();
};
struct SearchRef {
    CombatCoverSearch* p;
    SearchRef(CombatCoverSearch* s) : p(s) { if (s) _InterlockedIncrement(&s->refCount); }
    CombatCoverSearch* operator->() const { return p; }
};
struct Sel { void* p; Sel() : p(0) {} };
class CombatCoverSearchResult : public NiRefObject {
public:
    SearchRef search;
    Sel selected;
    CombatCoverSearchResult(CombatCoverSearch* s);
    virtual ~CombatCoverSearchResult();
};
CombatCoverSearchResult::CombatCoverSearchResult(CombatCoverSearch* apSearch) : search(apSearch) { search->result = this; }
}   // namespace ns_CombatCoverSearchResult_ctor

// @f4 0x14100b600  game/ai/combat/CombatCoverUtilities.cpp:1110
namespace ns_CombatCoverSearchResult_GetResult {
typedef volatile long InterlockedLong;


template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
        T* oldObject = m_pObject;
        if (oldObject != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (oldObject)
                oldObject->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& other)
    {
        T* oldObject = m_pObject;
        T* object = other.m_pObject;
        if (oldObject != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (oldObject)
                oldObject->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class CombatCoverLocation : public NiRefObject
{
};

class CombatCoverSearch : public NiRefObject
{
public:
    uint8_t pad10[0x15c];
    BSSpinLock ResultLock;
};

class CombatObject : public NiRefObject
{
};

class CombatCoverSearchResult : public CombatObject
{
public:
    bool GetResult(NiPointer<CombatCoverLocation>& arspCoverLocation);

    NiPointer<CombatCoverSearch> spCoverSearch;
    NiPointer<CombatCoverLocation> spCoverLocation;
};

// src: PC_PDB_2019 0x14100b600
bool CombatCoverSearchResult::GetResult(NiPointer<CombatCoverLocation>& arspCoverLocation)
{
    arspCoverLocation = nullptr;
    if (spCoverLocation.m_pObject != nullptr) {
        BSSpinLock* p_ResultLock = &spCoverSearch.m_pObject->ResultLock;
        p_ResultLock->Lock();
        arspCoverLocation = spCoverLocation;
        spCoverLocation = nullptr;
        if (p_ResultLock != nullptr)
            p_ResultLock->Unlock();
    }
    return arspCoverLocation.m_pObject != nullptr;
}
}   // namespace ns_CombatCoverSearchResult_GetResult

// @f4 0x14100b6e0  game/ai/combat/CombatCoverUtilities.cpp:1126
namespace ns_CombatCoverSearchResult_SaveGame {
struct CombatCoverSearchResult;

struct CombatCoverSearchResult
{
	char pad00[0x10];
	unsigned __int64 spCoverSearch;
	unsigned __int64 spCoverLocation;
};

void CombatObjectT_Save_CombatObject(unsigned __int64, unsigned __int64);

void CombatCoverSearchResult_SaveGame(const CombatCoverSearchResult* apThis, unsigned __int64 apSaveGameBuffer)
{
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, apThis->spCoverSearch);
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, apThis->spCoverLocation);
}
}   // namespace ns_CombatCoverSearchResult_SaveGame

// @f4 0x14100b720  game/ai/combat/CombatCoverUtilities.cpp:1134
namespace ns_CombatCoverSearchResult_LoadGame {


// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public NiRefObject {
public:
    virtual void LoadGame(LoadBuffer* apLoadGameBuffer);

    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

// src: PC_PDB_2019 (CombatCoverSearch)
class CombatCoverSearch : public CombatObject {
};

// src: PC_PDB_2019 (CombatCoverLocation)
class CombatCoverLocation : public CombatObject {
};

// The result of a cover search.  src: PC_PDB_2019 CombatCoverSearchResult
class CombatCoverSearchResult : public CombatObject {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatCoverSearch> spCoverSearch;
    NiPointer<CombatCoverLocation> spCoverLocation;
};

// Reads the cover search and the cover location from a save game.  src: PC_PDB_2019 0x14100b720
void CombatCoverSearchResult::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    spCoverSearch = static_cast<CombatCoverSearch*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spCoverLocation = static_cast<CombatCoverLocation*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
}
}   // namespace ns_CombatCoverSearchResult_LoadGame

// @f4 0x14100b7b0  game/ai/combat/CombatCoverUtilities.cpp:151
extern uint32_t CombatCoverSearchResult_GetClassType_local_static_guard;
extern const char str_CombatCoverSearchResult[];
extern uint32_t CombatCoverSearchResult_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatCoverSearchResult_GetObjectType()
{
    if ((CombatCoverSearchResult_GetClassType_local_static_guard & 1) == 0) {
        CombatCoverSearchResult_GetClassType_local_static_guard |= 1;
        CombatCoverSearchResult_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoverSearchResult);
    }
    return CombatCoverSearchResult_GetClassType_uiclassType;
}

// @f4 0x14100bb50  game/ai/combat/CombatCoverUtilities.cpp:1175
namespace ns_CombatCoverLocation_dtor {
struct CombatCoverLocation;

struct CombatCoverLocation
{
	void** pVtable;
	char pad08[0xa4];
	unsigned int Flags;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_CombatCoverMap;
extern void* CombatCoverLocation_vftable[];
void CombatCoverMap_UnreserveCover(unsigned __int64, CombatCoverLocation*);
void CombatObjectBase_dtor(CombatCoverLocation*);

void CombatCoverLocation_dtor(CombatCoverLocation* apThis)
{
	apThis->pVtable = CombatCoverLocation_vftable;
	if (((unsigned char)(apThis->Flags >> 0xc) & 1))
	{
	CombatCoverMap_UnreserveCover(BSTSingletonSDMBase_pinstanceS_CombatCoverMap, apThis);
	apThis->Flags = apThis->Flags & 0xffffefff;
	}
	CombatObjectBase_dtor(apThis);
}
}   // namespace ns_CombatCoverLocation_dtor

// @f4 0x14100bda0  game/ai/combat/CombatCoverUtilities.cpp:1219
namespace ns_CombatCoverLocation_CheckValid {
bool CombatCoverUtilities_CheckCoverEdge(void* object);

struct FlaggedObject
{
    uint8_t unk00[0xac];
    uint32_t flags;
};

struct CombatCoverLocation
{
    uint8_t unk00[0x10];
    uint8_t sub[0x9c];
    uint32_t Flags;
    bool CheckValid();
};

bool CombatCoverLocation::CheckValid()
{
    uint32_t Flags = this->Flags;

    if ((uint8_t)(Flags >> 12) & 1)
    {
        if (!((uint8_t)(Flags >> 15) & 1))
        {
            if ((uint8_t)(Flags >> 9) & 1)
            {
                if (!CombatCoverUtilities_CheckCoverEdge(&sub))
                    return false;
            }
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatCoverLocation_CheckValid

// @f4 0x14100bdf0  game/ai/combat/CombatCoverUtilities.cpp:1227
namespace ns_CombatCoverLocation_ReserveCoverLocation {
struct CombatCoverLocation
{
    uint8_t objectState[0x5c];
    uint32_t CoverEdge_uiCoverKey;
    uint8_t lookupState[0x4c];
    uint32_t Flags;

    bool CombatCoverLocation_ReserveCoverLocation();
};

struct ObjectRegistry;
extern ObjectRegistry* BSTSingletonSDMBase_pinstanceS_CombatCoverMap;
bool CombatCoverMap_ReserveCover(ObjectRegistry* registry, CombatCoverLocation* object);

bool CombatCoverLocation::CombatCoverLocation_ReserveCoverLocation()
{
    const uint32_t registeredFlag = 0x1000;
    if ((static_cast<uint8_t>(Flags >> 12) & 1) == 0)
    {
        bool registered = CombatCoverMap_ReserveCover(BSTSingletonSDMBase_pinstanceS_CombatCoverMap, this);
        if (registered)
            Flags |= registeredFlag;
        else
            Flags &= ~registeredFlag;
        return registered;
    }
    return true;
}
}   // namespace ns_CombatCoverLocation_ReserveCoverLocation

// @f4 0x14100be50  game/ai/combat/CombatCoverUtilities.cpp:1240
namespace ns_CombatCoverLocation_UnreserveCoverLocation {
class CombatCoverLocation;
extern "C" void* BSTSingletonSDMBase_pinstanceS_CombatCoverMap;
extern "C" void CombatCoverMap_UnreserveCover(void* self, void* obj);

extern "C" void CombatCoverLocation_UnreserveCoverLocation(CombatCoverLocation* self)
{
    uint32_t flags = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0xAC);
    uint32_t bit = (flags >> 0xC) & 1;
    if (static_cast<uint8_t>(bit) != 0) {
        CombatCoverMap_UnreserveCover(BSTSingletonSDMBase_pinstanceS_CombatCoverMap, self);
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0xAC) &= 0xFFFFEFFF;
    }
}
}   // namespace ns_CombatCoverLocation_UnreserveCoverLocation

// @f4 0x14100be90  game/ai/combat/CombatCoverUtilities.cpp:1263
namespace ns_CombatCoverLocation_SaveGame {

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor.m_pointer);
    return actor;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;        // 08
};


// src: symbol map (CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 (CombatCoverEdge)
class CombatCoverEdge
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad00[0x58];
};

// src: PC_PDB_2019 (CombatCoverData)
class CombatCoverData
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad00[0x08];
};


// src: PC_PDB_2019 (CombatCoverEdgeSegment)
class CombatCoverEdgeSegment
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
    {
        Data.SaveGame(apSaveGameBuffer);
        apSaveGameBuffer->SaveDataEndian(&Start, sizeof(Start), sizeof(float), 0);
        apSaveGameBuffer->SaveDataEndian(&End, sizeof(End), sizeof(float), 0);
    }

    CombatCoverData Data;       // 00
    NiPoint2 Start;             // 08
    NiPoint2 End;               // 10
};

// src: symbol map (CombatFlagsT<int>)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T iFlags;
};

enum ACTOR_STANCE
{
};

// src: PC_PDB_2019 (CombatCoverLocation)
class CombatCoverLocation : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveGameBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }

    CombatCoverEdge CoverEdge;                  // 10
    CombatCoverEdgeSegment CoverEdgeSegment;    // 68
    NiPoint3 CoverLocation;                     // 80
    NiPoint3 AttackLocation;                    // 8c
    NiPoint3 ThreatLocation;                    // 98
    ActorHandle hActor;                         // a4
    ACTOR_STANCE eActorStance;                  // a8
    CombatFlagsT<int> Flags;                    // ac
    float fCoverOffset;                         // b0
    float fAttackOffset;                        // b4
    uint8_t ucMinHeight;                        // b8
    uint8_t ucMaxHeight;                        // b9
};

// src: PC_PDB_2019 0x14100be90
void CombatCoverLocation::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    CoverEdge.SaveGame(apSaveGameBuffer);
    CoverEdgeSegment.SaveGame(apSaveGameBuffer);
    SaveActor(apSaveGameBuffer, hActor);
    apSaveGameBuffer->Write(CoverLocation);
    apSaveGameBuffer->Write(AttackLocation);
    apSaveGameBuffer->Write(ThreatLocation);
    apSaveGameBuffer->SaveDataEndian(&eActorStance, 4, 4, 0);
    Flags.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fCoverOffset);
    apSaveGameBuffer->Write(fAttackOffset);
    apSaveGameBuffer->Write(ucMinHeight);
    apSaveGameBuffer->Write(ucMaxHeight);
}
}   // namespace ns_CombatCoverLocation_SaveGame

// @f4 0x14100c130  game/ai/combat/CombatCoverUtilities.cpp:1283
namespace ns_CombatCoverLocation_LoadGame {
// src: checked FO4 field-buffer reference; complete target component calls, field order and bit12 recomputation independently reconstructed.
struct BGSLoadGameBuffer{void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(unsigned*);void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);};struct Point{float x,y,z;};
struct Member58{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void CombatCoverEdge_LoadGame(BGSLoadGameBuffer*);};struct Member18{void* first;void* second;void* third;void CombatCoverEdgeSegment_LoadGame(BGSLoadGameBuffer*);};
struct Flags{union{unsigned value;struct{unsigned low:12;unsigned enabled:1;unsigned high:19;}bits;};bool Enabled()const{return (unsigned char)(value>>12)&1;}void CombatFlagsT_int_LoadGame(BGSLoadGameBuffer*);};
struct CombatCoverLocation{void* field0;void* field8;Member58 member10;Member18 member68;Point field80,field8c,field98;unsigned fielda4,fielda8;Flags flags;unsigned fieldb0,fieldb4;unsigned char fieldb8,fieldb9;void CombatObjectT_LoadGame_CombatObject(BGSLoadGameBuffer*);void CombatCoverLocation_LoadGame(BGSLoadGameBuffer*);};struct Manager{bool CombatCoverMap_ReserveCover(CombatCoverLocation*);};extern Manager* BSTSingletonSDMBase_pinstanceS_CombatCoverMap;
void CombatCoverLocation::CombatCoverLocation_LoadGame(BGSLoadGameBuffer* apLoadGameBuffer){CombatObjectT_LoadGame_CombatObject(apLoadGameBuffer);member10.CombatCoverEdge_LoadGame(apLoadGameBuffer);member68.CombatCoverEdgeSegment_LoadGame(apLoadGameBuffer);apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(&fielda4);
apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field80,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field8c,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field98,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fielda8,4,4);flags.CombatFlagsT_int_LoadGame(apLoadGameBuffer);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fieldb0,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fieldb4,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fieldb8,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fieldb9,1,1);if(flags.Enabled()){flags.bits.enabled=0;if(!flags.Enabled()){if(BSTSingletonSDMBase_pinstanceS_CombatCoverMap->CombatCoverMap_ReserveCover(this))flags.value|=0x1000;else flags.value&=~0x1000;}}}
}   // namespace ns_CombatCoverLocation_LoadGame

// @f4 0x14100c2b0  game/ai/combat/CombatCoverUtilities.cpp:152
namespace ns_CombatCoverLocation_GetObjectType {
extern uint32_t CombatCoverLocation_GetClassType_local_static_guard;
extern const char str_CombatCoverLocation[];
extern uint32_t CombatCoverLocation_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatCoverLocation_GetObjectType()
{
    if ((CombatCoverLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatCoverLocation_GetClassType_local_static_guard |= 1;
        CombatCoverLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoverLocation);
    }
    return CombatCoverLocation_GetClassType_uiclassType;
}
}   // namespace ns_CombatCoverLocation_GetObjectType

// @f4 0x14100c370  game/ai/combat/CombatCoverUtilities.cpp:1328
namespace ns_CombatCoverUtilities_CheckCoverEdges {
class NiPoint3
{
public:
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

struct BSNavmeshTriangle
{
    uint16_t vertices[3];
    uint16_t adjacentTriangles[3];
    float height;
    uint32_t edgeFlags;
    uint8_t flags;
};


template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const = 0;

    bool GetEdgeVertices(uint16_t triangleIndex, int edgeIndex, NiPoint3* first, NiPoint3* second);
    uint16_t GetCoverIndexForEdge(uint16_t triangleIndex, int edgeIndex) const;

    const BSNavmeshTriangle& GetTriangle(uint16_t index) const
    {
        return static_cast<const BSNavmeshTriangle*>(triangles.data)[index];
    }

private:
    BSTArray<NiPoint3> vertices;
    BSTArray<BSNavmeshTriangle> triangles;
};

struct BSFastNavmeshTriangleHandle
{
    BSNavmesh* navmesh;
    uint16_t triangleIndex;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriangleHandle
{
    BSFastNavmeshEdgeHandle(BSNavmesh* navmesh, uint16_t triangleIndex, int edgeIndex) : edgeIndex(edgeIndex)
    {
        this->navmesh = navmesh;
        this->triangleIndex = triangleIndex;
    }

    int edgeIndex;
};

class CombatNavmeshCoverEdge
{
public:
    explicit CombatNavmeshCoverEdge(const BSFastNavmeshEdgeHandle& handle)
        : edge(handle.navmesh, handle.triangleIndex, handle.edgeIndex)
    {
        edge.navmesh->GetEdgeVertices(edge.triangleIndex, edge.edgeIndex, &end, &start);
        const uint16_t index = edge.navmesh->GetCoverIndexForEdge(edge.triangleIndex, edge.edgeIndex);
        coverIndex = index;
        coverKey = (edge.navmesh->GetNavmeshID() << 16) | index;
    }

private:
    NiPoint3 start;
    NiPoint3 end;
    BSFastNavmeshEdgeHandle edge;
    uint32_t coverKey;
    uint16_t coverIndex;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriangleHandle
{
public:
    NiPoint3 position;
};

class CombatCoverSearch
{
public:
    unsigned char precedingMembers[0x158];
    NiPoint3 nodePosition;
};

extern const uint32_t NAVMESH_COVER_EDGE_HAS_COVER_MASK_CombatCoverUtilities[3];

class CombatCoverUtilities
{
public:
    static bool CheckCoverEdges(const CombatNavmeshSearchNode& node, CombatCoverSearch* search);

protected:
    static bool CheckCoverEdge(const CombatNavmeshCoverEdge& edge, CombatCoverSearch* search);
};

// src: PC_PDB_2019 0x14100c370
bool CombatCoverUtilities::CheckCoverEdges(const CombatNavmeshSearchNode& arNode, CombatCoverSearch* apCoverSearch)
{
    apCoverSearch->nodePosition = arNode.position;
    bool foundCover = false;
    const BSNavmeshTriangle& triangle = arNode.navmesh->GetTriangle(arNode.triangleIndex);
    for (unsigned int edgeIndex = 0; edgeIndex < 3; ++edgeIndex) {
        if ((NAVMESH_COVER_EDGE_HAS_COVER_MASK_CombatCoverUtilities[edgeIndex] & triangle.edgeFlags) > 0) {
            const BSFastNavmeshEdgeHandle handle(arNode.navmesh, arNode.triangleIndex, edgeIndex);
            const CombatNavmeshCoverEdge edge(handle);
            if (CheckCoverEdge(edge, apCoverSearch)) {
                foundCover = true;
            }
        }
    }
    return foundCover;
}
}   // namespace ns_CombatCoverUtilities_CheckCoverEdges

// @f4 0x14100c490  game/ai/combat/CombatCoverUtilities.cpp:1449
namespace ns_CombatCoverUtilities_CheckCoverLocation_CombatNavmeshSearchNode {
typedef void (code_t)(void*);

struct CombatNavmeshSearchNode
{
    uint8_t pad0[0x20];
    int32_t value_20;
    uint16_t index_24;
};

struct CombatCoverEdgeLocation
{
    uint16_t edgeIndex;
    uint16_t segmentIndex;
    float value;
};


struct CombatCoverSearch
{
    uint8_t pad0[0x88];
    uint64_t edgeArrayData;
    uint8_t pad90[0x10];
    uint64_t segmentArrayData;
    uint8_t pada8[0x10];
    uint64_t locationArrayData;
    uint8_t padc0[0xa4];
    uint32_t currentDistance;
};

int64_t* CombatCoverUtilities_CheckCoverLocation_CombatCoverEdge(CombatCoverEdge* edge, CombatCoverEdgeSegment* segment, float value, CombatCoverSearch* search);
void CombatCoverSearch_SetCoverLocation(CombatCoverSearch* search, void* pLocationPtr);

bool CombatCoverUtilities_CheckCoverLocation_CombatNavmeshSearchNode(CombatNavmeshSearchNode& arNode, CombatCoverSearch* apCoverSearch)
{
    uint32_t uiDistance = *(uint32_t*)&arNode.value_20;
    CombatCoverEdgeLocation* pLocations = (CombatCoverEdgeLocation*)apCoverSearch->locationArrayData;
    CombatCoverEdgeSegment* pSegments = (CombatCoverEdgeSegment*)(&apCoverSearch->segmentArrayData)[0];
    apCoverSearch->currentDistance = uiDistance;
    uint16_t usIndex = arNode.index_24;
    CombatCoverEdgeLocation* pLoc = pLocations + usIndex;
    uint16_t usSegmentIndex = pLoc->segmentIndex;
    float fValue = pLoc->value;
    CombatCoverEdgeSegment* pSegment = pSegments + usSegmentIndex;
    uint16_t usEdgeIndex = (&pLoc->edgeIndex)[0];
    CombatCoverEdge* pEdge = (CombatCoverEdge*)apCoverSearch->edgeArrayData + usEdgeIndex;
    int64_t* pResult = CombatCoverUtilities_CheckCoverLocation_CombatCoverEdge(pEdge, pSegment, fValue, apCoverSearch);
    if (pResult)
    {
        int64_t* spLocation = pResult;
        _InterlockedIncrement((long*)((uint8_t*)pResult + 8));
        CombatCoverSearch_SetCoverLocation(apCoverSearch, &spLocation);
        if (_InterlockedDecrement((long*)((uint8_t*)pResult + 8)) == 0)
        {
            (*(code_t**)(*pResult + 8))(pResult);
        }
    }
    return pResult != 0;
}
}   // namespace ns_CombatCoverUtilities_CheckCoverLocation_CombatNavmeshSearchNode

// @f4 0x14100cb20  game/ai/combat/CombatCoverUtilities.cpp:2206
extern const float DEG_1_CombatCoverUtilities; // const float DEG_1
extern const float DEG_180_CombatCoverUtilities; // const float DEG_180
extern const float fCombatCoverEdgeAimHeadingInnerAngleMax_uValue_str; // 30.0f
extern const float fCombatCoverEdgeAimHeadingOuterAngle_uValue_str; // 60.0f
extern const float fCombatCoverAimHeadingAngle_uValue_str; // 65.0f


float GetAngleDelta(float afFrom, float afTo); // 0x1406c7d90


bool CombatCoverUtilities::CheckCoverAngle(CombatCoverEdge const& arCoverEdge, NiPoint3 const& arAttackLocation,
                                           NiPoint3 const& arThreatLocation, bool abUseEdge, unsigned int auiDirection,
                                           float afAngleOffset)
{
    NiPoint3 threatVec;
    threatVec.x = arThreatLocation.x - arAttackLocation.x;
    threatVec.y = arThreatLocation.y - arAttackLocation.y;
    threatVec.z = arThreatLocation.z - arAttackLocation.z;

    const float fThreatAngle = threatVec.GetUnclampedZAngleFromVector();
    const float fEdgeAngle = arCoverEdge.Normal.GetUnclampedZAngleFromVector();
    float fDelta = GetAngleDelta(fThreatAngle, fEdgeAngle - DEG_180_CombatCoverUtilities);

    bool bResult;
    if (abUseEdge) {
        if (auiDirection != 0) {
            fDelta = -fDelta;
        }
        const float fMinAngle = DEG_1_CombatCoverUtilities * fCombatCoverEdgeAimHeadingInnerAngleMax_uValue_str;
        const float fMaxAngle = DEG_1_CombatCoverUtilities * fCombatCoverEdgeAimHeadingOuterAngle_uValue_str;
        bResult = (fDelta >= afAngleOffset - fMinAngle) && !(fMaxAngle - afAngleOffset < fDelta);
    } else {
        const float fAngle = fCombatCoverAimHeadingAngle_uValue_str * DEG_1_CombatCoverUtilities;
        bResult = (fDelta >= afAngleOffset - fAngle) && !(fAngle - afAngleOffset < fDelta);
    }
    return bResult;
}

// @f4 0x14100d3b0  game/ai/combat/CombatCoverUtilities.cpp:2377

extern const float fCombatCoverReservationRadius_uValue_str;
extern const float real_40000000;

float CombatCoverUtilities::CalculateReservationWidth(float value)
{
    return (real_40000000 * fCombatCoverReservationRadius_uValue_str) + value;
}


// @f4 0x14100d770  game/ai/combat/CombatCoverUtilities.cpp:2410
namespace ns_CombatCoverUtilities_GetCoverHeight_uchar {
// CombatCoverUtilities_GetCoverHeight: 480 bytes.
// Real name (PC_PDB_2019): CombatCoverUtilities::GetCoverHeight
// Declaration: static void CombatCoverUtilities::GetCoverHeight(CombatCoverEdge const& arCoverEdge, float afStartOffset, float afEndOffset, unsigned char& arucMinHeight, unsigned char& arucMaxHeight)
// Decorated: ?GetCoverHeight@CombatCoverUtilities@@SAXAEBVCombatCoverEdge@@MMAEAE1@Z
// Locals: spnavmesh
// Original source file: Game/AI/Combat/CombatCoverUtilities.cpp
// Tag it: // src: PC_PDB_2019 0x14100d770   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x14100d770` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// src: PC_PDB_2019 0x14100d770 (name, declaration, CombatCoverEdge layout)

extern float BSNavmeshCoverEdgeBase_VERTEX_POSITION_MULT;      // 1/65535

class BSNavmeshCoverEdge
{
public:
    unsigned short usEdge;      // 0x0
    unsigned short usHeight;    // 0x2 (fraction of 65535)
    unsigned int uiFlags;       // 0x4

    float GetHeight() const { return usHeight * BSNavmeshCoverEdgeBase_VERTEX_POSITION_MULT; }
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    volatile long iRefCount;    // 0x8

    const BSNavmeshCoverEdge& QCoverEdge(unsigned short ausIndex) const throw();
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
        {
            delete pOld;
        }
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSNavmeshInfo
{
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh) const throw();
};

class BSNavmeshEdgeHandle
{
public:
    BSNavmeshInfo* pNavmeshInfo;    // 0x0
    char _pad8[0x10];
};

class CombatCoverEdge
{
public:
    BSNavmeshEdgeHandle hEdge;          // 0x0
    NiPoint3 VertexArray[2];            // 0x18
    NiPoint3 Normal;                    // 0x30
    NiPoint3 EdgeVector;                // 0x3c
    float fLength;                      // 0x48
    unsigned int uiCoverKey;            // 0x4c
    unsigned short usCoverEdgeIndexArray[2]; // 0x50
};

class CombatCoverUtilities
{
public:
    static void GetCoverHeight(const CombatCoverEdge& arCoverEdge, float afStartOffset, float afEndOffset, unsigned char& arucMinHeight, unsigned char& arucMaxHeight);
};

extern unsigned int BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;      // cover-edge flags mask
extern unsigned char BSNavmeshCoverEdgeBase_HEIGHT_MASK;     // cover-edge height mask

template <class T> inline T Min(T a, T b) { return a < b ? a : b; }
template <class T> inline T Max(T a, T b) { return a > b ? a : b; }

void CombatCoverUtilities::GetCoverHeight(const CombatCoverEdge& arCoverEdge, float afStartOffset, float afEndOffset, unsigned char& arucMinHeight, unsigned char& arucMaxHeight)
{
    arucMinHeight = 0;
    arucMaxHeight = 0;
    float fScale = 1.0f / arCoverEdge.fLength;
    float fStart = fScale * afStartOffset;
    if (!(fStart > 0.0f))
    {
        fStart = 0.0f;
    }
    float fEnd = fScale * afEndOffset;
    if (fEnd >= 1.0f)
    {
        fEnd = 1.0f;
    }
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spnavmesh;
    if (arCoverEdge.hEdge.pNavmeshInfo && arCoverEdge.hEdge.pNavmeshInfo->GetNavMesh(spnavmesh))
    {
        unsigned short usStart = arCoverEdge.usCoverEdgeIndexArray[0];
        while ((spnavmesh->QCoverEdge(usStart).uiFlags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask) && !(spnavmesh->QCoverEdge(usStart).GetHeight() >= fStart))
        {
            ++usStart;
        }
        unsigned short usEnd = usStart;
        while ((spnavmesh->QCoverEdge(usEnd).uiFlags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask) && !(spnavmesh->QCoverEdge(usEnd).GetHeight() >= fEnd))
        {
            ++usEnd;
        }
        arucMinHeight = 0xFF;
        for (unsigned short i = usStart; i <= usEnd; ++i)
        {
            unsigned char ucHeight = *(const unsigned char*)&spnavmesh->QCoverEdge(i).uiFlags & BSNavmeshCoverEdgeBase_HEIGHT_MASK;
            arucMinHeight = Min(arucMinHeight, ucHeight);
            arucMaxHeight = Max(arucMaxHeight, ucHeight);
        }
    }
}
}   // namespace ns_CombatCoverUtilities_GetCoverHeight_uchar

// @f4 0x14100da70  game/ai/combat/CombatCoverUtilities.cpp:2548
extern "C" uint32_t S27_CombatCoverUtilities;
extern "C" uint32_t uioffset_CombatCoverUtilities;

extern "C" void CombatCoverUtilities_SetCoverOffsetData(uint8_t* self, uint8_t value, uint8_t flag)
{
    uint32_t state = S27_CombatCoverUtilities;
    if ((state & 1) == 0) {
        S27_CombatCoverUtilities = state | 1;
        uioffset_CombatCoverUtilities = 0;
        state = 0;
    } else {
        state = uioffset_CombatCoverUtilities;
    }
    uint8_t* p = self + state;
    *p &= 0xFC;
    uint8_t bits = (flag != 0) ? 2 : 0;
    *p |= bits | value;
}

// @f4 0x14100dab0  game/ai/combat/CombatCoverUtilities.cpp:2558
namespace ns_CombatCoverUtilities_GetCoverOffsetDirection {
extern "C" uint32_t S28_CombatCoverUtilities;
extern "C" uint32_t uioffset_CombatCoverUtilities_2;

extern "C" uint32_t CombatCoverUtilities_GetCoverOffsetDirection(float afCoverOffset)
{
    uint32_t flags = S28_CombatCoverUtilities;
    if ((flags & 1) == 0) {
        S28_CombatCoverUtilities = flags | 1;
        uioffset_CombatCoverUtilities_2 = 0;
    }
    uint32_t index = uioffset_CombatCoverUtilities_2;
    uint8_t byte = *(reinterpret_cast<uint8_t*>(&afCoverOffset) + index);
    return byte & 1;
}
}   // namespace ns_CombatCoverUtilities_GetCoverOffsetDirection

// @f4 0x14100daf0  game/ai/combat/CombatCoverUtilities.cpp:2568
namespace ns_CombatCoverUtilities_GetCoverOffsetEdge {
extern "C" uint32_t S29_CombatCoverUtilities;
extern "C" uint32_t uioffset_CombatCoverUtilities_3;

extern "C" uint32_t CombatCoverUtilities_GetCoverOffsetEdge(float afCoverOffset)
{
    uint32_t flags = S29_CombatCoverUtilities;
    if ((flags & 1) == 0) {
        S29_CombatCoverUtilities = flags | 1;
        uioffset_CombatCoverUtilities_3 = 0;
    }
    uint32_t index = uioffset_CombatCoverUtilities_3;
    uint8_t byte = *(reinterpret_cast<uint8_t*>(&afCoverOffset) + index);
    return (byte >> 1) & 1;
}
}   // namespace ns_CombatCoverUtilities_GetCoverOffsetEdge

// @f4 0x14100ded0  game/ai/combat/CombatCoverUtilities.cpp:2476
namespace ns_CombatCoverUtilities_UpdateCoverLocation {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
};
struct CombatCoverEdge {
  char basis[0x18];
  NiPoint3 origin;
  char axes[0x18];
  NiPoint3 direction;
  NiPoint3 at(float t) const {
    NiPoint3 p = {origin.x + direction.x * t, origin.y + direction.y * t,
                    origin.z + direction.z * t};
    return p;
  }
};
struct CombatCoverLocation {
  char header[0x10];
  CombatCoverEdge CoverEdge;
  char bounds[0x16];
  unsigned char edges;
  float low, high;
  char span[8];
  NiPoint3 first, second;
  char surface[0x10];
  unsigned kind, flags;
  float firstDistance, secondDistance;
  bool isEdge() const {
    switch (kind) {
    case 2:
    case 3:
    case 4:
    case 5:
      return true;
    default:
      return false;
    }
  }
};
inline bool usesEndpoints(int value) {
  switch (value) {
  case 2:
  case 3:
    return true;
  default:
    return false;
  }
}
struct CoverRequest {
  unsigned char kind;
  bool enabled, reverse;
};
struct CoverProvider;
struct CombatAimController {
  virtual void query0();
  virtual void query1();
  virtual void query2();
  virtual void query3();
  virtual void query4();
  virtual void query5();
  virtual void query6();
  virtual bool accepts(CoverRequest &, const NiPoint3 &);
  char state[0x2c];
  unsigned Flags;
};
struct CoverProvider {
  char state[0x22];
  bool enabled;
};
struct CombatContext {
  char state[0x48];
  CoverProvider *provider;
  char environment[0x60];
  CombatAimController *query;
};
struct CombatActor {
  char state[0x134];
  unsigned flags;
  char process[0x1f0];
  CombatContext *context;
};
struct CoverGeometry;
extern CoverGeometry *CombatState_GetTargetLocation(CoverProvider *);
extern float CombatCoverEdge_GetHeadingDelta(const CombatCoverEdge &, const NiPoint3 &,
                           CoverGeometry *);
extern float CombatCoverActorUtilities_CalculateActorCoverRadius(CombatActor *);
extern void CombatCoverUtilities_CalculateCoverLocations(CombatActor *, CombatCoverLocation *, CoverRequest &,
                          CoverGeometry *, float &, float &, NiPoint3 &,
                          NiPoint3 &);
extern float fCombatCoverLocationUpdateActorRadiusMult_uValue_str;

void CombatCoverUtilities_UpdateCoverLocation(CombatActor *arActor, CombatCoverLocation& sample) {
  if ((static_cast<unsigned char>(sample.flags >> 14) & 1) ||
      !sample.isEdge())
    return;
  unsigned posture = (arActor->flags >> 11) & 7;
  if (unsigned(posture - 2) <= 3)
    return;
  CombatContext *ctx = arActor->context;
  if (!ctx)
    return;
  CoverProvider *provider = ctx->provider;
  if (!provider->enabled || !ctx->query ||
      !(static_cast<unsigned char>(ctx->query->Flags >> 7) & 1))
    return;
  CoverRequest request = {static_cast<unsigned char>(sample.kind), true,
                          (sample.flags & 8) == 0};
  CoverGeometry *geometry = CombatState_GetTargetLocation(provider);
  if (usesEndpoints(request.kind)) {
    float sign = request.reverse ? 1.f : -1.f;
    if (!(sign *
              CombatCoverEdge_GetHeadingDelta(sample.CoverEdge,
                            sample.isEdge() ? sample.second : sample.first,
                            geometry) >
          0))
      return;
    if (!arActor->context->query->accepts(request, sample.second))
      return;
  } else {
    if ((sample.edges & 3) != 3)
      return;
    float distance = CombatCoverActorUtilities_CalculateActorCoverRadius(arActor);
    float limit = fCombatCoverLocationUpdateActorRadiusMult_uValue_str;
    limit *= distance;
    if (sample.high - sample.low >= limit)
      return;
    NiPoint3 point = sample.CoverEdge.at((sample.low + sample.high) * .5f);
    float sign = request.reverse ? 1.f : -1.f;
    if (!(sign * CombatCoverEdge_GetHeadingDelta(sample.CoverEdge, point, geometry) > 0))
      return;
    NiPoint3 coverLocation;
    float fcoverOffset = 0, fattackOffset = 0;
    CombatCoverUtilities_CalculateCoverLocations(arActor, &sample, request, geometry, fcoverOffset, fattackOffset, coverLocation, point);
    if (!arActor->context->query->accepts(request, point))
      return;
    sample.first = coverLocation;
    sample.firstDistance = fcoverOffset;
    sample.second = point;
    sample.secondDistance = fattackOffset;
  }
  if (request.reverse)
    sample.flags |= 8;
  else
    sample.flags &= ~8u;
}
}   // namespace ns_CombatCoverUtilities_UpdateCoverLocation

// @f4 0x1410107c0  game/ai/combat/CombatCoverUtilities.cpp:2068
namespace ns_CombatCoverUtilities_CalculateCoverLocations_CombatCoverEdge {
struct CoverPoint {
    float x, y, z;
    CoverPoint() {}
    CoverPoint(float a, float b, float c) : x(a), y(b), z(c) {}
    CoverPoint operator*(float scale) const {
        return CoverPoint(x * scale, y * scale, z * scale);
    }
    CoverPoint operator+(const CoverPoint& rhs) const {
        return CoverPoint(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    CoverPoint& operator+=(const CoverPoint& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
    CoverPoint& operator=(const CoverPoint& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};
struct CoverSlot {
    void* owner;
    unsigned short slot;
    unsigned flags, handle, generation;
    CoverPoint origin, end, normal, tangent;
};
struct CoverEdge {
    unsigned type, key;
    float span;
    CoverPoint direction;
};
struct CoverQuery {
    unsigned handle, flags;
    float settings[4], margin, sideDistance, endDistance, limit;
    unsigned char heightLimits[8];
    float parameters[3];
    CoverPoint origin;
    CoverPoint profile;
};
extern float fCombatCoverCrouchEdgeOffsetDistance_uValue_str, fCombatCoverEdgeOffsetDistance_uValue_str, fCombatCoverLedgeOffsetDistance_uValue_str, fCombatCoverLedgePartialHeightMult_uValue_str;
extern unsigned S29_CombatCoverUtilities, uioffset_CombatCoverUtilities_3, S28_CombatCoverUtilities, uioffset_CombatCoverUtilities_2;
extern float CombatCoverUtilities_CalculateLedgeCoverDistance(const CoverSlot*, float, const CoverPoint*, float);
extern float CombatCoverUtilities_CalculateCoverAttackOffset(const CoverSlot*, const CoverEdge*, CoverPoint*, float,
                           unsigned, float, float, const CoverPoint*);

static bool hasCoverSample(float encoded) {
    unsigned index;
    if (!(S29_CombatCoverUtilities & 1)) {
        S29_CombatCoverUtilities |= 1;
        uioffset_CombatCoverUtilities_3 = 0;
    }
    index = uioffset_CombatCoverUtilities_3;
    return (reinterpret_cast<const unsigned char*>(&encoded)[index] & 2) != 0;
}
static unsigned coverSide(float encoded) {
    if (!(S28_CombatCoverUtilities & 1)) {
        S28_CombatCoverUtilities |= 1;
        uioffset_CombatCoverUtilities_2 = 0;
    }
    return reinterpret_cast<const unsigned char*>(&encoded)[uioffset_CombatCoverUtilities_2] & 1;
}
// src: reasoned from the cover slot geometry, edge type and paired point outputs
float ComputeCoverSamplePoints(const CoverSlot* arCoverEdge, const CoverEdge* arCoverEdgeSegment, const CoverQuery* arSearchData,
                    float afCoverOffset, CoverPoint& arCoverLocation, CoverPoint& arAttackLocation) {
    arCoverLocation = arCoverEdge->origin + arCoverEdge->tangent * afCoverOffset;
    float margin = (arCoverEdgeSegment->type == 2 ? fCombatCoverCrouchEdgeOffsetDistance_uValue_str : fCombatCoverEdgeOffsetDistance_uValue_str) + arSearchData->margin;
    CoverPoint offset = arCoverEdge->normal * margin;
    arCoverLocation += offset;
    arAttackLocation = arCoverLocation;
    unsigned edgeType = arCoverEdgeSegment->type;
    float result = -FLT_MAX;
    if (edgeType == 1) {
        float distance = CombatCoverUtilities_CalculateLedgeCoverDistance(arCoverEdge, afCoverOffset, &arSearchData->profile,
                                       static_cast<float>(arSearchData->heightLimits[7]));
        if (!(distance >= margin + fCombatCoverLedgeOffsetDistance_uValue_str)) {
            arCoverLocation += arCoverEdge->normal * fCombatCoverLedgeOffsetDistance_uValue_str;
            result = afCoverOffset;
        } else if (!(fCombatCoverLedgePartialHeightMult_uValue_str * distance >= margin + fCombatCoverLedgeOffsetDistance_uValue_str)) {
            arCoverLocation += (arCoverEdge->normal * distance) * fCombatCoverLedgePartialHeightMult_uValue_str;
            arAttackLocation = arCoverLocation;
        } else {
            result = FLT_MAX;
        }
    } else if (hasCoverSample(afCoverOffset)) {
        float baseMargin = arSearchData->margin;
        float sideLimit = edgeType == 6 ? arSearchData->sideDistance : arSearchData->endDistance;
        unsigned side = coverSide(afCoverOffset);
        result = CombatCoverUtilities_CalculateCoverAttackOffset(arCoverEdge, arCoverEdgeSegment, &arCoverLocation, afCoverOffset, side,
                               sideLimit, baseMargin, &arSearchData->origin);
        arAttackLocation = (arCoverEdge->origin + arCoverEdge->tangent * result) + offset;
    }
    return result;
}
}   // namespace ns_CombatCoverUtilities_CalculateCoverLocations_CombatCoverEdge

// @f4 0x141010c20  game/ai/combat/CombatCoverUtilities.cpp:2249
namespace ns_CombatCoverUtilities_CheckThreatLOS {
extern float real_4a800000;

template <class T>
struct BSTArray
{
    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};


extern "C" bool CombatUtilities_CheckNavmeshLineOfSight(BSPathingLocation& arLocation, const NiPoint3& arTarget);

struct CombatCoverUtilities
{
    static bool CheckThreatLOS(BSPathingLocation& arCoverLocation, const BSTArray<NiPoint3>& arThreatArray);
};

// src: PC_PDB_2019 0x141010c20
bool CombatCoverUtilities::CheckThreatLOS(BSPathingLocation& arCoverLocation, const BSTArray<NiPoint3>& arThreatArray)
{
    unsigned int index = 0;
    bool result = false;
    if (arThreatArray.size > index)
    {
        float maxDistSq = real_4a800000;
        do
        {
            const NiPoint3& threat = arThreatArray.data[index];
            float dx = threat.x - arCoverLocation.Location.x;
            float dy = threat.y - arCoverLocation.Location.y;
            float dz = threat.z - arCoverLocation.Location.z;
            dx = dx * dx;
            dy = dy * dy;
            dz = dz * dz;
            float distSq = dy + dx + dz;
            if (!(distSq >= maxDistSq) && CombatUtilities_CheckNavmeshLineOfSight(arCoverLocation, threat))
            {
                result = true;
                break;
            }
            ++index;
        } while (index < arThreatArray.size);
    }
    return result;
}
}   // namespace ns_CombatCoverUtilities_CheckThreatLOS

// @f4 0x1410110b0  game/ai/combat/CombatCoverUtilities.cpp:2712
namespace ns_CombatCoverActorUtilities_CalculateActorCoverRadius {
extern const float real_3f000000;

struct Actor {
    float Actor_GetWidth();
    float Actor_GetForwardLength();
    float CombatCoverActorUtilities_CalculateActorCoverRadius();
};

// The larger of the base value and the scaled secondary value.
float Actor::CombatCoverActorUtilities_CalculateActorCoverRadius() {
    float base = Actor_GetForwardLength();
    float scaled = Actor_GetWidth() * real_3f000000;
    return scaled > base ? scaled : base;
}
}   // namespace ns_CombatCoverActorUtilities_CalculateActorCoverRadius

// @f4 0x1410110f0  game/ai/combat/CombatCoverUtilities.cpp:2720
namespace ns_CombatCoverActorUtilities_IsActorUsingCover {
struct Actor;
struct CombatController;

struct Actor
{
	char pad00[0x328];
	CombatController* pCombatController;
};

struct CombatController
{
	char pad00[0x58];
	unsigned __int64 pCombatBlackboard;
};

extern char CombatCurrentCoverLocationKey[];
unsigned char CombatBlackboard_HasData_NiPointer_CombatCoverLocation(unsigned __int64, void*);

unsigned char CombatCoverActorUtilities_IsActorUsingCover(const Actor& arActor)
{
	CombatController* p3282 = arActor.pCombatController;
	if (p3282)
	{
	unsigned char combatCoverLocation = CombatBlackboard_HasData_NiPointer_CombatCoverLocation(p3282->pCombatBlackboard, CombatCurrentCoverLocationKey);
	unsigned __int64 v1 = combatCoverLocation;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_CombatCoverActorUtilities_IsActorUsingCover

// @f4 0x141011130  game/ai/combat/CombatCoverUtilities.cpp:2728
namespace ns_CombatCoverActorUtilities_GetCoverType {
void* CombatCoverActorUtilities_GetCoverLocation(void);
void CombatCoverLocation_QCoverType(void*);

void CombatCoverActorUtilities_GetCoverType(void)
{
    void* result = CombatCoverActorUtilities_GetCoverLocation();
    if (result != 0)
    {
        CombatCoverLocation_QCoverType(result);
    }
}
}   // namespace ns_CombatCoverActorUtilities_GetCoverType

// @f4 0x1410114e0  game/ai/combat/CombatCoverUtilities.cpp:2785
namespace ns_CombatCoverActorUtilities_CheckCoverSafe {
enum ACTOR_STANCE : int {};
enum COVER_TYPE : int {};

class ActorStance {
public:
    ActorStance(unsigned char aucStance, unsigned char aucStanceModifier, bool abMirrored)
        : ucStance(aucStance), ucStanceModifier(aucStanceModifier), bMirrored(abMirrored) {}

    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;
};

class Actor {
public:
    ActorStance GetFullStance() const;
    bool CanSneak() const;
    float GetSneakHeight(bool abIgnoreSneakState) const;
    float GetHeight() const;
};

template <class T>
class CombatFlagsT {
public:
    bool IsFlagSet(unsigned int auiBit) const { return ((static_cast<unsigned int>(Flags) >> auiBit) & 1) != 0; }

    T Flags;
};

class CombatCoverData {
public:
    COVER_TYPE eCoverType;
    unsigned char ucMinCoverHeight;
    unsigned char ucMaxCoverHeight;
    CombatFlagsT<short> Flags;
};

class CombatCoverEdgeSegment : public CombatCoverData {
public:
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};


class CombatObject {
public:
    virtual ~CombatObject();
    unsigned int uiRefCount;
};

class CombatCoverLocation : public CombatObject {
public:
    CombatCoverEdge CoverEdge;
    CombatCoverEdgeSegment CoverEdgeSegment;
    NiPoint3 CoverLocation;
    NiPoint3 AttackLocation;
    NiPoint3 ThreatLocation;
    unsigned int hActor;
    ACTOR_STANCE eActorStance;
    CombatFlagsT<int> Flags;
    float fCoverOffset;
    float fAttackOffset;
    unsigned char ucMinHeight;
    unsigned char ucMaxHeight;

    const NiPoint3& QStanceLocation() const
    {
        switch (eActorStance) {
        case 2:
        case 3:
        case 4:
        case 5:
            return AttackLocation;
        default:
            return CoverLocation;
        }
    }
};

class CombatCoverUtilities {
public:
    static bool CheckCover(const CombatCoverEdge& arEdge, const CombatCoverEdgeSegment& arSegment, const NiPoint3& arLocation,
        unsigned int auiSide, const NiPoint3& arThreatLocation);
    static bool CheckCoverAngle(const CombatCoverEdge& arEdge, const NiPoint3& arLocation, const NiPoint3& arThreatLocation,
        bool abStanding, unsigned int auiSide, float afAngle);
    static bool CheckLedgeCover(const CombatCoverEdge& arEdge, const NiPoint3& arLocation, const NiPoint3& arThreatLocation,
        float afHeight);
};

extern const float DEG_1_CombatCoverUtilities;  // DEG_1
extern const float fCombatCoverCheckCoverPartialNarrowCoverAngleOffset_uValue_str;
extern const float fCombatCoverCheckCoverAngleOffset_uValue_str;
extern const float fCombatCoverLedgePartialCheckHeightMult_uValue_str;
extern const float real_3f800000;

namespace CombatCoverActorUtilities {

bool CheckCoverSafe(const Actor* apActor, const CombatCoverLocation* apCoverLocation, const NiPoint3& arThreatLocation);

// src: PC_PDB_2019 0x1410114e0
bool CheckCoverSafe(const Actor* apActor, const CombatCoverLocation* apCoverLocation, const NiPoint3& arThreatLocation)
{
    bool bSafe = true;
    ActorStance coverStance = apCoverLocation->Flags.IsFlagSet(13)
        ? apActor->GetFullStance()
        : ActorStance((unsigned char)apCoverLocation->eActorStance, 1, apCoverLocation->Flags.IsFlagSet(3));

    if ((!apCoverLocation->Flags.IsFlagSet(10) || !apCoverLocation->CoverEdgeSegment.Flags.IsFlagSet(2))
        && !CombatCoverUtilities::CheckCover(apCoverLocation->CoverEdge, apCoverLocation->CoverEdgeSegment,
               apCoverLocation->QStanceLocation(), !coverStance.bMirrored, arThreatLocation)) {
        bSafe = false;
    } else if (apCoverLocation->CoverEdgeSegment.Flags.IsFlagSet(2)
        && !CombatCoverUtilities::CheckCoverAngle(apCoverLocation->CoverEdge, apCoverLocation->AttackLocation,
               arThreatLocation, coverStance.ucStance >= 4, !coverStance.bMirrored,
               (apCoverLocation->Flags.IsFlagSet(10) ? fCombatCoverCheckCoverPartialNarrowCoverAngleOffset_uValue_str : fCombatCoverCheckCoverAngleOffset_uValue_str) * DEG_1_CombatCoverUtilities)) {
        bSafe = false;
    } else if (apCoverLocation->Flags.IsFlagSet(1)) {
        const float height = apActor->CanSneak() ? apActor->GetSneakHeight(false) : apActor->GetHeight();
        const unsigned int uiFlags = apCoverLocation->Flags.Flags;
        const float ledgeHeight = (((uiFlags >> 10) & 1) ? fCombatCoverLedgePartialCheckHeightMult_uValue_str : real_3f800000) * height;
        if (!CombatCoverUtilities::CheckLedgeCover(apCoverLocation->CoverEdge, apCoverLocation->QStanceLocation(),
                arThreatLocation, ledgeHeight) != ((unsigned char)(uiFlags >> 10) & 1))
            bSafe = false;
    }
    return bSafe;
}

}
}   // namespace ns_CombatCoverActorUtilities_CheckCoverSafe

// @f4 0x141011920  game/ai/combat/CombatCoverUtilities.cpp:2835
namespace ns_CombatCoverActorUtilities_StartAttackFromCover {
class TESFileArray;
class TESBoundObject;
class BGSInventoryList;
class MovementControllerNPC;
struct Actor {
    void* unk000;
    TESFileArray* SourceFiles;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    TESObjectCELL* pParentCell;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    TESBoundObject* data_pObjectReference;
    void* unk0e8;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    void* unk108;
    void* unk110;
    void* pPostUpdateDispelList;
    void* unk120;
    void* unk128;
    uint32_t unk130;
    uint32_t flags134;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* mLock;
    void* pSinksA_pBuffer;
    void* unk288;
    void* unk290;
    void* pPendingRegistersA_pBuffer;
    void* unk2a0;
    void* unk2a8;
    void* pPendingUnregistersA_pBuffer;
    void* unk2b8;
    void* unk2c0;
    void* unk2c8;
    void* unk2d0;
    void* unk2d8;
    void* unk2e0;
    void* unk2e8;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    MovementControllerNPC* spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    void* AVStorage_BaseValuesA_pBuffer;
    void* unk340;
    void* unk348;
    void* AVStorage_ModifiersA_pBuffer;
    void* unk358;
    void* unk360;
    void* AVStorage_AVLock;
    BGSDialogueBranch* pExclusiveBranch;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3a0;
    void* unk3a8;
    void* unk3b0;
    void* AddedSpellsA_ExtendedBuffer_Core_Buffer;
    void* unk3c0;
    void* unk3c8;
    void* unk3d0;
    void* unk3d8;
    void* unk3e0;
    void* unk3e8;
    void* unk3f0;
    void* unk3f8;
    void* unk400;
    CastPowerItem* pCastPowerItems;
    TESForm* pSelectedPower;
    TESRace* pRace;
    Perks* pPerks;
    BipedAnim* spBiped;
    void* unk430;
    uint32_t PerkArrayLock_uiLock;
    uint32_t uiFlags;
};

bool CombatAnimation_Execute_Actor(Actor* self, uint32_t id, uint32_t value) throw();

bool CombatCoverActorUtilities_StartAttackFromCover(Actor* self)
{
    uint32_t flags = self->flags134;
    if (((flags >> 11) & 7) - 2 <= 3) {
        if ((((flags >> 14) & 0xf) - 6 & 0xfffffffd) != 0) {
            float zero = 0.0f;
            if (!CombatAnimation_Execute_Actor(self, CombatAnimation::ENTER_IRONSIGHTS, *(uint32_t*)&zero))
                return false;
        }
        self->uiFlags &= 0xffefffff;
    }
    return true;
}
}   // namespace ns_CombatCoverActorUtilities_StartAttackFromCover

// @f4 0x141011990  game/ai/combat/CombatCoverUtilities.cpp:2851
namespace ns_CombatCoverActorUtilities_StopAttackFromCover {
extern uint32_t BGSEquipIndex_INVALID;

struct Actor
{
    char pad000[0x134];
    volatile uint32_t flags134;
    char pad138[0x43c - 0x138];
    volatile uint32_t flags43c;
};

void Actor_StopAttack(Actor* self, uint32_t v) throw();
void CombatAnimation_Execute_Actor(Actor* self, uint32_t id, uint32_t v) throw();

void CombatCoverActorUtilities_StopAttackFromCover(Actor* self)
{
    if (((self->flags134 >> 11) & 7) - 2 <= 3)
    {
        self->flags43c |= 0x100000;
        if ((((self->flags134 >> 14) & 0xf) - 6 & 0xfffffffd) == 0)
        {
            Actor_StopAttack(self, BGSEquipIndex_INVALID);
            union { float f; uint32_t u; } zero;
            zero.f = 0.0f;
            CombatAnimation_Execute_Actor(self, CombatAnimation::EXIT_IRONSIGHTS, zero.u);
        }
    }
}
}   // namespace ns_CombatCoverActorUtilities_StopAttackFromCover

// @f4 0x141011a10  game/ai/combat/CombatCoverUtilities.cpp:2870
namespace ns_CombatCoverActorUtilities_DodgeBehindCover {
extern uint32_t BGSEquipIndex_INVALID;

// A float passed in an integer register (a one-member struct).
struct CombatCoverActorUtilities_DodgeBehindCover_Value
{
    float value;
};

// A flag word set through its own member.
struct CombatCoverActorUtilities_DodgeBehindCover_Flags
{
    uint32_t bits;
    void Set(uint32_t flag) { bits |= flag; }
};

// Reasoned: an actor whose state bits at 0x134 gate the update.
struct Actor
{
    void Actor_StopAttack(uint32_t value);
    bool CombatAnimation_Execute_Actor(int32_t id, CombatCoverActorUtilities_DodgeBehindCover_Value value);
    bool CombatCoverActorUtilities_DodgeBehindCover();

    uint8_t  unk000[0x134];
    uint32_t unk134Low : 11;  // 0x134
    uint32_t state     : 3;   // bits 11-13
    uint32_t mode      : 4;   // bits 14-17
    uint32_t unk134High : 14;
    uint8_t  unk138[0x304];
    CombatCoverActorUtilities_DodgeBehindCover_Flags flags43C; // 0x43c
};

bool Actor::CombatCoverActorUtilities_DodgeBehindCover()
{
    if (state - 2u <= 3)
    {
        flags43C.Set(0x100000);
        if (mode == 6 || mode == 8)
        {
            Actor_StopAttack(BGSEquipIndex_INVALID);
            CombatCoverActorUtilities_DodgeBehindCover_Value zero = { 0.0f };
            return CombatAnimation_Execute_Actor(CombatAnimation::DODGE, zero);
        }
    }
    return false;
}
}   // namespace ns_CombatCoverActorUtilities_DodgeBehindCover

// @f4 0x141011a90  game/ai/combat/CombatCoverUtilities.cpp:2893
namespace ns_CombatCoverActorUtilities_SetCoverAimAngles {


// The offsets the aim update reads.
struct CombatCoverLocation {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t CoverEdge_hEdge_pNavMeshInfo;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t CoverEdgeSegment_eCoverType;
    uint16_t unk6c;
    int16_t CoverEdgeSegment_Flags;
    uint64_t CoverEdgeSegment_fOffsetArray;
    float offsets[2];
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    float fCoverOffset;
    float fAttackOffset;

    bool UsesOffsets() const { return (static_cast<uint32_t>(CoverEdgeSegment_Flags) >> 2) & 1; }
};

struct Actor {
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t pParentCell;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t data_pObjectReference;
    uint64_t unke8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    uint64_t unk128;
    uint32_t unk130;
    uint32_t unk134Low : 11;
    uint32_t aimMode : 3;
    uint32_t unk134High : 18;

    ActorStance GetFullStance();
    BGSEquipIndex GetRangedWeaponEquipIndex();
    void CombatCoverActorUtilities_SetCoverAimAngles(CombatCoverLocation* data);
};

float Actor_GetRadius(Actor* actor);
float Actor_GetFireLocationHorizontalOffset(Actor* actor, BGSEquipIndex handle, const ActorStance* state);
float CombatAIFormulas_Interpolate_4(float value, float inMin, float inMid, float inMax, float outMin, float outMid, float outMax);
void Actor_SetMaximumAimHeadingAngles(Actor* actor, float first, float second);

// Pushes the actor's aim angles to its animation graph: fixed values in modes 2 and 3, and in modes 4 and 5 the
// aim offset remapped into the graph's range (the two angles swap places when the graph reports the aim flipped).
void Actor::CombatCoverActorUtilities_SetCoverAimAngles(CombatCoverLocation* apCoverLocation)
{
    uint32_t mode = aimMode;
    if (mode < 2 || mode > 5) {
        return;
    }
    if (mode >= 4) {
        ActorStance state = GetFullStance();
        float limit = Actor_GetRadius(this);
        float offset;
        if (apCoverLocation->UsesOffsets()) {
            offset = apCoverLocation->offsets[state.bMirrored ? 0 : 1];
            offset -= Actor_GetFireLocationHorizontalOffset(this, GetRangedWeaponEquipIndex(), &state);
        } else {
            offset = apCoverLocation->fCoverOffset;
        }
        float delta;
        if (state.bMirrored) {
            delta = offset - apCoverLocation->fAttackOffset;
        } else {
            delta = apCoverLocation->fAttackOffset - offset;
        }
        float angle = CombatAIFormulas_Interpolate_4(delta, -limit, 0.0f, limit, -30.0f, 10.0f, 30.0f);
        Actor_SetMaximumAimHeadingAngles(this, state.bMirrored ? 60.0f : angle, state.bMirrored ? angle : 60.0f);
    } else {
        Actor_SetMaximumAimHeadingAngles(this, 65.0f, 65.0f);
    }
}
}   // namespace ns_CombatCoverActorUtilities_SetCoverAimAngles

// @f4 0x141011ed0  game/ai/combat/CombatCoverUtilities.cpp:2968
namespace ns_CombatCoverActorUtilities_StartMantleAnimation {
class Actor;
enum ACTOR_STANCE { kStance_Normal = 0 };

namespace ActionInput
{
	struct Data
	{
		Data() { bytes[0] = bytes[1] = bytes[2] = bytes[3] = 0; }
		uint8_t bytes[4];
	};
}

class CombatAnimation
{
public:
	enum ANIM { kMantle = 0x1C };
	static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data akData);
};

class CombatCoverLocation
{
public:
	float GetCoverWorldHeight() const;
};

class IAnimationGraphManagerHolder
{
public:
	bool SetGraphVariable(const BSFixedString& arName, float afValue);
};

class AIProcess
{
public:
	bool CombatController_ChangeStance(uint32_t auiFlag);
};

extern const BSFixedString FixedStrings_strMantleHeight;  // mantle height graph variable
extern const BSFixedString FixedStrings_strMantleDistance;  // second mantle graph variable

class Actor
{
public:
	void SetStance(ACTOR_STANCE aeStance);

	uint8_t unk000[0x48];
	IAnimationGraphManagerHolder animGraphHolder;  // 48
	uint8_t unk49[0x8F];
	float fLocationZ;                              // D8
	uint8_t unkDC[0x24C];
	AIProcess* currentProcess;                     // 328
};

namespace CombatCoverActorUtilities
{
	bool StartMantleAnimation(Actor& arActor, const CombatCoverLocation* apCoverLocation);

	// src: PC_PDB_2019 0x141011ed0
	bool StartMantleAnimation(Actor& arActor, const CombatCoverLocation* apCoverLocation)
	{
		if (!arActor.currentProcess)
			return false;
		ActionInput::Data kData;
		if (CombatAnimation::Execute(&arActor, CombatAnimation::kMantle, kData)) {
			const float fHeight = apCoverLocation ? apCoverLocation->GetCoverWorldHeight() - arActor.fLocationZ : 0.0f;
			arActor.animGraphHolder.SetGraphVariable(FixedStrings_strMantleHeight, fHeight);
			arActor.animGraphHolder.SetGraphVariable(FixedStrings_strMantleDistance, 0.0f);
			if (arActor.currentProcess->CombatController_ChangeStance(COMBAT_STANCE_NORMAL))
				arActor.SetStance(kStance_Normal);
			return true;
		}
		return false;
	}
}
}   // namespace ns_CombatCoverActorUtilities_StartMantleAnimation

// @f4 0x141011f90  game/ai/combat/CombatCoverUtilities.cpp:2988
namespace ns_CombatCoverActorUtilities_SetupMantleAnimationData {
struct Actor;

struct Member48_Object
{
	char data[0x8];
};

struct Actor
{
	char pad00[0x48];
	Member48_Object k48;
};

extern char FixedStrings_strMantleHeight[];
extern char FixedStrings_strMantleDistance[];
void IAnimationGraphManagerHolder_SetGraphVariable_float(void*, void*, float);

void CombatCoverActorUtilities_SetupMantleAnimationData(Actor& arActor, float afHeight, float afDistance)
{
	IAnimationGraphManagerHolder_SetGraphVariable_float(&arActor.k48, FixedStrings_strMantleHeight, afHeight);
	IAnimationGraphManagerHolder_SetGraphVariable_float(&arActor.k48, FixedStrings_strMantleDistance, afDistance);
}
}   // namespace ns_CombatCoverActorUtilities_SetupMantleAnimationData

// @f4 0x141011fe0  game/ai/combat/CombatCoverUtilities.cpp:3001
namespace ns_CombatPathingGoalPolicyFindCover_IsGoal {
class NiPoint3 {
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    float x, y, z;

    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator*(float scale) const {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
};

struct BSFastNavmeshTriangleHandle {
    BSNavmesh* navmesh;
    uint16_t triangleIndex;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriangleHandle {
public:
    enum TYPE : uint8_t { kTriangle, kCoverEdges, kCoverLocation };

    NiPoint3 position;
    unsigned char searchData[0xa];
    TYPE type;
};

template <class T, unsigned int Capacity> class BSTSmallArray;
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CoverSearchNode;

class CombatNavmeshSearch {
public:
    virtual ~CombatNavmeshSearch();
    virtual bool GetNodeConnections(const CoverSearchNode*, BSTSmallArray<CoverSearchNode*, 3>&);
    virtual bool IsGoalNode(const CoverSearchNode*);
    virtual CoverSearchNode* AddStartNode(const BSFastNavmeshTriLocation&, float);
    virtual void AddStartNodes();
    virtual CoverSearchNode* AddNode(const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&, CoverSearchNode*, float);
    virtual CoverSearchNode* AddGoalNode(CoverSearchNode&, const NiPoint3&, uint16_t);

    unsigned char searchData[0x110];
    CoverSearchNode* currentNode;
};

class CombatCoverEdge {
public:
    NiPoint3 GetPosition(float distance) const { return start + direction * distance; }

    unsigned char edgeData[0x18];
    NiPoint3 start;
    NiPoint3 end;
    unsigned char navmeshData[0xc];
    NiPoint3 direction;
    unsigned char coverData[0x10];
};

class CombatCoverEdgeLocation {
public:
    uint16_t edgeIndex;
    uint16_t segmentIndex;
    float distance;
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* GetData() const { return static_cast<const T*>(this->data); }
};

class CombatCoverEdgeSegmentArray : public BSTArray<unsigned char> {};
class CombatCoverSearch {
public:
    const CombatCoverEdge* GetCoverEdges() const { return coverEdges.GetData(); }
    const CombatCoverEdgeLocation* GetCoverEdgeLocations() const { return coverLocations.GetData(); }

    unsigned char searchData[0x88];
    BSTArray<CombatCoverEdge> coverEdges;
    CombatCoverEdgeSegmentArray coverSegments;
    BSTArray<CombatCoverEdgeLocation> coverLocations;
};

class CombatCoverUtilities {
public:
    static bool CheckCover(const CombatNavmeshSearchNode&, CombatCoverSearch*);
    static bool CheckCoverEdges(const CombatNavmeshSearchNode&, CombatCoverSearch*);
    static bool CheckCoverLocation(const CombatNavmeshSearchNode&, CombatCoverSearch*);
};

class CombatPathingGoalPolicy {
public:
    enum RESULT { kNotGoal, kGoal, kPartialGoal, kRequeue, kAddedGoals };
};

class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    RESULT IsGoal(const CombatNavmeshSearchNode& node) const;
private:
    CombatNavmeshSearch* navmeshSearch;
    CombatCoverSearch* coverSearch;
};

// src: PC_PDB_2019 0x141011fe0
CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyFindCover::IsGoal(const CombatNavmeshSearchNode& arNode) const {
    RESULT result = kNotGoal;
    switch (arNode.type) {
    case CombatNavmeshSearchNode::kTriangle:
        result = CombatCoverUtilities::CheckCover(arNode, coverSearch) ? kRequeue : kNotGoal;
        break;
    case CombatNavmeshSearchNode::kCoverEdges: {
        const unsigned int previousCount = coverSearch->coverLocations.size;
        if (CombatCoverUtilities::CheckCoverEdges(arNode, coverSearch)) {
            for (unsigned int locationIndex = previousCount; locationIndex < coverSearch->coverLocations.size; ++locationIndex) {
                CombatNavmeshSearch& navSearch = *navmeshSearch;
                const CombatCoverEdgeLocation* location = coverSearch->GetCoverEdgeLocations() + locationIndex;
                const uint16_t edgeIndex = location->edgeIndex;
                const float distance = location->distance;
                const NiPoint3 position = coverSearch->GetCoverEdges()[edgeIndex].GetPosition(distance);
                navSearch.AddGoalNode(*navSearch.currentNode, position, static_cast<uint16_t>(locationIndex));
            }
            result = kAddedGoals;
        }
        break;
    }
    case CombatNavmeshSearchNode::kCoverLocation:
        result = CombatCoverUtilities::CheckCoverLocation(arNode, coverSearch) ? kGoal : kNotGoal;
        break;
    }
    return result;
}
}   // namespace ns_CombatPathingGoalPolicyFindCover_IsGoal

// @f4 0x141012140  game/ai/combat/CombatCoverUtilities.cpp:3036
namespace ns_CombatPathingGoalPolicyFindCover_GetGoalHeuristic {
extern SettingT<GameSettingCollection> fCombatCoverGoalHeuristicOutsideRangeMult;
extern SettingT<GameSettingCollection> fCombatCoverGoalHeuristicOutsideRangePenalty;
extern SettingT<GameSettingCollection> fCombatCoverGoalHeuristicCoverRankMult;


template <class Node, class Link>
struct AStarNode
{
    float fCost;
    float fHeuristic;
};

class CombatCoverSearch
{
public:
    uint64_t SearchStateData[23];
    BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator> CoverEdgeLocationArray;

    unsigned int CalculateCoverRank(const CombatCoverEdgeLocation& arLocation) const;
};

class CombatNavmeshSearch
{
public:
    uint64_t NavmeshSearchData[35];
    AStarNode<CombatNavmeshSearchNode, void>* pLastSearchedNode;
};

class CombatPathingGoalPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};


class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    NiPointer<CombatCoverSearch> spCoverSearch;

    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode& arNode) const;
};

// src: PC_PDB_2019 0x141012140
float CombatPathingGoalPolicyFindCover::GetGoalHeuristic(const CombatNavmeshSearchNode& arNode) const
{
    float fResult = 0.0f;
    switch (arNode.ucGoalIndex + 1)
    {
    case 1:
        fResult = pSearch->pLastSearchedNode->fHeuristic;
        break;
    case 2:
    {
        fResult = GetHeuristic(arNode);
        if (fResult > 0.0f)
        {
            fResult = fResult * fCombatCoverGoalHeuristicOutsideRangeMult.uValue.f +
                fCombatCoverGoalHeuristicOutsideRangePenalty.uValue.f;
        }
        const CombatCoverEdgeLocation* pLocations =
            static_cast<const CombatCoverEdgeLocation*>(spCoverSearch->CoverEdgeLocationArray.data);
        unsigned int uiRank = spCoverSearch->CalculateCoverRank(*(pLocations + arNode.usUserData));
        fResult += static_cast<float>(6 - uiRank) * fCombatCoverGoalHeuristicCoverRankMult.uValue.f;
        break;
    }
    }
    return fResult;
}
}   // namespace ns_CombatPathingGoalPolicyFindCover_GetGoalHeuristic

// @f4 0x1410122a0  game/ai/combat/CombatCoverUtilities.cpp:3068
namespace ns_CombatPathingGoalPolicyFindCover_SaveGame {
class CombatCoverSearch;
struct CombatPathingGoalPolicyFindCover {
    char m_pad_0[0x8];
    CombatCoverSearch* spCoverSearch;
    void SaveGame(unsigned __int64 a);
};

extern "C" void CombatObjectT_Save_CombatObject(unsigned __int64, void*);
void CombatPathingGoalPolicyFindCover::SaveGame(unsigned __int64 apSaveGameBuffer) { CombatObjectT_Save_CombatObject(apSaveGameBuffer, spCoverSearch); }
}   // namespace ns_CombatPathingGoalPolicyFindCover_SaveGame

// @f4 0x1410122c0  game/ai/combat/CombatCoverUtilities.cpp:3077
namespace ns_CombatPathingGoalPolicyFindCover_LoadGame {
class BGSLoadGameBuffer;
struct CombatCoverSearch
{
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct CombatPathingGoalPolicyFindCover
{
    uint64_t pSearch;
    CombatCoverSearch* spCoverSearch;
    void LoadGame(BGSLoadGameBuffer* source);
};

CombatCoverSearch* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* source);

void CombatPathingGoalPolicyFindCover::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatCoverSearch* incoming = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CombatCoverSearch* previous = spCoverSearch;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->m_uiRefCount);

        spCoverSearch = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->m_uiRefCount) == 0)
            previous->DeleteThis();
    }
}
}   // namespace ns_CombatPathingGoalPolicyFindCover_LoadGame

// @f4 0x141012350  game/ai/combat/CombatCoverUtilities.cpp:3099
namespace ns_CombatEnterCoverPathController_ctor {
extern long NiRefObject_ms_uiObjects;
extern float fCombatCoverEnterDistance_uValue_str, fCombatCoverEnterTweenTime_uValue_str, fCombatCoverEnterSprintDistanceMin_uValue_str, fCombatCoverEnterSprintDistanceMax_uValue_str;

// src: RTTI
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) throw() : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    T* m_pObject;
};

class CombatObject : public NiRefObject {};
class CombatCoverLocation : public CombatObject {};
class CombatAimController : public NiRefObject {};
class CombatPathingTweener : public NiRefObject {};
class CombatPathController : public NiRefObject {
public:
    CombatPathController() {}
    virtual ~CombatPathController();
    NiPointer<NiRefObject> spUnk10;
};
// src: RTTI
class CombatEnterCoverPathController : public CombatPathController {
public:
    CombatEnterCoverPathController(CombatCoverLocation* apCoverLocation, float afEnterCoverDistance, float afEnterCoverTweenTime, float afCoverSprintDistanceMin, float afCoverSprintDistanceMax);
    virtual ~CombatEnterCoverPathController();

    NiPointer<CombatCoverLocation> spCoverLocation;     // 0x18
    NiPointer<CombatAimController> spDisableAimController;  // 0x20
    NiPointer<CombatPathingTweener> spTweener;          // 0x28
    float fEnterCoverDistance;      // 0x30
    float fEnterCoverTweenTime;     // 0x34
    float fCoverSprintDistanceMin;  // 0x38
    float fCoverSprintDistanceMax;  // 0x3c
};

// src: PC_PDB_2019 0x141012350
CombatEnterCoverPathController::CombatEnterCoverPathController(CombatCoverLocation* apCoverLocation, float afEnterCoverDistance, float afEnterCoverTweenTime, float afCoverSprintDistanceMin, float afCoverSprintDistanceMax)
    : spCoverLocation(apCoverLocation),
      fEnterCoverDistance(afEnterCoverDistance >= 0.0f ? afEnterCoverDistance : fCombatCoverEnterDistance_uValue_str),
      fEnterCoverTweenTime(afEnterCoverTweenTime >= 0.0f ? afEnterCoverTweenTime : fCombatCoverEnterTweenTime_uValue_str),
      fCoverSprintDistanceMin(afCoverSprintDistanceMin >= 0.0f ? afCoverSprintDistanceMin : fCombatCoverEnterSprintDistanceMin_uValue_str),
      fCoverSprintDistanceMax(afCoverSprintDistanceMax >= 0.0f ? afCoverSprintDistanceMax : fCombatCoverEnterSprintDistanceMax_uValue_str)
{
}
}   // namespace ns_CombatEnterCoverPathController_ctor

// @f4 0x141012400  game/ai/combat/CombatCoverUtilities.cpp:3109
namespace ns_CombatEnterCoverPathController_Start {
template <int A, int B> class BSUntypedPointerHandle { public: unsigned int h; };
class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class NiPoint3 { public: float x, y, z; NiPoint3() {} NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };


class TESObjectREFR
{
public:
    char pad[0x20];
    BSHandleRefObject RefObj;
    char pad2[0xd0 - 0x30];
    NiPoint3 Location;   // 0xd0
};
class Actor : public TESObjectREFR {};

template <class T> class NiPointer
{
public:
    T* p;
    char spare[8];
    NiPointer() : p(0) {}
    void Release() { if (p) p->RefObj.DecRefCount(); }
};

extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& h, NiPointer<Actor>& out);

class CombatCoverLocation
{
public:
    char pad[0x80];
    NiPoint3 Primary;     // 0x80
    NiPoint3 Secondary;   // 0x8c
    char pad2[0xa8 - 0x98];
    int eType;            // 0xa8
    __forceinline const NiPoint3& GetLocation() const
    {
        switch (eType) {
        case 2: case 3: case 4: case 5: return Secondary;
        default: return Primary;
        }
    }
};

class CombatPathController
{
public:
    char pad[0x13a];
    bool bFailed;   // 0x13a
};

class CombatPath
{
public:
    virtual void v0();
    char padBase[8];
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void v8();
    virtual void v9();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void v13();
    virtual void v14();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual CombatPathController* GetPathController();   // slot 17
    ActorHandle hActor;   // 0x10
};

extern "C" float CombatUtilities_CalculateDistanceSquared_NiPoint3(const TESObjectREFR* apRef, const NiPoint3& arPoint);
extern "C" float CombatPath_CalculateSpeed_Actor(Actor* apActor, int aeSpeed);
extern "C" bool CombatUtilities_CheckStraightPath(TESObjectREFR* apRef, const NiPoint3& arStart, NiPoint3& arEnd, float afSpeed, float afTolerance);
class CombatEnterCoverPathController;
extern "C" bool CombatEnterCoverPathController_EnterCoverLocation(CombatEnterCoverPathController* apSelf, Actor* apActor, CombatPath* apPath);
extern const float real_bf800000;

class CombatEnterCoverPathController
{
public:
    virtual void v0();
    char pad[0x10];
    CombatCoverLocation* spCoverLocation;   // 0x18
    char pad1[0x10];
    float fEnterCoverDistance;              // 0x30
    virtual void Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x141012400
void CombatEnterCoverPathController::Start(CombatPath* apPath)
{
    NiPointer<Actor> spactor;
    ActorHandle hActor = apPath->hActor;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hActor, spactor);
    Actor* pActor = spactor.p;
    if (pActor) {
        NiPoint3 coverLocation(spCoverLocation->GetLocation());
        bool bEntered = false;
        switch (spCoverLocation->eType) {
        case 2: case 3: case 4: case 5: {
            float fDistanceSq = CombatUtilities_CalculateDistanceSquared_NiPoint3(pActor, spCoverLocation->GetLocation());
            if (!(fDistanceSq >= fEnterCoverDistance * fEnterCoverDistance)) {
                if (CombatUtilities_CheckStraightPath(pActor, pActor->Location, coverLocation, CombatPath_CalculateSpeed_Actor(pActor, 5), real_bf800000)) {
                    CombatEnterCoverPathController_EnterCoverLocation(this, pActor, apPath);
                    bEntered = true;
                }
            }
            break;
        }
        default: break;
        }
        if (!bEntered)
            apPath->GetPathController()->bFailed = true;
        pActor->RefObj.DecRefCount();
    }
}

static_assert(sizeof(CombatCoverLocation) == 0xac, "size");
}   // namespace ns_CombatEnterCoverPathController_Start

// @f4 0x141012880  game/ai/combat/CombatCoverUtilities.cpp:3187
namespace ns_CombatEnterCoverPathController_Finish {
typedef uint64_t code_t(...);

uint64_t BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint64_t, uint64_t);
void CombatCoverActorUtilities_SetCoverAimAngles(int64_t, int64_t);
bool CombatEnterCoverPathController_EnterCoverLocation(int64_t a1,uint64_t a2,uint64_t a3);

void CombatEnterCoverPathController_Finish(int64_t self,int64_t apPath)
{
  uint32_t *pu2;
  int i3;
  int64_t l4;
  char c5;
  uint32_t h10 [2];
  uint64_t spactor [2];
  int64_t path = apPath;

  h10[0] = ((fields::CombatPath *)apPath)->hActor_iBits;
  spactor[0] = 0;
  BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange((uint64_t)(h10),(uint64_t)(spactor));
  l4 = spactor[0];
  if (0 != spactor[0]) {
    if ((((fields::CombatEnterCoverPathController *)self)->fEnterCoverDistance < 0.0 && ((fields::CombatEnterCoverPathController *)self)->fEnterCoverDistance != 0.0) || (c5 = CombatEnterCoverPathController_EnterCoverLocation(self,spactor[0],path), c5 != '\0')) {
      CombatCoverActorUtilities_SetCoverAimAngles(l4,*(uint64_t *)&((fields::CombatEnterCoverPathController *)self)->spCoverLocation_m_pObject);
      pu2 = (uint32_t *)(*(int64_t *)(0x18 + self) + 0xac);
      *pu2 = *pu2 | 0x2000;
    }
    int64_t *sub90 = (int64_t *)(l4 + 0x20);
    i3 = _InterlockedExchangeAdd((long *)(sub90 + 1), -1);
    if ((i3 - 1U & 0x3ff) == 0) {
      (**(code_t **)(*sub90 + 8))(sub90);
    }
    return;
  }
  return;
}
}   // namespace ns_CombatEnterCoverPathController_Finish

// @f4 0x1410129d0  game/ai/combat/CombatCoverUtilities.cpp:3248
namespace ns_CombatEnterCoverPathController_SetDisableAimController {
struct RefObject
{
    void* vtable;
    long refCount;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    RefObject* unk20;
};


extern "C" void CombatEnterCoverPathController_SetDisableAimController(RefObject* rcx, RefObject* apDisableAimController)
{
    RefObject* self = rcx;
    RefObject* other = apDisableAimController;

    RefObject* current_ptr = self->unk20;

    if (current_ptr == other)
    {
        return;
    }

    if (other != nullptr)
    {
        _InterlockedIncrement(&other->refCount);
    }

    self->unk20 = other;

    if (current_ptr != nullptr)
    {
        if (_InterlockedDecrement(&current_ptr->refCount) == 0)
        {
            void** vtable_ptr = (void**)current_ptr->vtable;
            void (*destructor)(void*) = (void (*)(void*))vtable_ptr[1];
            destructor(current_ptr);
        }
    }
}
}   // namespace ns_CombatEnterCoverPathController_SetDisableAimController

// @f4 0x141012a10  game/ai/combat/CombatCoverUtilities.cpp:3255
namespace ns_CombatEnterCoverPathController_SaveGame {
// The byte buffer the record is written into.  src: reasoned name
struct BGSSaveGameBuffer
{
    char pad0[8];
    char* Buffer;             // +0x08
    unsigned int iBufferSize; // +0x10
    unsigned int iBufferPosition;      // +0x14
};

// Grows the buffer to hold the requested position.  src: reasoned name
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* aBuffer, unsigned int aPosition);

// Writes one pointer through the buffer.  src: reasoned name
void CombatObjectT_Save_CombatObject(BGSSaveGameBuffer* aBuffer, const void* aValue);

// Writes the record's shared preamble.  src: reasoned name
void CombatPathController_SaveGame(void* aRecord, BGSSaveGameBuffer* aBuffer);

// Appends one float.  src: reasoned name
static __forceinline void AppendFloat(BGSSaveGameBuffer* aBuffer, float aValue)
{
    unsigned int position = aBuffer->iBufferPosition + 4;
    if (position > aBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(aBuffer, position);
    *(float*)(aBuffer->Buffer + aBuffer->iBufferPosition) = aValue;
    aBuffer->iBufferPosition = position;
}

// The record that is serialised: three pointers and four floats.
// src: reasoned name
class CombatCoverLocation;
class CombatAimController;
class CombatPathingTweener;
struct CombatEnterCoverPathController
{
    char pad0[0x18];
    const CombatCoverLocation* spCoverLocation;  // +0x18
    const CombatAimController* spDisableAimController;  // +0x20
    const CombatPathingTweener* spTweener;  // +0x28
    float fEnterCoverDistance;        // +0x30
    float fEnterCoverTweenTime;        // +0x34
    float fCoverSprintDistanceMin;        // +0x38
    float fCoverSprintDistanceMax;        // +0x3C
};

// Serialises the record into the buffer.  src: reasoned name
void CombatEnterCoverPathController_SaveGame(CombatEnterCoverPathController* aRecord, BGSSaveGameBuffer* apSaveGameBuffer)
{
    CombatPathController_SaveGame(aRecord, apSaveGameBuffer);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, aRecord->spCoverLocation);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, aRecord->spDisableAimController);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, aRecord->spTweener);
    AppendFloat(apSaveGameBuffer, aRecord->fEnterCoverDistance);
    AppendFloat(apSaveGameBuffer, aRecord->fEnterCoverTweenTime);
    AppendFloat(apSaveGameBuffer, aRecord->fCoverSprintDistanceMin);
    AppendFloat(apSaveGameBuffer, aRecord->fCoverSprintDistanceMax);
}
}   // namespace ns_CombatEnterCoverPathController_SaveGame

// @f4 0x141012b10  game/ai/combat/CombatCoverUtilities.cpp:3270
namespace ns_CombatEnterCoverPathController_LoadGame {
// addr: 0x141012b10
// src: reasoned from PC_PDB_2019 0x141012b10 (CombatEnterCoverPathController::LoadGame)


class BGSLoadGameBuffer {
public:
    // LoadDataEndian
    void BGSLoadGameBuffer_LoadDataEndian(void* pData, unsigned int uiSize, unsigned int uiCount);
};

class CombatObject : public NiRefObject {
public:
    // CombatObjectT::Load
    static CombatObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(BGSLoadGameBuffer* apLoadGameBuffer);
};
class CombatCoverLocation : public CombatObject {};
class CombatAimController : public CombatObject {};
class CombatPathingTweener : public CombatObject {};

class LocalCombatPathController {
public:
    // CombatPathController::LoadGame
    void CombatPathController_LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    virtual void Reserved();
    char reserved[16];
};

class CombatEnterCoverPathController : public LocalCombatPathController {
public:
    void CombatEnterCoverPathController_LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatAimController> spDisableAimController;
    NiPointer<CombatPathingTweener> spTweener;
    float fEnterCoverDistance;
    float fEnterCoverTweenTime;
    float fCoverSprintDistanceMin;
    float fCoverSprintDistanceMax;
};

void CombatEnterCoverPathController::CombatEnterCoverPathController_LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathController_LoadGame(apLoadGameBuffer);

    spCoverLocation = static_cast<CombatCoverLocation*>(CombatObject::CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));
    spDisableAimController = static_cast<CombatAimController*>(CombatObject::CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));
    spTweener = static_cast<CombatPathingTweener*>(CombatObject::CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));

    apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fEnterCoverDistance, 4, 4);
    apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fEnterCoverTweenTime, 4, 4);
    apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fCoverSprintDistanceMin, 4, 4);
    apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fCoverSprintDistanceMax, 4, 4);
}
}   // namespace ns_CombatEnterCoverPathController_LoadGame

// @f4 0x141012c20  game/ai/combat/CombatCoverUtilities.cpp:153
extern uint32_t CombatEnterCoverPathController_GetClassType_local_static_guard, CombatEnterCoverPathController_GetClassType_uiclassType;
extern const char str_CombatEnterCoverPathController[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatEnterCoverPathController; caches the registered type ID.
uint32_t CombatEnterCoverPathController_GetObjectType() {
    if (!(CombatEnterCoverPathController_GetClassType_local_static_guard & 1)) {
        CombatEnterCoverPathController_GetClassType_local_static_guard |= 1;
        return CombatEnterCoverPathController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatEnterCoverPathController);
    }
    return CombatEnterCoverPathController_GetClassType_uiclassType;
}

// @f4 0x141012de0  game/ai/combat/CombatCoverUtilities.cpp:3290
namespace ns_CombatMantlePathController_ctor {
extern long NiRefObject_ms_uiObjects;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0)
    {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    long m_uiRefCount;
};

class CombatObject : public NiRefObject
{
public:
    virtual ~CombatObject();
};

class CombatCoverLocation : public CombatObject
{
public:
    virtual ~CombatCoverLocation();
};

class CombatPathController : public NiRefObject
{
public:
    CombatPathController() : pController(0) {}
    virtual ~CombatPathController();

    CombatPathController* pController;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct bhkCollisionQueryResultHandle
{
    void* pHandle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* m_pObject;
};

class CombatMantlePathController : public CombatPathController
{
public:
    CombatMantlePathController(CombatCoverLocation* apCoverLocation);
    virtual ~CombatMantlePathController();

    BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator> CollisionQueryArray;
    NiPointer<CombatCoverLocation> spCoverLocation;
};

// src: PC_PDB_2019 0x141012de0
CombatMantlePathController::CombatMantlePathController(CombatCoverLocation* apCoverLocation)
    : spCoverLocation(apCoverLocation)
{
}
}   // namespace ns_CombatMantlePathController_ctor

// @f4 0x1410135e0  game/ai/combat/CombatCoverUtilities.cpp:3384
namespace ns_CombatMantlePathController_GetObjectType {
class CombatMantlePathController {
public:
    uint32_t GetTypeId() const;
};

extern uint32_t CombatMantlePathController_GetClassType_uiclassType;
extern uint32_t CombatMantlePathController_GetClassType_local_static_guard;

uint32_t CombatObjectBase_GenerateClassType(const char* name);

// src: string "CombatMantlePathController" used to register the controller type.
uint32_t CombatMantlePathController::GetTypeId() const
{
    const uint32_t flags = CombatMantlePathController_GetClassType_local_static_guard;
    if ((flags & 1) == 0) {
        CombatMantlePathController_GetClassType_local_static_guard = flags | 1;
        const uint32_t typeId = CombatObjectBase_GenerateClassType("CombatMantlePathController");
        CombatMantlePathController_GetClassType_uiclassType = typeId;
        return typeId;
    }
    return CombatMantlePathController_GetClassType_uiclassType;
}
}   // namespace ns_CombatMantlePathController_GetObjectType

// @f4 0x141013620  game/ai/combat/CombatCoverUtilities.cpp:3510
namespace ns_CombatCoverSearchDebugData_SaveGame {


// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;        // 08
};


// src: symbol map (CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const;
    static void Save(SaveBuffer* apSaveGameBuffer, T* apObject);
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;

// src: symbol map (NiPointer<T>)
template <class T>
struct NiPointer
{
    T* m_pObject;
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

class CombatCoverSearch : public CombatObjectSaved
{
};

class CombatPathingDebugData : public CombatObjectSaved
{
};

class CombatPathingSearchArea : public CombatObjectSaved
{
};

// src: PC_PDB_2019 (CombatCoverSearchDebugData)
class CombatCoverSearchDebugData : public CombatObjectSaved
{
public:
    // src: PC_PDB_2019 (CombatCoverSearchDebugData::EdgeData)
    struct EdgeData
    {
        // src: reasoned name (the edge end points, saved as one block of floats)
        struct Segment
        {
            float values[6];
        };

        enum RESULT
        {
        };

        Segment Edge;           // 00 src: reasoned name
        float fScore;           // 18 src: reasoned name
        uint32_t uiFlags;       // 1c src: reasoned name
        RESULT eResult;         // 20 src: reasoned name
    };

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    NiPointer<CombatCoverSearch> spCoverSearch;             // 10
    NiPointer<CombatPathingDebugData> spPathingDebugData;   // 18
    NiPointer<CombatPathingSearchArea> spSearchArea;        // 20
    BSTArray<EdgeData> ResultArray;                         // 28
    NiPoint3 ThreatLocation;                                // 40
    NiPoint3 ThreatAimLocation;                             // 4c
};

// src: PC_PDB_2019 0x141013620
void CombatCoverSearchDebugData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectSaved::SaveGame(apSaveGameBuffer);
    CombatObjectSaved::Save(apSaveGameBuffer, spCoverSearch.m_pObject);
    CombatObjectSaved::Save(apSaveGameBuffer, spPathingDebugData.m_pObject);
    CombatObjectSaved::Save(apSaveGameBuffer, spSearchArea.m_pObject);
    const BSTArray<EdgeData>* results = &ResultArray;
    const uint32_t count = results ? ResultArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i) {
        const EdgeData& data = (*results)[i];
        apSaveGameBuffer->SaveDataEndian(&data.Edge, sizeof(data.Edge), sizeof(float), 0);
        apSaveGameBuffer->Write(data.fScore);
        apSaveGameBuffer->Write(data.uiFlags);
        apSaveGameBuffer->SaveDataEndian(&data.eResult, 4, 4, 0);
    }
    apSaveGameBuffer->Write(ThreatLocation);
    apSaveGameBuffer->Write(ThreatAimLocation);
}
}   // namespace ns_CombatCoverSearchDebugData_SaveGame

// @f4 0x141013820  game/ai/combat/CombatCoverUtilities.cpp:3531
namespace ns_CombatCoverSearchDebugData_LoadGame {
class BGSLoadGameBuffer;
struct CombatCoverSearchDebugData;
struct Object2;
struct CombatCoverSearch;
struct CombatPathingDebugData;
struct CombatPathingSearchArea;
struct Object6;

struct CombatCoverSearchDebugData
{
    bool pad0[0x10];
    CombatCoverSearch* spCoverSearch; // +0x10
    CombatPathingDebugData* spPathingDebugData; // +0x18
    CombatPathingSearchArea* spSearchArea; // +0x20
    void* ResultArray_pBuffer; // +0x28
    uint8_t pad30[0x10u];
    unsigned char m40; // +0x40
    uint8_t pad41[0xb];
    unsigned char m4c; // +0x4c
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct CombatCoverSearch
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct CombatPathingDebugData
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct CombatPathingSearchArea
{
    virtual void vf0();
    virtual void* DeleteThis();
    int32_t m_uiRefCount; // +0x8
};

struct Object6
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x3];
    unsigned char m1c; // +0x1c
    uint8_t pad1d[0x3];
    unsigned char m20; // +0x20
};


int BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void* BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);
void* BSTArray_SetSize_EdgeData(void*, uint32_t);
Object2* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void*);
void* CombatObjectT_LoadGame_CombatObject(void*, void*);

void CombatCoverSearchDebugData_LoadGame(CombatCoverSearchDebugData* apArg1, BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatObjectT_LoadGame_CombatObject(apArg1, apLoadGameBuffer);
    Object2* result2 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    if (apArg1->spCoverSearch != (void*)result2)
    {
        CombatCoverSearch* value4 = apArg1->spCoverSearch;
        if (result2 != 0)
        {
            void* value3 = apArg1->spCoverSearch;
            _InterlockedIncrement((long*)&result2->m8);
            value4 = (CombatCoverSearch*)value3;
        }
        apArg1->spCoverSearch = (CombatCoverSearch*)result2;
        if (value4 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value4->m_uiRefCount);
            if (0 == count0)
            {
                value4->DeleteThis();
            }
        }
    }
    Object2* result4;
    result4 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    if (apArg1->spPathingDebugData != (void*)result4)
    {
        CombatPathingDebugData* value8 = apArg1->spPathingDebugData;
        if (result4 != 0)
        {
            void* value7 = (&apArg1->spPathingDebugData)[0];
            _InterlockedIncrement((long*)&result4->m8);
            value8 = (CombatPathingDebugData*)value7;
        }
        apArg1->spPathingDebugData = (CombatPathingDebugData*)result4;
        if (value8 != 0)
        {
            if (_InterlockedDecrement((long*)&value8->m_uiRefCount) == 0)
            {
                value8->DeleteThis();
            }
        }
    }
    Object2* result6 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    if (apArg1->spSearchArea != (void*)result6)
    {
        CombatPathingSearchArea* value12;
        value12 = apArg1->spSearchArea;
        if (result6)
        {
            void* value11;
            value11 = apArg1->spSearchArea;
            value12 = (CombatPathingSearchArea*)value11;
            _InterlockedIncrement((long*)&result6->m8);
        }
        apArg1->spSearchArea = (CombatPathingSearchArea*)result6;
        if (value12 != 0)
        {
            if (_InterlockedDecrement((long*)&value12->m_uiRefCount) == 0)
            {
                value12->DeleteThis();
            }
        }
    }
    int result8 = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_SetSize_EdgeData(&apArg1->ResultArray_pBuffer, result8);
    if (result8 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)result8;
        Object6* value18;
        do
        {
            value18 = (Object6*)((uint8_t*)apArg1->ResultArray_pBuffer + cur);
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, (int8_t*)apArg1->ResultArray_pBuffer + cur, 4 + 0x14, 4);
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &value18->m18, 4, 4);
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &value18->m1c, 4, 4);
            cur2 = cur2 - 1;
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &value18->m20, 4, 4);
            cur = cur + 0x24;
        } while ((cur2) != 0);
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apArg1->m40, 4 + 8, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apArg1->m4c, 8 + 4, 4);
}
}   // namespace ns_CombatCoverSearchDebugData_LoadGame

// @f4 0x1410139d0  game/ai/combat/CombatCoverUtilities.cpp:2336
namespace ns_CombatCoverUtilities_lambda_d07c7cfd_operator_call {

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* navmesh;
    uint16_t edge;
    __declspec(align(8)) int triangle;
    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) { navmesh = o.navmesh; edge = o.edge; triangle = o.triangle; return *this; }
};

struct CombatCoverEdge {
    BSFastNavmeshEdgeHandle handle;
    NiPoint3 points[4];
    float extra0;
    float extra1;
    uint16_t indexLeft;
    uint16_t indexRight;

    __forceinline CombatCoverEdge& operator=(const CombatCoverEdge& o)
    {
        handle = o.handle;
        points[0] = o.points[0];
        points[1] = o.points[1];
        points[2] = o.points[2];
        points[3] = o.points[3];
        extra0 = o.extra0;
        extra1 = o.extra1;
        indexLeft = o.indexLeft;
        indexRight = o.indexRight;
        return *this;
    }
};

CombatCoverEdge* CombatCoverEdge_ctor(CombatCoverEdge* self, const BSFastNavmeshEdgeHandle& h, uint16_t l, uint16_t r, const NiPoint3& p, const NiPoint3& q);
void BSNavmeshCoverUtilities_GetCoverEdgeVertices_BSNavmeshCoverEdge_2(const BSNavmesh* navmesh, uint16_t l, uint16_t r, NiPoint3& a, NiPoint3& b);
bool BSNavmesh_GetEdgeForCoverEdge(const BSNavmesh* navmesh, uint16_t cover, uint16_t& edge, int& tri);

extern const float fCombatCoverCheckCoverEdgeVertexThreshold_uValue_str;

struct CoverEdgeSearch {
    BSNavmesh** navmesh;
    CombatCoverEdge* edge;
    bool* found;
};

static inline float absDiff(float a, float b) { float d = a - b; return d < 0.0f ? -d : d; }

// src: PC_PDB_2019 0x1410139d0
bool CombatCoverUtilities_lambda_d07c7cfd_operator_call(CoverEdgeSearch* self, uint16_t ausCoverIndexLeft, uint16_t ausCoverIndexRight)
{
    NiPoint3 vertexArray[2];
    BSNavmeshCoverUtilities_GetCoverEdgeVertices_BSNavmeshCoverEdge_2(*self->navmesh, ausCoverIndexLeft, ausCoverIndexRight, vertexArray[0], vertexArray[1]);
    const float* v = (const float*)vertexArray;
    const CombatCoverEdge* e = self->edge;
    if (!(absDiff(v[0], e->points[0].x) >= fCombatCoverCheckCoverEdgeVertexThreshold_uValue_str || absDiff(v[1], e->points[0].y) >= fCombatCoverCheckCoverEdgeVertexThreshold_uValue_str
          || absDiff(v[2], e->points[0].z) >= fCombatCoverCheckCoverEdgeVertexThreshold_uValue_str || absDiff(v[3], e->points[1].x) >= fCombatCoverCheckCoverEdgeVertexThreshold_uValue_str
          || absDiff(v[4], e->points[1].y) >= fCombatCoverCheckCoverEdgeVertexThreshold_uValue_str || absDiff(v[5], e->points[1].z) >= fCombatCoverCheckCoverEdgeVertexThreshold_uValue_str)) {
        BSFastNavmeshEdgeHandle handle;
        handle.navmesh = *self->navmesh;
        handle.edge = 0xffff;
        handle.triangle = 0xffff;
        if (BSNavmesh_GetEdgeForCoverEdge(*self->navmesh, ausCoverIndexLeft, handle.edge, handle.triangle)) {
            CombatCoverEdge tmp;
            *self->edge = *CombatCoverEdge_ctor(&tmp, handle, ausCoverIndexLeft, ausCoverIndexRight, vertexArray[0], vertexArray[1]);
            *self->found = true;
        }
    }
    return !*self->found;
}
}   // namespace ns_CombatCoverUtilities_lambda_d07c7cfd_operator_call

// @f4 0x141013bd0  game/ai/combat/CombatCoverUtilities.cpp:2602
namespace ns_StartEnteringCoverLocation {
// src: reasoned names for reference counts and object layout
class BSIntrusiveRefCounted {
public:
    virtual void* Destroy(unsigned flags);

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            Destroy(1);
    }

    long refCount;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

class TESBoundObject;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool ActivateRef(TESObjectREFR*, TESBoundObject*, int, bool, bool, bool);
};

class Actor : public TESObjectREFR {};

// src: PC_PDB_2019, smart pointer types used by the navigation and handle calls
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}

    void Release() const {
        if (ptr)
            ptr->DecRef();
    }

    T* operator->() const { return ptr; }

private:
    T* ptr;
};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}

    void Release() const {
        if (ptr)
            ptr->DecRef();
    }

    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }

private:
    T* ptr;
};

template <int IndexBits, int AgeShift>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>&, NiPointer<T>&);
};

// src: PC_PDB_2019, door accessors and open state
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR>& handle) {
        Manager::GetSmartPointer(handle, *this);
    }
};

class PathingDoor : public BSIntrusiveRefCounted {
public:
    BSPointerHandle<TESObjectREFR> QDoor() const;
};

class BSPathingDoor : public PathingDoor {};

class BGSOpenCloseForm {
public:
    enum OPEN_STATE {
        kClosed = 3,
        kClosing = 4
    };

    static OPEN_STATE GetOpenState(const TESObjectREFR*);
};

// src: reasoned names for the scrap allocator and array operations
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    void Deallocate();

protected:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}

    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++() {
        ++item;
        return *this;
    }

private:
    T* item;
};

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }

    void ClearAndRelease() {
        if (data) {
            if (size) {
                T* item = static_cast<T*>(data);
                size_t remaining = size;
                do {
                    item->Release();
                    ++item;
                } while (--remaining);
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    BSTArrayIterator<T> begin() {
        T* first = static_cast<T*>(data);
        if (!size)
            first = 0;
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end() {
        T* last;
        if (size == 0)
            last = 0;
        else
            last = static_cast<T*>(data) + size;
        return BSTArrayIterator<T>(last);
    }
};

// src: PC_PDB_2019, navigation types and accessors
class BSNavmeshInfo;

struct BSNavmeshTriHandle {
    const BSNavmeshInfo* navmeshInfo;
    uint16_t triangleIndex;
};

struct BSNavmeshTriangle {
    enum { kDoor = 8 };

    uint16_t vertices[3];
    uint16_t edges[3];
    uint32_t coverFlags;
    uint32_t traversalFlags;
    uint32_t flags;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    static BSNavmeshTriangle* GetTriangle(const BSNavmeshTriHandle&);
    bool GetClosedDoorInfoForTriangle(uint16_t, BSScrapArray<BSTSmartPointer<BSPathingDoor> >&);
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>&) const;
};

// src: reasoned names for the cover location fields
class CombatCoverLocation {
public:
    virtual ~CombatCoverLocation();

    long refCount;
    BSNavmeshTriHandle triangle;
};

// src: reasoned name for the operation applied to each cover door
struct OpenCoverDoor {
    typedef BSTArrayIterator<BSTSmartPointer<BSPathingDoor> > DoorIterator;

    OpenCoverDoor(Actor*& actor, uint8_t& result, const DoorIterator& door) : actor(actor), result(result), door(door) {}

    BSPathingDoor* GetDoor() const { return (*door).operator->(); }

    int TryActivate(TESObjectREFR* ref) const {
        const BGSOpenCloseForm::OPEN_STATE state = BGSOpenCloseForm::GetOpenState(ref);
        if (state == BGSOpenCloseForm::kClosed)
            return ref->ActivateRef(actor, 0, 1, false, false, false);
        return state != BGSOpenCloseForm::kClosing;
    }

    BSContainer::ForEachResult Activate(TESObjectREFR* ref) const {
        const uint8_t canEnter = static_cast<uint8_t>(TryActivate(ref));
        result = canEnter;
        return canEnter ? BSContainer::kContinue : BSContainer::kStop;
    }

    Actor*& actor;
    uint8_t& result;
    const DoorIterator& door;
};

// src: PC_PDB_2019 0x141013bd0
uint8_t StartEnteringCoverLocation(Actor* apActor, CombatCoverLocation* apCoverLocation) {
    uint8_t bresult = 1;
    BSTSmartPointer<BSNavmesh> spnavmesh;
    const BSNavmeshTriangle* triangle = BSNavmesh::GetTriangle(apCoverLocation->triangle);
    if (triangle && (triangle->flags & BSNavmeshTriangle::kDoor) &&
        apCoverLocation->triangle.navmeshInfo->GetNavMesh(spnavmesh)) {
        BSScrapArray<BSTSmartPointer<BSPathingDoor> > doorArray;
        if (spnavmesh->GetClosedDoorInfoForTriangle(apCoverLocation->triangle.triangleIndex, doorArray)) {
            auto door = doorArray.begin();
            const auto end = doorArray.end();
            OpenCoverDoor openDoor(apActor, bresult, door);
            for (; door != end; ++door) {
                const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > doorRef(openDoor.GetDoor()->QDoor());
                TESObjectREFR* ref = doorRef;
                const BSContainer::ForEachResult action = openDoor.Activate(ref);
                if (ref)
                    ref->DecRef();
                if (action != BSContainer::kContinue)
                    break;
            }
        }
        doorArray.ClearAndRelease();
    }
    spnavmesh.Release();
    return bresult;
}
}   // namespace ns_StartEnteringCoverLocation

// @f4 0x141013f80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatCoverUtilities_lambda_6a753561_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatCoverUtilities_lambda_6a753561_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatCoverUtilities_lambda_6a753561_operator_call

// @f4 0x141014000  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatCoverUtilities_lambda_eb15547a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatCoverUtilities_lambda_eb15547a_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatCoverUtilities_lambda_eb15547a_operator_call

// @f4 0x141014090  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatCoverUtilities_lambda_6cc6b567_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatCoverUtilities_lambda_6cc6b567_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatCoverUtilities_lambda_6cc6b567_operator_call

// @f4 0x1410140b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatCoverUtilities_lambda_6cc6b567_helper_func_cdecl {
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* object, void* arg);
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

bool CombatCoverUtilities_lambda_6cc6b567_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatCoverUtilities_lambda_6cc6b567_helper_func_cdecl

// @f4 0x141014100  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatCoverUtilities_lambda_58ef234f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatCoverUtilities_lambda_58ef234f_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatCoverUtilities_lambda_58ef234f_operator_call

// @f4 0x141014150  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatCoverUtilities_lambda_58ef234f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatCoverUtilities_lambda_58ef234f_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatCoverUtilities_lambda_58ef234f_helper_func_cdecl

// @f4 0x1410141e0  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatCoverUtilities_lambda_1807c3b3_operator_call {
struct NiRefObject {
    virtual void unk00();
    virtual void DeleteThis();

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

struct LocalReference {
    uint64_t field00; uint64_t DeleteThis; uint64_t unk10; uint64_t unk18;
    NiRefObject handleRef;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) ReferenceHolder {
    LocalReference* pointer;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t* handle, LocalReference** reference);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(LocalReference* reference, const void* points);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, LocalReference* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3(reference, PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1410141e0
int CombatCoverUtilities_lambda_1807c3b3_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, &sppartner.pointer);

    LocalReference* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return BSContainer::Continue;
}
}   // namespace ns_CombatCoverUtilities_lambda_1807c3b3_operator_call

// @f4 0x1410142b0  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatCoverUtilities_lambda_a9fc9d72_operator_call {
struct LocalReference;
struct Reference;

struct NiRefObject {
    virtual void unk00();
    virtual void DeleteThis();

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

struct ReferenceCopy {
    uint64_t field00; uint64_t DeleteThis; uint64_t unk10; uint64_t unk18;
    NiRefObject handleRef;
};

struct Params {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) ReferenceHolder {
    ReferenceCopy* pointer;
};
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t*,LocalReference**);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(LocalReference*,const void*);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, ReferenceCopy* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3((LocalReference*)(reference), PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1410142b0
int CombatCoverUtilities_lambda_a9fc9d72_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, (LocalReference**)((Reference**)&sppartner.pointer));

    ReferenceCopy* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return BSContainer::Continue;
}
}   // namespace ns_CombatCoverUtilities_lambda_a9fc9d72_operator_call

// @f4 0x141014410  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_uchar_512 {
// src: PC_PDB_2019 0x141014410

template <class T, class U>
struct BSTTuple
{
    BSTTuple(T aFirst, U aSecond) : first(aFirst), second(aSecond) {}

    T first;
    U second;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity : 31;    // 0x00
    uint32_t local : 1;        // 0x00

    union
    {
        void* heap;            // 0x08
        char stack[N];         // 0x08
    };

    uint32_t GetCapacity() const { return capacity; }
    void* GetData() { return local ? stack : heap; }
};

template <class T, class Allocator>
class BSTArray
{
public:
    template <class U, class V>
    unsigned int Add(U aP0, V aP1)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(T));
        if (index != uint32_t(-1))
        {
            T* pEntry = static_cast<T*>(allocator.GetData()) + index;
            if (pEntry)
            {
                new (pEntry) T(aP0, aP1);
            }
        }
        return index;
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x208
};

typedef BSTTuple<unsigned char, float> ByteFloatPair;
typedef BSTArray<ByteFloatPair, BSTSmallArrayHeapAllocator<512>> ByteFloatArray;

template unsigned int ByteFloatArray::Add<unsigned char, float>(unsigned char aFirst, float aSecond);
}   // namespace ns_BSTArray_Add_uchar_512

// @f4 0x1410144b0  bscore/BSTArray.inl:677
namespace ns_BSTArray_Add_CoverSegment {
// The inline/heap allocator used by the owning collection's functor. src: RTTI (vtable of the
// functor instantiated with this allocator in the original function).
template <int N>
class BSTSmallArrayHeapAllocator {};

// One 12-byte element appended by the target.
struct ArrayElem {
    uint32_t value;
    uint8_t  flags;
    uint8_t  index;
    uint16_t reserved;
    uint16_t first;
    uint16_t second;
};

// Stand-in for the owning object: a small-array header at offset 0 and a BSTArray at 0x188.
struct Owner {
    uint32_t count;                       // +0x00; bit 31 selects inline storage
    uint32_t flags;                       // +0x04
    union {
        ArrayElem* heapItems;             // +0x08; valid when bit 31 is clear
        ArrayElem inlineItems[1];         // +0x08; valid when bit 31 is set
    };
    char reserved[0x188 - 0x18];          // remainder of the inline allocator storage
    BSTArrayBase array;                   // +0x188

    // Append an element, returning the new slot. src: reasoned name from the AddUninitialized call
    // and the 12-byte element stores.
    uint32_t BSTArray_Add_CoverSegment(uint16_t a, uint16_t b, uint32_t value, uint8_t flags, uint8_t index);
};

uint32_t Owner::BSTArray_Add_CoverSegment(uint16_t aP0, uint16_t aP1, uint32_t aP2, uint8_t aP3, uint8_t aP4) {
    uint32_t cap = count & 0x7fffffffu;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384> > functor(
        reinterpret_cast<BSTSmallArrayHeapAllocator<384>*>(this));
    uint32_t slot = array.AddUninitialized(functor, cap, sizeof(ArrayElem));
    if (slot != (uint32_t)-1) {
        ArrayElem* items = (count & 0x80000000u) ? inlineItems : heapItems;
        ArrayElem* elem = &items[slot];
        if (elem) {
            elem->value = aP2;
            elem->first = aP0;
            elem->flags = aP3;
            elem->second = aP1;
            elem->index = aP4;
            elem->reserved = 0;
        }
    }
    return slot;
}
}   // namespace ns_BSTArray_Add_CoverSegment

// @f4 0x141014560  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_CombatCoverEdgeLocation_uint {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned short u0;
	unsigned short u2;
	float f4;
};

unsigned int BSTArray_Add_CombatCoverEdgeLocation_uint(Object* apThis, unsigned int aP0, unsigned int aP1, float aP2)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm28(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm28, capacity2, 8);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->f4 = aP2;
	v1->u0 = (unsigned short)((unsigned int)aP0);
	v1->u2 = (unsigned short)((unsigned int)aP1);
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_Add_CombatCoverEdgeLocation_uint

// @f4 0x1410145e0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_bhkCollisionQueryResultHandle {

struct Item
{
    bhkCollisionQueryResultHandle key;
    float weight;
    uint32_t pad;
};

struct Array : public BSTArrayHeapAllocator
{
    BSTArrayBase base;      // 0x10
};

uint32_t BSTArray_Add_bhkCollisionQueryResultHandle(Array* array, bhkCollisionQueryResultHandle aP0, float aP1)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(Item));
    if (index != 0xffffffff)
    {
        Item* slot = (Item*)array->data + index;
        if (slot)
        {
            slot->key = aP0;
            slot->weight = aP1;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_bhkCollisionQueryResultHandle

// @f4 0x141014650  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_CombatConnectedCoverLocation {
struct Effect;
struct EffectArray;


struct EffectEntry
{
    CombatCoverEdgeLocation effect;
    float weight;
    uint8_t flags;

    EffectEntry(const CombatCoverEdgeLocation& effect, float weight, uint32_t flags)
        : effect(effect), weight(weight), flags(static_cast<uint8_t>(flags))
    {
    }
};

struct EffectArrayAllocator
{
    const void* dispatch;
    EffectArray* array;
};

extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_vftable[];
uint32_t BSTArrayBase_AddUninitialized(uint32_t* size, EffectArrayAllocator* allocator,
    uint32_t capacity, uint32_t elementSize);

struct EffectArray
{
    uint32_t capacityAndStorage;
    union
    {
        EffectEntry* allocated;
        unsigned char local[0x100];
    };
    uint32_t size;

    EffectEntry* Data()
    {
        return (capacityAndStorage & 0x80000000u)
            ? reinterpret_cast<EffectEntry*>(local) : allocated;
    }

    uint32_t BSTArray_Add_CombatConnectedCoverLocation(CombatCoverEdgeLocation effect, float weight, uint32_t flags);
};

uint32_t EffectArray::BSTArray_Add_CombatConnectedCoverLocation(CombatCoverEdgeLocation aP0, float aP1, uint32_t aP2)
{
    EffectArrayAllocator allocator = { BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_vftable, this };
    const uint32_t index = BSTArrayBase_AddUninitialized(&size, &allocator,
        capacityAndStorage & 0x7fffffffu, sizeof(EffectEntry));
    if (index != UINT32_MAX)
        new (Data() + index) EffectEntry(aP0, aP1, aP2);
    return index;
}
}   // namespace ns_BSTArray_Add_CombatConnectedCoverLocation

// @f4 0x1410146f0  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_bhkCollisionQueryResultHandle {
struct BSTTupleBhkCollisionQueryResultHandleFloat;  // BSTTuple<bhkCollisionQueryResultHandle,float>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>, BSTArrayHeapAllocator>
struct BSTTupleBhkCollisionQueryResultHandleFloatArray : BSTArrayHeapAllocator, BSTArrayBase {

};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(BSTTupleBhkCollisionQueryResultHandleFloatArray& arArray, uint32_t auiNumToAdd)
{
    uint32_t needed = arArray.size + auiNumToAdd;
    if (needed > arArray.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&arArray);
        BSTArrayBase_SetAllocSize(arArray, allocator, arArray.capacity, needed, 16  /* sizeof(BSTTuple<bhkCollisionQueryResultHandle,float>) */);
    }
}
}   // namespace ns_AllocateSufficient_bhkCollisionQueryResultHandle

// @f4 0x141014730  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_1807c3b3 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
struct ProximityQuery {
  char request[0x40];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, query->region->begin());
    return distance > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_lambda_1807c3b3(HandleList &list, const ProximityVisitor &aFunctor,
                   bool abRemoveFast) {
  VisitAction action = Continue;
  HandleIterator curr(list, 0u);
  while (curr != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        curr = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        curr = HandleIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_1807c3b3

// @f4 0x141014940  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_a9fc9d72 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_lambda_a9fc9d72(HandleList &list, const ProximityVisitor<0x78> &aFunctor,
                   bool abRemoveFast) {
  VisitAction action = Continue;
  HandleIterator curr(list, 0u);
  while (curr != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        curr = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        curr = HandleIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_a9fc9d72

// @f4 0x141014b50  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_CombatCoverEdge {
class BSNavmeshInfo;
struct CoverTriangle {
    BSNavmeshInfo *mesh;
    unsigned short triangle;
    CoverTriangle(const CoverTriangle &other) : mesh(other.mesh), triangle(other.triangle) {}
};
struct CoverEdgeRef {
    CoverTriangle triangle;
    unsigned edge;
};
struct CoverPoint {
    float x, y, z;
    CoverPoint(const CoverPoint &other) : x(other.x), y(other.y), z(other.z) {}
};
struct CoverSearchEdge {
    CoverEdgeRef reference;
    CoverPoint start, end, normal, direction;
    float length;
    unsigned key;
    struct EdgeIndices {
        unsigned short first, last;
    } indices;
};

// src: reasoned from the cover-search array append and edge constructor
void ConstructCoverSearchEdges(CoverSearchEdge **storage, unsigned aiStartIndex, unsigned aiCount,
                               const CoverSearchEdge &aP0) {
    CoverSearchEdge *dest = *storage + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++dest)
        new (dest) CoverSearchEdge(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_CombatCoverEdge

// @f4 0x141014fa0  bscore/BSTArray.inl:1408
namespace ns_BSTArray_ConstructItems_CoverSegment {
struct Item
{
    uint32_t value;
    uint8_t fourth;
    uint8_t third;
    uint16_t unknown006;
    uint16_t first;
    uint16_t second;
};

struct EntryArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    Item* elements;
};

void BSTArray_ConstructItems_CoverSegment(EntryArray* object, uint32_t aiStartIndex, uint32_t aiCount, uint16_t aP0, uint16_t aP1, uint32_t aP2, uint8_t aP3, uint8_t aP4)
{
    Item* entries = (object->flags & 0x80000000) ? (Item*)&object->elements : object->elements;
    Item* current = entries + aiStartIndex;
    if (aiCount != 0)
    {
        uint64_t remaining = aiCount;
        do
        {
            if (current)
            {
                current->value = aP2;
                current->fourth = aP3;
                current->third = aP4;
                current->unknown006 = 0;
                current->first = aP0;
                current->second = aP1;
            }
            ++current;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_ConstructItems_CoverSegment

// @f4 0x1410153f0  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_5de6a951 {
struct SearchEntry {
    char field_00[8];
    unsigned short key;
    char field_0a[14];
};

struct SearchKey {
    unsigned short key;
};

struct SearchArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    SearchEntry* entries() { return static_cast<SearchEntry*>(allocator.data); }
};

// Linear search of an array from a start index for the first entry whose key matches; -1 if none.
int Find_lambda_5de6a951(SearchArray* arArray, SearchKey* arValue, unsigned int aiStartIndex)
{
    int found = -1;
    for (unsigned int index = aiStartIndex; index < arArray->base.size && found == -1; ++index) {
        if (arArray->entries()[index].key == arValue->key)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_lambda_5de6a951

// @f4 0x141015440  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_796cdce3 {
struct SearchEntry {
    char field_00[8];
    unsigned short key;
    char field_0a[14];
};

struct SearchKey {
    unsigned short key;
};

struct SearchArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    SearchEntry* entries() { return static_cast<SearchEntry*>(allocator.data); }
};

// Linear search of an array from a start index for the first entry whose key matches; -1 if none.
int Find_lambda_796cdce3(SearchArray* arArray, SearchKey* arValue, unsigned int aiStartIndex)
{
    int found = -1;
    for (unsigned int index = aiStartIndex; index < arArray->base.size && found == -1; ++index) {
        if (arArray->entries()[index].key == arValue->key)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_lambda_796cdce3

// @f4 0x141015650  game/ai/combat/CombatCoverUtilities.cpp:1633
namespace ns_FindCoverSegments_BetweenFunctor_GreaterOrEqualFunctor {
// src: PC_PDB_2019 0x141015650

struct CombatCoverSearchData {
    uint32_t hActor;
    uint32_t Flags;
};

struct CoverEntry {
    uint8_t cover;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    float weight;
};

struct SearchData {
    uint32_t flags;
    uint32_t unk04;
    union {
        CoverEntry* entries;
        CoverEntry inlineEntries[0x40];
    };
    uint32_t count;
    uint8_t unk20c;
    uint8_t unk20d;
    uint8_t unk20e;
    uint8_t unk20f;
    uint8_t minCover;
    uint8_t maxCover;
};

struct CoverRange {
    uint8_t min;
    uint8_t max;
};

extern "C" uint8_t CombatCoverSearchData_GetCoverHeight(const CombatCoverSearchData* data, uint32_t coverType);
extern "C" void BSTArray_Add_CoverSegment(void* context, uint16_t firstIndex, uint16_t lastIndex, uint32_t coverType,
                   uint8_t minCover, uint8_t maxCover);

void FindCoverSegments_BetweenFunctor_GreaterOrEqualFunctor(const CombatCoverSearchData* arSearchData,
                   SearchData* arHeightArray,
                   uint32_t aeCoverType,
                   uint16_t ausStartIndex,
                   const CoverRange* arCheckHeightFunctor,
                   const float* arCheckSegmentFunctor,
                   void* arSegmentArray)
{
    uint8_t coverHeight = CombatCoverSearchData_GetCoverHeight(arSearchData, aeCoverType);
    if (coverHeight >= 0xffu)
        return;

    uint32_t Flags = arSearchData->Flags;
    uint16_t index = 0;
    uint8_t mode = static_cast<uint8_t>(Flags >> 11);
    unsigned int valid = 1u;
    if ((mode & 1) != 0) {
        valid = (unsigned int)((int)aeCoverType >= COVER_HIGH);
    } else if ((Flags & 5) == 0) {
        if ((int)aeCoverType < COVER_VERY_LOW) return;
    }
    if (valid == 0) return;

    if (arHeightArray->minCover > arCheckHeightFunctor->max || arHeightArray->maxCover < arCheckHeightFunctor->min)
        return;

    uint16_t first = 0xffffu;
    float total = 0.0f;
    uint8_t lowest = 0xffu;
    uint8_t highest = 0u;

    for (; index < arHeightArray->count + 1u; ++index)
    {
        if (index >= arHeightArray->count)
            goto flush;

        uint8_t cover = ((arHeightArray->flags >> 31) ? arHeightArray->inlineEntries : arHeightArray->entries)[index].cover;
        if (cover == 0 || cover < arCheckHeightFunctor->min || cover > arCheckHeightFunctor->max)
            goto flush;

        first = first < index ? first : index;
        lowest = lowest < cover ? lowest : cover;
        highest = highest > cover ? highest : cover;
        total += ((arHeightArray->flags >> 31) ? arHeightArray->inlineEntries : arHeightArray->entries)[index].weight;
        goto next;

    flush:
        if (first != 0xffffu) {
            if (total >= *arCheckSegmentFunctor) {
                BSTArray_Add_CoverSegment(arSegmentArray, ausStartIndex + first,
                              ausStartIndex + static_cast<uint16_t>(index - 1),
                              aeCoverType, lowest, highest);
            }
            first = 0xffffu;
            lowest = 0xffu;
            highest = 0u;
            total = 0.0f;
        }
    next: ;
    }
}
}   // namespace ns_FindCoverSegments_BetweenFunctor_GreaterOrEqualFunctor

// @f4 0x141015810  game/ai/combat/CombatCoverUtilities.cpp:1633
namespace ns_FindCoverSegments_EqualFunctor {
// src: PC_PDB_2019 0x141015810

struct CombatCoverSearchData {
    uint8_t unk00;
    uint8_t unk01;
    uint16_t unk02;
    uint32_t flags;
};

struct Entry {
    uint8_t type;
    uint8_t unk01[3];
    float weight;
};

struct CoverTable {
    uint32_t flags;
    uint8_t unk04[4];
    Entry* entries;
    uint8_t unk010[0x1f8];
    uint32_t count;
    uint8_t unk20c[4];
    uint8_t minType;
    uint8_t maxType;
};

extern "C" uint8_t CombatCoverSearchData_GetCoverHeight(CombatCoverSearchData* data, int coverType);
extern "C" void BSTArray_Add_CoverSegment(void* output, uint16_t first, uint16_t last, int coverType,
                   uint8_t minType, uint8_t maxType);

static inline Entry* GetEntries(Entry** slot, uint32_t inlineFlag)
{
    if (inlineFlag)
        return reinterpret_cast<Entry*>(slot);
    return *slot;
}

void FindCoverSegments_EqualFunctor(CombatCoverSearchData* arSearchData, CoverTable* arHeightArray,
                   int aeCoverType, uint16_t ausStartIndex, const uint8_t* arCheckHeightFunctor,
                   const float* arCheckSegmentFunctor, void* arSegmentArray)
{
    int type = aeCoverType;

    if (CombatCoverSearchData_GetCoverHeight(arSearchData, aeCoverType) >= 0xff)
        return;

    uint32_t searchFlags = arSearchData->flags;
    uint16_t i = 0;

    uint8_t mode = static_cast<uint8_t>(searchFlags >> 11);
    unsigned int ok = 1u;
    if ((mode & 1) != 0) {
        ok = (unsigned int)(type >= 6);
    } else if ((searchFlags & 5) == 0) {
        if (type < 3) return;
    }
    if (ok == 0) return;

    if (arHeightArray->minType > *arCheckHeightFunctor || arHeightArray->maxType < *arCheckHeightFunctor)
        return;

    uint16_t bestIndex = 0xffff;
    uint8_t minType = 0xff;
    uint8_t maxType = 0;
    float total = 0.0f;

    for (; i < arHeightArray->count + 1; ++i) {
        if (i < arHeightArray->count) {
            Entry** slot = &arHeightArray->entries;
            uint32_t inlineFlag = arHeightArray->flags >> 31;
            uint8_t cover = GetEntries(slot, inlineFlag)[i].type;
            if (cover != 0 && cover == *arCheckHeightFunctor) {
                bestIndex = (bestIndex < i) ? bestIndex : i;
                minType = (minType < cover) ? minType : cover;
                maxType = (maxType > cover) ? maxType : cover;
                total += GetEntries(slot, inlineFlag)[i].weight;
                continue;
            }
        }
        if (bestIndex != 0xffff) {
            if (total >= *arCheckSegmentFunctor)
                BSTArray_Add_CoverSegment(arSegmentArray, ausStartIndex + bestIndex,
                              ausStartIndex + static_cast<uint16_t>(i - 1),
                              type, minType, maxType);
            bestIndex = 0xffff;
            minType = 0xff;
            maxType = 0;
            total = 0.0f;
        }
    }
}
}   // namespace ns_FindCoverSegments_EqualFunctor

// @f4 0x1410159c0  game/ai/combat/CombatCoverUtilities.cpp:1633
namespace ns_FindCoverSegments_GreaterOrEqualFunctor {
// src: PC_PDB_2019 0x1410159c0

struct CombatCoverSearchData {
    uint32_t hActor;
    uint32_t Flags;
};

struct Entry {
    uint8_t quality;
    uint8_t unk01[3];
    float weight;
};

struct CoverList {
    uint32_t flags;
    Entry* entries;
    uint8_t unk010[0x1f8];
    uint32_t count;
    uint8_t unk20c[5];
    uint8_t qualityLimit;
};

extern "C" uint8_t CombatCoverSearchData_GetCoverHeight(CombatCoverSearchData* search, int coverType);
extern "C" void BSTArray_Add_CoverSegment(void* output, uint16_t first, uint16_t last, int coverType,
                   uint8_t minQuality, uint8_t maxQuality);

static inline Entry* GetEntries(Entry** slot, uint32_t inlineFlag)
{
    if (inlineFlag)
        return reinterpret_cast<Entry*>(slot);
    return *slot;
}

void FindCoverSegments_GreaterOrEqualFunctor(CombatCoverSearchData* arSearchData, CoverList* arHeightArray,
                   int aeCoverType, uint16_t ausStartIndex, const uint8_t* arCheckHeightFunctor,
                   const float* arCheckSegmentFunctor, void* arSegmentArray)
{
    int type = aeCoverType;

    if (CombatCoverSearchData_GetCoverHeight(arSearchData, aeCoverType) >= 0xff)
        return;

    uint32_t searchFlags = arSearchData->Flags;
    uint16_t i = 0;

    uint8_t mode = static_cast<uint8_t>(searchFlags >> 11);
    unsigned int ok = 1u;
    if ((mode & 1) != 0) {
        ok = (unsigned int)(type >= 6);
    } else if ((searchFlags & 5) == 0) {
        if (type < 3) return;
    }
    if (ok == 0) return;

    if (arHeightArray->qualityLimit < *arCheckHeightFunctor)
        return;

    uint16_t bestIndex = 0xffff;
    uint8_t minQuality = 0xff;
    uint8_t maxQuality = 0;
    float total = 0.0f;

    for (; i < arHeightArray->count + 1; ++i) {
        if (i < arHeightArray->count) {
            Entry** slot = &arHeightArray->entries;
            uint32_t inlineFlag = arHeightArray->flags >> 31;
            uint8_t quality = GetEntries(slot, inlineFlag)[i].quality;
            if (quality != 0 && quality >= *arCheckHeightFunctor) {
                bestIndex = (bestIndex < i) ? bestIndex : i;
                minQuality = (minQuality < quality) ? minQuality : quality;
                maxQuality = (maxQuality > quality) ? maxQuality : quality;
                total += GetEntries(slot, inlineFlag)[i].weight;
                continue;
            }
        }
        if (bestIndex != 0xffff) {
            if (total >= *arCheckSegmentFunctor)
                BSTArray_Add_CoverSegment(arSegmentArray, ausStartIndex + bestIndex,
                              ausStartIndex + static_cast<uint16_t>(i - 1),
                              type, minQuality, maxQuality);
            bestIndex = 0xffff;
            minQuality = 0xff;
            maxQuality = 0;
            total = 0.0f;
        }
    }
}
}   // namespace ns_FindCoverSegments_GreaterOrEqualFunctor

// @f4 0x141015b60  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_162f7a33 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? localData : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_162f7a337473832d7ea180cc388fd9e6_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest162f7a337473832d7ea180cc388fd9e6 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_162f7a337473832d7ea180cc388fd9e6_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_162f7a33(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_162f7a33<ShapeTest162f7a337473832d7ea180cc388fd9e6>(ShapeTest162f7a337473832d7ea180cc388fd9e6& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_162f7a33

// @f4 0x141015c80  bscore/BSTArray.h:700
int CombatCoverUtilities_lambda_48f9435a_operator_call(void* visitor, void** item);

// An object holding an array of pointers after its first field.
struct ItemList {
    void* unk00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Visits every item in turn; stops at the first visit that does not return 1 and returns its result.
int BSTArray_ForEach_BSPathingDoor(ItemList* list, void* visitor)
{
    void** it = 0;
    if (list->base.size)
        it = (void**)list->allocator.data;
    void** end = 0;
    if (list->base.size)
        end = (void**)list->allocator.data + list->base.size;
    int result = 1;
    for (; it != end; ++it) {
        result = CombatCoverUtilities_lambda_48f9435a_operator_call(visitor, it);
        if (result != 1)
            break;
    }
    return result;
}

// @f4 0x141015cf0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_519484f7 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? localData : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_d6403082ec5ce8cffc88897a6d88ebe1_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTestd6403082ec5ce8cffc88897a6d88ebe1 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_d6403082ec5ce8cffc88897a6d88ebe1_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_519484f7(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_519484f7<ShapeTestd6403082ec5ce8cffc88897a6d88ebe1>(ShapeTestd6403082ec5ce8cffc88897a6d88ebe1& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_519484f7

// @f4 0x141015dc0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_e9b7368c {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? localData : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_e9b7368c9227668896fd37172e22682a_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTeste9b7368c9227668896fd37172e22682a {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_e9b7368c9227668896fd37172e22682a_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_e9b7368c(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_e9b7368c<ShapeTeste9b7368c9227668896fd37172e22682a>(ShapeTeste9b7368c9227668896fd37172e22682a& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_e9b7368c

// @f4 0x141015e90  bspathfinding/BSNavmeshCoverEdge.h:132
namespace ns_BSNavmeshCoverUtilities_ForEachContinuousCoverEdge_lambda_d07c7cfd {
// BSNavmeshCoverUtilities_ForEachContinuousCoverEdge_lambda_d07c7cfd: splits the list into runs separated by entries carrying the excluded flags,
// handing each run [start, end) to the visitor; stops when the visitor asks to.

struct RunEntry
{
    unsigned int unk00;
    unsigned int flags;
};

extern unsigned int BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;

struct RunVisitor;

unsigned int CombatCoverUtilities_lambda_d07c7cfd_operator_call(RunVisitor* a_visitor, unsigned short a_start, unsigned short a_end);

struct BSNavmesh
{
    unsigned int BSNavmeshCoverUtilities_ForEachContinuousCoverEdge_lambda_d07c7cfd(RunVisitor* a_visitor);
    unsigned short BSNavmesh_QCoverEdgeCount();
    RunEntry* BSNavmesh_QCoverEdge(unsigned short a_index);
};

unsigned int BSNavmesh::BSNavmeshCoverUtilities_ForEachContinuousCoverEdge_lambda_d07c7cfd(RunVisitor* arFunctor)
{
    unsigned int result = 1;
    unsigned short start = 0;
    for (unsigned short i = start; i < BSNavmesh_QCoverEdgeCount() && result == 1; ++i) {
        if (!(BSNavmesh_QCoverEdge(i)->flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask)) {
            result = CombatCoverUtilities_lambda_d07c7cfd_operator_call(arFunctor, start, i);
            start = i + 1;
        }
    }
    return result;
}
}   // namespace ns_BSNavmeshCoverUtilities_ForEachContinuousCoverEdge_lambda_d07c7cfd

// @f4 0x141015f50  game/ai/combat/CombatBlackboard.inl:58
namespace ns_CombatBlackboard_Get_NiPointer_CombatCoverLocation {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};


// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// Read-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoReadLock)
struct BSAutoReadLock
{
    BSAutoReadLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForRead(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockRead();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};


// src: PC_PDB_2019
class CombatCoverLocation : public NiRefObject
{
};


typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    bool Get(const CombatBlackboardKey<T>& arKey, T& arData) const;

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    mutable BSReadWriteLock Lock;   // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x141015f50
template <>
bool CombatBlackboard::Get<NiPointer<CombatCoverLocation> >(const CombatBlackboardKey<NiPointer<CombatCoverLocation> >& arKey,
                                                          NiPointer<CombatCoverLocation>& arData) const
{
    BSAutoReadLock lock(&Lock);
    uint32_t uiOffset = 0xffffffff;
    if (Map.m_table.GetAt(&arKey, uiOffset) && !(uiOffset & 0xf0000000))
        arData = *(NiPointer<CombatCoverLocation>*)Stack.GetData(uiOffset);
    const bool bresult = !(uiOffset & 0xf0000000);
    lock.Release();
    return bresult;
}
}   // namespace ns_CombatBlackboard_Get_NiPointer_CombatCoverLocation

// @f4 0x141016050  game/ai/combat/CombatPathBuilder.inl:82
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindCover {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
// "CombatPathBuilderStandard"
extern const char str_CombatPathBuilderStandard[];
extern uint32_t CombatPathBuilderStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathBuilderStandard_GetClassType_uiclassType;
extern uint32_t CombatPathBuilderOpen_GetClassType_local_static_guard;
extern uint32_t CombatPathBuilderOpen_GetClassType_uiclassType;

// Path object flags at +0x144.  src: reasoned layout (bit tests)
struct CombatPath {
    uint8_t unk000[0x144];
    union {
        uint32_t flags;
        uint8_t lowFlags;
    };

    inline bool IsBuilt() const { return ((flags >> 1) & 1) != 0; }
    inline bool IsOpen() const { return (lowFlags & 1) != 0; }
};

__forceinline uint32_t GetStandardBuilderTypeId()
{
    if (!(CombatPathBuilderStandard_GetClassType_local_static_guard & 1)) {
        CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
        uint32_t hash;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, str_CombatPathBuilderStandard, BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathBuilderStandard_GetClassType_uiclassType = hash;
    }
    return CombatPathBuilderStandard_GetClassType_uiclassType;
}

__forceinline uint32_t GetOpenBuilderTypeId()
{
    if (!(CombatPathBuilderOpen_GetClassType_local_static_guard & 1)) {
        CombatPathBuilderOpen_GetClassType_local_static_guard |= 1;
        uint32_t hash;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathBuilderOpen", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathBuilderOpen_GetClassType_uiclassType = hash;
    }
    return CombatPathBuilderOpen_GetClassType_uiclassType;
}

// src: reasoned name (name hash of the path builder type the path uses: standard when both flag bits are set, else open)
uint32_t CombatPath_GetPathBuilderTypeId(CombatPath* path)
{
    bool built = path->IsBuilt();
    if (built && path->IsOpen())
        return GetStandardBuilderTypeId();
    if (built && !path->IsOpen())
        return GetOpenBuilderTypeId();
    return GetOpenBuilderTypeId();
}
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141016100  game/ai/combat/CombatPathBuilder.inl:78
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFindCover {
extern unsigned int CombatPathBuilderOpen_GetClassType_local_static_guard;
extern unsigned int CombatPathBuilderOpen_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathBuilderOpen", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathBuilderOpen()
{
    if (!(CombatPathBuilderOpen_GetClassType_local_static_guard & 1))
    {
        CombatPathBuilderOpen_GetClassType_local_static_guard |= 1;
        unsigned int crc;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathBuilderOpen", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathBuilderOpen_GetClassType_uiclassType = crc;
    }
    return CombatPathBuilderOpen_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFindCover

// @f4 0x141016150  game/ai/combat/CombatPathBuilder.inl:78
extern int CombatPathBuilderStandard_GetClassType_local_static_guard;
extern int CombatPathBuilderStandard_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyStandard()
{
    if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathBuilderStandard_GetClassType_local_static_guard = CombatPathBuilderStandard_GetClassType_local_static_guard | 1;
        int result;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&result, "CombatPathBuilderStandard", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathBuilderStandard_GetClassType_uiclassType = result;
    }
    return CombatPathBuilderStandard_GetClassType_uiclassType;
}

// @f4 0x1410161a0  game/ai/combat/CombatPathBuilder.h:325
namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindCover {
class CombatNavmeshSearch
{
public:
    virtual void Unknown00();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void AddStartNode();
    virtual void AddStartNodes();
    virtual void AddNode();
    virtual void AddGoalNode();
    virtual void Search();
    virtual bool WriteTypeID(uint32_t typeID);
};

extern uint32_t CombatPathingGoalPolicyFindCover_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindCover_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicyFindCover": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicyFindCoverType(CombatNavmeshSearch* sink)
{
    uint32_t typeID;
    if (!(CombatPathingGoalPolicyFindCover_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindCover_GetClassType_local_static_guard |= 1;
        typeID = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&typeID, "CombatPathingGoalPolicyFindCover", nullptr, nullptr);
        CombatPathingGoalPolicyFindCover_GetClassType_uiclassType = typeID;
    }
    sink->WriteTypeID(CombatPathingGoalPolicyFindCover_GetClassType_uiclassType);
}
}   // namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindCover

// @f4 0x141016240  game/ai/combat/CombatPathBuilder.h:326
namespace ns_CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard {
namespace BSCRC32
{
	enum ForceCaseMode
	{
		FORCE_CASE_NONE = 0
	};

	unsigned GenerateCRC(unsigned& crc, const char* __restrict data, ForceCaseMode mode, unsigned len) throw();
}

// uiclassType of CombatPathingSearchPolicyStandard (function-local static) and its init guard
extern unsigned CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern unsigned CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;


class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
	static unsigned GetClassType()
	{
		if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1))
		{
			CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
			unsigned crc = 0;
			BSCRC32::GenerateCRC(crc, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
			CombatPathingSearchPolicyStandard_GetClassType_uiclassType = crc;
		}
		return CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
	}
};

class CombatNavmeshSearch
{
public:
	virtual ~CombatNavmeshSearch();
	virtual void GetNodeConnections();
	virtual void IsGoalNode();
	virtual void AddStartNode();
	virtual void AddStartNodes();
	virtual void AddNode();
	virtual void AddGoalNode();
	virtual void Search();
	virtual void GetGoalPolicy();
	virtual CombatPathingSearchPolicy* GetSearchPolicyByType(unsigned type);

	template <class T>
	T* GetSearchPolicy();
};

// src: PC_PDB_2019 0x141016240
template <class T>
T* CombatNavmeshSearch::GetSearchPolicy()
{
	return static_cast<T*>(GetSearchPolicyByType(T::GetClassType()));
}

template CombatPathingSearchPolicyStandard* CombatNavmeshSearch::GetSearchPolicy<CombatPathingSearchPolicyStandard>();
}   // namespace ns_CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard

// @f4 0x1410162b0  game/ai/combat/CombatBlackboard.inl:89
namespace ns_CombatBlackboard_GetValue_NiPointer_CombatCoverLocation {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};


// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// Read-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoReadLock)
struct BSAutoReadLock
{
    BSAutoReadLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForRead(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockRead();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

// src: PC_PDB_2019
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;     // 08
};

// src: PC_PDB_2019
class CombatCoverLocation : public NiRefObject
{
};

// src: PC_PDB_2019
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    NiPointer(const NiPointer& arRHS) : m_pObject(arRHS.m_pObject) { m_pObject = AddRef(m_pObject); }

    // Takes a reference on apObject (if any) and returns it.  src: reasoned name
    static T* AddRef(T* apObject)
    {
        if (apObject)
            _InterlockedIncrement(&apObject->m_uiRefCount);
        return apObject;
    }

    NiPointer& operator=(const NiPointer& arRHS)
    {
        T* pObject = arRHS.m_pObject;
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            if (pObject)
                _InterlockedIncrement(&pObject->m_uiRefCount);
            m_pObject = pObject;
            if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
                pOld->DeleteThis();
        }
        return *this;
    }
    T* m_pObject;               // 00
};

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    mutable BSReadWriteLock Lock;   // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x1410162b0
template <>
NiPointer<CombatCoverLocation> CombatBlackboard::GetValue<NiPointer<CombatCoverLocation> >(const CombatBlackboardKey<NiPointer<CombatCoverLocation> >& arKey) const
{
    BSAutoReadLock lock(&Lock);
    uint32_t uiOffset = 0;
    char buffer[sizeof(NiPointer<CombatCoverLocation>)];      // cleared storage for the default value
    memset(buffer, 0, sizeof(buffer));
    const NiPointer<CombatCoverLocation>& rvalue = Map.m_table.GetAt(&arKey, uiOffset) && !(uiOffset & 0xf0000000)
                                    ? *(const NiPointer<CombatCoverLocation>*)Stack.GetData(uiOffset)
                                    : *new (buffer) NiPointer<CombatCoverLocation>();
    NiPointer<CombatCoverLocation> value = rvalue;
    lock.Release();
    return value;
}
}   // namespace ns_CombatBlackboard_GetValue_NiPointer_CombatCoverLocation

// @f4 0x141016390  game/ai/combat/CombatBlackboard.inl:142
namespace ns_CombatBlackboard_HasData_NiPointer_CombatCoverLocation {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};


// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// Read-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoReadLock)
struct BSAutoReadLock
{
    BSAutoReadLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForRead(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockRead();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

class CombatCoverLocation;

// src: PC_PDB_2019

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};


// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    bool HasData(const CombatBlackboardKey<T>& arKey) const;

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    mutable BSReadWriteLock Lock;   // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x141016390
template <>
bool CombatBlackboard::HasData<NiPointer<CombatCoverLocation> >(const CombatBlackboardKey<NiPointer<CombatCoverLocation> >& arKey) const
{
    BSAutoReadLock lock(&Lock);
    uint32_t uiOffset;
    const bool bresult = Map.m_table.GetAt(&arKey, uiOffset) && !(uiOffset & 0xf0000000);
    lock.Release();
    return bresult;
}
}   // namespace ns_CombatBlackboard_HasData_NiPointer_CombatCoverLocation

// @f4 0x141016450  game/ai/combat/CombatObject.h:46
namespace ns_CombatObjectT_Load_CombatObject_CombatCoverSearchResult {
uint64_t CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* object);

void CombatObjectT_Load_CombatObject_CombatCoverSearchResult(void* apLoadGameBuffer, uint64_t* arpCombatObject)
{
    *arpCombatObject = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
}
}   // namespace ns_CombatObjectT_Load_CombatObject_CombatCoverSearchResult

// @f4 0x141016470  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatPathingDebugData {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* apThis);

void CombatObjectT_Load_CombatPathingDebugData(void* apLoadGameBuffer, NiRefObject** arspCombatObject)
{
	NiRefObject* pNew = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	NiRefObject* pOld = *arspCombatObject;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->m_uiRefCount);
		*arspCombatObject = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->m_uiRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace ns_CombatObjectT_Load_CombatPathingDebugData

// @f4 0x1410164b0  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatPathingSearchArea {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* apThis);

void CombatObjectT_Load_CombatPathingSearchArea(void* apLoadGameBuffer, NiRefObject** arspCombatObject)
{
	NiRefObject* pNew = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	NiRefObject* pOld = *arspCombatObject;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->m_uiRefCount);
		*arspCombatObject = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->m_uiRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace ns_CombatObjectT_Load_CombatPathingSearchArea

// @f4 0x1410164f0  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatPathingTweener {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* apThis);

void CombatObjectT_Load_CombatPathingTweener(void* apLoadGameBuffer, NiRefObject** arspCombatObject)
{
	NiRefObject* pNew = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	NiRefObject* pOld = *arspCombatObject;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->m_uiRefCount);
		*arspCombatObject = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->m_uiRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace ns_CombatObjectT_Load_CombatPathingTweener

// @f4 0x141016530  game/ai/combat/CombatBlackboard.inl:412
namespace ns_CombatBlackboardUtilities_LoadObject_NiPointer_CombatCoverLocation {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* apThis);

void CombatBlackboardUtilities_LoadObject_NiPointer_CombatCoverLocation(void* apLoadGameBuffer, NiRefObject** arObject)
{
	NiRefObject* pNew = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	NiRefObject* pOld = *arObject;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->m_uiRefCount);
		*arObject = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->m_uiRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace ns_CombatBlackboardUtilities_LoadObject_NiPointer_CombatCoverLocation

// @f4 0x141016580  bspathfinding/bspathingstream.h:122
namespace ns_BSPathingStreamRead_Read_BSNavmeshInfo_CombatCoverUtilities {
struct BSPathingStreamRead
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual uint8_t unknown060(uint32_t* outValue);
    uint8_t Read(void** result);
};

struct BSNavmeshInfoMap
{
    virtual void unknown000();
    virtual void GetNavMeshInfoFixID();
    virtual void* GetNavmeshInfo(uint32_t value);
};

extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

uint8_t BSPathingStreamRead::Read(void** arRetVal)
{
    uint32_t value = 0;
    uint8_t success = unknown060(&value);
    if (value != 0)
    {
        *arRetVal = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->GetNavmeshInfo(value);
    }
    else
    {
        *arRetVal = NULL;
    }
    return success;
}
}   // namespace ns_BSPathingStreamRead_Read_BSNavmeshInfo_CombatCoverUtilities

// @f4 0x1410165f0  bspathfinding/bspathingstream.h:122
namespace ns_BSPathingStreamRead_Read_BSNavmeshEdgeHandle {
class BSPathingStreamRead {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_4e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_5b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class BSNavmeshInfoMap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t GetNavmeshInfo(uint32_t) = 0;
};

extern uint64_t BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

uint8_t BSPathingStreamRead_Read_BSNavmeshEdgeHandle(uint64_t self, uint64_t arRetVal)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    reinterpret_cast<BSPathingStreamRead*>(self)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value4 = outputValue1;
    if (!(value4 == 0)) {
        const uint64_t value5 = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
        const uint64_t callResult2 = reinterpret_cast<BSNavmeshInfoMap*>(value5)->GetNavmeshInfo(value4);
        *reinterpret_cast<uint64_t*>(arRetVal) = callResult2;
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(self);
        const uint64_t callResult3 = reinterpret_cast<DispatchInterface_4e*>(self)->Invoke(arRetVal + 0x8);
        const uint64_t value11 = *reinterpret_cast<const uint64_t*>(self);
        reinterpret_cast<DispatchInterface_5b*>(self)->Invoke(arRetVal + 0x10);
        return 1;
    }
    *reinterpret_cast<uint64_t*>(arRetVal) = 0;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_4e*>(self)->Invoke(arRetVal + 0x8);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_5b*>(self)->Invoke(arRetVal + 0x10);
    return 1;
}
}   // namespace ns_BSPathingStreamRead_Read_BSNavmeshEdgeHandle

// @f4 0x141016660  bspathfinding/bspathingstream.h:122
namespace ns_BSPathingStreamRead_Read_BSNavmeshTriHandle {
class BSPathingStreamRead {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_4e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class BSNavmeshInfoMap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t GetNavmeshInfo(uint32_t) = 0;
};

extern uint64_t BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

uint8_t BSPathingStreamRead_Read_BSNavmeshTriHandle(uint64_t self, uint64_t arRetVal)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    reinterpret_cast<BSPathingStreamRead*>(self)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value4 = outputValue1;
    if (!(value4 == 0)) {
        const uint64_t value5 = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
        const uint64_t callResult2 = reinterpret_cast<BSNavmeshInfoMap*>(value5)->GetNavmeshInfo(value4);
        *reinterpret_cast<uint64_t*>(arRetVal) = callResult2;
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(self);
        reinterpret_cast<DispatchInterface_4e*>(self)->Invoke(arRetVal + 0x8);
        return 1;
    }
    *reinterpret_cast<uint64_t*>(arRetVal) = 0;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_4e*>(self)->Invoke(arRetVal + 0x8);
    return 1;
}
}   // namespace ns_BSPathingStreamRead_Read_BSNavmeshTriHandle

// @f4 0x1410166c0  game/ai/combat/CombatBlackboard.inl:126
namespace ns_CombatBlackboard_Remove_NiPointer_CombatCoverLocation {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};


// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

class CombatCoverLocation;

// src: PC_PDB_2019

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }

    char* pBuffer;              // 00
    uint32_t uiSize;            // 08
    uint32_t uiCapacity;        // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    void Remove(const CombatBlackboardKey<T>& arKey);

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    BSReadWriteLock Lock;           // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x1410166c0
template <>
void CombatBlackboard::Remove<NiPointer<CombatCoverLocation> >(const CombatBlackboardKey<NiPointer<CombatCoverLocation> >& arKey)
{
    BSAutoWriteLock lock(&Lock);
    uint32_t uiOffset;
    if (Map.m_table.GetAt(&arKey, uiOffset)) {
        if (!(uiOffset & 0xf0000000)) {
            arKey.Destroy(Stack.GetData(uiOffset));
            Map.m_table.SetAt(&arKey, uiOffset | 0xf0000000);
        }
    }
    lock.Release();
}
}   // namespace ns_CombatBlackboard_Remove_NiPointer_CombatCoverLocation

// @f4 0x141016840  game/ai/combat/CombatBlackboard.inl:38
namespace ns_CombatBlackboard_Set_NiPointer_CombatCoverLocation {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};


// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};


// src: PC_PDB_2019
class CombatCoverLocation : public NiRefObject
{
};


typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arData);

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    BSReadWriteLock Lock;           // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x141016840
template <>
void CombatBlackboard::Set<NiPointer<CombatCoverLocation> >(const CombatBlackboardKey<NiPointer<CombatCoverLocation> >& arKey,
                                                            const NiPointer<CombatCoverLocation>& arData)
{
    BSAutoWriteLock lock(&Lock);
    uint32_t uiOffset;
    const bool bfound = Map.m_table.GetAt(&arKey, uiOffset);
    if (!bfound || (uiOffset & 0xf0000000)) {
        if (bfound && uiOffset != 0xffffffff)
            uiOffset &= 0x0fffffff;
        else
            uiOffset = Stack.Allocate(arKey.GetSize());
        arKey.Construct(Stack.GetData(uiOffset));
        Map.m_table.SetAt(&arKey, uiOffset);
    }
    *(NiPointer<CombatCoverLocation>*)Stack.GetData(uiOffset) = arData;
    lock.Release();
}
}   // namespace ns_CombatBlackboard_Set_NiPointer_CombatCoverLocation

// @f4 0x141016a50  game/ai/combat/CombatBlackboard.h:101
namespace ns_CombatBlackboard_Set_NiPointer_CombatCoverLocation_CombatCoverLocation {
struct RequestContext;
struct Request;

struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct DataReference
{
    NiRefObject* data;
};

void CombatBlackboard_Set_NiPointer_CombatCoverLocation(RequestContext* context, Request* request, const DataReference& reference);

void CombatBlackboard_Set_NiPointer_CombatCoverLocation_CombatCoverLocation(RequestContext* context, Request* arKey, const DataReference& reference)
{
    NiRefObject* data = reference.data;
    {
        DataReference retained = { data };
        if (data)
            _InterlockedIncrement(&data->m_uiRefCount);
        CombatBlackboard_Set_NiPointer_CombatCoverLocation(context, arKey, retained);
    }

    if (data && !_InterlockedDecrement(&data->m_uiRefCount))
        return data->DeleteThis();
}
}   // namespace ns_CombatBlackboard_Set_NiPointer_CombatCoverLocation_CombatCoverLocation

// @f4 0x141016ac0  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_BSNavmeshEdgeHandle {
class BSPathingStreamWrite;


class BSPathingStreamWrite
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5(unsigned int);
	virtual void V6(unsigned int);
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void DoWriteNumericID(unsigned int);
public:
    unsigned char Write(BSNavmeshEdgeHandle* apArg1);
};

unsigned char BSPathingStreamWrite::Write(BSNavmeshEdgeHandle* arVal)
{
	BSNavmeshInfo* v0 = arVal->pNavMeshInfo;
	unsigned int v1;
	v1 = 0;
	if (v0)
	{
	v1 = v0->NavMeshID;
	}
	DoWriteNumericID(v1);
	V6(arVal->usTriangle);
	V5(arVal->iEdgeIndex);
	return 1;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSNavmeshEdgeHandle

// @f4 0x141016b10  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_BSNavmeshTriHandle {
// Something that values are written to; slot 6 takes a 16-bit value and slot 11 a 32-bit one.
class BSPathingStreamWrite {
public:
    virtual void Slot00() throw();
    virtual void Slot01() throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual void Slot04() throw();
    virtual void Slot05() throw();
    virtual void WriteWord(uint16_t value) throw();
    virtual void Slot07() throw();
    virtual void Slot08() throw();
    virtual void Slot09() throw();
    virtual void Slot10() throw();
    virtual void WriteDword(uint32_t value) throw();
};


// Writes the id of the entry's target (zero when it has none) and then its count.
bool BSPathingStreamWrite_Write_BSNavmeshTriHandle(BSPathingStreamWrite* writer, const BSNavmeshTriHandle* arVal)
{
    BSNavmeshInfo* target = arVal->pNavMeshInfo;
    uint32_t id = 0;
    if (target) {
        id = target->NavMeshID;
    }
    writer->WriteDword(id);
    writer->WriteWord(arVal->usTriangle);
    return true;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSNavmeshTriHandle

// @f4 0x141016b50  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatCoverUtilities {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_6;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_3;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatCoverUtilities(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_6;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_3;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatCoverUtilities

// @f4 0x141016c10  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatCoverUtilities {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_5;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_3;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatCoverUtilities(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_5;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_3;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatCoverUtilities

// @f4 0x141016cd0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_3;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_3;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141016d90  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern char AutoRegisterFactory_vftable_CombatPath_CombatPathingGoalPolicyFindCover_CombatPathDestinationNone;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatPath_CombatPathingGoalPolicyFindCover_CombatPathDestinationNone;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141016e50  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatCoverLocation_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatCoverLocation;
extern char AutoRegisterCombatObject_CombatCoverLocation_vftable;
extern unsigned int CombatCoverLocation_GetClassType_uiclassType;
extern unsigned int CombatCoverLocation_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatCoverLocation_ctor(Registrant* object)
{
    if ((CombatCoverLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatCoverLocation_GetClassType_local_static_guard |= 1;
        CombatCoverLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoverLocation");
    }
    unsigned int handle;
    unsigned int id = CombatCoverLocation_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatCoverLocation;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatCoverLocation_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatCoverLocation_ctor

// @f4 0x141016f40  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatCoverSearch_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatCoverSearch;
extern char AutoRegisterCombatObject_CombatCoverSearch_vftable;
extern unsigned int CombatCoverSearch_GetClassType_uiclassType;
extern unsigned int CombatCoverSearch_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatCoverSearch_ctor(Registrant* object)
{
    if ((CombatCoverSearch_GetClassType_local_static_guard & 1) == 0) {
        CombatCoverSearch_GetClassType_local_static_guard |= 1;
        CombatCoverSearch_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoverSearch");
    }
    unsigned int handle;
    unsigned int id = CombatCoverSearch_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatCoverSearch;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatCoverSearch_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatCoverSearch_ctor

// @f4 0x141017030  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatCoverSearchDebugData_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatCoverSearchDebugData;
extern char AutoRegisterCombatObject_CombatCoverSearchDebugData_vftable;
extern unsigned int CombatCoverSearchDebugData_GetClassType_uiclassType;
extern unsigned int CombatCoverSearchDebugData_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatCoverSearchDebugData_ctor(Registrant* object)
{
    if ((CombatCoverSearchDebugData_GetClassType_local_static_guard & 1) == 0) {
        CombatCoverSearchDebugData_GetClassType_local_static_guard |= 1;
        CombatCoverSearchDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoverSearchDebugData");
    }
    unsigned int handle;
    unsigned int id = CombatCoverSearchDebugData_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatCoverSearchDebugData;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatCoverSearchDebugData_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatCoverSearchDebugData_ctor

// @f4 0x141017120  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatCoverSearchResult_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatCoverSearchResult;
extern char AutoRegisterCombatObject_CombatCoverSearchResult_vftable;
extern unsigned int CombatCoverSearchResult_GetClassType_uiclassType;
extern unsigned int CombatCoverSearchResult_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatCoverSearchResult_ctor(Registrant* object)
{
    if ((CombatCoverSearchResult_GetClassType_local_static_guard & 1) == 0) {
        CombatCoverSearchResult_GetClassType_local_static_guard |= 1;
        CombatCoverSearchResult_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoverSearchResult");
    }
    unsigned int handle;
    unsigned int id = CombatCoverSearchResult_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatCoverSearchResult;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatCoverSearchResult_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatCoverSearchResult_ctor

// @f4 0x141017210  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatEnterCoverPathController_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatEnterCoverPathController;
extern char AutoRegisterCombatObject_CombatEnterCoverPathController_vftable;
extern unsigned int CombatEnterCoverPathController_GetClassType_uiclassType;
extern unsigned int CombatEnterCoverPathController_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatEnterCoverPathController_ctor(Registrant* object)
{
    if ((CombatEnterCoverPathController_GetClassType_local_static_guard & 1) == 0) {
        CombatEnterCoverPathController_GetClassType_local_static_guard |= 1;
        CombatEnterCoverPathController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatEnterCoverPathController");
    }
    unsigned int handle;
    unsigned int id = CombatEnterCoverPathController_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatEnterCoverPathController;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatEnterCoverPathController_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatEnterCoverPathController_ctor

// @f4 0x141017300  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatMantlePathController_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatMantlePathController;
extern char AutoRegisterCombatObject_CombatMantlePathController_vftable;
extern unsigned int CombatMantlePathController_GetClassType_uiclassType;
extern unsigned int CombatMantlePathController_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMantlePathController_ctor(Registrant* object)
{
    if ((CombatMantlePathController_GetClassType_local_static_guard & 1) == 0) {
        CombatMantlePathController_GetClassType_local_static_guard |= 1;
        CombatMantlePathController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMantlePathController");
    }
    unsigned int handle;
    unsigned int id = CombatMantlePathController_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatMantlePathController;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMantlePathController_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMantlePathController_ctor

// @f4 0x1410173f0  game/ai/combat/combatpathingrequestgeneric.h:98
namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFindCover {
extern int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();
extern void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindCover(void* subobject, int value);
extern void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindCover(void* subobject, int value);
extern void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindCover(void* subobject);

extern char AutoRegisterCombatPathingRequestGeneric_vftable_13;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_14;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindCover_CombatPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindCover_CombatCoveredPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_15;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_16;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFindCover(MultiBaseObject* object)
{
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindCover(&object->vtable0, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindCover(&object->vtable1, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindCover(&object->vtable2);
    object->vtable0 = &AutoRegisterCombatPathingRequestGeneric_vftable_13;
    object->vtable1 = &AutoRegisterCombatPathingRequestGeneric_vftable_14;
    object->vtable2 = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindCover_CombatPath;
    object->vtable3 = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindCover_CombatCoveredPath;
    object->vtable4 = &AutoRegisterCombatPathingRequestGeneric_vftable_15;
    object->vtable5 = &AutoRegisterCombatPathingRequestGeneric_vftable_16;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFindCover

// @f4 0x141017480
namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindCover {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPathingRequestGenericPath_vftable_9;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_10;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_11;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_12;

void AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatCoverUtilities(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatCoverUtilities(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindCover(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatCoverUtilities(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatCoverUtilities(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_9;
    object->part_08.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_10;
    object->part_10.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_11;
    object->part_18.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_12;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindCover

// @f4 0x141017500  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatCoverUtilities {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindCover;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatCoverUtilities

// @f4 0x141017550  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatCoverUtilities {
// Class and template names from RTTI (the two vtables this constructor stores).
class CombatObjectBase
{
};

class CombatPath
{
};

class CombatPathingGoalPolicyFindCover
{
};

class CombatPathingSearchPolicyStandard
{
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
};

template <class Path, class Request, class Destination>
class CombatPathT
{
};


template <class Key, class Base, int Size>
class BSTCreateFactoryManager
{
public:
    void* unknown00;
    char factories[0x8];   // 0x08
};

typedef BSTCreateFactoryManager<uint32_t, CombatObjectBase, 0x200> CombatObjectFactories;

CombatObjectFactories* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const uint32_t& key, void* const& factory);

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory(const uint32_t& key)
    {
        BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, key, this);
    }
    virtual ~AutoRegisterFactory();
};

template <class T, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<T, CombatObjectBase>, Manager>
{
public:
    AutoRegisterCreator(const uint32_t& key);
    virtual ~AutoRegisterCreator();
};

typedef CombatPathT<CombatSharedPathT<CombatPath>,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone> FindCoverPath;

// Registers the find-cover combat path creator under the key.
template <>
AutoRegisterCreator<FindCoverPath, CombatObjectFactories>::AutoRegisterCreator(const uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<FindCoverPath, CombatObjectBase>, CombatObjectFactories>(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatCoverUtilities

// @f4 0x1410175a0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_3[];
extern const void* const AutoRegisterCreator_vftable_CombatPathingGoalPolicyFindCover[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatPathingGoalPolicyFindCover(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatPathingGoalPolicyFindCover(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_3;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_CombatPathingGoalPolicyFindCover;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x1410175f0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathingGoalPolicyFindCover_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindCover;
class CombatPathingSearchPolicyStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathingGoalPolicyFindCover_CombatPathDestinationNone

// @f4 0x141017640  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindCover {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyFindCover;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingSearchPolicyStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141017690  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatCoverLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoverLocation;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCoverLocation, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatCoverLocation, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatCoverLocation, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatCoverLocation, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatCoverLocation, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatCoverLocation, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCoverLocation

// @f4 0x1410176e0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatCoverSearch {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoverSearch;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearch, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatCoverSearch, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatCoverSearch, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearch, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatCoverSearch, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearch, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCoverSearch

// @f4 0x141017730  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatCoverSearchDebugData {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoverSearchDebugData;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatCoverSearchDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatCoverSearchDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCoverSearchDebugData

// @f4 0x141017780  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatCoverSearchResult {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoverSearchResult;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatCoverSearchResult, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatCoverSearchResult, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCoverSearchResult

// @f4 0x1410177d0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatEnterCoverPathController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatEnterCoverPathController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatEnterCoverPathController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatEnterCoverPathController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatEnterCoverPathController

// @f4 0x141017820  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatMantlePathController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMantlePathController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMantlePathController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMantlePathController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMantlePathController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMantlePathController

// @f4 0x141017870  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatCoverUtilities {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindCover;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatCoverUtilities

// @f4 0x1410178c0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatCoverUtilities {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindCover;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatCoverUtilities

// @f4 0x141017910  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatCoverUtilities {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindCover;
class CombatPathingSearchPolicyStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatCoverUtilities

// @f4 0x141017960  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathingGoalPolicyFindCover_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindCover;
class CombatPathingSearchPolicyStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathingGoalPolicyFindCover_CombatPathDestinationNone

// @f4 0x1410179b0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindCover {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyFindCover;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingSearchPolicyStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141017a00  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatCoverLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoverLocation;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatCoverLocation, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatCoverLocation

// @f4 0x141017a50  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatCoverSearch {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoverSearch;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearch, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatCoverSearch

// @f4 0x141017aa0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatCoverSearchDebugData {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoverSearchDebugData;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatCoverSearchDebugData

// @f4 0x141017af0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatCoverSearchResult {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoverSearchResult;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatCoverSearchResult

// @f4 0x141017b40  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatEnterCoverPathController {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_CombatEnterCoverPathController[];

struct Key {
    const void* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const Key& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct LocalAutoRegisterFactory {
    const void* const* vftable;

    LocalAutoRegisterFactory* AutoRegisterFactory_ctor_CombatEnterCoverPathController(const Key& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
LocalAutoRegisterFactory* LocalAutoRegisterFactory::AutoRegisterFactory_ctor_CombatEnterCoverPathController(const Key& aIdentifier)
{
    vftable = AutoRegisterFactory_vftable_CombatEnterCoverPathController;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, aIdentifier, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatEnterCoverPathController

// @f4 0x141017b90  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatMantlePathController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMantlePathController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMantlePathController

// @f4 0x141017be0  bspathfinding/BSPathfind.h:553
template <class T0, class T1>
class CombatPathingRequestGeneric;

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(registry);
    }
}

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);

// @f4 0x141017ca0  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindCover {
extern const uint8_t AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindCover;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyFindCover;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingRequest_64(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindCover(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindCover;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyFindCover;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindCover

// @f4 0x141017d60  bscore/BSTArray.inl:43
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_24_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_float_BSTSmallArrayHeapAllocator_24_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_24_ctor

// @f4 0x141017d90  bscore/BSTArray.inl:43
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_128_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_float_BSTSmallArrayHeapAllocator_128_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x88);
    return apArg1;
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_128_ctor

// @f4 0x141017dc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_uchar_512 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_uchar_512(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x208);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_uchar_512

// @f4 0x141017df0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_bhkCollisionQueryResultHandle {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_bhkCollisionQueryResultHandle(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_bhkCollisionQueryResultHandle

// @f4 0x141017e10  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatCoverSearchDebugData_EdgeData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_CombatCoverSearchDebugData_EdgeData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CombatCoverSearchDebugData_EdgeData_BSTArrayHeapAllocator_ctor

// @f4 0x141017e30  bscore/BSTArray.inl:56
namespace ns_BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_ctor_uint {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

class Array
{
public:
    explicit Array(uint32_t count);

    BSTArrayHeapAllocator_ctor_ allocator;      // 0x00
    BSTArrayBase_ctor_ base;                    // 0x10
};

Array::Array(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 0x58);
}
}   // namespace ns_BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_ctor_uint

// @f4 0x141017e90  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_ctor_CombatCoverUtilities {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_ctor_CombatCoverUtilities

// @f4 0x141017eb0  bscore/BSTArray.inl:56
namespace ns_BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_ctor_uint {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_ctor_uint(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_ctor_uint

// @f4 0x141017f10  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_ctor_CombatCoverUtilities {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_ctor_CombatCoverUtilities(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_ctor_CombatCoverUtilities

// @f4 0x141017f30  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatCoverEdgeSegment_BSTSmallArrayHeapAllocator_384_ctor {
struct Member188
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x184];
	Member188 k188;
};
void BSTArrayBase_ctor(void* apThis);

Object* BSTArray_CombatCoverEdgeSegment_BSTSmallArrayHeapAllocator_384_ctor(Object* apThis)
{
	apThis->u0 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k188);
	return apThis;
}
}   // namespace ns_BSTArray_CombatCoverEdgeSegment_BSTSmallArrayHeapAllocator_384_ctor

// @f4 0x141017f60  bscore/BSTArray.inl:56
namespace ns_BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_ctor_uint {
struct Object;
struct Localm18;

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

struct Localm18
{
	void** pVtable;
	Object* p8;
};

extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArrayHeapAllocator_ctor();
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, unsigned int, unsigned int);

Object* BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_ctor_uint(Object* apThis, unsigned int aiReserveSize)
{
	Localm18 kLocalm18;
	BSTArrayHeapAllocator_ctor();
	BSTArrayBase_ctor(&apThis->k10);
	kLocalm18.pVtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
	kLocalm18.p8 = apThis;
	BSTArrayBase_InitialReserve(&apThis->k10, &kLocalm18, (unsigned int)aiReserveSize, 0x18);
	return apThis;
}
}   // namespace ns_BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_ctor_uint

// @f4 0x141017fc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_ctor_CombatCoverUtilities {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_ctor_CombatCoverUtilities: construct the array allocator and base, then return it.
void* BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_ctor_CombatCoverUtilities(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_ctor_CombatCoverUtilities

// @f4 0x141017fe0  bscore/BSTArray.inl:43
namespace ns_BSTArray_CoverSegment_BSTSmallArrayHeapAllocator_384_ctor {
struct Member188
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x184];
	Member188 k188;
};
void BSTArrayBase_ctor(void* apThis);

Object* BSTArray_CoverSegment_BSTSmallArrayHeapAllocator_384_ctor(Object* apThis)
{
	apThis->u0 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k188);
	return apThis;
}
}   // namespace ns_BSTArray_CoverSegment_BSTSmallArrayHeapAllocator_384_ctor

// @f4 0x141018010  bscore/BSTArray.inl:102
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_ctor_CombatCoverUtilities {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A 12-byte item: three 32-bit values.
struct Unknown_Item {
    float x;
    float y;
    float z;
};

static const uint32_t kUnknown_ItemSize = 0xc;

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of 12-byte items on the heap allocator.
class Unknown {
public:
    Unknown(const Unknown& other);

    Unknown_Item* Data() const { return static_cast<Unknown_Item*>(allocator.data); }

    Unknown_Iterator<const Unknown_Item> begin() const
    {
        const Unknown_Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown_Iterator<const Unknown_Item>(first);
    }
    Unknown_Iterator<const Unknown_Item> end() const
    {
        const Unknown_Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator<const Unknown_Item>(last);
    }

    void Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, kUnknown_ItemSize);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }

    void Add(const Unknown_Item& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown_ItemSize);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown_Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies the items of other.
Unknown::Unknown(const Unknown& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    Reserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_ctor_CombatCoverUtilities

// @f4 0x141018240  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_float_6_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_float_6_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_float_6_ctor

// @f4 0x141018270  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_float_32_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_float_32_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x88);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_float_32_ctor

// @f4 0x1410182a0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BSTTuple_unsigned_char_float_64_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BSTTuple_unsigned_char_float_64_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x208);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_BSTTuple_unsigned_char_float_64_ctor

// @f4 0x1410182d0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_CombatCoverEdgeSegment_16_ctor {
void BSTArrayBase_ctor(void* self) throw();

struct Object
{
    uint32_t flags;                 // 0x00
    char pad04[0x184];
    BSTArrayBase array;             // 0x188
};

Object* BSTSmallArray_CombatCoverEdgeSegment_16_ctor(Object* self)
{
    self->flags = 0x80000000;
    BSTArrayBase_ctor(&self->array);
    return self;
}
}   // namespace ns_BSTSmallArray_CombatCoverEdgeSegment_16_ctor

// @f4 0x141018300  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_CoverSegment_32_ctor {
struct Member188
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x184];
	Member188 k188;
};
void BSTArrayBase_ctor(void* apThis);

Object* BSTSmallArray_CoverSegment_32_ctor(Object* apThis)
{
	apThis->u0 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k188);
	return apThis;
}
}   // namespace ns_BSTSmallArray_CoverSegment_32_ctor

// @f4 0x141018390  game/ai/combat/CombatBlackboard.inl:513
namespace ns_CombatBlackboardKey_NiPointer_CombatCoverLocation_ctor {
extern void* CombatBlackboardKey_NiPointer_CombatCoverLocation_vftable[];  // the vtable of CombatBlackboardKey<AITimeStamp> (src: RTTI)
extern __declspec(thread) uint32_t etMemContextS;  // this thread's context word

class CombatBlackboardKeyRegistry;

// src: RTTI (CombatBlackboardKey<AITimeStamp>), seen as its vtable.
struct CombatBlackboardKeyView_AITimeStamp {
    void** vtable;  // 00
};

void CombatBlackboardMemberBase_ctor(CombatBlackboardKeyView_AITimeStamp* key);  // the base part's constructor
CombatBlackboardKeyRegistry* BSTSingletonImplicit_CombatBlackboardManager_QInstance();  // the registry
void CombatBlackboardManager_AddMember(CombatBlackboardKeyRegistry* registry, CombatBlackboardKeyView_AITimeStamp* key);  // registers the key

// src: RTTI (CombatBlackboardKey<AITimeStamp>'s constructor, written out as a free function). Builds the base part,
// sets the vtable and registers the key with the thread's context word set to 0x71 for the call; returns it.
CombatBlackboardKeyView_AITimeStamp* CombatBlackboardKey_NiPointer_CombatCoverLocation_ctor(CombatBlackboardKeyView_AITimeStamp* key)
{
    CombatBlackboardMemberBase_ctor(key);
    key->vtable = CombatBlackboardKey_NiPointer_CombatCoverLocation_vftable;
    uint32_t saved = etMemContextS;
    etMemContextS = 0x71;
    CombatBlackboardManager_AddMember(BSTSingletonImplicit_CombatBlackboardManager_QInstance(), key);
    etMemContextS = saved;
    return key;
}
}   // namespace ns_CombatBlackboardKey_NiPointer_CombatCoverLocation_ctor

// @f4 0x141018400  game/ai/combat/CombatBlackboard.h:54
namespace ns_CombatBlackboardMember_ctor_NiPointer {
// Base constructor of the object.
void CombatBlackboardMemberBase_ctor(ConstructedObject* object);

extern const char CombatBlackboardMember_vftable_NiPointer;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatBlackboardMember_ctor_NiPointer(ConstructedObject* object)
{
    CombatBlackboardMemberBase_ctor(object);
    object->vtable = &CombatBlackboardMember_vftable_NiPointer;
    return object;
}
}   // namespace ns_CombatBlackboardMember_ctor_NiPointer

// @f4 0x141018590  game/ai/combat/CombatTunnelPath.inl:96
namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyFindCover {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFindCover[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyFindCover();
};
// Base class constructor.
void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyFindCover()
{
    CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(this);
    vftable = CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFindCover;
    return this;
}
}   // namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyFindCover

// @f4 0x1410185c0  game/ai/combat/CombatPathBuilder.h:175
namespace ns_CombatPathBuilderT_ctor_CombatPathingGoalPolicyFindCover {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatPathBuilderT_vftable_CombatPathingGoalPolicyFindCover[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatPathBuilderT_ctor_CombatPathingGoalPolicyFindCover();
};
// Base class constructor.
void CombatPathBuilderOpen_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatPathBuilderT_ctor_CombatPathingGoalPolicyFindCover()
{
    CombatPathBuilderOpen_ctor(this);
    vftable = CombatPathBuilderT_vftable_CombatPathingGoalPolicyFindCover;
    return this;
}
}   // namespace ns_CombatPathBuilderT_ctor_CombatPathingGoalPolicyFindCover

// @f4 0x141018630  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatCoverUtilities {
// Stand-in for the CombatPath base (src: RTTI); its constructor is CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement.
class CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement
{
public:
    CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement() throw();
    virtual ~CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement();

    char pad08[0xd0 - 0x8];
};


struct PathFields
{
    PathFields() throw() : f0(0), f1(0), f2(0), f3(0), f4(0), state(0), flag(0) {}
    void* f0;               // 0xd0
    void* f1;               // 0xd8
    void* f2;               // 0xe0
    void* f3;               // 0xe8
    void* f4;               // 0xf0
    uint32_t state;           // 0xf8
    uint8_t flag;           // 0xfc
};

class CombatPathData : public CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement
{
public:
    CombatPathData() throw() {}

    PathFields fields;
};

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathData
{
public:
    CombatPathT() throw();
    virtual ~CombatPathT();
};

template <>
CombatPathT<CombatSharedPathT<CombatCoveredPath>,
            CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>,
            CombatPathDestinationNone>::CombatPathT() throw()
{
    fields.state = 0x10000;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatCoverUtilities

// @f4 0x141018690  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatCoverUtilities {
class CombatPath
{
};


class CombatPathBase_CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement
{
public:
    CombatPathBase_CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement() throw();
    virtual void Dummy0();

    char pad08[0x98 - 8];
};

class CombatPathData : public CombatPathBase_CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement
{
public:
    CombatPathData() throw() : unknown98(0), unknownA0(0), unknownA8(0), unknownB0(0), unknownB8(0), flagC4(0) {}

    void* unknown98;        // 0x98
    void* unknownA0;        // 0xa0
    void* unknownA8;        // 0xa8
    void* unknownB0;        // 0xb0
    void* unknownB8;        // 0xb8
    uint32_t flagsC0;       // 0xc0
    uint8_t flagC4;         // 0xc4
};

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathData
{
public:
    CombatPathT() throw();

    virtual void Dummy();
};

typedef CombatPathT<CombatSharedPathT<CombatPath>,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone> FindCoverPath;

template <>
FindCoverPath::CombatPathT() throw()
{
    flagsC0 = 0x10000;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatCoverUtilities

// @f4 0x1410186f0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatCoverUtilities {
struct Object
{
	void** pVtable;
	char pad08[0x70];
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned int ua0;
	unsigned char ua4;
};
void CombatCoveredPath_ctor(Object* apThis);
extern void* CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover[];

Object* CombatPathT_ctor_CombatCoverUtilities(Object* apThis)
{
	CombatCoveredPath_ctor(apThis);
	apThis->u78 = 0;
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	apThis->u98 = 0;
	apThis->ua4 = 0;
	apThis->ua0 = 0x10000;
	apThis->pVtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;
	return apThis;
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatCoverUtilities

// @f4 0x1410187c0  game/ai/combat/combatpathingrequestgeneric.h:59
namespace ns_CombatPathingRequestGeneric_ctor_CombatCoverUtilities {
extern uint8_t CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindCover[];
void CombatPathingRequest_ctor();

uint64_t * CombatPathingRequestGeneric_ctor_CombatCoverUtilities(uint64_t *self,uint64_t *arGoalPolicy,uint64_t *arSearchPolicy)

{
  int64_t value1;

  CombatPathingRequest_ctor();
  *self = (uint64_t)CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindCover;
  self[0x2d] = *arGoalPolicy;
  self[0x2e] = arGoalPolicy[1];
  value1 = arGoalPolicy[1];
  if (value1 != 0) {
        _InterlockedIncrement((long *)((int *)(value1 + 8)));
  }
  self[0x2e] = value1;
  self[0x2f] = *arSearchPolicy;
  self[0x30] = arSearchPolicy[1];
  self[0x31] = arSearchPolicy[2];
  return self;
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatCoverUtilities

// @f4 0x141018850  game/ai/combat/combatpathingrequestgeneric.h:58
namespace ns_CombatPathingRequestGeneric_ctor_CombatCoverUtilities_2 {
struct CoverCandidate;
struct SearchContext;
struct CoverPathingRequest
{
    const void* dispatch;
    std::aligned_storage<0x160, 8>::type baseRequestState;
    CoverCandidate* firstCandidate;
    CoverCandidate* lastCandidate;
    CoverCandidate* selectedCandidate;
    SearchContext* searchContext;
    uint32_t searchSettings;
    bool destinationReady;
};

extern const void* const CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindCover[];
void CombatPathingRequest_ctor(CoverPathingRequest* request);

CoverPathingRequest* CombatPathingRequestGeneric_ctor_CombatCoverUtilities_2(CoverPathingRequest* request)
{
    CombatPathingRequest_ctor(request);
    request->dispatch = CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindCover;
    request->firstCandidate = 0;
    request->lastCandidate = 0;
    request->selectedCandidate = 0;
    request->searchContext = 0;
    bool& ready = request->destinationReady;
    ready = false;
    request->searchSettings = 0x10000;
    return request;
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatCoverUtilities_2

// @f4 0x1410189d0
namespace ns_CombatCoverSearchData_ctor_CombatCoverUtilities_2 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object;
struct CombatCoverSearchData;
struct Object3;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    unsigned char m28; // +0x28
    unsigned char m29; // +0x29
    unsigned char m2a; // +0x2a
    unsigned char m2b; // +0x2b
    unsigned char m2c; // +0x2c
    unsigned char m2d; // +0x2d
    unsigned char m2e; // +0x2e
    unsigned char m2f; // +0x2f
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    uint8_t pad54[0x4];
    unsigned char m58; // +0x58
    uint8_t pad59[0x17];
    Object3* m70; // +0x70
};

class CombatAimController;
struct CombatCoverSearchData
{
    CombatCoverSearchData(Object* __that);
    int hActor_iBits; // +0x0
    int Flags_Flags; // +0x4
    void* m8; // +0x8
    void* m10; // +0x10
    int fActorRadius; // +0x18
    int fActorHighAttackOffset; // +0x1c
    int fActorLowAttackOffset; // +0x20
    int fActorSpeed; // +0x24
    unsigned char ucActorMinCoverHeight; // +0x28
    unsigned char ucActorVeryLowCoverHeight; // +0x29
    unsigned char ucActorLowCoverHeight; // +0x2a
    unsigned char ucActorLowNarrowCoverHeight; // +0x2b
    unsigned char ucActorMidCoverHeight; // +0x2c
    unsigned char ucActorHighCoverHeight; // +0x2d
    unsigned char ucActorStandCoverHeight; // +0x2e
    unsigned char ucActorCrouchCoverHeight; // +0x2f
    int ActorLocation_x; // +0x30
    int ActorLocation_y; // +0x34
    int ActorLocation_z; // +0x38
    int ThreatLocation_x; // +0x3c
    int ThreatLocation_y; // +0x40
    int ThreatLocation_z; // +0x44
    int ThreatAimLocation_x; // +0x48
    int ThreatAimLocation_y; // +0x4c
    int ThreatAimLocation_z; // +0x50
    uint8_t pad54[0x4];
    unsigned char m58; // +0x58
    uint8_t pad59[0x17];
    void* spAimController_m_pObject; // +0x70
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void BSTArray_NiPoint3_BSTArrayHeapAllocator_ctor_CombatCoverUtilities(void*, void*);

// src: PC_PDB_2019 0x1410189d0
CombatCoverSearchData::CombatCoverSearchData(Object* __that)
{
    this->hActor_iBits = __that->m0;
    this->Flags_Flags = __that->m4;
    this->m8 = __that->m8;
    this->m10 = __that->m10;
    this->fActorRadius = __that->m18;
    this->fActorHighAttackOffset = __that->m1c;
    this->fActorLowAttackOffset = __that->m20;
    this->fActorSpeed = __that->m24;
    this->ucActorMinCoverHeight = __that->m28;
    this->ucActorVeryLowCoverHeight = __that->m29;
    this->ucActorLowCoverHeight = __that->m2a;
    this->ucActorLowNarrowCoverHeight = __that->m2b;
    this->ucActorMidCoverHeight = __that->m2c;
    this->ucActorHighCoverHeight = __that->m2d;
    this->ucActorStandCoverHeight = __that->m2e;
    this->ucActorCrouchCoverHeight = __that->m2f;
    this->ActorLocation_x = __that->m30;
    this->ActorLocation_y = __that->m34;
    this->ActorLocation_z = __that->m38;
    this->ThreatLocation_x = __that->m3c;
    this->ThreatLocation_y = __that->m40;
    this->ThreatLocation_z = __that->m44;
    this->ThreatAimLocation_x = __that->m48;
    this->ThreatAimLocation_y = __that->m4c;
    this->ThreatAimLocation_z = __that->m50;
    BSTArray_NiPoint3_BSTArrayHeapAllocator_ctor_CombatCoverUtilities(&this->m58, &__that->m58);
    this->spAimController_m_pObject = __that->m70;
    void* value2 = __that->m70;
    if (__that->m70 != 0)
    {
        void* value = __that->m70;
        _InterlockedIncrement((long*)&__that->m70->m8);
        value2 = value;
    }
    this->spAimController_m_pObject = value2;
}
}   // namespace ns_CombatCoverSearchData_ctor_CombatCoverUtilities_2

// @f4 0x141018ac0
namespace ns_CombatCoverSearchDebugData_ctor {
extern "C" {
    void BSTArrayHeapAllocator_ctor(void* p);
    void BSTArrayBase_ctor(void* p);
    extern long NiRefObject_ms_uiObjects;
}

// src: RTTI — ??_7NiRefObject@@6B@ and ??_R0?AVNiRefObject@@@8 in the executable.
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() {}

    uint32_t refCount;
};

// src: RTTI — ??_7CombatCoverSearchDebugData@@6B@ and ??_R0?AVCombatCoverSearchDebugData@@@8.
class CombatCoverSearchDebugData : public NiRefObject {
public:
    CombatCoverSearchDebugData();
    virtual ~CombatCoverSearchDebugData() {}

    void* volatile m_first;
    void* volatile m_second;
    void* volatile m_third;
    unsigned char m_arrays[0x20];
};

CombatCoverSearchDebugData::CombatCoverSearchDebugData()
    : m_first(nullptr), m_second(nullptr), m_third(nullptr)
{
    unsigned char* p = m_arrays;
    BSTArrayHeapAllocator_ctor(p);
    BSTArrayBase_ctor(p + 0x10);
}
}   // namespace ns_CombatCoverSearchDebugData_ctor

// @f4 0x141018ba0  game/ai/combat/CombatCoverUtilities.cpp:1613
namespace ns_CoverHeightArray_ctor {
extern "C" void BSTArrayBase_ctor(BSTArrayBase* pBase);

struct CoverHeightArray {
    uint32_t m_uField00;
    uint8_t m_pad04[0x204];
    BSTArrayBase m_kBase208;
    uint32_t m_uField20c;
    uint8_t m_ucField210;
    uint8_t m_ucField211;
};

CoverHeightArray* CoverHeightArray_ctor(CoverHeightArray* self)
{
    self->m_uField00 = 0x80000000;
    BSTArrayBase_ctor(&self->m_kBase208);
    self->m_ucField210 = 0xff;
    self->m_ucField211 = 0;
    return self;
}
}   // namespace ns_CoverHeightArray_ctor

// @f4 0x141018e80  bscore/BSTArray.inl:155
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_24_dtor {
// BSTArray_float_BSTSmallArrayHeapAllocator_24_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_float_BSTSmallArrayHeapAllocator_24_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray::BSTArray_float_BSTSmallArrayHeapAllocator_24_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_24_dtor

// @f4 0x141018ec0  bscore/BSTArray.inl:155
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_128_dtor {
// BSTArray_float_BSTSmallArrayHeapAllocator_128_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_float_BSTSmallArrayHeapAllocator_128_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 88
};

void SmallArray::BSTArray_float_BSTSmallArrayHeapAllocator_128_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_128_dtor

// @f4 0x141018f00  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_uchar_512 {
// BSTArray_dtor_uchar_512: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
    uint64_t buffer188;  // 188
    uint64_t buffer190;  // 190
    uint64_t buffer198;  // 198
    uint64_t buffer1A0;  // 1A0
    uint64_t buffer1A8;  // 1A8
    uint64_t buffer1B0;  // 1B0
    uint64_t buffer1B8;  // 1B8
    uint64_t buffer1C0;  // 1C0
    uint64_t buffer1C8;  // 1C8
    uint64_t buffer1D0;  // 1D0
    uint64_t buffer1D8;  // 1D8
    uint64_t buffer1E0;  // 1E0
    uint64_t buffer1E8;  // 1E8
    uint64_t buffer1F0;  // 1F0
    uint64_t buffer1F8;  // 1F8
    uint64_t buffer200;  // 200
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_dtor_uchar_512();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 208
};

void SmallArray::BSTArray_dtor_uchar_512()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_dtor_uchar_512

// @f4 0x141018f40  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_bhkCollisionQueryResultHandle {
struct BSTTupleBhkCollisionQueryResultHandleFloat;  // BSTTuple<bhkCollisionQueryResultHandle,float>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>, BSTArrayHeapAllocator>
struct BSTTupleBhkCollisionQueryResultHandleFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_bhkCollisionQueryResultHandle();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBhkCollisionQueryResultHandleFloatArray::BSTArray_dtor_bhkCollisionQueryResultHandle()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_bhkCollisionQueryResultHandle

// @f4 0x141018f80  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatCoverSearchDebugData_EdgeData_BSTArrayHeapAllocator_dtor {
struct CombatCoverSearchDebugData_EdgeData;  // CombatCoverSearchDebugData::EdgeData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatCoverSearchDebugData::EdgeData, BSTArrayHeapAllocator>
struct CombatCoverSearchDebugData_EdgeDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatCoverSearchDebugData_EdgeData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatCoverSearchDebugData_EdgeDataArray::BSTArray_CombatCoverSearchDebugData_EdgeData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatCoverSearchDebugData_EdgeData_BSTArrayHeapAllocator_dtor

// @f4 0x141018fc0  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_dtor {
struct CombatCoverEdge;  // CombatCoverEdge
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatCoverEdge, BSTArrayHeapAllocator>
struct CombatCoverEdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatCoverEdgeArray::BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_dtor

// @f4 0x141019000  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_dtor {
struct CombatCoverEdgeLocation;  // CombatCoverEdgeLocation
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator>
struct CombatCoverEdgeLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatCoverEdgeLocationArray::BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_dtor

// @f4 0x141019040  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatCoverEdgeSegment_BSTSmallArrayHeapAllocator_384_dtor {
// BSTArray_CombatCoverEdgeSegment_BSTSmallArrayHeapAllocator_384_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_CombatCoverEdgeSegment_BSTSmallArrayHeapAllocator_384_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 188
};

void SmallArray::BSTArray_CombatCoverEdgeSegment_BSTSmallArrayHeapAllocator_384_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_CombatCoverEdgeSegment_BSTSmallArrayHeapAllocator_384_dtor

// @f4 0x141019080  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_dtor {
struct CombatCoverEdgeSegment;  // CombatCoverEdgeSegment
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator>
struct CombatCoverEdgeSegmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatCoverEdgeSegmentArray::BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_dtor

// @f4 0x1410190c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_CoverSegment_BSTSmallArrayHeapAllocator_384_dtor {
// BSTArray_CoverSegment_BSTSmallArrayHeapAllocator_384_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_CoverSegment_BSTSmallArrayHeapAllocator_384_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 188
};

void SmallArray::BSTArray_CoverSegment_BSTSmallArrayHeapAllocator_384_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_CoverSegment_BSTSmallArrayHeapAllocator_384_dtor

// @f4 0x141019230
namespace ns_BSTSmallArray_float_6_dtor {
// BSTSmallArray_float_6_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_float_6_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray::BSTSmallArray_float_6_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_float_6_dtor

// @f4 0x141019270
namespace ns_BSTSmallArray_float_32_dtor {
// BSTSmallArray_float_32_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_float_32_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 88
};

void SmallArray::BSTSmallArray_float_32_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_float_32_dtor

// @f4 0x1410192b0
namespace ns_BSTSmallArray_BSTTuple_unsigned_char_float_64_dtor {
// BSTSmallArray_BSTTuple_unsigned_char_float_64_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
    uint64_t buffer188;  // 188
    uint64_t buffer190;  // 190
    uint64_t buffer198;  // 198
    uint64_t buffer1A0;  // 1A0
    uint64_t buffer1A8;  // 1A8
    uint64_t buffer1B0;  // 1B0
    uint64_t buffer1B8;  // 1B8
    uint64_t buffer1C0;  // 1C0
    uint64_t buffer1C8;  // 1C8
    uint64_t buffer1D0;  // 1D0
    uint64_t buffer1D8;  // 1D8
    uint64_t buffer1E0;  // 1E0
    uint64_t buffer1E8;  // 1E8
    uint64_t buffer1F0;  // 1F0
    uint64_t buffer1F8;  // 1F8
    uint64_t buffer200;  // 200
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_BSTTuple_unsigned_char_float_64_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 208
};

void SmallArray::BSTSmallArray_BSTTuple_unsigned_char_float_64_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_BSTTuple_unsigned_char_float_64_dtor

// @f4 0x1410192f0
namespace ns_BSTSmallArray_CombatCoverEdgeSegment_16_dtor {

// The count and storage core of a small-array allocator with an inline buffer.  src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore {
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        CombatCoverEdgeSegment InternalBuffer[16];
        void* pExternal;
    } Buffer;
};

// A small array: the allocator followed by the element count.  src: PDB 1.10.155
struct BSTSmallArrayExtendedBuffer {
    BSTSmallArrayHeapAllocatorCore Core;
    BSTArrayBase Base;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore* pCore);
void BSTArrayBase_dtor(BSTArrayBase* pBase);

// BSTSmallArray<CombatCoverEdgeSegment,16>::~BSTSmallArray<CombatCoverEdgeSegment,16>  // src: PDB 1.10.155
void BSTSmallArray_CombatCoverEdgeSegment_16_dtor(BSTSmallArrayExtendedBuffer* pThis)
{
    void* pBuffer;
    if (pThis->Core.uiUsingInternalBuffer)
        pBuffer = pThis->Core.Buffer.InternalBuffer;
    else
        pBuffer = pThis->Core.Buffer.pExternal;
    if (pBuffer != nullptr)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&pThis->Core);
        pThis->Base.size = 0;
    }
    BSTArrayBase_dtor(&pThis->Base);
}
}   // namespace ns_BSTSmallArray_CombatCoverEdgeSegment_16_dtor

// @f4 0x141019330
namespace ns_BSTSmallArray_CoverSegment_32_dtor {
// BSTSmallArray_CoverSegment_32_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_CoverSegment_32_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 188
};

void SmallArray::BSTSmallArray_CoverSegment_32_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_CoverSegment_32_dtor

// @f4 0x1410193b0
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
// Drops the reference held at +1D8 (deleting the object when the count reaches zero), then runs the base cleanup.

struct CombatCoverSearch
{
	virtual void Unk00();
	virtual void DeleteThis();

	long m_uiRefCount;  // 08
};

struct RefHolder
{
	void CombatNavmeshSearch_dtor();
	void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel();

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	CombatCoverSearch* ref;        // 1D8
};

void RefHolder::CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel()
{
	CombatCoverSearch* held = ref;
	if (held && _InterlockedDecrement(&held->m_uiRefCount) == 0)
		held->DeleteThis();
	CombatNavmeshSearch_dtor();
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x1410193e0
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard {
// Destructor body: releases the counted reference at +0x1D8 (destroying the object when it drops to zero), then runs
// the base cleanup.

class CombatCoverSearch
{
public:
	virtual void Unk00();
	virtual void DeleteThis();  // 08

	long m_uiRefCount;  // 08
};

struct Object
{
	void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard();
	void CombatNavmeshSearch_dtor();

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	CombatCoverSearch* object;  // 1D8
};

void Object::CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard()
{
	CombatCoverSearch* held = object;
	if (held && _InterlockedDecrement(&held->m_uiRefCount) == 0)
		held->DeleteThis();
	CombatNavmeshSearch_dtor();
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard

// @f4 0x141019410
namespace ns_CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyFindCover {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void CombatNavmeshSearch_dtor(void* apThis);

void CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyFindCover(char* apThis)
{
	NiRefObject* pObject = *reinterpret_cast<NiRefObject**>(apThis + 0x1d8);
	if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
		pObject->DeleteThis();
	CombatNavmeshSearch_dtor(apThis);
}
}   // namespace ns_CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyFindCover

// @f4 0x141019440
namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyFindCover {
void CombatRayCastPath_dtor(void*);
void CombatPathBuilder_dtor(void*);

void CombatPathBuilderT_dtor_CombatPathingGoalPolicyFindCover(void* apArg1)
{
    CombatRayCastPath_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x80));
    CombatPathBuilder_dtor(apArg1);
}
}   // namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyFindCover

// @f4 0x141019480
namespace ns_CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindCover {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The part of a combat path request generic over the FindCover goal policy that this teardown touches: the
// reference-counted pointer at +0 and the goal's at +0x10.
struct CombatPathRequestFindCover19480
{
	NiPointer<CombatPathingRequest> m_request;  // 0
	uint64_t unk8;  // 8
	NiPointer<NiRefObject>      m_goal;     // 10

	void CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindCover();
};

// The teardown written out: the goal pointer is released first, then the request's pointer (members in reverse order).
void CombatPathRequestFindCover19480::CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindCover()
{
	m_goal.Release();
	m_request.Release();
}
}   // namespace ns_CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindCover

// @f4 0x1410194d0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;

// A combat path (shared covered path, cover request): the shared-path base part (torn down by CombatSharedPathT_CombatCoveredPath_dtor)
// up to +0xd0, then two reference-counted pointers of the request.
struct CombatPathFindCover194d0
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	uint64_t unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;         // 98-CF
	NiPointer<CombatPathingRequest> m_request;  // D0
	uint64_t                    unkD8;      // D8
	NiPointer<NiRefObject>      m_goal;     // E0

	void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatCoveredPath_dtor();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0xe0 and +0xd0, then the base part's teardown.
void CombatPathFindCover194d0::CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goal.Release();
	m_request.Release();
	CombatSharedPathT_CombatCoveredPath_dtor();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141019540  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;

// A combat path (shared path, cover request): the shared-path base part (torn down by CombatSharedPathT_CombatPath_dtor_CombatPath)
// up to +0x98, then two reference-counted pointers of the request.
struct CombatPathFindCover19540
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	NiPointer<CombatPathingRequest> m_request;  // 98
	uint64_t                    unkA0;      // A0
	NiPointer<NiRefObject>      m_goal;     // A8

	void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatPath_dtor_CombatPath();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0xa8 and +0x98, then the base part's teardown.
void CombatPathFindCover19540::CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goal.Release();
	m_request.Release();
	CombatSharedPathT_CombatPath_dtor_CombatPath();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x1410195b0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The base part's class: only its virtual destructor is used here.
class CombatCoveredPath
{
public:
	virtual ~CombatCoveredPath();
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;

// A combat path (covered path, FindCover request, None destination): the CombatCoveredPath base part (destroyed by ~CombatCoveredPath)
// up to +0x78, then two reference-counted pointers of the request.
struct CombatPathFindCover195b0
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70;  // 58-77
	NiPointer<CombatPathingRequest> m_request;  // 78
	uint64_t unk80;  // 80-87
	NiPointer<NiRefObject>      m_goal;     // 88

	void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();
	void CombatPath_Fail();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0x88 and +0x78, then the base part's teardown.
void CombatPathFindCover195b0::CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover()
{
	m_vtable = &CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goal.Release();
	m_request.Release();
	reinterpret_cast<CombatCoveredPath*>(this)->CombatCoveredPath::~CombatCoveredPath();
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141019620  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;

// A combat path (plain path, cover request): the path base part (torn down by CombatPath_dtor)
// up to +0x40, then two reference-counted pointers of the request.
struct CombatPathFindCover19620
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38;                       // 18-3F
	NiPointer<CombatPathingRequest> m_request;  // 40
	uint64_t                    unk48;      // 48
	NiPointer<NiRefObject>      m_goal;     // 50

	void CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyFindCover_CombatPathDestinationNone();
	void CombatPath_Fail();
	void CombatPath_dtor();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0x50 and +0x40, then the base part's teardown.
void CombatPathFindCover19620::CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyFindCover_CombatPathDestinationNone()
{
	m_vtable = &CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goal.Release();
	m_request.Release();
	CombatPath_dtor();
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141019690
namespace ns_CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFindCover {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x170];
	NiRefObject* p170;
};
void CombatPathingRequest_dtor(Object* apThis);

void CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFindCover(Object* apThis)
{
	if (NiRefObject* p170 = apThis->p170)
	{
		if (_InterlockedDecrement(&p170->m_uiRefCount) == 0)
			p170->DeleteThis();
	}
	CombatPathingRequest_dtor(apThis);
}
}   // namespace ns_CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFindCover

// @f4 0x141019720
namespace ns_CombatCoverSearchDebugData_dtor {
struct CombatCoverSearchDebugData;
struct NiRefObject;

void CombatObjectBase_dtor(CombatCoverSearchDebugData*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

struct CombatCoverSearchDebugData
{
    uint8_t pad0[0x10];
    NiRefObject* spCoverSearch;
    NiRefObject* spPathingDebugData;
    NiRefObject* spSearchArea;
    void* ResultArray_pBuffer;
    uint8_t pad30[0x8];
    int ResultArray_iSize;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
};

struct Arr
{
    void* data;
    uint64_t capacity;
    uint32_t size;
};

static inline void Release(NiRefObject** slot)
{
    NiRefObject* obj = *slot;
    if (obj != 0)
    {
        long count0 = _InterlockedDecrement((long*)&obj->m_uiRefCount);
        if (count0 == 0)
        {
            obj->DeleteThis();
        }
    }
}

static inline void ClearArr(Arr* a)
{
    if (a->data != 0)
    {
        BSTArrayHeapAllocator_Deallocate(a);
        a->size = 0;
    }
    BSTArrayBase_dtor(&a->size);
    BSTArrayHeapAllocator_dtor(a);
}

void CombatCoverSearchDebugData_dtor(CombatCoverSearchDebugData* apArg1)
{
    ClearArr((Arr*)&apArg1->ResultArray_pBuffer);
    Release(&apArg1->spSearchArea);
    Release(&apArg1->spPathingDebugData);
    Release(&apArg1->spCoverSearch);
    CombatObjectBase_dtor(apArg1);
}
}   // namespace ns_CombatCoverSearchDebugData_dtor

// @f4 0x1410197b0
namespace ns_CombatEnterCoverPathController_dtor {
struct NiRefObject {
    virtual void unk00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct CombatEnterCoverPathController {
    uint8_t unk00[0x10];
    NiRefObject* spNextController;
    NiRefObject* spCoverLocation;
    NiRefObject* spDisableAimController;
    NiRefObject* spTweener;
};

void CombatObjectBase_dtor(CombatEnterCoverPathController* owner);

void CombatEnterCoverPathController_dtor(CombatEnterCoverPathController* owner) {
    NiRefObject* first = owner->spTweener;
    if (first) {
        long remaining = _InterlockedDecrement(&first->m_uiRefCount);
        if (remaining == 0) first->DeleteThis();
    }
    NiRefObject* second = owner->spDisableAimController;
    if (second) {
        long remaining = _InterlockedDecrement(&second->m_uiRefCount);
        if (remaining == 0) second->DeleteThis();
    }
    NiRefObject* third = owner->spCoverLocation;
    if (third) {
        long remaining = _InterlockedDecrement(&third->m_uiRefCount);
        if (remaining == 0) third->DeleteThis();
    }
    NiRefObject* fourth = owner->spNextController;
    if (fourth) {
        long remaining = _InterlockedDecrement(&fourth->m_uiRefCount);
        if (remaining == 0) fourth->DeleteThis();
    }
    CombatObjectBase_dtor(owner);
}
}   // namespace ns_CombatEnterCoverPathController_dtor

// @f4 0x141019830
namespace ns_CoverHeightArray_dtor {
// CoverHeightArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
    uint64_t buffer188;  // 188
    uint64_t buffer190;  // 190
    uint64_t buffer198;  // 198
    uint64_t buffer1A0;  // 1A0
    uint64_t buffer1A8;  // 1A8
    uint64_t buffer1B0;  // 1B0
    uint64_t buffer1B8;  // 1B8
    uint64_t buffer1C0;  // 1C0
    uint64_t buffer1C8;  // 1C8
    uint64_t buffer1D0;  // 1D0
    uint64_t buffer1D8;  // 1D8
    uint64_t buffer1E0;  // 1E0
    uint64_t buffer1E8;  // 1E8
    uint64_t buffer1F0;  // 1F0
    uint64_t buffer1F8;  // 1F8
    uint64_t buffer200;  // 200
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct CoverHeightArray {
    void CoverHeightArray_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 208
};

void CoverHeightArray::CoverHeightArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_CoverHeightArray_dtor

// @f4 0x141019870  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_CombatCoverLocation_operator_assign_CombatCoverUtilities(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1410198b0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatPathingDebugData_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_CombatPathingDebugData_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_CombatPathingDebugData_operator_assign

// @f4 0x1410198f0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatPathingTweener_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_CombatPathingTweener_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_CombatPathingTweener_operator_assign

// @f4 0x141019930
namespace ns_CombatPathingGoalPolicyFindCover_operator_assign {
class NiRefObject
{
public:
    virtual void Unknown00();
    virtual void DeleteThis();   // 0x08

    volatile long refCount;      // 0x08
};

class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& other)
    {
        NiRefObject* old = object;
        NiRefObject* incoming = other.object;
        if (old != incoming)
        {
            if (incoming)
                _InterlockedIncrement(&incoming->refCount);
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }

    NiRefObject* object;
};

struct Binding
{
    void* owner;                    // 0x00
    NiPointer target;     // 0x08

    Binding& CombatPathingGoalPolicyFindCover_operator_assign(const Binding& other);
};

// Copy assignment: copies the owner and re-points the reference-counted target.
Binding& Binding::CombatPathingGoalPolicyFindCover_operator_assign(const Binding& other)
{
    owner = other.owner;
    target = other.target;
    return *this;
}
}   // namespace ns_CombatPathingGoalPolicyFindCover_operator_assign

// @f4 0x141019c20
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatCoverUtilities {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatCoverUtilities

// @f4 0x141019c70
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatCoverUtilities {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatCoverUtilities

// @f4 0x141019cc0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatCoverUtilities {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatCoverUtilities

// @f4 0x141019d10
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatCoverUtilities {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatCoverUtilities

// @f4 0x141019d60
namespace ns_AutoRegisterCombatObject_CombatCoverLocation_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoverLocation;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCoverLocation@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCoverLocation, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatCoverLocation@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCoverLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatCoverLocation, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatCoverLocation@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatCoverLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatCoverLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatCoverLocation@@@@)
template <>
class AutoRegisterCombatObject<CombatCoverLocation> : public AutoRegisterCreator<CombatCoverLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatCoverLocation>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatCoverLocation>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatCoverLocation>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatCoverLocation_scalar_deleting_dtor

// @f4 0x141019db0
namespace ns_AutoRegisterCombatObject_CombatCoverSearch_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoverSearch;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCoverSearch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCoverSearch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatCoverSearch@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatCoverSearch, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatCoverSearch@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatCoverSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatCoverSearch@@@@)
template <>
class AutoRegisterCombatObject<CombatCoverSearch> : public AutoRegisterCreator<CombatCoverSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatCoverSearch>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatCoverSearch>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatCoverSearch>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatCoverSearch_scalar_deleting_dtor

// @f4 0x141019e00
namespace ns_AutoRegisterCombatObject_CombatCoverSearchDebugData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoverSearchDebugData;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCoverSearchDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatCoverSearchDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatCoverSearchDebugData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatCoverSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatCoverSearchDebugData@@@@)
template <>
class AutoRegisterCombatObject<CombatCoverSearchDebugData> : public AutoRegisterCreator<CombatCoverSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatCoverSearchDebugData>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatCoverSearchDebugData>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatCoverSearchDebugData>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatCoverSearchDebugData_scalar_deleting_dtor

// @f4 0x141019e50
namespace ns_AutoRegisterCombatObject_CombatCoverSearchResult_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoverSearchResult;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCoverSearchResult@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatCoverSearchResult@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatCoverSearchResult@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatCoverSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatCoverSearchResult@@@@)
template <>
class AutoRegisterCombatObject<CombatCoverSearchResult> : public AutoRegisterCreator<CombatCoverSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatCoverSearchResult>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatCoverSearchResult>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatCoverSearchResult>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatCoverSearchResult_scalar_deleting_dtor

// @f4 0x141019ea0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatEnterCoverPathController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatEnterCoverPathController;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatEnterCoverPathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatEnterCoverPathController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatEnterCoverPathController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatEnterCoverPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatEnterCoverPathController@@@@)
template <>
class AutoRegisterCombatObject<CombatEnterCoverPathController> : public AutoRegisterCreator<CombatEnterCoverPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatEnterCoverPathController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatEnterCoverPathController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatEnterCoverPathController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatEnterCoverPathController

// @f4 0x141019ef0
namespace ns_AutoRegisterCombatObject_CombatMantlePathController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMantlePathController;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMantlePathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMantlePathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMantlePathController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMantlePathController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMantlePathController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMantlePathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMantlePathController@@@@)
template <>
class AutoRegisterCombatObject<CombatMantlePathController> : public AutoRegisterCreator<CombatMantlePathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMantlePathController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMantlePathController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMantlePathController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMantlePathController_scalar_deleting_dtor

// @f4 0x141019f40
namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover {
extern "C" {
    extern void* IPathBuilderFactoryBase_vftable[];
    extern void* IBSTCreator_BSPathingRequest_vftable[];
    extern void* IBSTCreator_CombatObjectBase_vftable[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern MemoryManager MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
}

struct Creators {
    void* v0;
    void* v1;
    void* v2;
    void* v3;
    void* v4;
    void* v5;
    // Restores factory base vtables and optionally frees object memory.
    // src: RTTI
    void* ScalarDtor(uint32_t flags);
};

void* Creators::ScalarDtor(uint32_t flags) {
    v5 = IBSTCreator_CombatObjectBase_vftable;
    v4 = IBSTCreator_CombatObjectBase_vftable;
    v3 = IBSTCreator_CombatObjectBase_vftable;
    v2 = IBSTCreator_CombatObjectBase_vftable;
    v1 = IPathBuilderFactoryBase_vftable;
    v0 = IBSTCreator_BSPathingRequest_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover

// @f4 0x141019fc0
namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover {

template<class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

typedef IBSTCreator<CombatObjectBase> CombatCreator;

struct CombatCreatorGroup
{
    CombatCreator creators[4];
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

CombatCreatorGroup* AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover(CombatCreatorGroup* group, uint32_t flags)
{
    group->creators[3].CombatCreator::~IBSTCreator();
    group->creators[2].CombatCreator::~IBSTCreator();
    group->creators[1].CombatCreator::~IBSTCreator();
    group->creators[0].CombatCreator::~IBSTCreator();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, group, false);
    }
    return group;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover

// @f4 0x14101a020
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatCoverUtilities {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatCoverUtilities

// @f4 0x14101a070
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatCoverUtilities {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatCoverUtilities

// @f4 0x14101a0c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatCoverUtilities {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatCoverUtilities

// @f4 0x14101a110
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatCoverUtilities {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatCoverUtilities

// @f4 0x14101a160
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindCover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101a1b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatCoverLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoverLocation;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCoverLocation@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCoverLocation, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatCoverLocation@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCoverLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatCoverLocation, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatCoverLocation@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatCoverLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatCoverLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatCoverLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatCoverLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatCoverLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatCoverLocation

// @f4 0x14101a200
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatCoverSearch {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoverSearch;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCoverSearch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCoverSearch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatCoverSearch@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatCoverSearch, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatCoverSearch@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatCoverSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatCoverSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatCoverSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatCoverSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatCoverSearch

// @f4 0x14101a250
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatCoverSearchDebugData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoverSearchDebugData;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCoverSearchDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatCoverSearchDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatCoverSearchDebugData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatCoverSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatCoverSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatCoverSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatCoverSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatCoverSearchDebugData

// @f4 0x14101a2a0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatCoverSearchResult {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoverSearchResult;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCoverSearchResult@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatCoverSearchResult@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatCoverSearchResult@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatCoverSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatCoverSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatCoverSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatCoverSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatCoverSearchResult

// @f4 0x14101a2f0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatEnterCoverPathController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatEnterCoverPathController;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatEnterCoverPathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatEnterCoverPathController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatEnterCoverPathController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatEnterCoverPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatEnterCoverPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatEnterCoverPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatEnterCoverPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatEnterCoverPathController

// @f4 0x14101a340
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMantlePathController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMantlePathController;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMantlePathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMantlePathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMantlePathController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMantlePathController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMantlePathController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMantlePathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatMantlePathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatMantlePathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatMantlePathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMantlePathController

// @f4 0x14101a390
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoverUtilities {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoverUtilities

// @f4 0x14101a3e0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatCoverUtilities {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatCoverUtilities

// @f4 0x14101a430
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatCoverUtilities {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatCoverUtilities

// @f4 0x14101a480
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatCoverUtilities {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatCoverUtilities

// @f4 0x14101a4d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindCover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101a520
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatCoverLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoverLocation;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCoverLocation@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCoverLocation, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatCoverLocation@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCoverLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatCoverLocation, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatCoverLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatCoverLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatCoverLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatCoverLocation

// @f4 0x14101a570
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatCoverSearch {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoverSearch;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCoverSearch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCoverSearch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatCoverSearch@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatCoverSearch, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatCoverSearch

// @f4 0x14101a5c0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatCoverSearchDebugData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoverSearchDebugData;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCoverSearchDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatCoverSearchDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatCoverSearchDebugData

// @f4 0x14101a610
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatCoverSearchResult {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoverSearchResult;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCoverSearchResult@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatCoverSearchResult@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatCoverSearchResult

// @f4 0x14101a660
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatEnterCoverPathController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatEnterCoverPathController;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatEnterCoverPathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatEnterCoverPathController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatEnterCoverPathController

// @f4 0x14101a6b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMantlePathController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMantlePathController;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMantlePathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMantlePathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMantlePathController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMantlePathController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMantlePathController

// @f4 0x14101a700
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class AutoRegisterPathBuilderFactory;

template <class T0, class T1> class CombatPathingRequestGeneric;

// src: RTTI (.?AV?$AutoRegisterPathBuilderFactory@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathingRequestBuilder@@@@)
template <>
class AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder> : public CombatPathingRequestBuilder {
public:
    virtual ~AutoRegisterPathBuilderFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>* object, unsigned int flags)
{
    object->AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::~AutoRegisterPathBuilderFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover

// @f4 0x14101a750
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T0, class T1, int T2> struct AutoRegisterSmartPtrDerivedPathingType;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterSmartPtrDerivedPathingType@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@$0EA@@@)
template <>
struct AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64> : public AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType() {}
};

// src: RTTI (slot 0 of AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>* object, unsigned int flags)
{
    object->AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover

// @f4 0x14101a7a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatCoverUtilities {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatCoverUtilities

// @f4 0x14101a7f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatCoverUtilities {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatCoverUtilities

// @f4 0x14101a840
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatCoverUtilities {
// The head of a creator object: its vtable slot.  src: RTTI
// (??_7?$IBSTCreator@VCombatObjectBase@@@@6B@)
struct IBSTCreatorBase {
    void* vtable;   // 0x00
};

extern "C" unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern int32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* heapLock, int32_t* heapState);
extern "C" void MemoryManager_Deallocate(void* heapLock, void* block, int32_t mode);

// Scalar deleting destructor: restore the vtable, then free through the
// engine heap when the deleting flag is set.  src: RTTI
IBSTCreatorBase* IBSTCreator_CombatObjectBase_dtor(IBSTCreatorBase* creator, unsigned char flags)
{
    creator->vtable = IBSTCreator_CombatObjectBase_vftable;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatCoverUtilities

// @f4 0x14101a890
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101a8e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindCover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101a930
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatCoverLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoverLocation;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCoverLocation@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCoverLocation, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatCoverLocation, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatCoverLocation, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatCoverLocation, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatCoverLocation

// @f4 0x14101a980
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatCoverSearch {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoverSearch;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCoverSearch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCoverSearch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatCoverSearch

// @f4 0x14101a9d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatCoverSearchDebugData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoverSearchDebugData;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCoverSearchDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatCoverSearchDebugData

// @f4 0x14101aa20
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatCoverSearchResult {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoverSearchResult;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCoverSearchResult@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatCoverSearchResult

// @f4 0x14101aa70
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatEnterCoverPathController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatEnterCoverPathController;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatEnterCoverPathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatEnterCoverPathController

// @f4 0x14101aac0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMantlePathController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMantlePathController;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMantlePathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMantlePathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMantlePathController

// @f4 0x14101ab10
namespace ns_CombatBlackboardKey_NiPointer_CombatCoverLocation_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoverLocation;

template <class T> class CombatBlackboardKey;

template <class T> class NiPointer;

void CombatBlackboardMemberBase_dtor(CombatBlackboardKey<NiPointer<CombatCoverLocation>>* object);  // CombatBlackboardKey<NiPointer<CombatCoverLocation>>'s destructor

// src: RTTI (slot 0 of CombatBlackboardKey<NiPointer<CombatCoverLocation>>'s vtable, .?AV?$CombatBlackboardKey@V?$NiPointer@VCombatCoverLocation@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBlackboardKey<NiPointer<CombatCoverLocation>>* object, unsigned int flags)
{
    CombatBlackboardMemberBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBlackboardKey_NiPointer_CombatCoverLocation_scalar_deleting_dtor

// @f4 0x14101ab70
namespace ns_CombatBlackboardMember_scalar_deleting_dtor_NiPointer {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBlackboardMemberBase;

class CombatCoverLocation;

template <class T0, class T1> class CombatBlackboardMember;

template <class T> class NiPointer;

void CombatBlackboardMemberBase_dtor(CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>* object);  // CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>'s destructor

// src: RTTI (slot 0 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>'s vtable, .?AV?$CombatBlackboardMember@VCombatBlackboardMemberBase@@V?$NiPointer@VCombatCoverLocation@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>* object, unsigned int flags)
{
    CombatBlackboardMemberBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBlackboardMember_scalar_deleting_dtor_NiPointer

// @f4 0x14101abd0
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x1d8];
	NiRefObject* p1d8;
};
void CombatNavmeshSearch_dtor(Object* apThis);

Object* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p1d8 = apThis->p1d8)
	{
		if (_InterlockedDecrement(&p1d8->m_uiRefCount) == 0)
			p1d8->DeleteThis();
	}
	CombatNavmeshSearch_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x14101ac50
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x1d8];
	NiRefObject* p1d8;
};
void CombatNavmeshSearch_dtor(Object* apThis);

Object* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p1d8 = apThis->p1d8)
	{
		if (_InterlockedDecrement(&p1d8->m_uiRefCount) == 0)
			p1d8->DeleteThis();
	}
	CombatNavmeshSearch_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard

// @f4 0x14101acd0
namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x1d8];
	NiRefObject* p1d8;
};
void CombatNavmeshSearch_dtor(Object* apThis);

Object* CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p1d8 = apThis->p1d8)
	{
		if (_InterlockedDecrement(&p1d8->m_uiRefCount) == 0)
			p1d8->DeleteThis();
	}
	CombatNavmeshSearch_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover

// @f4 0x14101ad50
namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);


struct Object
{
	char pad00[0x80];
	CombatRayCastPath k80;
};
void CombatRayCastPath_dtor(void* apThis);
void CombatPathBuilder_dtor(Object* apThis);

Object* CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover(Object* apThis, unsigned int auiFlags)
{
	CombatRayCastPath_dtor(&apThis->k80);
	CombatPathBuilder_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover

// @f4 0x14101adc0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoverUtilities {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>* object);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s destructor

// src: RTTI (slot 0 of CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s vtable, .?AV?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>* object, unsigned int flags)
{
    CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoverUtilities

// @f4 0x14101ae20
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>* object);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s destructor

// src: RTTI (slot 0 of CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s vtable, .?AV?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>* object, unsigned int flags)
{
    CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101ae80
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>* object);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s destructor

// src: RTTI (slot 0 of CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s vtable, .?AV?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>* object, unsigned int flags)
{
    CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101aee0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyFindCover_CombatPathDestinationNone(CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>* object);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s destructor

// src: RTTI (slot 0 of CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s vtable, .?AV?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>* object, unsigned int flags)
{
    CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyFindCover_CombatPathDestinationNone(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101af40
namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x170];
	NiRefObject* p170;
};
void CombatPathingRequest_dtor(Object* apThis);

Object* CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p170 = apThis->p170)
	{
		if (_InterlockedDecrement(&p170->m_uiRefCount) == 0)
			p170->DeleteThis();
	}
	CombatPathingRequest_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindCover

// @f4 0x14101afc0
namespace ns_NiPointer_CombatCoverLocation_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct CombatCoverLocation {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct Holder {
    CombatCoverLocation* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* NiPointer_CombatCoverLocation_scalar_deleting_dtor(Holder* holder, uint32_t flags)
{
    CombatCoverLocation* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, 0);
    }

    return holder;
}
}   // namespace ns_NiPointer_CombatCoverLocation_scalar_deleting_dtor

// @f4 0x14101b0c0
namespace ns_CombatCoverSearch_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoverSearch;

void CombatCoverSearch_dtor(CombatCoverSearch* object);  // CombatCoverSearch's destructor

// src: RTTI (slot 0 of CombatCoverSearch's vtable, .?AVCombatCoverSearch@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatCoverSearch* object, unsigned int flags)
{
    CombatCoverSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatCoverSearch_scalar_deleting_dtor

// @f4 0x14101b120
namespace ns_CombatCoverSearchDebugData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoverSearchDebugData;

void CombatCoverSearchDebugData_dtor(CombatCoverSearchDebugData* object);  // CombatCoverSearchDebugData's destructor

// src: RTTI (slot 0 of CombatCoverSearchDebugData's vtable, .?AVCombatCoverSearchDebugData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatCoverSearchDebugData* object, unsigned int flags)
{
    CombatCoverSearchDebugData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatCoverSearchDebugData_scalar_deleting_dtor

// @f4 0x14101b180
namespace ns_CombatCoverSearchResult_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoverSearchResult;

void CombatCoverSearchResult_dtor(CombatCoverSearchResult* object);  // CombatCoverSearchResult's destructor

// src: RTTI (slot 0 of CombatCoverSearchResult's vtable, .?AVCombatCoverSearchResult@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatCoverSearchResult* object, unsigned int flags)
{
    CombatCoverSearchResult_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatCoverSearchResult_scalar_deleting_dtor

// @f4 0x14101b1e0
namespace ns_CombatEnterCoverPathController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatEnterCoverPathController;

void CombatEnterCoverPathController_dtor(CombatEnterCoverPathController* object);  // CombatEnterCoverPathController's destructor

// src: RTTI (slot 0 of CombatEnterCoverPathController's vtable, .?AVCombatEnterCoverPathController@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatEnterCoverPathController* object, unsigned int flags)
{
    CombatEnterCoverPathController_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatEnterCoverPathController_scalar_deleting_dtor

// @f4 0x14101b240
namespace ns_CombatMantlePathController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMantlePathController;

void CombatMantlePathController_dtor(CombatMantlePathController* object);  // CombatMantlePathController's destructor

// src: RTTI (slot 0 of CombatMantlePathController's vtable, .?AVCombatMantlePathController@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMantlePathController* object, unsigned int flags)
{
    CombatMantlePathController_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatMantlePathController_scalar_deleting_dtor

// @f4 0x14101b2d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_Add {
struct ArrayRecord;

struct HeapArrayAllocator
{
    ArrayRecord* entries;
    uint32_t capacity;
};

struct AllocatorFunctor
{
    const void* vtable;
    HeapArrayAllocator* allocator;
};

struct RecordArray
{
    HeapArrayAllocator allocator;
    uint32_t count;

    uint32_t BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_Add(const ArrayRecord& record);
};

extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, AllocatorFunctor* allocator,
                      uint32_t capacity, uint32_t elementSize);
void BSTArray_ConstructItems_CombatCoverEdge(RecordArray* array, uint32_t index, uint32_t count, const ArrayRecord& record);

uint32_t RecordArray::BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_Add(const ArrayRecord& aValue)
{
    const uint32_t recordSize = 0x58;
    AllocatorFunctor allocatorFunctor = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, &allocator };
    uint32_t index = BSTArrayBase_AddUninitialized(&count, &allocatorFunctor, allocator.capacity, recordSize);
    if (index != uint32_t(-1))
        BSTArray_ConstructItems_CombatCoverEdge(this, index, 1, aValue);
    return index;
}
}   // namespace ns_BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_Add

// @f4 0x14101b340  bscore/BSTArray.inl:584
namespace ns_BSTArray_CombatCoverEdgeSegment_BSTSmallArrayHeapAllocator_384_Add {
// src: RTTI (class key and template parameter)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return (capacity & 0x80000000) ? localBuffer : heapBuffer; }

    uint32_t capacity;   // bit 31: the local buffer is in use
    union {
        void* heapBuffer;
        char localBuffer[N];
    };
};


// A small array of records with room for 16 of them in place.  src: reasoned name
struct RecordArray
{
    BSTSmallArrayHeapAllocator<0x180> allocator;  // 000
    BSTArrayBase base;                            // 188
};

// Appends a copy of one record and returns its index (0xFFFFFFFF when the array cannot grow).
uint32_t BSTArray_CombatCoverEdgeSegment_BSTSmallArrayHeapAllocator_384_Add(RecordArray* records, const CombatCoverEdgeSegment& aValue)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x180> > functor(&records->allocator);
    uint32_t index = records->base.AddUninitialized(functor, records->allocator.capacity & 0x7FFFFFFF, sizeof(CombatCoverEdgeSegment));
    if (index != 0xFFFFFFFF) {
        new (static_cast<CombatCoverEdgeSegment*>(records->allocator.QBuffer()) + index) CombatCoverEdgeSegment(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_CombatCoverEdgeSegment_BSTSmallArrayHeapAllocator_384_Add

// @f4 0x14101b3e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_Add {

// BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator>
struct CombatCoverEdgeSegmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const CombatCoverEdgeSegment& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t CombatCoverEdgeSegmentArray::Add(const CombatCoverEdgeSegment& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatCoverEdgeSegment));
    if (index != (uint32_t)-1) {
        new (&static_cast<CombatCoverEdgeSegment*>(data)[index]) CombatCoverEdgeSegment(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_Add

// @f4 0x14101b470  game/ai/combat/CombatCoverUtilities.h:396
namespace ns_CombatCoverSearch_AddCoverLocationKey {
struct CombatCoverSearch;
struct Object2;

struct CombatCoverSearch
{
    uint8_t pad0[0x108];
    unsigned char m108;
    void AddCoverLocationKey(void* apArg2);
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20;
};

struct StackObj50
{
    int m0;
};

unsigned char BSTScatterTableKernel_SetAt_uint64_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(Object2*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_uint64_BSTSetKeyValuePolicy(Object2*);
void BSCRC32_GenerateCRC_uint64(void*, void*, int);

void CombatCoverSearch::AddCoverLocationKey(void* auiCoverLocationKey)
{
    StackObj50 tmp;
    char tmp2;
    Object2* sub = (Object2*)&m108;
    BSCRC32_GenerateCRC_uint64(&tmp, auiCoverLocationKey, 0);
    int value2 = tmp.m0;
    if ((BSTScatterTableKernel_SetAt_uint64_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(sub, sub->m20, tmp.m0, &auiCoverLocationKey, &auiCoverLocationKey, &tmp2)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_uint64_BSTSetKeyValuePolicy(sub);
        } while ((BSTScatterTableKernel_SetAt_uint64_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(sub, sub->m20, value2, &auiCoverLocationKey, &auiCoverLocationKey, &tmp2)) == 0);
    }
}
}   // namespace ns_CombatCoverSearch_AddCoverLocationKey

// @f4 0x14101bc00  game/ai/combat/CombatCoverUtilities.cpp:1615
namespace ns_CoverHeightArray_AddHeight {
extern "C" void BSTArray_Add_uchar_512(void* array, unsigned char height, float length);

template<class T> inline T MinValue(T a, T b) { return b < a ? b : a; }
template<class T> inline T MaxValue(T a, T b) { T result = b; if (a > b) result = a; return result; }

namespace {
struct CoverHeightArray
{
    uint8_t pad00[0x210];
    uint8_t minHeight;
    uint8_t maxHeight;

    // src: PC_PDB_2019 0x14101bc00
    void AddHeight(unsigned char aucHeight, float afLength)
    {
        BSTArray_Add_uchar_512(this, aucHeight, afLength);
        minHeight = MinValue(aucHeight, minHeight);
        maxHeight = MaxValue(maxHeight, aucHeight);
    }
};
}

void CoverHeightArray_AddHeight(CoverHeightArray* obj, unsigned char aucHeight, float afLength)
{
    obj->AddHeight(aucHeight, afLength);
}
}   // namespace ns_CoverHeightArray_AddHeight

// @f4 0x14101c270  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x14101c2d0  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindCover {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindCover(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindCover

// @f4 0x14101c330  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_uchar_512 {
struct BSTTupleUcharFloat;  // BSTTuple<uchar,float>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BSTTuple<uchar,float>, BSTSmallArrayHeapAllocator<512>>
struct BSTTupleUcharFloatArraySmall512 : BSTSmallArrayHeapAllocator<512>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUcharFloatArraySmall512::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<uchar,float>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_uchar_512

// @f4 0x14101c370  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_bhkCollisionQueryResultHandle {
struct BSTTupleBhkCollisionQueryResultHandleFloat;  // BSTTuple<bhkCollisionQueryResultHandle,float>

// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>, BSTArrayHeapAllocator>
struct BSTTupleBhkCollisionQueryResultHandleFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBhkCollisionQueryResultHandleFloatArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<bhkCollisionQueryResultHandle,float>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_bhkCollisionQueryResultHandle

// @f4 0x14101c3b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CombatConnectedCoverLocation {
// Small-block heap allocator used by the array at offset 0x108.  src: RTTI (vtable of BSTArrayAllocatorFunctor)
template <int Capacity>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t unk00;
};

// Stand-in fields for the object's leading data, with the array at its real offset.
class GapToArray {
public:
    uint64_t unk04, unk0C, unk14, unk1C, unk24, unk2C, unk34, unk3C;
    uint64_t unk44, unk4C, unk54, unk5C, unk64, unk6C, unk74, unk7C;
    uint64_t unk84, unk8C, unk94, unk9C, unkA4, unkAC, unkB4, unkBC;
    uint64_t unkC4, unkCC, unkD4, unkDC, unkE4, unkEC, unkF4, unkFC;
};

class Owner {
public:
    uint32_t count;
    GapToArray gap;
    BSTArrayBase array;
};

uint32_t BSTArray_AddUninitialized_CombatConnectedCoverLocation(Owner* self)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256> > functor(
        reinterpret_cast<BSTSmallArrayHeapAllocator<256>*>(self));
    return self->array.AddUninitialized(functor, self->count & 0x7FFFFFFFu, 0x10);
}
}   // namespace ns_BSTArray_AddUninitialized_CombatConnectedCoverLocation

// @f4 0x14101c3f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_AddUninitialized {
struct CombatCoverEdge;  // CombatCoverEdge

// BSTArray<CombatCoverEdge, BSTArrayHeapAllocator>
struct CombatCoverEdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatCoverEdgeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 88  /* sizeof(CombatCoverEdge) */);
}
}   // namespace ns_BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14101c430  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_AddUninitialized {
struct CombatCoverEdgeLocation;  // CombatCoverEdgeLocation

// BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator>
struct CombatCoverEdgeLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatCoverEdgeLocationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(CombatCoverEdgeLocation) */);
}
}   // namespace ns_BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14101c470  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CombatCoverEdgeSegment {
struct CombatCoverEdgeSegment;  // CombatCoverEdgeSegment

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<CombatCoverEdgeSegment, BSTSmallArrayHeapAllocator<384>>
struct CombatCoverEdgeSegmentArraySmall384 : BSTSmallArrayHeapAllocator<384>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatCoverEdgeSegmentArraySmall384::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(CombatCoverEdgeSegment) */);
}
}   // namespace ns_BSTArray_AddUninitialized_CombatCoverEdgeSegment

// @f4 0x14101c4b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_AddUninitialized {
struct CombatCoverEdgeSegment;  // CombatCoverEdgeSegment

// BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator>
struct CombatCoverEdgeSegmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatCoverEdgeSegmentArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(CombatCoverEdgeSegment) */);
}
}   // namespace ns_BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14101c4f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_CoverSegment_BSTSmallArrayHeapAllocator_384_AddUninitialized {
struct Anonymous_namespace_CoverSegment;  // `anonymous_namespace'::CoverSegment

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<`anonymous_namespace'::CoverSegment, BSTSmallArrayHeapAllocator<384>>
struct Anonymous_namespace_CoverSegmentArraySmall384 : BSTSmallArrayHeapAllocator<384>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_CoverSegmentArraySmall384::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(`anonymous_namespace'::CoverSegment) */);
}
}   // namespace ns_BSTArray_CoverSegment_BSTSmallArrayHeapAllocator_384_AddUninitialized

// @f4 0x14101c7b0  game/ai/combat/CombatPath.h:273
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFindCover(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFindCover(rcx + 208, rcx);
}

// @f4 0x14101c7c0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFindCover(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFindCover(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101c7d0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFindCover(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFindCover(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101c7e0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFindCover(void*, void*);

void* CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFindCover(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101c830  game/ai/combat/CombatCoverUtilities.h:393
namespace ns_CombatCoverSearch_CheckCoverKey {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0xd8];
    Table table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains(Owner* table, uint32_t auiCoverKey)
{
    return table->table.find(auiCoverKey) ? true : false;
}
}   // namespace ns_CombatCoverSearch_CheckCoverKey

// @f4 0x14101c8c0  game/ai/combat/CombatCoverUtilities.h:395
namespace ns_CombatCoverSearch_CheckCoverLocationKey {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry { uint64_t key; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x108];
    Table table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains(Owner* table, uint64_t auiCoverLocationKey)
{
    return table->table.find(auiCoverLocationKey) ? true : false;
}
}   // namespace ns_CombatCoverSearch_CheckCoverLocationKey

// @f4 0x14101c950  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatPathingSearchArea_CheckLocation_CombatCoverUtilities {
// src: PC_PDB_2019 0x14101c950 (declaration types; members are read and written at byte offsets)

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType;
uint64_t BSTArray_ForEach_lambda_162f7a33(uint8_t*, uint8_t*);

bool CombatPathingSearchArea_CheckLocation_CombatCoverUtilities(uint8_t* self, uint8_t* arLocation)
{
    uint64_t point[2];
    uint64_t h8;
    float t0;
    float t1;
    float t2;
    uint64_t r3;
    t0 = *(float*)(arLocation);
    t1 = *(float*)(arLocation + 0x4);
    *(uint8_t*)((uint8_t*)point + 0x2) = (uint8_t)CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType;
    *(float*)((uint8_t*)point + 0x4) = t0;
    t2 = *(float*)(arLocation + 0x8);
    *(float*)((uint8_t*)point + 0x8) = t1;
    h8 = (uint64_t)(point);
    *(float*)((uint8_t*)point + 0xc) = t2;
    *(uint16_t*)(point) = (uint16_t)0x0;
    *(uint8_t*)((uint8_t*)point + 0x3) = (uint8_t)0x0;
    r3 = BSTArray_ForEach_lambda_162f7a33((self + 0x10), (uint8_t*)&h8);
    return ((uint32_t)r3 == 1);
}
}   // namespace ns_CombatPathingSearchArea_CheckLocation_CombatCoverUtilities

// @f4 0x14101c9b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_uchar_512 {
// BSTArray_Clear_uchar_512: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
    uint64_t buffer188;  // 188
    uint64_t buffer190;  // 190
    uint64_t buffer198;  // 198
    uint64_t buffer1A0;  // 1A0
    uint64_t buffer1A8;  // 1A8
    uint64_t buffer1B0;  // 1B0
    uint64_t buffer1B8;  // 1B8
    uint64_t buffer1C0;  // 1C0
    uint64_t buffer1C8;  // 1C8
    uint64_t buffer1D0;  // 1D0
    uint64_t buffer1D8;  // 1D8
    uint64_t buffer1E0;  // 1E0
    uint64_t buffer1E8;  // 1E8
    uint64_t buffer1F0;  // 1F0
    uint64_t buffer1F8;  // 1F8
    uint64_t buffer200;  // 200
};

struct SmallArray {
    void BSTArray_Clear_uchar_512(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 208
};

void SmallArray::BSTArray_Clear_uchar_512(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_uchar_512

// @f4 0x14101c9f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_bhkCollisionQueryResultHandle {
struct BSTTupleBhkCollisionQueryResultHandleFloat;  // BSTTuple<bhkCollisionQueryResultHandle,float>

// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>, BSTArrayHeapAllocator>
struct BSTTupleBhkCollisionQueryResultHandleFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBhkCollisionQueryResultHandleFloatArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkCollisionQueryResultHandle

// @f4 0x14101ca20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatCoverSearchDebugData_EdgeData_BSTArrayHeapAllocator_Clear {
struct CombatCoverSearchDebugData_EdgeData;  // CombatCoverSearchDebugData::EdgeData

// BSTArray<CombatCoverSearchDebugData::EdgeData, BSTArrayHeapAllocator>
struct CombatCoverSearchDebugData_EdgeDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatCoverSearchDebugData_EdgeDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatCoverSearchDebugData_EdgeData_BSTArrayHeapAllocator_Clear

// @f4 0x14101ca50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatCoverEdgeSegment_BSTSmallArrayHeapAllocator_384_Clear {
// BSTArray_CombatCoverEdgeSegment_BSTSmallArrayHeapAllocator_384_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
};

struct SmallArray {
    void BSTArray_CombatCoverEdgeSegment_BSTSmallArrayHeapAllocator_384_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 188
};

void SmallArray::BSTArray_CombatCoverEdgeSegment_BSTSmallArrayHeapAllocator_384_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_CombatCoverEdgeSegment_BSTSmallArrayHeapAllocator_384_Clear

// @f4 0x14101ca90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CoverSegment_BSTSmallArrayHeapAllocator_384_Clear {
// BSTArray_CoverSegment_BSTSmallArrayHeapAllocator_384_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
};

struct SmallArray {
    void BSTArray_CoverSegment_BSTSmallArrayHeapAllocator_384_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 188
};

void SmallArray::BSTArray_CoverSegment_BSTSmallArrayHeapAllocator_384_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_CoverSegment_BSTSmallArrayHeapAllocator_384_Clear

// @f4 0x14101cb00  game/ai/combat/CombatPath.h:295
namespace ns_CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindCover {
// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned alignment, bool aligned);
    static MemoryManager& Instance();

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

// src: PC_PDB_2019 (cbuffer and uiinitFence)
extern "C" char MemoryManager_Instance_cbuffer;
extern "C" unsigned MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return *reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
}

// src: RTTI (type), PC_PDB_2019 (virtual members)
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned GetType() const;
    virtual void CopyTo(BSPathingRequest* destination) const;
    virtual bool UpdateRequest();

    long refCount; // src: reasoned from intrusive reference updates
};

// src: PC_PDB_2019 0x1411ed6e0
class CombatPathingRequest : public BSPathingRequest {
public:
    CombatPathingRequest() throw();
    ~CombatPathingRequest();
    void CopyTo(BSPathingRequest* destination) const;
    bool UpdateRequest();

private:
    // src: reasoned from the extent of the base constructor's state
    std::aligned_storage<0x158, 8>::type requestState;
};

// src: RTTI (policy and request class names)
class CombatNavmeshSearch;
class CombatCoverSearch;
class CombatPathingGoalPolicyFindCover {
public:
    CombatPathingGoalPolicyFindCover() throw() :
        goalData(nullptr), goalContext(nullptr), coverData(nullptr), coverContext(nullptr)
    {
    }

private:
    // src: reasoned names for the cover goal's initial state
    CombatNavmeshSearch* goalData;
    CombatCoverSearch* goalContext;
    void* coverData;
    void* coverContext;
};

class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard() throw() : searchFlags(0x10000), searchComplete(false) {}

private:
    // src: reasoned names for the search policy's initial state
    unsigned searchFlags;
    bool searchComplete;
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    CombatPathingRequestGeneric() throw() {}

    static void* operator new(size_t bytes) throw()
    {
        return MemoryManager::Instance().Allocate(bytes, 0, false);
    }
    static void operator delete(void* memory);

    unsigned GetType() const;
    void CopyTo(BSPathingRequest* destination) const;

private:
    GoalPolicy goalPolicy;
    SearchPolicy searchPolicy;
};

// src: PC_PDB_2019 (smart pointer and ownership policy), reasoned assignment from intrusive reference updates
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    void reset(T* replacement)
    {
        T* previous = ptr;
        if (replacement != previous) {
            if (replacement)
                _InterlockedIncrement(&replacement->refCount);
            ptr = replacement;
            if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                delete previous;
        }
    }

    T* get() const { return ptr; }

private:
    T* ptr;
};

// src: PC_PDB_2019 0x14101cb00
template <class Request>
class CombatPathRequest {
public:
    Request* CloneRequest();

private:
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> FindCoverRequest;

// src: PC_PDB_2019 0x14101cb00
template <>
FindCoverRequest* CombatPathRequest<FindCoverRequest>::CloneRequest()
{
    FindCoverRequest* clone = new FindCoverRequest;
    spRequest.get()->CopyTo(clone);
    spRequest.reset(clone);
    return static_cast<FindCoverRequest*>(spRequest.get());
}
}   // namespace ns_CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindCover

// @f4 0x14101cc00  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindCover(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindCover(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101cc10  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindCover(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindCover(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101cc20  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindCover(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindCover(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101cc30  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindCover(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindCover(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101cc40  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_EdgeData()
{
}

// @f4 0x14101cc50  game/ai/combat/combatpathingrequestgeneric.inl:14
namespace ns_CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyFindCover {
// src: PDB 1.10.155

extern "C" void CombatPathingRequest_CopyTo(const void* self, BSPathingRequest* dst);

struct NiRefObject {
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct SmartPtr {
    NiRefObject* ptr;
    SmartPtr& operator=(const SmartPtr& rhs) {
        NiRefObject* oldObj = ptr;
        NiRefObject* newObj = rhs.ptr;
        if (oldObj != newObj) {
            if (newObj) {
                _InterlockedIncrement(&newObj->refCount);
            }
            ptr = newObj;
            if (oldObj) { long cnt = _InterlockedDecrement(&oldObj->refCount); if (cnt == 0) {
                oldObj->DeleteThis();
            } }
        }
        return *this;
    }
};

struct GoalPol {
    uint64_t f00;
    SmartPtr pObj;
    uint64_t f10;
};

struct SearchPol {
    uint64_t f00;
    uint64_t f08;
};

struct ReqCopy {
    uint8_t unk00[0x160];
    GoalPol goal;
    SearchPol searchPol;

    virtual void CopyTo(BSPathingRequest* dst) const;
};

void ReqCopy::CopyTo(BSPathingRequest* apRequest) const {
    CombatPathingRequest_CopyTo(this, apRequest);
    ReqCopy* d = reinterpret_cast<ReqCopy*>(apRequest);
    d->goal = goal;
    d->searchPol = searchPol;
}
}   // namespace ns_CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyFindCover

// @f4 0x14101cd80  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatCoverUtilities {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);


class CombatPath
{
};


// Path request: two 16-bit settings and a flag (0x10000 = {0, 1}).
template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric() throw() : mode(0), searchType(1), done(0) {}

    uint16_t mode;
    uint16_t searchType;
    uint8_t done;
};

// u16 pair+byte in req v1

class CombatPathBase_CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement
{
public:
    CombatPathBase_CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement() throw();
    virtual void Dummy0();
    char pad08[0x98 - 8];
};

class __declspec(novtable) SharedPath : public CombatPathBase_CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement
{
public:
    SharedPath() throw() : f98(0), fa0(0), fa8(0), fb0(0), fb8(0) {}
    void* f98; void* fa0; void* fa8; void* fb0; void* fb8;
};

template <class Path, class Request, class Destination>
class CombatPathT : public SharedPath, public Request
{
public:
    CombatPathT() throw() {}

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    virtual void Dummy();

};

typedef CombatPathT<CombatSharedPathT<CombatPath>,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone> FindCoverPath;

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* Create();
};

template <>
CombatObjectBase* BSTDerivedCreator<FindCoverPath, CombatObjectBase>::Create()
{
    return (CombatObjectBase*)new FindCoverPath();
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatCoverUtilities

// @f4 0x14101ce20  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// The heap instance and its one-time initialisation guard.  src: reasoned names
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// Prepares the heap before its first use.  src: traced callee
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

// Runs the base constructor.  src: traced callee
extern "C" void CombatCoveredPath_ctor(void* self);

// The created path's vtable.  src: reasoned name
extern "C" void* CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover[];

// The allocated object.  src: reasoned name
struct CreatedPath {
    void* vtable;         // 0x00
    uint8_t pad08[0x70];  // 0x08
    void* field78;        // 0x78
    void* field80;        // 0x80
    void* field88;        // 0x88
    void* field90;        // 0x90
    void* field98;        // 0x98
    volatile uint32_t fielda0; // 0xa0
    uint8_t fielda4;      // 0xa4
};

// Allocates and initialises the covered combat path.
// src: reasoned name
void* BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CreatedPath* object =
        (CreatedPath*)((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(0xa8, 0, false);
    if (object != NULL) {
        CombatCoveredPath_ctor(object);

        object->field78 = NULL;
        object->field80 = NULL;
        object->field88 = NULL;
        object->field90 = NULL;
        object->field98 = NULL;
        object->fielda4 = 0;
        object->fielda0 = 0x10000;
        object->vtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;
        return object;
    }
    return NULL;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101cec0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathingGoalPolicyFindCover_CombatPathDestinationNone {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern long NiRefObject_ms_uiObjects;      // NiRefObject live object count

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class NiRefObject
{
public:
    NiRefObject() throw() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

class CombatObjectBase
{
};

class CombatPath
{
};


class CombatPathData : public NiRefObject
{
public:
    CombatPathData() throw()
    {
        field10 = 0;
        field30 = 0;
        bounds[0] = -3.402823466e+38f;
        bounds[1] = -3.402823466e+38f;
        bounds[2] = -3.402823466e+38f;
        bounds[3] = -3.402823466e+38f;
        field38 = 0;
        field40 = 0;
        field48 = 0;
        field50 = 0;
        field58 = 0;
        field60 = 0;
        field6c = 0;
    }

    uint32_t field10;
    uint32_t pad14[3];
    float bounds[4];
    void* field30;
    uint32_t field38;
    uint32_t pad3c;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    uint32_t flags;
    uint8_t field6c;
};

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathData
{
public:
    CombatPathT() throw() { flags = 0x10000; }

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    virtual void Dummy();
};

typedef CombatPathT<CombatPath,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone> FindCoverPath;

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* Create();
};

template <>
CombatObjectBase* BSTDerivedCreator<FindCoverPath, CombatObjectBase>::Create()
{
    return (CombatObjectBase*)new FindCoverPath();
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathingGoalPolicyFindCover_CombatPathDestinationNone

// @f4 0x14101cf70  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindCover {
struct CoverCandidate;
struct SearchContext;
struct CoverPathingRequest
{
    const void* dispatch;
    std::aligned_storage<0x160, 8>::type baseRequestState;
    CoverCandidate* firstCandidate;
    CoverCandidate* lastCandidate;
    CoverCandidate* selectedCandidate;
    SearchContext* searchContext;
    uint32_t searchSettings;
    bool destinationReady;
};

extern const void* const CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindCover[];
void CombatPathingRequest_ctor(CoverPathingRequest* request);

inline CoverPathingRequest* InitializeCoverRequest(CoverPathingRequest* request)
{
    CombatPathingRequest_ctor(request);
    request->dispatch = CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindCover;
    request->firstCandidate = 0;
    request->lastCandidate = 0;
    request->selectedCandidate = 0;
    request->searchContext = 0;
    bool& ready = request->destinationReady;
    ready = false;
    request->searchSettings = 0x10000;
    return request;
}

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

CoverPathingRequest* BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindCover()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CoverPathingRequest* request = static_cast<CoverPathingRequest*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CoverPathingRequest), 0, false));
    return request ? InitializeCoverRequest(request) : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101d000  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatCoverLocation_CombatObjectBase_Create {
void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;

struct ZeroWord {
    ZeroWord()
    {
        value = 0;
    }
    uint16_t value;
};

struct ZeroDword {
    ZeroDword()
    {
        value = 0;
    }
    uint32_t value;
};

class NiRefObject {
public:
    NiRefObject()
    {
        refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }

    virtual void Slot0();

    uint32_t refCount;
};

class CombatCoverLocation : public NiRefObject {
public:
    CombatCoverLocation()
    {
    }

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, 0);
    }

    virtual void DeleteThis();

    char unknown10[0x5e];
    ZeroWord unknown6E;
    char unknown70[0x34];
    ZeroDword unknownA4;
    uint32_t eActorStance;
    ZeroDword unknownAC;
    char unknownB0[0x10];
};

// Creates an empty cover location from the pool, or returns null when the allocation fails.
CombatCoverLocation* BSTDerivedCreator_CombatCoverLocation_CombatObjectBase_Create()
{
    return new CombatCoverLocation;
}
}   // namespace ns_BSTDerivedCreator_CombatCoverLocation_CombatObjectBase_Create

// @f4 0x14101d080  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatCoverSearch_CombatObjectBase_Create {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoverSearch;


void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatCoverSearch_ctor(void* memory);  // CombatCoverSearch's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatCoverSearch on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x178, 0, false);
    if (memory) {
        return CombatCoverSearch_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_CombatCoverSearch_CombatObjectBase_Create

// @f4 0x14101d170  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatCoverSearchResult_CombatObjectBase_Create {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// The cover a combat search found.  src: RTTI (vtable name); layout src: reasoned
class CombatCoverSearchResult : public CombatObjectBase {
public:
    CombatCoverSearchResult()
    {
    }
    ~CombatCoverSearchResult();

    NiPointer<void> cover;
    NiPointer<void> location;
};

// Allocates and constructs a new CombatCoverSearchResult.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x20, 0, false);  // sizeof(CombatCoverSearchResult)
    return memory ? new (memory) CombatCoverSearchResult : 0;
}
}   // namespace ns_BSTDerivedCreator_CombatCoverSearchResult_CombatObjectBase_Create

// @f4 0x14101d1f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatEnterCoverPathController_CombatObjectBase_Create {
struct CombatPath;
struct CoverLocation;
struct CoverReservation;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

class NiRefObject
{
public:
    virtual ~NiRefObject();

    NiRefObject() throw() : referenceCount(0)
    {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }

private:
    long referenceCount;
};

class CombatPathController : public NiRefObject
{
protected:
    CombatPathController() throw() : activePath(0) {}

private:
    CombatPath* activePath;
};

template <class Object>
struct Reference
{
    Object* pointer;
    Reference() throw() : pointer(0) {}
};

class CombatEnterCoverPathController : public CombatPathController
{
public:
    CombatEnterCoverPathController() throw() {}

private:
    Reference<CoverLocation> cover;
    Reference<CombatPath> approach;
    Reference<CoverReservation> reservation;
    float targetPosition[3];
    uint32_t pathFlags;
};

CombatEnterCoverPathController* BSTDerivedCreator_CombatEnterCoverPathController_CombatObjectBase_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CombatEnterCoverPathController), 0, false);
    return memory ? new (memory) CombatEnterCoverPathController() : 0;
}
}   // namespace ns_BSTDerivedCreator_CombatEnterCoverPathController_CombatObjectBase_Create

// @f4 0x14101d310  game/ai/combat/combatpathingrequestgeneric.h:63
namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyFindCover {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicyFindCover;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric {
public:
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& solution);
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> Request;

namespace CombatPathBuilderUtilities {
    template <class RequestType, class GoalPolicy, class SearchPolicy>
    CombatPathBuilder* CreateBuilder(RequestType* request, const PathingSolutionPtr& solution);
}

extern "C" CombatPathBuilder* CombatPathBuilderUtilities_CreateBuilder_CombatCoverUtilities_2(Request* request, const PathingSolutionPtr& solution);

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

// src: PC_PDB_2019 0x14101d310
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& arspSolution)
{
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(this) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return CombatPathBuilderUtilities_CreateBuilder_CombatCoverUtilities_2(this, arspSolution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>(this, arspSolution);
}
}   // namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyFindCover

// @f4 0x14101d330  game/ai/combat/CombatPathBuilder.inl:162
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindCover {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFindCover;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPathingRequest
{
    char pad[0x144];
    int Flags;
};

struct PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindCover
{
    void* vtbl;
    CombatPathingRequest* owner;
};

struct CombatNavmeshSearch
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindCover* builder, CombatPathingRequest** owner);
CombatNavmeshSearch* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindCover* builder, CombatPathingRequest** owner);

CombatNavmeshSearch* CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindCover(PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindCover* self)
{
    switch ((self->owner->Flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1f8, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            CombatNavmeshSearch* search = (CombatNavmeshSearch*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x200, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(search, self, &self->owner);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFindCover;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindCover

// @f4 0x14101db50  game/ai/combat/CombatBlackboard.h:58
namespace ns_CombatBlackboardMember_CreateObject_CombatCoverUtilities {
// The intrusively reference-counted object being copied.  src: reasoned name
class RefObject
{
public:
    virtual void Unknown00();   // +0x00
    virtual void DeleteThis();  // +0x08

    long m_iRefCount;           // +0x08

    void AddRef()
    {
        _InterlockedIncrement(&m_iRefCount);
    }
};

// Copies a reference-counted pointer into the destination slot.
// src: reasoned name
void CombatBlackboardMember_CreateObject_CombatCoverUtilities(void* unused, RefObject** apObject, RefObject** apCopyObject)
{
    if (apObject != NULL)
    {
        *apObject = *apCopyObject;

        RefObject* pObject = *apCopyObject;
        if (pObject != NULL)
            pObject->AddRef();

        *apObject = pObject;
    }
}
}   // namespace ns_CombatBlackboardMember_CreateObject_CombatCoverUtilities

// @f4 0x14101db70  game/ai/combat/CombatBlackboard.h:57
namespace ns_CombatBlackboardMember_CreateObject_CombatCoverUtilities_2 {
void CombatBlackboardMember_CreateObject_CombatCoverUtilities_2(void *, void **apObject)
{
    if (apObject)
        *apObject = 0;
}
}   // namespace ns_CombatBlackboardMember_CreateObject_CombatCoverUtilities_2

// @f4 0x14101db80  game/ai/combat/CombatPath.h:478
namespace ns_CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindCover {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* flag);
extern "C" void* __fastcall MemoryManager_Allocate(void* mgr, size_t sz, uint32_t align, bool b);

struct CombatPathingRequest {
    virtual void* ScalarDtor(uint32_t flags) = 0;
    int32_t uiRefCount;
};

extern "C" CombatPathingRequest* __fastcall CombatPathingRequestGeneric_ctor_CombatCoverUtilities(void* mem, void* a, void* b);

struct Ptr {
    CombatPathingRequest* p;
    void operator=(CombatPathingRequest* rhs) {
        CombatPathingRequest* old = p;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement((long*)&rhs->uiRefCount);
            }
            p = rhs;
            if (old && _InterlockedDecrement((long*)&old->uiRefCount) == 0) {
                old->ScalarDtor(1);
            }
        }
    }
};

struct Obj {
    Ptr ptr;
    uint8_t pad8[0x10];
    uint8_t end40[8];

    // src: reasoned name
    CombatPathingRequest* __fastcall InitPtr();
};

CombatPathingRequest* __fastcall Obj::InitPtr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x190, 0, false);
    CombatPathingRequest* res = mem ? CombatPathingRequestGeneric_ctor_CombatCoverUtilities(mem, pad8, end40) : 0;
    ptr = res;
    return ptr.p;
}
}   // namespace ns_CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindCover

// @f4 0x14101dc10  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindCover(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindCover(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101dc20  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindCover(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindCover(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101dc30  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindCover(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindCover(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101dc40  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindCover(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindCover(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101dc50  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatCoverUtilities(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14101dc70  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatCoverUtilities(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14101dc90  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14101dcb0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathingGoalPolicyFindCover_CombatPathDestinationNone(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14101dcd0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindCover {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindCover(void*, BSPathingRequest* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindCover
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x14101dcf0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatCoverLocation_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14101dd10  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatCoverSearch_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14101dd30  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatCoverSearchDebugData_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14101dd50  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatCoverSearchResult_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14101dd70  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatEnterCoverPathController {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatEnterCoverPathController(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatEnterCoverPathController
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14101dd90  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatMantlePathController_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14101ddb0  game/ai/combat/CombatBlackboard.h:59
namespace ns_CombatBlackboardMember_DestroyObject_NiPointer {
// The object's table: the second slot destroys it.
// src: reasoned name
struct RefVTable {
    void* unknown00;
    void (*Destroy)(void* self);  // 0x08
};

// A reference-counted object: its table, a pad and the count at 0x08.
// src: reasoned name
struct RefObject {
    RefVTable* vtable;      // 0x00
    volatile long refCount; // 0x08
};

// Drops the reference held by the slot and destroys the object when it was the
// last one.
// src: reasoned name
void RefSlot_Release(void* unused, RefObject** apObject)
{
    RefObject* object = *apObject;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
        object->vtable->Destroy(object);
}
}   // namespace ns_CombatBlackboardMember_DestroyObject_NiPointer

// @f4 0x14101ddd0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_uchar_512 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_uchar_512()
{
}
}   // namespace ns_BSTArray_DestructItems_uchar_512

// @f4 0x14101dde0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_bhkCollisionQueryResultHandle()
{
}

// @f4 0x14101ddf0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_EdgeData {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CombatCoverSearchDebugData()
{
}
}   // namespace ns_BSTArray_DestructItems_EdgeData

// @f4 0x14101de00  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CombatCoverEdgeSegment()
{
}

// @f4 0x14101de10  bscore/BSTArray.inl:1452
namespace ns_BSTArray_CoverSegment_BSTSmallArrayHeapAllocator_384_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_CoverSegment_BSTSmallArrayHeapAllocator_384_DestructItems()
{
}
}   // namespace ns_BSTArray_CoverSegment_BSTSmallArrayHeapAllocator_384_DestructItems

// @f4 0x14101de20  game/ai/combat/CombatCoverUtilities.h:651
namespace ns_CombatPathingGoalPolicyFindCover_FinishPath {
class PinnedArrayAllocator;
void CombatCoverSearch_FinishedPath(PinnedArrayAllocator* allocator);

class CombatNavmeshSearch;
class CombatPathingGoalPolicyFindCover
{
public:
    void CombatPathingGoalPolicyFindCover_FinishPath();

private:
    const CombatNavmeshSearch* pSearch;
    PinnedArrayAllocator* spCoverSearch;
};

void CombatPathingGoalPolicyFindCover::CombatPathingGoalPolicyFindCover_FinishPath()
{
    CombatCoverSearch_FinishedPath(spCoverSearch);
}
}   // namespace ns_CombatPathingGoalPolicyFindCover_FinishPath

// @f4 0x14101de30  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest
{
    virtual bool unk00();
    virtual bool GetType();
    virtual bool CopyTo();
    virtual bool Write();
    virtual bool Read();
    virtual bool CheckValid();
    virtual bool PrintDebugText();
    virtual bool UpdateRequest();
    virtual bool SetupSearch();
    virtual bool StartSearch();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    CombatPathingRequest* handler;
    char unk178[0x50];
    int status;
};

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x14101de60  game/ai/combat/CombatPathBuilder.inl:378
// Interface whose eleventh virtual slot reports whether an operation succeeded.
struct OperationResult {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual bool tryOperation(void* owner) = 0;
};

struct OperationOwner {
    uint8_t reserved0[0x170];
    OperationResult* operation;
    uint8_t reserved1[0x50];
    uint32_t state;
};

// Runs the owner's operation and records a failed result as state 2.
void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard(OperationOwner* owner) {
    if (!owner->operation->tryOperation(owner)) {
        owner->state = 2;
    }
}

// @f4 0x14101dea0  game/ai/combat/combatpathingrequestgeneric.inl:50
namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyFindCover {
struct Object;

struct Object
{
	char pad00[0x170];
	unsigned __int64 u170;
};

void CombatPathingRequest_FinishedBuilding();
void CombatCoverSearch_FinishedPath(unsigned __int64);

void CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyFindCover(Object* apThis)
{
	CombatPathingRequest_FinishedBuilding();
	CombatCoverSearch_FinishedPath(apThis->u170);
}
}   // namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyFindCover

// @f4 0x14101df10  game/ai/combat/combatpathingrequestgeneric.h:62
void CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFindCover();

void CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyFindCover(void)
{
    CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFindCover();
    return;
}

// @f4 0x14101df20  game/ai/combat/CombatCoverUtilities.h:177
namespace ns_CombatCoverEdge_GetClampedOffset {
struct NiPoint3
{
    float x, y, z;

    NiPoint3 operator-(const NiPoint3& origin) const
    {
        const NiPoint3 offset = { x - origin.x, y - origin.y, z - origin.z };
        return offset;
    }

    float Dot(const NiPoint3& direction) const
    {
        return x * direction.x + y * direction.y + z * direction.z;
    }
};

struct CombatCoverEdge
{
    NiPoint3 endpoints[2];
    NiPoint3 origin;
    NiPoint3 bounds[2];
    NiPoint3 EdgeVector;
    float fLength;
    float GetClampedOffset(const NiPoint3& position) const;
};

float CombatCoverEdge::GetClampedOffset(const NiPoint3& arLocation) const
{
    const NiPoint3 offset = arLocation - origin;
    const float distance = offset.Dot(EdgeVector);
    float clamped = fLength;
    if (!(distance > clamped))
    {
        clamped = 0.0f;
        if (distance >= clamped)
            clamped = distance;
    }
    return clamped;
}
}   // namespace ns_CombatCoverEdge_GetClampedOffset

// @f4 0x14101df70  game/ai/combat/CombatPath.h:488
namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);
extern uint32_t CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindCover;
extern uint32_t CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyFindCover;
extern uint32_t CombatPathingGoalPolicyFindCover_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindCover_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard)
uint32_t GetCombatPathRequestGenericTypeId()
{
    if (!(CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindCover & 1)) {
        CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindCover |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(CombatPathingGoalPolicyFindCover_GetClassType_local_static_guard & 1)) {
            CombatPathingGoalPolicyFindCover_GetClassType_local_static_guard |= 1;
            goalHash = 0;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&goalHash, "CombatPathingGoalPolicyFindCover", BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathingGoalPolicyFindCover_GetClassType_uiclassType = goalHash;
        }
        uint32_t goalPolicy = CombatPathingGoalPolicyFindCover_GetClassType_uiclassType;
        if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
            CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
            searchHash = 0;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&searchHash, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathingSearchPolicyStandard_GetClassType_uiclassType = searchHash;
        }
        uint32_t searchPolicy = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
        CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyFindCover = CombatObjectBase_GenerateClassType("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyFindCover;
}
}   // namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover

// @f4 0x14101e050  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern uint32_t CombatPathT_local_static_guard_3;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();
uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover()
{
    if ((CombatPathT_local_static_guard_3 & 1) == 0) {
        CombatPathT_local_static_guard_3 |= 1;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t base = CombatPathDestinationNone_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover() ^ CombatSharedPathT_CombatCoveredPath_GetClassType() ^ base;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover = id;
        return id;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101e0e0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();
uint32_t CombatSharedPathT_CombatPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover |= 1;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t base = CombatPathDestinationNone_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover() ^ CombatSharedPathT_CombatPath_GetClassType() ^ base;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover = id;
        return id;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101e170  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// Hash a type name into a type id.
uint32_t CombatObjectBase_GenerateClassType(const char* name);
// The id of the path request part.
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();

// Function-local statics: this type's id, and the ids of its two template arguments (each with its guard bits).
extern uint32_t CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;
extern uint32_t CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;

inline uint32_t CoveredPathId()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0)
    {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline uint32_t DestinationNoneId()
{
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }
    return CombatPathDestinationNone_GetClassType_uiclassType;
}

// src: string "CombatPathDestinationNone" - the type id of CombatPathT<CombatCoveredPath, ..., CombatPathDestinationNone>:
// the XOR of its parts' ids, computed once.
uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover & 1) == 0)
    {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover |= 1;
        uint32_t path = CoveredPathId();
        uint32_t destination = DestinationNoneId();
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover() ^ destination ^ path;
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101e220  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;
extern uint32_t CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover |= 1;
        if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
            CombatPath_GetClassType_local_static_guard |= 1;
            CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
        }
        uint32_t value = CombatPath_GetClassType_uiclassType;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = CombatPathDestinationNone_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101e2d0  game/ai/combat/combatpathingrequestgeneric.h:72
namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindCover;
extern uint32_t CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFindCover;
extern uint32_t CombatPathingGoalPolicyFindCover_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindCover_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern "C" const char str_CombatPathingGoalPolicyFindCover[];
extern "C" const char str_CombatPathingSearchPolicyStandard[];
extern "C" const char str_CombatPathingRequestGeneric[];

inline uint32_t StringHash(const char* text)
{
    uint32_t hash = 0;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, text, BSCRC32::FORCE_CASE_NONE, 0);
    return hash;
}

inline uint32_t KeyHash(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

inline uint32_t GoalPolicy()
{
    if (!(CombatPathingGoalPolicyFindCover_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindCover_GetClassType_local_static_guard |= 1;
        CombatPathingGoalPolicyFindCover_GetClassType_uiclassType = StringHash(str_CombatPathingGoalPolicyFindCover);
    }
    return CombatPathingGoalPolicyFindCover_GetClassType_uiclassType;
}

inline uint32_t SearchPolicy()
{
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = StringHash(str_CombatPathingSearchPolicyStandard);
    }
    return CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

uint32_t CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover()
{
    if (!(CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindCover & 1)) {
        CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindCover |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFindCover = StringHash(str_CombatPathingRequestGeneric) ^ KeyHash(key);
    }
    return CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFindCover;
}
}   // namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover

// @f4 0x14101e3e0  game/ai/combat/CombatCoverUtilities.h:535
namespace ns_CombatCoverLocation_GetClassType {
extern uint32_t CombatCoverLocation_GetClassType_local_static_guard, CombatCoverLocation_GetClassType_uiclassType;
extern const char str_CombatCoverLocation[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoverLocation; caches the registered type ID.
uint32_t CombatCoverLocation_GetClassType() {
    if (!(CombatCoverLocation_GetClassType_local_static_guard & 1)) {
        CombatCoverLocation_GetClassType_local_static_guard |= 1;
        return CombatCoverLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoverLocation);
    }
    return CombatCoverLocation_GetClassType_uiclassType;
}
}   // namespace ns_CombatCoverLocation_GetClassType

// @f4 0x14101e420  game/ai/combat/CombatCoverUtilities.h:431
extern uint32_t CombatCoverSearch_GetClassType_local_static_guard, CombatCoverSearch_GetClassType_uiclassType;
extern const char str_CombatCoverSearch[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoverSearch; caches the registered type ID.
uint32_t CombatCoverSearch_GetClassType() {
    if (!(CombatCoverSearch_GetClassType_local_static_guard & 1)) {
        CombatCoverSearch_GetClassType_local_static_guard |= 1;
        return CombatCoverSearch_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoverSearch);
    }
    return CombatCoverSearch_GetClassType_uiclassType;
}

// @f4 0x14101e460  game/ai/combat/CombatCoverUtilities.h:763
namespace ns_CombatCoverSearchDebugData_GetClassType {
extern uint32_t CombatCoverSearchDebugData_GetClassType_local_static_guard, CombatCoverSearchDebugData_GetClassType_uiclassType;
extern const char str_CombatCoverSearchDebugData[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoverSearchDebugData; caches the registered type ID.
uint32_t CombatCoverSearchDebugData_GetClassType() {
    if (!(CombatCoverSearchDebugData_GetClassType_local_static_guard & 1)) {
        CombatCoverSearchDebugData_GetClassType_local_static_guard |= 1;
        return CombatCoverSearchDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoverSearchDebugData);
    }
    return CombatCoverSearchDebugData_GetClassType_uiclassType;
}
}   // namespace ns_CombatCoverSearchDebugData_GetClassType

// @f4 0x14101e4a0  game/ai/combat/CombatCoverUtilities.h:473
namespace ns_CombatCoverSearchResult_GetClassType {
extern uint32_t CombatCoverSearchResult_GetClassType_local_static_guard, CombatCoverSearchResult_GetClassType_uiclassType;
extern const char str_CombatCoverSearchResult[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoverSearchResult; caches the registered type ID.
uint32_t CombatCoverSearchResult_GetClassType() {
    if (!(CombatCoverSearchResult_GetClassType_local_static_guard & 1)) {
        CombatCoverSearchResult_GetClassType_local_static_guard |= 1;
        return CombatCoverSearchResult_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoverSearchResult);
    }
    return CombatCoverSearchResult_GetClassType_uiclassType;
}
}   // namespace ns_CombatCoverSearchResult_GetClassType

// @f4 0x14101e4e0  game/ai/combat/CombatCoverUtilities.h:679
namespace ns_CombatEnterCoverPathController_GetClassType {
extern uint32_t CombatEnterCoverPathController_GetClassType_local_static_guard, CombatEnterCoverPathController_GetClassType_uiclassType;
extern const char str_CombatEnterCoverPathController[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatEnterCoverPathController; caches the registered type ID.
uint32_t CombatEnterCoverPathController_GetClassType() {
    if (!(CombatEnterCoverPathController_GetClassType_local_static_guard & 1)) {
        CombatEnterCoverPathController_GetClassType_local_static_guard |= 1;
        return CombatEnterCoverPathController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatEnterCoverPathController);
    }
    return CombatEnterCoverPathController_GetClassType_uiclassType;
}
}   // namespace ns_CombatEnterCoverPathController_GetClassType

// @f4 0x14101e520  game/ai/combat/CombatCoverUtilities.h:708
namespace ns_CombatMantlePathController_GetClassType {
extern uint32_t CombatMantlePathController_GetClassType_local_static_guard, CombatMantlePathController_GetClassType_uiclassType;
extern const char str_CombatMantlePathController[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMantlePathController; caches the registered type ID.
uint32_t CombatMantlePathController_GetClassType() {
    if (!(CombatMantlePathController_GetClassType_local_static_guard & 1)) {
        CombatMantlePathController_GetClassType_local_static_guard |= 1;
        return CombatMantlePathController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMantlePathController);
    }
    return CombatMantlePathController_GetClassType_uiclassType;
}
}   // namespace ns_CombatMantlePathController_GetClassType

// @f4 0x14101e560  game/ai/combat/CombatCoverUtilities.h:653
namespace ns_CombatPathingGoalPolicyFindCover_GetClassType {
extern unsigned int CombatPathingGoalPolicyFindCover_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicyFindCover_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFindCover", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFindCover()
{
    if (!(CombatPathingGoalPolicyFindCover_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyFindCover_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingGoalPolicyFindCover", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyFindCover_GetClassType_uiclassType = crc;
    }
    return CombatPathingGoalPolicyFindCover_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyFindCover_GetClassType

// @f4 0x14101e620  game/ai/combat/CombatCoverUtilities.h:516
struct MovementQuery
{
    uint8_t queryState[0x44];
    float scale;
    uint8_t rangeState[0x30];
    float baseCost;
    uint8_t costState[0x24];
    float distance;

    uint8_t CombatCoverEdge_GetCoverHeight(float distance);
};

struct MovementEvaluator
{
    uint8_t evaluatorState[0x10];
    MovementQuery query;

    float CombatCoverLocation_GetCoverWorldHeight();
};

float MovementEvaluator::CombatCoverLocation_GetCoverWorldHeight()
{
    const float scaledCost = query.scale * 0.0f + query.baseCost;
    const uint8_t extraCost = query.CombatCoverEdge_GetCoverHeight(query.distance);
    return static_cast<float>(extraCost) + scaledCost;
}

// @f4 0x14101e670  game/ai/combat/CombatCoverUtilities.h:181
namespace ns_CombatCoverEdge_GetDirection {
struct NiPoint3 {
    float x, y, z;
    NiPoint3 operator+(const NiPoint3& o) const
    {
        NiPoint3 r = {x + o.x, y + o.y, z + o.z};
        return r;
    }
    NiPoint3 operator-(const NiPoint3& o) const
    {
        NiPoint3 r = {x - o.x, y - o.y, z - o.z};
        return r;
    }
    NiPoint3 operator*(float s) const
    {
        NiPoint3 r = {x * s, y * s, z * s};
        return r;
    }
    float Dot(const NiPoint3& o) const { return y * o.y + x * o.x + z * o.z; }
};

struct CombatCoverEdge {
    unsigned char pad0[0x18];
    NiPoint3 pos;     // 0x18
    unsigned char pad1[0x3c - 0x24];
    NiPoint3 EdgeVector;     // 0x3c
    int GetDirection(float t, const NiPoint3& point);
};

int CombatCoverEdge::GetDirection(float afOffset, const NiPoint3& arLocation)
{
    NiPoint3 p = EdgeVector * afOffset + pos;
    NiPoint3 d = arLocation - p;
    return EdgeVector.Dot(d) > 0.0f;
}
}   // namespace ns_CombatCoverEdge_GetDirection

// @f4 0x14101e700  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatPathingGoalPolicyFindCover_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindCover_GetClassType_uiclassType;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData {
    char data[0x1d0];
};


struct CombatPathRequest : CombatPathRequestData, CombatPathingGoalPolicy {
};

// src: reasoned name (returns the "CombatPathingGoalPolicyFindCover" base when asked for that type id)
CombatPathingGoalPolicy* GetGoalPolicy(CombatPathRequest* request, uint32_t typeID)
{
    if (!(CombatPathingGoalPolicyFindCover_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindCover_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingGoalPolicyFindCover", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyFindCover_GetClassType_uiclassType = hash;
    }
    CombatPathingGoalPolicy* policy = 0;
    if (CombatPathingGoalPolicyFindCover_GetClassType_uiclassType == typeID) policy = request;
    return policy;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x14101e780  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindCover {
// Navmesh A* search that carries a goal policy and a search policy as base
// classes; GetGoalPolicy hands out the goal-policy base of a typed search.
// src: PDB 1.10.155


template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT
{
public:
    GoalPolicy* GetGoalPolicy(unsigned int auiType);

private:
    char pad_0000[0x1d0];  // CombatNavmeshSearch base subobject
    GoalPolicy goalPolicy;  // +0x1d0
};

extern const char str_CombatPathingGoalPolicyFindCover[];  // "CombatPathingGoalPolicyFindCover"
extern unsigned CombatPathingGoalPolicyFindCover_GetClassType_uiclassType;      // class-type id of the goal policy
extern unsigned CombatPathingGoalPolicyFindCover_GetClassType_local_static_guard;      // one-time init guard of the class-type id

unsigned __fastcall BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned* crcOut, const char* text, unsigned flags, unsigned seed);  // BSCRC32::GenerateCRC  // src: PDB 1.10.155

template <class GoalPolicy, class SearchPolicy>
GoalPolicy* CombatNavmeshSearchT<GoalPolicy, SearchPolicy>::GetGoalPolicy(unsigned int auiType)
{
    unsigned int classType;

    if ((CombatPathingGoalPolicyFindCover_GetClassType_local_static_guard & 1) == 0)
    {
        unsigned int auiCRC = 0;
        CombatPathingGoalPolicyFindCover_GetClassType_local_static_guard |= 1u;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&auiCRC, str_CombatPathingGoalPolicyFindCover, 0, 0);
        classType = auiCRC;
        CombatPathingGoalPolicyFindCover_GetClassType_uiclassType = auiCRC;
    }
    else
    {
        classType = CombatPathingGoalPolicyFindCover_GetClassType_uiclassType;
    }

    if (classType == auiType && this != nullptr)
        return &this->goalPolicy;
    else
        return nullptr;
}

template class CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>;
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindCover

// @f4 0x14101e800  game/ai/combat/CombatCoverUtilities.h:179
namespace ns_CombatCoverEdge_GetHeading {
// Applies the vector.  src: reasoned name
extern "C" void NiPoint3_GetZAngleFromVector(void* aVec);

// The vector.  src: reasoned name
struct Vec3
{
    float x;   // 0x00
    float y;   // 0x04
    float z;   // 0x08
};

// The object.  src: reasoned name
struct CombatCoverEdge
{
    char pad000[0x30];
    float Normal_x;   // 0x30
    float Normal_y;   // 0x34
    float Normal_z;   // 0x38
    void GetHeading();
};

// Applies the negated position.
// src: reasoned name
void CombatCoverEdge::GetHeading()
{
    Vec3 v;
    v.x = -Normal_x;
    v.y = -Normal_y;
    v.z = -Normal_z;
    NiPoint3_GetZAngleFromVector(&v);
}
}   // namespace ns_CombatCoverEdge_GetHeading

// @f4 0x14101f4d0  game/ai/combat/CombatBlackboard.h:56
namespace ns_CombatBlackboardMember_GetObjectSize_NiPointer {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int CombatBlackboardMember_GetObjectSize_NiPointer()
{
    return 8;
}
}   // namespace ns_CombatBlackboardMember_GetObjectSize_NiPointer
