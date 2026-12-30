// Functions of game/ai/combat/CombatPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "AITimer.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>
#include <float.h>
#include <math.h>
#include "shared/CombatEvent.h"
#include "shared/BGSSaveGameBuffer.h"
#include "BSPathingLocation.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatController.h"
#include "BSPointerHandle.h"
#include "types/CombatObjectBase.h"
#include "ActorState.h"
#include "shared/CombatEventT.h"
#include "types/CombatEventSource.h"
#include "shared/HandleManager.h"

// @f4 0x1411db230  game/ai/combat/CombatPath.cpp:475
namespace ns_CombatPath_GetSpeedName {
// CombatPath::GetSpeedName
// src: PDB 1.10.155 (class, struct, member, method, parameter, local and enumeration names, bases, layouts,
// virtual slots and template arguments of the stand-in types; untouched ranges are gaps named by their offset)

class CombatPath;
class CombatPathController;
class CombatPathingRequest;
class BSPathingRequest;
class NiPoint3;

// src: PDB 1.10.155 (members, the constructors, the destructor, the assignment from a pointer, the conversion,
// the dereference and getPtr)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject) pOldObject->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
};


// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the low
// ten bits of the count are the references, the bits from eleven up the object's handle entry; a private
// stand-in because the shared header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, SetBitwiseNull, QIndex and QAge); the
// bodies as the game's own copies of the 21 / 5 instance have them
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}

    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};


// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the
// bodies as the game's own copies of the 21 / 5 instance have them
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;          // 00
        NiPointer<BSHandleRefObject> spPointer; // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance (0x140023740): the handle's entry gives the
// object, kept only while the entry is in use, of the handle's age, and still names that entry; a stale handle
// is cleared
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());
            if (!rEntry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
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
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (members, the constructor from a handle and its parameter, the conversion and the
// dereference, QObject)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr() : spObject(), pObject(0) {}
    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahObject, spObject);
        pObject = spObject.getPtr();
    }

    operator T*() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
    T* QObject() const { return pObject; }

    bool operator==(T* apObject) const { return pObject == apObject; }
    bool operator!=(T* apObject) const { return pObject != apObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PDB 1.10.155 (member, the constructor and its parameter, the conversion to the flag word, Check and its
// parameter)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() const { return Flags; }

    bool Check(T aFlags) const { return (Flags & aFlags) != 0; }

    T Flags;
};


// src: PDB 1.10.155 (the class template, from its instance CombatObjectT<CombatObject,
// CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> (the parameter names are ours), base,
// virtual slots 3 to 4 (overload groups in descending slot order), the size, 0x10)
template <class TCombatObj, class TCombatObjSaveLoadMgr, class TCombatObjSaveBuffer, class TCombatObjLoadBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    virtual void SaveGame(TCombatObjSaveBuffer*) const = 0;
    virtual void LoadGame(TCombatObjLoadBuffer*) = 0;
};

// src: PDB 1.10.155 (base, the size, 0x10)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: PDB 1.10.155 (bases; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
private:
    uint8_t unknown030[0xe0];
};

// src: PDB 1.10.155 (base, the virtual destructor, members; the size, 0x8)
struct IMovementInterface
{
    virtual ~IMovementInterface();
};

// src: PDB 1.10.155 (base, the virtual destructor and its slots, DoUpdatePathingRequest, UpdatePathingRequest
// and its parameter, DenormalizeSpeed and its parameter; the size, 0x8)
template <class T, template <class> class TPolicy>
class BSTSmartPointer;

struct BSTSmartPointerIntrusiveRefCount
{
    static void IncRef(BSPathingRequest* apObject);
    static void DecRef(BSPathingRequest* apObject);
};

template <class T>
struct BSTSmartPointerPolicyUnused;

struct IMovementState : public IMovementInterface
{
    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const = 0;
    virtual void DoGetPathingLocation(BSPathingLocation&) const = 0;
    virtual void DoGetLocation(NiPoint3&) const = 0;
    virtual void DoGetEulerAngles(NiPoint3&) const = 0;
    virtual float DoGetMovementSpeed() const = 0;
    virtual float DoGetAnimationSpeed() const = 0;
    virtual float DoGetCurrentSpeed() const = 0;
    virtual void DoGetRotationSpeed(NiPoint3&) const = 0;
    virtual void DoGetMovementRotation(NiPoint3&) const = 0;
    virtual bool DoGetCurrentMaxSpeeds(unsigned int&) const = 0;
    virtual float DoGetMovementRadius() const = 0;
    virtual float DoGetMovementWidth() const = 0;
    virtual float DoGetMovementLength() const = 0;
    virtual float DoGetMovementHeight() const = 0;
    virtual float DoGetMovementPitch() const = 0;
    virtual float DoGetLookingHeight() const = 0;
    virtual float DoGetPathingRadius() const = 0;
    virtual bool DoMakeDefaultMovementParameters(unsigned int&) const = 0;
    virtual unsigned int DoGetDefaultMovementParameters() const = 0;
    virtual float DoGetFlightAngleGain() const = 0;
    virtual unsigned int DoGetCharacterState() const = 0;
    virtual bool DoGetUseVelocityObstacles() const = 0;
    virtual unsigned int DoGetCollisionFilter() const = 0;
    virtual bool DoCanRotate() const = 0;
    virtual bool DoUpdatePathingRequest(const NiPointer<CombatPathingRequest>&) const = 0;
    virtual void DoGetFaceTargetSource(NiPoint3&, NiPoint3&) const = 0;
    virtual bool DoGetFaceTargetAllowRoll() const = 0;
    virtual bool DoShouldDecelerateToStop(const float, float&) const = 0;
    virtual void DoGetMaxAngles(NiPoint3&) const = 0;
    virtual void DoGetLookingLocation(NiPoint3&) const = 0;
    virtual bool DoGetSprinting() const = 0;
    virtual bool DoIsHovering() const = 0;

    float DenormalizeSpeed(float afSpeed) const;
};

// src: PDB 1.10.155 (base, the virtual destructor, GetMaxSpeed in slot 1, the size, 0x10)
class IMovementParameters
{
public:
    virtual ~IMovementParameters();
    virtual float GetMaxSpeed() const = 0;
    virtual float GetAcceleration() const = 0;
    virtual float GetDeceleration() const = 0;
    virtual float GetAngleAcceleration() const = 0;
    virtual void GetRotationSpeedMult(NiPoint3&) const = 0;
    virtual unsigned int GetType() const = 0;
    virtual void Write(unsigned int) const = 0;
    virtual void Read(unsigned int) = 0;
};

// src: PDB 1.10.155 (member, the pointer, the constructors, the destructor, GetPtr, the dereference, the
// comparison and the conversion; the size, 0x8)
template <class T, template <class> class TPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr) TPolicy<T>::IncRef(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(arPtr.pPtr)
    {
        if (pPtr) TPolicy<T>::IncRef(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr) TPolicy<T>::DecRef(pPtr);
    }

    T* GetPtr() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }
    bool operator!=(T* apObject) const { return pPtr != apObject; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

template <class T>
struct BSTIntrusiveRefCountPolicy
{
    static void IncRef(T* apObject)
    {
        _InterlockedIncrement(&apObject->uiRefCount);
    }
    static void DecRef(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
};


// src: PDB 1.10.155 (base; the size, 0x128)
class ActorMid : public TESObjectREFR
{
private:
    uint8_t unknown110[0x18];
};

// src: PDB 1.10.155 (bases; the size, 0x490)
class Actor : public ActorMid, public ActorState
{
public:
    uint8_t unknown138[0x1f0];
    CombatController* pCombatController;  // 328
    uint8_t unknown330[0x160];

    bool GetWantSprinting() const;
};

// src: PDB 1.10.155 (base, the virtual destructor, members; the size, 0x140)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest*) const;
    virtual void Write(unsigned int) const;
    virtual void Read(unsigned int);
    virtual void CheckValid() const;
    virtual void PrintDebugText(unsigned int) const;
    virtual bool UpdateRequest();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0)
            delete this;
    }

    unsigned int uiRefCount;  // 08
    unsigned char unknown00c[0xf4];
    BSTSmartPointer<IMovementParameters, BSTIntrusiveRefCountPolicy> spDefaultParameters;  // 100
    unsigned char unknown108[0x38];
};

// src: PDB 1.10.155 (base, members, the virtual destructor, UpdateRequest in slot 7, the size, 0x168)
class CombatPathingRequest : public BSPathingRequest
{
public:
    virtual bool UpdateRequest();

    unsigned char unknown140[0x28];
};

// src: PDB 1.10.155 (base, virtual slots 5 to 10 (overload groups in descending slot order), the overrides
// declared, the size, 0x18, member)
class CombatPathController : public CombatObject
{
public:
    virtual void Init(CombatPath*);
    virtual void Start(CombatPath*);
    virtual void Update(CombatPath*) = 0;
    virtual void Finish(CombatPath*);
    virtual void Fail(CombatPath*);
    virtual void Shutdown(CombatPath*);
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatPathController> spNextController;  // 10
};


// src: PDB 1.10.155 (base, the constructor and its parameters, members at their offsets, the size, 0x18)
class CombatPathStateChangeEvent : public CombatEventT<CombatPathStateChangeEvent>
{
public:
    CombatPathStateChangeEvent(Actor* apAttacker, CombatPath* apPath, unsigned int auiOldState, unsigned int auiNewState)
        : pAttacker(apAttacker), pPath(apPath), uiOldState(auiOldState), uiNewState(auiNewState)
    {
    }

    Actor* pAttacker;          // 00
    CombatPath* pPath;         // 08
    unsigned int uiOldState;   // 10
    unsigned int uiNewState;   // 14
};



// src: PDB 1.10.155 (base, members, the enumerations' names, the size, 0x40)
class CombatPath : public CombatObject
{
public:
    enum STATE
    {
        NONE = 0,
        BUILDING = 1,
        FOLLOWING = 2,
        RETRYING = 3,
        PAUSED = 4,
        COMPLETED = 5,
        FAILED = 6,
        QUEUED = 7,
        BUILT = 8,
        REQUEUING = 9,
        STATE_COUNT = 10
    };
    enum SPEED
    {
        SPEED_NONE = 0,
        SPEED_WALK = 1,
        SPEED_FAST_WALK = 2,
        SPEED_JOG = 3,
        SPEED_SLOW_RUN = 4,
        SPEED_RUN = 5,
        SPEED_FAST_RUN = 6,
        SPEED_SPRINT = 7,
        SPEED_COUNT = 8
    };
    enum DIRECTION
    {
        FORWARD = 0,
        BACKWARD = 1,
        LEFT = 2,
        RIGHT = 3,
        DIRECTION_COUNT = 4
    };

    virtual ~CombatPath();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    virtual void* GetPathDestination(unsigned int) = 0;
    virtual bool GetPathDistance(float& arfPathDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arPathLocation) const;
    virtual void SetSpeed(CombatPath::SPEED aeSpeed);
    virtual void SetSpeed(float afSpeed);
    virtual void SetAccelerationDecelerationMult(float afAccelerationMult, float afDecelerationMult);
    virtual void* GetPathRequest(unsigned int) = 0;
    virtual CombatPathingRequest* GetRequest() const = 0;
    virtual BSPathingRequest* GetPathingRequest() const = 0;
    virtual unsigned int GetPathType() const = 0;
    virtual unsigned int GetRequestType() const = 0;
protected:
    virtual void BuildRequest(CombatFlagsT<__int64> aParameters);
public:
    virtual void UpdateDestination() = 0;
    virtual void SetupDestination() = 0;
    virtual void SetupRequest() = 0;
    virtual bool StartRequest() = 0;
    virtual bool QueueRequest() = 0;
    virtual bool BuildPath() = 0;
    virtual CombatPathingRequest* CreateRequest() = 0;
    virtual CombatPathingRequest* CloneRequest() = 0;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void Repath();
    float CalculateSpeed(CombatPath::SPEED aeSpeed) const;
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    void Fail();
    void StopMoving(float afDecelerationMult);
    bool StartRetryWaitTimer();
    void SetState(CombatPath::STATE aeState);
    STATE QState() const { return eState; }

protected:
    void GetSpeedName(char* apSpeedName, unsigned int auiLength) const;
    void UpdateRequest();
    bool UpdateCurrentRequest();
    bool CanRetryPath() const;
    void RetryPath();

public:
    static const float DEFAULT_RADIUS;
    static const float SMALL_RADIUS;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 10
    CombatPath::STATE eState;                                      // 14
    CombatPath::STATE eLastState;                                  // 18
    CombatPath::SPEED eSpeed;                                      // 1c
    AITimer RetryTimer;                                            // 20
    AITimer WaitTimer;                                             // 28
    NiPointer<CombatPathController> spPathController;              // 30
    CombatFlagsT<int> Flags;                                       // 38
};

// The speed names indexed by CombatPath::SPEED (src: PDB 1.10.155): the table at 0x1437efc80 with no name in
// the shared map, read through its placeholder
extern const char* pCombatPathSpeedNameArray[];

// src: PC_PDB_2019 0x1411db230
void CombatPath::GetSpeedName(char* apSpeedName, unsigned int auiLength) const
{
    strcpy_s(apSpeedName, auiLength, "NONE");
    CombatHandlePtr<Actor> spactor(hActor);
    NiPointer<CombatPathingRequest> spRequest;  // Q14: the current pathing request, kept for the bytes (the PDB lists no such local); 501 B as written (the game's size); the direct-construction form is also 501 B but 28 bytes differ
    spRequest = GetRequest();
    if (!spRequest)
        return;
    if (spactor.spObject.getPtr() && spactor.spObject.getPtr()->GetWantSprinting())
    {
        strcpy_s(apSpeedName, auiLength, "SPRINTING");
        return;
    }
    if (!spactor.spObject.getPtr())
        return;
    float fCurrentSpeed;
    if (spRequest->spDefaultParameters.GetPtr())
    {
        fCurrentSpeed = spactor.spObject.getPtr()->DenormalizeSpeed(spRequest->spDefaultParameters->GetMaxSpeed());
    }
    else
        fCurrentSpeed = 0.0f;
    for (int iSpeed = SPEED_RUN; iSpeed >= SPEED_NONE; --iSpeed)
    {
        float fSpeed = CalculateSpeed(static_cast<SPEED>(iSpeed));
        if (fabsf(fCurrentSpeed - fSpeed) < 1.0f)
        {
            strcpy_s(apSpeedName, auiLength, pCombatPathSpeedNameArray[iSpeed]);
            return;
        }
        if (fCurrentSpeed > fSpeed)
        {
            strcpy_s(apSpeedName, auiLength, pCombatPathSpeedNameArray[iSpeed]);
            strcat_s(apSpeedName, auiLength, "/");
            strcat_s(apSpeedName, auiLength, pCombatPathSpeedNameArray[iSpeed + 1]);
            return;
        }
    }
}
}   // namespace ns_CombatPath_GetSpeedName
