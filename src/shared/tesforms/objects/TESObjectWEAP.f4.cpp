// Functions of shared/tesforms/objects/TESObjectWEAP in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include <new>
#include <stdlib.h>
#include <xmmintrin.h>
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "NiPoint2.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSExtraData.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSPreloadable.h"
#include "shared/FormFactoryBase.h"
#include "shared/SaveSource.h"
#include "NiAVObject.h"
#include "shared/HandleManager.h"
#include "ENUM_FORM_ID.h"
#include "SEX.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/BSDataBufferHeapAllocator.h"
#include "types/NiNode.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/CombatController.h"
#include "types/TESObjectCELL.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSKeyword.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSEquipType.h"
#include "types/BGSBlockBashData.h"
#include "types/BGSInstanceNamingRulesForm.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BGSMessageIcon.h"
#include "types/BGSPickupPutdownSounds.h"

// @f4 0x14034a9d0  shared/tesforms/objects/TESObjectWEAP.cpp:2510
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESObjectWEAP_EjectShellCasing {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 TESObjectWEAP::EjectShellCasing 0x14034a9d0 (TESObjectWEAP.obj)

class TESAmmo;
class TESObjectREFR;
class Actor;
class PlayerCharacter;
class AIProcess;
class TESBoundObject;

class TBO_InstanceData
{
};

// src: PC_PDB_2019 class NiPoint3A (16-byte aligned, size 0x10; kit header lacks align(16), copy ctor and SqrLength)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    NiPoint3A(const NiPoint3A& pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); }
    NiPoint3A(const __m128& kV) { _mm_store_ps(&x, kV); }
    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }

    float SqrLength() const
    {
        __m128 v = _mm_mul_ps(*this, *this);
        __m128 t1 = _mm_shuffle_ps(v, v, 0x99);
        __m128 t2 = _mm_shuffle_ps(t1, t1, 0x55);
        return _mm_cvtss_f32(_mm_add_ss(_mm_add_ss(v, t1), t2));
    }

    unsigned char pad_000c[0x4];
};



// src: PC_PDB_2019 struct OBJ_REFR (size 0x30)
struct __declspec(align(16)) OBJ_REFR
{
    NiPoint3A Angle;                    // 0x00
    NiPoint3A Location;                 // 0x10
    TESBoundObject* pObjectReference;   // 0x20
};


// src: PC_PDB_2019 class TESModel (BaseFormComponent@0, cModel@0x8, GetModel at slot 7 +0x38)
class TESModel : public BaseFormComponent
{
public:
    virtual const char* GetModel() const;   // slot 7 (+0x38)

    unsigned int GetModelLength() const { return cModel.QLength(); }

    BSFixedString cModel;           // 0x08
    unsigned char pad_0010[0x20];   // 0x10
};

// src: PC_PDB_2019 class TESAmmo (ShellCasing@0x180, size 0x1b0)
class TESAmmo
{
public:
    TESModel& QShellCasing() { return ShellCasing; }

    unsigned char pad_0000[0x180];  // 0x000
    TESModel ShellCasing;           // 0x180
};



// src: PC_PDB_2019 class TESObjectREFR (TESForm@0, pParentCell@0xb8, data@0xc0, size 0x110)
// Private stand-in needed for vtable slots 142 (+0x470), 163 (+0x518), 172 (+0x560) and private static pPlayerRefr.
class TESObjectREFR : public TESForm
{
public:
    virtual void pad_vfunc_074();
    virtual void pad_vfunc_075();
    virtual void pad_vfunc_076();
    virtual void pad_vfunc_077();
    virtual void pad_vfunc_078();
    virtual void pad_vfunc_079();
    virtual void pad_vfunc_080();
    virtual void pad_vfunc_081();
    virtual void pad_vfunc_082();
    virtual void pad_vfunc_083();
    virtual void pad_vfunc_084();
    virtual void pad_vfunc_085();
    virtual void pad_vfunc_086();
    virtual void pad_vfunc_087();
    virtual void pad_vfunc_088();
    virtual void pad_vfunc_089();
    virtual void pad_vfunc_090();
    virtual void pad_vfunc_091();
    virtual void pad_vfunc_092();
    virtual void pad_vfunc_093();
    virtual void pad_vfunc_094();
    virtual void pad_vfunc_095();
    virtual void pad_vfunc_096();
    virtual void pad_vfunc_097();
    virtual void pad_vfunc_098();
    virtual void pad_vfunc_099();
    virtual void pad_vfunc_100();
    virtual void pad_vfunc_101();
    virtual void pad_vfunc_102();
    virtual void pad_vfunc_103();
    virtual void pad_vfunc_104();
    virtual void pad_vfunc_105();
    virtual void pad_vfunc_106();
    virtual void pad_vfunc_107();
    virtual void pad_vfunc_108();
    virtual void pad_vfunc_109();
    virtual void pad_vfunc_110();
    virtual void pad_vfunc_111();
    virtual void pad_vfunc_112();
    virtual void pad_vfunc_113();
    virtual void pad_vfunc_114();
    virtual void pad_vfunc_115();
    virtual void pad_vfunc_116();
    virtual void pad_vfunc_117();
    virtual void pad_vfunc_118();
    virtual void pad_vfunc_119();
    virtual void pad_vfunc_120();
    virtual void pad_vfunc_121();
    virtual void pad_vfunc_122();
    virtual void pad_vfunc_123();
    virtual void pad_vfunc_124();
    virtual void pad_vfunc_125();
    virtual void pad_vfunc_126();
    virtual void pad_vfunc_127();
    virtual void pad_vfunc_128();
    virtual void pad_vfunc_129();
    virtual void pad_vfunc_130();
    virtual void pad_vfunc_131();
    virtual void pad_vfunc_132();
    virtual void pad_vfunc_133();
    virtual void pad_vfunc_134();
    virtual void pad_vfunc_135();
    virtual void pad_vfunc_136();
    virtual void pad_vfunc_137();
    virtual void pad_vfunc_138();
    virtual void pad_vfunc_139();
    virtual void pad_vfunc_140();
    virtual void pad_vfunc_141();
    virtual bool Is3rdPersonVisible() const;   // slot 142 (+0x470)
    virtual void pad_vfunc_143();
    virtual void pad_vfunc_144();
    virtual void pad_vfunc_145();
    virtual void pad_vfunc_146();
    virtual void pad_vfunc_147();
    virtual void pad_vfunc_148();
    virtual void pad_vfunc_149();
    virtual void pad_vfunc_150();
    virtual void pad_vfunc_151();
    virtual void pad_vfunc_152();
    virtual void pad_vfunc_153();
    virtual void pad_vfunc_154();
    virtual void pad_vfunc_155();
    virtual void pad_vfunc_156();
    virtual void pad_vfunc_157();
    virtual void pad_vfunc_158();
    virtual void pad_vfunc_159();
    virtual void pad_vfunc_160();
    virtual void pad_vfunc_161();
    virtual void pad_vfunc_162();
    virtual const BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>& GetBiped() const;   // slot 163 (+0x518)
    virtual void pad_vfunc_164();
    virtual void pad_vfunc_165();
    virtual void pad_vfunc_166();
    virtual void pad_vfunc_167();
    virtual void pad_vfunc_168();
    virtual void pad_vfunc_169();
    virtual void pad_vfunc_170();
    virtual void pad_vfunc_171();
    virtual void GetLinearVelocity(NiPoint3& arVelocity) const;   // slot 172 (+0x560)

    TESObjectCELL* GetParentCell() const { return pParentCell; }
    const NiPoint3A& GetLocationOnReference() const { return data.Location; }
    bool QIsPlayer() const { return this == pPlayerRefr; }

    unsigned char pad_0020[0x98];   // 0x020
    TESObjectCELL* pParentCell;     // 0x0b8
    OBJ_REFR data;                  // 0x0c0
    unsigned char pad_00f0[0x20];   // 0x0f0

private:
    static TESObjectREFR* pPlayerRefr;   // 0x1459d6fd0
};

// src: PC_PDB_2019 class Actor (pCurrentProcess@0x300)
class Actor : public TESObjectREFR
{
public:
    TESAmmo* GetCurrentAmmo(BGSEquipIndex aEquipIndex) const;
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }

    unsigned char pad_0110[0x1f0];  // 0x110
    AIProcess* pCurrentProcess;     // 0x300
};

// src: PC_PDB_2019 class PlayerCharacter
class PlayerCharacter : public Actor
{
};

// src: PC_PDB_2019 class AIProcess
class AIProcess
{
public:
    NiNode* GetWeaponBone(
        const Actor& arActor,
        const BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>& aspBiped,
        BGSEquipIndex aEquipIndex);
};

// src: PC_PDB_2019 class BGSObjectInstance / BGSObjectInstanceT<T>
class BGSObjectInstance
{
public:
    TESForm* pObject;                 // 0x00
    TBO_InstanceData* pInstanceData;  // 0x08
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    T* QObject() const { return static_cast<T*>(pObject); }
    const typename T::InstanceData* QInstanceData() const
    {
        return static_cast<const typename T::InstanceData*>(pInstanceData);
    }
};

// src: PC_PDB_2019 class TESObjectWEAP (TESForm@0, WeaponData@0x198, InstanceData::pAmmo@0x68)
class TESObjectWEAP : public TESForm
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        unsigned char pad_0000[0x68];   // 0x00
        TESAmmo* pAmmo;                 // 0x68
        unsigned char pad_0070[0xc8];   // 0x70
    };

    struct Data : InstanceData
    {
    };

    TESAmmo* QAmmo(const InstanceData* apInstanceData) const
    {
        return apInstanceData ? apInstanceData->pAmmo : WeaponData.pAmmo;
    }

    static void EjectShellCasing(
        TESObjectREFR& arShooter,
        const BGSObjectInstanceT<TESObjectWEAP>& arWeapon,
        BGSEquipIndex aEquipIndex);

    unsigned char pad_0020[0x178];  // 0x020
    Data WeaponData;                // 0x198
};

void* AllocateDefaultAlignedBytes(size_t auiSize);

// src: PC_PDB_2019 class BSTempEffectDebris (size 0x48)
class BSTempEffectDebris : public NiRefObject
{
public:
    static void* operator new(size_t auiSize)
    {
        return AllocateDefaultAlignedBytes(auiSize);
    }

    BSTempEffectDebris(
        TESObjectCELL* apCell,
        float afLifetime,
        const char* apFilename,
        TESObjectREFR* apShooter,
        const NiPoint3& arPosition,
        const NiMatrix3& arRotation,
        const NiPoint3& arLinearVelocity,
        const NiPoint3& arAngularVelocity,
        float afScale,
        bool abUseDebrisCounter,
        bool abForceDelete,
        bool ab1stPerson);

    unsigned char pad_0010[0x38];   // 0x10
};

namespace BSRandom
{
    float Float(float afMin, float afMax);
}

struct ShellCasingConnectPointVisitor
{
    bool* pbFound;
    NiPoint3* pkPosition;
    NiMatrix3* pkRotation;
};

int BSVisit_TraverseScenegraphNodes_lambda_d3dcc050(NiAVObject* apObject, const ShellCasingConnectPointVisitor& arVisitor);
NiAVObject* Main_WorldRootCamera();
void atexit_TESObjectWEAP_EjectShellCasing_strCasingConnect();

extern NiPointer<PlayerCharacter> pPlayer;
extern SettingT<GameSettingCollection> fGunShellCameraDistance;
extern SettingT<GameSettingCollection> fGunShellDirectionRandomize;
extern SettingT<GameSettingCollection> fGunShellEjectSpeed;
extern SettingT<GameSettingCollection> fGunShellRotateSpeed;
extern SettingT<GameSettingCollection> fGunShellLifetime;

extern uint32_t Main_iSceneIsComplex;
extern BSFixedString strCasingConnect;
extern uint32_t S20_TESObjectWEAP;
extern const NiPoint3 NiPoint3_INFINITY_POINT3;
extern const NiMatrix3 NiMatrix3_IDENTITY;
extern const NiPoint3 NiTransform_PlayerAdjust;

static_assert(offsetof(TESObjectREFR, pParentCell) == 0xb8, "pParentCell offset");
static_assert(offsetof(TESObjectREFR, data) == 0xc0, "data offset");
static_assert(offsetof(Actor, pCurrentProcess) == 0x300, "pCurrentProcess offset");
static_assert(offsetof(TESAmmo, ShellCasing) == 0x180, "ShellCasing offset");
static_assert(offsetof(TESModel, cModel) == 0x8, "cModel offset");
static_assert(sizeof(BSTempEffectDebris) == 0x48, "BSTempEffectDebris size");
static_assert(offsetof(NiAVObject, m_kWorld) == 0x70, "m_kWorld offset");
static_assert(offsetof(TESObjectWEAP::InstanceData, pAmmo) == 0x68, "pAmmo offset");
static_assert(offsetof(TESObjectWEAP, WeaponData) == 0x198, "WeaponData offset");

void TESObjectWEAP::EjectShellCasing(
    TESObjectREFR& arSource,
    const BGSObjectInstanceT<TESObjectWEAP>& arWeapon,
    BGSEquipIndex aEquipIndex)
{
    TESObjectWEAP* pWeap = arWeapon.QObject();
    if (!pWeap)
    {
        return;
    }

    Actor* pActor = (arSource.cFormType == 0x41) ? static_cast<Actor*>(&arSource) : nullptr;
    TESAmmo* pAmmo = pActor ? pActor->GetCurrentAmmo(aEquipIndex) : pWeap->QAmmo(arWeapon.QInstanceData());
    if (!pAmmo || pAmmo->QShellCasing().GetModelLength() == 0 || Main_iSceneIsComplex != 0)
    {
        return;
    }

    if ((S20_TESObjectWEAP & 1) == 0)
    {
        S20_TESObjectWEAP |= 1;
        new (&strCasingConnect) BSFixedString("P-Casing");
        atexit(atexit_TESObjectWEAP_EjectShellCasing_strCasingConnect);
    }

    NiNode* pWeaponBone = nullptr;
    AIProcess* pProcess = pActor ? pActor->GetCurrentProcess() : nullptr;
    if (pProcess)
    {
        pWeaponBone = pProcess->GetWeaponBone(*pActor, pActor->GetBiped(), aEquipIndex);
    }

    bool bfoundCasingConnect = false;
    NiPoint3 shellTranslate = NiPoint3_INFINITY_POINT3;
    NiMatrix3 shellRotate = NiMatrix3_IDENTITY;
    if (pWeaponBone)
    {
        ShellCasingConnectPointVisitor visitor = { &bfoundCasingConnect, &shellTranslate, &shellRotate };
        BSVisit_TraverseScenegraphNodes_lambda_d3dcc050(pWeaponBone, visitor);
    }

    if (!bfoundCasingConnect)
    {
        return;
    }

    bool bIsPlayer = pActor && pActor->QIsPlayer();
    if (bIsPlayer)
    {
        shellTranslate += NiTransform_PlayerAdjust;
    }

    NiAVObject* pCamera = Main_WorldRootCamera();
    if ((arSource.GetLocationOnReference() - NiPoint3A(pCamera->m_kWorld.m_Translate)).SqrLength() >
        fGunShellCameraDistance.Float() * fGunShellCameraDistance.Float())
    {
        return;
    }

    NiPoint3 shellLinearVelocity(
        shellRotate.m_pEntry[2].v.x,
        shellRotate.m_pEntry[2].v.y,
        shellRotate.m_pEntry[2].v.z);

    shellLinearVelocity += NiPoint3(
        BSRandom::Float(-fGunShellDirectionRandomize.Float(), fGunShellDirectionRandomize.Float()),
        BSRandom::Float(-fGunShellDirectionRandomize.Float(), fGunShellDirectionRandomize.Float()),
        BSRandom::Float(-fGunShellDirectionRandomize.Float(), fGunShellDirectionRandomize.Float()));
    shellLinearVelocity *= fGunShellEjectSpeed.Float();

    NiPoint3 sourceVelocity;
    arSource.GetLinearVelocity(sourceVelocity);
    shellLinearVelocity += sourceVelocity;

    NiPoint3 shellAngularVelocity(fGunShellRotateSpeed.Float(), 0.0f, 0.0f);
    shellAngularVelocity = shellRotate * shellAngularVelocity;

    NiPointer<BSTempEffectDebris> spDebris(new BSTempEffectDebris(
        arSource.GetParentCell(),
        fGunShellLifetime.Float(),
        pAmmo->QShellCasing().GetModel(),
        &arSource,
        shellTranslate,
        shellRotate,
        shellLinearVelocity,
        shellAngularVelocity,
        1.0f,
        false,
        true,
        bIsPlayer && !pPlayer->Is3rdPersonVisible()));
}
}   // namespace ns_TESObjectWEAP_EjectShellCasing
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14034b360  shared/tesforms/objects/TESObjectWEAP.cpp:1541
namespace ns_TESObjectWEAP_ClearData {
extern __declspec(thread) unsigned etMemContextS;
class MemoryContextScope {
    unsigned previous;
public:
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
};
struct WeaponEntry {
    unsigned formID;
    WeaponEntry* next;
};
extern WeaponEntry* MeleeAttackSpeedMap_pTable;
extern WeaponEntry* MeleeAttackSpeedMap_pTerminator;
extern unsigned MeleeAttackSpeedMap_uiSize, MeleeAttackSpeedMap_uiFree;
extern void BSCRC32_GenerateCRC_2(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
extern void TESObjectWEAP_InstanceData_Clear(void *self);
class TESObjectWEAP {
public:
    char formHeader[8];
    unsigned formFlags, formID;
    char components[0x180];
    struct InstanceData {
        void* virtuals;
        long refCount;
        char soundAndAmmo[124];
        void* pAimModel;
        void* pZoomData;
        char additionalData[160];
    } WeaponData;
    BGSModelMaterialSwap* p1stPersonModel;
    bool IsInitialized() const { return ((formFlags >> 3) & 1) != 0; }
    virtual void ClearData();
};

// src: PC_PDB_2019 0x14034b360
void TESObjectWEAP::ClearData()
{
    MemoryContextScope context(0x62);
    if (!IsInitialized()) {
        WeaponData.pAimModel = 0;
        WeaponData.pZoomData = 0;
    }
    TESObjectWEAP_InstanceData_Clear(&WeaponData);
    if (WeaponData.refCount)
        _InterlockedDecrement(&WeaponData.refCount);
    delete p1stPersonModel;
    p1stPersonModel = 0;
    unsigned key = formID;
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    if (MeleeAttackSpeedMap_pTable) {
        WeaponEntry* entry = &MeleeAttackSpeedMap_pTable[hash & (MeleeAttackSpeedMap_uiSize - 1)];
        if (entry->next) {
            WeaponEntry* previous = 0;
            do {
                if (entry->formID == key) {
                    WeaponEntry* next = entry->next;
                    if (next == MeleeAttackSpeedMap_pTerminator) {
                        if (previous)
                            previous->next = MeleeAttackSpeedMap_pTerminator;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                        next->next = 0;
                    }
                    ++MeleeAttackSpeedMap_uiFree;
                    break;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != MeleeAttackSpeedMap_pTerminator);
        }
    }
}
}   // namespace ns_TESObjectWEAP_ClearData

// @f4 0x14034d490  shared/tesforms/objects/TESObjectWEAP.cpp:2332
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
namespace ns_TESObjectWEAP_Fire {
// TESObjectWEAP::Fire
// src: PDB 1.10.155 (class, struct, member, method, parameter, local and enumeration names, bases, layouts,
// virtual slots and template arguments of the stand-in types; untouched ranges are gaps named by their offset)
//
// The special-members switches are the shared headers' own: the arrays, NiPoint2 and the reference count are
// built, destroyed and released inline here, as the game's code does.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS

class AIProcess;
class Actor;
class AlchemyItem;
class BGSProjectile;
class MagicItem;
class TESObjectREFR;
class TESObjectWEAP;

// src: PDB 1.10.155 (the policy and Release): the last reference deletes the object
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr)
        {
            if (apPtr->DecRef() == 0)
                delete apPtr;
        }
    }
};

// src: PDB 1.10.155 (class template, member, GetPtr)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (the manager and its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class Handle>
class BSPointerHandleManager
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

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: a
// class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the interface and both GetSmartPointer overloads with their parameters): the handle's entry
// gives the object, kept only while the entry is in use, has the handle's age and the object still names that
// entry (the bits of its count from eleven up); a stale handle that may be changed is cleared
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }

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

// src: PDB 1.10.155 (class template, base, the two constructors from a handle)
template <class ManagerInterface>
class BSPointerHandleSmartPointer;

// src: PDB 1.10.155 (the instances over a manager interface)
template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(aHandle, *this);
    }
    BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(aHandle, *this);
    }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > ObjectRefHandlePtr;

// src: PDB 1.10.155 (class, base, GetForcedTarget)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ObjectRefHandle GetForcedTarget();

    uint8_t gap04[0x24];
};

// src: PDB 1.10.155 (class, bases, members, methods)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void PlayWeaponFireSounds();
    bool QIsPlayer() const { return this == pPlayerRefr; }
    TESObjectCELL* GetParentCell() const { return pParentCell; }

    uint8_t gap030[0x88];
    TESObjectCELL* pParentCell;
    uint8_t gap0c0[0x40];
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    uint8_t gap108[0x8];

private:
    static TESObjectREFR* pPlayerRefr;
};

// src: PDB 1.10.155 (class template, bases, methods and parameters)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    BSTArray(unsigned int aiReserveSize) { InitialReserve(aiReserveSize); }
    ~BSTArray() { Clear(true); }

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }

    bool SetSize(unsigned int aiNewSize)
    {
        bool result = true;
        if (aiNewSize == 0)
        {
            Clear(false);
        }
        else if (aiNewSize == size)
        {
            result = true;
        }
        else if (aiNewSize > this->QAllocSize())
        {
            if (this->QAllocSize() == 0)
                result = this->Allocate(aiNewSize, sizeof(T));
            else
                result = this->Reallocate(aiNewSize, size, 0, 0, sizeof(T));
            if (result)
                ConstructDefaultItems(size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            DestructItems(aiNewSize, size - aiNewSize);
        }
        else
        {
            ConstructDefaultItems(size, aiNewSize - size);
        }
        if (result)
            size = aiNewSize;
        return result;
    }

    template <class Source>
    unsigned int Add(Source aP0)
    {
        unsigned int index = AddUninitialized();
        if (index != 0xFFFFFFFF)
            ConstructItems<Source>(index, 1, aP0);
        return index;
    }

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

private:
    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BlockAllocator>(this), aiReserveSize, sizeof(T));
    }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    template <class Source>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, Source aP0)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0);
            ++item;
        }
    }

    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T;
            ++item;
        }
    }

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            item->~T();
            ++item;
        }
    }
};

// src: PDB 1.10.155 (class template, base, constructors)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    BSScrapArray(unsigned int auiReserveSize) : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize) {}
};

// src: PDB 1.10.155 (class, methods)
class AimModel
{
public:
    void CalculateFireVecs(float afYawRad, float afPitchRad, float afConeRadiusMult, BSScrapArray<NiPoint2>& arCalculatedVectors) const;
    void ApplyShotRecoil();
};

// src: PDB 1.10.155 (members)
struct AMMO_DATA
{
    BGSProjectile* pProjectile;
    unsigned int uiHealth;
    unsigned char cFlags;
    float fDamage;
};

// src: PDB 1.10.155 (class, member data)
class TESAmmo : public TESForm
{
public:
    uint8_t gap020[0x140];
    AMMO_DATA data;
};


// src: PDB 1.10.155 (class, members, the assignment)
class BGSObjectInstance
{
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (class template, base, methods)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    T* QObject() const { return static_cast<T*>(pObject); }
    const typename T::InstanceData* QInstanceData() const { return static_cast<const typename T::InstanceData*>(spInstanceData.GetPtr()); }
    T* operator->() const { return static_cast<T*>(pObject); }
};

// src: PDB 1.10.155 (enumerators)
enum SOUND_LEVEL
{
    SOUND_LEVEL_LOUD = 0,
    SOUND_LEVEL_NORMAL = 1,
    SOUND_LEVEL_SILENT = 2,
    SOUND_LEVEL_VERY_LOUD = 3,
    SOUND_LEVEL_QUIET = 4,
    SOUND_LEVEL_COUNT = 5
};

// src: PDB 1.10.155 (enumerators)
enum WEAPON_RUMBLE_PATTERN
{
    RUMBLE_CONSTANT = 0,
    RUMBLE_PERIODIC_SQUARE = 1,
    RUMBLE_PERIODIC_TRIANGLE = 2,
    RUMBLE_PERIODIC_SAWTOOTH = 3,
    RUMBLE_PATTERN_COUNT = 4
};

// src: PDB 1.10.155 (enumerators)
enum WEAPON_TYPE
{
    WEAPON_NONE = -1,
    WEAPON_HAND_TO_HAND = 0,
    WEAPON_ONE_HAND_SWORD = 1,
    WEAPON_ONE_HAND_DAGGER = 2,
    WEAPON_ONE_HAND_AXE = 3,
    WEAPON_ONE_HAND_MACE = 4,
    WEAPON_TWO_HAND_SWORD = 5,
    WEAPON_TWO_HAND_AXE = 6,
    WEAPON_BOW = 7,
    WEAPON_STAFF = 8,
    WEAPON_GUN = 9,
    WEAPON_GRENADE = 10,
    WEAPON_MINE = 11,
    WEAPON_TYPE_COUNT = 12
};

// src: PDB 1.10.155 (class, method)
class AiFormulas
{
public:
    static int GetSoundLevelValue(SOUND_LEVEL aeSoundLevel, float afSoundLevelMult);
};

class WeaponFiredEvent;

// src: PDB 1.10.155 (class, members, methods, the nested structs and the defaults)
class TESObjectWEAP : public TESForm
{
public:
    struct RangedData
    {
        BGSProjectile* pOverrideProjectile;
        float fFireSeconds;
        float fFiringRumbleLeftMotorStrength;
        float fFiringRumbleRightMotorStrength;
        float fFiringRumbleDuration;
        float fReloadSeconds;
        float fBoltChargeSeconds;
        float fSightedTransitionSeconds;
        unsigned int fRumblePeriod;
        WEAPON_RUMBLE_PATTERN eRumblePattern;
        unsigned char cNumProjectiles;
    };

    struct InstanceData : public TBO_InstanceData
    {
        bool GetFlags(unsigned int auiFlags) const { return (uiFlags & auiFlags) != 0; }

        uint8_t gap010[0x58];
        TESAmmo* pAmmo;
        uint8_t gap070[0x28];
        RangedData* pRangedData;
        uint8_t gap0a0[0x50];
        float fSoundLevelMult;
        uint8_t gap0f4[0x1c];
        unsigned int uiFlags;
        SOUND_LEVEL eSoundLevel;
        uint8_t gap118[0x1f];
        char eType;
    };

    struct Data : public InstanceData
    {
    };

    static void Fire(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, TESObjectREFR* apSource, BGSEquipIndex aEquipIndex, TESAmmo* apAmmo, AlchemyItem* apPoison);
    static void EjectShellCasing(TESObjectREFR& arSource, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    static void SendWeaponFiredEvent(WeaponFiredEvent& arEvent);

    TESAmmo* QAmmo(const InstanceData* apInstanceData) const
    {
        return apInstanceData ? apInstanceData->pAmmo : WeaponData.pAmmo;
    }

    BGSProjectile* GetOverrideProjectile(const InstanceData* apInstanceData) const
    {
        BGSProjectile* pprojectile = 0;
        if (apInstanceData && apInstanceData->pRangedData)
            pprojectile = apInstanceData->pRangedData->pOverrideProjectile;
        else if (WeaponData.pRangedData)
            pprojectile = WeaponData.pRangedData->pOverrideProjectile;
        return pprojectile;
    }

    BGSProjectile* GetProjectile(const TESAmmo* apAmmo, const InstanceData* apInstanceData) const
    {
        BGSProjectile* pprojectile = GetOverrideProjectile(apInstanceData);
        if (!pprojectile && apAmmo)
            pprojectile = apAmmo->data.pProjectile;
        return pprojectile;
    }

    unsigned char GetNumProjectiles(const InstanceData* apInstanceData) const
    {
        unsigned char cnumProjectiles = ucDefaultNumProjectiles;
        if (apInstanceData && apInstanceData->pRangedData)
            cnumProjectiles = apInstanceData->pRangedData->cNumProjectiles;
        else if (WeaponData.pRangedData)
            cnumProjectiles = WeaponData.pRangedData->cNumProjectiles;
        return cnumProjectiles;
    }

    SOUND_LEVEL GetSoundLevel(const InstanceData* apInstanceData) const
    {
        return apInstanceData ? apInstanceData->eSoundLevel : WeaponData.eSoundLevel;
    }

    float QSoundLevelMult(const InstanceData* apInstanceData) const
    {
        return apInstanceData ? apInstanceData->fSoundLevelMult : WeaponData.fSoundLevelMult;
    }

    int GetSoundLevelValue(const InstanceData* apInstanceData) const
    {
        return AiFormulas::GetSoundLevelValue(GetSoundLevel(apInstanceData), QSoundLevelMult(apInstanceData));
    }

    // the bolt-action bit of the flags
    bool QBoltAction(const InstanceData* apInstanceData) const
    {
        return apInstanceData ? apInstanceData->GetFlags(1 << 22) : WeaponData.GetFlags(1 << 22);
    }

    // the bit of the flags for a weapon that ejects no shells
    bool QDisableShells(const InstanceData* apInstanceData) const
    {
        return apInstanceData ? apInstanceData->GetFlags(1 << 24) : WeaponData.GetFlags(1 << 24);
    }

    float GetFiringRumbleLeftMotorStrength() const
    {
        return WeaponData.pRangedData ? WeaponData.pRangedData->fFiringRumbleLeftMotorStrength : fDefaultFiringRumbleLeftMotorStrength;
    }

    float GetFiringRumbleRightMotorStrength() const
    {
        return WeaponData.pRangedData ? WeaponData.pRangedData->fFiringRumbleRightMotorStrength : fDefaultFiringRumbleRightMotorStrength;
    }

    float GetFiringRumbleDuration() const
    {
        return WeaponData.pRangedData ? WeaponData.pRangedData->fFiringRumbleDuration : fDefaultFiringRumbleDuration;
    }

    unsigned int GetFiringRumblePeriod() const
    {
        return WeaponData.pRangedData ? WeaponData.pRangedData->fRumblePeriod : fDefaultFiringRumblePeriod;
    }

    WEAPON_RUMBLE_PATTERN GetRumblePattern() const
    {
        return WeaponData.pRangedData ? WeaponData.pRangedData->eRumblePattern : eDefaultFiringRumblePattern;
    }

    bool IsThrownWeapon() const { return WeaponData.eType == WEAPON_GRENADE || WeaponData.eType == WEAPON_MINE; }

    static const float fDefaultFiringRumbleLeftMotorStrength;
    static const float fDefaultFiringRumbleRightMotorStrength;
    static const float fDefaultFiringRumbleDuration;
    static const unsigned int fDefaultFiringRumblePeriod;
    static const WEAPON_RUMBLE_PATTERN eDefaultFiringRumblePattern;
    static const unsigned char ucDefaultNumProjectiles;

    uint8_t gap020[0x178];
    Data WeaponData;
    uint8_t gap2d0[0x30];
};

// src: PDB 1.10.155 (names); the values are the ones the game's code uses
const float TESObjectWEAP::fDefaultFiringRumbleLeftMotorStrength = 0.5f;
const float TESObjectWEAP::fDefaultFiringRumbleRightMotorStrength = 1.0f;
const float TESObjectWEAP::fDefaultFiringRumbleDuration = 0.33f;
const unsigned int TESObjectWEAP::fDefaultFiringRumblePeriod = 0;
const WEAPON_RUMBLE_PATTERN TESObjectWEAP::eDefaultFiringRumblePattern = RUMBLE_CONSTANT;
const unsigned char TESObjectWEAP::ucDefaultNumProjectiles = 1;

// src: PDB 1.10.155 (class, methods). The shared map gives the names of the two getters to other addresses, so they
// are called through their placeholders.
class AIProcess
{
public:
    bool GetAlwaysHit() const; // AIProcess::GetAlwaysHit, src: PDB 1.10.155
    bool GetDoNoDamage() const; // AIProcess::GetDoNoDamage, src: PDB 1.10.155
    void SetDoNoDamage(bool abDoNoDamage);
    void PlayFireSounds(const Actor& arFiringActor, BGSEquipIndex aEquipIndex) const;

    uint8_t gap00[0xe8];
};

// src: PDB 1.10.155 (class, members, methods, UseAmmo's slot)
class Actor : public TESObjectREFR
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
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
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
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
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
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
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
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual unsigned int UseAmmo(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, unsigned int auiCount);

    TESAmmo* GetCurrentAmmo(BGSEquipIndex aEquipIndex) const;
    bool IsInActiveCombat() const;
    AimModel* GetAimModel(BGSEquipIndex aEquipIndex) const;
    void SetActionSoundValue(int aiValue);
    CombatController* QCombatController() const { return pCombatController; }

    uint8_t gap110[0x1f0];
    AIProcess* pCurrentProcess;
    uint8_t gap308[0x20];
    CombatController* pCombatController;
    uint8_t gap330[0x160];
};

// src: PDB 1.10.155 (class, base, members)
class VATSCommand : public BSIntrusiveRefCounted
{
public:
    int eAction; // ActionPoints::Action
    ObjectRefHandle hTarget;
    uint8_t gap0c[0x124];
};

// src: PDB 1.10.155 (the V.A.T.S. command's instance, which this function calls out of line)
template <>
struct BSTSmartPointerIntrusiveRefCount<VATSCommand>
{
    static void Release(VATSCommand* apPtr);
};

// src: PDB 1.10.155 (class, enumeration, members, GetCurrentAction)
class VATS
{
public:
    enum VATS_MODE_ENUM
    {
        VATS_MODE_NONE = 0,
        VATS_PLAYBACK = 1,
        VATS_MODE_COUNT = 2
    };

    bool GetCurrentAction(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspCommand) const;

    uint8_t gap000[0x40];
    VATS_MODE_ENUM eMode;
    uint8_t gap048[0x50];
    NiPointer<Actor> spVATSAttacker;
    NiPointer<Actor> spStranger;
    uint8_t gapa8[0x30];
};

// src: PDB 1.10.155 (class, members)
class ProjectileLaunchData
{
public:
    ProjectileLaunchData();

    NiPoint3 Origin;
    NiPoint3 ContactNormal;
    BGSProjectile* pProjectileBase;
    TESObjectREFR* pShooter;
    CombatController* pShooterCombatController;
    BGSObjectInstanceT<TESObjectWEAP> FromWeapon;
    TESAmmo* pFromAmmo;
    BGSEquipIndex EquipIndex;
    float fZAngle;
    float fXAngle;
    float fYAngle;
    TESObjectREFR* pHomingTarget;
    TESObjectCELL* pParentCell;
    MagicItem* pSpell;
    int eCastingSource; // MagicSystem::CastingSource
    AlchemyItem* pPoison;
    int iArea;
    float fPower;
    float fScale;
    float fConeOfFireRadiusMult;
    int eTargetLimb; // BGSBodyPartDefs::LIMB_ENUM
    bool bAlwaysHit;
    bool bNoDamageOutsideCombat;
    bool bAutoAim;
    bool bUseOrigin;
    bool bDeferInitialization;
    bool bTracer;
    bool bForceConeOfFire;
    bool bIntentionalMiss;
    bool bAllow3D;
    bool bPenetrates;
    bool bIgnoreNearCollisions;
};

// src: PDB 1.10.155 (class, member uiFlags, methods)
class Projectile : public TESObjectREFR
{
public:
    static BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5> > Launch(const ProjectileLaunchData& arData);
    static bool SetOriginAndDirection(ProjectileLaunchData& arData);

    bool IsFlagSet(uint64_t auiFlag) const { return (uiFlags & auiFlag) != 0; }

    uint8_t gap110[0x150];
    uint64_t uiFlags;
    uint8_t gap268[0x8];
};

// src: PDB 1.10.155 (class, members, constructor, destructor)
class WeaponFiredEvent
{
public:
    WeaponFiredEvent(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, const NiPointer<TESObjectREFR>& aspShooter, const BSScrapArray<NiPointer<Projectile> >& arLaunchedProjectileA)
        : rWeapon(arWeapon), spShooter(aspShooter), rLaunchedProjectileA(arLaunchedProjectileA) {}
    ~WeaponFiredEvent() {}

    const BGSObjectInstanceT<TESObjectWEAP>& rWeapon;
    const NiPointer<TESObjectREFR> spShooter;
    const BSScrapArray<NiPointer<Projectile> >& rLaunchedProjectileA;
};

// src: PDB 1.10.155 (class template, Notify)
template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

// src: PDB 1.10.155 (class, method)
class TaskQueueInterface
{
public:
    void QueueRemoveWeapon(Actor* apActor, TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex);
};

// src: PDB 1.10.155 (functions, enumerations)
namespace Rumble
{
enum RUMBLE_TYPE
{
    BIG_MOTOR = 0,
    SMALL_MOTOR = 1
};

enum RUMBLE_PATTERN
{
    RP_CONSTANT = 0,
    RP_PERIODIC_SQUARE = 1,
    RP_PERIODIC_TRIANGLE = 2,
    RP_PERIODIC_SAWTOOTH = 3,
    RP_COUNT = 4
};

void AddPatternRumble(RUMBLE_TYPE aeType, float afIntensity, float afTime, RUMBLE_PATTERN aeRumblePattern, unsigned int auiPeriod);
void AddDiscreteRumble(RUMBLE_TYPE aeType, float afIntensity, float afTime);
}

// src: PDB 1.10.155 (class, slots Begin, End and Update)
class TESCameraState
{
public:
    virtual ~TESCameraState();
    virtual void ShouldHandleEvent();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void unknown30();
    virtual void unknown38();
    virtual void unknown40();
    virtual void Begin();
    virtual void End();
    virtual void Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>& arNextState);
};

// src: PDB 1.10.155 (class, members, QIsInTrailerCameraMode)
class PlayerCamera
{
public:
    bool QIsInTrailerCameraMode() const { return bTrailerCameraMode; }

    uint8_t gap000[0x28];
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spCurrentState;
    uint8_t gap030[0x17a];
    bool bTrailerCameraMode;
    uint8_t gap1ab[0x5];
};

// src: PDB 1.10.155 (class, member, QMenuMode)
class UI
{
public:
    bool QMenuMode() const { return uiMenuMode > 0; }

    uint8_t gap000[0x1e0];
    unsigned int uiMenuMode;
    uint8_t gap1e4[0x6c];
};

// The singletons' instance pointers and the event source have no shared-map names.
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;                    // PlayerCamera's instance, src: PDB 1.10.155
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;                            // VATS's instance, src: PDB 1.10.155
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;                              // UI's instance, src: PDB 1.10.155
extern TaskQueueInterface* TaskQueueInterface_pInstance;              // TaskQueueInterface's instance, src: a reasoned name
extern BSTEventSource<WeaponFiredEvent> WeaponUtils_WeaponFiredEventSource; // the weapon-fired event's source, src: a reasoned name

// src: PDB 1.10.155
inline void TESObjectWEAP::SendWeaponFiredEvent(WeaponFiredEvent& arEvent)
{
    WeaponUtils_WeaponFiredEventSource.Notify(arEvent);
}

// Fires the weapon for its shooter: sets the launch data up, applies the V.A.T.S. command and the process's
// always-hit and no-damage switches, launches the projectiles, tells the listeners, then recoil, rumble,
// ammunition, sound level and shell casing.
// src: PC_PDB_2019 0x14034d490
void TESObjectWEAP::Fire(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, TESObjectREFR* apSource, BGSEquipIndex aEquipIndex, TESAmmo* apAmmo, AlchemyItem* apPoison)
{
    if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->QIsInTrailerCameraMode())
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->spCurrentState->Update(BSTSingletonSDMBase_pinstanceS_PlayerCamera->spCurrentState);

    if (!apSource || !apSource->GetParentCell())
        return;

    // only actor references (form type 0x41, ACHR_ID) have a process, a combat controller and ammunition
    Actor* pactor = apSource->cFormType == 0x41 ? static_cast<Actor*>(apSource) : 0;
    bool bisPlayer = apSource->QIsPlayer();
    AIProcess* pprocess = pactor ? pactor->pCurrentProcess : 0;
    TESAmmo* pammo = apAmmo ? apAmmo : (pactor ? pactor->GetCurrentAmmo(aEquipIndex) : arWeapon->QAmmo(arWeapon.QInstanceData()));
    BGSProjectile* pprojectile = arWeapon.QObject() ? arWeapon->GetProjectile(pammo, arWeapon.QInstanceData()) : 0;

    if (pammo || !arWeapon->QAmmo(arWeapon.QInstanceData()))
    {
        ProjectileLaunchData launchData;
        launchData.pProjectileBase = pprojectile;
        launchData.pShooter = apSource;
        launchData.pShooterCombatController = pactor ? pactor->QCombatController() : 0;
        launchData.FromWeapon = arWeapon;
        launchData.pFromAmmo = pammo;
        launchData.EquipIndex = aEquipIndex;
        launchData.pParentCell = launchData.pShooter ? launchData.pShooter->GetParentCell() : 0;
        launchData.pPoison = apPoison;

        if (!Projectile::SetOriginAndDirection(launchData))
            return;

        BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spvatsCommand;
        if (BSTSingletonSDMBase_pinstanceS_VATS->eMode == VATS::VATS_PLAYBACK && pactor == BSTSingletonSDMBase_pinstanceS_VATS->spVATSAttacker)
            BSTSingletonSDMBase_pinstanceS_VATS->GetCurrentAction(spvatsCommand);

        bool bdoNoDamage = false;
        if (pprocess && !pactor->IsInActiveCombat())
        {
            launchData.bAlwaysHit = launchData.bAlwaysHit || pprocess->GetAlwaysHit();
            bdoNoDamage = pprocess->GetDoNoDamage();
            if (bdoNoDamage)
                pprocess->SetDoNoDamage(false);
        }

        const bool bstranger = spvatsCommand.GetPtr() && pactor && pactor == BSTSingletonSDMBase_pinstanceS_VATS->spStranger;
        if (bstranger)
        {
            launchData.bAlwaysHit = true;
            launchData.pHomingTarget = ObjectRefHandlePtr(spvatsCommand->hTarget);
        }

        if (launchData.bAlwaysHit && !bstranger && !launchData.pHomingTarget)
            launchData.pHomingTarget = ObjectRefHandlePtr(pactor->spExtraList->GetForcedTarget());

        if (pprocess)
            pprocess->PlayFireSounds(*pactor, aEquipIndex);
        else
            apSource->PlayWeaponFireSounds();

        const float fzAngle = launchData.fZAngle;
        const float fxAngle = launchData.fXAngle;
        AimModel* paimModel = pactor ? pactor->GetAimModel(aEquipIndex) : 0;
        unsigned int uiammoUsed = 0;
        const unsigned int uinumProjectiles = arWeapon->GetNumProjectiles(arWeapon.QInstanceData());

        // one pass in this version; the loop and its name are inferred: it sets the angles back and counts the ammunition
        // for each shot, as the older game's loop over its shots does
        const unsigned int uinumShots = 1;
        for (unsigned int uishot = 0; uishot < uinumShots; ++uishot)
        {
            launchData.fZAngle = fzAngle;
            launchData.fXAngle = fxAngle;
            launchData.bNoDamageOutsideCombat = bdoNoDamage;

            BSScrapArray<NiPoint2> projectileLaunchVecs;
            if ((!launchData.bAlwaysHit || launchData.bForceConeOfFire) && paimModel)
            {
                projectileLaunchVecs.SetSize(uinumProjectiles);
                paimModel->CalculateFireVecs(launchData.fZAngle, launchData.fXAngle, launchData.fConeOfFireRadiusMult, projectileLaunchVecs);
            }

            BSScrapArray<NiPointer<Projectile> > projectilesFiredA(uinumProjectiles);
            for (unsigned int i = 0; i < uinumProjectiles; ++i)
            {
                if (i < projectileLaunchVecs.size)
                {
                    launchData.fZAngle = projectileLaunchVecs[i].x;
                    launchData.fXAngle = projectileLaunchVecs[i].y;
                }
                else
                {
                    launchData.fZAngle = fzAngle;
                    launchData.fXAngle = fxAngle;
                }

                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > spprojectile(Projectile::Launch(launchData));
                projectilesFiredA.Add(spprojectile);
            }

            SendWeaponFiredEvent(WeaponFiredEvent(arWeapon, apSource, projectilesFiredA));

            if (projectilesFiredA.size != 0)
            {
                // a projectile with this flag set uses no ammunition
                if (!projectilesFiredA[0]->IsFlagSet(1 << 20))
                    ++uiammoUsed;
            }
        }

        if (paimModel)
            paimModel->ApplyShotRecoil();

        if (bisPlayer && pammo && !BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->QMenuMode() && arWeapon->GetFiringRumbleDuration() > 0.0f)
        {
            if (arWeapon->GetRumblePattern() == RUMBLE_CONSTANT)
            {
                Rumble::AddDiscreteRumble(Rumble::SMALL_MOTOR, arWeapon->GetFiringRumbleRightMotorStrength(), arWeapon->GetFiringRumbleDuration());
                Rumble::AddDiscreteRumble(Rumble::BIG_MOTOR, arWeapon->GetFiringRumbleLeftMotorStrength(), arWeapon->GetFiringRumbleDuration());
            }
            else
            {
                Rumble::AddPatternRumble(Rumble::SMALL_MOTOR, arWeapon->GetFiringRumbleRightMotorStrength(), arWeapon->GetFiringRumbleDuration(),
                    static_cast<Rumble::RUMBLE_PATTERN>(arWeapon->GetRumblePattern()), arWeapon->GetFiringRumblePeriod());
                Rumble::AddPatternRumble(Rumble::BIG_MOTOR, arWeapon->GetFiringRumbleLeftMotorStrength(), arWeapon->GetFiringRumbleDuration(),
                    static_cast<Rumble::RUMBLE_PATTERN>(arWeapon->GetRumblePattern()), arWeapon->GetFiringRumblePeriod());
            }
        }

        if (pactor)
        {
            if (arWeapon->IsThrownWeapon())
                TaskQueueInterface_pInstance->QueueRemoveWeapon(pactor, arWeapon.QObject(), aEquipIndex);
            pactor->UseAmmo(arWeapon, aEquipIndex, uiammoUsed);
            pactor->SetActionSoundValue(arWeapon->GetSoundLevelValue(arWeapon.QInstanceData()));
        }

        if (!arWeapon->QBoltAction(arWeapon.QInstanceData()) && !arWeapon->QDisableShells(arWeapon.QInstanceData()))
            EjectShellCasing(*apSource, arWeapon, aEquipIndex);
    }
}
}   // namespace ns_TESObjectWEAP_Fire
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")

// @f4 0x14034e150  shared/tesforms/objects/TESObjectWEAP.cpp:410
namespace ns_WeaponUtils_FillWeaponAnimationTimes {
// src: PC_PDB_2019 WeaponUtils::FillWeaponAnimationTimes (TESObjectWEAP.obj)
class TBO_InstanceData;

// src: PC_PDB_2019 (the thread's memory context, TLS offset 0x9c0)
extern __declspec(thread) uint32_t etMemContextS;
extern BGSKeyword* WeaponRequiresMods_pForm;

// Files this thread's allocations under one memory context for the scope.
struct MemoryContextScope {
    uint32_t uiPrevious;
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
};

// src: PC_PDB_2019 class IKeywordFormBase (slot 1 is HasKeyword)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};


// src: PC_PDB_2019 class BGSKeywordForm (BaseFormComponent@0, IKeywordFormBase@8, size 0x20)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    BGSKeyword** pKeywordsA;      // 0x10
    unsigned int uiNumKeywords;   // 0x18
    unsigned int pad_001c;        // 0x1c
};

// src: PC_PDB_2019 class TESBoundObject (size 0x68)
class TESBoundObject {
public:
    virtual ~TESBoundObject();
    uint8_t pad_008[0x68 - 0x8];
};

// src: PC_PDB_2019 TESObjectWEAP bases before BGSKeywordForm (sizes from their PDB offsets)
class TESFullName {
public:
    virtual ~TESFullName();
    uint8_t pad_008[0x10 - 0x8];
};
class TESIcon {
public:
    virtual ~TESIcon();
    uint8_t pad_008[0x10 - 0x8];
};
class TESEnchantableForm {
public:
    virtual ~TESEnchantableForm();
    uint8_t pad_008[0x18 - 0x8];
};
class TESDescription {
public:
    virtual ~TESDescription();
    uint8_t pad_008[0x18 - 0x8];
};

// src: PC_PDB_2019 class TESObjectWEAP (size 0x300)
class TESObjectWEAP : public TESBoundObject,
                      public TESFullName,
                      public BGSModelMaterialSwap,
                      public TESIcon,
                      public TESEnchantableForm,
                      public BGSDestructibleObjectForm,
                      public BGSEquipType,
                      public BGSPreloadable,
                      public BGSMessageIcon,
                      public BGSPickupPutdownSounds,
                      public BGSBlockBashData,
                      public BGSKeywordForm,
                      public TESDescription,
                      public BGSInstanceNamingRulesForm {
public:
    // src: PC_PDB_2019 struct TESObjectWEAP::InstanceData (size 0x138)
    struct InstanceData {
        uint8_t pad_000[0xc0];
        float fAttackSeconds;   // 0xc0
        uint8_t pad_0c4[0x138 - 0xc4];
    };
    // src: PC_PDB_2019 struct TESObjectWEAP::Data (InstanceData at 0)
    struct Data : InstanceData {
    };

    void SetFireSeconds(float afVal);
    // src: PC_PDB_2019 TESObjectWEAP statics (their folded values are 0.0f)
    static const float fDefaultReloadSeconds;
    static const float fDefaultBoltChargeSeconds;

    Data WeaponData;   // 0x198
    uint8_t pad_2d0[0x300 - 0x2d0];
};

const float TESObjectWEAP::fDefaultReloadSeconds = 0.0f;
const float TESObjectWEAP::fDefaultBoltChargeSeconds = 0.0f;

// src: PC_PDB_2019 SetRangedData insts. 0x140357990 (reload) and 0x140357150 (bolt charge),
// both called with a captureless lambda, the embedded InstanceData, the default value and the value.
struct lambda_e6c73420463155b926f030f436fcfccb {
};
struct lambda_2a93d11d1aa1fe4b8eb2e0b1e599198b {
};
void SetRangedData_lambda_e6c73420_float(const lambda_e6c73420463155b926f030f436fcfccb& arSetValueFunc, TESObjectWEAP::InstanceData& arData, float aDefaultValue, float aSetValue);
void SetRangedData_lambda_2a93d11d_float(const lambda_2a93d11d1aa1fe4b8eb2e0b1e599198b& arSetValueFunc, TESObjectWEAP::InstanceData& arData, float aDefaultValue, float aSetValue);

namespace WeaponUtils {
// src: PC_PDB_2019 WeaponUtils::GetAnimationTimes
bool GetAnimationTimes(const TESObjectWEAP& arWeapon, const TESObjectWEAP::InstanceData* apInstanceData, float& arfAttackSeconds, float& arfFireSeconds, float& arfReloadSeconds, float& arfBoltChargeSeconds);

// src: PC_PDB_2019 WeaponUtils::FillWeaponAnimationTimes
bool FillWeaponAnimationTimes(TESObjectWEAP& arWeapon)
{
    bool bresult = false;
    {
        MemoryContextScope context(0x73);
        if (!arWeapon.HasKeyword(WeaponRequiresMods_pForm, 0)) {
            float freloadSeconds;
            float fboltChargeSeconds;
            {
                float fattackSeconds;
                float ffireSeconds;
                bresult = GetAnimationTimes(arWeapon, 0, fattackSeconds, ffireSeconds, freloadSeconds, fboltChargeSeconds);
                if (fattackSeconds > 0.0f)
                    arWeapon.WeaponData.fAttackSeconds = fattackSeconds;
                if (ffireSeconds >= 0.0f)
                    arWeapon.SetFireSeconds(ffireSeconds);
            }
            if (freloadSeconds > TESObjectWEAP::fDefaultReloadSeconds) {
                lambda_e6c73420463155b926f030f436fcfccb lam;
                SetRangedData_lambda_e6c73420_float(lam, arWeapon.WeaponData, TESObjectWEAP::fDefaultReloadSeconds, freloadSeconds);
            }
            if (fboltChargeSeconds > TESObjectWEAP::fDefaultBoltChargeSeconds) {
                lambda_2a93d11d1aa1fe4b8eb2e0b1e599198b lam;
                SetRangedData_lambda_2a93d11d_float(lam, arWeapon.WeaponData, TESObjectWEAP::fDefaultBoltChargeSeconds, fboltChargeSeconds);
            }
        }
    }
    return bresult;
}

}   // namespace WeaponUtils
}   // namespace ns_WeaponUtils_FillWeaponAnimationTimes

// @f4 0x14034e270  shared/tesforms/objects/TESObjectWEAP.cpp:442
namespace ns_WeaponUtils_FillInstanceAnimationTimes {
struct MemoryManager;

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Tuning values attached to an entry; the defaults are used when no template is available.
struct RangedData
{
    RangedData()
        : unk00(0), unk08(0.0f), unk0c(0.5f), unk10(1.0f), unk14(0.33f), unk18(0.0f), unk1c(0.0f), unk20(0.25f),
          unk24(0.0f), unk28(0), enabled(true)
    {
    }

    void* unk00;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    uint32_t unk28;
    bool enabled;
};

struct InstanceData
{
    uint64_t unk00;
    uint64_t unk08;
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
    RangedData* settings;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    float unkC0;
};

struct TESObjectWEAP
{
    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk068;
    uint64_t strFullName_StringData_pData;
    uint64_t unk078;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk0A0;
    uint64_t pSwapForm;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t TextureName_pData;
    uint64_t unk0C8;
    uint64_t pFormEnchanting;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t pData;
    uint64_t unk0F0;
    uint64_t pEquipSlot;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t Icon_TextureName_pData;
    uint64_t unk120;
    uint64_t pPickupSound;
    uint64_t pPutdownSound;
    uint64_t unk138;
    uint64_t pBlockBashImpactDataSet;
    uint64_t pAltBlockMaterialType;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t pKeywordsA;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t pInstanceNamingRules;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t WeaponData_pAttackSound;
    uint64_t WeaponData_pAttackSound2D;
    uint64_t WeaponData_pAttackLoop;
    uint64_t WeaponData_pAttackFailSound;
    uint64_t WeaponData_pIdleSound;
    uint64_t WeaponData_pEquipSound;
    uint64_t WeaponData_pUnEquipSound;
    uint64_t WeaponData_pFastEquipSound;
    uint64_t WeaponData_pBlockBashData;
    uint64_t WeaponData_pImpactDataSet;
    uint64_t WeaponData_pNPCAddAmmoList;
    uint64_t WeaponData_pAmmo;
    uint64_t WeaponData_pEquipSlot;
    uint64_t WeaponData_pEffect;
    uint64_t WeaponData_pKeywords;
    uint64_t WeaponData_pAimModel;
    uint64_t WeaponData_pZoomData;
    RangedData* defaultSettings;

    bool WeaponUtils_GetAnimationTimes(InstanceData* entry, float* first, float* second, float* third, float* fourth);
    bool WeaponUtils_FillInstanceAnimationTimes(InstanceData* entry);
};

// Reads the entry, makes sure it has settings (copied from the loader's defaults when present) and applies the
// positive values that were read.
bool TESObjectWEAP::WeaponUtils_FillInstanceAnimationTimes(InstanceData* entry)
{
    AllocationContextScope scope;
    scope.Enter(0x73);

    float first;
    float ffireSeconds;
    float freloadSeconds;
    float fboltChargeSeconds;
    bool result = WeaponUtils_GetAnimationTimes(entry, &first, &ffireSeconds, &freloadSeconds, &fboltChargeSeconds);

    if (!entry->settings)
    {
        entry->settings = defaultSettings ? new (Allocate(sizeof(RangedData))) RangedData(*defaultSettings)
                                          : new (Allocate(sizeof(RangedData))) RangedData();
    }

    if (first > 0.0f)
        entry->unkC0 = first;
    if (ffireSeconds >= 0.0f)
        entry->settings->unk08 = ffireSeconds;
    if (freloadSeconds > 0.0f)
        entry->settings->unk18 = freloadSeconds;
    if (fboltChargeSeconds > 0.0f)
        entry->settings->unk1c = fboltChargeSeconds;

    scope.Leave();
    return result;
}
}   // namespace ns_WeaponUtils_FillInstanceAnimationTimes

// @f4 0x1403530f0  shared/tesforms/objects/TESObjectWEAP.cpp:535
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectWEAP_lambda_8cecbd2a_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS


class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    uint64_t uiUnknown08;   // meaning unknown
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// shared/formcomponents/ikeywordformbase.h: only the slot this function calls is named.
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();   // slot 0 (+0x0)
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;   // slot 1 (+0x8)
};


// The reference keeps its keyword interface at +0x50, behind TESForm, BSHandleRefObject, three event sinks and
// IAnimationGraphManagerHolder.
class TESObjectREFR
{
public:
    char cBases[0x50];                  // TESForm .. IAnimationGraphManagerHolder
    IKeywordFormBase KeywordBase;       // +0x50
};

class TESModel : public BaseFormComponent
{
public:
    virtual unsigned int GetFormComponentType() const;   // slot 1
    virtual void InitializeDataComponent();               // slot 2
    virtual void ClearDataComponent();                    // slot 3
    virtual void InitComponent(TESForm* apForm);          // slot 4
    virtual void CopyComponent(BaseFormComponent* apComponent, TESForm* apForm);   // slot 5
    virtual void CopyComponent(BaseFormComponent* apComponent);                    // slot 6
    virtual const char* GetModel();                       // slot 7
    char cData[0x28];
};

class TESRace : public TESForm
{
public:
    char cComponents[0x2c8];            // +0x020
    TESModel BehaviorGraph[2];          // +0x2e8, one per sex
};

class TESNPC : public TESForm
{
public:
    SEX GetSex();

    char cComponents[0x140];            // +0x020: TESActorBase components up to BGSKeywordForm
    IKeywordFormBase KeywordBase;       // +0x160: BGSKeywordForm's keyword interface
    char cKeywords[0x50];               // +0x168
    TESRace* pFormRace;                 // +0x1b8
};

class TESObjectWEAP : public TESForm
{
public:
    struct InstanceData
    {
        char cData[0x110];
        uint32_t uiFlags;               // +0x110
    };

    char cComponents[0x138];          // +0x020: TESBoundObject .. BGSBlockBashData, BGSKeywordForm's base
    IKeywordFormBase KeywordBase;     // +0x158: BGSKeywordForm's keyword interface
    char cKeywords[0x38];             // +0x160
    InstanceData WeaponData;          // +0x198
};

extern BGSKeyword* WeaponRequiresMods_pForm;

void SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier* apIdentifier);   // SubgraphIdentifier::SubgraphIdentifier

namespace BSSubBehaviorUtils
{
    bool CreateID(const char* apName, SubgraphIdentifier& arID);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    BSTArray() {}
    explicit BSTArray(uint32_t auiReserve) { InitialReserve(Functor(this), auiReserve, sizeof(T)); }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }

    template <class U>
    uint32_t Add(U aItem)
    {
        Functor functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }

    void Clear()
    {
        if (this->data)
            size = 0;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

template <class Key, class Value, class Entry, class Alloc, int N, int M>
class BSTBTreePolicy
{
public:
    bool SetAtIfNotPresentImpl(const Key& aKey, const Value& aValue);
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry;
    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree;
};

class BGSAnimationSubGraphDataSingleton
{
public:
    enum Role : int {};
};

namespace InteractionUtils
{
    bool CollectQualifyingSubgraphsForRace(const TESRace& arRace, BGSAnimationSubGraphDataSingleton::Role aeRole,
        bool abFlag, const IKeywordFormBase* apKeywordForm, const BSScrapArray<const IKeywordFormBase*>& arKeywords,
        BSScrapArray<SubgraphIdentifier>& arSubgraphs);
}

// Finds the NPC that carries the weapon.
class WeaponOwnerMatch
{
public:
    WeaponOwnerMatch(TESNPC*& arpNPC, TESForm*& arpWeapon) : rpNPC(arpNPC), rpWeapon(arpWeapon) {}

    TESNPC*& rpNPC;
    TESForm*& rpWeapon;
};

class TESDataHandler
{
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const Functor& arFunc);
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler::pinstanceS

namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct lambda_ea9bc667c51182e4de43315833dfad0c
{
    bool& rbChanged;
    BSTScrapSet<SubgraphIdentifier>& rSubgraphSet;
};
void BSTArray_ForEach_lambda_ea9bc667(BSScrapArray<SubgraphIdentifier>& arArray, const lambda_ea9bc667c51182e4de43315833dfad0c& arFunc);

struct lambda_8cecbd2a3fd2a78540b1ac5b6725bfef
{
    BSScrapArray<SubgraphIdentifier>& rSubgraphs;
    bool& rbChanged;
    BSTScrapSet<SubgraphIdentifier>& rSubgraphSet;

    BSContainer::ForEachResult operator()(TESForm* apWeaponForm) const;
};

// src: PC_PDB_2019 0x1403530f0
BSContainer::ForEachResult lambda_8cecbd2a3fd2a78540b1ac5b6725bfef::operator()(TESForm* apWeaponForm) const
{
    if (apWeaponForm && apWeaponForm->cFormType == 0x2b) {
        TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(apWeaponForm);
        if (!pWeapon->KeywordBase.HasKeyword(WeaponRequiresMods_pForm, 0) && !static_cast<bool>((pWeapon->WeaponData.uiFlags >> 6) & 1)) {
            TESNPC* pnpc = 0;
            const IKeywordFormBase* pKeywordSource;
            bool bUsePlayer = !(pWeapon->WeaponData.uiFlags & 0x100000);
            if (bUsePlayer) {
                pnpc = static_cast<TESNPC*>(TESForm::GetFormByNumericID(7));
                TESObjectREFR* pPlayerRef = reinterpret_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(0x14));
                pKeywordSource = pPlayerRef ? &pPlayerRef->KeywordBase : 0;
            } else {
                BSTSingletonSDMBase_pinstanceS_TESDataHandler->ForEachFormOfType(NPC__ID, WeaponOwnerMatch(pnpc, apWeaponForm));
                pKeywordSource = pnpc ? &pnpc->KeywordBase : 0;
            }

            BSScrapArray<const IKeywordFormBase*> targetA(1);
            targetA.Add(&pWeapon->KeywordBase);

            SubgraphIdentifier identifier;
            SubgraphIdentifier_ctor_BSSubGraphDataTypes(&identifier);
            if (pnpc && pnpc->pFormRace && pKeywordSource) {
                if (InteractionUtils::CollectQualifyingSubgraphsForRace(*pnpc->pFormRace,
                        static_cast<BGSAnimationSubGraphDataSingleton::Role>(1), false, pKeywordSource, targetA, rSubgraphs)) {
                    lambda_ea9bc667c51182e4de43315833dfad0c kFunc = { rbChanged, rSubgraphSet };
                    BSTArray_ForEach_lambda_ea9bc667(rSubgraphs, kFunc);
                } else {
                    TESRace* pRace = pnpc->pFormRace;
                    if (BSSubBehaviorUtils::CreateID(pRace->BehaviorGraph[pnpc->GetSex()].GetModel(), identifier))
                        rbChanged = rSubgraphSet.kTree.SetAtIfNotPresentImpl(identifier, identifier) || rbChanged;
                }
            }
            rSubgraphs.Clear();
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_TESObjectWEAP_lambda_8cecbd2a_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140355ed0  shared/extradata/BGSObjectInstanceExtra.h:200
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_e1763dd9 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <int N, class Allocator> class BSTDataBuffer {
  struct Header {
    unsigned bytes : 24;
    unsigned kind : 8;
  };

public:
  char *pBuffer;
  unsigned uiSize;
  template <class T> __forceinline void find(unsigned kind, const T *&data, unsigned &count) const {
    if (pBuffer) {
      const Header *entry = reinterpret_cast<const Header *>(pBuffer + uiSize);
      if (entry) {
        unsigned offset = 0;
        for (unsigned i = 0; i < N; ++i, ++entry) {
          if (entry->kind == kind) {
            data = reinterpret_cast<const T *>(pBuffer + offset);
            count = entry->bytes / sizeof(T);
            return;
          }
          if (entry->kind == 255)
            break;
          offset += entry->bytes;
        }
      }
    }
    data = 0;
    count = 0;
  }
};

namespace BGSMod {
namespace Property {
enum Operation { Set, Multiply, Add, All };
struct Mod {
  unsigned __int64 Data;
  unsigned uiTarget : 11;
  unsigned eOp : 2;
  unsigned eType : 3;
  short sStep;
};
} // namespace Property
class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {
public:
  __forceinline const Property::Mod *PropertyMods(unsigned &arCount) const {
    const Property::Mod *data;
    find(1, data, arCount);
    return data;
  }
  template <class Visitor> __forceinline int ForEachPropertyMod(const Visitor &visitor) const {
    unsigned count;
    const Property::Mod *mods = PropertyMods(count);
    int result = 1;
    for (unsigned j = 0; result == 1 && j < count; ++j)
      result = visitor(mods[j]);
    return result;
  }
};
namespace Template {
class Item {
public:
  char fullName[16];
  Container properties;
};
} // namespace Template
namespace Attachment {
class Mod : public TESForm {
public:
  char nameDescriptionAndModel[104];
  Container properties;
  char attachmentsAndKeywords[42];
  unsigned char cTargetFormType, cMaxRank, cLvlsPerTierScaledOffset;
  char cPriority;
  __forceinline bool isCollection() const { return ((iFormFlags >> 7) & 1) != 0; }
};
} // namespace Attachment
} // namespace BGSMod

class BGSObjectInstanceExtra : public BSExtraData {
public:
  const BSTDataBuffer<1, BSDataBufferHeapAllocator> *pValues;
  unsigned short usItemIndex;
  template <class Callback> void ForEachModIndexData(const Callback &callback) const;
  template <class Visitor> void ForEachMod(const Visitor &visitor) const;
  template <class Visitor>
  void ForEachAttachmentIndexAndRank(const Visitor &visitor, bool abIgnoreCollections) const;
  template <class Visitor>
  void ForEachObjectModPropertyModAndRank(const Visitor &arFunctor, const TESBoundObject *apObject,
                                          bool abInOpOrder) const;
};

namespace BGSMod {
struct ObjectIndexData {
  unsigned uiObjectID;
  unsigned char ucIndex, ucRank, bDisabled;
};
} // namespace BGSMod
class PriorityArray : public BSTArray<char, BSScrapArrayAllocator> {
public:
  void reserve(unsigned count) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    InitialReserve(functor, count, sizeof(char));
  }
  void addZero() {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    unsigned i = AddUninitialized(functor, capacity, sizeof(char));
    new (static_cast<char *>(data) + i) char();
  }
  PriorityArray() {
    reserve(32);
    addZero();
  }
  __forceinline ~PriorityArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
struct ModPriorityCollector {
  PriorityArray &priorities;
};
struct PriorityVisit {
  const bool &ignoreCollections;
  const ModPriorityCollector &collector;
};
struct IndexVisit {
  const PriorityVisit &visit;
};

// These calls pass the instance or item as the first argument and return an item pointer.
extern const BGSMod::Template::Item *BGSObjectInstanceExtra_GetItem(const BGSObjectInstanceExtra *, const TESBoundObject &);
extern const BGSMod::Template::Item *BGSMod_Template_Item_GetParentItem(const BGSMod::Template::Item *);
extern BGSMod::Attachment::Mod *BGSObjectInstanceExtra_GetModFromID(unsigned);
// The callback argument points to a capture that refers to the priority visitor.
extern void BGSObjectInstanceExtra_ForEachModIndexData_lambda_9134dd72(const BGSObjectInstanceExtra *, const IndexVisit &);
struct PropertyVisitor;
// The property callback receives the captured filter, operation flags, object, mod and rank by reference.
extern int BGSMod_Container_ForEachPropertyMod_lambda_62943b9f(const BGSMod::Container *, const PropertyVisitor &);

class TESObjectWEAP {
public:
  struct InstanceData;
};
struct WeaponPropertyVisitor {
  TESObjectWEAP::InstanceData *&instance;
  const TESBoundObject *&object;
  typedef void (*Apply)(TESObjectWEAP::InstanceData &, const BGSMod::Property::Mod &, const TESBoundObject *,
                        unsigned char);
  struct Definition {
    Apply pSetFunc;
    const void *pGetFunc;
    const char *pName;
    const void *pDisplayName;
    const void *pDisplayScale;
    bool bHigherIsBad;
  };
  void operator()(const BGSMod::Property::Mod &property, const BGSMod::Attachment::Mod *mod,
                  unsigned char rank) const;
};
extern const WeaponPropertyVisitor::Definition BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA[];
__forceinline void WeaponPropertyVisitor::operator()(const BGSMod::Property::Mod &property,
                                                     const BGSMod::Attachment::Mod *mod,
                                                     unsigned char rank) const {
  if (mod && mod->cTargetFormType && mod->cTargetFormType != 43)
    return;
  unsigned target = property.uiTarget;
  if (target < 95) {
    Apply apply = BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA[target].pSetFunc;
    if (apply)
      apply(*instance, property, object, rank);
  }
}

using namespace BGSMod;
struct PropertyVisitor {
  Property::Operation &efilter;
  bool &bfoundmul;
  bool &bfoundadd;
  const WeaponPropertyVisitor &arFunctor;
  Attachment::Mod *&pcurrentmod;
  unsigned char &ccurrentrank;
  PropertyVisitor(Property::Operation &filter, bool &add, bool &mul, const WeaponPropertyVisitor &apply,
                  Attachment::Mod *&mod, unsigned char &rank)
      : efilter(filter), bfoundmul(mul), bfoundadd(add), arFunctor(apply), pcurrentmod(mod),
        ccurrentrank(rank) {}
  __forceinline int operator()(const Property::Mod &prop) const {
    if (efilter != Property::All) {
      if (prop.eOp == Property::Multiply)
        bfoundmul = true;
      else if (prop.eOp == Property::Add)
        bfoundadd = true;
    }
    if (efilter == Property::All || prop.eOp == efilter)
      arFunctor(prop, pcurrentmod, ccurrentrank);
    return 1;
  }
};
struct RankedModVisitor {
  const bool &abInOpOrder;
  const char &cpri;
  Attachment::Mod *&pcurrentmod;
  unsigned char &ccurrentrank;
  const PropertyVisitor &propvisitor;
  RankedModVisitor(const bool &ordered, const char &priority, Attachment::Mod *&mod, unsigned char &rank,
                   PropertyVisitor &properties)
      : abInOpOrder(ordered), cpri(priority), pcurrentmod(mod), ccurrentrank(rank), propvisitor(properties) {}
  __forceinline int operator()(Attachment::Mod &mod, unsigned char rank) const {
    if (!abInOpOrder || mod.cPriority == cpri) {
      pcurrentmod = &mod;
      ccurrentrank = rank;
      BGSMod_Container_ForEachPropertyMod_lambda_62943b9f(&mod.properties, propvisitor);
      pcurrentmod = 0;
      ccurrentrank = 1;
    }
    return 1;
  }
};

struct ModIndexVisitor {
  const bool &ignoreCollections;
  const RankedModVisitor &visitor;
  __forceinline int operator()(Attachment::Mod &mod, const ObjectIndexData &entry) const {
    if (!entry.bDisabled && (!ignoreCollections || !mod.isCollection()))
      return visitor(mod, entry.ucRank);
    return 1;
  }
};
template <class Callback>
__forceinline void BGSObjectInstanceExtra::ForEachModIndexData(const Callback &callback) const {
  if (pValues) {
    unsigned count;
    const ObjectIndexData *entries;
    pValues->find(0, entries, count);
    for (unsigned j = 0; j < count; ++j) {
      const ObjectIndexData &entry = entries[j];
      if (!callback(entry))
        break;
    }
  }
}
template <class Visitor> struct ModLookupVisitor {
  const Visitor &visitor;
  __forceinline int operator()(const ObjectIndexData &entry) const {
    Attachment::Mod *mod = BGSObjectInstanceExtra_GetModFromID(entry.uiObjectID);
    if (mod)
      return visitor(*mod, entry);
    return 1;
  }
};
template <class Visitor> __forceinline void BGSObjectInstanceExtra::ForEachMod(const Visitor &visitor) const {
  ModLookupVisitor<Visitor> findMod = {visitor};
  ForEachModIndexData(findMod);
}
template <class Visitor>
__forceinline void BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank(const Visitor &visitor,
                                                                         bool abIgnoreCollections) const {
  ModIndexVisitor callback = {abIgnoreCollections, visitor};
  ForEachMod(callback);
}

// The named visitor represents the caller's anonymous type. Its two captures supply the instance and base
// object. src: PC_PDB_2019 0x140355ed0
template <>
void BGSObjectInstanceExtra::ForEachObjectModPropertyModAndRank<WeaponPropertyVisitor>(
    const WeaponPropertyVisitor &arFunctor, const TESBoundObject *apObject, bool abInOpOrder) const {
  if (!pValues && usItemIndex == 0xffff)
    return;
  Attachment::Mod *pcurrentmod = 0;
  unsigned char ccurrentrank = 1;
  Property::Operation efilter = abInOpOrder ? Property::Set : Property::All;
  bool bfoundmul = false, bfoundadd = false;
  PropertyVisitor propvisitor(efilter, bfoundadd, bfoundmul, arFunctor, pcurrentmod, ccurrentrank);
  PriorityArray priorityA;
  if (abInOpOrder) {
    const bool ignoreCollections = true;
    ModPriorityCollector collector = {priorityA};
    PriorityVisit visit = {ignoreCollections, collector};
    IndexVisit indexVisit = {visit};
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_9134dd72(this, indexVisit);
  }
  for (unsigned i = 0; i < priorityA.size;) {
    char cpri = static_cast<const char *>(priorityA.data)[i++];
    efilter = abInOpOrder ? Property::Set : Property::All;
    for (unsigned pass = 0; pass < 3;) {
      if (apObject && cpri == 0) {
        for (const Template::Item *item = BGSObjectInstanceExtra_GetItem(this, *apObject); item; item = BGSMod_Template_Item_GetParentItem(item)) {
          item->properties.ForEachPropertyMod(propvisitor);
        }
      }
      RankedModVisitor visit(abInOpOrder, cpri, pcurrentmod, ccurrentrank, propvisitor);
      ForEachAttachmentIndexAndRank(visit, false);
      if (!abInOpOrder)
        break;
      ++pass;
      if (pass == 1 && !bfoundmul)
        ++pass;
      if (pass == 1)
        efilter = Property::Multiply;
      else if (pass == 2) {
        if (!bfoundadd)
          break;
        efilter = Property::Add;
      }
    }
  }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_e1763dd9
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140356620  shared/fileio/TESFile.h:638
// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct VersionedBuffer
{
    VersionedBuffer(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* current;        // 10
    uint16_t version;     // 18
};

bool TESFile_GetChunkData_uint(SaveSource* a_source, void* a_data, uint32_t a_size);
void TESObjectWEAP_RangedData_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_TESObjectWEAP_RangedData(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_uint(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        TESObjectWEAP_RangedData_LoadFrom(a_target, &buffer);
    }
    return result;
}

// @f4 0x140358180  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_ctor {
// The constructor of ConcreteObjectFormFactory<TESObjectWEAP, 43, 12, 1>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 43 (0x2b); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectWEAP;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESObjectWEAP, 43, 12, 1>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_ctor

// @f4 0x140358680
namespace ns_ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_dtor {
// The destructor of ConcreteFormFactory<TESObjectWEAP, 43>: clears the factory slot of form type 43 (0x2b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectWEAP;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectWEAP, 43>::ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_dtor();
}   // namespace ns_ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_dtor

// @f4 0x1403586e0
namespace ns_ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_dtor {
// The destructor of ConcreteFormFactory<TESObjectWEAP, 43>: clears the factory slot of form type 43 (0x2b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectWEAP;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectWEAP, 43>::ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_dtor

// @f4 0x1429c6830  shared/tesforms/objects/TESObjectWEAP.cpp:125
namespace ns_init_bAimSights {
// src: PC_PDB_2019 0x1429c6830: bAimSights. One definition, two functions: its dynamic initializer 0x1429c6830 and its atexit
// destructor 0x142b65750.
SettingT<INISettingCollection> bAimSights("bAimSights:Combat", false);
}   // namespace ns_init_bAimSights

// @f4 0x1429c6890  shared/tesforms/objects/TESObjectWEAP.cpp:126
namespace ns_init_bForceNPCsUseAmmo {
// src: PC_PDB_2019 0x1429c6890: bForceNPCsUseAmmo. One definition, two functions: its dynamic initializer 0x1429c6890 and its atexit
// destructor 0x142b65790.
SettingT<INISettingCollection> bForceNPCsUseAmmo("bForceNPCsUseAmmo:Combat", false);
}   // namespace ns_init_bForceNPCsUseAmmo

// @f4 0x1429c68f0  shared/tesforms/objects/TESObjectWEAP.cpp:124
namespace ns_init_bLaserSights {
// src: PC_PDB_2019 0x1429c68f0: bLaserSights. One definition, two functions: its dynamic initializer 0x1429c68f0 and its atexit
// destructor 0x142b657d0.
SettingT<INISettingCollection> bLaserSights("bLaserSights:Combat", false);
}   // namespace ns_init_bLaserSights

// @f4 0x1429c6950  shared/tesforms/objects/TESObjectWEAP.cpp:127
namespace ns_init_f1PArrowTiltUpAngle {
// src: PC_PDB_2019 0x1429c6950: f1PArrowTiltUpAngle. One definition, two functions: its dynamic initializer 0x1429c6950 and its atexit
// destructor 0x142b65810.
SettingT<INISettingCollection> f1PArrowTiltUpAngle("f1PArrowTiltUpAngle:Combat", 2.0f);
}   // namespace ns_init_f1PArrowTiltUpAngle

// @f4 0x1429c6a50  shared/tesforms/objects/TESObjectWEAP.cpp:635
namespace ns_init_fCombatSneak1HAxeMult {
// src: PC_PDB_2019 0x1429c6a50: fCombatSneak1HAxeMult. One definition, two functions: its dynamic initializer 0x1429c6a50 and its atexit
// destructor 0x142b65890.
SettingT<GameSettingCollection> fCombatSneak1HAxeMult("fCombatSneak1HAxeMult", 2.0f);
}   // namespace ns_init_fCombatSneak1HAxeMult

// @f4 0x1429c6ac0  shared/tesforms/objects/TESObjectWEAP.cpp:634
namespace ns_init_fCombatSneak1HDaggerMult {
// src: PC_PDB_2019 0x1429c6ac0: fCombatSneak1HDaggerMult. One definition, two functions: its dynamic initializer 0x1429c6ac0 and its atexit
// destructor 0x142b658d0.
SettingT<GameSettingCollection> fCombatSneak1HDaggerMult("fCombatSneak1HDaggerMult", 2.0f);
}   // namespace ns_init_fCombatSneak1HDaggerMult

// @f4 0x1429c6b30  shared/tesforms/objects/TESObjectWEAP.cpp:636
namespace ns_init_fCombatSneak1HMaceMult {
// src: PC_PDB_2019 0x1429c6b30: fCombatSneak1HMaceMult. One definition, two functions: its dynamic initializer 0x1429c6b30 and its atexit
// destructor 0x142b65910.
SettingT<GameSettingCollection> fCombatSneak1HMaceMult("fCombatSneak1HMaceMult", 2.0f);
}   // namespace ns_init_fCombatSneak1HMaceMult

// @f4 0x1429c6ba0  shared/tesforms/objects/TESObjectWEAP.cpp:633
namespace ns_init_fCombatSneak1HSwordMult {
// src: PC_PDB_2019 0x1429c6ba0: fCombatSneak1HSwordMult. One definition, two functions: its dynamic initializer 0x1429c6ba0 and its atexit
// destructor 0x142b65950.
SettingT<GameSettingCollection> fCombatSneak1HSwordMult("fCombatSneak1HSwordMult", 2.0f);
}   // namespace ns_init_fCombatSneak1HSwordMult

// @f4 0x1429c6c10  shared/tesforms/objects/TESObjectWEAP.cpp:638
namespace ns_init_fCombatSneak2HAxeMult {
// src: PC_PDB_2019 0x1429c6c10: fCombatSneak2HAxeMult. One definition, two functions: its dynamic initializer 0x1429c6c10 and its atexit
// destructor 0x142b65990.
SettingT<GameSettingCollection> fCombatSneak2HAxeMult("fCombatSneak2HAxeMult", 1.0f);
}   // namespace ns_init_fCombatSneak2HAxeMult

// @f4 0x1429c6d60  shared/tesforms/objects/TESObjectWEAP.cpp:642
namespace ns_init_fCombatSneakGrenadeMult {
// src: PC_PDB_2019 0x1429c6d60: fCombatSneakGrenadeMult. One definition, two functions: its dynamic initializer 0x1429c6d60 and its atexit
// destructor 0x142b65a50.
SettingT<GameSettingCollection> fCombatSneakGrenadeMult("fCombatSneakGrenadeMult", 2.0f);
}   // namespace ns_init_fCombatSneakGrenadeMult

// @f4 0x1429c6dd0  shared/tesforms/objects/TESObjectWEAP.cpp:641
namespace ns_init_fCombatSneakGunMult {
// src: PC_PDB_2019 0x1429c6dd0: fCombatSneakGunMult. One definition, two functions: its dynamic initializer 0x1429c6dd0 and its atexit
// destructor 0x142b65a90.
SettingT<GameSettingCollection> fCombatSneakGunMult("fCombatSneakGunMult", 2.0f);
}   // namespace ns_init_fCombatSneakGunMult

// @f4 0x1429c6e40  shared/tesforms/objects/TESObjectWEAP.cpp:632
namespace ns_init_fCombatSneakHandMult {
// src: PC_PDB_2019 0x1429c6e40: fCombatSneakHandMult. One definition, two functions: its dynamic initializer 0x1429c6e40 and its atexit
// destructor 0x142b65ad0.
SettingT<GameSettingCollection> fCombatSneakHandMult("fCombatSneakHandMult", 1.0f);
}   // namespace ns_init_fCombatSneakHandMult

// @f4 0x1429c6eb0  shared/tesforms/objects/TESObjectWEAP.cpp:643
namespace ns_init_fCombatSneakMineMult {
// src: PC_PDB_2019 0x1429c6eb0: fCombatSneakMineMult. One definition, two functions: its dynamic initializer 0x1429c6eb0 and its atexit
// destructor 0x142b65b10.
SettingT<GameSettingCollection> fCombatSneakMineMult("fCombatSneakMineMult", 2.0f);
}   // namespace ns_init_fCombatSneakMineMult

// @f4 0x1429c8a50  shared/tesforms/objects/TESObjectWEAP.cpp:2210
namespace ns_init_fStagger1WeapAR {
// src: PC_PDB_2019 0x1429c8a50: fStagger1WeapAR. One definition, two functions: its dynamic initializer 0x1429c8a50 and its atexit
// destructor 0x142b66a90.
SettingT<GameSettingCollection> fStagger1WeapAR("fStagger1WeapAR", 10.0f);
}   // namespace ns_init_fStagger1WeapAR

// @f4 0x1429c8ac0  shared/tesforms/objects/TESObjectWEAP.cpp:2211
namespace ns_init_fStagger2WeapAR {
// src: PC_PDB_2019 0x1429c8ac0: fStagger2WeapAR. One definition, two functions: its dynamic initializer 0x1429c8ac0 and its atexit
// destructor 0x142b66ad0.
SettingT<GameSettingCollection> fStagger2WeapAR("fStagger2WeapAR", 15.0f);
}   // namespace ns_init_fStagger2WeapAR

// @f4 0x1429c8b30  shared/tesforms/objects/TESObjectWEAP.cpp:2212
// src: PC_PDB_2019 0x1429c8b30: fStaggerBowAR. One definition, two functions: its dynamic initializer 0x1429c8b30 and its atexit
// destructor 0x142b66b10.
SettingT<GameSettingCollection> fStaggerBowAR("fStaggerBowAR", 5.0f);

// @f4 0x142b65750
namespace ns_atexit_bAimSights {
// src: PC_PDB_2019 0x1429c6830: bAimSights. One definition, two functions: its dynamic initializer 0x1429c6830 and its atexit
// destructor 0x142b65750.
SettingT<INISettingCollection> bAimSights("bAimSights:Combat", false);
}   // namespace ns_atexit_bAimSights

// @f4 0x142b65790
namespace ns_atexit_bForceNPCsUseAmmo {
// src: PC_PDB_2019 0x1429c6890: bForceNPCsUseAmmo. One definition, two functions: its dynamic initializer 0x1429c6890 and its atexit
// destructor 0x142b65790.
SettingT<INISettingCollection> bForceNPCsUseAmmo("bForceNPCsUseAmmo:Combat", false);
}   // namespace ns_atexit_bForceNPCsUseAmmo

// @f4 0x142b657d0
namespace ns_atexit_bLaserSights {
// src: PC_PDB_2019 0x1429c68f0: bLaserSights. One definition, two functions: its dynamic initializer 0x1429c68f0 and its atexit
// destructor 0x142b657d0.
SettingT<INISettingCollection> bLaserSights("bLaserSights:Combat", false);
}   // namespace ns_atexit_bLaserSights

// @f4 0x142b65810
namespace ns_atexit_f1PArrowTiltUpAngle {
// src: PC_PDB_2019 0x1429c6950: f1PArrowTiltUpAngle. One definition, two functions: its dynamic initializer 0x1429c6950 and its atexit
// destructor 0x142b65810.
SettingT<INISettingCollection> f1PArrowTiltUpAngle("f1PArrowTiltUpAngle:Combat", 2.0f);
}   // namespace ns_atexit_f1PArrowTiltUpAngle

// @f4 0x142b65890
namespace ns_atexit_fCombatSneak1HAxeMult {
// src: PC_PDB_2019 0x1429c6a50: fCombatSneak1HAxeMult. One definition, two functions: its dynamic initializer 0x1429c6a50 and its atexit
// destructor 0x142b65890.
SettingT<GameSettingCollection> fCombatSneak1HAxeMult("fCombatSneak1HAxeMult", 2.0f);
}   // namespace ns_atexit_fCombatSneak1HAxeMult

// @f4 0x142b658d0
namespace ns_atexit_fCombatSneak1HDaggerMult {
// src: PC_PDB_2019 0x1429c6ac0: fCombatSneak1HDaggerMult. One definition, two functions: its dynamic initializer 0x1429c6ac0 and its atexit
// destructor 0x142b658d0.
SettingT<GameSettingCollection> fCombatSneak1HDaggerMult("fCombatSneak1HDaggerMult", 2.0f);
}   // namespace ns_atexit_fCombatSneak1HDaggerMult

// @f4 0x142b65910
namespace ns_atexit_fCombatSneak1HMaceMult {
// src: PC_PDB_2019 0x1429c6b30: fCombatSneak1HMaceMult. One definition, two functions: its dynamic initializer 0x1429c6b30 and its atexit
// destructor 0x142b65910.
SettingT<GameSettingCollection> fCombatSneak1HMaceMult("fCombatSneak1HMaceMult", 2.0f);
}   // namespace ns_atexit_fCombatSneak1HMaceMult

// @f4 0x142b65950
namespace ns_atexit_fCombatSneak1HSwordMult {
// src: PC_PDB_2019 0x1429c6ba0: fCombatSneak1HSwordMult. One definition, two functions: its dynamic initializer 0x1429c6ba0 and its atexit
// destructor 0x142b65950.
SettingT<GameSettingCollection> fCombatSneak1HSwordMult("fCombatSneak1HSwordMult", 2.0f);
}   // namespace ns_atexit_fCombatSneak1HSwordMult

// @f4 0x142b65990
namespace ns_atexit_fCombatSneak2HAxeMult {
// src: PC_PDB_2019 0x1429c6c10: fCombatSneak2HAxeMult. One definition, two functions: its dynamic initializer 0x1429c6c10 and its atexit
// destructor 0x142b65990.
SettingT<GameSettingCollection> fCombatSneak2HAxeMult("fCombatSneak2HAxeMult", 1.0f);
}   // namespace ns_atexit_fCombatSneak2HAxeMult

// @f4 0x142b659d0
// src: PC_PDB_2019 0x1429c6c80: fCombatSneak2HSwordMult. One definition, two functions: its dynamic initializer 0x1429c6c80 and its atexit
// destructor 0x142b659d0.
SettingT<GameSettingCollection> fCombatSneak2HSwordMult("fCombatSneak2HSwordMult", 1.0f);

// @f4 0x142b65a10
// src: PC_PDB_2019 0x1429c6cf0: fCombatSneakBowMult. One definition, two functions: its dynamic initializer 0x1429c6cf0 and its atexit
// destructor 0x142b65a10.
SettingT<GameSettingCollection> fCombatSneakBowMult("fCombatSneakBowMult", 2.0f);

// @f4 0x142b65a50
namespace ns_atexit_fCombatSneakGrenadeMult {
// src: PC_PDB_2019 0x1429c6d60: fCombatSneakGrenadeMult. One definition, two functions: its dynamic initializer 0x1429c6d60 and its atexit
// destructor 0x142b65a50.
SettingT<GameSettingCollection> fCombatSneakGrenadeMult("fCombatSneakGrenadeMult", 2.0f);
}   // namespace ns_atexit_fCombatSneakGrenadeMult

// @f4 0x142b65a90
namespace ns_atexit_fCombatSneakGunMult {
// src: PC_PDB_2019 0x1429c6dd0: fCombatSneakGunMult. One definition, two functions: its dynamic initializer 0x1429c6dd0 and its atexit
// destructor 0x142b65a90.
SettingT<GameSettingCollection> fCombatSneakGunMult("fCombatSneakGunMult", 2.0f);
}   // namespace ns_atexit_fCombatSneakGunMult

// @f4 0x142b65ad0
namespace ns_atexit_fCombatSneakHandMult {
// src: PC_PDB_2019 0x1429c6e40: fCombatSneakHandMult. One definition, two functions: its dynamic initializer 0x1429c6e40 and its atexit
// destructor 0x142b65ad0.
SettingT<GameSettingCollection> fCombatSneakHandMult("fCombatSneakHandMult", 1.0f);
}   // namespace ns_atexit_fCombatSneakHandMult

// @f4 0x142b65b10
namespace ns_atexit_fCombatSneakMineMult {
// src: PC_PDB_2019 0x1429c6eb0: fCombatSneakMineMult. One definition, two functions: its dynamic initializer 0x1429c6eb0 and its atexit
// destructor 0x142b65b10.
SettingT<GameSettingCollection> fCombatSneakMineMult("fCombatSneakMineMult", 2.0f);
}   // namespace ns_atexit_fCombatSneakMineMult

// @f4 0x142b66a90
// src: PC_PDB_2019 0x1429c8a50: fStagger1WeapAR. One definition, two functions: its dynamic initializer 0x1429c8a50 and its atexit
// destructor 0x142b66a90.
SettingT<GameSettingCollection> fStagger1WeapAR("fStagger1WeapAR", 10.0f);

// @f4 0x142b66ad0
namespace ns_atexit_fStagger2WeapAR {
// src: PC_PDB_2019 0x1429c8ac0: fStagger2WeapAR. One definition, two functions: its dynamic initializer 0x1429c8ac0 and its atexit
// destructor 0x142b66ad0.
SettingT<GameSettingCollection> fStagger2WeapAR("fStagger2WeapAR", 15.0f);
}   // namespace ns_atexit_fStagger2WeapAR

// @f4 0x142b66b10
namespace ns_atexit_fStaggerBowAR {
// src: PC_PDB_2019 0x1429c8b30: fStaggerBowAR. One definition, two functions: its dynamic initializer 0x1429c8b30 and its atexit
// destructor 0x142b66b10.
SettingT<GameSettingCollection> fStaggerBowAR("fStaggerBowAR", 5.0f);
}   // namespace ns_atexit_fStaggerBowAR

// @f4 0x142b67ad0
namespace ns_atexit_sWeaponFactory {
// Destroys the global ConcreteFormFactory<TESObjectWEAP, 43>: clears the factory slot of form type 43 (0x2b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectWEAP;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESObjectWEAP (form type 43).
extern ConcreteFormFactory<TESObjectWEAP, 43> sWeaponFactory;

// Destroys the global factory at shutdown.
void atexit_sWeaponFactory()
{
    sWeaponFactory.ConcreteFormFactory<TESObjectWEAP, 43>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sWeaponFactory
