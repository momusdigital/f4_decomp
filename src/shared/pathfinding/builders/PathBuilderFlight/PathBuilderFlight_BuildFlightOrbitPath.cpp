#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "NiPointer.h"
#include "BSIntrusiveRefCounted.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTSmallArrayHeapAllocator_112.h"
#include "TESForm.h"
#include "OBJ_REFR.h"
#include "MemoryManager.h"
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

class BSPathingCell;

template<class T0> struct BSTSmartPointerIntrusiveRefCount
{
    static T0* Acquire(T0* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
        return apPtr;
    }
    static void Release(T0* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template<class T0, template<class> class T1> class BSTSmartPointer
{
public:
    BSTSmartPointer(T0* apPtr) : pPtr(apPtr) { T1<T0>::Acquire(pPtr); }
    BSTSmartPointer(const BSTSmartPointer& aspOther) : pPtr(aspOther.pPtr) { T1<T0>::Acquire(pPtr); }
    template<class U> BSTSmartPointer(const BSTSmartPointer<U, T1>& aspOther) : pPtr(aspOther.pPtr) { T1<T0>::Acquire(aspOther.pPtr); }
    ~BSTSmartPointer() { T1<T0>::Release(pPtr); }
    T0* operator->() const { return pPtr; }
    T0& operator*() const { return *pPtr; }

    T0* pPtr;
};

namespace Movement
{
    // src: PC_PDB_2019 (Movement::MaxSpeeds, 0x70 bytes)
    struct MaxSpeeds
    {
        // Q14: every speed starts at zero
        MaxSpeeds()
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    Speeds[i][j] = 0.0f;
        }

        float Speeds[7][4];
    };
}

// bspathfinding/imovementstate.h (the shared header's slots carry no signatures yet)
struct IMovementState
{
    virtual ~IMovementState();                                                    // +0x0
    virtual unsigned int DoGetNumericID() const = 0;                              // +0x8
    virtual void DoGetPathingLocation(void* apLocation) const = 0;                // +0x10
    virtual void DoGetLocation(NiPoint3& arLocation) const = 0;                   // +0x18
    virtual void DoGetEulerAngles(NiPoint3& arAngles) const = 0;                  // +0x20
    virtual float DoGetMovementSpeed() const = 0;                                 // +0x28
    virtual float DoGetAnimationSpeed() const = 0;                                // +0x30
    virtual float DoGetCurrentSpeed() const = 0;                                  // +0x38
    virtual void DoGetRotationSpeed(NiPoint3& arSpeed) const = 0;                 // +0x40
    virtual void DoGetMovementRotation(NiPoint3& arRotation) const = 0;           // +0x48
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arMaxSpeeds) const = 0;   // +0x50

    // Q14: the public wrapper of the virtual
    bool GetCurrentMaxSpeeds(Movement::MaxSpeeds& arMaxSpeeds) const { return DoGetCurrentMaxSpeeds(arMaxSpeeds); }

    float GetMaxSpeed() const;
    float DenormalizeSpeed(float afSpeed) const;
    void GetMaxRotationSpeed(const Movement::MaxSpeeds& arMaxSpeeds, NiPoint3& arRotationSpeed) const;
    void GetDirectionAngles(NiPoint3& arAngles, bool abHeadingOnly) const;
};


// src: PC_PDB_2019 TESObjectREFR (size 0x110; the shared header's other bases are left out)
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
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
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    ExtraDataList* spExtraList;   // 0x100
    uint64_t unk108;
};


// src: PC_PDB_2019 PROCESS_TYPE
enum PROCESS_TYPE { PROCESS_TYPE_NONE = -1, PROCESS_TYPE_HIGH = 0, PROCESS_TYPE_MIDDLE_HIGH = 1, PROCESS_TYPE_MIDDLE_LOW = 2, PROCESS_TYPE_LOW = 3 };

// src: PC_PDB_2019 Actor (IMovementState at 0x128 through ActorState)
class Actor : public TESObjectREFR, public MagicTarget, public IMovementState
{
public:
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
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t pSinksA_pBuffer;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t pPendingUnregistersA_pBuffer;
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
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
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

// Q14: private stand-ins for the pathing space and cell interfaces (slots at the offsets the calls use)
class BSPathingSpace
{
public:
    virtual void GetType();
    virtual void IsEqual();
    virtual bool GetMinHeight(const NiPoint3& arPosition, float afRadius, float& arfMinHeight) const;   // +0x10
    virtual ~BSPathingSpace();   // +0x18

    // Q14: releases one reference
    long DecRef() { return _InterlockedExchangeAdd(&lRefCount, -1) - 1; }

    long lRefCount;   // 0x8
};

struct BSPathingSpacePtr
{
    BSPathingSpacePtr() : pPtr(0) {}
    ~BSPathingSpacePtr()
    {
        BSPathingSpace* pSpace = pPtr;
        if (pSpace)
        {
            if (pSpace->DecRef() == 0)
                delete pSpace;
        }
    }
    BSPathingSpace* pPtr;
};

class BSPathingCell : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingCell();
    virtual void GetType();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual void IsEqual();
    virtual void GetSpace(BSPathingSpacePtr& arspSpace) const;   // +0x30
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
class BSPathingNode : public BSVirtualPathingNode
{
public:
    NiPoint3 Tangent;   // 0x38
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
    bool SetAllocSize(uint32_t auiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), QAllocSize(), auiAllocSize, sizeof(T0));
    }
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
    uint32_t Add(const T0& arItem)
    {
        uint32_t uiIndex = BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), QAllocSize(), sizeof(T0));
        if (uiIndex != 0xffffffff)
            new (&(*this)[uiIndex]) T0(arItem);
        return uiIndex;
    }
    // Q14: the moving add places the item without testing the index
    uint32_t Add(T0&& arItem)
    {
        uint32_t uiIndex = BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), QAllocSize(), sizeof(T0));
        new (&(*this)[uiIndex]) T0(static_cast<T0&&>(arItem));
        return uiIndex;
    }
    uint32_t QSize() const { return size; }
    T0& operator[](uint32_t auiIndex) { return static_cast<T0*>(QBuffer())[auiIndex]; }
};

template<class T0> class BSScrapArray : public BSTArray<T0, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserveSize) { this->InitialReserve(auiReserveSize); }
    // Q14: reserve with the count set first (the listing stores the count before the reserve call for these arrays)
    BSScrapArray(uint32_t auiReserveSize, uint32_t auiSize) { this->size = auiSize; this->InitialReserve(auiReserveSize); }
};

// src: PC_PDB_2019 BSPathingSolution
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;

    // Q14: a detailed node at the location, with no tangent yet
    void AddCurrentNode(const BSPathingLocation& arLocation) { CurrentPathingNodes.Add(arLocation, NiPoint3::ZERO); }
    // Q14: a virtual node at the location
    void AddVirtualNode(const BSPathingLocation& arLocation) { VirtualPathingNodes.Add(arLocation); }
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
    virtual float GetSpeed() const;   // +0x8
};

// src: PC_PDB_2019 BSPathingRequest
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    // Q14: the goal takes the new location and keeps its own client data
    void SetGoalLocation(const BSPathingLocation& arLocation)
    {
        Goal.SetLocation(arLocation);
    }

    // Q14: the start takes the new location and keeps its own client data
    void SetStartLocation(const BSPathingLocation& arLocation)
    {
        Start.SetLocation(arLocation);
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
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    const BGSAction* pAction;
    unsigned int uiActionData;
    float fHeightOffsetMin;
    float fHeightOffsetMax;
    bool bUseHeightOffset;
};

// src: PC_PDB_2019 PathingRequestFlyOrbit
class PathingRequestFlyOrbit : public PathingRequestFly
{
public:
    PathingRequestFlyOrbit(const PathingRequestFlyOrbit& arOther);
    void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    float fMinOrbitRadius;   // 0x160
    int iOrbitDirection;   // 0x164
};

namespace MovementUtils
{
    float ComputeHeadingOffsetBetweenVectors(const NiPoint3& arFrom, const NiPoint3& arTo);
    float ComputeHeadingFromVector(const NiPoint3& arVector);
    float ComputePitchFromVector(const NiPoint3& arVector);
}

extern const float TWOPI_PathBuilderFlight;   // TWOPI_PathBuilderFlight
extern const float DEG_TO_RAD_PathBuilderFlight;   // one degree in radians
// Q14: unit-local constants with dynamic initializers (the game's start-up code computes them into zero-initialized data)
static const float DEG_1_PathBuilderFlight = DEG_TO_RAD_PathBuilderFlight;            // DEG_1
static const float DEG_360_PathBuilderFlight = DEG_1_PathBuilderFlight * 360.0f;   // DEG_360
extern const NiPoint3 WorldForwardS_PathBuilderFlight;   // WorldForwardS

namespace PathBuilderFlight
{
    bool ValidateFlightPathLocation(const PathingRequestFly& arRequest, NiPoint3& arLocation, float afRadius);
    // GetFlightPositions; the shared map spells its two flags in a form the compiler does not produce, so it is bound by address
    unsigned int GetFlightPositions(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA, float afRadius, const NiPoint3& aMovementAngle, bool abApplyInitialDir, bool abRetryOnFailure);
    void PadSolution(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution, float afRadius);
    void CalculateTangents(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution);
    bool BuildFlightOrbitPath(const BSTSmartPointer<PathingRequestFlyOrbit, BSTSmartPointerIntrusiveRefCount>& aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution);

    void GetMaxSpeeds(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, float& afSpeed, float& afMaxTurnSpeed);
    void SmoothPositions(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA);

    // Q14: the next orbit location in the orbit's direction (2: backwards)
    inline uint32_t NextOrbitIndex(uint32_t auiIndex, int aiDirection, uint32_t auiCount)
    {
        if (aiDirection == 2)
        {
            if (auiIndex == 0)
                auiIndex = auiCount - 1;
            else
                --auiIndex;
        }
        else
        {
            auiIndex = (auiIndex + 1) % auiCount;
        }
        return auiIndex;
    }
}

// Q14: aligned stand-in for the engine's point type: the kit NiPoint3A declares no 16-byte alignment, the listing moves these
// temporaries with aligned 16-byte moves
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
    AlignedPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    AlignedPoint3A(const __m128& kV) : NiPoint3A(kV) {}
    AlignedPoint3A() {}
    // Q14: scaled through a named result, the listing keeps its 16-byte store
    AlignedPoint3A operator*(float fScalar) const
    {
        AlignedPoint3A kResult;
        *&kResult = _mm_mul_ps(*this, _mm_set1_ps(fScalar));
        return kResult;
    }
};

// Q14: takes the three rows of a DirectXMath matrix; the kept copies of the rotation makers load the constant row before the others
inline void SetRows(NiMatrix3& arMatrix, const DirectX::XMMATRIX& arRows)
{
    _mm_store_ps(arMatrix.m_pEntry[0].m_pt, arRows.r[0]);
    _mm_store_ps(arMatrix.m_pEntry[1].m_pt, arRows.r[1]);
    _mm_store_ps(arMatrix.m_pEntry[2].m_pt, arRows.r[2]);
}

// @f4-second-body 0x140187f70
void NiMatrix3::MakeZRotation(float fAngle)
{
    SetRows(*this, DirectX::XMMatrixRotationZ(-fAngle));
}

// Q14: the matrix times point product of NiMatrix3 written into the aligned point type, without a NiPoint3 in between
inline AlignedPoint3A RotatePoint(const NiMatrix3& arRotation, const NiPoint3& arPoint)
{
    AlignedPoint3A kResult;
    kResult.x = arRotation.m_pEntry[0].v.x * arPoint.x + arRotation.m_pEntry[1].v.x * arPoint.y + arRotation.m_pEntry[2].v.x * arPoint.z;
    kResult.y = arRotation.m_pEntry[0].v.y * arPoint.x + arRotation.m_pEntry[1].v.y * arPoint.y + arRotation.m_pEntry[2].v.y * arPoint.z;
    kResult.z = arRotation.m_pEntry[0].v.z * arPoint.x + arRotation.m_pEntry[1].v.z * arPoint.y + arRotation.m_pEntry[2].v.z * arPoint.z;
    return kResult;
}

namespace MovementUtils { float ComputePitchOffsetBetweenVectors(const NiPoint3& arFrom, const NiPoint3& arTo); }
namespace BSRandom { float Float(float afMin, float afMax); }
static const float DEG_90_PathBuilderFlight = DEG_1_PathBuilderFlight * 90.0f;   // DEG_90
static const float fFlightPathDefaultTurnSpeed = DEG_90_PathBuilderFlight;   // fFlightPathDefaultTurnSpeed
extern unsigned char bFlightFavorXYCorrectionOnPathFailure_uValue_str;
// Q14: small helpers of the callee bodies below
inline float ClampValue(float fValue, float fLow, float fHigh) { if (fValue > fHigh) return fHigh; if (fValue < fLow) return fLow; return fValue; }
inline float ClampedACos(float fValue) { if (-1.0f < fValue) { if (fValue < 1.0f) return acosf(fValue); return 0.0f; } return 3.1415927f; }

// src: PC_PDB_2019 0x14079db70
bool PathBuilderFlight::BuildFlightOrbitPath(const BSTSmartPointer<PathingRequestFlyOrbit, BSTSmartPointerIntrusiveRefCount>& aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution)
{
    bool bResult = false;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aspRequest->hTarget, spref);
    if (spref)
    {

    float fSpeed = 0.0f;
    float fMaxTurnSpeed = 0.0f;
    GetMaxSpeeds(aspRequest, fSpeed, fMaxTurnSpeed);

    unsigned int uiProcessLevel = 3;
    Actor* pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spref)) : 0;
    if (pActor && pActor->pCurrentProcess)
        uiProcessLevel = pActor->GetProcessLevel();

    NiPoint3 movementAngle;
    pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spref)) : 0;
    if (pActor)
        pActor->GetDirectionAngles(movementAngle, false);
    else
        movementAngle = spref->data.Angle;

    // Q14: the request named once for the orbit set-up
    PathingRequestFlyOrbit& rRequest = *aspRequest;
    float fRadius = rRequest.ActorAttributes.fRadius;
    rRequest.Goal.fNormalizedSpeedAtGoal = 1.0f;
    NiPoint3 orbitCenter = rRequest.Goal.Location.Location;
    NiPoint3 vecToOrbitCenterXY = orbitCenter - rRequest.Start.Location.Location;
    vecToOrbitCenterXY.z = 0.0f;
    if (vecToOrbitCenterXY.UnitizeGetLength() < 0.1f)
        vecToOrbitCenterXY = WorldForwardS_PathBuilderFlight;

    float fOrbitRadius = fMaxTurnSpeed > 0.0f ? TWOPI_PathBuilderFlight / fMaxTurnSpeed : 0.0f;
    fOrbitRadius = fOrbitRadius * fSpeed / TWOPI_PathBuilderFlight * 1.25f;
    if (rRequest.fMinOrbitRadius >= fOrbitRadius)
        fOrbitRadius = rRequest.fMinOrbitRadius;
    rRequest.OrbitCenter = orbitCenter;
    rRequest.fOrbitRadius = fOrbitRadius;

    BSScrapArray<NiPoint3> orbitLocationsA(8, 0);
    BSScrapArray<float> orbitLocationAnglesA(8, 0);
    BSScrapArray<float> orbitLocationDistancesA(8, 0);

    NiMatrix3 rot;
    NiPoint3 orbitPos;
    float fAverageZ = 0.0f;
    for (uint32_t i = 0; i < 8; ++i)
    {
        rot.MakeZRotation((float)i * 0.125f * DEG_360_PathBuilderFlight);
        // Q14: aligned stand-in type for the temporaries (see AlignedPoint3A)
        // Q14: the scaled offset assigned to a named point
        AlignedPoint3A kOffset;
        kOffset = RotatePoint(rot, vecToOrbitCenterXY) * fOrbitRadius;
        orbitPos = orbitCenter + kOffset;
        ValidateFlightPathLocation(*aspRequest, orbitPos, fRadius);
        fAverageZ += orbitPos.z;
        orbitLocationsA.Add(orbitPos);

        NiPoint3 vecToLocation = orbitPos - aspRequest->Start.Location.Location;
        orbitLocationAnglesA.Add(MovementUtils::ComputeHeadingOffsetBetweenVectors(vecToOrbitCenterXY, vecToLocation));
        orbitLocationDistancesA.Add(sqrtf(vecToLocation.SqrXYLength()));
    }

    fAverageZ *= 0.125f;
    float fMinDistance = fRadius * 3.0f;
    uint32_t uiBestIndex = 0;
    for (uint32_t i = 0; i < orbitLocationsA.QSize(); ++i)
    {
        if (fAverageZ > orbitLocationsA[i].z)
            orbitLocationsA[i].z = fAverageZ;
        if (orbitLocationDistancesA[i] > fMinDistance)
            uiBestIndex = i;
    }

    // Q14: the orbit location count read once for both searches
    uint32_t uiCount = orbitLocationsA.QSize();
    // Q14: the request's direction read where each test uses it
    if (aspRequest->iOrbitDirection == 0)
    {
        NiPoint3 vecFromCenter = aspRequest->Start.Location.Location - orbitCenter;
        if (vecFromCenter.XYLength() <= fRadius * 2.0f + fOrbitRadius)
        {
            for (uint32_t i = 0; i < uiCount; ++i)
            {
                if (fabsf(orbitLocationAnglesA[i]) < fabsf(orbitLocationAnglesA[uiBestIndex]) && orbitLocationDistancesA[i] > fMinDistance)
                    uiBestIndex = i;
            }
        }
        else
        {
            for (uint32_t i = 0; i < uiCount; ++i)
            {
                if (orbitLocationDistancesA[i] < orbitLocationDistancesA[uiBestIndex] && orbitLocationDistancesA[i] > fMinDistance)
                    uiBestIndex = i;
            }
        }
    }
    else
    {
        uiBestIndex = (uint32_t)((aspRequest->iOrbitDirection == 1 ? 0.75f : 0.25f) * 8.0f);
    }
    int iDirection = aspRequest->iOrbitDirection;
    if (iDirection == 0)
        iDirection = orbitLocationAnglesA[uiBestIndex] < 0.0f ? 2 : 1;

    uint32_t uiStartIndex = uiBestIndex;
    switch (uiProcessLevel)
    {
    case 0:
    case 1:
        {
            BSScrapArray<NiPoint3> nodePositionsA(32);
            bool bLastTry = aspRequest->iOrbitDirection == 0;
            bool bFailed;
            do
            {
                BSTSmartPointer<PathingRequestFlyOrbit, BSTSmartPointerIntrusiveRefCount> spRequestCopy(new PathingRequestFlyOrbit(*aspRequest));
                nodePositionsA.Clear(false);
                uint32_t uiIndex = uiStartIndex;
                do
                {
                    spRequestCopy->SetGoalLocation(BSPathingLocation(orbitLocationsA[uiIndex], spRequestCopy->Start.Location.GetCell()));
                    BSScrapArray<NiPoint3> flightPositionsA(32);
                    bFailed = GetFlightPositions(spRequestCopy, flightPositionsA, fRadius, movementAngle, uiIndex == uiStartIndex, bLastTry) && !bLastTry;
                    if (!bFailed)
                    {
                        for (uint32_t j = 0; j < flightPositionsA.QSize(); ++j)
                            nodePositionsA.Add(flightPositionsA[j]);
                        nodePositionsA.Add(spRequestCopy->Goal.Location.Location);

                        NiPoint3 direction;
                        if (nodePositionsA.QSize() < 2)
                            direction = nodePositionsA[0] - spRequestCopy->Start.Location.Location;
                        else
                            direction = nodePositionsA[nodePositionsA.QSize() - 1] - nodePositionsA[nodePositionsA.QSize() - 2];
                        float fHeading = MovementUtils::ComputeHeadingFromVector(direction);
                        float fPitch = MovementUtils::ComputePitchFromVector(direction);
                        movementAngle.y = 0.0f;
                        movementAngle.z = fHeading;
                        movementAngle.x = -fPitch;

                        spRequestCopy->SetStartLocation(spRequestCopy->Goal.Location);
                        uiIndex = NextOrbitIndex(uiIndex, iDirection, orbitLocationsA.QSize());
                    }
                } while (!bFailed && uiIndex != uiStartIndex);

                if (bFailed)
                {
                    uiStartIndex = NextOrbitIndex(uiStartIndex, iDirection, orbitLocationsA.QSize());
                    bLastTry = uiStartIndex == uiBestIndex;
                }
            } while (bFailed);

            aspRequest->SetGoalLocation(BSPathingLocation(nodePositionsA[nodePositionsA.QSize() - 1], aspRequest->Start.Location.GetCell()));
            aspSolution->CurrentPathingNodes.SetAllocSize(nodePositionsA.QSize() + 2);
            aspSolution->CurrentPathingNodes.Add(BSPathingLocation(aspRequest->Start.Location), NiPoint3::ZERO);
            for (uint32_t i = 0; i < nodePositionsA.QSize(); ++i)
            {
                aspSolution->AddCurrentNode(BSPathingLocation(nodePositionsA[i], aspRequest->Start.Location.GetCell()));
            }
            PadSolution(aspRequest, aspSolution, fRadius);
            CalculateTangents(aspSolution);
        }
        break;
    }

    aspSolution->VirtualPathingNodes.SetAllocSize(orbitLocationsA.QSize() + 1);
    aspSolution->VirtualPathingNodes.Add(BSPathingLocation(aspRequest->Start.Location));
    uint32_t uiIndex = uiStartIndex;
    do
    {
        aspSolution->AddVirtualNode(BSPathingLocation(orbitLocationsA[uiIndex], aspRequest->Start.Location.GetCell()));
    } while ((uiIndex = NextOrbitIndex(uiIndex, iDirection, orbitLocationsA.QSize())) != uiStartIndex);

    bResult = true;
    }
    return bResult;
}

// Q14: stand-in body of the same-unit callee, not verified at its own address; the caller needs to see that the request pointer is only read
unsigned int PathBuilderFlight::GetFlightPositions(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA, float afRadius, const NiPoint3& aMovementAngle, bool abApplyInitialDir, bool abRetryOnFailure)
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
        float fMaxAngle = fStep / fspeed * fmaxTurnSpeed;
        float fMinAngle = fMaxAngle * 0.25f;

        currentRot.FromEulerAnglesZXY(aMovementAngle.z, aMovementAngle.x, aMovementAngle.y);
        currentDirection = NiPoint3(currentRot.m_pEntry[1].v.x, currentRot.m_pEntry[1].v.y, currentRot.m_pEntry[1].v.z);
        currentDirection.Unitize();

        NiPoint3 kAwayDir = aspRequest->Start.Location.Location - aspRequest->Goal.Location.Location;
        kAwayDir.Unitize();

        pathPos = aspRequest->Start.Location.Location;
        NiPoint3 kToGoal = aspRequest->Goal.Location.Location - pathPos;
        float fDistance = kToGoal.UnitizeGetLength();

        unsigned int uiInitialSteps;
        if (fDistance <= fStep && ClampedACos(currentDirection * -kAwayDir) > fMaxAngle)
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
                if (fabsf(fHeading) >= fabsf(fPitch))
                {
                    fHeading = ClampValue(fHeading, -fMaxAngle, fMaxAngle);
                    float fRemaining = fMaxAngle - fabsf(fHeading);
                    if (fRemaining < fMinAngle)
                        fRemaining = fMinAngle;
                    fPitch = ClampValue(fPitch, -fRemaining, fRemaining);
                }
                else
                {
                    fPitch = ClampValue(fPitch, -fMaxAngle, fMaxAngle);
                    float fRemaining = fMaxAngle - fabsf(fPitch);
                    if (fRemaining < fMinAngle)
                        fRemaining = fMinAngle;
                    fHeading = ClampValue(fHeading, -fRemaining, fRemaining);
                }
                NiMatrix3 rotZ;
                NiMatrix3 rot;
                NiMatrix3 rotX;
                rotZ.MakeZRotation(fHeading);
                // Q14: the pitch is negated as its own statement: passed as -fPitch the two negations fold away, the listing keeps both
                fPitch = -fPitch;
                rotX.MakeXRotation(fPitch);
                rot = rotZ * rotX;
                currentRot = currentRot * rot;
                currentDirection = NiPoint3(currentRot.m_pEntry[1].v.x, currentRot.m_pEntry[1].v.y, currentRot.m_pEntry[1].v.z);
                currentDirection.Unitize();
            }

            NiPoint3 kLastPos = pathPos;
            fminHeight = -3.402823466e+38F;
            pathPos += currentDirection * fStep;
            bool bInSpace;
            {
                BSPathingSpacePtr spSpace;
                aspRequest->Start.Location.GetCell()->GetSpace(spSpace);
                bInSpace = spSpace.pPtr->GetMinHeight(pathPos, afRadius, fminHeight);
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
                // Q14: the pitch is negated where it is read (the listing negates it before the heading call)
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
                bContinue = abRetryOnFailure;
                if (bContinue)
                {
                    if (uiInitialSteps > 10)
                    {
                        bContinue = false;
                    }
                    else
                    {
                        arPositionsA.Clear(true);
                        fspeed *= 0.75f;
                        if (fspeed < fStep)
                            fspeed = fStep;
                        fMaxAngle = fStep / fspeed * fmaxTurnSpeed;
                        fMinAngle = fMaxAngle * 0.25f;
                        float fStartPitch = aMovementAngle.x;
                        if (bFlightFavorXYCorrectionOnPathFailure_uValue_str == 1)
                            fStartPitch = 0.0f;
                        currentRot.FromEulerAnglesZXY(aMovementAngle.z, fStartPitch, aMovementAngle.y);
                        currentDirection = NiPoint3(currentRot.m_pEntry[1].v.x, currentRot.m_pEntry[1].v.y, currentRot.m_pEntry[1].v.z);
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

// @f4-second-body 0x1407a10c0
bool PathBuilderFlight::ValidateFlightPathLocation(const PathingRequestFly& arRequest, NiPoint3& arLocation, float afRadius)
{
    float fMinHeight = -3.402823466e+38F;
    {
        BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell(arRequest.Start.Location.GetCell());
        BSPathingSpacePtr spSpace;
        spCell->GetSpace(spSpace);
        spSpace.pPtr->GetMinHeight(arLocation, afRadius, fMinHeight);
    }
    fMinHeight += afRadius;
    if (fMinHeight > arLocation.z)
    {
        arLocation.z = fMinHeight;
        return true;
    }
    else
        return false;
}

// @f4-second-body 0x1407a13b0
void PathBuilderFlight::SmoothPositions(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA)
{
    if (arPositionsA.QSize() > 2)
    {
        NiPoint3 goalPos = aspRequest->Goal.Location.Location;
        if (goalPos.z < aspRequest->Start.Location.Location.z)
        {
            for (uint32_t i = arPositionsA.QSize() - 1; i > 0; --i)
            {
                NiPoint3 pos = arPositionsA[i];
                const NiPoint3& rNext = i == arPositionsA.QSize() - 1 ? goalPos : arPositionsA[i + 1];
                if (rNext.z > pos.z)
                {
                    pos.z = (rNext.z + arPositionsA[i - 1].z) * 0.5f;
                    arPositionsA[i] = pos;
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
        BSPathingNode* pNodes = static_cast<BSPathingNode*>(rNodes.QBuffer());
        uint32_t uiCount = rNodes.QSize();
        NiPoint3 lastPos = pNodes[uiCount - 1].Location.Location;
        NiPoint3 direction = lastPos - pNodes[uiCount - 2].Location.Location;
        direction.Unitize();
        NiPoint3 padPos = lastPos + direction * afRadius * 2.0f;
        ValidateFlightPathLocation(*aspRequest, padPos, afRadius);
        aspSolution->AddCurrentNode(BSPathingLocation(padPos, aspRequest->Start.Location.GetCell()));
    }
}

// @f4-second-body 0x1407a1670
void PathBuilderFlight::CalculateTangents(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution)
{
    uint32_t uiCount = aspSolution->CurrentPathingNodes.QSize();
    if (uiCount >= 2)
    {
        for (uint32_t i = 0; i < uiCount; ++i)
        {
            BSPathingNode& rNode = aspSolution->CurrentPathingNodes[i];
            if (rNode.Tangent == NiPoint3::ZERO)
            {
                uint32_t uiPrevious = i == 0 ? 0 : i - 1;
                uint32_t uiNext = i == uiCount - 1 ? uiCount - 1 : i + 1;
                rNode.Tangent = aspSolution->CurrentPathingNodes[uiNext].Location.Location - aspSolution->CurrentPathingNodes[uiPrevious].Location.Location;
            }
        }
    }
}

// @f4-second-body 0x1407a1a70
void PathBuilderFlight::GetMaxSpeeds(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, float& afSpeed, float& afMaxTurnSpeed)
{
    afSpeed = 0.0f;
    afMaxTurnSpeed = 0.0f;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aspRequest->hTarget, spref);
    if (spref)
    {
        Actor* pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spref)) : 0;
        float fSpeed;
        if (aspRequest->pParameters)
            fSpeed = pActor->DenormalizeSpeed(aspRequest->pParameters->GetSpeed());
        else
            fSpeed = pActor->GetMaxSpeed();
        Movement::MaxSpeeds maxSpeeds;
        afSpeed = fSpeed;
        pActor->GetCurrentMaxSpeeds(maxSpeeds);
        NiPoint3 rotationSpeed;
        pActor->GetMaxRotationSpeed(maxSpeeds, rotationSpeed);
        afMaxTurnSpeed = rotationSpeed.z;
    }
}

