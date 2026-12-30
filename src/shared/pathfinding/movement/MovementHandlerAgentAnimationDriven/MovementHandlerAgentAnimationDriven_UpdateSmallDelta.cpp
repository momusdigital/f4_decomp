#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include <xmmintrin.h>
#include <math.h>
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "TESForm.h"
#include "shared/HandleManager.h"
#include "types/BSAnimationGraphEvent.h"

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
class ExtraDataList;
struct LOADED_REF_DATA;
class TESObjectCELL;
namespace BGSInventoryListEvent {
    struct Event;
}
template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;

// shared/tesforms/world/tesobjectrefr.h:367  (size 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    float GetScale() const;
};

// The 16-byte aligned point; its copy and add use the full SSE register.
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; }
    NiPoint3A(const NiPoint3A& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; }
    NiPoint3A& operator=(const NiPoint3A& arPoint) { _mm_store_ps(&x, _mm_load_ps(&arPoint.x)); return *this; }
    NiPoint3A& operator+=(const NiPoint3A& arPoint) { _mm_store_ps(&x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&arPoint.x))); return *this; }

    float w;
};

class NiMatrix3
{
public:
    NiPoint3 operator*(const NiPoint3& pt) const
    {
        // the point's components are copied y, z, then x: the order the game's own copy of this multiply loads them (the note says so)
        float fy = pt.y;
        float fz = pt.z;
        float fx = pt.x;
        NiPoint3 result;
        result.x = m_pEntry[0][0] * fx;
        result.x += m_pEntry[1][0] * fy;
        result.x += m_pEntry[2][0] * fz;
        result.y = m_pEntry[0][1] * fx;
        result.y += m_pEntry[1][1] * fy;
        result.y += m_pEntry[2][1] * fz;
        result.z = m_pEntry[0][2] * fx;
        result.z += m_pEntry[1][2] * fy;
        result.z += m_pEntry[2][2] * fz;
        return result;
    }

    float m_pEntry[3][4];
};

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
    T& operator*() const { return *m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        enum
        {
            INDEX_MASK = (1u << 21) - 1,
            AGE_MASK = ((1u << 5) - 1) << 21,
            IN_USE_BIT = 1u << 26
        };
        unsigned int uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & INDEX_MASK;
            unsigned int uiAge = uiHandle & AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & IN_USE_BIT) || (rEntry.iBits & AGE_MASK) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace AnimationSystemUtils {
    bool GetDeltaTransform(const IAnimationGraphManagerHolder& arHolder, float afScale, float afTimeDelta,
                           NiPoint3& arDeltaVector, NiPoint3& arDeltaRotation, bool& arbInTransition);
}

namespace MovementUtils {
    void ComputeDirectionFromEulerAngles(const NiPoint3& arAngles, NiPoint3& arDirection);
}

struct IMovementState
{
    void GetCCRotation(NiMatrix3& arRotation) const;
};

extern const BSFixedString IMovementMotionDrivenControl_TypeString; // name of the agent to start

// The moved amounts (meaning of the fields inferred from use).
struct MovementData
{
    NiPoint3A Angle;           // 0x00
    NiPoint3A RotationSpeed;   // 0x10
    float fSpeed;              // 0x20
};

struct MovementHandlerOutputDataSmallDelta : MovementData
{
};

// The direction angles and speed of a movement.
struct TranslationData
{
    TranslationData(const MovementData& arData) { fSpeed = arData.fSpeed; Angle.x = arData.Angle.x; Angle.y = arData.Angle.y; Angle.z = arData.Angle.z; }

    NiPoint3A Angle;   // 0x00
    float fSpeed;      // 0x10
};

struct MovementHandlerUpdateDataSmallDelta
{
    unsigned char pad_0000[0xc4];
    float fTimeDelta;          // 0xc4
};

struct MovementHandlerAgentUpdateDataSmallDelta
{
    MovementHandlerUpdateDataSmallDelta& rUpdateData;       // 0x00
    MovementHandlerOutputDataSmallDelta& rOutputDataSoFar;  // 0x08
};

class MovementAgent
{
public:
    virtual ~MovementAgent();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8(bool abValue);

    unsigned int uiUnknown08;          // meaning unknown
    IMovementState* pMovementState;    // 0x10
};

struct IMovementHandlerAgent
{
    virtual ~IMovementHandlerAgent();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData) = 0;
};

class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent {};

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual MovementAgent* unresolved_vfunc_3(const BSFixedString& arName);
};

class MovementHandlerAgentAnimationDriven : public MovementHandlerAgent
{
public:
    struct StateData
    {
        unsigned int eTransitionState;           // 0x00
        NiPoint3 vLastDelta;      // 0x04
        NiPoint3 vLastRotationDelta;    // 0x10
        NiPoint3 vThisDelta;          // 0x1c
        NiPoint3 vThisRotationDelta;        // 0x28
    };

    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);

    StateData State;                                       // 0x20
    IMovementControllerRegisterInterface* pRegisterInterface;   // 0x58
    RefrHandle hRefr;                                      // 0x60
};

// src: PC_PDB_2019 0x140280e20
void MovementHandlerAgentAnimationDriven::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData)
{
    NiPointer<TESObjectREFR> sprefr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRefr, sprefr);
    if (sprefr)
    {
        State.vLastDelta = State.vThisDelta;
        State.vLastRotationDelta = State.vThisRotationDelta;

        NiPoint3 deltaVector = NiPoint3::ZERO;
        NiPoint3 deltaRotation = NiPoint3::ZERO;
        bool binTransition = false;
        if (AnimationSystemUtils::GetDeltaTransform(*sprefr, sprefr->GetScale(), arUpdateData.rUpdateData.fTimeDelta,
                                                    deltaVector, deltaRotation, binTransition))
        {
            NiMatrix3 rotMat;
            pMovementState->GetCCRotation(rotMat);
            State.vThisDelta = rotMat * deltaVector;
            State.vThisRotationDelta = deltaRotation;
        }

        if (State.eTransitionState == 1 && !binTransition)
        {
            MovementAgent* pagent = 0;  // Q14: the agent found through the register interface, kept for the bytes (the PDB lists no such local); 1012 B with it, 1029 B with the agent looked up twice
            if (pRegisterInterface)
                pagent = pRegisterInterface->unresolved_vfunc_3(IMovementMotionDrivenControl_TypeString);
            if (pagent)
            {
                pagent->unresolved_vfunc_8(true);
                State.eTransitionState = 2;
            }
            else
            {
                State.eTransitionState = 0;
            }
        }

        TranslationData translationSoFar(arUpdateData.rOutputDataSoFar);
        NiPoint3 resultVec;
        if (translationSoFar.fSpeed > 0.0f)
        {
            MovementUtils::ComputeDirectionFromEulerAngles(translationSoFar.Angle, resultVec);
            resultVec *= translationSoFar.fSpeed;
        }
        else
        {
            resultVec = NiPoint3::ZERO;
        }

        resultVec += deltaVector * (1.0f / arUpdateData.rUpdateData.fTimeDelta);
        translationSoFar.fSpeed = sqrtf((resultVec.x * resultVec.x
            + resultVec.y * resultVec.y + resultVec.z * resultVec.z));
        translationSoFar.Angle.x = -atan2f(resultVec.z, sqrtf((
            resultVec.x * resultVec.x + resultVec.y * resultVec.y)));
        translationSoFar.Angle.y = 0.0f;
        translationSoFar.Angle.z = atan2f(resultVec.x, resultVec.y);
        arUpdateData.rOutputDataSoFar.Angle = translationSoFar.Angle;
        arUpdateData.rOutputDataSoFar.fSpeed = translationSoFar.fSpeed;
        arUpdateData.rOutputDataSoFar.RotationSpeed += NiPoint3A(deltaRotation * (1.0f / arUpdateData.rUpdateData.fTimeDelta));
    }
}
