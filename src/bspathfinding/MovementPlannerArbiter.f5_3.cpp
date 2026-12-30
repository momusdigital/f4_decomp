// Functions of bspathfinding/MovementPlannerArbiter in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "IMovementInterface.h"
#include <math.h>
#include <new>
#include "BSPathingLocation.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x14253c3a0  bspathfinding/MovementPlannerArbiter.cpp:911
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

extern SettingT<INISettingCollection> fMinCollisionTimeSC;
extern SettingT<INISettingCollection> fMaxCollisionTimeSC;
extern SettingT<INISettingCollection> fSlowDownMultiplierSC;

// src: reasoned (the two heading offsets of the sampled directions and the frame time; no map names)
extern const float DEG_45_MovementPlannerArbiter;
extern const float DEG_90_MovementPlannerArbiter;
extern float appTimer_fDelta;
extern const BSFixedString IMovementQueryPathFollowing_TypeString;  // IMovementQueryPathFollowing::TypeString

// src: PC_PDB_2019 (NiPoint3A, a NiPoint3 padded to 16 bytes; NiPoint3A.h is flag-only and not aligned, site request 56)
__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
    const NiPoint3A& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }   // kept copy 0x1400dfcb0
};

// src: PC_PDB_2019 (MovementVector, 0x20 bytes: EulerAngles at 0, fSpeed at +0x10)
class MovementVector {
public:
    // src: reasoned name (the counterpart of the map's SetDirectionAndSpeed for a heading)
    // Q14: written as a member call: VS2012 evaluates a call's arguments right to left, so the speed's element address
    // is selected before the heading's, as in the game; the map's MovementVector(TYPE, const NiPoint3&, float)
    // constructor (0x140281c10) or a (heading, speed) constructor selects the heading's first (4 rows)
    void SetHeadingAndSpeed(float afHeading, float afSpeed) {
        EulerAngles.x = 0.0f;
        EulerAngles.y = 0.0f;
        EulerAngles.z = afHeading;
        fSpeed = afSpeed;
    }

    NiPoint3A EulerAngles;   // +0x00
    float fSpeed;            // +0x10
};

// src: reasoned layout (the fields this function reads); the destructor and CheckVelocity are the map's
namespace VelocityObstacle {
class ObstacleMovingSphere {
public:
    ~ObstacleMovingSphere();
    bool CheckVelocity(const NiPoint3& arLocation, const NiPoint3& arVelocity, float& arfTimeOfImpact, float& arfTimeOfExit) const;

    NiPoint3 Position;   // +0x00
    float fRadius;       // +0x0c
    NiPoint3 Velocity;   // +0x10
};
}  // namespace VelocityObstacle


// src: PC_PDB_2019 (BSTObjectArena: pages of N objects each ending with the next page; the members and the const
// iterator as in the verified 0x1400cd930)
template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T aItems[N];
        Page* pNext;
    };

    class const_iterator {
    public:
        const_iterator(const T* apCurrent, const Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++() {
            const T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }
        const T& operator*() const { return *pCurrent; }
        const T* pCurrent;
        const Page* pPage;
    };

    const_iterator end() const {
        const T* p = reinterpret_cast<const T*>(pCurrAddPos);
        if (pCurr) {
            if (p >= pCurr->aItems + N && pCurr->pNext)
                p = pCurr->pNext->aItems;
        }
        return const_iterator(p, 0);
    }

    const_iterator begin() const {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    Page* pHead;          // +08
    Page** ppTail;        // +10
    Page* pCurr;          // +18
    Page* pAvail;         // +20
    char* pCurrAddPos;    // +28
    char* pCurrHeadPos;   // +30
    unsigned int Size;    // +38
};

namespace VelocityObstacle {
class ObstaclePolygon;
}

typedef BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32> MovingSphereArena;
typedef BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32> PolygonArena;

namespace {
bool CheckVelocityAgainstPolygons(const PolygonArena& arPolygons, const NiPoint3& arLocation, const NiPoint3& arVelocity, float afMaxTime, float& arfTimeOfImpact);
}

struct MovementHandlerUpdateDataSmallDelta {
    MovingSphereArena MovingSphereObstacles;   // +0x00
    PolygonArena PolygonObstacles;             // +0x40
    MovementVector Translation;                // +0x80
    NiPoint3 Angle;                            // +0xa0
    bool bValidGoalData;                       // +0xac
    float fPredictedGoalPathingDistance;       // +0xb0
    float fPredictedGoalSpeedAtGoal;           // +0xb4
    bool bPredictedGoalSoftGoalRadius;         // +0xb8
    bool bValidActionData;                     // +0xb9
    float fDistanceUntilAction;                // +0xbc
    float fRequestedSpeedAtAction;             // +0xc0
    float fTimeDelta;                          // +0xc4
    float fMaxAcceleration;                    // +0xc8
    float fMaxDeceleration;                    // +0xcc
};

namespace MovementUtils {
bool ComputeTimeAndDistanceToStop(float afSpeed, float afDeceleration, float& arfTime, float& arfDistance);
}


// src: PDB 1.10.155 (IMovementState: the first pure virtuals in slot order, as in the verified 0x1425528f0; the map's
// non-virtual GetDirectionVector and GetMinSpeed)
struct IMovementState : public IMovementInterface
{
    virtual unsigned int DoGetNumericID() const = 0;                          // slot 1
    virtual void DoGetPathingLocation(BSPathingLocation&) const = 0;          // slot 2
    virtual void DoGetLocation(NiPoint3&) const = 0;                          // slot 3

    void GetLocation(NiPoint3& arLocation) const { DoGetLocation(arLocation); }
    void GetDirectionVector(NiPoint3& arDirection, bool abXYOnly) const;
    float GetMinSpeed() const;
};

class IMovementQueryPathFollowing : public IMovementInterface // src: PDB 1.10.155 (slot names as in the verified 0x1425528f0)
{
public:
    virtual void unresolved_vfunc_1();     // slot 1 (+0x8)  QLastGoalReached
    virtual void unresolved_vfunc_2();     // slot 2 (+0x10) QLastPathInterrupted
    virtual void unresolved_vfunc_3();     // slot 3 (+0x18) QCurrentPathParameter
    virtual void unresolved_vfunc_4();     // slot 4 (+0x20) IsPathing
    virtual void unresolved_vfunc_5();     // slot 5 (+0x28) IsMoving
    virtual void unresolved_vfunc_6();     // slot 6 (+0x30) GetCurrentRequest
    virtual void unresolved_vfunc_7();     // slot 7 (+0x38) GetCurrentPath
    virtual bool GetCurrentGoalAndRadius(NiPoint3& arGoal, float& arfRadius) = 0;   // slot 8 (+0x40)

    static const BSFixedString& QClassType() { return IMovementQueryPathFollowing_TypeString; }
};

// src: PDB 1.10.155 (virtual slots 0 to 4 and the GetInterface member template, as in the verified 0x1425528f0)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&) = 0;
    virtual IMovementInterface* GetInterface(const BSFixedString&) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const = 0;
    virtual void UnregisterInterface(const BSFixedString&) = 0;

    template <class T>
    T* GetInterface()
    {
        return static_cast<T*>(GetInterface(T::QClassType()));
    }
};

// src: PDB 1.10.155 (members, Initialize, QAllocSize, QBuffer and Deallocate; as in the verified 0x140ea0fd0)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Initialize() {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (BSTArray over a small-array allocator; Add with constructor arguments is the map's
// BSTArray<VelocitySample,BSTSmallArrayHeapAllocator<120> >::Add<float,float,bool>, kept out of line)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() { Clear(true); }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }

    void Clear(bool abFreeMemory) {
        T* pElement = static_cast<T*>(Allocator::QBuffer());
        if (pElement) {
            const uint32_t uiCount = size;
            for (uint32_t uiElement = 0; uiElement < uiCount; ++uiElement) {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) Allocator::Deallocate();
            size = 0;
        }
    }

    void Add(const T& arItem) {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const uint32_t uiIndex = AddUninitialized(allocator, Allocator::QAllocSize(), sizeof(T));
        if (uiIndex != 0xffffffff) {
            new (&static_cast<T*>(Allocator::QBuffer())[uiIndex]) T(arItem);
        }
    }

    template <class A1, class A2, class A3>
    uint32_t Add(A1 aArg1, A2 aArg2, A3 aArg3);
};

template <class T, int COUNT>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<COUNT * sizeof(T)> > {
public:
    typedef BSTSmallArrayHeapAllocator<COUNT * sizeof(T)> Allocator;

    BSTSmallArray() {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        this->InitialReserve(allocator, COUNT, sizeof(T));
    }
};

// src: PC_PDB_2019 (anonymous-namespace VelocitySample: heading, speed, polygon test flag)
namespace {
struct VelocitySample {
    VelocitySample(float afAngle, float afSpeed, bool abCheckPolygons) : fAngle(afAngle), fSpeed(afSpeed), bCheckPolygons(abCheckPolygons) {}
    // Q14: a member-wise copy constructor: the game copies the three fields one by one into the new element (the
    // implicit copy moves them as a qword and a byte: 60 rows)
    VelocitySample(const VelocitySample& arSample) : fAngle(arSample.fAngle), fSpeed(arSample.fSpeed), bCheckPolygons(arSample.bCheckPolygons) {}

    float fAngle;
    float fSpeed;
    bool bCheckPolygons;
};
}  // namespace

// src: PC_PDB_2019 (MovementPlannerArbiter, 0x70 bytes)
class MovementPlannerArbiter {
public:
    struct StateData {
        float fTimeBlocked;
        uint32_t pad04;
    };

    static bool CheckVelocityAgainstMovingSpheres(const MovingSphereArena& arObstacles, const NiPoint3& arLocation, const NiPoint3& arVelocity, bool abIgnoreGoal,
                                                  float& arfTimeOfImpact);

private:
    void ModifyTranslationForObstacles(MovementHandlerUpdateDataSmallDelta& arRetUpdateData, const MovementVector& arPathVector);

public:
    // the bases MovementArbiter (0x0, 0x18 bytes) and IMovementPlannerSetArbitration (+0x18) are not modelled as classes:
    // only the field this function reads is named
    uint8_t unknown000[0x10];
    IMovementState* pMovementState;                            // +0x10 MovementArbiter's (reasoned name)
    uint8_t unknown018[0x8];
    StateData State;                                           // +0x20
    uint32_t MyID;                                             // +0x28
    uint8_t pAgentsA[0x18];                                    // +0x30
    uint8_t unknown048[0x18];                                  // +0x48 the three arbitration-scheme smart pointers
    IMovementControllerRegisterInterface* pRegisterInterface;  // +0x60
    void* pDataTracker;                                        // +0x68
};

// src: reasoned (the goal lookup through the controller's path-following interface)
inline bool GetCurrentGoal(IMovementControllerRegisterInterface* apRegisterInterface, NiPoint3& arGoal, float& arfGoalRadius) {
    if (apRegisterInterface) {
        IMovementQueryPathFollowing* pPathFollowing = apRegisterInterface->GetInterface<IMovementQueryPathFollowing>();
        if (pPathFollowing) {
            return pPathFollowing->GetCurrentGoalAndRadius(arGoal, arfGoalRadius);
        }
    }
    return false;
}

// Steers the translation around moving and static obstacles: keeps it when nothing is hit soon, else picks the first
// clear one of a few headings around the path; stops when none is clear.
// src: PC_PDB_2019 0x14253c3a0
void MovementPlannerArbiter::ModifyTranslationForObstacles(MovementHandlerUpdateDataSmallDelta& arRetUpdateData, const MovementVector& arPathVector) {
    NiPoint3 location;
    pMovementState->GetLocation(location);
    const NiPoint3 desiredAngles = arRetUpdateData.Translation.EulerAngles;
    const float fdesiredSpeed = arRetUpdateData.Translation.fSpeed;
    float ftimeToStop = 0.0f;
    float fdistanceToStop = 0.0f;
    if (arRetUpdateData.fMaxDeceleration > 0.0f) {
        MovementUtils::ComputeTimeAndDistanceToStop(fdesiredSpeed, arRetUpdateData.fMaxDeceleration, ftimeToStop, fdistanceToStop);
    }
    if (ftimeToStop > fMaxCollisionTimeSC.uValue.f) {
        ftimeToStop = fMaxCollisionTimeSC.uValue.f;
    } else if (ftimeToStop < fMinCollisionTimeSC.uValue.f) {
        ftimeToStop = fMinCollisionTimeSC.uValue.f;
    }
    const NiPoint3 desiredVelocity = NiPoint3(sinf(desiredAngles.z), cosf(desiredAngles.z), 0.0f) * fdesiredSpeed;

    NiPoint3 currentGoal = NiPoint3::ZERO;
    float fcurrentGoalRadius = 0.0f;
    const bool bHasGoal = GetCurrentGoal(pRegisterInterface, currentGoal, fcurrentGoalRadius);
    float fminTOI;
    float fignore;
    bool bGoalBlocked = false;
    if (bHasGoal && fdesiredSpeed > 0.0f) {
        const float fdistanceToGoal = (location - currentGoal).Length();
        const float fminOfImpactWithGoal = fdistanceToGoal / fdesiredSpeed;
        if (fminOfImpactWithGoal < fMaxCollisionTimeSC.uValue.f) {
            NiPoint3 currentDirection;
            pMovementState->GetDirectionVector(currentDirection, true);
            for (VelocityObstacle::ObstacleMovingSphere robstacleMovingSphereIteratorC : arRetUpdateData.MovingSphereObstacles) {
                if (robstacleMovingSphereIteratorC.fRadius > fcurrentGoalRadius) {
                    fminTOI = 3.402823466e+38f;
                    fignore = 3.402823466e+38f;
                    if (!robstacleMovingSphereIteratorC.CheckVelocity(currentGoal, NiPoint3::ZERO, fminTOI, fignore)) {
                        if (fminTOI == 0.0f) {
                            const float fdistanceToObstacle = (robstacleMovingSphereIteratorC.Position - currentGoal).Length();
                            bGoalBlocked = fdistanceToObstacle + fcurrentGoalRadius - robstacleMovingSphereIteratorC.fRadius <= 0.0f;
                            if (bGoalBlocked) {
                                bGoalBlocked = fdistanceToGoal > fdistanceToObstacle;
                            }
                        } else {
                            bGoalBlocked = fminOfImpactWithGoal > fminTOI;
                        }
                    }
                }
                if (bGoalBlocked) {
                    break;
                }
            }
        }
    }

    bool bFoundTranslation = false;
    const bool bIgnoreGoal = !bGoalBlocked;
    if (bIgnoreGoal) {
        fminTOI = 3.402823466e+38f;
        if (CheckVelocityAgainstMovingSpheres(arRetUpdateData.MovingSphereObstacles, location, desiredVelocity, false, fminTOI) ||
            fminTOI >= fMaxCollisionTimeSC.uValue.f) {
            bFoundTranslation = true;
        } else {
            const float fdesiredTOI = fminTOI;
            bool bDone = false;
            BSTSmallArray<VelocitySample, 10> VelocitySamples;
            const float fslowSpeed = fSlowDownMultiplierSC.uValue.f * fdesiredSpeed;
            if (bGoalBlocked) {
                if (!CheckVelocityAgainstPolygons(arRetUpdateData.PolygonObstacles, location, desiredVelocity, fdesiredTOI, fignore)) {
                    bDone = true;
                } else {
                    VelocitySamples.Add(desiredAngles.z, fslowSpeed, false);
                }
            } else {
                VelocitySamples.Add(VelocitySample(arPathVector.EulerAngles.z, fdesiredSpeed, true));
                VelocitySamples.Add(VelocitySample(arPathVector.EulerAngles.z + DEG_45_MovementPlannerArbiter, fdesiredSpeed, true));
                VelocitySamples.Add(VelocitySample(arPathVector.EulerAngles.z + DEG_90_MovementPlannerArbiter, fdesiredSpeed, true));
                VelocitySamples.Add(VelocitySample(arPathVector.EulerAngles.z - DEG_45_MovementPlannerArbiter, fdesiredSpeed, true));
                VelocitySamples.Add(VelocitySample(arPathVector.EulerAngles.z - DEG_90_MovementPlannerArbiter, fdesiredSpeed, true));
                if (fslowSpeed > pMovementState->GetMinSpeed()) {
                    VelocitySamples.Add(desiredAngles.z, fslowSpeed, false);
                }
            }
            for (uint32_t i = 0; i < VelocitySamples.size && !bDone; ++i) {
                const float fmaxTime = ftimeToStop;
                arRetUpdateData.Translation.SetHeadingAndSpeed(VelocitySamples[i].fAngle, VelocitySamples[i].fSpeed);
                const VelocitySample& rsample = VelocitySamples[i];
                const NiPoint3 direction = NiPoint3(sinf(rsample.fAngle), cosf(rsample.fAngle), 0.0f);
                const NiPoint3 velocity = direction * rsample.fSpeed;
                fminTOI = 3.402823466e+38f;
                bool bClear = CheckVelocityAgainstMovingSpheres(arRetUpdateData.MovingSphereObstacles, location, velocity, bIgnoreGoal, fminTOI);
                if (rsample.bCheckPolygons) {
                    bClear = CheckVelocityAgainstPolygons(arRetUpdateData.PolygonObstacles, location, velocity, fmaxTime, fminTOI) && bClear;
                }
                bDone = bClear || fminTOI >= fMaxCollisionTimeSC.uValue.f;
            }
            bFoundTranslation = bDone;
        }
    }

    if (bFoundTranslation) {
        State.fTimeBlocked = 0.0f;
    } else {
        arRetUpdateData.Translation.EulerAngles = desiredAngles;
        arRetUpdateData.Translation.fSpeed = 0.0f;
        State.fTimeBlocked += appTimer_fDelta;
    }
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
