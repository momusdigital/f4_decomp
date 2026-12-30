#include "f4_common.h"
#include <math.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPoint3.h"
#include "BSTSmartPointer_MovementControllerNPC_BSTSmartPointerIntrusiv_ceab66.h"
#include "shared/BGSSaveGameBuffer.h"
#include "BSPathingLocation.h"
#include "shared/HandleManager.h"
#include "types/BGSLoadGameBuffer.h"

// src: PC_PDB_2019 0x1411f9c80 (function name, parameter names, local names)
// src: PC_PDB_2019 (class, base, member, method and parameter names, layouts and slots)

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20); a private stand-in until include/ has the class
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PC_PDB_2019 (bases); the location member sits at its measured offset, 0xd0 (the reference frame's second point)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0xA0];
    NiPoint3 Location;
};

class CombatController;
// src: PDB 1.10.155 (member bTarget360LOS at 0x27); the rest of the layout is not needed here
class CombatState
{
public:
    uint8_t unknown000[0x27];
    bool bTarget360LOS;
};

class Actor;

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge, operator==): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }
    bool operator==(const BSUntypedPointerHandle& kRhs) const { return iBits == kRhs.iBits; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (the handle type over its untyped base)
template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

// src: PDB 1.10.155 (the member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->); a private stand-in until include/ has it
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (members pCombatState at 0x48 and hTarget at 0x6c); the ranges between are unproven
class CombatController
{
public:
    uint8_t unknown000[0x48];
    CombatState* pCombatState;
    uint8_t unknown050[0x1C];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
};

// src: PDB 1.10.155 (the enumeration, the enumerator used here)
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NORMAL = 3
};

// src: PC_PDB_2019 (members, the two named methods); the pad up to pCombatController at 0x328 is unproven
class Actor : public TESObjectREFR
{
public:
    bool Request360LOS(Actor* apTarget, DETECTION_PRIORITY aePriority);
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;

    uint8_t unknown0E0[0x328 - 0xE0];
    CombatController* pCombatController;
};

extern float AITimer_fTimer;

// src: PC_PDB_2019 (members, Check and Reset and their parameters); a private stand-in until include/ has its methods
class AITimer
{
public:
    bool Check() const { return AITimer_fTimer - fStartTime >= fTargetTime; }
    void Reset(float afTargetTime)
    {
        fStartTime = AITimer_fTimer;
        fTargetTime = afTargetTime;
    }

    float fStartTime;
    float fTargetTime;
};


// src: PC_PDB_2019 (members, the virtual destructor and its slots); a private stand-in until include/ has it
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

private:
    uint8_t unknown008[0x8];
};

class CombatPath;

// src: PC_PDB_2019 (bases, the Init/Start/Update/Finish/Fail/Shutdown slots; the size, 0x18)
class CombatPathController : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    virtual void Init(CombatPath* apPath);
    virtual void Start(CombatPath* apPath);
    virtual void Update(CombatPath* apPath);
    virtual void Finish(CombatPath* apPath);
    virtual void Fail(CombatPath* apPath);
    virtual void Shutdown(CombatPath* apPath);

private:
    uint8_t unknown010[0x8];
};


// src: PDB 1.10.155 (members, the SPEED enumerators used here, the virtual slots to SetAccelerationDecelerationMult)
class CombatPath : public CombatObject
{
public:
    enum SPEED
    {
        SPEED_WALK = 1,
        SPEED_SPRINT = 7
    };
    enum STATE
    {
        STATE_NONE = 0
    };

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual bool GetPathDestination(BSPathingLocation& arLocation) const;
    virtual void* GetPathDestination(unsigned int auiIndex) = 0;
    virtual bool GetPathDistance(float& afDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arPoint) const;
    virtual void SetSpeed(SPEED aeSpeed);
    virtual void SetSpeed(float afSpeed);
    virtual void SetAccelerationDecelerationMult(float, float);

    static float CalculateSpeed(Actor* apActor, SPEED aeSpeed);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    CombatPathController* spPathController;
    int Flags;
};

// src: PC_PDB_2019 (member, the flag word, Check and Set and their parameters)
template <class T>
class CombatFlagsT
{
public:
    bool Check(int aFlags) const { return (Flags & aFlags) != 0; }
    void Set(int aFlags, bool abValue)
    {
        if (abValue)
            Flags |= aFlags;
        else
            Flags &= ~aFlags;
    }

    T Flags;
};

// src: PC_PDB_2019 (base, members, the Update slot)
class CombatApproachTargetPathController : public CombatPathController
{
public:
    virtual void Update(CombatPath* apPath);

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    float fInnerRadius;
    float fOuterRadius;
    float fPathingDistance;
    CombatPath::SPEED eSpeed;
    AITimer UpdateTimer;
    CombatFlagsT<int> Flags;
};

// The counted handle smart pointer of this unit (src: PC_PDB_2019 local type, its members and the counted member's
// conversion and arrow); a private stand-in until include/ has it
template <class T>
class CombatHandlePtr
{
public:
    operator T*() const;
    T* operator->() const;
    T& operator*() const;

    NiPointer<T> spObject;
    T* pObject;
};


// src: PC_PDB_2019 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (GetSprinting and SetSprinting and their parameters)
class MovementControllerNPC
{
public:
    bool GetSprinting() const;
    void SetSprinting(bool abSprinting);
};

// src: PC_PDB_2019 (the static members used here)
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
    static bool IsTargetIncapacitated(Actor* apTarget);
    static float CalculateVelocityAngle(TESObjectREFR* apRef, const NiPoint3& arLocation);
    static bool IsActorMovingAway(Actor* apActor, Actor* apTarget);
};

// src: PDB 1.10.155 (Interpolate and its parameters)
class CombatAIFormulas
{
public:
    static float Interpolate(float afValue, float afInputRangeMin, float afInputRangeMax, float afOutputRangeMin,
                             float afOutputRangeMax);
    static float Interpolate(float afValue, float afMinValue, float afMidValue, float afMaxValue,
                             float afOutputRangeMin, float afOutputRangeMid, float afOutputRangeMax);
};

float CalculateRelativeSpeed(const Actor& arActor, const Actor& arTarget);

// CombatUtilities::CalculatePrimaryAttackRange
float CombatUtilities_CalculatePrimaryAttackRange(Actor* apAttacker, Actor* apTarget);

extern float fCombatApproachTargetSlowdownDistance_uValue_str;
extern float fCombatApproachTargetSlowdownVelocityAngle_uValue_str;
extern float DEG_1_CombatPathUtilities;
extern float fCombatApproachTargetSprintStopMovingRange_uValue_str;
extern float fCombatApproachTargetSprintStopRange_uValue_str;
extern float fCombatApproachTargetSprintBufferDistance_uValue_str;
extern bool bCombatPathSprinting_uValue_str;
extern float fCombatApproachTargetSlowdownDecelerationMult_uValue_str;
extern float fCombatPathingDecelerationMult_uValue_str;
extern float fCombatApproachTargetSlowdownUpdateTime_uValue_str;
extern float fCombatApproachTargetUpdateTime_uValue_str;

// src: PC_PDB_2019 0x1411f9c80
void CombatApproachTargetPathController::Update(CombatPath* apPath)
{
    if (UpdateTimer.Check())
    {
        CombatHandlePtr<Actor> spactor;
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor = apPath->hActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor.spObject);
        CombatHandlePtr<Actor> sptarget;
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTargetCopy = hTarget;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTargetCopy, sptarget.spObject);

        if (spactor.spObject && sptarget.spObject)
        {
            apPath->GetPathDistance(fPathingDistance);
            float fDistSq = CombatUtilities::CalculateDistanceSquared(spactor.spObject, sptarget.spObject);
            float fPathingDistSq = fPathingDistance * fPathingDistance;
            if (!(fPathingDistSq > fDistSq))
                fPathingDistSq = fDistSq;

            bool bSprint = false;
            bool bSlowdown = false;
            bool bLOS;
            if (Flags.Check(2) && (!spactor.spObject->pCombatController || !(spactor.spObject->pCombatController->hTarget == hTarget)))
                bLOS = spactor.spObject->Request360LOS(sptarget.spObject, DETECTION_PRIORITY_NORMAL);
            else
                bLOS = spactor.spObject->pCombatController->pCombatState->bTarget360LOS;

            float fSpeed;
            if (fPathingDistSq > fOuterRadius * fOuterRadius || CombatUtilities::IsTargetIncapacitated(sptarget.spObject) || !bLOS)
            {
                fSpeed = CombatPath::CalculateSpeed(spactor.spObject, eSpeed);
                bSprint = true;
            }
            else
            {
                float fRelativeSpeed = CalculateRelativeSpeed(*spactor.spObject, *sptarget.spObject);
                if (!(fRelativeSpeed > 0.0f))
                    fRelativeSpeed = 0.0f;
                float fMinSpeed = CombatPath::CalculateSpeed(spactor.spObject, apPath->eSpeed);
                float fMaxSpeed = CombatPath::CalculateSpeed(spactor.spObject, eSpeed);
                fSpeed = CombatAIFormulas::Interpolate(fDistSq, fInnerRadius * fInnerRadius,
                                                        fOuterRadius * fOuterRadius, fMinSpeed, fMaxSpeed) +
                         fRelativeSpeed;

                float fSlowdownDistSq = fCombatApproachTargetSlowdownDistance_uValue_str + fInnerRadius;
                fSlowdownDistSq = fSlowdownDistSq * fSlowdownDistSq;
                if (fDistSq < fSlowdownDistSq)
                {
                    float fAngle = CombatUtilities::CalculateVelocityAngle(spactor.spObject, sptarget.spObject->Location);
                    if (fabsf(fAngle) < DEG_1_CombatPathUtilities * fCombatApproachTargetSlowdownVelocityAngle_uValue_str)
                    {
                        fMinSpeed = CombatPath::CalculateSpeed(spactor.spObject, CombatPath::SPEED_WALK);
                        if (fRelativeSpeed > fMinSpeed)
                            fMinSpeed = fRelativeSpeed;
                        bSlowdown = true;
                    }
                    if (fSpeed >= fMaxSpeed)
                        fSpeed = fMaxSpeed;
                    fSpeed = CombatAIFormulas::Interpolate(fDistSq, 0.0f, fInnerRadius * fInnerRadius, fSlowdownDistSq,
                                                           fMinSpeed * 0.5f, fMinSpeed, fSpeed);
                }
                else if (fSpeed > fMaxSpeed)
                {
                    fSpeed = fMaxSpeed;
                    bSprint = true;
                }
            }
            apPath->SetSpeed(fSpeed);

            bool bSprinting = false;
            if (bSprint && eSpeed == CombatPath::SPEED_SPRINT && bCombatPathSprinting_uValue_str)
            {
                float fRange = CombatUtilities_CalculatePrimaryAttackRange(spactor.spObject, sptarget.spObject);
                fRange += CombatUtilities::IsActorMovingAway(sptarget.spObject, spactor.spObject) ? fCombatApproachTargetSprintStopMovingRange_uValue_str : fCombatApproachTargetSprintStopRange_uValue_str;
                fRange -= spactor.spObject->QMovementControllerNPC().pPtr->GetSprinting() ? fCombatApproachTargetSprintBufferDistance_uValue_str : 0.0f;
                if (!(fRange > 0.0f))
                    fRange = 0.0f;
                bSprinting = fPathingDistSq > fRange * fRange;
            }
            spactor.spObject->QMovementControllerNPC().pPtr->SetSprinting(bSprinting);

            if (bSlowdown != Flags.Check(1))
            {
                float fMult;
                if (bSlowdown)
                {
                    Flags.Set(1, true);
                    fMult = fCombatApproachTargetSlowdownDecelerationMult_uValue_str;
                }
                else
                {
                    Flags.Set(1, false);
                    fMult = fCombatPathingDecelerationMult_uValue_str;
                }
                apPath->SetAccelerationDecelerationMult(-1.0f, fMult);
            }
        }
        UpdateTimer.Reset(Flags.Check(1) ? fCombatApproachTargetSlowdownUpdateTime_uValue_str : fCombatApproachTargetUpdateTime_uValue_str);
    }
}
