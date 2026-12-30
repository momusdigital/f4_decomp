// Functions of shared/tempeffects/BSTerrainEffect in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiObject.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "TESForm.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "shared/NiQuaternion.h"
#include "shared/BSEventFlag.h"
#include "types/TESObjectCELL.h"
#include "types/PositionPlayerEvent.h"
#include "types/NiNode.h"
#include "types/bhkWorld.h"
#include "types/NiRTTI.h"
#include "types/TaskQueueInterface.h"
#include "types/BSTempEffect.h"
#include "types/BGSLoadGameBuffer.h"

// @f4 0x14073acb0  shared/tempeffects/BSTerrainEffect.cpp:188
namespace ns_BSTerrainEffect_ctor {
void BSTArrayHeapAllocator_ctor(void* apAllocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(void* apBase);        // BSTArrayBase::BSTArrayBase



template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* apSink);
};

class PlayerCharacter {
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t pParentCell;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t data_pObjectReference;
    uint64_t unke8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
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
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t pPendingRegistersA_pBuffer;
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
    uint64_t pCurrentProcess;
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    uint64_t spMovementController_pPtr;
    uint64_t pInitialPackage;
    uint64_t pCombatController;
    uint64_t pVendorFaction;
    uint64_t AVStorage_BaseValuesA_pBuffer;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t AVStorage_ModifiersA_pBuffer;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t pExclusiveBranch;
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
    uint64_t pCastPowerItems;
    uint64_t pSelectedPower;
    uint64_t pRace;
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
    BSTEventSource<PositionPlayerEvent> PositionPlayerEventSource;   // 578
};
extern PlayerCharacter* pPlayer_2;   // PlayerCharacter::pinstanceS

extern const NiQuaternion NiQuaternion_ZERO;

extern const NiPoint3 NiPoint3_INFINITY_POINT3;

class BSTempEffect {
public:
    BSTempEffect(TESObjectCELL* apCell, float afLifetime);
    virtual ~BSTempEffect();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pCell;
    uint64_t unk20;
    uint64_t unk28;
};

struct TerrainArray {
    TerrainArray() {
        BSTArrayHeapAllocator_ctor(&Allocator);
        BSTArrayBase_ctor(&Base);
    }
    BSTArrayHeapAllocator Allocator;   // 00
    BSTArrayBase Base;                 // 10
    uint32_t pad14;
};

class BSTerrainEffect : public BSTempEffect, public BSTEventSink<PositionPlayerEvent> {
public:
    BSTerrainEffect();
    NiQuaternion kColor;            // 38
    NiPoint3 kPosition;       // 48
    uint32_t pad54;
    TerrainArray kArrayA;     // 58
    TerrainArray kArrayB;     // 70
    NiNode* p88;
    void* p90;
    void* p98;
    bhkWorld* pa0;
    uint32_t uia8;
    NiAVObject* pb0;
};

// src: PC_PDB_2019 0x14073acb0
BSTerrainEffect::BSTerrainEffect()
    : BSTempEffect(0, 0.0f), kColor(NiQuaternion_ZERO), kPosition(NiPoint3_INFINITY_POINT3),
      p88(0), p90(0), p98(0), pa0(0), uia8(0), pb0(0) {
    pPlayer_2->PositionPlayerEventSource.RegisterSink(this);
}
}   // namespace ns_BSTerrainEffect_ctor

// @f4 0x14073adb0  shared/tempeffects/BSTerrainEffect.cpp:194
namespace ns_BSTerrainEffect_dtor {
// BSTerrainEffect destructor: stops listening for player position events, queues its model for Havok removal and
// detach, and tears down its members.

// Reasoned name: placeholders for the BSTArrayBase and BSTArrayHeapAllocator destructors (see BSTArray.h).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: RTTI




// src: RTTI (class key)
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

private:
    // src: PC_PDB_2019 (member name; other instantiations such as 0x140a8de90)
    void DestructItems(uint32_t startIndex, uint32_t count)
    {
        T* item = static_cast<T*>(this->data) + startIndex;
        for (; count; --count, ++item) {
            item->~T();
        }
    }
};

// src: PC_PDB_2019 (class name)

// src: PC_PDB_2019 (class name)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue,  // src: reasoned name
    BSEventNotifyControl_Stop       // src: reasoned name
};

template <class Event>
class BSTEventSource;

// src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 0x14073d750 (PositionPlayerEvent instantiation)
    void UnregisterSink(BSTEventSink<Event>* sink);
};

// The player character; only the position event source used here is modelled.  src: reasoned name
struct UnkPlayerCharacter {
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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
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
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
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
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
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
    BSTEventSource<PositionPlayerEvent> positionPlayerEventSource;  // 578  src: reasoned name
};

extern UnkPlayerCharacter* pPlayer_2;


extern TaskQueueInterface* TaskQueueInterface_pInstance;


// src: RTTI
class BSTerrainEffect : public BSTempEffect, public BSTEventSink<PositionPlayerEvent>
{
public:
    // src: PC_PDB_2019 (class name)
    class BoneAdjustment
    {
    public:
        uint64_t unk00;
    };

    virtual ~BSTerrainEffect();

    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent& event, BSTEventSource<PositionPlayerEvent>* source);

    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    BSTArray<BoneAdjustment, BSTArrayHeapAllocator> unk58;
    BSTArray<BoneAdjustment, BSTArrayHeapAllocator> unk70;
    NiPointer<NiAVObject> model;    // 88  src: reasoned name
    uint64_t unk90;
    uint64_t unk98;
    NiPointer<NiAVObject> unkA0;
    uint64_t unkA8;
    NiPointer<NiAVObject> unkB0;
};

// src: PC_PDB_2019 0x14073adb0
BSTerrainEffect::~BSTerrainEffect()
{
    pPlayer_2->positionPlayerEventSource.UnregisterSink(this);
    TaskQueueInterface_pInstance->QueueHavokRemove(model);
    TaskQueueInterface_pInstance->QueueNodeDetach(model);
}
}   // namespace ns_BSTerrainEffect_dtor

// @f4 0x14073b180  shared/tempeffects/BSTerrainEffect.cpp:491
namespace ns_BSTerrainEffect_SetFollowNode {

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};




template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    NiPointer& operator=(T* replacement)
    {
        T* previous = object;
        if (previous != replacement) {
            if (replacement)
                replacement->IncRefCount();
            object = replacement;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* get() const { return object; }
    T* operator->() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

class TESForm {
public:
    template <class T>
    T* As()
    {
        return formType == T::kFormType ? static_cast<T*>(this) : nullptr;
    }

protected:
    virtual ~TESForm();

private:
    uint8_t precedingFormData[0x12];
    uint8_t formType;
    uint8_t followingFormData[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

struct MovementInterfaceID;
extern "C" const MovementInterfaceID ITweenerNodeFollowerSetup_TypeString;

class ITweenerNodeFollowerSetup {
public:
    virtual ~ITweenerNodeFollowerSetup();
    virtual void SetFollowNode(const NiPointer<NiAVObject>& node);
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual ITweenerNodeFollowerSetup* QueryInterface(const MovementInterfaceID& id);

    void SetNodeFollowing();

    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* const& pointer)
    {
        if (pointer)
            _InterlockedIncrement(&pointer->refCount);
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
    {
        T* pointer = other.object;
        RefCountPolicy::Acquire(other.object);
        object = pointer;
    }

    ~BSTSmartPointer()
    {
        T* previous = object;
        if (previous && !_InterlockedDecrement(&previous->refCount))
            delete previous;
    }

    T* get() const { return object; }
    T* operator->() const { return object; }

private:
    T* object;
};

enum PROCESS_TYPE { kHighProcess = 0 };

class Actor : public TESObjectREFR {
public:
    enum { kFormType = 0x41 };

    PROCESS_TYPE GetCurrentProcessType() const;
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

class BSTerrainEffect {
public:
    void SetFollowNode(NiAVObject* apFollowNode);

private:
    uint8_t precedingTarget[0x9c];
    BSPointerHandle<TESObjectREFR> hTarget;
    uint8_t precedingFollowNode[0x10];
    NiPointer<NiAVObject> spFollowNode;
};

// src: PC_PDB_2019 0x14073b180
void BSTerrainEffect::SetFollowNode(NiAVObject* apFollowNode)
{
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    spFollowNode = apFollowNode;

    if (sptarget.get() && sptarget->As<Actor>() && spFollowNode.get()) {
        Actor* actor = sptarget->As<Actor>();
        if (actor->GetCurrentProcessType() == kHighProcess) {
            BSTSmartPointer<MovementControllerNPC> spController(actor->QMovementControllerNPC());
            if (spController.get()) {
                spController->SetNodeFollowing();
                ITweenerNodeFollowerSetup* following = spController->QueryInterface(ITweenerNodeFollowerSetup_TypeString);
                if (following)
                    following->SetFollowNode(spFollowNode);
            }
        }
    }
}
}   // namespace ns_BSTerrainEffect_SetFollowNode

// @f4 0x14073b490  shared/tempeffects/BSTerrainEffect.cpp:440
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSTerrainEffect_SaveGame {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14073b490 (function name and parameter)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts and
// template arguments of the stand-in types; template parameter names (TObject, T, Manager, TUntyped)
// are ours; untouched ranges are gaps named by their offset)

class BGSSaveGameBuffer;
class NiAVObject;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class, member, the constructors, the destructor and QString, with their parameters);
// the kit's BSFixedString.h is flag-only and declares no member, so this private stand-in carries the PDB's
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* QString() const;

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (function, its function-local static empty)
// The shared empty fixed string, inlined here from its helper: a function-local static the checker binds by its
// guard, object and destructor names where the map names them.
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release); the bodies as the
// game's own copies of the reference instance have them
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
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
// defines it, with the body of the game's own copy of this instance (0x14000ab60): the handle's entry gives the
// object, kept only while the entry is in use, of the handle's age, and still names that entry; a stale handle
// is cleared
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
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
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (base over NiPointer<TESObjectREFR>, the constructors and their parameters)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};



// src: PDB 1.10.155 (base, the destructor, the size, 0x10)
// src: PDB 1.10.155 (base, GetName, members at their offsets, the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;     // 10
    uint8_t unknown018[0x10];  // 18
};

// src: PDB 1.10.155 (base; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    uint8_t unknown028[0xf8];
};


namespace BSResource
{
    // src: PDB 1.10.155 (struct, base, members at their offsets, the size, 0x8)
    struct FileID
    {
        unsigned int uiFile; // 00
        unsigned int uiExt;  // 04
    };

    // src: PDB 1.10.155 (struct, base, member at its offset, the size, 0xc)
    struct ID : public FileID
    {
        unsigned int uiDir; // 08
    };
}

// src: PDB 1.10.155 (base, the virtual destructor and slots 1 to 3, SaveFormID, SaveString, SaveDataEndian, the
// SaveData overloads for NiQuaternion, NiPoint3 and unsigned int and the member template SaveSimpleData with their
// parameters, members at their offsets, ExpandBuffer and its parameter, the size, 0x18); SaveData writes a value of
// its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows the buffer when needed,
// as the game's own copies of them do
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    virtual TESForm* GetForm();
    virtual TESObjectREFR* GetReference();
    virtual Actor* GetActor();

    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);
    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const NiQuaternion* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(NiQuaternion))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }

    void SaveData(const NiPoint3* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(NiPoint3))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = uiNewPosition;
    }

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

protected:
    void ExpandBuffer(unsigned int auiMinSize);
};

// src: PDB 1.10.155 (base, members at their offsets, SaveGame and its parameter, the size, 0x30)
class BSTempEffect : public NiObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    float fLifetime;           // 10
    uint8_t unknown014[0x4];   // 14
    TESObjectCELL* pCell;      // 18
    float fAge;                // 20
    bool bInitialized;         // 24
    uint8_t unknown025[0x3];   // 25
    unsigned int uiEffectID;   // 28
};

// src: PDB 1.10.155 (bases, the nested class BoneAdjustment, SaveGame and its parameter, members at their offsets,
// the size, 0xb8)
class BSTerrainEffect : public BSTempEffect, public BSTEventSink<PositionPlayerEvent>
{
public:
    class BoneAdjustment;

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    NiQuaternion Orientation;                                              // 38
    NiPoint3 Position;                                                     // 48
    BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator> TerrainAdjustmentsA; // 58
    BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator> DynamicAdjustmentsA; // 70
    NiPointer<NiNode> spModel;                                             // 88
    BSResource::ID ModelID;                                                // 90
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget; // 9c
    NiPointer<bhkWorld> spPhysWorld;                                       // a0
    unsigned int uiPhysGroup;                                              // a8
    uint8_t unknown0ac[0x4];                                               // ac
    NiPointer<NiAVObject> spFollowNode;                                    // b0
};

void BSTerrainEffect::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    BSTempEffect::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&Orientation, sizeof(Orientation), 0);
    apSaveGameBuffer->SaveData(&Position, sizeof(Position), 0);
    apSaveGameBuffer->SaveDataEndian(&ModelID, sizeof(ModelID), 1, 0);
    apSaveGameBuffer->SaveString((spFollowNode ? spFollowNode->GetName() : BSShaderDataEmptyPath()).QString(), 0);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetCopy(hTarget); // Q14: the target handle copy passed for resolution, kept for the bytes (the PDB lists no such local; the member itself, a temporary copy and a const reference each make the target DIFFER)
    apSaveGameBuffer->SaveFormID(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >(hTargetCopy), 0);
    apSaveGameBuffer->SaveFormID(pCell, 0);
    apSaveGameBuffer->SaveData(&uiPhysGroup, sizeof(uiPhysGroup), 0);
}
}   // namespace ns_BSTerrainEffect_SaveGame
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14073b670  shared/tempeffects/BSTerrainEffect.cpp:455
namespace ns_BSTerrainEffect_LoadGame {
// src: PC_PDB_2019 0x14073b670
class BGSLoadGameBuffer{public:void LoadDataEndian(void*,unsigned,unsigned);void LoadFormID(unsigned*);void LoadStringA(char*);};void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(BGSLoadGameBuffer*,unsigned*);
TESForm*TESForm_GetFormByNumericID(unsigned);
class NiAVObject{public:virtual void slot0();virtual void DeleteThis();long refs;};template<class T>class NiPointer{public:T*p;void Assign(T*value){T*old=p;if(old!=value){if(value)_InterlockedIncrement(&value->refs);p=value;if(old&&_InterlockedDecrement(&old->refs)==0)old->DeleteThis();}}};
class BSFixedString{public:const char*data;BSFixedString(const char*);~BSFixedString();};NiAVObject*BSUtilities_GetObjectByName(NiNode*,const BSFixedString&,bool,bool);
struct ArrayStorage:BSTArrayHeapAllocator,BSTArrayBase{};
class BSTempEffect{public:virtual void LoadGame(BGSLoadGameBuffer*);void*f8;void*f10;TESObjectCELL*pCell;void*f20;void*f28;};
class BSTerrainEffect:public BSTempEffect{public:void*eventSink;struct Quaternion{float x,y,z,w;}Orientation;struct Point{float x,y,z;}Position;unsigned field54;ArrayStorage TerrainAdjustmentsA,DynamicAdjustmentsA;NiPointer<NiNode>spModel;struct ID{unsigned a,b,c;}ModelID;unsigned hTarget;void*spPhysWorld;unsigned uiPhysGroup,fieldac;NiPointer<NiAVObject>spFollowNode;virtual void LoadGame(BGSLoadGameBuffer*);bool InitializeModel(bool);void BeginEffect();void SetFollowNode(NiAVObject*);};
void BSTerrainEffect::LoadGame(BGSLoadGameBuffer*apLoadGameBuffer){BSTempEffect::LoadGame(apLoadGameBuffer);apLoadGameBuffer->LoadDataEndian(&Orientation,16,4);apLoadGameBuffer->LoadDataEndian(&Position,12,4);apLoadGameBuffer->LoadDataEndian(&ModelID,12,1);char followNodeName[260];apLoadGameBuffer->LoadStringA(followNodeName);BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer,&hTarget);unsigned id=0;apLoadGameBuffer->LoadFormID(&id);TESObjectCELL*cell=dynamic_cast<TESObjectCELL*>(TESForm_GetFormByNumericID(id));apLoadGameBuffer->LoadDataEndian(&uiPhysGroup,4,4);pCell=cell;if(InitializeModel(false)){BeginEffect();NiNode*model=spModel.p;spFollowNode.Assign(BSUtilities_GetObjectByName(model,BSFixedString(followNodeName),true,true));SetFollowNode(spFollowNode.p);}}
}   // namespace ns_BSTerrainEffect_LoadGame

// @f4 0x14073bb00  shared/tempeffects/BSTerrainEffect.cpp:354
namespace ns_BSTerrainEffect_InitializeModel {
class NiCloningProcess;
class NiObject : public NiRefObject {
public:
  virtual const void *GetRTTI() const;
  NiObject *Clone(NiCloningProcess &);
};
struct ModelEntry;
class NiAVObject : public NiObject {
public:
};
class NiNode : public NiAVObject {};

struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
struct Stream;
struct ModelEntry {
  ID NameID;
  volatile unsigned Ctrl;
  Stream *pStream;
  ModelEntry *pNext;
  NiPointer<NiNode> Data;
  unsigned UserFlags;
};
struct ModelQueue {
  unsigned lock;
  ModelEntry *head;
  ModelEntry **tail;
};
extern void BSResource_EntryQueue_Push_NiNode(void *, void *);
struct ReleaseQueue {
  ModelQueue buckets[512];
  volatile unsigned step;
  void PushAbsolute(ModelEntry *entry, unsigned n) {
    BSResource_EntryQueue_Push_NiNode(&buckets[n % 512], entry);
  }
  void Push(ModelEntry *entry, unsigned delay) {
    PushAbsolute(entry, step + delay);
  }
};
struct ModelHandle;
struct ModelArgs;
struct ModelDBUtil {
  char base[0x80];
  struct EntryCache {
    char state[0x80];
    static void BSResource_REntryCache_NoOpFunctor_NiNode(const ModelEntry &);
    ModelEntry *BSResource_REntryCache_Acquire_NiNode_BSModelDB(const ID &, void (&)(const ModelEntry &));
  } ECache;
  char EStreamer[0x88500];
  __forceinline int DemandEntry(const char *, ModelEntry *, ModelHandle &,
                                const ModelArgs &, bool);
  __forceinline int Demand(const char *, const ID &, ModelHandle &,
                           const ModelArgs &, bool);
};
struct IEntryDB {
  char interfaces[0x100];
};
struct ModelDatabase : IEntryDB, ModelDBUtil {
  __forceinline int Demand(const ID &id, ModelHandle &arResult,
                           bool abCreateIfNotExist, const ModelArgs &args) {
    return ModelDBUtil::Demand(0, id, arResult, args, abCreateIfNotExist);
  }
  ReleaseQueue queue;
};
extern ModelDatabase *BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *);

struct ModelHandle {
  ModelEntry *pEntry;
  ModelHandle() : pEntry(0) {}
  ModelHandle &operator=(ModelEntry *entry) {
    if (entry != pEntry) {
      ModelEntry *previous = pEntry;
      pEntry = entry;
      if (previous) {
        ModelDatabase *db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(previous))
          db->queue.Push(previous, 511);
      }
    }
    return *this;
  }
  ~ModelHandle() {
    ModelEntry *current = pEntry;
    if (current) {
      ModelDatabase *db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(current))
        db->queue.Push(current, 511);
    }
  }
};
enum ENUM_LOD_MULT : int;
struct ModelArgs {
  ENUM_LOD_MULT eLODFadeMult;
  unsigned uiLoadLevel;
  bool bPrepareAfterLoad : 1, bFaceGenModel : 1, bUseErrorMarker : 1,
      bPerformProcess : 1, bCreateFadeNode : 1, bLoadTextures : 1;
  ModelArgs(ENUM_LOD_MULT mult = static_cast<ENUM_LOD_MULT>(0))
      : eLODFadeMult(mult), uiLoadLevel(0) {
    bPrepareAfterLoad = 1;
    bFaceGenModel = 0;
    bUseErrorMarker = 1;
    bPerformProcess = 1;
    bCreateFadeNode = 0;
    bLoadTextures = 1;
  }
};
extern int BSModelDB_Demand_BSResource(const char *, ModelHandle &, const ModelArgs &);

extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256[];
extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_bool_256[];
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;
extern void BSTScatterTableBase_dtor_NiObject_bool_256(void *table);
extern void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void *table);

template <class Value> class CloneTable {
public:
  struct TableBase {
    unsigned flags, capacity, freeCount, lastFree;
    const void *sentinel;
    void *allocator, *entries;
    TableBase(const void *end)
        : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
    ~TableBase();
  };
  void *tablePolicy;
  TableBase base;
  explicit CloneTable(const void *end) : base(end) {}
};
template <> inline CloneTable<NiObject *>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(this);
}
template <> inline CloneTable<bool>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_NiObject_bool_256(this);
}

class NiCloningProcess {
public:
  CloneTable<NiObject *> m_kCloneMap;
  CloneTable<bool> m_kProcessMap;
  unsigned m_eCopyType;
  char m_cAppendChar;
  NiPoint3 Scale;
  NiCloningProcess(float scaleFactor)
      : m_kCloneMap(BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), m_kProcessMap(BSTScatterTableKernel_deadbeef_NiObject_bool_256),
        m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter) {
    Scale.z = scaleFactor;
    Scale.y = scaleFactor;
    Scale.x = scaleFactor;
  }
};

struct ResourceInfo;
struct StreamHandle;
enum ResourceError : int;
enum SeekMode : int;
struct Stream {
  virtual ~Stream();
  virtual ResourceError DoOpen() = 0;
  virtual void DoClose() = 0;
  virtual unsigned __int64 DoGetKey() const;
  virtual ResourceError DoGetInfo(ResourceInfo &);
  virtual void DoClone(StreamHandle &) const = 0;
  virtual ResourceError DoRead(void *, unsigned __int64,
                               unsigned __int64 &) const = 0;
  virtual ResourceError DoReadAt(void *, unsigned __int64, unsigned __int64,
                                 unsigned __int64 &) const;
  virtual ResourceError DoWrite(const void *, unsigned __int64,
                                unsigned __int64 &) const = 0;
  virtual ResourceError DoSeek(__int64, SeekMode, unsigned __int64 &) const = 0;
  virtual ResourceError DoSetEndOfStream();
  virtual ResourceError DoPrefetchAt(unsigned __int64, unsigned __int64,
                                     unsigned) const;
  virtual ResourceError DoStartTaggedPrioritizedRead(void *, unsigned __int64,
                                                     unsigned __int64, unsigned,
                                                     volatile unsigned *,
                                                     unsigned &,
                                                     BSEventFlag *) const;
  virtual ResourceError DoWaitTags(volatile unsigned *, unsigned,
                                   BSEventFlag *) const;
  virtual ResourceError DoPrefetchAll(unsigned) const;
  virtual bool DoGetName(BSFixedString &) const;
  unsigned uiTotalSize;
  volatile long flags;
  unsigned DecRef() {
    long observed = flags;
    long previous, next;
    do {
      previous = observed;
      next = previous - 0x1000;
      observed = _InterlockedCompareExchange(&flags, next, previous);
    } while (observed != previous);
    return static_cast<unsigned>(next) >> 12;
  }
};
struct StreamHandle {
  Stream *ptr;
  StreamHandle() : ptr(0) {}
  ~StreamHandle() {
    Stream *old = ptr;
    if (old && old->DecRef() == 0)
      delete old;
  }
};
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void *);
struct Reader {
  void *cursor;
  ~Reader() { BSResource_SDirectory2_HandlePolicy_ReleaseReader(cursor); }
};
extern ModelEntry *BSResource_REntryCache_AcquireIfExist_NiNode(void *, const ID &);
extern Reader BSResource_SDirectory2_GetReader();
extern bool BSResource_SDirectory2_Exists(void *, const ID &);
extern ModelEntry *BSResource_REntryCache_Acquire_lambda_d0f260b9(void *, const ID &, Reader **);
enum RequestAction { NoAction, Create };
extern int BSResource_EntryDBBaseUtil_DemandEntryAction(ModelDBUtil *, const char *, ModelEntry *,
                         StreamHandle &, RequestAction &, bool);
extern void BSFixedString_ctor(BSFixedString *);
extern void BSFixedString_dtor(BSFixedString *);
extern const char *BSFixedString_QString(const BSFixedString *);
extern void BSModelDB_DBTraits_Create(StreamHandle &, const char *, const ModelArgs &,
                          NiPointer<NiNode> &, unsigned &);
extern void BSResource_EntryDBBaseUtil_PostDemandEntryAction(ModelEntry *);
class ScopedFixedString : public BSFixedString {
public:
  ScopedFixedString() { BSFixedString_ctor(this); }
  ~ScopedFixedString() { BSFixedString_dtor(this); }
};
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct BoneAdjustment;
typedef BSTArray<BoneAdjustment> AdjustmentArray;
struct EffectBoneFunctor {
  AdjustmentArray &terrain, &dynamic;
};
extern int BSVisit_TraverseScenegraphGeometries_EffectBoneFunctor(NiAVObject *, EffectBoneFunctor &);
class BSTerrainEffect {
  char effectState[0x38];
  float Orientation[4];
  NiPoint3 Position;
  AdjustmentArray TerrainAdjustmentsA, DynamicAdjustmentsA;
  NiPointer<NiNode> spModel;
  ID ModelID;
  bool InitializeModel(const char *apModelName);
};

inline int ModelDBUtil::DemandEntry(const char *apNameText, ModelEntry *entry,
                                    ModelHandle &modelHandle,
                                    const ModelArgs &args,
                                    bool abSearchIfNoStream) {
  StreamHandle stream;
  RequestAction action = NoAction;
  int result = BSResource_EntryDBBaseUtil_DemandEntryAction(this, apNameText, entry, stream, action,
                             abSearchIfNoStream);
  modelHandle = entry;
  if (action == Create) {
    const char *name = apNameText;
    ScopedFixedString streamName;

    if ((!name || !*name) && stream.ptr->DoGetName(streamName))
      name = BSFixedString_QString(&streamName);
    BSModelDB_DBTraits_Create(stream, name, args, entry->Data, entry->UserFlags);
    BSResource_EntryDBBaseUtil_PostDemandEntryAction(entry);
  }

  return result;
}
inline int ModelDBUtil::Demand(const char *apNameText, const ID &id,
                               ModelHandle &modelHandle, const ModelArgs &args,
                               bool abSearchIfNoStream) {
  int error = 1;
  ModelEntry *entry;
  if (abSearchIfNoStream)
    entry = ECache.BSResource_REntryCache_Acquire_NiNode_BSModelDB(id, EntryCache::BSResource_REntryCache_NoOpFunctor_NiNode);
  else {
    entry = BSResource_REntryCache_AcquireIfExist_NiNode(&ECache, id);
    if (!entry) {
      Reader reader = BSResource_SDirectory2_GetReader();
      if (BSResource_SDirectory2_Exists(reader.cursor, id)) {
        Reader *source = &reader;
        entry = BSResource_REntryCache_Acquire_lambda_d0f260b9(&ECache, id, &source);
      }
    }
  }
  if (entry) {
    if (modelHandle.pEntry == entry)
      modelHandle = nullptr;
    error =
        DemandEntry(apNameText, entry, modelHandle, args, abSearchIfNoStream);
  }
  return error;
}

// src: PC_PDB_2019 0x14073bb00
bool BSTerrainEffect::InitializeModel(const char *apModelName) {
  bool success = false;
  NiPointer<NiNode> model;
  ModelHandle modelHandle;
  int error;
  if (apModelName)
    error = BSModelDB_Demand_BSResource(apModelName, modelHandle, ModelArgs());
  else
    error = BSTSingletonSDMBase_pinstanceS_BSModelDB->Demand(ModelID, modelHandle, false, ModelArgs());
  const ID &id = modelHandle.pEntry->NameID;
  ModelID.uiDir = id.uiDir;
  unsigned __int64 fileID =
      id.uiFile | (static_cast<unsigned __int64>(id.uiExt) << 32);
  ModelID.uiFile = static_cast<unsigned>(fileID);
  ModelID.uiExt = static_cast<unsigned>(fileID >> 32);
  model = modelHandle.pEntry->Data;
  if (!error && model) {
    NiCloningProcess cloneProcess(1.0f);
    spModel = static_cast<NiNode *>(model->Clone(cloneProcess));
    if (spModel) {
      success = true;
      EffectBoneFunctor boneSorter = {TerrainAdjustmentsA, DynamicAdjustmentsA};
      BSVisit_TraverseScenegraphGeometries_EffectBoneFunctor(spModel, boneSorter);
    }
  }
  return success;
}
}   // namespace ns_BSTerrainEffect_InitializeModel
