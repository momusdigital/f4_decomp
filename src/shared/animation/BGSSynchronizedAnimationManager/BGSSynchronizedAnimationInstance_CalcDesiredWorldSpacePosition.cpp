#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_BGSSynchronizedAnimationManager
#define HKMASKALIGN_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "BSTEventSink.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "hkPlanarPrelude.h"
#include <math.h>
#ifndef NDEBUG
#define NDEBUG // a release build: the argument checks of DirectXMath are off
#endif
#include <DirectXMath.h>
#include <xmmintrin.h>
#include "shared/HandleManager.h"
#include "BSTEventSource.h"
#include "Actor.h"

// A row of a matrix.
// src: PDB 1.10.155 (NiPoint4, its members, constructor, Set and operator=)
class __declspec(align(16)) NiPoint4
{
public:
    struct NiPoint4Struct { float x, y, z, w; };

    NiPoint4() {}
    void Set(float fX, float fY, float fZ, float fW) { v.x = fX; v.y = fY; v.z = fZ; v.w = fW; }
    const NiPoint4& operator=(const NiPoint4& arRhs) { Set(arRhs.v.x, arRhs.v.y, arRhs.v.z, arRhs.v.w); return *this; }
    // Q14: the row's floats, their aligned address and the loaded value are named one by one for the bytes (the PDB lists
    // no such locals); as one statement 8 bytes of the function differ.
    __m128 QXMVector() const
    {
        const float* pfRow = m_pt;
        const DirectX::XMFLOAT4A* pSource = reinterpret_cast<const DirectX::XMFLOAT4A*>(pfRow);
        __m128 row = DirectX::XMLoadFloat4A(pSource);
        return row;
    }
    void SetXMVector(const __m128& arVector) { DirectX::XMStoreFloat4A(reinterpret_cast<DirectX::XMFLOAT4A*>(m_pt), arVector); }

    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
};

// src: PDB 1.10.155 (NiMatrix3, its members and constructors)
class NiMatrix3
{
public:
    NiMatrix3() {}
    NiMatrix3(const __m128& col0, const __m128& col1, const __m128& col2)
    {
        SetXMCol(0, col0);
        SetXMCol(1, col1);
        SetXMCol(2, col2);
    }

    // Q14: the entries, the entry and its value are named one by one for the bytes (the PDB lists no such locals); as one
    // statement 8 bytes of the function differ.
    __m128 QXMCol(unsigned int auiIndex) const
    {
        const NiPoint4* pEntries = m_pEntry;
        const NiPoint4& entry = pEntries[auiIndex];
        const __m128 col = entry.QXMVector();
        return col;
    }
    void SetXMCol(unsigned int auiIndex, const __m128& arRow) { m_pEntry[auiIndex].SetXMVector(arRow); }

    // Each row of the result is the sum of this matrix's rows, scaled by the three numbers of that row of mat.
    // Q14: the three terms of each sum are named, and r holds one row of mat after another, for the bytes (the PDB lists no
    // such locals); with each sum as one expression 8 bytes of the function differ.
    NiMatrix3 operator*(const NiMatrix3& mat) const
    {
        __m128 r = mat.QXMCol(0);
        const __m128 l0 = QXMCol(0);
        const __m128 l1 = QXMCol(1);
        const __m128 l2 = QXMCol(2);
        __m128 x = _mm_shuffle_ps(r, r, 0x00);
        __m128 y = _mm_shuffle_ps(r, r, 0x55);
        __m128 z = _mm_shuffle_ps(r, r, 0xaa);
        r = mat.QXMCol(1);
        const __m128 px0 = _mm_mul_ps(x, l0);
        const __m128 py0 = _mm_mul_ps(y, l1);
        const __m128 pz0 = _mm_mul_ps(z, l2);
        __m128 row0 = _mm_add_ps(px0, py0);
        row0 = _mm_add_ps(row0, pz0);

        x = _mm_shuffle_ps(r, r, 0x00);
        y = _mm_shuffle_ps(r, r, 0x55);
        z = _mm_shuffle_ps(r, r, 0xaa);
        r = mat.QXMCol(2);
        const __m128 px1 = _mm_mul_ps(x, l0);
        const __m128 py1 = _mm_mul_ps(y, l1);
        const __m128 pz1 = _mm_mul_ps(z, l2);
        __m128 row1 = _mm_add_ps(px1, py1);
        row1 = _mm_add_ps(row1, pz1);

        x = _mm_shuffle_ps(r, r, 0x00);
        y = _mm_shuffle_ps(r, r, 0x55);
        z = _mm_shuffle_ps(r, r, 0xaa);
        const __m128 px2 = _mm_mul_ps(x, l0);
        const __m128 py2 = _mm_mul_ps(y, l1);
        const __m128 pz2 = _mm_mul_ps(z, l2);
        __m128 row2 = _mm_add_ps(px2, py2);
        row2 = _mm_add_ps(row2, pz2);

        return NiMatrix3(row0, row1, row2);
    }

    bool Inverse(NiMatrix3& inv) const;
    bool ToEulerAnglesZXY(float& rfZAngle, float& rfXAngle, float& rfYAngle) const;
    void FromEulerAnglesXYZ(float fXAngle, float fYAngle, float fZAngle);

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (NiTransform, its members and constructor)
class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

static const float PI = 3.14159265f;
static const float fBlendInScale = 2.0f; // the correction reaches full strength in half a second
static const float fTurnToFaceDistance = 5.0f; // farther apart than this, both turn to face each other

// src: PDB 1.10.155 (NiMax)
inline float NiMax(float fA, float fB) { return fA > fB ? fA : fB; }
// src: PDB 1.10.155 (NiMin)
inline float NiMin(float fA, float fB) { return fA < fB ? fA : fB; }

// The angle brought back between -pi and pi.
// src: PDB 1.10.155 (BSAngleWrap)
inline float BSAngleWrap(float aAngle)
{
    return aAngle > PI ? fmodf(aAngle - -PI, 2.0f * PI) - PI : aAngle < -PI ? fmodf(aAngle - -PI, 2.0f * PI) + PI : aAngle;
}

extern const float fSynchronizedAnimationMinGain; // the least part of the distance corrected in one update
extern const float fSynchronizedAnimationGainDistanceScalar; // the distance at which that part is reached
extern const float fHk2BSScaleSC_BGSSynchronizedAnimationManager; // Havok units to game units

// src: PDB 1.10.155 (BSTimer)
class BSTimer
{
public:
    float QDeltaSeconds() const { return fDelta; }

    int64_t iHighPrecisionInitTime;
    float fClamp;
    float fClampRemainder;
    float fDelta;
    float fRealTimeDelta;
    uint64_t uiLastTime;
    uint64_t uiFirstTime;
    uint64_t uiDisabledLastTime;
    uint64_t uiDisabledFirstTime;
    unsigned int uiDisableCounter;
    bool bUseGlobalTimeMultiplierTarget;
};
extern BSTimer appTimer; // appTimer

class bhkNPCollisionObject;

// src: PDB 1.10.155 (bhkWorld::GetGravity)
class bhkWorld
{
public:
    const hkVector4f& GetGravity() const;
};

// src: PDB 1.10.155 (TESObjectCELL::GetbhkWorld)
class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
};

// src: PDB 1.10.155 (bhkCharacterController::GetSupportBody)
class bhkCharacterController
{
public:
    bhkNPCollisionObject* GetSupportBody() const;
};


// src: PDB 1.10.155 (BSPointerHandleManager::Entry and its members)
template <class Handle> class BSPointerHandleManager;
template <>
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

// The object of a handle, or null when the handle is empty or its entry is in use by another object.
// src: PDB 1.10.155 (BSPointerHandleManagerInterface::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                aHandle.iBits = 0;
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

// The object a handle refers to, held by a smart pointer: the handle constructor looks it up.
// src: PDB 1.10.155 (BSPointerHandleSmartPointer and its handle constructor)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<typename Interface::ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > ObjectRefPtr;

// src: PDB 1.10.155 (hknpCharacterState)
struct hknpCharacterState
{
    enum hknpCharacterStateType { };
};
class BSTransformDeltaEvent;

// src: PDB 1.10.155 (CharacterData)
struct CharacterData
{
    NiTransform InitialMarkMS;                                                      // 0x000
    NiTransform CurrentOffsetMS;                                                    // 0x040
    NiTransform CurrentTransWS;                                                     // 0x080
    NiTransform UpdateDelta;                                                        // 0x0c0
    BSFixedString sEventName;                                                       // 0x100
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefr;           // 0x108
    BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSTArrayHeapAllocator> DeltaTransformSourceA; // 0x110
    BSFixedString AnimationName;                                                    // 0x128
    float LastFrameZTranslation;                                                    // 0x130
    float LastFrameZDelta;                                                          // 0x134
    unsigned int uiStoredCollisionGroup;                                            // 0x138
    hknpCharacterState::hknpCharacterStateType CharacterStateType;                  // 0x13c
    bool bMarkComputed;                                                             // 0x140
    bool bLead;                                                                     // 0x141
    bool bAddedToScene;                                                             // 0x142
    bool bRemovedEarly;                                                             // 0x143
    bool bFlaggedForEarlyRemoval;                                                   // 0x144
    bool bForcedTo3rdPerson;                                                        // 0x145
};

// src: PDB 1.10.155 (BGSSynchronizedAnimationInstance)
class BGSSynchronizedAnimationInstance : public BSTEventSink<BSTransformDeltaEvent>, public BSIntrusiveRefCounted
{
public:
    void CalcDesiredWorldSpacePosition();

    BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> CurSceneCharactersA; // 0x10
    uint64_t AllSceneCharactersA[3];                                                // 0x28, a BSTSmallArray of two handles
    BSReadWriteLock CharacterALock;                                                 // 0x40
    CharacterData* pLeadCharacter;                                                  // 0x48
    NiTransform LeadOffsetMS;                                                       // 0x50
    float fSceneLocalTimeOffset;                                                    // 0x90
    float fTotalSyncTime;                                                           // 0x94
    unsigned int uiFramesSinceProcessed;                                            // 0x98
    unsigned int uiNumCharactersInScene;                                            // 0x9c
    unsigned int uiCurrentNumCharactersInScene;                                     // 0xa0
    unsigned int uiCharacterUpdated;                                                // 0xa4
    uint64_t uiStartTime;                                                           // 0xa8
    unsigned int uiProcessEventsLockCount;                                          // 0xb0
};

// The shared header's NiPoint3 does not have this member.
// src: PDB 1.10.155 (NiPoint3::ValidZAngle)
inline bool ValidZAngle(const NiPoint3& arPoint) { return arPoint.x != 0.0f || arPoint.y != 0.0f; }


// A character other than the lead that has been added to the scene.
// Q14: the test is a function of its own (the name is ours) for the bytes: written out in the loop's condition,
// BSAngleWrap is called instead of inlined there and 2496 bytes of the function differ (2908 bytes long instead of 3059).
inline bool IsFollower(const CharacterData& arCharacter, const CharacterData* apLead) { return &arCharacter != apLead && arCharacter.bAddedToScene; }

// A form as the class its type names, or null; 0x41 is the type of an actor.
// src: PDB 1.10.155 (GetFormAsTypeChecked<Actor>)
template <class T> T* GetFormAsTypeChecked(TESForm* apForm);
template <> inline Actor* GetFormAsTypeChecked<Actor>(TESForm* apForm) { return apForm && apForm->cFormType == 0x41 ? static_cast<Actor*>(apForm) : 0; }

// A vector scaled by a number.
// Q14: the shared header's operator fills a local instead; with it 2171 bytes of the function differ (3236 bytes long
// instead of 3059). It has a name of ours because the header declares the operator.
// src: PDB 1.10.155 (operator*(float, const NiPoint3&))
inline NiPoint3 Scale(float fScalar, const NiPoint3& pt)
{
    return NiPoint3(fScalar * pt.x, fScalar * pt.y, fScalar * pt.z);
}

// src: PC_PDB_2019 0x14080ec30
void BGSSynchronizedAnimationInstance::CalcDesiredWorldSpacePosition()
{
    if (!pLeadCharacter)
        return;

    // Q14: the array's first and last elements are held as plain pointers for the bytes: with the array's iterators in
    // their place 468 bytes of the function differ (3065 bytes long instead of 3059).
    CharacterData* pIter = !CurSceneCharactersA.size ? 0 : static_cast<CharacterData*>(CurSceneCharactersA.pBuffer);
    CharacterData* pEnd = !CurSceneCharactersA.size ? 0 : static_cast<CharacterData*>(CurSceneCharactersA.pBuffer) + CurSceneCharactersA.size;
    for (; pIter != pEnd; ++pIter)
    {
        CharacterData& character = *pIter;
        if (IsFollower(character, pLeadCharacter))
        {
            const float fOffsetDistance = character.CurrentOffsetMS.m_Translate.XYLength();
            NiPoint3 dirToLead = pLeadCharacter->CurrentTransWS.m_Translate - character.CurrentTransWS.m_Translate;
            const float fHeightToLead = -dirToLead.z;
            dirToLead.z = 0.0f;
            const float fDistance = dirToLead.UnitizeGetLength();

            float fBlend = NiMax(fTotalSyncTime, 0.0f) * fBlendInScale;
            fBlend = NiMin(fBlend, 1.0f) * 0.5f;

            float fGain = 1.0f - fabsf(fDistance - fOffsetDistance) / fSynchronizedAnimationGainDistanceScalar;
            fGain = NiMax(fGain, fSynchronizedAnimationMinGain);
            fGain = NiMin(fGain, fBlend);

            const float fDelta = (fDistance - fOffsetDistance) * fGain;
            const NiPoint3 correction = Scale(fDelta, dirToLead);
            character.CurrentTransWS.m_Translate += correction;
            pLeadCharacter->CurrentTransWS.m_Translate -= correction;

            character.CurrentTransWS.m_Translate.z += (character.CurrentOffsetMS.m_Translate.z - fHeightToLead) * fGain;
            pLeadCharacter->CurrentTransWS.m_Translate.z -= (character.CurrentOffsetMS.m_Translate.z - fHeightToLead) * fGain;

            // Both characters move by the mean of their last height changes, when that is downward.
            float fZDelta = NiMin((pLeadCharacter->LastFrameZDelta + character.LastFrameZDelta) * 0.5f, 0.0f);

            ObjectRefPtr spleadRef(pLeadCharacter->hRefr);
            ObjectRefPtr spRef(character.hRefr);
            if (spleadRef && spRef && spleadRef->pParentCell)
            {
                Actor* pLeadActor = GetFormAsTypeChecked<Actor>(spleadRef);
                Actor* pActor = GetFormAsTypeChecked<Actor>(spRef);
                if (pLeadActor && pActor)
                {
                    bhkCharacterController* pLeadController = pLeadActor->GetCharController();
                    bhkCharacterController* pController = pActor->GetCharController();
                    if (pLeadController && pController && !pLeadController->GetSupportBody() && !pController->GetSupportBody())
                    {
                        const hkVector4f& gravity = spleadRef->pParentCell->GetbhkWorld()->GetGravity();
                        fZDelta += gravity.getComponent(2).getReal() * fHk2BSScaleSC_BGSSynchronizedAnimationManager * 0.5f * appTimer.QDeltaSeconds() * appTimer.QDeltaSeconds();
                    }
                }
            }
            character.CurrentTransWS.m_Translate.z += fZDelta;
            pLeadCharacter->CurrentTransWS.m_Translate.z += fZDelta;

            NiPoint3 desiredEuler;
            NiPoint3 offsetEuler;
            float fcurrentZAngle;
            if (fDistance > fTurnToFaceDistance)
            {
                // Too far apart to line up: each turns part of the way toward the other.
                float fAngle = dirToLead.GetZAngleFromVector() + PI;
                character.CurrentOffsetMS.m_Rotate.ToEulerAnglesZXY(offsetEuler.z, offsetEuler.x, offsetEuler.y);
                float fOffsetAngle = 0.0f;
                if (ValidZAngle(character.CurrentOffsetMS.m_Translate))
                    fOffsetAngle = character.CurrentOffsetMS.m_Translate.GetZAngleFromVector();

                float fTurn = fAngle - fOffsetAngle + offsetEuler.z;
                character.CurrentTransWS.m_Rotate.ToEulerAnglesZXY(fcurrentZAngle, desiredEuler.x, desiredEuler.y);
                fTurn -= fcurrentZAngle;
                fTurn = BSAngleWrap(fTurn);
                desiredEuler.z = fTurn * 0.5f * fBlend;
                NiMatrix3 nonLeadRotation;
                nonLeadRotation.FromEulerAnglesXYZ(desiredEuler.x, desiredEuler.y, desiredEuler.z);
                character.CurrentTransWS.m_Rotate = character.CurrentTransWS.m_Rotate * nonLeadRotation;

                pLeadCharacter->CurrentTransWS.m_Rotate.ToEulerAnglesZXY(fcurrentZAngle, desiredEuler.x, desiredEuler.y);
                pLeadCharacter->CurrentOffsetMS.m_Rotate.ToEulerAnglesZXY(offsetEuler.z, offsetEuler.x, offsetEuler.y);
                fAngle = fAngle - fOffsetAngle - fcurrentZAngle;
                fAngle = BSAngleWrap(fAngle);
                desiredEuler.z = fAngle * 0.5f * fBlend;
                NiMatrix3 leadRotation;
                leadRotation.FromEulerAnglesXYZ(desiredEuler.x, desiredEuler.y, desiredEuler.z);
                pLeadCharacter->CurrentTransWS.m_Rotate = pLeadCharacter->CurrentTransWS.m_Rotate * leadRotation;
            }
            else
            {
                // Close enough: the two share the turn that puts them at the angle the animation wants.
                NiMatrix3 desiredRot = pLeadCharacter->CurrentTransWS.m_Rotate * character.CurrentOffsetMS.m_Rotate;
                desiredRot.ToEulerAnglesZXY(desiredEuler.z, desiredEuler.x, desiredEuler.y);
                NiPoint3 actualEuler;
                character.CurrentTransWS.m_Rotate.ToEulerAnglesZXY(actualEuler.z, actualEuler.x, actualEuler.y);
                desiredEuler.z = (desiredEuler.z - actualEuler.z) * 0.5f * fBlend;
                NiMatrix3 nonLeadRotation;
                nonLeadRotation.FromEulerAnglesXYZ(desiredEuler.x, desiredEuler.y, desiredEuler.z);
                character.CurrentTransWS.m_Rotate = character.CurrentTransWS.m_Rotate * nonLeadRotation;

                NiMatrix3 leadRotation;
                nonLeadRotation.Inverse(leadRotation);
                pLeadCharacter->CurrentTransWS.m_Rotate = pLeadCharacter->CurrentTransWS.m_Rotate * leadRotation;
            }
        }
    }
}
