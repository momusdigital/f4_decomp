#define NDEBUG
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include <float.h>
#include <intrin.h>
#include <math.h>
#include <new>
#include <xmmintrin.h>
#include <DirectXMath.h>
using namespace DirectX;

class PathingRequestFly;
class BSPathingCell;
class BSPathingSpace;

template<class T0> struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T0* pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    static void Release(T0* pPtr)
    {
        if (pPtr && _InterlockedDecrement(reinterpret_cast<long*>(&pPtr->uiRefCount)) == 0)
            delete pPtr;
    }
};

template<class T0, template<class> class T1> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& spPointer) : pPtr(spPointer.pPtr) { T1<T0>::Acquire(pPtr); }
    ~BSTSmartPointer() { T1<T0>::Release(pPtr); }
    T0* operator->() const { return pPtr; }

    T0* pPtr;
};

class BSPathingSpace
{
public:
    virtual void GetType();
    virtual void IsEqual();
    virtual bool GetMinHeight(const NiPoint3& kPosition, float fRadius, float& fMinHeight) const;
    virtual ~BSPathingSpace();

    unsigned int uiRefCount;
};

class BSPathingCell
{
public:
    virtual ~BSPathingCell();
    virtual unsigned int GetType() const;
    virtual void Write(void* pStream) const;
    virtual void Read(void* pStream);
    virtual void FixupNumericID(void* pVisitor);
    virtual bool IsEqual(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& spCell) const;
    virtual void GetSpace(BSTSmartPointer<BSPathingSpace, BSTSmartPointerIntrusiveRefCount>& spSpace) const;

    unsigned int uiRefCount;
};

class BSNavmeshInfo;

class BSPathingLocation
{
public:
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class PathingRequestFly
{
public:
    uint64_t f00;
    uint64_t f08;
    BSPathingLocation StartLocation;   // 10
    uint64_t f40;
    uint64_t f48;
    uint64_t f50;
    NiPoint3 GoalPoint;                // 58
    uint32_t f64;
    uint64_t Goal_Location_pNavMesh;
    uint64_t Goal_Location_pNavMeshes;
    uint64_t Goal_Location_spCell_pPtr;
    uint64_t f80;
    uint64_t f88;
    uint64_t f90;
    uint64_t Restrictions_spAvoidNodeArray_m_pObject;
    uint64_t fA0;
    uint64_t fA8;
    uint64_t fB0;
    uint64_t fB8;
    float fActorRadius;                // c0
    uint32_t ActorAttributes_fHeight;
    uint64_t fC8;
    uint64_t ActorAttributes_spLockData_pPtr;
    uint64_t fD8;
    uint64_t fE0;
    uint64_t fE8;
    uint64_t fF0;
    uint64_t fF8;
    uint64_t spDefaultParameters_pPtr;
    uint64_t f108;
    uint64_t f110;
    uint64_t f118;
    uint64_t OptionalStartArray_pBuffer;
    uint64_t f128;
    uint64_t f130;
    uint64_t f138;
    uint64_t f140;
    uint64_t pIdle;
    uint32_t fIdleTargetSpeed;
    float fHeightOffsetMin;            // 154
    float fHeightOffsetMax;            // 158
    bool bUseHeightOffset;             // 15c

    const BSPathingLocation& GetStartLocation() const { return StartLocation; }
    const NiPoint3& GetGoalPoint() const { return GoalPoint; }
    float GetActorRadius() const { return fActorRadius; }
    bool GetUseHeightOffset() const { return bUseHeightOffset; }
    float GetHeightOffsetMin() const { return fHeightOffsetMin; }
    float GetHeightOffsetMax() const { return fHeightOffsetMax; }
};

template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    unsigned int Add(const T& kItem)
    {
        unsigned int uiIndex = BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), this->capacity, sizeof(T));
        if (uiIndex != unsigned int(-1))
            new (&static_cast<T*>(this->data)[uiIndex]) T(kItem);
        return uiIndex;
    }
    unsigned int QSize() const { return this->size; }
    void RemoveAll()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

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
    // Q14: the negated angle and the rotation are named first, then assigned
    const float fNegated = -fAngle;
    DirectX::XMMATRIX kRotation;
    kRotation = DirectX::XMMatrixRotationZ(fNegated);
    StoreEntry(m_pEntry[0], kRotation.r[0]);
    StoreEntry(m_pEntry[1], kRotation.r[1]);
    StoreEntry(m_pEntry[2], DirectX::g_XMIdentityR2.v);
}

inline void NiMatrix3::MakeXRotation(float fAngle)
{
    // Q14: the negated angle and the rotation are named first, then assigned
    const float fNegated = -fAngle;
    DirectX::XMMATRIX kRotation;
    kRotation = DirectX::XMMatrixRotationX(fNegated);
    StoreEntry(m_pEntry[0], DirectX::g_XMIdentityR0.v);
    StoreEntry(m_pEntry[1], kRotation.r[1]);
    StoreEntry(m_pEntry[2], kRotation.r[2]);
}

inline XMVECTOR TransformRow(FXMVECTOR kVector, FXMVECTOR kRow0, FXMVECTOR kRow1, GXMVECTOR kRow2)
{
    // Q14: the X and Y splats are held together in one aggregate; the products and their sum are named
    struct { XMVECTOR x, y; } kSplat;
    kSplat.x = XMVectorSplatX(kVector);
    kSplat.y = XMVectorSplatY(kVector);
    const XMVECTOR kX = kSplat.x * kRow0;
    const XMVECTOR kY = kSplat.y * kRow1;
    const XMVECTOR kZ = XMVectorSplatZ(kVector) * kRow2;
    const XMVECTOR kResult = kY + kX + kZ;
    return kResult;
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

namespace MovementUtils
{
    float ComputeHeadingOffsetBetweenVectors(const NiPoint3& kFrom, const NiPoint3& kTo);
    float ComputePitchOffsetBetweenVectors(const NiPoint3& kFrom, const NiPoint3& kTo);
    float ComputePitchFromVector(const NiPoint3& kVector);
    float ComputeHeadingFromVector(const NiPoint3& kVector);
}

namespace BSRandom
{
    float Float(float fMin, float fMax);
}

extern float fFlightPathDefaultTurnSpeed;             // fFlightPathDefaultTurnSpeed
extern unsigned char bFlightFavorXYCorrectionOnPathFailure_uValue_str;

namespace PathBuilderFlight
{
    void GetMaxSpeeds(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, float& afSpeed, float& afMaxTurnSpeed);
    void SmoothPositions(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA);
    unsigned int GetFlightPositions(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA, float afRadius, const NiPoint3& aMovementAngle, bool abApplyInitialDir, bool abRetryOnFailureC);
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

// src: PC_PDB_2019 0x1407a0160
unsigned int PathBuilderFlight::GetFlightPositions(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA, float afRadius, const NiPoint3& aMovementAngle, bool abApplyInitialDir, bool abRetryOnFailureC)
{
    unsigned int uiRetries = 0;
    if ((aspRequest->GetGoalPoint() - aspRequest->GetStartLocation().Location).Length() >= 0.1f)
    {
        float fStep = afRadius * 2.0f;
        if (!(fStep > 0.0f))
            fStep = aspRequest->GetActorRadius();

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
        currentDirection = GetForward(currentRot);
        currentDirection.Unitize();

        NiPoint3 kAwayDir = aspRequest->GetStartLocation().Location - aspRequest->GetGoalPoint();
        kAwayDir.Unitize();

        pathPos = aspRequest->GetStartLocation().Location;
        NiPoint3 kToGoal = aspRequest->GetGoalPoint() - pathPos;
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
                if (fabsf(fHeading) >= fabsf(fPitch))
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
                BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell(aspRequest->GetStartLocation().GetCell());
                BSTSmartPointer<BSPathingSpace, BSTSmartPointerIntrusiveRefCount> spSpace;
                spCell->GetSpace(spSpace);
                bInSpace = spSpace->GetMinHeight(pathPos, afRadius, fminHeight);
            }
            fminHeight += afRadius;
            bool bBelowMin = fminHeight > pathPos.z;
            if ((aspRequest->GetUseHeightOffset() && bInSpace) || bBelowMin)
            {
                pathPos.z = fminHeight;
                if (aspRequest->GetUseHeightOffset() && !bBelowMin)
                    pathPos.z += BSRandom::Float(aspRequest->GetHeightOffsetMin(), aspRequest->GetHeightOffsetMax());
                currentDirection = pathPos - kLastPos;
                currentDirection.Unitize();
                // Q14: the pitch is negated where it is read, before the heading is computed
                float fPitchNow = -MovementUtils::ComputePitchFromVector(currentDirection);
                float fHeadingNow = MovementUtils::ComputeHeadingFromVector(currentDirection);
                currentRot.FromEulerAnglesZXY(fHeadingNow, fPitchNow, 0.0f);
            }
            arPositionsA.Add(pathPos);

            float fLastDistance = fDistance;
            kToGoal = aspRequest->GetGoalPoint() - pathPos;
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
                        pathPos = aspRequest->GetStartLocation().Location;
                        kToGoal = aspRequest->GetGoalPoint() - pathPos;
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
