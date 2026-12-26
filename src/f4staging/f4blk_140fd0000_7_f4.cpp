// src/f4staging/f4blk_140fd0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140fd7470
namespace f4m_140fd7470 {
class BGSProjectile;
class HandleManager;
class TESObjectCELL;

// src: modding-community layout (NiTransform: a rotation of three 16-byte rows, the translation, the scale)
class NiTransform
{
public:
    float m_Rotate[12];         // 00
    NiPoint3 m_Translate;       // 30
    float m_fScale;             // 3c
};

// src: RTTI (NiAVObject)
// src: modding-community layout (parent at 10, local transform at 30, world transform at 70)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    long m_uiRefCount;          // 08
    void* m_pParent;            // 10
    void* m_spCollisionObject;  // 18
    void* m_pBound;             // 20
    void* m_pUserData;          // 28
    NiTransform m_kLocal;       // 30
    NiTransform m_kWorld;       // 70
};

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

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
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
    virtual void Virtual7a(); virtual void Virtual7b();
    virtual void Virtual7c();
    virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b();
    // src: PC_PDB_2019 0x140405e50 (slot 8c)
    virtual NiAVObject* Get3D() const;
    virtual void Virtual8d();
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
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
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
    BGSProjectile* data_objectReference;    // e0  the base object
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: RTTI (BSISoundDescriptor)
class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

// src: RTTI (BGSSoundDescriptorForm: TESForm at 0, BSISoundDescriptor at 20)
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

// src: RTTI (BGSProjectile: TESForm at 0 through its TESBoundObject base)
// src: modding-community layout (the base sub-objects and the projectile data up to the countdown sound at 108;
// only the sound is used here)
class BGSProjectile : public TESForm
{
public:
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    uint64_t unk30;                 // 30
    uint64_t unk38;                 // 38
    uint64_t unk40;                 // 40
    uint64_t unk48;                 // 48
    uint64_t unk50;                 // 50
    uint64_t unk58;                 // 58
    uint64_t unk60;                 // 60
    uint64_t unk68;                 // 68
    uint64_t unk70;                 // 70
    uint64_t unk78;                 // 78
    uint64_t unk80;                 // 80
    uint64_t unk88;                 // 88
    uint64_t unk90;                 // 90
    uint64_t unk98;                 // 98
    uint64_t unka0;                 // a0
    uint64_t unka8;                 // a8
    uint64_t unkb0;                 // b0
    uint64_t unkb8;                 // b8
    uint64_t unkc0;                 // c0
    uint64_t unkc8;                 // c8
    uint64_t unkd0;                 // d0
    uint64_t unkd8;                 // d8
    uint64_t unke0;                 // e0
    uint64_t unke8;                 // e8
    uint64_t unkf0;                 // f0
    uint64_t unkf8;                 // f8
    uint64_t unk100;                // 100
    BGSSoundDescriptorForm* pCountdownSound;    // 108
};

// src: PC_PDB_2019 (BSSoundHandle)
// src: modding-community layout (the sound id, then two flags)
class BSSoundHandle
{
public:
    void SetObjectToFollow(NiAVObject* apObject);   // src: PC_PDB_2019 0x141ac8720
    bool Play();                                    // src: PC_PDB_2019 0x141ac8040

    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t eState;
};

// src: PC_PDB_2019 (BSAudioManager; no members are used here)
class BSAudioManager
{
public:
    float GetListenerDistance(const NiPoint3& arPoint) const;   // src: PC_PDB_2019 0x141accf10
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance,
        uint32_t auiFlags, BSISoundDescriptor::ExtraResolutionData* apExtra);         // src: PC_PDB_2019 0x141aca5d0
};

// src: PC_PDB_2019 0x141ac9a70 (BSAudioManager::QPlatformInstance)
BSAudioManager* FUN_141ac9a70();

// src: RTTI (Projectile: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (Projectile: the target handle at 1ac, the countdown sound handle at 1b8, the flags at 260)
class Projectile : public TESObjectREFR
{
protected:
    // src: PC_PDB_2019 0x140fd7470
    void StartCountdownSound();

public:

    uint64_t unk110;                        // 110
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
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    BSPointerHandle<TESObjectREFR> hShooter;        // 1a8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;  // 1ac
    BSSoundHandle hSndHandle;               // 1b0
    BSSoundHandle hSndCountdown;            // 1b8
    void* pExplosion;                       // 1c0
    void* pSpell;                           // 1c8
    uint32_t eCastingSource;                // 1d0
    void* pAVEffect;                        // 1d8
    void* spProjectileDBFiles;              // 1e0
    void* hMuzzleFlashDBHandle;             // 1e8
    void* spMuzzleFlashArt;                 // 1f0
    void* pParticles;                       // 1f8
    uint32_t eTargetLimb;                   // 200
    void* spTargetLimbObj;                  // 208
    NiAVObject* pClonePoolKey;              // 210
    float fPower;                           // 218
    float fSpeedMult;                       // 21c
    float fRange;                           // 220
    float fAge;                             // 224
    float fDamage;                          // 228
    float fAlpha;                           // 22c
    float fExplosionTimer;                  // 230
    float fBlinkTimer;                      // 234
    void* pWeaponObject;                    // 238
    void* spWeaponInstanceData;             // 240
    void* pAmmoSource;                      // 248
    uint32_t EquipIndex;                    // 250
    float fDistanceMoved;                   // 254
    float fMovementDelta;                   // 258
    float fScale;                           // 25c
    uint64_t uiFlags;                       // 260
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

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

// src: PC_PDB_2019 0x140fd7470
void Projectile::StartCountdownSound()
{
    // Nothing to play when the projectile's base object has no countdown sound.
    BGSSoundDescriptorForm* pSound = data_objectReference->pCountdownSound;
    if (!pSound)
        return;

    // The sound follows the projectile's own 3D; a projectile without 3D that is flagged to follow its desired
    // target uses the target's 3D instead.
    NiAVObject* p3D = TESObjectREFR::Get3D();
    // Q14: the flag bit is tested on the byte of the shifted flags; testing it on the full 64-bit value
    // compiles to a bit test and turns the registers of this and the 3D round.
    if (!p3D && ((uint8_t)(uiFlags >> 10) & 1)) {
        // Q14: the handle is looked up through a local copy, and the looked-up pointer is copied into a second
        // holder that owns the release; passing the member itself, or a single holder with a destructor handed
        // straight to the lookup, compiles to different code.
        BSPointerHandle<TESObjectREFR> hTarget = hDesiredTarget;
        BSScopedHandleRef<TESObjectREFR> sptarget(LookupRefByHandle(hTarget));
        p3D = sptarget ? sptarget->Get3D() : 0;
    }

    // Start the countdown sound at the listener's distance from the 3D and attach it to the 3D.
    float fDistance = p3D ? FUN_141ac9a70()->GetListenerDistance(p3D->m_kWorld.m_Translate) : 0.0f;
    // Q14: the sound is read from the base object again; using the pointer tested above compiles to different
    // code (18 bytes shorter).
    BSISoundDescriptor* pDescriptor = data_objectReference->pCountdownSound;
    if (FUN_141ac9a70()->GetSoundHandle(hSndCountdown, *pDescriptor, fDistance, 0x10, 0)) {
        hSndCountdown.SetObjectToFollow(p3D);
        hSndCountdown.Play();
    }
}
}   // namespace f4m_140fd7470

// @f4 0x140fd7850
namespace f4m_140fd7850 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

class TESModel
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual const char* GetModel();
    BSFixedString cModel;
};

struct TESBoundObject_140fd7850
{
    uint8_t unk00[0x78];
    TESModel model;
    uint8_t unk88[0x38];
    uint32_t uiFlags;
    uint8_t unkc4[0x8c];
    TESModel muzzleFlashModel;
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_CRITICAL };

class QueuedFile
{
public:
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag);
    void QueueMe();
    virtual void DeleteThis(uint32_t auiFlags);
    uint8_t unk08[0x28];
    uint32_t DecRefCount()
    {
        uint32_t count = _InterlockedDecrement(&iRefCount);
        if (count == 0)
            DeleteThis(1);
        return count;
    }
    volatile long iRefCount;
    uint8_t unk34[0x2c];
};

template<class T> class NiPointer
{
public:
    NiPointer& operator=(T* apObject);
    T* pObject;
};

namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType() : uiUnk(0)
            {
                b0 = 1;
                b1 = 0;
                b2 = 1;
                b3 = 1;
                b4 = 1;
                b5 = 1;
            }
            uint64_t uiUnk;
            uint8_t b0 : 1;
            uint8_t b1 : 1;
            uint8_t b2 : 1;
            uint8_t b3 : 1;
            uint8_t b4 : 1;
            uint8_t b5 : 1;
            uint8_t b6 : 1;
            uint8_t b7 : 1;
        };
    };
    struct ModelHandle
    {
        void* pEntry;
    };
    int FUN_141c8de20(const char* apFilename, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs, uint32_t auiFlags);
    inline int Request(const char* apFilename, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs, uint32_t auiFlags)
    {
        return FUN_141c8de20(apFilename, arHandle, arArgs, auiFlags);
    }
}

class BSMagicShaderParticles
{
public:
    void Load(const char* apName, bool abFlag);
};

namespace TESModelDB
{
    class TESQueuedHandles
    {
    public:
        void AddRequest(TESModel* apModel, const BSModelDB::DBTraits::ArgsType& arArgs);
    };
}

namespace AnimationSystemUtils
{
    class TESModelAndAnimationHandles : public TESModelDB::TESQueuedHandles
    {
    public:
        uint8_t unk00[0xd0];
        void SetCallback(void* apCallback, void* apData) { pCallback = apCallback; pCallbackData = apData; }
        void* pCallbackData;
        void* pCallback;
    };
}

struct BSTSmartPointerGamebryoRefCount;

template<class T, class RC = BSTSmartPointerGamebryoRefCount> class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template<class T> class BSAutoQueuedResourceCollection
{
public:
    BSAutoQueuedResourceCollection(QueuedFile* apParent) : pItem(0), pParent(apParent), uiUnk(0) {}
    virtual ~BSAutoQueuedResourceCollection()
    {
        if (pItem)
        {
            pItem->QueueMe();
            QueuedFile* p = pItem;
            if (p)
                p->DecRefCount();
        }
    }
    const BSTSmartPointer<T>& operator->();
    QueuedFile* pItem;
    QueuedFile* pParent;
    uint32_t uiUnk;
};

extern uint8_t DAT_140fd7ad0;

inline bool Bit_140fd7850(uint64_t f, int n) { return (f >> n) & 1; }

class Projectile
{
private:
    void RequestArt();
public:
    virtual void Unk000();
    uint8_t unk008[0xb0];
    void* pLoadedData;
    uint8_t unkc0[0x20];
    TESBoundObject_140fd7850* pObjectReference;
    uint8_t unke8[0x38];
    uint32_t uiImpactCount;
    uint8_t unk124[0xbc];
    NiPointer<QueuedFile> spProjectileDBFiles;
    BSModelDB::ModelHandle hMuzzleFlashDBHandle;
    uint8_t unk1f0[8];
    BSMagicShaderParticles* pParticles;
    uint8_t unk200[0x60];
    uint64_t uiFlags;
    bool bArtRequested;
    bool bAnimationsLoaded;
};

typedef TESModel* (*GetModelFn_140fd7850)(Projectile*);

// src: PC_PDB_2019 0x140fd7850 (Game/Ai/Combat/Projectile.cpp)
void Projectile::RequestArt()
{
    if (bArtRequested)
        return;
    if (!pObjectReference)
        return;
    if (!pLoadedData)
        return;
    if (Bit_140fd7850(uiFlags, 25))
    {
        if (!uiImpactCount)
            return;
        if (Bit_140fd7850(uiFlags, 22))
            return;
    }
    MemoryContextScope scope(0x6a);
    if (pObjectReference->model.cModel.QLength() && !Bit_140fd7850(uiFlags, 1))
    {
        bAnimationsLoaded = false;
        spProjectileDBFiles = new QueuedFile(IO_TASK_PRIORITY_CRITICAL, 0, true);
        BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> queuedWithAnim(spProjectileDBFiles.pObject);
        queuedWithAnim->SetCallback(&DAT_140fd7ad0, this);
        BSModelDB::DBTraits::ArgsType args;
        queuedWithAnim->AddRequest(
            reinterpret_cast<GetModelFn_140fd7850>((*reinterpret_cast<void***>(this))[0x480 / 8])(this), args);
        if (pParticles)
            pParticles->Load(pObjectReference->model.GetModel(), false);
    }
    if (Bit_140fd7850(pObjectReference->uiFlags, 3) && pObjectReference->muzzleFlashModel.cModel.QLength())
    {
        BSModelDB::DBTraits::ArgsType argstype;
        BSModelDB::FUN_141c8de20(pObjectReference->muzzleFlashModel.GetModel(), hMuzzleFlashDBHandle, argstype, 0);
    }
    bArtRequested = true;
}
}   // namespace f4m_140fd7850
