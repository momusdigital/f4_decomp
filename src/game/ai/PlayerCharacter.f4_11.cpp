// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "types/BGSEntryPointFunctionDataActivateChoice.h"

// @f4 0x140eba720  game/ai/PlayerCharacter.cpp:4234
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
// The shared header's own switch: it declares the array base's constructor and destructor, which the game's code
// calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140eba720 (function name, parameter and local names)
// src: PDB 1.10.155 (class, base, member, method, parameter and enumerator names, layouts, virtual slots)

// src: PDB 1.10.155 (enumerator)
enum ENUM_FORM_ID
{
    ACHR_ID = 0x41
};

// src: PDB 1.10.155 (enumerators)
enum GUN_STATE
{
    GUN_STATE_NONE = 0,
    GUN_STATE_RELAXED = 1,
    GUN_STATE_DOWN = 2,
    GUN_STATE_ALERT = 3,
    GUN_STATE_RELOADING = 4,
    GUN_STATE_READY = 5,
    GUN_STATE_SIGHTED = 6,
    GUN_STATE_FIRING = 7,
    GUN_STATE_FIRING_SIGHTED = 8,
    GUN_STATE_COUNT = 9
};

// src: PDB 1.10.155 (members, Initialize, Deallocate; Initialize with the body of the game's own copy 0x14000e110,
// QBuffer with the bodies of its copies 0x14000e7d0); a private stand-in until include/ has it
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QBuffer and Deallocate); the union's byte view is not used
// here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the constructor, the destructor and Clear with
// its parameter); the inline members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (the base, the default constructor); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Release and its parameter, with the body of the game's own copy 0x1400124b0)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the destructor); the destructor with the body of the game's own copy 0x140010c50
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (base, the virtual destructor in slot 0; the size, 0x10); a private stand-in until include/ has it
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

class Actor;

// src: PDB 1.10.155 (the virtual destructor, member, IsActor; the size, 0x20); IsActor with the body of the game's own
// copy 0x140024320; the other slots of the form and its component base by their offset (slot 1 as unknownVirtual008,
// the name of the field at 08)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unknown190();
    virtual void unknown198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();

    Actor* IsActor();

private:
    uint8_t unknown008[0x12];
    unsigned char cFormType;
    uint8_t unknown01B[0x5];
};



// src: PDB 1.10.155 (bases, IsDead in slot 192 and its parameter; the size, 0x110); its other slots by their offset
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual bool IsDead(bool abNotEssential) const;
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();

private:
    uint8_t unknown030[0xE0];
};


// src: PDB 1.10.155 (the virtual destructor)
class IMovementState
{
public:
    virtual ~IMovementState();
};

// src: PDB 1.10.155 (base, the second state word's members, QGunState and QGunSighted); QGunState and QGunSighted with
// the bodies of the game's own copies 0x1404de8b0 and 0x1404de890; a private stand-in until include/ has it
class ActorState : public IMovementState
{
public:
    GUN_STATE QGunState() const { return static_cast<GUN_STATE>(nGunState); }
    bool QGunSighted() const { return QGunState() == GUN_STATE_SIGHTED || QGunState() == GUN_STATE_FIRING_SIGHTED; }

private:
    uint8_t unknown008[0x4];
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

// src: PDB 1.10.155 (bases, GetCanDoFavor and its parameter); a private stand-in until include/ has it
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool GetCanDoFavor(bool abWhileDown) const;
};

inline Actor* TESForm::IsActor()
{
    if (cFormType == ACHR_ID)
        return static_cast<Actor*>(this);
    return 0;
}

// src: PDB 1.10.155 (members, the constructor from an object and its instance data; the destructor is the compiler's);
// a private stand-in until include/ has it
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};


// src: PDB 1.10.155 (the entry point used here, HandleEntryPoint and its parameters); a private stand-in until include/
// has it
class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        ACTIVATE = 14
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

// src: PDB 1.10.155 (base, CanActivateAtADistance and its parameter); a private stand-in until include/ has it
class PlayerCharacter : public Actor
{
public:
    bool CanActivateAtADistance(TESObjectREFR* apPickRef);
};

// Whether the player can activate the picked reference from a distance: an actor that can do the player a favour can;
// a living actor can while the player's gun is sighted, if the activate perk entry point offers a choice for it.
bool PlayerCharacter::CanActivateAtADistance(TESObjectREFR* apPickRef)
{
    Actor* pickActor = apPickRef ? apPickRef->IsActor() : 0;
    if (pickActor)
    {
        if (pickActor->GetCanDoFavor(true))
            return true;
        if (!pickActor->IsDead(true) && QGunSighted())
        {
            BSTSmallArray<BGSEntryPointFunctionDataActivateChoice*, 4> ActivateChoiceListA;
            float fskipDefault = 0.0f;
            BGSObjectInstance pickRefInstance(apPickRef, 0);
            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ACTIVATE, this, &pickRefInstance, &ActivateChoiceListA, apPickRef,
                                            &fskipDefault);
            return ActivateChoiceListA.size != 0;
        }
    }
    return false;
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
