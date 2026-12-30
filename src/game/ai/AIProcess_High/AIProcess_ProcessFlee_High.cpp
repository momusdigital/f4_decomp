// src: PC_PDB_2019 0x140e503b0 (function name, local names)
// src: PDB 1.10.155 (class, base, member, method, parameter and enumerator names, layouts)
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "OBJ_REFR.h"
#include "AITimer.h"
#include "BSFixedString.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <intrin.h>
#include "types/ActorMover.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocation.h"
#include "types/ActorPackageData.h"
#include "BSSimpleList.h"
#include "types/BGSAction.h"
#include "types/BGSDialogueBranch.h"
#include "types/BSPathingAvoidNode.h"
#include "BSTArray.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BGSListForm.h"
#include "types/CachedValues.h"

// Private stand-ins until include/ has the types.

class Actor;
class AIProcess;
class CombatController;
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
class HandleManager;
struct ObjectstoAcquire;
struct Owner;
class TESPackage;

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_0 = 0 };
enum PACK_TARG_TYPE { PACK_TARG_TYPE_0 = 0, PACK_TARG_TYPE_3 = 3 };
enum PACK_LOC_TYPE { PACK_LOC_TYPE_3 = 3 };
enum PROCESS_TYPE { PROCESS_TYPE_3 = 3 };

// src: PDB 1.10.155 (the typed handle: its copy constructor makes it a class passed and returned through memory)
template <class THandleObject, class THandleType>
class BSPointerHandle : public THandleType
{
public:
    BSPointerHandle();
    BSPointerHandle(const BSPointerHandle& aRhs) { CopyFrom(aRhs); }
    void CopyFrom(const BSPointerHandle& aRhs) { SetBits(aRhs.GetBits()); }
    unsigned int GetBits() const { return this->iBits; }
    void SetBits(unsigned int auiBits) { this->iBits = auiBits; }
    bool IsValid() const { return GetBits() != 0; }
};
extern const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > BSUntypedPointerHandle_21_5_hNull;   // the null handle
// Q14: the typed handle's default constructor copies the null handle (inline in the engine).
template <class THandleObject, class THandleType>
inline BSPointerHandle<THandleObject, THandleType>::BSPointerHandle() { SetBits(BSUntypedPointerHandle_21_5_hNull.GetBits()); }

// src: PDB 1.10.155 (the magic target base: its virtual table and fields, size 0x18)
class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint64_t unk008;
    uint64_t unk010;
};

// src: PDB 1.10.155 (the running package, size 0x30)
class ActorPackage
{
public:
    BSSpinLock PackageLock;   // 0x0
    TESPackage* pPackage;   // 0x8
    ActorPackageData* pData;   // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hTarget;   // 0x18
    int iCurrentProcedureIndex;   // 0x1c
    float fPackageStartTime;   // 0x20
    unsigned int iModifiedPackageFlag;   // 0x24
    unsigned short iModifiedInterruptFlag;   // 0x28
    unsigned char ucActorPackageFlags;   // 0x2a
    unsigned char ucPreferredSpeed;   // 0x2b
};

#include "NiPointer.h"

class HandleManager
{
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

template<class T, class Manager>
class BSPointerHandleManagerInterface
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

    // The look-up through a handle it may clear; a stale handle is cleared.
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }

    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
};

// Q14: stand-in for the engine's handle smart pointer: a NiPointer filled by the handle look-up.
template <class Manager> class BSPointerHandleSmartPointer;
template <> class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle = BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >()) : NiPointer<TESObjectREFR>()
    {
        Resolve(arHandle);
    }
    ~BSPointerHandleSmartPointer() {}
    void Resolve(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, *this);
    }
    void Assign(const NiPointer<TESObjectREFR>& arPtr)
    {
        NiPointer<TESObjectREFR>::operator=(arPtr);
    }
    BSPointerHandleSmartPointer& operator=(const NiPointer<TESObjectREFR>& arPtr)
    {
        Assign(arPtr);
        return *this;
    }
    TESObjectREFR* Get() const { return m_pObject; }
    bool IsNull() const { return Get() == 0; }
    bool operator!() const { return IsNull(); }
    operator TESObjectREFR*() const { return Get(); }
    TESObjectREFR* operator->() const { return Get(); }
};


// src: PDB 1.10.155 (the bound object's virtuals up to the slot this function calls)
class TESObjectREFR;
class DoorTeleportData;
class TESBoundObject
{
public:
virtual ~TESBoundObject();
virtual void unknown008(); virtual void unknown010(); virtual void unknown018(); virtual void unknown020();
virtual void unknown028(); virtual void unknown030(); virtual void unknown038(); virtual void unknown040();
virtual void unknown048(); virtual void unknown050(); virtual void unknown058(); virtual void unknown060();
virtual void unknown068(); virtual void unknown070(); virtual void unknown078(); virtual void unknown080();
virtual void unknown088(); virtual void unknown090(); virtual void unknown098(); virtual void unknown0a0();
virtual void unknown0a8(); virtual void unknown0b0(); virtual void unknown0b8(); virtual void unknown0c0();
virtual void unknown0c8(); virtual void unknown0d0(); virtual void unknown0d8(); virtual void unknown0e0();
virtual void unknown0e8();
virtual bool unknown0f0();
virtual void unknown0f8(); virtual void unknown100(); virtual void unknown108(); virtual void unknown110();
virtual void unknown118(); virtual void unknown120(); virtual void GetMustUpdate(); virtual void SetOnLocalMap();
virtual void GetIgnoredBySandbox(); virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound();
virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject();
virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater(); virtual void unknown190();
virtual TESObjectREFR* unknown198();
};

// src: PDB 1.10.155 (TESObjectREFR's fields and methods; its further virtual slots named by offset)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
virtual void unknown250(); virtual void unknown258(); virtual void unknown260(); virtual void unknown268();
virtual void unknown270(); virtual void unknown278(); virtual void unknown280(); virtual void unknown288();
virtual void unknown290(); virtual void unknown298(); virtual void unknown2a0(); virtual void unknown2a8();
virtual void unknown2b0(); virtual void unknown2b8(); virtual void unknown2c0(); virtual void unknown2c8();
virtual void unknown2d0(); virtual void unknown2d8(); virtual void unknown2e0(); virtual void unknown2e8();
virtual void unknown2f0(); virtual void unknown2f8(); virtual void unknown300();
virtual void unknownVirtual308();
virtual void unknown310(); virtual void unknown318(); virtual void unknown320(); virtual void unknown328();
virtual void unknown330(); virtual void unknown338(); virtual void unknown340();
virtual NiPoint3 unknown348();
virtual void unknown350(); virtual void unknown358(); virtual void unknown360(); virtual void unknown368();
virtual void unknown370(); virtual void unknown378(); virtual void unknown380(); virtual void unknown388();
virtual void unknown390(); virtual void unknown398(); virtual void unknown3a0(); virtual void unknown3a8();
virtual void unknown3b0(); virtual void unknown3b8(); virtual void unknown3c0(); virtual void unknown3c8();
virtual void unknown3d0(); virtual void unknown3d8(); virtual void unknown3e0(); virtual void unknown3e8();
virtual void unknown3f0(); virtual void unknown3f8(); virtual void unknown400(); virtual void unknown408();
virtual void unknown410(); virtual void unknown418(); virtual void unknown420(); virtual void unknown428();
virtual void unknown430(); virtual void unknown438();
virtual void unknown440(bool abArg, bool abArg2);
virtual void unknown448(); virtual void unknown450(); virtual void unknown458(); virtual void unknown460();
virtual void unknown468(); virtual void unknown470(); virtual void unknown478(); virtual void unknown480();
virtual void unknown488(); virtual void unknown490(); virtual void unknown498(); virtual void unknown4a0();
virtual void unknown4a8(); virtual void unknown4b0(); virtual void unknown4b8(); virtual void unknown4c0();
virtual void unknown4c8(); virtual void unknown4d0(); virtual void unknown4d8(); virtual void unknown4e0();
virtual void unknown4e8(); virtual void unknown4f0(); virtual void unknown4f8(); virtual void unknown500();
virtual void unknown508(); virtual void unknown510(); virtual void unknown518(); virtual void unknown520();
virtual void unknown528(); virtual void unknown530(); virtual void unknown538(); virtual void unknown540();
virtual void unknown548(); virtual void unknown550(); virtual void unknown558(); virtual void unknown560();
virtual void unknown568(); virtual void unknown570();
virtual void unknown578(bool abArg);
virtual void unknown580(); virtual void unknown588(); virtual void unknown590(); virtual void unknown598();
virtual void unknown5a0(); virtual void unknown5a8(); virtual void unknown5b0(); virtual void unknown5b8();
virtual void unknown5c0(); virtual void unknown5c8(); virtual void unknown5d0(); virtual void unknown5d8();
virtual void unknown5e0(); virtual void unknown5e8(); virtual void unknown5f0(); virtual void unknown5f8();
virtual bool unknown600(bool abArg) const;
virtual void unknown608(); virtual void unknown610(); virtual void unknown618(); virtual void unknown620();
virtual void unknown628(); virtual void unknown630();
virtual float unknown638();
virtual void unknown640(); virtual void unknown648();
virtual void unknown650(NiPoint3* apLocation, bool abArg);
virtual void unknown658();
virtual void unknown660(bool abArg, bool abArg2);
virtual void unknown668(); virtual void unknown670(); virtual void unknown678(); virtual void unknown680();
virtual void unknown688(); virtual void unknown690(); virtual void unknown698(); virtual void unknown6a0();
virtual void unknown6a8(); virtual void unknown6b0(); virtual void unknown6b8(); virtual void unknown6c0();
virtual void unknown6c8(); virtual void unknown6d0(); virtual void unknown6d8(); virtual void unknown6e0();
virtual void unknown6e8(); virtual void unknown6f0(); virtual void unknown6f8(); virtual void unknown700();
virtual void unknown708(); virtual void unknown710(); virtual void unknown718(); virtual void unknown720();
virtual void unknown728(); virtual void unknown730(); virtual void unknown738(); virtual void unknown740();
virtual void unknown748(); virtual void unknown750(); virtual void unknown758(); virtual void unknown760();
virtual void unknown768(); virtual void unknown770(); virtual void unknown778(); virtual void unknown780();
virtual void unknown788(); virtual void unknown790(); virtual void unknown798(); virtual void unknown7a0();
virtual void unknown7a8(); virtual void unknown7b0(); virtual void unknown7b8(); virtual void unknown7c0();
virtual void unknown7c8(); virtual void unknown7d0(); virtual void unknown7d8(); virtual void unknown7e0();
virtual void unknown7e8();
virtual bool unknown7f0();
virtual void unknown7f8(); virtual void unknown800();
    TESWorldSpace* GetWorldspace();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > GetHandle();
    DoorTeleportData* GetTeleport() const;
    float GetDistanceSqFromReference(const TESObjectREFR* apReference, bool abArg1, bool abArg2, bool abArg3) const;
    static void MoveRefToNewSpace(TESObjectREFR* apReference, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace);

    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    TESObjectCELL* GetParentCell() const { return pParentCell; }
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefrHandle;

// src: PDB 1.10.155 (the actor state: virtual slots named by offset, the movement bit-fields)
class ActorState
{
public:
virtual ~ActorState();
virtual void unknown008(); virtual void unknown010(); virtual void unknown018(); virtual void unknown020();
virtual void unknown028(); virtual void unknown030(); virtual void unknown038(); virtual void unknown040();
virtual void unknown048(); virtual void unknown050(); virtual void unknown058(); virtual void unknown060();
virtual void unknown068(); virtual void unknown070(); virtual void unknown078(); virtual void unknown080();
virtual void unknown088(); virtual void unknown090(); virtual void unknown098(); virtual void unknown0a0();
virtual void unknown0a8(); virtual void unknown0b0(); virtual void unknown0b8(); virtual void unknown0c0();
virtual void unknown0c8(); virtual void unknown0d0(); virtual void unknown0d8(); virtual void unknown0e0();
virtual void unknown0e8(); virtual void unknown0f0(); virtual void unknown0f8(); virtual void unknown100();
virtual void unknown108(); virtual void unknown110(); virtual void unknown118();
virtual unsigned int unknown120() const;

    unsigned int nMoveMode : 14;   // 0x8
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int uiMoreStateBits;   // 0xc
};

class TESRace
{
public:
    // Q14: the race flags' bit-number test (inline in the engine).
    bool GetRaceFlag(unsigned int auiBit) const { return (uiRaceFlags >> auiBit) & 1; }
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    unsigned int uiRaceFlags;   // 0x1a0
};

class TESObjectCELL
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    bool IsInterior() const { return (cCellFlags & 1) != 0; }
    unsigned char cCellFlags;   // 0x40
    uint8_t unk041;
    uint16_t sCellGameFlags;
    uint32_t unk044;
};

class TESWorldSpace;
class IMovementParameters;
class PathingRequest;
class PathingRequestFlee;

template<class T> struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apObject) { if (apObject) apObject->IncRef(); return apObject; }
    static void DeleteObject(T* apObject) { delete apObject; }
    static void Release(T* apObject) { if (apObject && apObject->DecRef() == 0) DeleteObject(apObject); }
};

template<class T, template<class> class Traits = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pPtr(apObject) { TryAttach(); }
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(arRhs.pPtr) { TryAttach(); }
    template<class U> BSTSmartPointer(const BSTSmartPointer<U, Traits>& arRhs) : pPtr(arRhs.pPtr) { TryAttach(); }
    ~BSTSmartPointer() { TryDetach(); }
    void TryAttach() { if (pPtr) Traits<T>::Acquire(pPtr); }
    void TryDetach() { if (pPtr) Traits<T>::Release(pPtr); }
    static void DetachPtr(T* apObject) { if (apObject) Traits<T>::Release(apObject); }
    static T* AttachPtr(T* apObject) { return Traits<T>::Acquire(apObject); }
    void Assign(T* apObject)
    {
        if (apObject != Get())
        {
            T* pOld = pPtr;
            pPtr = AttachPtr(apObject);
            DetachPtr(pOld);
        }
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (arRhs.pPtr != pPtr)
        {
            T* pOld = pPtr;
            pPtr = AttachPtr(arRhs.pPtr);
            DetachPtr(pOld);
        }
        return *this;
    }
    template<class U> BSTSmartPointer& operator=(const BSTSmartPointer<U, Traits>& arRhs)
    {
        T* pOld = pPtr;
        pPtr = arRhs.pPtr;
        TryAttach();
        DetachPtr(pOld);
        return *this;
    }
    BSTSmartPointer& operator=(T* apObject) { Assign(apObject); return *this; }
    T* Get() const { return pPtr; }
    T* operator->() const { return Get(); }

    T* pPtr;
};

// src: PDB 1.10.155 (the reference-counted avoid-node array: its release is out of line)
template<class T, class Allocator> class BSTArrayRefCounted
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }   // Q14: the array's intrusive count, written through its field
    void DecRefCount();

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    unsigned int uiRefCount;   // 0x18
};

class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>
{
};


class IMovementParameters
{
public:
    virtual ~IMovementParameters();
    unsigned int IncRef() { return static_cast<unsigned int>(_InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount))); }
    unsigned int DecRef() { return static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount))); }
    unsigned int uiRefCount;   // 0x8
};

class BSPathingLocation
{
public:
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arRhs);

    NiPoint3 Location;   // 0x0
    const BSNavmeshInfo* pNavMesh;   // 0x10
    const void* pNavMeshes;   // 0x18
    BSPathingCell* spCell;   // 0x20
    unsigned short usTriangle;   // 0x28
    unsigned char uiFlags;   // 0x2a
    void SetFlag(unsigned char aucBit) { uiFlags |= aucBit; }
    void SetClientData(unsigned char aucBit) { uiClientData |= aucBit; }
    void ClearClientData(unsigned char aucBit) { uiClientData &= static_cast<unsigned char>(~aucBit); }
    unsigned char uiClientData;   // 0x2b
};

// src: PDB 1.10.155 (the pathing request; fields this function touches named by offset)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    void SetDestination(const BSPathingLocation& arLocation);
    void SetActorAvoidanceParametersAllActors();
    void SetStartRadius(float afRadius) { fStartRadius = afRadius; kStart.ClearClientData(2); kStart.SetClientData(1); }
    void SetDoorMode(bool abCanOpenDoors) { uiDoorMode = static_cast<unsigned int>(abCanOpenDoors) | 2; }
    void SetRequestFlag(unsigned short ausFlag) { usRequestFlags |= ausFlag; }
    void SetTraversalFlags(unsigned char aucFlags) { ucTraversalFlags = aucFlags; }
    // Q14: the start location replaced with its client bits kept (inline in the engine).
    void SetStartLocation(const BSPathingLocation& arLocation)
    {
        unsigned char ucClientData = kStart.uiClientData;
        kStart = arLocation;
        kStart.uiClientData = ucClientData;
    }

    unsigned int IncRef() { return static_cast<unsigned int>(_InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount))); }
    unsigned int DecRef() { return static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount))); }
    unsigned int uiRefCount;   // 0x8
    uint32_t unk00c;
    BSPathingLocation kStart;   // 0x10
    float fStartRadius;   // 0x40
    uint32_t unk044;
    uint64_t unk048;
    uint64_t unk050;
    BSPathingLocation kGoal;   // 0x58
    uint32_t unk088;
    float fGoalRadius;   // 0x8c
    uint64_t unk090;
    NiPointer<BSPathingAvoidNodeArray> spAvoidNodes;   // 0x98
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint16_t unk0b8;
    unsigned short usRequestFlags;   // 0xba
    uint32_t unk0bc;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    unsigned int uiPad0 : 2;   // 0xd8
    unsigned int uiDoorMode : 2;
    unsigned int uiRest : 28;
    unsigned char ucTraversalFlags;   // 0xdc
    uint8_t unk0dd;
    uint16_t unk0de;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    BSTSmartPointer<IMovementParameters> spParameters;   // 0x100
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
};

void* AllocateDefaultAlignedBytes(size_t auiSize);

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();
    static void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }
};

class PathingRequestFlee : public PathingRequest
{
public:
    PathingRequestFlee();

    float fFleeDistance;   // 0x140
    uint32_t unk144;
};

class BGSWorldLocation
{
public:
    BGSWorldLocation() : Location(NiPoint3::ZERO), pWorldSpace(0) {}
    NiPoint3 Location;   // 0x0
    uint32_t unk00c;
    TESWorldSpace* pWorldSpace;   // 0x10
};

class DoorTeleportData
{
public:
    void GetTeleportWorldLocation(BGSWorldLocation& arLocation);
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
    BSPathingLocation MakePathingLocation(const BGSWorldLocation& arLocation);
};
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

class IMovementInterface
{
public:
    virtual ~IMovementInterface();
    virtual void unknown008(); virtual void unknown010(); virtual void unknown018(); virtual void unknown020();
    virtual void unknown028(); virtual void unknown030(); virtual void unknown038(); virtual void unknown040();
    virtual void unknown048(); virtual void unknown050(); virtual void unknown058(); virtual void unknown060();
    virtual void unknown068(); virtual void unknown070(); virtual void unknown078(); virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090(float* apDistance);
};

class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual void unknown008(); virtual void unknown010();
    virtual IMovementInterface* unknown018(const void* apInterfaceKey);
    unsigned int IncRef() { return static_cast<unsigned int>(_InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount))); }
    unsigned int DecRef() { return static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount))); }
    unsigned int uiRefCount;
};
extern const char IMovementQueryPathFollowing_TypeString;

// src: PDB 1.10.155 (Actor's fields and methods over TESObjectREFR, MagicTarget and ActorState)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool IsOverEncumbered() const;
    bool GetShouldAttackActor(Actor* apActor, char acArg);
    bool CanMove() const;
    bool IsKnockedOut() const;
    bool IsKnockedDown() const;
    unsigned char GetTraversalFlags() const;
    void MakeMovementParametersRun(BSTSmartPointer<IMovementParameters>& arspParameters);
    void StopMoving(float afDelay);
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& arspRequest);
    bool SetPathfindingGoal(const NiPoint3& arGoal, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, float afArg, BSPathingAvoidNodeArray* apAvoidNodes);
    // Q14: the actor flags' bit-number test (NiTFlags, inline in the engine).
    bool GetActorFlag(unsigned int auiBit) const { return (m_uFlags >> auiBit) & 1; }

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
    uint64_t unk1a8;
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
    unsigned int m_uFlags;   // 0x2d0
    uint32_t fUpdateTargetTimer;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t pSelectedPower;
    TESRace* GetRace() const { return pRace; }
    TESRace* pRace;   // 0x418
    uint64_t pPerks;
    uint64_t spBiped_pPtr;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
};

class PlayerCharacter : public Actor
{
public:
    bool IsImportantConversationRunning();

    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t pSinksA_pBuffer;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t CrimeGoldMap_pTerminator;
    uint64_t unk658;
    uint64_t CrimeGoldMap_pTable;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t StolenItemValueMap_pTerminator;
    uint64_t unk688;
    uint64_t StolenItemValueMap_pTable;
    uint64_t unk698;
    uint64_t unk6a0;
    uint64_t unk6a8;
    uint64_t unk6b0;
    uint64_t unk6b8;
    uint64_t unk6c0;
    uint64_t unk6c8;
    uint64_t unk6d0;
    uint64_t unk6d8;
    uint64_t FactionOwnerFriendsMap_pTerminator;
    uint64_t unk6e8;
    uint64_t FactionOwnerFriendsMap_pTable;
    uint64_t unk6f8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t CurrentMapMarkers_pBuffer;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t VelocityArray_pBuffer;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t RunesCast_pBuffer;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t pAnimationImageSpaceModifierA_pBuffer;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t pAnimationImageSpaceInstanceA_pBuffer;
    uint64_t unk7a0;
    uint64_t unk7a8;
    uint64_t PlayerLights_pBuffer;
    uint64_t unk7b8;
    uint64_t unk7c0;
    uint64_t listQuestLog_m_item;
    uint64_t listQuestLog_m_pkNext;
    uint64_t listObjectives_pBuffer;
    uint64_t unk7e0;
    uint64_t unk7e8;
    uint64_t unk7f0;
    uint64_t unk7f8;
    uint64_t unk800;
    uint64_t QuestTargets_pTerminator;
    uint64_t unk810;
    uint64_t QuestTargets_pTable;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t CurrentSayOnceInfosMap_pTerminator;
    uint64_t unk840;
    uint64_t CurrentSayOnceInfosMap_pTable;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t CurrentSpeechRepeatMap_pTerminator;
    uint64_t unk870;
    uint64_t CurrentSpeechRepeatMap_pTable;
    uint64_t unk880;
    uint64_t DroppedRefList_m_pkNext;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t RandomDoorSpaceMap_m_ppkHashTable;
    uint64_t unk8a8;
    uint64_t pCachedWorldspace;
    uint64_t unk8b8;
    uint64_t unk8c0;
    uint64_t unk8c8;
    uint64_t unk8d0;
    uint64_t unk8d8;
    uint64_t unk8e0;
    uint64_t kQueuedTargetLoc_pWorld;
    uint64_t kQueuedTargetLoc_pInterior;
    uint64_t kQueuedTargetLoc_pTransitionTel;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t kQueuedTargetLoc_pWalkThroughDoor;
    uint64_t kQueuedTargetLoc_pfnArrivalFunc;
    uint64_t kQueuedTargetLoc_iArrivalFuncData;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t QueuedFlightLoc_pWorld;
    uint64_t QueuedFlightLoc_pInterior;
    uint64_t QueuedFlightLoc_pTransitionTel;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t QueuedFlightLoc_pWalkThroughDoor;
    uint64_t QueuedFlightLoc_pfnArrivalFunc;
    uint64_t QueuedFlightLoc_iArrivalFuncData;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9a0;
    uint64_t unk9a8;
    uint64_t unk9b0;
    uint64_t unk9b8;
    uint64_t pFlightMountPathingSolution;
    uint64_t pFlightMountPreloadCell;
    uint64_t unk9d0;
    uint64_t RumorTopicInfoList_pBuffer;
    uint64_t unk9e0;
    uint64_t unk9e8;
    uint64_t unk9f0;
    uint64_t pClosestConversation;
    uint64_t pAIConversationRunning;
    uint64_t unka08;
    uint64_t unka10;
    uint64_t unka18;
    uint64_t spIronsightsDOFInstance_m_pObject;
    uint64_t pCurrentPrisonFaction;
    uint64_t unka30;
    uint64_t spAutoAimDebugSphere_m_pObject;
    uint64_t pCurrHolotape;
    uint64_t unka48;
    uint64_t unka50;
    uint64_t unka58;
    uint64_t unka60;
    uint64_t unka68;
    uint64_t unka70;
    uint64_t unka78;
    uint64_t unka80;
    uint64_t unka88;
    uint64_t unka90;
    uint64_t unka98;
    uint64_t unkaa0;
    uint64_t unkaa8;
    uint64_t unkab0;
    uint64_t unkab8;
    uint64_t unkac0;
    uint64_t unkac8;
    uint64_t unkad0;
    uint64_t unkad8;
    uint64_t unkae0;
    uint64_t unkae8;
    uint64_t unkaf0;
    uint64_t unkaf8;
    uint64_t unkb00;
    uint64_t unkb08;
    uint64_t unkb10;
    uint64_t unkb18;
    uint64_t unkb20;
    uint64_t unkb28;
    uint64_t unkb30;
    uint64_t GrabSpringA_pBuffer;
    uint64_t unkb40;
    uint64_t unkb48;
    uint64_t unkb50;
    uint64_t unkb58;
    uint64_t unkb60;
    uint64_t unkb68;
    uint64_t sp1stPersonBipedAnim_pPtr;
    uint64_t sp1stPerson3D_m_pObject;
    uint64_t p1stPersonTorso;
    uint64_t p1stPersonEye;
    uint64_t unkb90;
    uint64_t unkb98;
    uint64_t unkba0;
    uint64_t unkba8;
    uint64_t unkbb0;
    uint64_t unkbb8;
    uint64_t unkbc0;
    uint64_t pPlayerMarkerPath;
    uint64_t unkbd0;
    uint64_t pDefaultClass;
    uint64_t unkbe0;
    uint64_t unkbe8;
    uint64_t unkbf0;
    uint64_t unkbf8;
    uint64_t pPendingPoison;
    uint64_t iLastPlayingTimeUpdate;
    uint64_t iTotalPlayingTime;
    uint64_t unkc18;
    uint64_t pLastKnownGoodLocation;
    uint64_t sp1stPersonLight_m_pObject;
    uint64_t sp3rdPersonLight_m_pObject;
    uint64_t spPipboyLight_m_pObject;
    uint64_t spNiPipboyLight_m_pObject;
    uint64_t unkc48;
    uint64_t unkc50;
    uint64_t unkc58;
    uint64_t unkc60;
    uint64_t unkc68;
    uint64_t spTargeted3D_m_pObject;
    uint64_t pCombatGroup;
    uint64_t ActorsToDisplayOnTheHUDArray_pBuffer;
    uint64_t unkc88;
    uint64_t unkc90;
    uint64_t LastOneHandItemArray_pBuffer;
    uint64_t unkca0;
    uint64_t unkca8;
    uint64_t unkcb0;
    uint64_t unkcb8;
    uint64_t unkcc0;
    uint64_t pCurrentLocation;
    uint64_t unkcd0;
    uint64_t unkcd8;
    uint64_t unkce0;
    uint64_t unkce8;
    uint64_t unkcf0;
    uint64_t pResistArrestCrime;
    uint64_t pTintingData;
    uint64_t pComplexion;
    uint64_t pCharGenRace;
    uint64_t pCurrentAlchemyEffect;
    uint64_t pCurrentTemperingInventoryItem;
    uint64_t pCommandTarget;
    uint64_t pWalkThroughDoor;
    uint64_t unkd38;
    uint64_t pStimpakTarget;
    uint64_t unkd48;
    uint64_t unkd50;
    uint64_t unkd58;
    uint64_t unkd60;
    uint64_t unkd68;
    uint64_t pAllowDialogueCameraScene;
    uint64_t unkd78;
    uint64_t pWeaponAmmoRef;
    uint64_t unkd88;
    uint64_t unkd90;
    uint64_t pLastUsedPowerArmorMarkerPath;
    uint64_t pLastUsedThrownWeapon;
    uint64_t unkda8;
    uint64_t LockedTerminalsA_pBuffer;
    uint64_t unkdb8;
    uint64_t unkdc0;
    uint64_t BoneMapping1stTo3rdA_pBuffer;
    uint64_t unkdd0;
    uint64_t unkdd8;
    uint64_t unkde0;
    uint64_t unkde8;
    uint64_t unkdf0;
    uint32_t CharGenHUDMode;
    uint8_t unkdfc;
    unsigned char ucPlayerFlagsDFD;   // 0xdfd
    uint16_t unkdfe;
};

extern NiPointer<PlayerCharacter> pPlayer;

class VATS
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    int iMode;   // 0x40
    uint32_t unk044;
};
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;

class BGSSynchronizedAnimationManager
{
public:
    bool IsReferenceInSynchronizedScene(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > aRef) const;
};
extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
// Q14: the manager's singleton accessor (inline in the engine).
inline BGSSynchronizedAnimationManager* GetSynchronizedAnimationManager() { return BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager; }

class BGSDefaultObjectManager
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    BGSAction* pActionCower;
    enum DEFAULT_OBJECT { DOBJ_ACTION_COWER = 53, DOBJ_COUNT = 512 };
    BGSAction* GetDefaultObject(DEFAULT_OBJECT aeObj) const { if (aeObj >= 0 && aeObj < DOBJ_COUNT) return pActionCower; return 0; }   // 0x1c8
};

template<class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActionInput
{
public:
    enum ACTIONPRIORITY { ACTIONPRIORITY_2 = 2 };
    struct Data
    {
        float f[1];
        Data(float af = 0.0f) { f[0] = af; }
    };
protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apActor, BGSAction* apAction, TESObjectREFR* apTarget, Data aData);
public:
    virtual ~ActionInput();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
};

class TESIdleForm;
class ActionOutput
{
public:
    ActionOutput() : unk038(0), unk040(0), unk048(0), unk050(0) {}
    ~ActionOutput() {}
    bool HasResult() const { return unk040 != 0 || unk048 != 0; }
    BSFixedString strAnimEvent;
    BSFixedString strTargetAnimEvent;
    uint32_t unk038;
    TESIdleForm* unk040;
    TESIdleForm* unk048;
    uint32_t unk050;
    uint32_t unk054;
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apActor, BGSAction* apAction, TESObjectREFR* apTarget, Data aData)
        : ActionInput(aePriority, apActor, apAction, apTarget, Data(aData.f[0])), ActionOutput(), unk058(0) {}
    virtual ~BGSActionData() {}

    uint32_t unk058;
    uint32_t unk05c;
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apActor, BGSAction* apAction, TESObjectREFR* apTarget, Data aData = Data())
        : BGSActionData(aePriority, apActor, apAction, apTarget, aData) {}
    virtual ~TESActionData() {}
};

namespace BGSAnimationSystemUtils
{
    bool RunActionOnActorGetFile(Actor& arActor, TESActionData& arAction, BSFixedString& arFile, bool abArg);
}

class PackageLocation
{
public:
    TESObjectCELL* GetAsInteriorCell(Actor& arActor) const;
    PACK_LOC_TYPE GetLocType() const;
};

class PackageTarget
{
    friend class AIProcess;
public:
    int GetTargValue() const;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > GetTargReference() const;
};

// src: PDB 1.10.155 (the package fields this function reads)
class TESPackage
{
public:
    virtual ~TESPackage();
    unsigned int GetLocationRadius(Actor* apActor);
    // Q14: the package flags' bit-number test (inline in the engine).
    bool GetPackFlag(unsigned int auiBit) const { return (iPackFlags >> auiBit) & 1; }

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    unsigned int iPackFlags;   // 0x20
    unsigned char GetPackType() const { return cPackType; }
    unsigned char cPackType;   // 0x24
    uint8_t PackData_cInterruptOverrideType;
    uint16_t unk026;
    uint64_t unk028;
    uint64_t unk030;
    PackageLocation* pPackLoc;   // 0x38
    PackageTarget* pPackTarg;   // 0x40
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
};

// src: PDB 1.10.155 (the flee package)
class FleePackage : public TESPackage
{
public:
    void UpdateAvoidedRefList(Actor& arActor);
    bool ShouldShutDown();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > GetClosestAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > aActor);
    void SetRefFleeTo(TESObjectREFR* apRef);
    void SetTeleportDoor(TESObjectREFR* apDoor);
    BSPathingAvoidNodeArray* CreateAvoidNodeArray();
    bool FindTeleportDoor(Actor* apActor, TESObjectREFR* apAvoidRef);
    // Q14: the handle accessors return copies (inline in the engine).
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > GetTeleportDoor() const { return hTeleportDoor; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > GetRefFleeTo() const { return hRefFleeTo; }

    uint32_t unk0e8;
    float fFleeTimer;   // 0xec
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hTeleportDoor;   // 0xf0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hRefFleeTo;   // 0xf4
    bool bF8;   // 0xf8
    bool bF9;   // 0xf9
    bool IsFleeing() const { return bFleeing; }
    void SetFleeing(bool abVal) { bFleeing = abVal; }
    void ClearFleeTimer() { fFleeTimer *= 0.0f; }
    void AdvanceFleeTimer(float afDelta) { fFleeTimer += afDelta; }
    void StopFleeing() { SetFleeing(false); ClearFleeTimer(); }
    bool bFleeing;   // 0xfa
    bool bFB;   // 0xfb
};

struct HighProcessData
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk1a8;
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
    uint64_t pAvoidAreas;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint32_t unk368;
    float fGreetTimer;   // 0x36c
    uint64_t unk370;
    unsigned int uiFleeCount;   // 0x378
    uint32_t fUseItemTimer;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint32_t unk3e0;
    float fIdleTimer;   // 0x3e4
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    TESIdleForm* pIdle;   // 0x410
    uint64_t pTalkIdle;
    BSFixedString strIdleFile;   // 0x420
    RefrHandle hIdleTarget;   // 0x428
    uint32_t unk42c;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint8_t unk570;
    bool IsPlayCowerIdle() const { return bPlayCowerIdle; }
    void SetPlayCowerIdle(bool abVal) { bPlayCowerIdle = abVal; }
    void SetIdlePlaying(bool abVal) { bIdlePlaying = abVal; }
    bool bPlayCowerIdle;   // 0x571
    bool bIdlePlaying;   // 0x572
    uint8_t bWeaponAlertDrawn;
    uint32_t unk574;
};

enum DIALOGUE_TYPE { DIALOGUE_TYPE_3 = 3 };
enum DIALOGUE_SUBTYPE { DIALOGUE_SUBTYPE_29 = 0x1d };

struct MiddleLowProcessData;
struct MiddleHighProcessData;

// src: PDB 1.10.155 (AIProcess's fields and methods)
class AIProcess
{
public:
    private:
    void SetIdleTimer(float afTime) { if (pHigh) pHigh->fIdleTimer = afTime; }
    void ProcessFlee_High(Actor* apActor);
    public:
    void AddToProcedureIndexRunning(Actor* apActor, int aiIndex);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > GetGenericLocation() const;
    void SetActorsAnimation(Actor* apActor, int aiAnimation, bool abArg);
    bool ProcessGreet(Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubType, TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool abArg1, bool abArg2, bool abArg3, bool abArg4);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed;
    float fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    CachedValues* pCachedValues;
    int iNumberItemsActivate;
    BSSimpleList<ObjectstoAcquire*> ObjectList;
    BSSimpleList<TESObjectREFR*> GenericLocationsList;
    ObjectstoAcquire* pAcquireObject;
    ObjectstoAcquire* pSavedAcquireObject;
    float fEssentialDownTimer;
    float fDeathTime;
    float fTrackedDamage;
    TESBoundObject* pItemBeingUsed;
    AITimer fCombatDelayTimer;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hFollowTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericLocation;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericSecondLocation;
    BGSListForm* pTargetFormList;
    unsigned int CurrentSpeakingTopicID;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hPatrolLocation;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hIdleTarget;
    short sFormListNumb;
    unsigned char ucLowProcessFlags;
    unsigned char ucProcessLevel;
    bool bSkippedTimeStampForPathing;
    bool bIgnoringCombat;
    bool bEndAlarmOnActor;
    bool bEscortingPlayer;
    bool bUpdateEditorDeadModel;
    bool bEditorDeadActive;
    bool InitializingPosition;
};

extern float fFleeDistanceExterior_uValue_str;
extern float fFleeDistanceInterior_uValue_str;
extern float fFleeDoneDistanceExterior_uValue_str;
extern float fFleeDoneDistanceInterior_uValue_str;
extern float appTimer_fDelta;
extern int Main_iSceneIsComplex;
extern float fAIIdleWaitTimeComplexScene_uValue_str;
extern float fAIIdleWaitTime_uValue_str;

TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* apProcess, Actor* apActor);
bool ActorState_DoGetMoveModeBits(const ActorState& arState, unsigned short ausBits);
bool Actor_DidPathingFail(Actor* apActor);
bool Actor_IsWaitingOnPath(Actor* apActor);
bool Actor_IsPathing(Actor* apActor);
bool Actor_IsPathValid(Actor* apActor);
bool Actor_IsPathingComplete(Actor* apActor);
bool Actor_SetPathfindingFlee(Actor* apActor, const BSTSmartPointer<PathingRequestFlee>& arspRequest);
float CalcRandomIdleChatterTime(Actor* apActor);

// Q14: stand-in for the engine's inline handle creation from a reference (a released reference gives the null handle).
inline BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > CreateRefHandle(TESObjectREFR* apObject)
{
    if (apObject && (apObject->m_uiRefCount & 0x3ff) == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apObject);
}

// Q14: the form flags' bit-number test (inline in the engine).
inline bool GetFormFlag(const TESForm* apForm, unsigned int auiBit)
{
    return (apForm->iFormFlags >> auiBit) & 1;
}

// Q14: the reference's actor cast (inline in the engine).
inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > RefrSmartPointer;

// The high-process flee procedure: keep the actor running from what it avoids, path to a flee target or a
// teleport door, and cower once it is cornered or safe.
void AIProcess::ProcessFlee_High(Actor* apActor)
{
    FleePackage* pfleePackage = static_cast<FleePackage*>(AIProcess_GetPackageThatIsRunning_2(this, apActor));
    if (!pfleePackage || pfleePackage->GetPackType() != 0x16)
        return;

    pfleePackage->UpdateAvoidedRefList(*apActor);
    NiPointer<TESObjectREFR> sppackageTarget;
    if (apActor->unknown7f0())
        ActorState_DoGetMoveModeBits(*apActor, 0x400);
    if (apActor->IsOverEncumbered())
    {
        pfleePackage->StopFleeing();
        return;
    }

    bool bnoTarget = pfleePackage->bF9;
    if (!bnoTarget && pfleePackage->pPackTarg && pfleePackage->pPackTarg->GetTargReference().iBits)
    {
        RefrSmartPointer sptarget(pfleePackage->pPackTarg->GetTargReference());
        sppackageTarget = sptarget;
    }

    if ((pfleePackage->ShouldShutDown() && !apActor->GetShouldAttackActor(pPlayer, -1)) ||
        (sppackageTarget && !AsActor(sppackageTarget) &&
        (GetFormFlag(sppackageTarget, 23) || pfleePackage->IsFleeing())))
    {
        AddToProcedureIndexRunning(apActor, 1);
        return;
    }

    RefrSmartPointer spteleportDoor(pfleePackage->GetTeleportDoor());
    TESObjectCELL* pparentCell = apActor->GetParentCell();
    apActor->GetWorldspace();
    float ffleeTimer = pfleePackage->fFleeTimer;
    RefrSmartPointer pavoidRef(pfleePackage->GetClosestAvoidedRef(CreateRefHandle(apActor)));
    RefrSmartPointer spfleeToRef(pfleePackage->GetRefFleeTo());
    bool bFB = pfleePackage->bFB;
    if (!bnoTarget && !pavoidRef)
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(CreateRefHandle(sppackageTarget), pavoidRef);

    float ffleeDistance = (pparentCell && pparentCell->IsInterior()) ? fFleeDistanceInterior_uValue_str : fFleeDistanceExterior_uValue_str;
    float fsafeDistance = (pparentCell && pparentCell->IsInterior()) ? fFleeDoneDistanceInterior_uValue_str : fFleeDoneDistanceExterior_uValue_str;
    if (pfleePackage->pPackTarg && (float)pfleePackage->pPackTarg->GetTargValue() > 0.0f)
        fsafeDistance = (float)pfleePackage->pPackTarg->GetTargValue();

    bool bsafe = true;
    if ((spfleeToRef || !pavoidRef) && (pfleePackage->GetPackFlag(2) || pfleePackage->GetPackFlag(1)))
    {
        float fradius = (float)pfleePackage->GetLocationRadius(apActor);
        if (spfleeToRef && apActor->GetDistanceSqFromReference(spfleeToRef, false, false, true) >= fradius * fradius)
            pHigh->fGreetTimer = 0.0f;
        else
            bsafe = false;
    }
    if (!bsafe)
    {
        if (pfleePackage->GetPackFlag(1))
            pHigh->uiFleeCount = 0;
        apActor->StopMoving(1.0f);
        pfleePackage->SetFleeing(true);
        if (pHigh && !(apActor == pPlayer && BSTSingletonSDMBase_pinstanceS_VATS->iMode == 1) &&
            !GetSynchronizedAnimationManager()->IsReferenceInSynchronizedScene(apActor->GetHandle()))
        {
            unsigned int uisitState = apActor->unknown120();
            if ((uisitState == 0 || uisitState == 3 || uisitState == 7) && apActor->nLifeState != 6 && !apActor->GetActorFlag(31) &&
                !apActor->IsKnockedOut() && !apActor->IsKnockedDown())
            {
                RefrSmartPointer spref;
                {
                    NiPointer<TESObjectREFR> sptarget;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
                    spref = sptarget;
                }
                TESObjectREFR* pcowerTarget = pItemBeingUsed ? pItemBeingUsed->unknown198() : spref;
                if (pHigh->IsPlayCowerIdle())
                {
                    BGSAction* paction = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().GetDefaultObject(BGSDefaultObjectManager::DOBJ_ACTION_COWER);
                    TESActionData action(ActionInput::ACTIONPRIORITY_2, apActor, paction, pcowerTarget);
                    if (BGSAnimationSystemUtils::RunActionOnActorGetFile(*apActor, action, pHigh->strIdleFile, false) && action.HasResult())
                    {
                        pHigh->SetIdlePlaying(false);
                        pHigh->SetPlayCowerIdle(false);
                        float fidleTime = Main_iSceneIsComplex ? fAIIdleWaitTimeComplexScene_uValue_str : fAIIdleWaitTime_uValue_str;
                        SetIdleTimer(fidleTime);
                        pHigh->pIdle = 0;
                        pHigh->hIdleTarget = BSUntypedPointerHandle_21_5_hNull;
                    }
                    else
                    {
                        pHigh->SetPlayCowerIdle(true);
                    }
                }
            }
        }

        if (pHigh->fGreetTimer <= 0.0f && !pPlayer->IsImportantConversationRunning() && !(pPlayer->ucPlayerFlagsDFD & 0x10))
        {
            ProcessGreet(apActor, DIALOGUE_TYPE_3, DIALOGUE_SUBTYPE_29, pPlayer, 0, false, false, true, false);
            pHigh->fGreetTimer = CalcRandomIdleChatterTime(apActor);
        }
        else
        {
            pHigh->fGreetTimer -= appTimer_fDelta;
        }
        pfleePackage->AdvanceFleeTimer(appTimer_fDelta);
        if (pfleePackage->fFleeTimer >= 5.0f)
            AddToProcedureIndexRunning(apActor, 1);
        return;
    }

    if (Actor_DidPathingFail(apActor) && !Actor_IsWaitingOnPath(apActor))
    {
        apActor->unknown578(true);
        pfleePackage->SetRefFleeTo(0);
        pfleePackage->SetTeleportDoor(0);
        BSTSmartPointer<PathingRequest> sprequest;
        BSTSmartPointer<PathingRequestFlee> spfleeRequest;
        if (pfleePackage->hRefFleeTo.IsValid())
        {
            sprequest = new PathingRequest;
        }
        else
        {
            spfleeRequest = new PathingRequestFlee;
            spfleeRequest->fFleeDistance = fsafeDistance;
            spfleeRequest->kGoal.SetFlag(2);
            sprequest = spfleeRequest;
        }
        sprequest->SetTraversalFlags(apActor->GetTraversalFlags());
        sprequest->SetStartLocation(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(apActor));
        sprequest->SetStartRadius(apActor->unknown638());
        sprequest->SetDoorMode(!apActor->GetRace()->GetRaceFlag(20));
        float fgoalRadius = (float)pfleePackage->GetLocationRadius(apActor);
        sprequest->fGoalRadius = fgoalRadius > 0.0f ? fgoalRadius : 3.402823466e+38F;
        sprequest->spAvoidNodes = NiPointer<BSPathingAvoidNodeArray>(pfleePackage->CreateAvoidNodeArray());
        sprequest->SetStartRadius(apActor->unknown638());
        sprequest->SetRequestFlag(1);
        BSTSmartPointer<IMovementParameters> spparameters;
        apActor->MakeMovementParametersRun(spparameters);
        sprequest->spParameters = spparameters;
        sprequest->SetActorAvoidanceParametersAllActors();
        if (pfleePackage->hRefFleeTo.IsValid())
            apActor->SetPathfindingGoal(sprequest);
        else
            Actor_SetPathfindingFlee(apActor, spfleeRequest);
    }
    else
    {
        float fdefaultRadius = 3.402823466e+38F;   // Q14: one radius variable for the searches below
        if (pparentCell)
        {
            float favoidDistanceSq = fdefaultRadius;
            if (pavoidRef && !pavoidRef->unknown600(false) && !GetFormFlag(pavoidRef, 11))
                favoidDistanceSq = apActor->GetDistanceSqFromReference(pavoidRef, false, false, true);
            if (spfleeToRef)
            {
                Actor* pfleeToActor = AsActor(spfleeToRef);
                if (spfleeToRef->unknown600(false) || GetFormFlag(spfleeToRef, 11) ||
                    (pfleeToActor && (pfleeToActor->unknown7f0() || !pfleeToActor->CanMove())))
                    pfleePackage->SetRefFleeTo(0);
            }

            if ((favoidDistanceSq < ffleeDistance * ffleeDistance && !spteleportDoor) || (!bFB && ffleeTimer == 0.0f && pfleePackage->bF8))
            {
                bool bsearchDoor;
                if (fEssentialDownTimer <= 0.0f)
                {
                    bsearchDoor = true;
                    fEssentialDownTimer = 20.0f;
                }
                else
                {
                    fEssentialDownTimer -= appTimer_fDelta;
                    bsearchDoor = false;
                }
                if (pfleePackage->bF8)
                {
                    RefrSmartPointer spfleeTo(pfleePackage->GetRefFleeTo());
                    if (spfleeTo == pPlayer)
                        pfleePackage->SetRefFleeTo(0);
                    else if (!spfleeTo)
                    {
                        if (bsearchDoor)
                            pfleePackage->FindTeleportDoor(apActor, pavoidRef);
                        else
                            pfleePackage->SetTeleportDoor(0);
                    }
                    else
                        spfleeTo->GetWorldspace();
                }

                RefrSmartPointer spfleeDest(pfleePackage->GetRefFleeTo());
                float fdistanceRemaining = 0.0f;
                bool bpathComplete = Actor_IsPathValid(apActor);
                IMovementInterface* pinterface = apActor->QMovementControllerNPC()->unknown018(&IMovementQueryPathFollowing_TypeString);
                if (bpathComplete && pinterface)
                    pinterface->unknown090(&fdistanceRemaining);
                if (!Actor_IsPathing(apActor) || Actor_IsPathingComplete(apActor) ||
                    (bpathComplete && fdistanceRemaining > 50.0f && fdistanceRemaining < 100.0f))
                {
                    BSTSmartPointer<PathingRequest> sprequest;
                    BSTSmartPointer<PathingRequestFlee> spfleeRequest;
                    if (pfleePackage->hRefFleeTo.IsValid())
                    {
                        sprequest = new PathingRequest;
                    }
                    else
                    {
                        spfleeRequest = new PathingRequestFlee;
                        spfleeRequest->fFleeDistance = fsafeDistance;
                        spfleeRequest->kGoal.SetFlag(2);
                        sprequest = spfleeRequest;
                    }
                    sprequest->SetTraversalFlags(apActor->GetTraversalFlags());
                    sprequest->SetStartLocation(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(apActor));
                    sprequest->fStartRadius = apActor->unknown638();
                    sprequest->kStart.uiClientData &= ~2;
                    sprequest->kStart.uiClientData |= 1;
                    sprequest->SetDoorMode(!apActor->GetRace()->GetRaceFlag(20));
                    float fgoalRadius = (float)pfleePackage->GetLocationRadius(apActor);
                    sprequest->fGoalRadius = fgoalRadius > 0.0f ? fgoalRadius : fdefaultRadius;
                    sprequest->spAvoidNodes = NiPointer<BSPathingAvoidNodeArray>(pfleePackage->CreateAvoidNodeArray());
                    sprequest->fStartRadius = apActor->unknown638();
                    sprequest->kStart.uiClientData &= ~2;
                    sprequest->kStart.uiClientData |= 1;
                    sprequest->SetRequestFlag(1);
                    BSTSmartPointer<IMovementParameters> spparameters;
                    apActor->MakeMovementParametersRun(spparameters);
                    sprequest->spParameters = spparameters;
                    sprequest->SetActorAvoidanceParametersAllActors();
                    if (pfleePackage->hRefFleeTo.IsValid())
                    {
                        if (!apActor->SetPathfindingGoal(sprequest))
                            return;
                    }
                    else if (!Actor_SetPathfindingFlee(apActor, spfleeRequest))
                        return;
                }
                pfleePackage->StopFleeing();
            }
            else if (!pfleePackage->bF8)
            {
                PackageLocation* plocation = pfleePackage->pPackLoc;
                if (!plocation->GetAsInteriorCell(*apActor) && ((int)plocation->GetLocType() == 0 || (int)plocation->GetLocType() == 6))
                {
                    RefrSmartPointer spref(GetGenericLocation());
                    if (spref)
                        spref->GetWorldspace();
                }
            }
            else if (spfleeToRef)
            {
                spfleeToRef->GetWorldspace();
            }
        }

        bool bpathComplete = Actor_IsPathValid(apActor);
        float fdistanceRemaining = 0.0f;
        IMovementInterface* pinterface = apActor->QMovementControllerNPC()->unknown018(&IMovementQueryPathFollowing_TypeString);
        if (bpathComplete && pinterface)
            pinterface->unknown090(&fdistanceRemaining);
        if (!Actor_IsPathingComplete(apActor) &&
            (spteleportDoor || !bpathComplete || fdistanceRemaining <= 50.0f || fdistanceRemaining >= 100.0f))
        {
            SetActorsAnimation(apActor, 0x81, true);
            return;
        }

        RefrSmartPointer spfleeDest(pfleePackage->GetRefFleeTo());
        if (spteleportDoor)
        {
            BSTSmartPointer<PathingRequestFlee> sprequest(new PathingRequestFlee);
            sprequest->SetTraversalFlags(apActor->GetTraversalFlags());
            sprequest->SetStartLocation(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(apActor));
            sprequest->fStartRadius = apActor->unknown638();
            sprequest->kStart.uiClientData &= ~2;
            sprequest->kStart.uiClientData |= 1;
            sprequest->SetDoorMode(!apActor->GetRace()->GetRaceFlag(20));
            float fgoalRadius = (float)pfleePackage->GetLocationRadius(apActor);
            if (fgoalRadius > 0.0f)
                fdefaultRadius = fgoalRadius;
            sprequest->fGoalRadius = fdefaultRadius;
            sprequest->spAvoidNodes = NiPointer<BSPathingAvoidNodeArray>(pfleePackage->CreateAvoidNodeArray());
            DoorTeleportData* pteleport = spteleportDoor->GetTeleport();
            BGSWorldLocation teleportWorldLoc;
            pteleport->GetTeleportWorldLocation(teleportWorldLoc);
            sprequest->SetDestination(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(teleportWorldLoc));
            pfleePackage->SetTeleportDoor(0);
            sprequest->fStartRadius = apActor->unknown638();
            sprequest->kStart.uiClientData &= ~2;
            sprequest->kStart.uiClientData |= 1;
            BSTSmartPointer<IMovementParameters> spparameters;
            apActor->MakeMovementParametersRun(spparameters);
            sprequest->spParameters = spparameters;
            sprequest->SetActorAvoidanceParametersAllActors();
            if (!apActor->SetPathfindingGoal(sprequest))
                return;
        }
        else if (spfleeDest == pPlayer)
        {
            pfleePackage->SetRefFleeTo(0);
        }
        else
        {
            if (spfleeDest && apActor->GetDistanceSqFromReference(spfleeDest, false, false, true) > 25600.0f)
            {
                TESObjectCELL* pfleeCell = spfleeDest->GetParentCell();   // Q14: the cell read ahead of the world-space call
                if (!apActor->SetPathfindingGoal(spfleeDest->data.Location, pfleeCell, spfleeDest->GetWorldspace(), 0.0f, 0))
                    pfleePackage->SetRefFleeTo(0);
            }
            else
            {
                if (pHigh && !(apActor == pPlayer && BSTSingletonSDMBase_pinstanceS_VATS->iMode == 1) &&
                    !GetSynchronizedAnimationManager()->IsReferenceInSynchronizedScene(apActor->GetHandle()))
                {
                    unsigned int uisitState = apActor->unknown120();
                    if ((uisitState == 0 || uisitState == 3 || uisitState == 7) && apActor->nLifeState != 6 && !apActor->GetActorFlag(31) &&
                        !apActor->IsKnockedOut() && !apActor->IsKnockedDown())
                    {
                        RefrSmartPointer spref;
                        {
                            NiPointer<TESObjectREFR> sptarget;
                            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
                            spref = sptarget;
                        }
                        TESObjectREFR* pcowerTarget = pItemBeingUsed ? pItemBeingUsed->unknown198() : spref;
                        if (pHigh->IsPlayCowerIdle())
                        {
                            BGSAction* paction = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().GetDefaultObject(BGSDefaultObjectManager::DOBJ_ACTION_COWER);
                            TESActionData action(ActionInput::ACTIONPRIORITY_2, apActor, paction, pcowerTarget);
                            if (BGSAnimationSystemUtils::RunActionOnActorGetFile(*apActor, action, pHigh->strIdleFile, false) && action.HasResult())
                            {
                                pHigh->SetIdlePlaying(false);
                                pHigh->SetPlayCowerIdle(false);
                                float fidleTime = Main_iSceneIsComplex ? fAIIdleWaitTimeComplexScene_uValue_str : fAIIdleWaitTime_uValue_str;
                                SetIdleTimer(fidleTime);
                                pHigh->pIdle = 0;
                                pHigh->hIdleTarget = BSUntypedPointerHandle_21_5_hNull;
                            }
                            else
                            {
                                pHigh->SetPlayCowerIdle(true);
                            }
                        }
                    }
                }
                pfleePackage->SetFleeing(true);
                pfleePackage->AdvanceFleeTimer(appTimer_fDelta);
            }
        }
    }
}
