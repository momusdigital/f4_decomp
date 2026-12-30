#define NDEBUG
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTSingletonImplicit.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiPointer.h"
#include "BSIntrusiveRefCounted.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTSmallArrayHeapAllocator_112.h"
#include "TESForm.h"
#include "MagicTarget.h"
#include "OBJ_REFR.h"
#include "MemoryManager.h"
#include <float.h>
#include <math.h>
#include <new>
#include <DirectXMath.h>
#include "BSTArray_inst.h"
#include "shared/HandleManager.h"
#include "AIProcess.h"
#include "shared/BSPathingActorAttributes.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingDoor.h"
#include "types/BGSAction.h"
#include "types/ScrapHeap.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "TESObjectREFR.h"
using namespace DirectX;

class NiNode;
class TESIdleForm;

template<class T0> struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T0* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
    }
    static void Release(T0* apPtr)
    {
        if (apPtr && _InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

template<class T0, template<class> class T1> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T0* apPtr) : pPtr(apPtr) { T1<T0>::Acquire(pPtr); }
    BSTSmartPointer(const BSTSmartPointer& aspOther) : pPtr(aspOther.pPtr) { T1<T0>::Acquire(pPtr); }
    template<class U> BSTSmartPointer(const BSTSmartPointer<U, T1>& aspOther) : pPtr(aspOther.pPtr) { T1<T0>::Acquire(pPtr); }
    ~BSTSmartPointer() { T1<T0>::Release(pPtr); }
    T0* operator->() const { return pPtr; }
    T0& operator*() const { return *pPtr; }

    T0* pPtr;
};


// src: PC_PDB_2019 BSPathingSpace (vftable order)
class BSPathingSpace : public BSIntrusiveRefCounted
{
public:
    virtual unsigned int GetType() const;
    virtual bool IsEqual(const BSTSmartPointer<BSPathingSpace, BSTSmartPointerIntrusiveRefCount>& aspOther) const;
    virtual bool GetFlightMaximumHeightAtPosition(const NiPoint3& arPosition, float afRadius, float& arfHeight) const;
    virtual ~BSPathingSpace();
};

// src: PC_PDB_2019 BSPathingCell (vftable order)
class BSPathingCell : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingCell();
    virtual unsigned int GetType() const;
    virtual void Write(void* apStream) const;
    virtual void Read(void* apStream);
    virtual void FixupNumericID(void* apFixup);
    virtual bool IsEqual(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspOther) const;
    virtual void GetSpace(BSTSmartPointer<BSPathingSpace, BSTSmartPointerIntrusiveRefCount>& aspSpace) const;
};

namespace Movement
{
    // src: PC_PDB_2019 Movement::MaxSpeeds
    struct MaxSpeeds
    {
        MaxSpeeds()
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    Speeds[i][j] = 0.0f;
        }

        float Speeds[7][4];
    };
}

// src: PC_PDB_2019 IMovementState (vftable order; the slots this file does not call are placeholders)
struct IMovementState
{
    virtual ~IMovementState();
    virtual void DoGetNumericID() const;
    virtual void DoGetPathingLocation() const;
    virtual void DoGetLocation() const;
    virtual void DoGetEulerAngles() const;
    virtual void DoGetMovementSpeed() const;
    virtual void DoGetAnimationSpeed() const;
    virtual void DoGetCurrentSpeed() const;
    virtual void DoGetRotationSpeed() const;
    virtual void DoGetMovementRotation() const;
    virtual void GetMaxSpeeds(Movement::MaxSpeeds& arSpeeds) const;
    float DenormalizeSpeed(float afSpeed) const;
    float GetMaxSpeed() const;
    void GetMaxRotationSpeed(const Movement::MaxSpeeds& arSpeeds, NiPoint3& arRotationSpeed) const;
    // Q14: the turn speed limit of the current movement type
    float GetMaxTurnSpeed() const
    {
        Movement::MaxSpeeds maxSpeeds;
        GetMaxSpeeds(maxSpeeds);
        NiPoint3 rotationSpeed;
        GetMaxRotationSpeed(maxSpeeds, rotationSpeed);
        return rotationSpeed.z;
    }
    void GetDirectionAngles(NiPoint3& arAngles, bool abHeadingOnly) const;
};

enum PROCESS_TYPE;

// src: PC_PDB_2019 TESObjectREFR (size 0x110; the bases this file does not use are left out)
class BGSInventoryList;

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_HEAD = 4
    };
}

// src: PC_PDB_2019 Actor (IMovementState at 0x128 through ActorState)
class Actor : public TESObjectREFR, public MagicTarget, public IMovementState
{
public:
    NiNode* GetNodeFromBodyPart(BGSBodyPartDefs::LIMB_ENUM aeBodyPart);
    PROCESS_TYPE GetProcessLevel() const;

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
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t pSinksA_pBuffer;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    AIProcess* pCurrentProcess;   // 0x300
};

// src: PC_PDB_2019 NiAVObject world translation (NiNode)
class NiNode
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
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
    NiPoint3 WorldTranslate;   // 0xa0
};

template<class Handle> class BSPointerHandleManager;
template<>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    // The look-up through a const handle.
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};

// src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& arLocation);
    BSPathingLocation(const NiPoint3& arLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspCell);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arLocation);
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// src: PC_PDB_2019 BSVirtualPathingNode
class BSVirtualPathingNode
{
public:
    BSPathingLocation Location;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spDoor;
};

// src: PC_PDB_2019 BSPathingNode
class BSPathingNode
{
public:
    BSPathingLocation Location;
    NiPoint3 Tangent;
    float Tangent_y;
    uint64_t unk40;
};

// src: PC_PDB_2019 BSTSmallArrayHeapAllocatorCore
class BSTSmallArrayHeapAllocatorCore
{
public:
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
};

template<class T0> class BSTArray<T0, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    template<class A, class B> unsigned int Add(A aArg1, B aArg2);
    uint32_t QSize() const { return size; }
    T0& operator[](uint32_t auiIndex) { return static_cast<T0*>(QBuffer())[auiIndex]; }
};

template<class T0> class BSTArray<T0, BSTSmallArrayHeapAllocator<112> > : public BSTSmallArrayHeapAllocator<112>, public BSTArrayBase
{
public:
    uint32_t QAllocSize() const { return reinterpret_cast<const BSTSmallArrayHeapAllocatorCore*>(ExtendedBuffer)->uiAllocSize; }
    bool SetAllocSize(uint32_t auiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112> >(this), QAllocSize(), auiAllocSize, sizeof(T0));
    }
    template<class A> unsigned int Add(A aArg);
};

template<class T0> class BSTArray<T0, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }
    void Clear(bool abFreeMemory)
    {
        if (QBuffer())
        {
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }
    void InitialReserve(uint32_t auiCount)
    {
        BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiCount, sizeof(T0));
    }
    unsigned int Add(const T0& arItem)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), this->capacity, sizeof(T0));
        if (uiIndex != unsigned int(-1))
        {
            T0* pItems = static_cast<T0*>(this->data);
            new (&pItems[uiIndex]) T0(arItem);
        }
        return uiIndex;
    }
    void RemoveAll() { Clear(true); }
    uint32_t QSize() const { return size; }
    T0& operator[](uint32_t auiIndex) { return static_cast<T0*>(QBuffer())[auiIndex]; }
};

template<class T0> class BSScrapArray : public BSTArray<T0, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserveSize) { this->InitialReserve(auiReserveSize); }
};

// src: PC_PDB_2019 BSPathingSolution
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    void AddCurrentNode(const BSPathingLocation& arLocation, const NiPoint3& arTangent = NiPoint3::ZERO) { CurrentPathingNodes.Add(arLocation, arTangent); }

    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

// src: PC_PDB_2019 BSPathingStart
class BSPathingStart
{
public:
    // Q14: takes the new location and keeps its own client data
    void SetLocation(const BSPathingLocation& arLocation)
    {
        unsigned char uiClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = uiClientData;
    }

    BSPathingLocation Location;
    float Tangent;
};

// src: PC_PDB_2019 BSPathingGoal
class BSPathingGoal
{
public:
    // Q14: takes the new location and keeps its own client data
    void SetLocation(const BSPathingLocation& arLocation)
    {
        unsigned char uiClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = uiClientData;
    }

    float fTargetAngle;
    float TargetPoint_y;
    float TargetPoint_z;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};


class IMovementParameters
{
public:
    virtual ~IMovementParameters();
    virtual float GetSpeed() const;
};

// src: PC_PDB_2019 BSPathingRequest
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    // Q14: the goal takes the new location and keeps its own client data
    void SetGoalLocation(const BSPathingLocation& arLocation) { Goal.SetLocation(arLocation); }

    // Q14: the start takes the new location and keeps its own client data
    void SetStartLocation(const BSPathingLocation& arLocation) { Start.SetLocation(arLocation); }

    // Q14: the goal faces the given heading exactly
    void SetGoalAngle(float afAngle)
    {
        Goal.Location.uiClientData &= ~8;
        Goal.Location.uiClientData |= 4;
        Goal.fTargetAngle = afAngle;
        Goal.fTargetAngleTolerance = 0.0f;
    }

    BSPathingStart Start;
    BSPathingGoal Goal;
    uint64_t Restrictions_spAvoidNodeArray_m_pObject;
    NiPoint3 OrbitCenter;   // 0xa0
    float fOrbitRadius;   // 0xac
    float fMaxDistance;
    float fMaxCost;
    void* unkb8;
    BSPathingActorAttributes ActorAttributes;
};

// src: PC_PDB_2019 PathingRequestFly
class PathingRequestFly : public BSPathingRequest
{
public:
    const BSPathingLocation& GetStartLocation() const { return Start.Location; }

    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    IMovementParameters* pParameters;   // 0x100
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t OptionalStartArray_pBuffer;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;   // 0x140
    const BGSAction* pAction;
    unsigned int uiActionData;
    float fHeightOffsetMin;
    float fHeightOffsetMax;
    bool bUseHeightOffset;
};

void* AllocateDefaultAlignedBytes(uint64_t auiSize);

// src: PC_PDB_2019 PathingRequestFlyAction
class PathingRequestFlyAction : public PathingRequestFly
{
public:
    void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }
    PathingRequestFlyAction(const PathingRequestFlyAction& arOther);

    int eActionType;   // 0x160
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;   // 0x164
    NiPoint3 TargetLocation;   // 0x168
    const TESIdleForm* pFormEntry;   // 0x178
    const TESIdleForm* pFormAction;   // 0x180
    const TESIdleForm* pFormActionFailed;   // 0x188
    bool bDisableCollisionChecks;   // 0x190
    unsigned int uiTargetCollisionGroup;   // 0x194
};

// src: PC_PDB_2019 BGSDefaultObjectManager
class BGSDefaultObjectManager
{
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    // Q14: the default object of the given kind (the singleton is fetched after the index is read)
    static const BGSAction* GetDefaultObject(int aeObject);

    const BGSAction* pObjectArray[394];   // 0x20
};

class TESIdleForm
{
public:
    unsigned int GetChildCount() const;
};

class TESIdleManager
{
public:
    TESIdleForm* GetIdleToPlay(TESObjectREFR* apRef, TESObjectREFR* apTarget, const BGSAction* apAction);
};
extern TESIdleManager* BSTSingletonSDMBase_pinstanceS_TESIdleManager;

inline const BGSAction* BGSDefaultObjectManager::GetDefaultObject(int aeObject)
{
    return BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pObjectArray[aeObject];
}

namespace MovementUtils
{
    float ComputeHeadingOffsetBetweenVectors(const NiPoint3& arFrom, const NiPoint3& arTo);
    float ComputePitchOffsetBetweenVectors(const NiPoint3& arFrom, const NiPoint3& arTo);
    float ComputeHeadingFromVector(const NiPoint3& arVector);
    float ComputePitchFromVector(const NiPoint3& arVector);
}

namespace BSRandom
{
    float Float(float afMin, float afMax);
}

// The unit's angle constants are set at start-up (initialisers at 0x142a669d0 and 0x142a669f0).
extern const float DEG_TO_RAD_PathBuilderFlight;                             // 0.0174532924
static const float DEG_1_PathBuilderFlight = DEG_TO_RAD_PathBuilderFlight;             // degrees to radians
static const float DEG_360_PathBuilderFlight = DEG_1_PathBuilderFlight * 360.0f;    // const float DEG_360
extern float fFlightPathDefaultTurnSpeed;                                   // fFlightPathDefaultTurnSpeed
extern unsigned char bFlightFavorXYCorrectionOnPathFailure_uValue_str;

// Q14: a scrap-heap ring list with a lazily made head node, as this function uses it
template<class T> class ScrapList
{
public:
    struct Node { Node* pNext; Node* pPrev; T Item; };
    class const_iterator {
    public:
        explicit const_iterator(Node* apNode) : pNode(apNode) {}
        // Q14: the iterators have a destructor of their own
        ~const_iterator() {}
        bool operator!=(const const_iterator& arOther) const { return pNode != arOther.pNode; }
        const T& operator*() const { return pNode->Item; }
        const_iterator& operator++() { pNode = pNode->pNext; return *this; }
        Node* pNode;
    };
    class iterator : public const_iterator {
    public:
        explicit iterator(Node* apNode) : const_iterator(apNode) {}
        T& operator*() const { return this->pNode->Item; }
        iterator& operator++() { this->pNode = this->pNode->pNext; return *this; }
    };
    ScrapList() : pHead(0) {}
    ~ScrapList() {
        if (pHead) {
            Node* pNode = pHead->pNext;
            while (pNode != pHead) { Node* pNext = pNode->pNext; FreeNode(pNode); pNode = pNext; }
            pHead->pPrev = pHead; pHead->pNext = pHead; FreeNode(pHead);
        }
    }
    iterator begin() const { return iterator(pHead ? pHead->pNext : 0); }
    iterator end() const { return iterator(pHead); }
    bool empty() const { return !pHead || pHead->pNext == pHead; }
    bool CreateList() {
        pHead = AllocateNode();
        if (pHead) { pHead->pNext = pHead; pHead->pPrev = pHead; }
        return pHead != 0;
    }
    Node* CreateNode(const T& arItem) {
        Node* pNode = AllocateNode();
        if (pNode) new (&pNode->Item) T(arItem);
        return pNode;
    }
    void insert(iterator aWhere, const T& arItem) {
        if (!pHead) { if (!CreateList()) return; aWhere.pNode = pHead; }
        Node* pNode = CreateNode(arItem);
        if (!pNode) return;
        pNode->pNext = aWhere.pNode;
        pNode->pPrev = aWhere.pNode->pPrev;
        aWhere.pNode->pPrev->pNext = pNode;
        aWhere.pNode->pPrev = pNode;
    }
private:
    static Node* AllocateNode() { return static_cast<Node*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(Node), 8)); }
    static void FreeNode(Node* apNode) { MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(apNode); }
    Node* pHead;
};

namespace PathBuilderFlight
{
    // src: PC_PDB_2019 PathBuilderFlight::ActionInfo
    struct ActionInfo
    {
        ActionInfo() : Translation(NiPoint3::ZERO) {}

        const TESIdleForm* pIdle;
        NiPoint3 Translation;
        const void* pForm;
        float fRotation;
        float fDuration;
        float fAverageSpeed;
    };

    // src: PC_PDB_2019 PathBuilderFlight::ActionPathData
    struct ActionPathData
    {
        NiPoint3 EntryDir;
        NiPoint3 EntryPos;
        NiPoint3 ActionDir;
        NiPoint3 ActionEndPos;
        float fEntryDist;
    };

    bool ValidateVector(const PathingRequestFly& arRequest, const NiPoint3& arFrom, const NiPoint3& arTo, float afRadius);
    unsigned int GetFlightPositions(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA, float afRadius, const NiPoint3& aMovementAngle, bool abApplyInitialDir, const bool abRetryOnFailureC);
    bool ValidateFlightPathLocation(const PathingRequestFly& arRequest, NiPoint3& arLocation, float afRadius);
    void GetMaxSpeeds(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, float& afSpeed, float& afMaxTurnSpeed);
    void SmoothPositions(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA);
    void PadSolution(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution, float afRadius);
    void CalculateTangents(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution);
    bool BuildFlightActionPath(const BSTSmartPointer<PathingRequestFlyAction, BSTSmartPointerIntrusiveRefCount>& aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution);
}

inline XMVECTOR LoadEntry(const NiPoint4& kEntry)
{
    return XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A*>(&kEntry));
}

inline void StoreEntry(NiPoint4& kEntry, FXMVECTOR kValue)
{
    XMStoreFloat4A(reinterpret_cast<XMFLOAT4A*>(&kEntry), kValue);
}

inline void NiMatrix3::MakeZRotation(float fAngle)
{
    const DirectX::XMMATRIX kRotation = DirectX::XMMatrixRotationZ(-fAngle);
    StoreEntry(m_pEntry[0], kRotation.r[0]);
    StoreEntry(m_pEntry[1], kRotation.r[1]);
    StoreEntry(m_pEntry[2], DirectX::g_XMIdentityR2.v);
}

inline void NiMatrix3::MakeXRotation(float fAngle)
{
    const DirectX::XMMATRIX kRotation = DirectX::XMMatrixRotationX(-fAngle);
    StoreEntry(m_pEntry[0], DirectX::g_XMIdentityR0.v);
    StoreEntry(m_pEntry[1], kRotation.r[1]);
    StoreEntry(m_pEntry[2], kRotation.r[2]);
}

inline XMVECTOR TransformRow(FXMVECTOR kVector, FXMVECTOR kRow0, FXMVECTOR kRow1, GXMVECTOR kRow2)
{
    // Q14: the X and Y splats are held together in one aggregate
    struct { XMVECTOR x, y; } kSplat;
    kSplat.x = XMVectorSplatX(kVector);
    kSplat.y = XMVectorSplatY(kVector);
    const XMVECTOR kX = kSplat.x * kRow0;
    const XMVECTOR kY = kSplat.y * kRow1;
    const XMVECTOR kZ = XMVectorSplatZ(kVector) * kRow2;
    return kY + kX + kZ;
}

inline NiMatrix3 NiMatrix3::operator*(const NiMatrix3& mat) const
{
    NiMatrix3 kProduct;
    // Q14: the rows of both matrices are loaded in this order, the last row of mat after the first product row
    const XMVECTOR kMat0 = LoadEntry(mat.m_pEntry[0]);
    const XMVECTOR kRow0 = LoadEntry(m_pEntry[0]);
    const XMVECTOR kRow1 = LoadEntry(m_pEntry[1]);
    const XMVECTOR kRow2 = LoadEntry(m_pEntry[2]);
    const XMVECTOR kMat1 = LoadEntry(mat.m_pEntry[1]);
    StoreEntry(kProduct.m_pEntry[0], TransformRow(kMat0, kRow0, kRow1, kRow2));
    const XMVECTOR kMat2 = LoadEntry(mat.m_pEntry[2]);
    StoreEntry(kProduct.m_pEntry[1], TransformRow(kMat1, kRow0, kRow1, kRow2));
    StoreEntry(kProduct.m_pEntry[2], TransformRow(kMat2, kRow0, kRow1, kRow2));
    return kProduct;
}

// Q14: Gamebryo's clamp
inline float NiClamp(float fValue, float fLow, float fHigh)
{
    if (fValue > fHigh)
        return fHigh;
    if (fValue < fLow)
        return fLow;
    return fValue;
}

// Q14: Gamebryo's clamped arc cosine
inline float NiACos(float fValue)
{
    if (-1.0f < fValue)
    {
        if (fValue < 1.0f)
            return acosf(fValue);
        return 0.0f;
    }
    return 3.1415927f;
}

// @f4-second-body 0x1407a1a70
void PathBuilderFlight::GetMaxSpeeds(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, float& afSpeed, float& afMaxTurnSpeed)
{
    afSpeed = 0.0f;
    afMaxTurnSpeed = 0.0f;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aspRequest->hRef, spref);
    if (spref)
    {
        const Actor* pActor = spref->cFormType == 0x41 ? static_cast<const Actor*>(static_cast<TESObjectREFR*>(spref)) : 0;
        afSpeed = aspRequest->pParameters ? pActor->DenormalizeSpeed(aspRequest->pParameters->GetSpeed()) : pActor->GetMaxSpeed();
        afMaxTurnSpeed = pActor->GetMaxTurnSpeed();
    }
}

// @f4-second-body 0x1407a13b0
void PathBuilderFlight::SmoothPositions(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA)
{
    if (arPositionsA.QSize() > 2)
    {
        NiPoint3 kGoal = aspRequest->Goal.Location.Location;
        if (kGoal.z < aspRequest->Start.Location.Location.z)
        {
            for (uint32_t i = arPositionsA.QSize() - 1; i > 0; --i)
            {
                NiPoint3 kPos = arPositionsA[i];
                const NiPoint3& rNext = (i == arPositionsA.QSize() - 1) ? kGoal : arPositionsA[i + 1];
                if (rNext.z > kPos.z)
                {
                    kPos.z = (rNext.z + arPositionsA[i - 1].z) * 0.5f;
                    arPositionsA[i] = kPos;
                }
            }
        }
    }
}

// @f4-second-body 0x1407a1490
void PathBuilderFlight::PadSolution(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution, float afRadius)
{
    if (aspSolution->CurrentPathingNodes.QSize() >= 2)
    {
        BSTArray<BSPathingNode, BSTArrayHeapAllocator>& rNodes = aspSolution->CurrentPathingNodes;
        const BSPathingNode* pNodes = &rNodes[0];
        uint32_t uiSize = rNodes.QSize();
        NiPoint3 kLast = pNodes[uiSize - 1].Location.Location;
        NiPoint3 kDir = kLast - pNodes[uiSize - 2].Location.Location;
        kDir.Unitize();
        NiPoint3 kPad = kLast + kDir * afRadius * 2.0f;
        ValidateFlightPathLocation(*aspRequest, kPad, afRadius);
        aspSolution->AddCurrentNode(BSPathingLocation(kPad, aspRequest->Start.Location.GetCell()));
    }
}

inline NiPoint3 GetForward(const NiMatrix3& kRotation)
{
    return NiPoint3(kRotation.m_pEntry[1].v.x, kRotation.m_pEntry[1].v.y, kRotation.m_pEntry[1].v.z);
}

// Q14: writes the product through a result parameter; the name is a reasoned one
inline void Multiply(const NiMatrix3& kLeft, const NiMatrix3& kRight, NiMatrix3& kResult)
{
    kResult = kLeft * kRight;
}

// @f4-second-body 0x1407a0160
unsigned int PathBuilderFlight::GetFlightPositions(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA, float afRadius, const NiPoint3& aMovementAngle, bool abApplyInitialDir, const bool abRetryOnFailureC)
{
    unsigned int uiRetries = 0;
    if ((aspRequest->Goal.Location.Location - aspRequest->Start.Location.Location).Length() >= 0.1f)
    {
        float fStep = afRadius * 2.0f;
        if (!(fStep > 0.0f))
            fStep = aspRequest->ActorAttributes.fRadius;

        float fspeed = 0.0f;
        float fmaxTurnSpeed = 0.0f;
        NiMatrix3 currentRot;
        NiPoint3 pathPos;
        NiPoint3 currentDirection;
        float fminHeight;
        NiPoint3 targetDir;
        GetMaxSpeeds(aspRequest, fspeed, fmaxTurnSpeed);
        if (fmaxTurnSpeed == 0.0f)
            fmaxTurnSpeed = fFlightPathDefaultTurnSpeed;
        if (fspeed < fStep)
            fspeed = fStep;
        const float fTime = fStep / fspeed;
        float fMaxAngle = fTime * fmaxTurnSpeed;
        float fMinAngle = fMaxAngle * 0.25f;

        currentRot.FromEulerAnglesZXY(aMovementAngle.z, aMovementAngle.x, aMovementAngle.y);
        currentDirection = GetForward(currentRot);
        currentDirection.Unitize();

        NiPoint3 kAwayDir = aspRequest->Start.Location.Location - aspRequest->Goal.Location.Location;
        kAwayDir.Unitize();

        pathPos = aspRequest->Start.Location.Location;
        NiPoint3 kToGoal = aspRequest->Goal.Location.Location - pathPos;
        float fDistance = kToGoal.UnitizeGetLength();

        unsigned int uiInitialSteps;
        if (fDistance <= fStep && NiACos(currentDirection * -kAwayDir) > fMaxAngle)
            uiInitialSteps = 2;
        else
            uiInitialSteps = abApplyInitialDir ? 1 : 0;

        unsigned int uiStep = 0;
        bool bContinue = true;
        bool bApproaching = false;
        unsigned int uiStuck = 0;
        while ((fDistance > fStep * 2.0f || uiStep < uiInitialSteps) && bContinue)
        {
            if (uiStep != 0 || uiInitialSteps == 0)
            {
                if (uiStep >= uiInitialSteps)
                    targetDir = kToGoal;
                else
                    targetDir = kAwayDir;
                float fHeading = MovementUtils::ComputeHeadingOffsetBetweenVectors(currentDirection, targetDir);
                float fPitch = MovementUtils::ComputePitchOffsetBetweenVectors(currentDirection, targetDir);
                const float fAbsHeading = fabsf(fHeading);
                const float fAbsPitch = fabsf(fPitch);
                if (fAbsHeading >= fAbsPitch)
                {
                    fHeading = NiClamp(fHeading, -fMaxAngle, fMaxAngle);
                    float fRemaining = fMaxAngle - fabsf(fHeading);
                    if (fRemaining < fMinAngle)
                        fRemaining = fMinAngle;
                    fPitch = NiClamp(fPitch, -fRemaining, fRemaining);
                }
                else
                {
                    fPitch = NiClamp(fPitch, -fMaxAngle, fMaxAngle);
                    float fRemaining = fMaxAngle - fabsf(fPitch);
                    if (fRemaining < fMinAngle)
                        fRemaining = fMinAngle;
                    fHeading = NiClamp(fHeading, -fRemaining, fRemaining);
                }
                NiMatrix3 rotZ;
                NiMatrix3 rot;
                NiMatrix3 rotX;
                rotZ.MakeZRotation(fHeading);
                // Q14: the pitch is negated as its own statement; MakeXRotation negates it again
                fPitch = -fPitch;
                rotX.MakeXRotation(fPitch);
                Multiply(rotZ, rotX, rot);
                Multiply(currentRot, rot, currentRot);
                currentDirection = GetForward(currentRot);
                currentDirection.Unitize();
            }

            NiPoint3 kLastPos = pathPos;
            fminHeight = -FLT_MAX;
            pathPos += currentDirection * fStep;
            bool bInSpace;
            {
                BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell(aspRequest->Start.Location.GetCell());
                BSTSmartPointer<BSPathingSpace, BSTSmartPointerIntrusiveRefCount> spSpace;
                spCell->GetSpace(spSpace);
                bInSpace = spSpace->GetFlightMaximumHeightAtPosition(pathPos, afRadius, fminHeight);
            }
            fminHeight += afRadius;
            bool bBelowMin = fminHeight > pathPos.z;
            if ((aspRequest->bUseHeightOffset && bInSpace) || bBelowMin)
            {
                pathPos.z = fminHeight;
                if (aspRequest->bUseHeightOffset && !bBelowMin)
                    pathPos.z += BSRandom::Float(aspRequest->fHeightOffsetMin, aspRequest->fHeightOffsetMax);
                currentDirection = pathPos - kLastPos;
                currentDirection.Unitize();
                // Q14: the pitch is negated where it is read, before the heading is computed
                float fPitchNow = -MovementUtils::ComputePitchFromVector(currentDirection);
                float fHeadingNow = MovementUtils::ComputeHeadingFromVector(currentDirection);
                currentRot.FromEulerAnglesZXY(fHeadingNow, fPitchNow, 0.0f);
            }
            arPositionsA.Add(pathPos);

            float fLastDistance = fDistance;
            kToGoal = aspRequest->Goal.Location.Location - pathPos;
            fDistance = kToGoal.UnitizeGetLength();
            if (uiStep >= uiInitialSteps)
            {
                if (fDistance < fLastDistance)
                    bApproaching = true;
                if (bApproaching && fDistance >= fLastDistance)
                    ++uiStuck;
            }
            if (uiStep <= uiInitialSteps)
                ++uiStep;
            if ((uiStep >= uiInitialSteps && kAwayDir * -kToGoal < 0.0f) || uiStuck >= 3)
            {
                ++uiRetries;
                bContinue = abRetryOnFailureC;
                if (bContinue)
                {
                    if (uiInitialSteps > 10)
                    {
                        bContinue = false;
                    }
                    else
                    {
                        arPositionsA.RemoveAll();
                        fspeed *= 0.75f;
                        if (fspeed < fStep)
                            fspeed = fStep;
                        fMaxAngle = fStep / fspeed * fmaxTurnSpeed;
                        fMinAngle = fMaxAngle * 0.25f;
                        float fStartPitch = aMovementAngle.x;
                        if (bFlightFavorXYCorrectionOnPathFailure_uValue_str == 1)
                            fStartPitch = 0.0f;
                        currentRot.FromEulerAnglesZXY(aMovementAngle.z, fStartPitch, aMovementAngle.y);
                        currentDirection = GetForward(currentRot);
                        currentDirection.Unitize();
                        pathPos = aspRequest->Start.Location.Location;
                        kToGoal = aspRequest->Goal.Location.Location - pathPos;
                        fDistance = kToGoal.UnitizeGetLength();
                        uiStep = 0;
                        ++uiInitialSteps;
                        uiStuck = 0;
                        bApproaching = false;
                    }
                }
            }
            if (arPositionsA.QSize() > 0x2000)
                bContinue = false;
        }

        if (fDistance < fStep && arPositionsA.QSize() > 1)
            --arPositionsA.size;
        SmoothPositions(aspRequest, arPositionsA);
    }
    return uiRetries;
}

inline void Rotate(const NiMatrix3& kRotation, const NiPoint3& kPoint, NiPoint3& kResult)
{
    kResult.x = kRotation.m_pEntry[0].v.x * kPoint.x + kRotation.m_pEntry[1].v.x * kPoint.y + kRotation.m_pEntry[2].v.x * kPoint.z;
    kResult.y = kRotation.m_pEntry[0].v.y * kPoint.x + kRotation.m_pEntry[1].v.y * kPoint.y + kRotation.m_pEntry[2].v.y * kPoint.z;
    kResult.z = kRotation.m_pEntry[0].v.z * kPoint.x + kRotation.m_pEntry[1].v.z * kPoint.y + kRotation.m_pEntry[2].v.z * kPoint.z;
}

// src: PC_PDB_2019 0x14079bb60
bool PathBuilderFlight::BuildFlightActionPath(const BSTSmartPointer<PathingRequestFlyAction, BSTSmartPointerIntrusiveRefCount>& aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution)
{
    bool bResult = false;
    bool bFound = false;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aspRequest->hRef, spref);
    if (spref)
    {
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aspRequest->hTarget, sptarget);

        unsigned int uiProcessLevel = 3;
        Actor* pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spref)) : 0;
        if (pActor && pActor->pCurrentProcess)
            uiProcessLevel = pActor->GetProcessLevel();

        PathingRequestFlyAction& rRequest = *aspRequest;
        float fRadius = rRequest.ActorAttributes.fRadius;
        rRequest.Goal.fNormalizedSpeedAtGoal = 1.0f;
        NiPoint3 destPos = rRequest.TargetLocation;
        if (sptarget)
        {
            destPos = sptarget->data.Location;
            Actor* pTargetActor = sptarget->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(sptarget)) : 0;
            if (pTargetActor)
            {
                NiNode* pNode = pTargetActor->GetNodeFromBodyPart(BGSBodyPartDefs::LIMB_HEAD);
                if (pNode)
                    destPos = pNode->WorldTranslate;
            }
        }

        bool bTargetReachable = true;
        if (!aspRequest->bDisableCollisionChecks)
        {
            float fheight = destPos.z;
            {
                BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell(aspRequest->GetStartLocation().GetCell());
                BSTSmartPointer<BSPathingSpace, BSTSmartPointerIntrusiveRefCount> spSpace;
                spCell->GetSpace(spSpace);
                spSpace->GetFlightMaximumHeightAtPosition(destPos, fRadius, fheight);
            }
            bTargetReachable = fheight - destPos.z < aspRequest->Goal.fGoalRadius;
        }

        if (bTargetReachable && uiProcessLevel <= 1)
        {
            TESIdleForm* pIdle = BSTSingletonSDMBase_pinstanceS_TESIdleManager->GetIdleToPlay(spref, sptarget, BGSDefaultObjectManager::GetDefaultObject(aspRequest->eActionType));
            if (pIdle && pIdle->GetChildCount() == 3)
            {
                ActionPathData* pActionPathData = 0;
                ActionInfo entryInfo;
                ActionInfo actionInfo;
                float fEntryLength = entryInfo.Translation.Length();
                float fActionLength = actionInfo.Translation.Length();

                NiPoint3 vec = destPos - aspRequest->Start.Location.Location;
                vec.z = 0.0f;
                vec.Unitize();
                float fHeading = MovementUtils::ComputeHeadingFromVector(vec);

                ScrapList<ActionPathData> actionPathDataList;

                NiMatrix3 rot;
                ActionPathData actionPathData;
                for (unsigned int i = 0; i < 6; ++i)
                {
                    rot.MakeZRotation((float)i * 0.16666667f * DEG_360_PathBuilderFlight + fHeading);
                    Rotate(rot, entryInfo.Translation, actionPathData.EntryDir);
                    actionPathData.EntryDir.Unitize();
                    Rotate(rot, actionInfo.Translation, actionPathData.ActionDir);
                    actionPathData.ActionDir.Unitize();
                    actionPathData.EntryPos = destPos - actionPathData.EntryDir * fEntryLength;
                    actionPathData.ActionEndPos = actionPathData.ActionDir * fActionLength + destPos;
                    NiPoint3 toStart = aspRequest->GetStartLocation().Location - actionPathData.EntryPos;
                    actionPathData.fEntryDist = toStart.XYLength();

                    if (actionPathDataList.empty())
                    {
                        actionPathDataList.insert(actionPathDataList.end(), actionPathData);
                    }
                    else
                    {
                        bool bSearching = true;
                        ScrapList<ActionPathData>::iterator it = actionPathDataList.begin();
                        while (it != actionPathDataList.end() && bSearching)
                        {
                            if (actionPathData.fEntryDist < (*it).fEntryDist)
                            {
                                actionPathDataList.insert(it, actionPathData);
                                bSearching = false;
                            }
                            else
                            {
                                ++it;
                            }
                        }
                    }
                }

                for (ScrapList<ActionPathData>::iterator it = actionPathDataList.begin(); it != actionPathDataList.end() && !bFound; ++it)
                {
                    ActionPathData& data = *it;
                    float fMinDist = fRadius * 2.0f;
                    if (data.fEntryDist > fMinDist)
                    {
                        bFound = aspRequest->bDisableCollisionChecks
                            || (ValidateVector(*aspRequest, data.EntryPos, destPos - data.EntryDir * fMinDist, fRadius)
                                && ValidateVector(*aspRequest, data.ActionDir * fMinDist + destPos, data.ActionEndPos, fRadius));
                        if (bFound)
                        {
                            pActionPathData = &data;
                            aspRequest->pFormEntry = 0;
                            aspRequest->pFormAction = 0;
                            aspRequest->pFormActionFailed = 0;
                            aspRequest->TargetLocation = destPos;
                            aspRequest->SetGoalLocation(BSPathingLocation(data.EntryPos, aspRequest->Start.Location.GetCell()));
                            aspRequest->SetGoalAngle(MovementUtils::ComputeHeadingFromVector(aspRequest->TargetLocation - data.EntryPos));
                            aspRequest->uiActionData = 0;
                        }
                    }
                }

                if (bFound)
                {
                    NiPoint3 movementAngle;
                    pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spref)) : 0;
                    if (pActor)
                        pActor->GetDirectionAngles(movementAngle, false);
                    else
                        movementAngle = spref->data.Angle;

                    aspSolution->AddCurrentNode(aspRequest->GetStartLocation());

                    NiPoint3 dir = pActionPathData->EntryDir;
                    dir.z = 0.0f;
                    dir.Unitize();
                    if (dir * vec < 0.0f)
                    {
                        NiPoint3 leadUpDest = aspRequest->Goal.Location.Location - dir * fRadius * 4.0f;
                        BSTSmartPointer<PathingRequestFlyAction, BSTSmartPointerIntrusiveRefCount> spLeadUpRequest(new PathingRequestFlyAction(*aspRequest));
                        spLeadUpRequest->SetGoalLocation(BSPathingLocation(leadUpDest, spLeadUpRequest->Start.Location.GetCell()));

                        BSScrapArray<NiPoint3> positionsA(32);
                        GetFlightPositions(spLeadUpRequest, positionsA, fRadius, movementAngle, true, true);
                        for (uint32_t i = 0; i < positionsA.QSize(); ++i)
                        {
                            aspSolution->AddCurrentNode(BSPathingLocation(positionsA[i], spLeadUpRequest->Start.Location.GetCell()));
                        }
                        aspSolution->AddCurrentNode(spLeadUpRequest->Goal.Location);

                        uint32_t uiCount = aspSolution->CurrentPathingNodes.QSize();
                        NiPoint3 leadDir = aspSolution->CurrentPathingNodes[uiCount - 1].Location.Location - aspSolution->CurrentPathingNodes[uiCount - 2].Location.Location;
                        leadDir.Unitize();
                        movementAngle = NiPoint3(-MovementUtils::ComputePitchFromVector(leadDir), 0.0f, MovementUtils::ComputeHeadingFromVector(leadDir));

                        spLeadUpRequest->SetStartLocation(spLeadUpRequest->Goal.Location);
                        spLeadUpRequest->SetGoalLocation(aspRequest->Goal.Location);
                        positionsA.Clear(true);
                        GetFlightPositions(spLeadUpRequest, positionsA, fRadius, movementAngle, true, true);
                        for (uint32_t i = 0; i < positionsA.QSize(); ++i)
                        {
                            aspSolution->AddCurrentNode(BSPathingLocation(positionsA[i], spLeadUpRequest->Start.Location.GetCell()));
                        }
                        aspSolution->AddCurrentNode(spLeadUpRequest->Goal.Location);
                    }
                    else
                    {
                        BSScrapArray<NiPoint3> positionsA(32);
                        GetFlightPositions(aspRequest, positionsA, fRadius, movementAngle, true, true);
                        for (uint32_t i = 0; i < positionsA.QSize(); ++i)
                        {
                            aspSolution->AddCurrentNode(BSPathingLocation(positionsA[i], aspRequest->Start.Location.GetCell()));
                        }
                        aspSolution->AddCurrentNode(aspRequest->Goal.Location);
                    }

                    PadSolution(aspRequest, aspSolution, fRadius);
                    aspSolution->VirtualPathingNodes.SetAllocSize(2);
                    aspSolution->VirtualPathingNodes.Add(aspRequest->Start.Location);
                    aspSolution->VirtualPathingNodes.Add(aspRequest->Goal.Location);
                    CalculateTangents(aspSolution);
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
