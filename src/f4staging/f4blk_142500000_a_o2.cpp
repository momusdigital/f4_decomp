// src/f4staging/f4blk_142500000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x14250a100
namespace f4m_14250a100 {
extern uint8_t DAT_146594890;

struct InterfaceD_14250a100 {
    virtual void unk00();
    virtual void* unk08();
};

struct InterfaceC_14250a100 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual InterfaceD_14250a100* unk18(void* arg);
};

struct InterfaceA_14250a100 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual bool unkc0();
};

struct SubObjectB_14250a100 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual bool unk50();
};

struct Object_14250a100 {
    uint64_t unk00;                       
    uint64_t unk08;                       
    InterfaceA_14250a100* unk10;          
    uint64_t unk18;                       
    uint64_t unk20;                       
    SubObjectB_14250a100 unk28;           
    uint8_t unk30[0x168];                 
    InterfaceC_14250a100* unk198;         
};

float FUN_14250a6e0(Object_14250a100* obj);
bool FUN_1425346c0(void* arg);

bool FUN_14250a100(Object_14250a100* obj)
{
    if (obj->unk10->unkc0()) {
        InterfaceC_14250a100* holder = obj->unk198;
        InterfaceD_14250a100* item = 0;
        bool flag = holder != 0 && (item = holder->unk18(&DAT_146594890)) != 0 &&
                    FUN_1425346c0(item->unk08());
        float value = FUN_14250a6e0(obj);
        bool positive = value > 0.0f;
        if (obj->unk28.unk50() && !positive && !flag)
            return true;
        return false;
    }
    return false;
}
}   // namespace f4m_14250a100

// @f4 0x14250a6e0
namespace f4m_14250a6e0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

struct BSTSmartPointerIntrusiveRefCount {};

class BSPathingNode {
public:
    bool IsTeleportDoorNode() const;

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
};

class BSPathingSolution {
public:
    BSPathingNode* GetLastNode() {
        const uint32_t uiSize = NodeArray.size;
        return uiSize ? &NodeArray[uiSize - 1] : nullptr;
    }

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    uint32_t uiUnknown80;
    uint32_t uiUnknown84;
    uint32_t uiUnknown88;
    uint32_t uiUnknown8C;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> NodeArray;
    uint32_t uiUnknownA8;
    bool bUnknownAC;
};

class BSPathingRequest {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    float fUnknown90;
};

class MovementAgentPathFollowerStandard {
public:
    enum PATH_FOLLOWER_STATE {
    };

    virtual void VirtualSlot00();

    static bool IsStateWithGoalSpeed(PATH_FOLLOWER_STATE aeState) {
        return aeState == 1 || aeState == 2 || aeState == 3 || aeState == 4 || aeState == 6 || aeState == 7 ||
               aeState == 8 || aeState == 13 || aeState == 15 || aeState == 16 || aeState == 17;
    }

private:
    float GetCurrentNormalizedSpeedAtGoal() const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    float fLastParameter;
    unsigned int MyID;
    void* pRegisterInterface;
    void* Lock;
    PATH_FOLLOWER_STATE eState;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
};

// src: PC_PDB_2019 0x14250a6e0
float MovementAgentPathFollowerStandard::GetCurrentNormalizedSpeedAtGoal() const {
    if (IsStateWithGoalSpeed(eState) && spPath && spPath->NodeArray.size != 0) {
        BSPathingNode* pLastNode = spPath->GetLastNode();
        if (pLastNode && (spPath->bUnknownAC || spPath->uiUnknown8C != spPath->uiUnknown80 - 1 ||
                          pLastNode->IsTeleportDoorNode())) {
            return 0.0f;
        }
        return spRequest->fUnknown90;
    }
    return 0.0f;
}
}   // namespace f4m_14250a6e0

// @f4 0x14250a940
namespace f4m_14250a940 {
// src: PDB 1.10.155
struct BSPathingLocation
{
    NiPoint3 Location;              // 0x00
    const void* pNavMesh;           // 0x10
    const void* pNavMeshes;         // 0x18
    void* spCell;                   // 0x20
    unsigned __int16 usTriangle;    // 0x28
    unsigned __int8 uiFlags;        // 0x2a
    unsigned __int8 uiClientData;   // 0x2b
};

// src: PDB 1.10.155
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155
template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSPathingSolution;
class IMovementState;
class IMovementMessageInterface;

// src: PDB 1.10.155
struct IPathFollowerAction
{
    void** __vftable;               // 0x00
};

class MovementMessage;
struct PathFollowerStateUpdateData;

// src: PDB 1.10.155
class BSPathingNode
{
public:
    char pad_0x00[0x10];
    const void* pNavMesh;           // 0x10
    char pad_0x18[0x10];
    unsigned __int16 usTriangle;    // 0x28
    char pad_0x2a[0x1e];

    bool GetActionAtNode(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& arMessage) const;
};

// src: PDB 1.10.155
struct BSPathingSolution
{
    void** __vftable;               // 0x00
    char pad_0x08[0x88];
    BSPathingNode* pBuffer;         // 0x90
    unsigned __int64 capacity;      // 0x98
    unsigned int iSize;             // 0xa0
};

// src: PDB 1.10.155
class MovementMessage
{
public:
    void** __vftable;               // 0x00
    long uiRefCount;                // 0x08
};

// src: PDB 1.10.155
struct PathFollowerActionExecuteData
{
    float fNextParameter;           // 0x00
};

// src: PDB 1.10.155
class IMovementInterface
{
public:
    virtual ~IMovementInterface() = 0;                                          // 00
};

// src: PDB 1.10.155
class IMovementState : public IMovementInterface
{
public:
    virtual unsigned int DoGetNumericID() const = 0;                             // 01
    virtual void DoGetPathingLocation(BSPathingLocation& arPathingLocation) = 0; // 02
};

// src: PDB 1.10.155
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface() = 0;                        // 00
    virtual bool RegisterInterface(const BSFixedString* acsTypeString, IMovementInterface* apInterface) = 0; // 01
    virtual IMovementInterface* GetInterface(const BSFixedString* acsTypeString) = 0; // 02
    virtual IMovementMessageInterface* GetInterface_2(const BSFixedString* acsTypeString) = 0; // 03
};

// src: PDB 1.10.155
class IMovementMessageInterface : public IMovementInterface
{
public:
    virtual void UnusedSlot() = 0;                                              // 01
    virtual void SendMessage(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& arMessage) = 0; // 02
};

// src: PDB 1.10.155
class MovementAgentPathFollowerStandard
{
public:
    char pad_0x00[0x10];
    IMovementState* pMovementState;                             // 0x10
    char pad_0x18[0x178];
    float fLastParameter;                                       // 0x190
    IMovementControllerRegisterInterface* pRegisterInterface;   // 0x198
    char pad_0x1a0[0x18];
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath; // 0x1b8

    void PlayActionAtNode(const PathFollowerStateUpdateData& arUpdateData, unsigned int auiNodeIndex);
};

extern unsigned char DAT_1465946a0[]; // IMovementMessageInterface::TypeString
extern void FUN_142488da0(BSPathingLocation* self);   // BSPathingLocation::BSPathingLocation
extern void FUN_1424891c0(BSPathingLocation* self);   // BSPathingLocation::~BSPathingLocation

// MovementAgentPathFollowerStandard::PlayActionAtNode  // src: PC_PDB_2019 0x14250a940
void MovementAgentPathFollowerStandard::PlayActionAtNode(const PathFollowerStateUpdateData& arUpdateData,
                                                         unsigned int auiNodeIndex)
{
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spactionAtNode;
    spactionAtNode.pPtr = nullptr;

    {
        BSPathingLocation location;
        FUN_142488da0(&location);
        PathFollowerActionExecuteData executeData;

        pMovementState->DoGetPathingLocation(location);

        BSPathingNode* const pBufferLocal = spPath.pPtr->pBuffer;
        (void)pBufferLocal;
        if (pBufferLocal[auiNodeIndex].GetActionAtNode(spactionAtNode)) {
            if (spPath.pPtr->pBuffer[auiNodeIndex].pNavMesh == location.pNavMesh ||
                (spPath.pPtr->pBuffer[auiNodeIndex].usTriangle == 0xffff && location.usTriangle == 0xffff)) {
                IMovementControllerRegisterInterface* pRegisterInterface = this->pRegisterInterface;
                if (pRegisterInterface != nullptr) {
                    IMovementMessageInterface* pInterface = pRegisterInterface->GetInterface_2(
                        (const BSFixedString*)DAT_1465946a0);
                    if (pInterface != nullptr) {
                        IPathFollowerAction* pAction = (IPathFollowerAction*)((void*(__fastcall*)(MovementMessage*))
                            spactionAtNode.pPtr->__vftable[6])(spactionAtNode.pPtr);
                        if (pAction != nullptr) {
                            void** pActionVtable = pAction->__vftable;
                            executeData.fNextParameter = 0.0f;
                            if (((bool(__fastcall*)(IPathFollowerAction*, const PathFollowerStateUpdateData&,
                                                    PathFollowerActionExecuteData*))pActionVtable[3])(
                                    pAction, arUpdateData, &executeData)) {
                                BSPathingSolution* pPath = spPath.pPtr;
                                fLastParameter = executeData.fNextParameter;
                                float maxParameter = (float)(pPath->iSize - 1);
                                if (executeData.fNextParameter > maxParameter)
                                    fLastParameter = maxParameter;
                            }
                        }
                        pInterface->SendMessage(spactionAtNode);
                    }
                }
            }
        }
        FUN_1424891c0(&location);
    }

    MovementMessage* pMessage = spactionAtNode.pPtr;
    if (pMessage != nullptr && _InterlockedDecrement(&pMessage->uiRefCount) == 0)
        ((void(__fastcall*)(MovementMessage*, int))pMessage->__vftable[0])(pMessage, 1);
}
}   // namespace f4m_14250a940

// @f4 0x14250aad0
namespace f4m_14250aad0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_142567df0(void*);

void FUN_14250aad0(Object* apArg1)
{
    FUN_142567df0(&apArg1->m18);
}
}   // namespace f4m_14250aad0

// @f4 0x14250aae0
namespace f4m_14250aae0 {
// The counted object's header sits at a fixed distance before the part this sees.
struct RefCounted {
    long     count;    // 0x00
    uint32_t unk04;    // 0x04
    uint64_t unk08;    // 0x08
    uint64_t unk10;    // 0x10
    uint64_t unk18;    // 0x18
    uint64_t unk20;    // 0x20
    uint64_t unk28;    // 0x28
    uint8_t  owner;    // 0x30
};

void FUN_14250aae0(uint8_t* ownerTail)
{
    RefCounted* object = (RefCounted*)(ownerTail - 0x30);
    _InterlockedIncrement(&object->count);
}
}   // namespace f4m_14250aae0

// @f4 0x14250aaf0
namespace f4m_14250aaf0 {
typedef volatile long atomic_long;
extern "C" long _InterlockedDecrement(atomic_long* target);

// src: RTTI
struct MovementAgentPathFollowerStandard {
    // Virtual slot 3: atomically decrement a counter in the enclosing object.
    long FUN_14250aaf0();
};

long MovementAgentPathFollowerStandard::FUN_14250aaf0() {
    return _InterlockedDecrement((atomic_long*)((char*)this - 0x30));
}
}   // namespace f4m_14250aaf0

// @f4 0x14250ab10
namespace f4m_14250ab10 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct UnknownData
{
    uint8_t unknown000[0xa0];
    uint32_t unknown0a0;
};

struct MovementAgentPathFollowerStandard
{
    uint8_t unknown000[0x1a8];
    uint32_t unknown1a8;
    uint8_t unknown1ac[0x0c];
    UnknownData* unknown1b8;
};

bool FUN_14250ab10(const MovementAgentPathFollowerStandard* agent)
{
    uint32_t state = agent->unknown1a8;
    if (state == 1 || state == 2 || state == 3 || state == 4 ||
        state == 6 || state == 7 || state == 8 || state == 13 ||
        state == 15 || state == 16 || state == 17)
    {
        if (agent->unknown1b8 != NULL && agent->unknown1b8->unknown0a0 != 0)
            return true;
    }
    return false;
}
}   // namespace f4m_14250ab10

// @f4 0x14250ab50
namespace f4m_14250ab50 {
class NiAVObject;

// Face target of a pathing goal.
struct BSPathingFaceTarget {
    enum FACE_TARGET_TYPE {
        FACE_TARGET_NONE = 0,
        FACE_TARGET_ANGLE = 1
    };

    FACE_TARGET_TYPE eType;  // +0x00
    NiPoint3 Point;          // +0x04
    float fAngle;            // +0x10
    float fAngleToleranceCCW;  // +0x14
    float fAngleToleranceCW;   // +0x18
};

// Interface that reports a heading for a teleport door.
class IPathingDoorHeading {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual bool GetDoorHeading(float& arHeading) const;  // +0x60
};

struct BSPathingDoorData {
    uint64_t unk0;
    uint64_t unk8;
    IPathingDoorHeading* pDoor;  // +0x10
};

// One node of a path (0x48 bytes).
class BSPathingNode {
public:
    bool IsTeleportDoorNode() const;

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    BSPathingDoorData* pDoorData;  // +0x30
    NiPoint3 Direction;            // +0x38
    uint32_t unk44;
};

class BSPathingSolution {
public:
    const BSPathingNode* GetLastNode() const {
        if (uiNodeCount == 0) {
            return 0;
        }
        return &pNodes[uiNodeCount - 1];
    }

    uint64_t unk0;
    uint64_t unk8;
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
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint32_t uiSegmentCount;    // +0x80
    uint32_t unk84;
    uint32_t unk88;
    uint32_t uiCurrentSegment;  // +0x8c
    BSPathingNode* pNodes;      // +0x90
    uint32_t uiNodeCapacity;    // +0x98
    uint32_t unk9c;
    uint32_t uiNodeCount;       // +0xa0
    uint32_t unka4;
    uint32_t unka8;
    bool bComplete;             // +0xac
};

class BSPathingGoal {
public:
    void ExtractFaceTarget(BSPathingFaceTarget& arOutFaceTarget) const;
};

class BSPathingRequest {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    BSPathingGoal Goal;      // +0x48
    uint8_t unk49;
    uint8_t unk4a;
    uint8_t unk4b;
    uint32_t unk4c;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint8_t unk80;
    uint8_t unk81;
    uint8_t unk82;
    uint8_t ucGoalFlags;     // +0x83
};

namespace MovementUtils {
    float ComputeHeadingFromVector(const NiPoint3& arVector);
}

extern float DAT_1438a60a8;
extern float DAT_1438a6024;
extern NiPoint3 DAT_145c08da0;

class MovementAgentPathFollowerStandard {
public:
    enum PATH_FOLLOWER_STATE {
        STATE_0 = 0
    };

    bool GetCurrentGoalFaceTarget(BSPathingFaceTarget& arOutFaceTarget) const;

    uint64_t unk0;
    uint64_t unk8;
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
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    PATH_FOLLOWER_STATE eState;   // +0x1a8
    BSPathingRequest* spRequest;  // +0x1b0
    BSPathingSolution* spPath;    // +0x1b8
};

// src: PC_PDB_2019 0x14250ab50
bool MovementAgentPathFollowerStandard::GetCurrentGoalFaceTarget(BSPathingFaceTarget& arOutFaceTarget) const
{
    if (eState == 1 || eState == 2 || eState == 3 || eState == 4 || eState == 6 || eState == 7 || eState == 8 ||
        eState == 13 || eState == 15 || eState == 16 || eState == 17) {
        if (spPath && spPath->uiNodeCount != 0) {
            const BSPathingNode* pNode = spPath->GetLastNode();
            if (pNode && (spPath->bComplete ||
                          (spPath->uiCurrentSegment != spPath->uiSegmentCount - 1 && pNode->IsTeleportDoorNode()))) {
                arOutFaceTarget.eType = BSPathingFaceTarget::FACE_TARGET_ANGLE;
                if (pNode->IsTeleportDoorNode() && pNode->pDoorData &&
                    pNode->pDoorData->pDoor->GetDoorHeading(arOutFaceTarget.fAngle)) {
                    arOutFaceTarget.fAngle += 3.1415927f;
                } else {
                    arOutFaceTarget.fAngle = MovementUtils::ComputeHeadingFromVector(pNode->Direction);
                }
                arOutFaceTarget.fAngleToleranceCCW = arOutFaceTarget.fAngleToleranceCW = DAT_1438a6024 * DAT_1438a60a8;
                arOutFaceTarget.Point.x = DAT_145c08da0.x;
                arOutFaceTarget.Point.y = DAT_145c08da0.y;
                arOutFaceTarget.Point.z = DAT_145c08da0.z;
                return true;
            }
        }
    }

    if (spRequest && (spRequest->ucGoalFlags & 0xc)) {
        spRequest->Goal.ExtractFaceTarget(arOutFaceTarget);
        return true;
    }
    return false;
}
}   // namespace f4m_14250ab50

// @f4 0x14250acf0
namespace f4m_14250acf0 {
struct Entry_14250acf0
{
    char pad[0x30];
    void* handle;
    char pad2[0x48 - 0x38];
};

struct List_14250acf0
{
    char pad[0x90];
    Entry_14250acf0* entries;
    char pad2[0xa0 - 0x98];
    uint32_t count;
};

class Obj_14250acf0
{
public:
    void FUN_14250acf0();

    char pad[0x1b8];
    List_14250acf0* list;
    char pad2[0x1e0 - 0x1c0];
    uint32_t defaultValue;
    float value;
    uint32_t pad3;
    uint32_t index;
};

void Obj_14250acf0::FUN_14250acf0()
{
    uint32_t found = 0xffffffff;
    uint32_t i = index + 1;
    while (i < list->count && found == 0xffffffff)
    {
        if (*(void**)((char*)list->entries + (uint64_t)i * 0x48 + 0x30))
            found = i;
        ++i;
    }
    index = found;
    if (list && found < list->count - 1)
        value = (float)found;
    else
        *(uint32_t*)&value = defaultValue;
}
}   // namespace f4m_14250acf0

// @f4 0x14250ad80
namespace f4m_14250ad80 {
struct Node_14250ad80 {
    char unused0[0x30];
    void* marker;
    char unused38[0x10];
};

// Returns the index of the first path node after `index` that has a marker (+0x30), or -1.
int FUN_14250ad80(const char* follower, uint32_t index)
{
    const char* path = *reinterpret_cast<const char* const*>(follower + 0x1B8);
    uint32_t count = *reinterpret_cast<const uint32_t*>(path + 0xA0);
    int found = -1;
    for (uint32_t i = index + 1; i < count && found == -1; ++i) {
        if ((*reinterpret_cast<const Node_14250ad80* const*>(path + 0x90))[i].marker) {
            found = i;
        }
    }
    return found;
}
}   // namespace f4m_14250ad80

// @f4 0x14250add0
namespace f4m_14250add0 {
extern "C" void* DAT_146594690;
extern "C" void FUN_14250c270(void* self);

struct Cls_14250add0 {
    uint8_t unk00[0x198];
    void* ptr198;
    uint8_t unk1a0[0x20];
    void* ptr1c0;
};

extern "C" void FUN_14250add0(Cls_14250add0* self)
{
    void* p = self->ptr198;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void* (__fastcall *Fn18)(void*, void*);
        void* r = reinterpret_cast<Fn18>(vt[3])(p, &DAT_146594690);
        if (r != nullptr) {
            void** vt2 = *reinterpret_cast<void***>(r);
            typedef void (__fastcall *Fn28)(void*);
            reinterpret_cast<Fn28>(vt2[5])(r);
        }
    }
    void* q = self->ptr1c0;
    if (q != nullptr) {
        self->ptr1c0 = nullptr;
        FUN_14250c270(q);
    }
}
}   // namespace f4m_14250add0

// @f4 0x14250ae30
namespace f4m_14250ae30 {
// src: PC_PDB_2019 0x14250ae30

class BSPathingSolution {
public:
    char pad00[0xa0];
    uint32_t detailedNodesCount;

    float ComputeDistanceBetweenParameters(float afFrom, float afTo) const;
};

class MovementAgentPathFollowerStandard {
private:
    char pad00[0x190];
    float fLastParameter;
    char pad194[0x14];
    uint32_t eState;
    void* pad1b0;
    BSPathingSolution* spPath;

    bool IsUsingDetailedPath() const {
        uint32_t s = (eState <= 17 ? eState : 0);
        return ((s == 1 || s == 2 || s == 3 || s == 4 || s == 6 ||
                 s == 7 || s == 8 || s == 13 || s == 15 || s == 16 || s == 17) &&
                spPath && spPath->detailedNodesCount != 0);
    }

    bool GetDistanceToParameterImpl(float afParameter, float& arfRetDistance) const;
};

bool MovementAgentPathFollowerStandard::GetDistanceToParameterImpl(float afParameter, float& arfRetDistance) const
{
    if (IsUsingDetailedPath()) {
        if (!(fLastParameter >= afParameter)) {
            arfRetDistance = spPath->ComputeDistanceBetweenParameters(fLastParameter, afParameter);
        } else {
            arfRetDistance = 0.0f;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14250ae30

// @f4 0x14250afe0
namespace f4m_14250afe0 {
int32_t FUN_14250afe0(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_14250afe0
