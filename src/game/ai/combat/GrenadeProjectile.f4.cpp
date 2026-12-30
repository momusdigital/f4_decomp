// Functions of game/ai/combat/GrenadeProjectile in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "hknpCollisionTypes.h"
#include "NiAVObject.h"
#include "shared/HandleManager.h"
#include "BSTEventSource.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/DECAL_CREATION_DATA.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/hknpBodyQualityIdBaseDiscriminant.h"
#include "types/hknpMotionPropertiesLibrary.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BGSDecalGroup.h"
#include "types/ActorCause.h"
#include "types/TESObjectCELL.h"
#include "types/BGSProjectileData.h"
#include "types/TBO_InstanceData.h"

// @f4 0x140fb8760  game/ai/combat/GrenadeProjectile.cpp:78
namespace ns_GrenadeProjectile_ctor {
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class Projectile : public TESObjectREFR {
    char projectileState[0x160];
public:
    Projectile();
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
template<class T> struct BSTArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&count);
    }
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
extern void* MemoryManager_Allocate(MemoryManager* self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);

struct BGSDecalGroup {
    bool bPermanentGroup;
    bool bManualSaveLoad;
    BSTArray<unsigned int> kDecalGroupA;
    BSTArray<DECAL_CREATION_DATA*> PendingDecalsA;

    BGSDecalGroup() : bPermanentGroup(true), bManualSaveLoad(true) {}
    static void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), size, 0, false);
    }
};

class GrenadeProjectile : public Projectile {
    BGSDecalGroup* pDecalGroup;
    bool bCollisionGroupReset;
public:
    GrenadeProjectile();
    virtual ~GrenadeProjectile();
};

// src: PC_PDB_2019 0x140fb8760
GrenadeProjectile::GrenadeProjectile() : bCollisionGroupReset(false) {
    cFormType = 0x44;
    pDecalGroup = new BGSDecalGroup;
}
}   // namespace ns_GrenadeProjectile_ctor

// @f4 0x140fb8d80  game/ai/combat/GrenadeProjectile.cpp:565
#pragma push_macro("VSLOT")
namespace ns_GrenadeProjectile_InitHavok {



struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC = 0,
        DYNAMIC,
        KEYFRAMED,
        FROZEN,
        DEBRIS,
        NUM_PRESETS
    };
    hknpMotionPropertiesId() {}
    hkUint16 m_value;
};




enum COL_LAYER
{
    COL_LAYER_UNIDENTIFIED = 0
};

struct bhkIAddToWorld;





class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    struct WriteScope
    {
        WriteScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireWriteAccess(); }
        ~WriteScope() { m_pCheck->releaseWriteAccess(); }
        hknpThreadSafetyCheck* m_pCheck;
    };

    struct ReadScope
    {
        ReadScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireReadAccess(); }
        ~ReadScope() { m_pCheck->releaseReadAccess(); }
        hknpThreadSafetyCheck* m_pCheck;
    };

    hkUint8 m_data[0x28];
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_COLLISION_CACHES = 0,
        KEEP_COLLISION_CACHES
    };

    void enableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags flags, RebuildCachesMode cacheBehavior);
    void setBodyQuality(hknpBodyId bodyId, hknpBodyQualityId qualityId, RebuildCachesMode cacheBehavior);

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::ReadScope scope(&m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    __forceinline const hknpMotionPropertiesLibrary* getMotionPropertiesLibrary() const
    {
        hknpThreadSafetyCheck::ReadScope scope(&m_threadSafetyCheck);
        return m_motionPropertiesLibrary;
    }

    __forceinline hknpMotionPropertiesLibrary* accessMotionPropertiesLibrary()
    {
        hknpThreadSafetyCheck::WriteScope scope(&m_threadSafetyCheck);
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        return m_motionPropertiesLibrary;
    }

    hkUint8 m_pad000[0x20];
    hkArray<hknpBody> m_bodies;                               // 020
    hkUint8 m_pad030[0x5d0 - 0x30];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;   // 5D0
    hkUint8 m_pad5d8[0x690 - 0x5d8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;        // 690
};

// stand-in for the Bethesda hknpWorld subclass
class hknpBSWorld : public hknpWorld
{
public:
    hknpMotion& accessMotion(hknpMotionId motionId);

    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

class bhkWorld
{
public:
    static bool SetMotion(NiAVObject* apObject, hknpMotionPropertiesId::Preset aePreset, bool abRecurse, bool abForce, bool abAllowActivate);
    static bool EnableCollision(NiAVObject* apObject, bool abEnable, bool abRecurse, bool abForce);
    bool AddObjects(NiAVObject* apObject, bool abRecurse, bool abForce, unsigned int auiFilterInfo, bool abAddActive, const bhkIAddToWorld* apAddToWorld);

    hkUint8 pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->markForWrite();
    }

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Lock();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};



namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
    void MoveFirstCollisionObjectToRoot(NiAVObject& arRoot, NiAVObject* apObject);
    void SetLayerAndGroup(NiAVObject* apObject, COL_LAYER aeLayer, unsigned int auiGroup);
}

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

struct LOADED_REF_DATA
{
    hkUint8 pad00[0x20];
    hkUint16 usFlags;   // 20
};

extern SettingT<GameSettingCollection> fGrenadeInitialLinearDamping;    // src: PC_PDB_2019 0x143727708
extern SettingT<GameSettingCollection> fGrenadeInitialAngularDamping;   // src: PC_PDB_2019 0x143727720
extern SettingT<GameSettingCollection> fMineLinearDamping;              // src: PC_PDB_2019 0x143727780
extern SettingT<GameSettingCollection> fMineAngularDamping;             // src: PC_PDB_2019 0x143727798

#define VSLOT(n) virtual void VirtualSlot##n();

class Projectile
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60) VSLOT(61) VSLOT(62) VSLOT(63) VSLOT(64) VSLOT(65) VSLOT(66) VSLOT(67) VSLOT(68) VSLOT(69)
    VSLOT(70) VSLOT(71) VSLOT(72) VSLOT(73) VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132)
    virtual void InitHavok();   // +0x428
    VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    virtual NiAVObject* Get3D() const;   // +0x460
    VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149) VSLOT(150)
    VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159) VSLOT(160)
    VSLOT(161) VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169) VSLOT(170)
    VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176) VSLOT(177) VSLOT(178) VSLOT(179) VSLOT(180)
    VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189) VSLOT(190)
    VSLOT(191) VSLOT(192) VSLOT(193) VSLOT(194) VSLOT(195) VSLOT(196) VSLOT(197) VSLOT(198) VSLOT(199) VSLOT(200)
    VSLOT(201) VSLOT(202) VSLOT(203) VSLOT(204) VSLOT(205) VSLOT(206) VSLOT(207) VSLOT(208) VSLOT(209)
    virtual bool IsMine() const;   // +0x690
    VSLOT(211) VSLOT(212) VSLOT(213) VSLOT(214) VSLOT(215) VSLOT(216) VSLOT(217) VSLOT(218) VSLOT(219) VSLOT(220)
    VSLOT(221) VSLOT(222) VSLOT(223)
    virtual unsigned int GetCollisionGroup() const;   // +0x700

    void SetPosition(const NiPoint3& arPosition);
    COL_LAYER GetCollisionLayer() const;

    bool IsHavokInitialized() const
    {
        if (pLoadedData)
            return pLoadedData->usFlags & 1;
        return false;
    }

    hkUint8 pad008[0xb8 - 0x8];
    TESObjectCELL* pParentCell;     // B8
    hkUint8 pad0c0[0xd0 - 0xc0];
    hkUint8 kLocation[0xc];         // D0 (NiPoint3)
    hkUint8 pad0dc[0xf0 - 0xdc];
    LOADED_REF_DATA* pLoadedData;   // F0
    hkUint8 pad0f8[0x270 - 0xf8];
};

class GrenadeProjectile : public Projectile
{
public:
    virtual void InitHavok();

    BGSDecalGroup* pDecalGroup;              // 270
    bool bCollisionGroupReset;      // 278

protected:
    void SetVelocityDamping(float afLinearDamping, float afAngularDamping);
};

// src: PC_PDB_2019 0x140fb8d80
void GrenadeProjectile::InitHavok()
{
    if (IsHavokInitialized() || !pParentCell)
        return;
    bhkWorld* pWorld = pParentCell->GetHavokWorld();
    if (!pWorld)
        return;
    NiAVObject* p3D = Get3D();
    if (!p3D)
        return;
    bhkWorldLock lock(pWorld, bhkWorldLock::kWrite);
    bhkUtilFunctions::MoveFirstCollisionObjectToRoot(*p3D, 0);
    unsigned int uiGroup = bCollisionGroupReset ? GetCollisionGroup() : Projectile::GetCollisionGroup();
    bhkWorld::SetMotion(p3D, hknpMotionPropertiesId::DYNAMIC, true, false, true);
    pWorld->AddObjects(p3D, true, true, uiGroup, true, 0);
    bhkUtilFunctions::SetLayerAndGroup(p3D, GetCollisionLayer(), uiGroup);
    bhkWorld::EnableCollision(p3D, true, true, false);
    bhkNPCollisionObject* pCollisionObject = bhkUtilFunctions::FindFirstCollisionObject(p3D);
    if (pCollisionObject)
    {
        hknpBodyId bodyId = pCollisionObject->GetBodyId();
        pWorld->pWorld->enableBodyFlags(bodyId, hknpCollisionFlags(0x80), hknpWorld::REBUILD_COLLISION_CACHES);
        pWorld->pWorld->setBodyQuality(bodyId, hknpBodyQualityId(0xa), hknpWorld::REBUILD_COLLISION_CACHES);
        SetVelocityDamping(IsMine() ? fMineLinearDamping.uValue.f : fGrenadeInitialLinearDamping.uValue.f,
                           IsMine() ? fMineAngularDamping.uValue.f : fGrenadeInitialAngularDamping.uValue.f);
    }
    SetPosition(*reinterpret_cast<const NiPoint3*>(kLocation));
    if (pLoadedData)
        pLoadedData->usFlags |= 1;
}
}   // namespace ns_GrenadeProjectile_InitHavok
#pragma pop_macro("VSLOT")

// @f4 0x140fb9b10  game/ai/combat/GrenadeProjectile.cpp:649
namespace ns_GrenadeProjectile_AddInitialVelocity {
class TESFileArray;
class TESObjectCELL;
class NiNode;
class bhkNPCollisionObject;
class NiLight;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();

    unsigned int uiRefCount;  // +08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}


};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

class __declspec(align(16)) NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;
};



class NiAVObject;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};






class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred


class TESForm
{
public:
    virtual ~TESForm();
    // Placeholders for TESForm virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual008(), UnknownVirtual010(), UnknownVirtual018(), UnknownVirtual020(), UnknownVirtual028(), UnknownVirtual030();
    virtual void UnknownVirtual038(), UnknownVirtual040(), UnknownVirtual048(), UnknownVirtual050(), UnknownVirtual058(), UnknownVirtual060();
    virtual void UnknownVirtual068(), UnknownVirtual070(), UnknownVirtual078(), UnknownVirtual080(), UnknownVirtual088(), UnknownVirtual090();
    virtual void UnknownVirtual098(), UnknownVirtual0A0(), UnknownVirtual0A8(), UnknownVirtual0B0(), UnknownVirtual0B8(), UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(), UnknownVirtual0D0(), UnknownVirtual0D8(), UnknownVirtual0E0(), UnknownVirtual0E8(), UnknownVirtual0F0();
    virtual void UnknownVirtual0F8(), UnknownVirtual100(), UnknownVirtual108(), UnknownVirtual110(), UnknownVirtual118(), UnknownVirtual120();
    virtual void UnknownVirtual128(), UnknownVirtual130(), UnknownVirtual138(), UnknownVirtual140(), UnknownVirtual148(), UnknownVirtual150();
    virtual void UnknownVirtual158(), UnknownVirtual160(), UnknownVirtual168(), UnknownVirtual170(), UnknownVirtual178(), UnknownVirtual180();
    virtual void UnknownVirtual188(), UnknownVirtual190(), UnknownVirtual198(), UnknownVirtual1A0(), UnknownVirtual1A8(), UnknownVirtual1B0();
    virtual void UnknownVirtual1B8(), UnknownVirtual1C0(), UnknownVirtual1C8(), UnknownVirtual1D0(), UnknownVirtual1D8(), UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(), UnknownVirtual1F0(), UnknownVirtual1F8(), UnknownVirtual200(), UnknownVirtual208(), UnknownVirtual210();
    virtual void UnknownVirtual218(), UnknownVirtual220(), UnknownVirtual228(), UnknownVirtual230(), UnknownVirtual238(), UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

struct OBJ_REFR
{
    NiPoint3A Angle;                  // +00 guess
    NiPoint3A Location;               // +10 guess
    uint64_t uiUnknown20;             // meaning unknown
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Placeholders for TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual250(), UnknownVirtual258(), UnknownVirtual260(), UnknownVirtual268(), UnknownVirtual270(), UnknownVirtual278();
    virtual void UnknownVirtual280(), UnknownVirtual288(), UnknownVirtual290(), UnknownVirtual298(), UnknownVirtual2A0(), UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(), UnknownVirtual2B8(), UnknownVirtual2C0(), UnknownVirtual2C8(), UnknownVirtual2D0(), UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(), UnknownVirtual2E8(), UnknownVirtual2F0(), UnknownVirtual2F8(), UnknownVirtual300(), UnknownVirtual308();
    virtual void UnknownVirtual310(), UnknownVirtual318(), UnknownVirtual320(), UnknownVirtual328(), UnknownVirtual330(), UnknownVirtual338();
    virtual void UnknownVirtual340(), UnknownVirtual348(), UnknownVirtual350(), UnknownVirtual358(), UnknownVirtual360(), UnknownVirtual368();
    virtual void UnknownVirtual370(), UnknownVirtual378(), UnknownVirtual380(), UnknownVirtual388(), UnknownVirtual390(), UnknownVirtual398();
    virtual void UnknownVirtual3A0(), UnknownVirtual3A8(), UnknownVirtual3B0(), UnknownVirtual3B8(), UnknownVirtual3C0(), UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(), UnknownVirtual3D8(), UnknownVirtual3E0(), UnknownVirtual3E8(), UnknownVirtual3F0(), UnknownVirtual3F8();
    virtual void UnknownVirtual400(), UnknownVirtual408(), UnknownVirtual410(), UnknownVirtual418(), UnknownVirtual420(), UnknownVirtual428();
    virtual void UnknownVirtual430(), UnknownVirtual438(), UnknownVirtual440(), UnknownVirtual448(), UnknownVirtual450();
    // MSVC places the later-declared overload first: Get3D(bool) at 0x458, Get3D() at 0x460.
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abBackground) const;
    virtual void UnknownVirtual468(), UnknownVirtual470(), UnknownVirtual478(), UnknownVirtual480(), UnknownVirtual488(), UnknownVirtual490();
    virtual void UnknownVirtual498(), UnknownVirtual4A0(), UnknownVirtual4A8(), UnknownVirtual4B0(), UnknownVirtual4B8(), UnknownVirtual4C0();
    virtual void UnknownVirtual4C8(), UnknownVirtual4D0(), UnknownVirtual4D8(), UnknownVirtual4E0(), UnknownVirtual4E8(), UnknownVirtual4F0();
    virtual void UnknownVirtual4F8(), UnknownVirtual500(), UnknownVirtual508(), UnknownVirtual510(), UnknownVirtual518(), UnknownVirtual520();
    virtual void UnknownVirtual528(), UnknownVirtual530(), UnknownVirtual538(), UnknownVirtual540(), UnknownVirtual548(), UnknownVirtual550();
    virtual void UnknownVirtual558(), UnknownVirtual560(), UnknownVirtual568(), UnknownVirtual570(), UnknownVirtual578(), UnknownVirtual580();
    virtual void UnknownVirtual588(), UnknownVirtual590(), UnknownVirtual598(), UnknownVirtual5A0(), UnknownVirtual5A8(), UnknownVirtual5B0();
    virtual void UnknownVirtual5B8(), UnknownVirtual5C0(), UnknownVirtual5C8(), UnknownVirtual5D0(), UnknownVirtual5D8(), UnknownVirtual5E0();
    virtual void UnknownVirtual5E8(), UnknownVirtual5F0(), UnknownVirtual5F8(), UnknownVirtual600(), UnknownVirtual608(), UnknownVirtual610();
    virtual void UnknownVirtual618(), UnknownVirtual620(), UnknownVirtual628();

    TESObjectCELL* pParentCell;       // +B8
    OBJ_REFR data;                    // +C0
    uint64_t pLoadedData;             // +F0 LOADED_REF_DATA*, not used here
    uint64_t pInventoryList;          // +F8 BGSInventoryList*, not used here
    uint64_t spExtraList;             // +100 BSTSmartPointer<ExtraDataList>, not used here
    unsigned short usRefScale;        // +108
    unsigned char eModelState;        // +10A
    bool bPredestroyed;               // +10B
};

class Actor : public TESObjectREFR
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class hknpBSWorld;

class bhkWorld
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    hknpBSWorld* spWorldNP;  // +60 hkRefPtr<hknpBSWorld>, read as its raw pointer
};

class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
};

void hknpBSWorld_markForWrite(hknpBSWorld* apWorld);   // marks the world for write
void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);   // unmarks the world for write
void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);   // unmarks the world for read

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;   // thread flag at TLS offset 0x1539: the world is already locked


class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        kModActorGrenadeSpeedMult = 0x67   // reasoned name: entry 0x67 of the exe entry point name table is "Mod Actor Grenade Speed Mult"
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

namespace BSRandom
{
    float Float(float afMin, float afMax);
}

namespace bhkUtilFunctions
{
    void AddAngularVelocity(NiAVObject* apObject, const NiPoint3& arVelocity, bool abActivate);
}

extern SettingT<GameSettingCollection> fGrenadeAngularVelocityMin;
extern SettingT<GameSettingCollection> fGrenadeAngularVelocityMax;

class Projectile : public TESObjectREFR
{
public:
    struct ImpactData;
    struct ImpactCreation;

    // Placeholders for Projectile virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual630(), UnknownVirtual638(), UnknownVirtual640(), UnknownVirtual648(), UnknownVirtual650(), UnknownVirtual658();
    virtual void UnknownVirtual660(), UnknownVirtual668(), UnknownVirtual670(), UnknownVirtual678(), UnknownVirtual680(), UnknownVirtual688();
    virtual bool IsMine() const;
    virtual void UnknownVirtual698(), UnknownVirtual6A0(), UnknownVirtual6A8(), UnknownVirtual6B0(), UnknownVirtual6B8();
    virtual void UnknownVirtual6C0(), UnknownVirtual6C8(), UnknownVirtual6D0(), UnknownVirtual6D8(), UnknownVirtual6E0(), UnknownVirtual6E8();
    virtual void UnknownVirtual6F0(), UnknownVirtual6F8(), UnknownVirtual700(), UnknownVirtual708(), UnknownVirtual710(), UnknownVirtual718();

protected:
    virtual unsigned int AddImpact(const ImpactCreation& arCData);
    // Placeholders for Projectile virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual728(), UnknownVirtual730();
    virtual void AddInitialVelocity();

public:
    BSTArray<ImpactData> ImpactsA;                     // +110
    NiTransform kFollowOffset;                         // +130
    NiPointer<bhkNPCollisionObject> spCollisionObject; // +170
    NiPointer<TESObjectREFR> spDroppedRefr;            // +178
    NiPoint3 MovementDirection;                        // +180
    NiPoint3 Velocity;                                 // +18C
    NiPointer<NiLight> spLight;                        // +198
    NiPointer<ActorCause> spActorCause;                // +1A0
    BSPointerHandle<TESObjectREFR> hShooter;           // +1A8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;     // +1AC
    uint64_t hSndHandle;                               // +1B0 BSSoundHandle, not used here
    uint64_t hSndCountdown;                            // +1B8 BSSoundHandle, not used here
    uint64_t pExplosion;                               // +1C0 BGSExplosion*, not used here
    uint64_t pSpell;                                   // +1C8 MagicItem*, not used here
    uint64_t eCastingSource;                           // +1D0 MagicSystem::CastingSource, not used here
    uint64_t pAVEffect;                                // +1D8 EffectSetting*, not used here
    uint64_t spProjectileDBFiles;                      // +1E0 NiPointer<QueuedFile>, not used here
    uint64_t hMuzzleFlashDBHandle;                     // +1E8 model database handle, not used here
    uint64_t spMuzzleFlashArt;                         // +1F0 NiPointer<NiNode>, not used here
    uint64_t pParticles;                               // +1F8 BSMagicShaderParticles*, not used here
    uint64_t eTargetLimb;                              // +200 BGSBodyPartDefs::LIMB_ENUM, not used here
    uint64_t spTargetLimbObj;                          // +208 NiPointer<NiAVObject>, not used here
    uint64_t pClonePoolKey;                            // +210 NiAVObject*, not used here
    float fPower;                                      // +218
    float fSpeedMult;                                  // +21C
    float fRange;                                      // +220
    float fAge;                                        // +224
    float fDamage;                                     // +228
    float fAlpha;                                      // +22C
    float fExplosionTimer;                             // +230
    float fBlinkTimer;                                 // +234
    uint64_t WeaponSourceObject;                       // +238 BGSObjectInstanceT<TESObjectWEAP>, not used here
    uint64_t WeaponSourceInstanceData;                 // +240 second half of WeaponSource, not used here
    uint64_t pAmmoSource;                              // +248 TESAmmo*, not used here
    unsigned int EquipIndex;                           // +250 BGSEquipIndex, not used here
    float fDistanceMoved;                              // +254
    float fMovementDelta;                              // +258
    float fScale;                                      // +25C
    unsigned __int64 uiFlags;                          // +260
    bool bArtRequested;                                // +268
    bool bAnimationsLoaded;                            // +269
};

class GrenadeProjectile : public Projectile
{
public:
    void AddInitialVelocity();

    BGSDecalGroup* pDecalGroup;      // +270
    bool bCollisionGroupReset;       // +278
};

// src: PC_PDB_2019 0x140fb9b10
void GrenadeProjectile::AddInitialVelocity()
{
    if (!IsMine())
    {
        NiPointer<TESObjectREFR> spshooterRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(hShooter), spshooterRef);
        // Form type 0x41: the shooter is an actor.
        if (spshooterRef && (spshooterRef->cFormType == 0x41 ? spshooterRef.m_pObject : 0))
        {
            float fspeedMult = fSpeedMult;
            TESObjectREFR* pShooter = spshooterRef;
            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModActorGrenadeSpeedMult, pShooter->cFormType == 0x41 ? static_cast<Actor*>(pShooter) : 0, &fspeedMult);
            fSpeedMult = fspeedMult;
        }
    }

    bhkWorld* pbhkWorld = pParentCell ? pParentCell->GetbhkWorld() : 0;
    int eMode = 1;
    hknpBSWorld* pWorld;
    if (!bhkAutoWorldMark_UseEmptyMarks)
    {
        pWorld = pbhkWorld ? pbhkWorld->spWorldNP : 0;
        if (pWorld)
            hknpBSWorld_markForWrite(pWorld);
    }
    else
    {
        eMode = 2;
        pWorld = 0;
    }

    Projectile::AddInitialVelocity();

    NiAVObject* p3D = Get3D();
    if (p3D && !IsMine())
    {
        NiPoint3 kDirection(BSRandom::Float(-1.0f, 1.0f), BSRandom::Float(-1.0f, 1.0f), BSRandom::Float(-1.0f, 1.0f));
        float fScale = BSRandom::Float(fGrenadeAngularVelocityMin.uValue.f, fGrenadeAngularVelocityMax.uValue.f);
        NiPoint3 kAngularVelocity(kDirection.x * fScale, kDirection.y * fScale, kDirection.z * fScale);
        bhkUtilFunctions::AddAngularVelocity(p3D, kAngularVelocity, false);
    }

    if (pWorld)
    {
        if (eMode == 0)
            hknpBSWorld_unmarkForRead(pWorld);
        else
            hknpBSWorld_unmarkForWrite(pWorld);
    }
}
}   // namespace ns_GrenadeProjectile_AddInitialVelocity

// @f4 0x140fb9db0  game/ai/combat/GrenadeProjectile.cpp:189
namespace ns_GrenadeProjectile_Track {
class MagicItem;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};



// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// none of them is used here, each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c(); virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c(); virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf(); virtual void Virtualc0(); virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t data_pObjectReference;                         // e0
    uint64_t unke8;                         // e8
    uint64_t pLoadedData;                         // f0
    uint64_t pInventoryList;                         // f8
    uint64_t spExtraList_pPtr;                        // 100
    uint64_t unk108;                        // 108
};

// src: RTTI (Projectile: its TESObjectREFR base is at 0)
// src: modding-community layout (its own virtual functions start at slot c6 of the primary virtual table; the
// members start at 110, with the handle of the shooter at 1a8 and the spell at 1c8)
class Projectile : public TESObjectREFR
{
public:
    virtual void Virtualc6(); virtual void Virtualc7(); virtual void Virtualc8(); virtual void Virtualc9();
    virtual void Virtualca(); virtual void Virtualcb(); virtual void Virtualcc(); virtual void Virtualcd();
    virtual void Virtualce(); virtual void Virtualcf(); virtual void Virtuald0(); virtual void Virtuald1();
    // src: PC_PDB_2019 (slot d2; GrenadeProjectile fills it with GrenadeProjectile::IsMine, 0x140fb9950)
    virtual bool IsMine() const;

    // src: reasoned name (the handle of the reference that fired the projectile, handed out as a copy)
    BSPointerHandle<TESObjectREFR> GetShooterHandle() const { return shooter; }

    uint64_t ImpactsA_pBuffer;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint64_t unk130;                        // 130
    uint64_t unk138;                        // 138
    uint64_t unk140;                        // 140
    uint64_t unk148;                        // 148
    uint64_t unk150;                        // 150
    uint64_t unk158;                        // 158
    uint64_t unk160;                        // 160
    uint64_t unk168;                        // 168
    uint64_t spCollisionObject_m_pObject;                        // 170
    uint64_t spDroppedRefr_m_pObject;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t spLight_m_pObject;                        // 198
    uint64_t spActorCause_m_pObject;                        // 1a0
    BSPointerHandle<TESObjectREFR> shooter; // 1a8
    uint32_t hDesiredTarget_iBits;                        // 1ac
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t pExplosion;                        // 1c0
    MagicItem* spell;                       // 1c8  the spell a magic projectile was cast with
};

// src: PC_PDB_2019 (GrenadeProjectile: its Projectile base is at 0)
class GrenadeProjectile : public Projectile
{
public:
    void Track();
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter
{
public:
    void TrackRune(GrenadeProjectile* apGrenade);   // src: PC_PDB_2019 0x140eb7920
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// The player as a reference: the constructor of PlayerCharacter stores the new object here.
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
// src: modding-community layout (the pointer to the player character)
extern PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 0x140fb9db0
void GrenadeProjectile::Track()
{
    // Only a rune is tracked: a mine that was cast as a spell (the two tests Projectile::IsRune makes).
    if (IsMine() && spell) {
        // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
        // destructor compiles to different code (the pointer is read from the stack again before the release).
        BSScopedHandleRef<TESObjectREFR> spshooter(LookupRefByHandle(GetShooterHandle()));
        // A rune the player cast is handed to the player character, which keeps the list of the player's runes.
        if (spshooter && spshooter == TESObjectREFR_pPlayerRefr)
            pPlayer_2->TrackRune(this);
    }
}
}   // namespace ns_GrenadeProjectile_Track

// @f4 0x140fba040  game/ai/combat/GrenadeProjectile.cpp:201
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_GrenadeProjectile_Handle3DLoaded {
// src: PC_PDB_2019 0x140fba040  GrenadeProjectile::Handle3DLoaded (Game/Ai/Combat/GrenadeProjectile.cpp)
// src: skyrim_decomp reconstruction/skyrim_shared/refs/GrenadeProjectile_7ecca0.cpp:8 (flag block, TestBit)
// src: PC_PDB_2019 layouts: GrenadeProjectile, Projectile, bhkPickData, hknpAllHitsCollector,
//      hknpCollisionQueryCollector, hknpCollisionResult, IMovementState (slot 16), OBJ_REFR, BGSProjectileData
// Havok inline members are HK_FORCE_INLINE in the Havok SDK, written here as __forceinline.
#define NIPOINT3A_SPECIAL_MEMBERS

class bhkWorld;
class hknpBSWorld : public hkReferencedObject {};

class CFilter
{
public:
    CFilter() : uiFilter(0) {}
    unsigned int uiFilter;
};

struct hknpBodyIdBaseDiscriminant {};
struct hknpMaterialIdBaseDiscriminant {};
struct hknpCollisionQueryType { enum Enum { UNDEFINED = 0 }; };

// size 0x60
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned int> m_shapeKey;
        hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
        hkPadSpu<unsigned __int64> m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;   // HK_REAL_MAX
        m_queryBodyInfo.m_bodyId.m_value = 0x7fffffff;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId.m_value = 0x7fffffff;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned int> m_hitResult;
};

// size 0x20
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    __forceinline hknpCollisionQueryCollector() : m_hints(0) {}
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// size 0x3f0
class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    __forceinline hknpAllHitsCollector() { reset(); }
    virtual __forceinline ~hknpAllHitsCollector() { reset(); }
    virtual __forceinline void reset()
    {
        m_hits.clear();
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;
    virtual void addHit(const hknpCollisionResult& hit);

    hkInplaceArray<hknpCollisionResult, 10, hkContainerHeapAllocator> m_hits;
};

// size 0xe0
class bhkPickData
{
public:
    enum COLLECTOR_TYPE { COLLECTOR_ALL_HITS = 0 };

    bhkPickData(CFilter aFilter, const NiPoint3A& arStart, const NiPoint3A& arEnd);
    __forceinline ~bhkPickData() {}   // body = the game's kept copy 0x1400203f0 (spCastWorld release)

    unsigned char npCastQuery[0x60];   // hknpRayCastQuery
    unsigned char npResult[0x60];      // hknpRayCastQueryResult
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    COLLECTOR_TYPE eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};

class bhkWorld
{
public:
    bool PickObject(bhkPickData& arPickData);
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};


class BGSProjectile
{
public:
    unsigned char pad_0000[0xc0];
    BGSProjectileData Data;
};

struct IMovementState
{
    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID();
    virtual void DoGetPathingLocation(void* arLocation);
    virtual void DoGetLocation(NiPoint3& arLocation);
    virtual void DoGetEulerAngles(NiPoint3& arAngles);
    virtual float DoGetMovementSpeed();
    virtual float DoGetAnimationSpeed();
    virtual float DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed(NiPoint3& arSpeed);
    virtual void DoGetMovementRotation(NiPoint3& arRotation);
    virtual bool DoGetCurrentMaxSpeeds(void* arSpeeds);
    virtual float DoGetMovementRadius();
    virtual float DoGetMovementWidth();
    virtual float DoGetMovementLength();
    virtual float DoGetMovementHeight();
    virtual float DoGetMovementPitch();
    virtual float DoGetLookingHeight();
};

class PlayerCharacter
{
public:
    TESObjectCELL* GetParentCell() const { return pParentCell; }

    unsigned char pad_0000[0xb8];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    unsigned char pad_00f0[0x38];
    IMovementState actorState;   // Actor's ActorState base at 0x128
};

extern unsigned int hPlayer_2;       // the player's handle
extern PlayerCharacter* pPlayer_2;   // the player

class Projectile
{
public:
    BGSProjectile* GetProjectileBase() const;
    void GetCollisionFilter(CFilter& arFilter) const;
    static bool ProcessTargetPick(bhkPickData& arPickData, Projectile* apProjectile);

    unsigned char pad_0000[0xb8];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    unsigned char pad_00f0[0x20];
};

class TESForm;
class GrenadeProjectile : public Projectile
{
public:
    void Handle3DLoaded();
    void Track();

    unsigned char pad_0110[0x98];
    unsigned int hShooter;
    unsigned int hDesiredTarget;
    unsigned char pad_01b0[0x88];
    TESForm* WeaponSource;       // BGSObjectInstanceT<TESObjectWEAP>::pObject
    TBO_InstanceData* WeaponSourceData;   // BGSObjectInstanceT<TESObjectWEAP>::pInstanceData
    unsigned char pad_0248[0x18];
    unsigned __int64 uiFlags;
};

template <class T>
inline bool TestBit(T aValue, int aiBit)
{
    return (aValue >> aiBit) & 1;
}

void GrenadeProjectile::Handle3DLoaded()
{
    Track();
    uiFlags |= 4;
    if (TestBit(uiFlags, 10)) {
        uiFlags |= 2;
    }
    if (TestBit(GetProjectileBase()->Data.iFlags, 1) && !TestBit(GetProjectileBase()->Data.iFlags, 2)) {
        uiFlags |= 0x2000;
    } else {
        uiFlags &= ~0x2000ull;
    }
    uiFlags |= 0x8000;

    if (hShooter == hPlayer_2 && WeaponSource && pParentCell && pParentCell->GetHavokWorld()) {
        CFilter filter;
        hknpAllHitsCollector collector;
        GetCollisionFilter(filter);

        // NiPoint3A is 16-byte aligned in the game (OBJ_REFR is 0x30 in the PDB); the kit header does not say so yet
        __declspec(align(16)) NiPoint3A offset;
        offset.z = pPlayer_2->actorState.DoGetLookingHeight();
        offset.x = 0.0f;
        offset.y = 0.0f;
        __declspec(align(16)) NiPoint3A start;
        start = pPlayer_2->data.Location;
        start += offset;

        bhkPickData pd(filter, start, data.Location);
        pd.pnpCollector = &collector;
        pd.eCollectorType = bhkPickData::COLLECTOR_ALL_HITS;
        if (pPlayer_2->GetParentCell()->GetHavokWorld()->PickObject(pd)) {
            ProcessTargetPick(pd, this);
        }
    }
}
}   // namespace ns_GrenadeProjectile_Handle3DLoaded
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

// @f4 0x140fba2f0  game/ai/combat/GrenadeProjectile.cpp:616
#pragma push_macro("VSLOT")
namespace ns_GrenadeProjectile_SetVelocityDamping {
struct hknpMotionIdBaseDiscriminant;


struct hknpMotionId : public hkHandle<hkUint32, 0x7fffffff, hknpMotionIdBaseDiscriminant>
{
    hknpMotionId() {}
};

struct hknpMotionPropertiesId
{
    hknpMotionPropertiesId() {}
    hkUint16 m_value;
};

class __declspec(align(16)) hknpMotionProperties
{
public:
    hkUint32 m_isExclusive;                  // 00
    hkUint32 m_flags;                        // 04
    float m_gravityFactor;                   // 08
    float m_timeFactor;                      // 0C
    float m_maxLinearSpeed;                  // 10
    float m_maxAngularSpeed;                 // 14
    float m_linearDamping;                   // 18
    float m_angularDamping;                  // 1C
    hkUint8 m_pad20[0x40 - 0x20];
};

class hknpMotionPropertiesLibrary
{
public:
    hknpMotionPropertiesId addEntry(const hknpMotionProperties& motionProperties);

    __forceinline const hknpMotionProperties& getEntry(hknpMotionPropertiesId id) const { return m_entries[id.m_value]; }

    hkUint8 m_pad00[0x28];
    hknpMotionProperties* m_entries;         // 28
};

class hknpBody
{
public:
    hkUint8 m_pad00[0x68];
    hknpMotionId m_motionId;                 // 68
    hkUint8 m_pad6c[0x90 - 0x6c];
};

class hknpMotion
{
public:
    hkUint8 m_pad00[0x38];
    hknpMotionPropertiesId m_motionPropertiesId;   // 38
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    struct WriteScope
    {
        WriteScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireWriteAccess(); }
        ~WriteScope() { m_pCheck->releaseWriteAccess(); }
        hknpThreadSafetyCheck* m_pCheck;
    };

    struct ReadScope
    {
        ReadScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireReadAccess(); }
        ~ReadScope() { m_pCheck->releaseReadAccess(); }
        hknpThreadSafetyCheck* m_pCheck;
    };

    hkUint8 m_data[0x28];
};

class hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::ReadScope scope(&m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    __forceinline const hknpMotionPropertiesLibrary* getMotionPropertiesLibrary() const
    {
        hknpThreadSafetyCheck::ReadScope scope(&m_threadSafetyCheck);
        return m_motionPropertiesLibrary;
    }

    __forceinline hknpMotionPropertiesLibrary* accessMotionPropertiesLibrary()
    {
        hknpThreadSafetyCheck::WriteScope scope(&m_threadSafetyCheck);
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        return m_motionPropertiesLibrary;
    }

    hkUint8 m_pad000[0x20];
    hkArray<hknpBody> m_bodies;                               // 020
    hkUint8 m_pad030[0x5d0 - 0x30];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;   // 5D0
    hkUint8 m_pad5d8[0x690 - 0x5d8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;        // 690
};

// stand-in for the Bethesda hknpWorld subclass
class hknpBSWorld : public hknpWorld
{
public:
    hknpMotion& accessMotion(hknpMotionId motionId);

    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

class bhkWorld
{
public:
    hkUint8 pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->markForWrite();
    }

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Lock();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};



namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

#define VSLOT(n) virtual void VirtualSlot##n();

class GrenadeProjectile
{
public:
    VSLOT(00) VSLOT(01) VSLOT(02) VSLOT(03) VSLOT(04) VSLOT(05) VSLOT(06) VSLOT(07) VSLOT(08) VSLOT(09)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60) VSLOT(61) VSLOT(62) VSLOT(63) VSLOT(64) VSLOT(65) VSLOT(66) VSLOT(67) VSLOT(68) VSLOT(69)
    VSLOT(70) VSLOT(71) VSLOT(72) VSLOT(73) VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)

    hkUint8 pad008[0xb8 - 0x8];
    TESObjectCELL* pParentCell;   // B8

protected:
    void SetVelocityDamping(float afLinearDamping, float afAngularDamping);
};

// src: PC_PDB_2019 0x140fba2f0
void GrenadeProjectile::SetVelocityDamping(float afLinearDamping, float afAngularDamping)
{
    bhkWorld* pWorld = pParentCell ? pParentCell->GetHavokWorld() : 0;
    bhkNPCollisionObject* pCollisionObject = bhkUtilFunctions::FindFirstCollisionObject(Get3D());
    if (pWorld && pCollisionObject)
    {
        bhkWorldLock lock(pWorld, bhkWorldLock::kWrite);
        hknpBodyId bodyId = pCollisionObject->GetBodyId();
        if (bodyId.isValid())
        {
            const hknpBody& body = pWorld->pWorld->getBody(bodyId);
            hknpMotion& motion = pWorld->pWorld->accessMotion(body.m_motionId);
            hknpMotionProperties motionProperties = pWorld->pWorld->getMotionPropertiesLibrary()->getEntry(motion.m_motionPropertiesId);
            if (afLinearDamping >= 0.0f)
                motionProperties.m_linearDamping = afLinearDamping;
            if (afAngularDamping >= 0.0f)
                motionProperties.m_angularDamping = afAngularDamping;
            motion.m_motionPropertiesId = pWorld->pWorld->accessMotionPropertiesLibrary()->addEntry(motionProperties);
        }
    }
}
}   // namespace ns_GrenadeProjectile_SetVelocityDamping
#pragma pop_macro("VSLOT")
